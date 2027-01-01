// ==WindhawkMod==
// @id              macos-finder-explorer
// @name            MacOS Finder Explorer
// @description     Turns the Windows 11 File Explorer into a faithful macOS Finder: Finder sidebar, macOS window buttons, Finder toolbar and status bar, ready to use
// @description:pt-BR  Transforma o Explorador de Arquivos do Windows 11 em um Finder do macOS fiel: barra lateral, botões de janela, barra de ferramentas e rodapé do Finder, pronto para usar
// @version         1.0.0
// @author          Thiago Silva
// @github          https://github.com/brideinflame-rgb
// @donateUrl       https://livepix.gg/kurokobr
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ladvapi32 -lcomctl32 -ld2d1 -ldwmapi -ldwrite -lgdi32 -lhid -lmsimg32 -lole32 -loleaut32 -lpropsys -lruntimeobject -lshell32 -lshlwapi -luser32 -luuid -luxtheme
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MacOS Finder Explorer

Turns the **Windows 11 File Explorer** into the **macOS Finder**, as close as
File Explorer allows, without losing any of its tools. It's ready to use, and
light and dark follow Windows. The few settings turn off the **color tags** and
**Quick Look** (both on by default) and choose the **language** of the mod's
text, which follows Windows by default: English, Portuguese, Spanish, French,
German, Italian, Russian, Turkish, Polish, Japanese, Korean, and Simplified and
Traditional Chinese (other languages show it in English).

> This mod started from
> **[Explorer New Look](https://windhawk.net/mods/explorer-new-look)**, created
> by **[DanRotaru](https://dan13.me)** (MIT license), through **Explorer Finder
> Look** (by Thiago Silva). Quick Look's preview handlers follow the
> **Quick Look** mod by **David Ravelo** (MIT license), and the tags follow
> the **Explorer Tags** mod by **buedgik** (MIT license).

Join the Discord server **Windhawk Mods by Thiago**: https://discord.gg/RVXwxDtMPS

## What it looks like

![List view](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/list.png)

![Quick Look](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/quick-look.png)

![A tag's folder](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/tags.png)

- **Finder sidebar** - full height, with **Favorites** (Quick access, Recents,
  Applications and your pinned folders), **Cloud Storage** (OneDrive) and
  **Locations** (This PC, your user folder and the drives), then **Tags**.
  Drag a favorite to reorder it, drop files on a favorite to move or copy
  them there; hold them over a favorite and its folder opens (spring-loaded
  folders). Collapse it with the toolbar button or **Ctrl+B**.
- **Eject button** - USB drives, SD cards and discs have an eject button next
  to their name in Locations, like in the Finder.
- **macOS window buttons** - close, minimize and maximize as red, yellow and
  green circles at the top left.
- **Finder toolbar** - the views (**Icons**, **List**, **Columns**,
  **Gallery**), **Group / Sort by**, **Share**, **Tags**, **More** and **Search**.
  - File Explorer has no column view or gallery: **Columns** uses its *List*
    view and **Gallery** its *Extra large icons*.
- **One tab, no tab row** - with a single tab, the folder's name is shown in
  its place. Click it for the folder's path, double-click it to maximize, and
  drag the empty part of the row to move the window. The folder's icon shows
  before the name. The path menu also has **Add to Favorites** (or **Remove from
  Favorites**). With two or more tabs, the tabs come back.
- **Path bar** - the folder you're in and every folder above it, at the
  bottom of the window. Click a folder to go there, middle-click to open it
  in a new window, right-click for its menu.
- **Finder status bar** - `18 items, 274.2 GB available`, the size of the
  selection (folders included), and an **icon size slider**.
- **Quick Look** - select a file and press **Space**: it opens in a window over
  the middle of File Explorer. Pictures show as pictures, PDF and Office files
  through Windows' own preview, text files as text, and anything else (folders
  too) as a card with its icon, kind, size and date. The arrow keys move to the
  next file, **Open with** opens it, double-click the top for full screen, and
  **Space** or **Esc** closes it. If you use the separate Quick Look mod or
  another preview tool on Space, turn one of them off (this one in the mod's
  settings).
- **Color tags** - the Finder's seven colors (Red, Orange, Yellow, Green, Blue,
  Purple, Gray). Tag the selected items with the toolbar's **Tags** button, the
  **Tags…** item of the classic right-click menu (Show more options), which
  opens the tags' menu, or by dropping them on a tag in the sidebar's **Tags**
  section. Choosing a tag every item already has takes it off. Click a tag in
  the sidebar to see its items. Windows has no tags of its own, so each tag is
  a folder of shortcuts in the mod's own storage folder, which Windhawk deletes
  with the mod. Each Windows account has its own tags, in a folder that only
  that account and the PC's administrators can open. A tag doesn't follow an
  item that is moved or renamed afterwards. If you use the separate Explorer
  Tags mod, turn one of them off, since both add Tags to that menu. Turning the
  tags off in the mod's settings hides them and keeps the ones you have.
- **Plain folders** - folders show as plain folders, like in the Finder,
  without a picture of their contents. The icons are Windows' own (see Mac
  icons below).
- **Plain column headers** - the filter arrows of the columns in List view
  aren't shown, as the Finder has none. Clicking a column sorts by it; the
  filter menu still opens at the right end of its title.
- **Rounded selections**, Finder row spacing, and two-finger touchpad swipes
  for back and forward.

## Mac icons

The mod doesn't change icons: folders, files and drives keep Windows' own.
For the Finder's icons everywhere (File Explorer, the desktop, the open and
save dialogs), install the
[Resource Redirect](https://windhawk.net/mods/icon-resource-redirect) mod
with a macOS icon theme: it replaces the icons in Windows' own files, so all
of them change together. Both mods work side by side.

## How it differs from other mods

MacOS Finder Explorer is part of a series of mods by Thiago Silva that
rebuild macOS tools on Windows, with Mac OS 27 Finder Bar, Siri Plus
Launchpad and MacOS Widgets. It isn't a theme: it rebuilds the
Finder's layout and tools inside File Explorer, ready to use. Code
from other mods was a starting point, adapted to work as part of the Finder
rather than as those mods do:

- **Explorer New Look** (DanRotaru), the base: it restyles File Explorer,
  with settings and themes. This mod replaces the window's layout with the
  Finder's: the traffic-light buttons, the Finder toolbar and its four views,
  the folder's name in place of a single tab, the path bar, the Finder status
  bar with the icon size slider, the Finder sidebar with Cloud Storage and
  Tags, spring-loaded folders, eject buttons and the Finder shortcuts.
- **Quick Look** (David Ravelo): the same way of finding Windows' preview
  handlers, in the Finder's Quick Look window, centered over the window,
  following the arrow keys, with text, pictures, a details card and Open
  with.
- **Explorer Tags** (buedgik): tags are shortcut folders here too, as the
  Finder's seven colors, in the sidebar, on the toolbar's Tags button and by
  drag and drop.
- **Explorer Touchpad Swipe Navigation** (Megz): two-finger swipes for back
  and forward, as on a Mac's trackpad.

Those two mods and this one would add the same shortcut or menu, so use one of
each: turn them off, or this mod's Quick Look or tags in its settings.

## Finder shortcuts

| Shortcut | Action |
| --- | --- |
| **Ctrl+Shift+G**, **Ctrl+L**, **Alt+D**, **F4** | Go to Folder (with path completion, `~` for your user folder) |
| **Ctrl+F**, **Ctrl+E**, **F3** | Search |
| **Ctrl+Shift+.** | Show or hide hidden items |
| **Ctrl+Shift+H**, **D**, **O**, **L** | Open your user folder, Desktop, Documents, Downloads |
| **Ctrl+[**, **Ctrl+]** | Back, forward |
| **Ctrl+I** | Properties (the Finder's Get Info) |
| **Ctrl+B** | Show or hide the sidebar |
| **Space** | Quick Look (Space or Esc closes it) |
| **Alt+Space** | The window menu (move, size, minimize, maximize, close) |

All of File Explorer's own shortcuts, menus and the right-click menu keep
working.

## Credits

This mod is licensed under the GPL-3.0. It includes code from these mods,
used under their MIT licenses:

- **[Explorer New Look](https://windhawk.net/mods/explorer-new-look)** by
  **[DanRotaru](https://dan13.me)**
  ([GitHub](https://github.com/DanRotaru)): the base of this mod,
  through Explorer Finder Look (by Thiago Silva).
- **Quick Look** by **David Ravelo** ([GitHub](https://github.com/DavidRaveloU)):
  how Quick Look finds and starts Windows' preview handlers.
- **Explorer Tags** by **buedgik** ([GitHub](https://github.com/buedgik)): the
  tag shortcut folders and Tags in the right-click menu.

It also includes code from **Explorer Touchpad Swipe Navigation** by **Megz**
([GitHub](https://github.com/mmmmegzzzzz)), under the same GPL-3.0 license: the
two-finger swipes, whose touchpad reading comes from **Three Finger Drag** by
**rodrigothomazi**.

It also follows, under the same GPL-3.0 license, the
**[Resource Redirect](https://windhawk.net/mods/icon-resource-redirect)** mod
by **m417z** ([GitHub](https://github.com/m417z)) for showing folders without
thumbnails of their contents.

---

# MacOS Finder Explorer (Português)

Transforma o **Explorador de Arquivos do Windows 11** no **Finder do macOS**, o
mais fiel que o Explorador permite, sem perder nenhuma ferramenta dele. Vem
pronto para usar, e o claro e o escuro seguem o Windows. As poucas
configurações desligam as **etiquetas coloridas** e o **Quick Look** (os dois
vêm ligados) e escolhem o **idioma** dos textos do mod, que por padrão segue o
Windows: inglês, português, espanhol, francês, alemão, italiano, russo, turco,
polonês, japonês, coreano e chinês simplificado e tradicional (nos outros
idiomas, aparecem em inglês).

> Este mod começou a partir do
> **[Explorer New Look](https://windhawk.net/mods/explorer-new-look)**, criado
> por **[DanRotaru](https://dan13.me)** (licença MIT), por meio do **Explorer
> Finder Look** (de Thiago Silva). As pré-visualizações do Quick Look seguem o
> mod **Quick Look** de **David Ravelo** (licença MIT), e as etiquetas seguem
> o mod **Explorer Tags** de **buedgik** (licença MIT).

Entre no servidor do Discord **Windhawk Mods by Thiago**: https://discord.gg/RVXwxDtMPS

## Como ele fica

![Visualização em Lista](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/list.png)

![Quick Look](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/quick-look.png)

![Pasta de uma etiqueta](https://raw.githubusercontent.com/brideinflame-rgb/MacOS-Finder-Explorer/main/previews/tags.png)

- **Barra lateral do Finder** - de altura inteira, com **Favoritos** (Acesso
  rápido, Recentes, Aplicativos e suas pastas fixadas), **Armazenamento em
  nuvem** (OneDrive) e **Locais** (Este Computador, sua pasta de usuário e as
  unidades), e depois **Etiquetas**. Arraste um favorito para reordenar, solte arquivos em um favorito
  para mover ou copiar para lá; segure os arquivos sobre um favorito e a pasta
  dele abre (pastas de abertura automática). Recolha pelo botão da barra ou
  com **Ctrl+B**.
- **Botão de ejetar** - pendrives, cartões SD e discos têm um botão de ejetar
  ao lado do nome em Locais, como no Finder.
- **Botões de janela do macOS** - fechar, minimizar e maximizar como círculos
  vermelho, amarelo e verde no canto superior esquerdo.
- **Barra de ferramentas do Finder** - as visualizações (**Ícones**,
  **Lista**, **Colunas**, **Galeria**), **Agrupar / Ordenar**,
  **Compartilhar**, **Etiquetas**, **Mais** e **Buscar**.
  - O Explorador não tem colunas nem galeria: **Colunas** usa o modo *Lista*
    e **Galeria** usa *Ícones extra grandes*.
- **Uma aba, sem barra de abas** - com uma só aba, o nome da pasta aparece no
  lugar dela. Clique para ver o caminho, clique duas vezes para maximizar e
  arraste a parte vazia da linha para mover a janela. O ícone da pasta aparece
  antes do nome. O menu do caminho também tem **Adicionar aos Favoritos** (ou **Remover dos
  Favoritos**). Com duas abas ou mais, as abas voltam.
- **Barra de caminho** - a pasta em que você está e todas as pastas acima
  dela, na parte de baixo da janela. Clique em uma pasta para ir até ela,
  clique com o botão do meio para abrir em uma nova janela, e com o direito
  para ver o menu dela.
- **Rodapé do Finder** - `18 itens, 274,2 GB disponíveis`, o tamanho da
  seleção (pastas incluídas) e um **controle de tamanho dos ícones**.
- **Quick Look** - selecione um arquivo e aperte **Espaço**: ele abre numa
  janela no meio do Explorador. Imagens aparecem como imagem, PDF e arquivos do
  Office pela pré-visualização do próprio Windows, arquivos de texto como
  texto, e o resto (pastas também) como um cartão com ícone, tipo, tamanho e
  data. As setas passam para o próximo arquivo, **Abrir com** abre o arquivo,
  clique duas vezes no topo para tela cheia, e **Espaço** ou **Esc** fecham. Se
  você usa o mod Quick Look separado ou outro programa de prévia no Espaço,
  desligue um deles (este, nas configurações do mod).
- **Etiquetas coloridas** - as sete cores do Finder (Vermelho, Laranja,
  Amarelo, Verde, Azul, Roxo, Cinza). Marque os itens selecionados pelo botão
  **Etiquetas** da barra, pelo item **Etiquetas…** do menu clássico do botão
  direito (Mostrar mais opções), que abre o menu das etiquetas, ou soltando os
  itens numa etiqueta da seção **Etiquetas** da barra lateral. Escolher uma
  etiqueta que todos os itens já têm tira a etiqueta. Clique numa etiqueta da
  barra lateral para ver os itens dela. O Windows não tem etiquetas próprias,
  então cada etiqueta é uma pasta de atalhos na pasta do próprio mod no
  Windhawk, que o Windhawk apaga junto com o mod. Cada conta do Windows tem as
  suas etiquetas, numa pasta que só ela e os administradores do PC podem
  abrir. A etiqueta não acompanha um item movido ou
  renomeado depois. Se você usa o mod Explorer Tags separado, desligue um dos
  dois, porque ambos põem Etiquetas nesse menu. Desligar as etiquetas nas
  configurações do mod só as esconde: as que você tem ficam guardadas.
- **Pastas simples** - as pastas aparecem lisas, como no Finder, sem a
  miniatura do que têm dentro. Os ícones são os do Windows (veja Ícones do Mac
  abaixo).
- **Títulos de coluna simples** - as setas de filtro das colunas da
  visualização Lista não aparecem, porque o Finder não as tem. Clicar numa
  coluna ordena por ela; o menu de filtro ainda abre na ponta direita do
  título.
- **Seleções arredondadas**, espaçamento de linhas do Finder e gestos de dois
  dedos no touchpad para voltar e avançar.

## Ícones do Mac

O mod não troca ícones: pastas, arquivos e unidades ficam com os do Windows.
Para ter os ícones do Finder em todo lugar (Explorador, Área de Trabalho e as
janelas de abrir e salvar), instale o mod
[Resource Redirect](https://windhawk.net/mods/icon-resource-redirect) com um
tema de ícones do macOS: ele troca os ícones nos próprios arquivos do
Windows, então todos mudam juntos. Os dois mods funcionam lado a lado.

## Como ele difere de outros mods

O MacOS Finder Explorer faz parte de uma série de mods de Thiago Silva que
recriam as ferramentas do macOS no Windows, com o Mac OS 27 Finder Bar, o
Siri Plus Launchpad e o MacOS Widgets. Ele não é um tema: recria o layout e
as ferramentas do Finder dentro do Explorador, pronto para usar. O
código de outros mods foi ponto de partida, adaptado para funcionar como
parte do Finder, e não como nesses mods:

- **Explorer New Look** (DanRotaru), a base: ele muda o visual do
  Explorador, com configurações e temas. Este mod troca o layout da janela
  pelo do Finder: os botões coloridos, a barra de ferramentas do Finder e
  suas quatro visualizações, o nome da pasta no lugar de uma aba única, a
  barra de caminho, o rodapé do Finder com o controle de tamanho dos ícones,
  a barra lateral do Finder com Nuvem e Etiquetas, pastas que abrem ao
  segurar um arquivo, botões de ejetar e os atalhos do Finder.
- **Quick Look** (David Ravelo): o mesmo jeito de achar as pré-visualizações
  do Windows, na janela do Quick Look do Finder, no centro da janela,
  seguindo as setas, com texto, imagens, um cartão de detalhes e Abrir com.
- **Explorer Tags** (buedgik): aqui as etiquetas também são pastas de
  atalhos, nas sete cores do Finder, na barra lateral, no botão Etiquetas da
  barra e arrastando.
- **Explorer Touchpad Swipe Navigation** (Megz): gestos de dois dedos para
  voltar e avançar, como no trackpad do Mac.

Esses dois mods e este poriam o mesmo atalho ou menu, então use um de cada:
desative-os, ou desligue o Quick Look ou as etiquetas nas configurações deste
mod.

## Atalhos do Finder

| Atalho | Ação |
| --- | --- |
| **Ctrl+Shift+G**, **Ctrl+L**, **Alt+D**, **F4** | Ir para a pasta (com autocompletar, `~` para sua pasta de usuário) |
| **Ctrl+F**, **Ctrl+E**, **F3** | Buscar |
| **Ctrl+Shift+.** | Mostrar ou ocultar itens ocultos |
| **Ctrl+Shift+H**, **D**, **O**, **L** | Abrir sua pasta de usuário, Área de Trabalho, Documentos, Downloads |
| **Ctrl+[**, **Ctrl+]** | Voltar, avançar |
| **Ctrl+I** | Propriedades (o "Obter Informações" do Finder) |
| **Ctrl+B** | Mostrar ou ocultar a barra lateral |
| **Espaço** | Quick Look (Espaço ou Esc fecham) |
| **Alt+Espaço** | Menu da janela (mover, tamanho, minimizar, maximizar, fechar) |

Todos os atalhos, menus e o menu do botão direito do Explorador continuam
funcionando.

## Créditos

Este mod usa a licença GPL-3.0. Ele inclui código destes mods, usado sob as
licenças MIT deles:

- **[Explorer New Look](https://windhawk.net/mods/explorer-new-look)** de
  **[DanRotaru](https://dan13.me)**
  ([GitHub](https://github.com/DanRotaru)): a base deste mod,
  por meio do Explorer Finder Look (de Thiago Silva).
- **Quick Look** de **David Ravelo** ([GitHub](https://github.com/DavidRaveloU)):
  como o Quick Look encontra e inicia as pré-visualizações do Windows.
- **Explorer Tags** de **buedgik** ([GitHub](https://github.com/buedgik)): as
  pastas de atalhos das etiquetas e Etiquetas no menu do botão direito.

Ele também inclui código do **Explorer Touchpad Swipe Navigation** de **Megz**
([GitHub](https://github.com/mmmmegzzzzz)), sob a mesma licença GPL-3.0: os
gestos de dois dedos, cuja leitura do touchpad vem do **Three Finger Drag** de
**rodrigothomazi**.

Ele também segue, sob a mesma licença GPL-3.0, o mod
**[Resource Redirect](https://windhawk.net/mods/icon-resource-redirect)** de
**m417z** ([GitHub](https://github.com/m417z)) para mostrar as pastas sem a
miniatura do que têm dentro.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language: auto
  $name: Language
  $name:pt-BR: Idioma
  $name:es-ES: Idioma
  $name:fr-FR: Langue
  $name:de-DE: Sprache
  $name:it-IT: Lingua
  $name:ru-RU: Язык
  $name:tr-TR: Dil
  $name:pl-PL: Język
  $name:ja-JP: 言語
  $name:ko-KR: 언어
  $name:zh-CN: 语言
  $name:zh-TW: 語言
  $description: The language of the mod's own text. Auto follows Windows' display language. File Explorer's own text stays in the language of Windows.
  $description:pt-BR: O idioma dos textos do mod. Automático segue o idioma do Windows. Os textos do próprio Explorador continuam no idioma do Windows.
  $description:es-ES: El idioma de los textos del mod. Automático sigue el idioma de Windows. Los textos propios del Explorador siguen en el idioma de Windows.
  $description:fr-FR: La langue des textes du mod. Automatique suit la langue de Windows. Les textes de l’Explorateur restent dans la langue de Windows.
  $description:de-DE: Die Sprache der Texte des Mods. Automatisch folgt der Windows-Sprache. Die eigenen Texte des Explorers bleiben in der Windows-Sprache.
  $description:it-IT: La lingua dei testi della mod. Automatico segue la lingua di Windows. I testi di Esplora file restano nella lingua di Windows.
  $description:ru-RU: Язык текстов мода. «Авто» следует языку Windows. Собственные тексты Проводника остаются на языке Windows.
  $description:tr-TR: Modun metinlerinin dili. Otomatik, Windows dilini izler. Dosya Gezgini’nin kendi metinleri Windows dilinde kalır.
  $description:pl-PL: Język tekstów moda. Automatyczny jest zgodny z językiem Windows. Teksty samego Eksploratora pozostają w języku Windows.
  $description:ja-JP: Mod のテキストの言語です。自動では Windows の表示言語に従います。エクスプローラー自体のテキストは Windows の言語のままです。
  $description:ko-KR: 모드 텍스트의 언어입니다. 자동은 Windows 표시 언어를 따릅니다. 파일 탐색기 자체의 텍스트는 Windows 언어로 유지됩니다.
  $description:zh-CN: 模组文本的语言。自动会跟随 Windows 显示语言。文件资源管理器自身的文本仍使用 Windows 的语言。
  $description:zh-TW: 模組文字的語言。自動會跟隨 Windows 顯示語言。檔案總管本身的文字仍使用 Windows 的語言。
  $options:
  - auto: Auto (Windows)
  - en: English
  - pt-BR: Português (Brasil)
  - es: Español
  - fr: Français
  - de: Deutsch
  - it: Italiano
  - ru: Русский
  - tr: Türkçe
  - pl: Polski
  - ja: 日本語
  - ko: 한국어
  - zh-CN: 简体中文
  - zh-TW: 繁體中文
- tags: true
  $name: Color tags
  $name:pt-BR: Etiquetas coloridas
  $name:es-ES: Etiquetas de color
  $name:fr-FR: Tags de couleur
  $name:de-DE: Farbige Tags
  $name:it-IT: Tag colorati
  $name:ru-RU: Цветные теги
  $name:tr-TR: Renkli etiketler
  $name:pl-PL: Kolorowe tagi
  $name:ja-JP: カラータグ
  $name:ko-KR: 색상 태그
  $name:zh-CN: 彩色标签
  $name:zh-TW: 彩色標籤
  $description: The Tags section of the sidebar, the toolbar's Tags button and the Tags item of the right-click menu. Turning it off keeps the tags you already have.
  $description:pt-BR: A seção Etiquetas da barra lateral, o botão Etiquetas da barra e o item Etiquetas do botão direito. Desligar não apaga as etiquetas que você já tem.
  $description:es-ES: La sección Etiquetas de la barra lateral, el botón Etiquetas de la barra y el elemento Etiquetas del menú contextual. Al desactivarlo se conservan las etiquetas que ya tienes.
  $description:fr-FR: La section Tags de la barre latérale, le bouton Tags de la barre d’outils et l’élément Tags du menu contextuel. Les tags existants sont conservés si vous désactivez l’option.
  $description:de-DE: Der Abschnitt Tags der Seitenleiste, die Tags-Taste der Symbolleiste und der Eintrag Tags im Kontextmenü. Vorhandene Tags bleiben beim Ausschalten erhalten.
  $description:it-IT: La sezione Tag della barra laterale, il pulsante Tag della barra e la voce Tag del menu contestuale. Disattivando l’opzione i tag esistenti vengono conservati.
  $description:ru-RU: Раздел «Теги» боковой панели, кнопка тегов на панели инструментов и пункт «Теги» контекстного меню. При отключении существующие теги сохраняются.
  $description:tr-TR: Kenar çubuğundaki Etiketler bölümü, araç çubuğundaki Etiketler düğmesi ve sağ tık menüsündeki Etiketler öğesi. Kapatıldığında mevcut etiketler korunur.
  $description:pl-PL: Sekcja Tagi na pasku bocznym, przycisk Tagi na pasku narzędzi i pozycja Tagi w menu kontekstowym. Po wyłączeniu istniejące tagi zostają zachowane.
  $description:ja-JP: サイドバーの「タグ」、ツールバーのタグボタン、右クリックメニューの「タグ」。オフにしても既存のタグは残ります。
  $description:ko-KR: 사이드바의 태그 섹션, 도구 막대의 태그 버튼, 오른쪽 클릭 메뉴의 태그 항목입니다. 꺼도 기존 태그는 유지됩니다.
  $description:zh-CN: 边栏的“标签”部分、工具栏的标签按钮和右键菜单的“标签”项。关闭后会保留已有的标签。
  $description:zh-TW: 側邊欄的「標籤」區段、工具列的標籤按鈕和右鍵選單的「標籤」項目。關閉後會保留現有的標籤。
- quickLook: true
  $name: Quick Look
  $name:pt-BR: Quick Look
  $name:es-ES: Quick Look
  $name:fr-FR: Quick Look
  $name:de-DE: Quick Look
  $name:it-IT: Quick Look
  $name:ru-RU: Quick Look
  $name:tr-TR: Quick Look
  $name:pl-PL: Quick Look
  $name:ja-JP: クイックルック
  $name:ko-KR: 훑어보기
  $name:zh-CN: 快速查看
  $name:zh-TW: 快速查看
  $description: Space previews the selected file. Turn it off to use another preview tool, or to leave Space to File Explorer.
  $description:pt-BR: Espaço mostra a prévia do arquivo selecionado. Desligue para usar outro programa de prévia ou deixar o Espaço com o Explorador.
  $description:es-ES: Espacio muestra una vista previa del archivo seleccionado. Desactívalo para usar otra herramienta o dejar la tecla Espacio al Explorador.
  $description:fr-FR: Espace affiche un aperçu du fichier sélectionné. Désactivez-le pour utiliser un autre outil ou laisser la touche Espace à l’Explorateur.
  $description:de-DE: Die Leertaste zeigt eine Vorschau der ausgewählten Datei. Ausschalten, um ein anderes Programm zu verwenden oder die Leertaste dem Explorer zu überlassen.
  $description:it-IT: La barra spaziatrice mostra l’anteprima del file selezionato. Disattiva l’opzione per usare un altro strumento o lasciare il tasto a Esplora file.
  $description:ru-RU: Пробел показывает выбранный файл. Отключите, чтобы использовать другую программу просмотра или оставить пробел Проводнику.
  $description:tr-TR: Boşluk tuşu seçili dosyanın önizlemesini gösterir. Başka bir araç kullanmak veya Boşluk tuşunu Dosya Gezgini’ne bırakmak için kapatın.
  $description:pl-PL: Spacja pokazuje podgląd zaznaczonego pliku. Wyłącz, aby używać innego narzędzia lub zostawić spację Eksploratorowi.
  $description:ja-JP: スペースキーで選択したファイルをプレビューします。別のプレビューツールを使う場合や、スペースキーをエクスプローラーに任せる場合はオフにします。
  $description:ko-KR: 스페이스바로 선택한 파일을 미리 봅니다. 다른 미리 보기 도구를 쓰거나 스페이스바를 파일 탐색기에 맡기려면 끄세요.
  $description:zh-CN: 按空格键预览所选文件。如需使用其他预览工具，或将空格键留给文件资源管理器，请关闭。
  $description:zh-TW: 按空白鍵預覽所選檔案。若要使用其他預覽工具，或將空白鍵留給檔案總管，請關閉。
*/
// ==/WindhawkModSettings==

// MacOS Finder Explorer, by Thiago Silva. GPL-3.0.
//
// Parts of this file come from other mods, kept under their terms:
// - Explorer New Look, by DanRotaru (https://github.com/DanRotaru), MIT
//   license: the base of this mod (through Explorer Finder Look).
// - Quick Look, Copyright (c) 2026-present David Ravelo
//   (https://github.com/DavidRaveloU), MIT license: finding and starting the
//   preview handlers (namespace QuickLook).
// - Explorer Tags, by buedgik (https://github.com/buedgik), MIT license: the
//   tag shortcut folders and Tags in the right-click menu (namespace Tags).
// - Resource Redirect, by m417z (https://github.com/m417z), GPL-3.0: folders
//   without thumbnails of their contents (FolderIcons::RegQueryValueExW_Hook).
// - Explorer Touchpad Swipe Navigation, by Megz
//   (https://github.com/mmmmegzzzzz), with code of Three Finger Drag, by
//   rodrigothomazi, GPL-3.0: the two-finger swipes (namespace TouchpadSwipe).
// The MIT license of the MIT-licensed parts: Permission is hereby granted,
// free of charge, to any person obtaining a copy of this software and associated
// documentation files, to deal in the software without restriction, subject
// to the copyright notice and this permission notice being included in all
// copies or substantial portions of the software. THE SOFTWARE IS PROVIDED
// "AS IS", WITHOUT WARRANTY OF ANY KIND.

#include <windhawk_utils.h>

#include <windows.h>

#include <array>
#include <windowsx.h>
#include <uiautomationclient.h>
#include <uiautomationcoreapi.h>

#include <commctrl.h>
#include <d2d1.h>
#include <dwmapi.h>
#include <dwrite_2.h>
#include <dwrite_3.h>
#include <hidusage.h>
#include <hidpi.h>
#include <oleidl.h>
#include <propsys.h>
#include <propvarutil.h>
#include <commoncontrols.h>
#include <shlobj.h>
#include <exdisp.h>
#include <shldisp.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <wincodec.h>
#include <shcore.h>
#include <sddl.h>
#include <aclapi.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <cmath>
#include <functional>
#include <ctime>
#include <map>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// clang-format off
#pragma region winrt_hpp
#include <unknwn.h>
#include <weakreference.h>
#undef GetCurrentTime
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Microsoft.UI.Xaml.Controls.Primitives.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Documents.h>
#include <winrt/Microsoft.UI.Xaml.Automation.h>
#include <winrt/Microsoft.UI.Xaml.Hosting.h>
#include <winrt/Microsoft.UI.Xaml.Markup.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Microsoft.UI.Text.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.h>
#include <winrt/Windows.ApplicationModel.DataTransfer.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.h>
#include <winrt/base.h>

namespace wf = winrt::Windows::Foundation;
namespace mux = winrt::Microsoft::UI::Xaml;
namespace muxc = winrt::Microsoft::UI::Xaml::Controls;
namespace muxm = winrt::Microsoft::UI::Xaml::Media;
#pragma endregion
// clang-format on

////////////////////////////////////////////////////////////////////////////////
// Translations
//
// The mod's own text is written in English in the code. Tr() looks it up in
// kTranslations (at the end of the file) in the language of the mod's settings
// (by default the one Windows shows its UI in), and falls back to the English
// text for the other languages. TrF() also fills in {0}, {1}... TrN() picks a
// plural form: its text holds the forms separated by "|" (as many as the
// language has, PluralForm) and {0} is the number.

enum Language {
    kPortuguese,
    kSpanish,
    kFrench,
    kGerman,
    kItalian,
    kRussian,
    kTurkish,
    kPolish,
    kJapanese,
    kKorean,
    kChineseSimplified,
    kChineseTraditional,
    kLanguageCount,
};

// Set once in Wh_ModInit, before any window is attached: a Language, or -1
// for English (and the languages without a translation).
int g_language = -1;

struct Translation {
    PCWSTR en;
    PCWSTR tr[kLanguageCount];
};

extern const Translation kTranslations[];
extern const size_t kTranslationCount;

// The language chosen in the mod's settings: a Language, -1 for English, or
// nothing to follow Windows.
std::optional<int> LanguageSetting() {
    static constexpr struct {
        PCWSTR id;
        int language;
    } kLanguages[] = {
        {L"en", -1},
        {L"pt-BR", kPortuguese},
        {L"es", kSpanish},
        {L"fr", kFrench},
        {L"de", kGerman},
        {L"it", kItalian},
        {L"ru", kRussian},
        {L"tr", kTurkish},
        {L"pl", kPolish},
        {L"ja", kJapanese},
        {L"ko", kKorean},
        {L"zh-CN", kChineseSimplified},
        {L"zh-TW", kChineseTraditional},
    };
    auto setting = WindhawkUtils::StringSetting::make(L"language");
    std::optional<int> result;
    for (auto const& entry : kLanguages) {
        if (wcscmp(setting.get(), entry.id) == 0)
            result = entry.language;
    }
    return result;
}

// The Language to use now, by the setting and Windows; -1 for English.
int CurrentLanguage() {
    if (auto chosen = LanguageSetting())
        return *chosen;
    LANGID id = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(id)) {
        case LANG_PORTUGUESE: return kPortuguese;
        case LANG_SPANISH: return kSpanish;
        case LANG_FRENCH: return kFrench;
        case LANG_GERMAN: return kGerman;
        case LANG_ITALIAN: return kItalian;
        case LANG_RUSSIAN: return kRussian;
        case LANG_TURKISH: return kTurkish;
        case LANG_POLISH: return kPolish;
        case LANG_JAPANESE: return kJapanese;
        case LANG_KOREAN: return kKorean;
        case LANG_CHINESE: {
            WORD sub = SUBLANGID(id);
            return sub == SUBLANG_CHINESE_TRADITIONAL ||
                           sub == SUBLANG_CHINESE_HONGKONG ||
                           sub == SUBLANG_CHINESE_MACAU
                       ? kChineseTraditional
                       : kChineseSimplified;
        }
        default: return -1;
    }
}

void InitLanguage() {
    g_language = CurrentLanguage();
}

// Which of a plural text's forms goes with n, by the language's rules (the
// English ones for a text that isn't translated): one|other, one|few|many in
// Russian and Polish, a single form in Turkish, Japanese, Korean and Chinese.
size_t PluralForm(int n, bool translated) {
    unsigned abs = n < 0 ? 0u - (unsigned)n : (unsigned)n;
    unsigned mod10 = abs % 10, mod100 = abs % 100;
    bool few = mod10 >= 2 && mod10 <= 4 && (mod100 < 12 || mod100 > 14);
    switch (translated ? g_language : -1) {
        case kPortuguese:
        case kFrench:
            return abs <= 1 ? 0 : 1;
        case kRussian:
            return mod10 == 1 && mod100 != 11 ? 0 : few ? 1 : 2;
        case kPolish:
            return abs == 1 ? 0 : few ? 1 : 2;
        case kTurkish:
        case kJapanese:
        case kKorean:
        case kChineseSimplified:
        case kChineseTraditional:
            return 0;
        default:
            return abs == 1 ? 0 : 1;
    }
}

const Translation* FindTranslation(std::wstring_view en) {
    // Built on first use; thread-safe as a function-local static.
    static const std::unordered_map<std::wstring_view, const Translation*>
        map = [] {
            std::unordered_map<std::wstring_view, const Translation*> m;
            m.reserve(kTranslationCount);
            for (size_t i = 0; i < kTranslationCount; i++)
                m.emplace(kTranslations[i].en, &kTranslations[i]);
            return m;
        }();
    auto it = map.find(en);
    return it == map.end() ? nullptr : it->second;
}

PCWSTR Tr(PCWSTR en) {
    if (g_language < 0 || g_language >= kLanguageCount || !en || !*en)
        return en;
    const Translation* t = FindTranslation(en);
    if (!t || !t->tr[g_language] || !*t->tr[g_language])
        return en;
    return t->tr[g_language];
}

std::wstring FillPlaceholders(std::wstring_view text,
                              std::initializer_list<std::wstring_view> args) {
    std::wstring result;
    result.reserve(text.size());
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'{' && i + 2 < text.size() && text[i + 2] == L'}' &&
            text[i + 1] >= L'0' && text[i + 1] <= L'9') {
            size_t index = text[i + 1] - L'0';
            if (index < args.size()) {
                result += *(args.begin() + index);
                i += 2;
                continue;
            }
        }
        result += text[i];
    }
    return result;
}

std::wstring TrF(PCWSTR en, std::initializer_list<std::wstring_view> args) {
    return FillPlaceholders(Tr(en), args);
}

std::wstring TrN(PCWSTR forms,
                 int n,
                 std::initializer_list<std::wstring_view> args = {}) {
    std::wstring_view all = Tr(forms);
    std::vector<std::wstring_view> parts;
    size_t start = 0;
    while (true) {
        size_t bar = all.find(L'|', start);
        parts.push_back(all.substr(start, bar == std::wstring_view::npos
                                              ? std::wstring_view::npos
                                              : bar - start));
        if (bar == std::wstring_view::npos)
            break;
        start = bar + 1;
    }
    bool translated = all.data() != std::wstring_view(forms).data();
    size_t form = PluralForm(n, translated);
    if (form >= parts.size())
        form = parts.size() - 1;
    std::wstring number = std::to_wstring(n);
    std::vector<std::wstring_view> allArgs{number};
    allArgs.insert(allArgs.end(), args.begin(), args.end());
    std::wstring result;
    std::wstring_view text = parts[form];
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'{' && i + 2 < text.size() && text[i + 2] == L'}' &&
            text[i + 1] >= L'0' && text[i + 1] <= L'9') {
            size_t index = text[i + 1] - L'0';
            if (index < allArgs.size()) {
                result += allArgs[index];
                i += 2;
                continue;
            }
        }
        result += text[i];
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
// Settings

constexpr DWORD kDwmwaSystemBackdropType = 38;
constexpr int kBackdropDefault = -1;
constexpr int kBackdropMica = 2;     // DWMSBT_MAINWINDOW
constexpr int kBackdropMicaAlt = 4;  // DWMSBT_TABBEDWINDOW
constexpr DWORD kDwmwaCaptionColor = 35;
constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF;

// The look is fixed, not a setting (the mod's settings are in LoadSettings and
// LanguageSetting). These are the values of the old "Explorer Finder Look" settings that make up the Finder
// look, as compile-time constants, so the compiler drops the code of every
// look the mod no longer offers.
struct Settings {
    static constexpr int sidebarWidth = 200;
    static constexpr int backdrop = kBackdropMica;
    static constexpr int backdropDarkness = 15;
    static constexpr bool panelTranslucent = false;  // The dark panel style.
    static constexpr int panelDarkness = 65;
    static constexpr int panelGap = 4;
    static constexpr int panelRadius = 8;
    static constexpr bool headerInPanel = true;
    // File Explorer's own address bar and command bar are hidden: the Finder
    // toolbar replaces them.
    static constexpr bool showCommandBar = false;
    static constexpr bool showAddressBar = false;
    static constexpr bool roundedTabs = headerInPanel;
    static constexpr bool showStatusBar = true;
    static constexpr bool showFolderSize = true;
    static constexpr bool navButtonsInSidebar = false;
    static constexpr bool navButtonsInTabs = true;
    static constexpr int navButtonGap = -10;
    static constexpr bool favoriteLabels = true;
    static constexpr bool favoriteSpecialIcons = true;
    static constexpr bool showFavorites = true;
    static constexpr bool showFavoritesLabel = true;
    static constexpr bool favoritesList = true;
    static constexpr int favoriteColumns = 3;
    static constexpr bool showDrives = true;
    static constexpr bool showUserFolder = true;
    static constexpr bool showOneDrive = true;
    static constexpr bool showNetwork = false;
    static constexpr bool showOtherDevices = false;
    static constexpr int itemPaddingLeft = 2;
    static constexpr int itemPaddingRight = 2;
    static constexpr int itemPaddingTop = 4;
    static constexpr int itemPaddingBottom = 4;
    static constexpr bool roundedSelection = true;
    static constexpr int selectionRadius = 6;
    static constexpr bool roundedMarquee = true;
    static constexpr bool homeStyleDragImage = true;
    static constexpr bool separatorAfterNavigationBar = false;
    static constexpr bool separatorAfterCommandBar = true;
    static constexpr bool touchpadSwipe = true;
    static constexpr bool tabsAlignPanel = true;
    // Finder look.
    static constexpr bool macWindowButtons = true;
    static constexpr bool finderToolbar = true;
    static constexpr bool hideSingleTab = true;
    static constexpr bool finderStatusBar = true;
    // The Finder's path bar (View > Show Path Bar), above the status bar.
    static constexpr bool finderPathBar = true;
    static constexpr bool finderSidebar = true;
    static constexpr bool hideClassicBar = true;
    static constexpr int tabsOffset = -4;
    static constexpr int buttonsOffset = 0;
    static constexpr int addOffset = -5;
    static constexpr bool finderTabBar = true;
};

constexpr Settings g_settings{};

// The mod's settings in Windhawk (LoadSettings), read on any thread.
std::atomic<bool> g_tagsEnabled{true};
std::atomic<bool> g_quickLookEnabled{true};

namespace Tags {
bool Available();
}

void LoadSettings() {
    g_tagsEnabled = Wh_GetIntSetting(L"tags") != 0 && Tags::Available();
    g_quickLookEnabled = Wh_GetIntSetting(L"quickLook") != 0;
}

std::atomic<bool> g_unloading;
std::atomic<bool> g_darkMode{true};
std::atomic<COLORREF> g_accentColor{RGB(0x00, 0x78, 0xD4)};

DWORD ReadUserDword(PCWSTR subKey, PCWSTR value, DWORD fallback) {
    DWORD data = 0;
    DWORD size = sizeof(data);
    if (RegGetValueW(HKEY_CURRENT_USER, subKey, value, RRF_RT_REG_DWORD,
                     nullptr, &data, &size) != ERROR_SUCCESS) {
        return fallback;
    }
    return data;
}

////////////////////////////////////////////////////////////////////////////////
// Color mode: like Finder, File Explorer and the mod follow the Windows
// "default app mode" (light or dark). The mod no longer hooks the registry
// to force one, which saved a check on every registry read of explorer.exe.

constexpr WCHAR kPersonalizeKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

bool WindowsAppsUseDarkMode() {
    return ReadUserDword(kPersonalizeKey, L"AppsUseLightTheme", 1) == 0;
}

// Whether File Explorer and the mod are in dark mode.
bool EffectiveDarkMode() {
    return WindowsAppsUseDarkMode();
}

void LoadThemeColors() {
    g_darkMode = EffectiveDarkMode();

    // ABGR.
    DWORD accent = ReadUserDword(L"Software\\Microsoft\\Windows\\DWM",
                                 L"AccentColor", 0xFFD47800);
    g_accentColor = RGB(accent & 0xFF, (accent >> 8) & 0xFF,
                        (accent >> 16) & 0xFF);
}


// a blended toward b by t (0..1).
COLORREF MixColor(COLORREF a, COLORREF b, float t) {
    auto mix = [t](BYTE x, BYTE y) {
        return static_cast<BYTE>(std::lround(x + (y - x) * t));
    };
    return RGB(mix(GetRValue(a), GetRValue(b)), mix(GetGValue(a), GetGValue(b)),
               mix(GetBValue(a), GetBValue(b)));
}

// The file list color: File Explorer's own.
COLORREF PanelColor() {
    return g_darkMode ? RGB(0x19, 0x19, 0x19) : RGB(0xFF, 0xFF, 0xFF);
}

// Selections and highlights use the Windows accent color, like Finder uses
// the macOS one.
COLORREF SelectionColor() {
    return g_accentColor.load();
}

// Drawn over the backdrop of the sidebar and the top bar.
struct BackdropTintColor {
    COLORREF color;
    float alpha;
};

BackdropTintColor BackdropTint() {
    return {g_darkMode ? RGB(0, 0, 0) : RGB(0xFF, 0xFF, 0xFF),
            g_settings.backdropDarkness / 100.0f};
}

// The window's backdrop.
int EffectiveBackdrop() {
    return g_settings.backdrop;
}

////////////////////////////////////////////////////////////////////////////////
// Helpers

HMODULE GetCurrentModuleHandle() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle),
                       &module);
    return module;
}

bool IsWindowClass(HWND hWnd, PCWSTR className) {
    WCHAR buffer[64];
    return hWnd && GetClassNameW(hWnd, buffer, ARRAYSIZE(buffer)) &&
           _wcsicmp(buffer, className) == 0;
}

RECT GetChildRectInParent(HWND hWnd) {
    RECT rect{};
    GetWindowRect(hWnd, &rect);
    MapWindowPoints(nullptr, GetParent(hWnd), reinterpret_cast<POINT*>(&rect),
                    2);
    return rect;
}

winrt::weak_ref<wf::IInspectable> TryMakeWeak(wf::IInspectable const& object) {
    if (!object || !object.try_as<::IWeakReferenceSource>())
        return nullptr;
    return winrt::make_weak(object);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

// Calls running on a window's thread now (RunFromWindowThread): unloading
// waits for them.
std::atomic<int> g_windowThreadCalls;

// With a timeout, for calls that may be skipped (a window's thread that
// doesn't answer in time isn't waited for): one that didn't start by then
// never will. Without one, the call waits for as long as it takes: detaching a
// window must happen on its thread before the module is freed, so unloading
// waits for a thread that hangs rather than leave it with the mod's code to
// return into.
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam,
                         UINT timeoutMs = INFINITE) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    // Different at each load of the mod (the time since Windows started): a
    // message that a hanging thread gets late, from an earlier load, points
    // to code that isn't there anymore, and is ignored.
    static const WPARAM loadCookie = [] {
        LARGE_INTEGER counter;
        QueryPerformanceCounter(&counter);
        return static_cast<WPARAM>(counter.QuadPart);
    }();

    enum { kWaiting, kStarted, kGivenUp };
    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
        std::atomic<int> state{kWaiting};
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0)
        return false;

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg &&
                    cwp->wParam == loadCookie) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    // Counted first: whoever sees no call running sees that
                    // this one was given up, or that it ended.
                    g_windowThreadCalls++;
                    int waiting = kWaiting;
                    if (param->state.compare_exchange_strong(waiting,
                                                             kStarted)) {
                        param->proc(param->procParam);
                    }
                    g_windowThreadCalls--;
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook)
        return false;

    if (timeoutMs == INFINITE) {
        RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
        SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, loadCookie,
                     (LPARAM)&param);
        UnhookWindowsHookEx(hook);
        return true;
    }
    // On the heap: after a timeout the thread may still read it (a few bytes
    // are left behind then).
    auto* param = new RUN_FROM_WINDOW_THREAD_PARAM{proc, procParam};
    bool done = SendMessageTimeoutW(hWnd, runFromWindowThreadRegisteredMsg,
                                    loadCookie, (LPARAM)param, SMTO_NORMAL,
                                    timeoutMs, nullptr) != 0;
    if (done) {
        UnhookWindowsHookEx(hook);
        delete param;
        return true;
    }
    int waiting = kWaiting;
    bool started =
        !param->state.compare_exchange_strong(waiting, kGivenUp);
    UnhookWindowsHookEx(hook);
    Wh_Log(L"Window thread of %p didn't answer in time", hWnd);
    // One that started is running, only slowly.
    return started;
}

void WaitForWindowThreadCalls() {
    while (g_windowThreadCalls > 0)
        Sleep(20);
}

// Modal loops that run with the mod's code on the call stack: menus in the
// TrackPopupMenu(Ex) hooks, drags in the DoDragDrop hook, window moves the mod
// starts, and shell commands the mod invokes (which can show a dialog). The
// mod is freed only once all of them have returned: the ones that can be are
// cancelled when it starts to unload, then all are waited for, with no time
// limit.
namespace ModalCalls {

enum class Kind { Menu, Move, Other };

struct Entry {
    Kind kind;
    HWND hWnd;
};

std::mutex g_mutex;
std::unordered_map<UINT64, Entry> g_entries;
UINT64 g_nextId;
std::atomic<int> g_count;

class Scope {
   public:
    Scope(Kind kind, HWND hWnd) {
        std::lock_guard<std::mutex> lock(g_mutex);
        m_id = ++g_nextId;
        g_entries[m_id] = {kind, hWnd};
        g_count++;
    }
    ~Scope() {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_entries.erase(m_id);
        g_count--;
    }
    Scope(Scope const&) = delete;
    Scope& operator=(Scope const&) = delete;

   private:
    UINT64 m_id;
};

// Menus end on their own thread (EndMenu); a move loop ends on WM_CANCELMODE;
// drags end when the wrapped drop source sees g_unloading. Shell dialogs are
// left to the user.
void Cancel() {
    std::vector<Entry> entries;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto const& [id, entry] : g_entries)
            entries.push_back(entry);
    }
    for (Entry const& entry : entries) {
        if (!entry.hWnd || !IsWindow(entry.hWnd))
            continue;
        if (entry.kind == Kind::Menu) {
            RunFromWindowThread(
                entry.hWnd, [](PVOID) { EndMenu(); }, nullptr, 2000);
        } else if (entry.kind == Kind::Move) {
            PostMessageW(entry.hWnd, WM_CANCELMODE, 0, 0);
        }
    }
}

void WaitForAll() {
    // Cancelled again now and then, for a menu that opened meanwhile.
    for (int i = 0; g_count > 0; i++) {
        if (i % 20 == 0)
            Cancel();
        Sleep(50);
    }
}

}  // namespace ModalCalls

template <typename Menu>
HRESULT InvokeModal(Menu& menu, CMINVOKECOMMANDINFO* info) {
    ModalCalls::Scope scope(ModalCalls::Kind::Other, nullptr);
    return menu->InvokeCommand(info);
}

std::vector<HWND> GetExplorerWindows() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid == GetCurrentProcessId() &&
                IsWindowClass(hWnd, L"CabinetWClass")) {
                ((std::vector<HWND>*)lParam)->push_back(hWnd);
            }
            return TRUE;
        },
        (LPARAM)&result);
    return result;
}

// Number of File Explorer windows handled on the current thread, and the DPI
// of the last one laid out. The DirectUI drawing hooks only act on threads
// with a handled window, which leaves the desktop and other hosts alone.
thread_local int t_attachedWindows;
thread_local UINT t_dpi = 96;

////////////////////////////////////////////////////////////////////////////////
// Rounded rectangles drawn into GDI device contexts (file list selection and
// the drag-selection rectangle). A small premultiplied sample with
// antialiased corners is stretched as a nine-patch with AlphaBlend.

namespace NinePatch {

enum Style {
    kHot,
    kSelected,
    kSelectedHot,
    kSelectedInactive,
    kMarquee,
    kMarqueeBorder,
    kStyleCount,
};

struct Rgba {
    float r, g, b, a;
};

struct Resource {
    int style;
    int radius;
    int border;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ oldBitmap;
    int margin;
};

SRWLOCK g_lock = SRWLOCK_INIT;
std::vector<Resource> g_resources;
Rgba g_fill[kStyleCount];
Rgba g_border[kStyleCount];

Rgba FromColor(COLORREF color, float alpha) {
    return {GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
            GetBValue(color) / 255.0f, alpha};
}

void FreeLocked() {
    for (auto& resource : g_resources) {
        SelectObject(resource.dc, resource.oldBitmap);
        DeleteObject(resource.bitmap);
        DeleteDC(resource.dc);
    }
    g_resources.clear();
}

void UpdateColors() {
    COLORREF accent = SelectionColor();
    COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    bool dark = g_darkMode;

    // With a translucent panel, the file list is drawn over the backdrop,
    // which makes these a bit weaker; they're made a bit stronger.
    bool strong = dark;

    AcquireSRWLockExclusive(&g_lock);
    g_fill[kHot] = FromColor(neutral, strong ? 0.09f : dark ? 0.06f : 0.045f);
    g_border[kHot] = FromColor(neutral, strong ? 0.03f : 0.0f);
    g_fill[kSelected] = FromColor(accent, strong ? 0.32f : dark ? 0.26f : 0.16f);
    g_border[kSelected] = FromColor(accent, strong ? 0.5f : dark ? 0.42f : 0.36f);
    g_fill[kSelectedHot] =
        FromColor(accent, strong ? 0.38f : dark ? 0.32f : 0.21f);
    g_border[kSelectedHot] =
        FromColor(accent, strong ? 0.68f : dark ? 0.62f : 0.5f);
    g_fill[kSelectedInactive] =
        FromColor(neutral, strong ? 0.12f : dark ? 0.09f : 0.07f);
    g_border[kSelectedInactive] =
        FromColor(neutral, strong ? 0.08f : dark ? 0.08f : 0.06f);
    g_fill[kMarquee] = FromColor(accent, dark ? 0.2f : 0.14f);
    g_border[kMarquee] = FromColor(accent, 0.75f);
    g_fill[kMarqueeBorder] = FromColor(accent, 0.0f);
    g_border[kMarqueeBorder] = FromColor(accent, 0.9f);
    FreeLocked();
    ReleaseSRWLockExclusive(&g_lock);
}

void Uninitialize() {
    AcquireSRWLockExclusive(&g_lock);
    FreeLocked();
    ReleaseSRWLockExclusive(&g_lock);
}

// The sample is (2 * margin + 1) pixels square: the corners are margin pixels
// big and the middle row and column are stretched.
bool CreateResourceLocked(int style, int radius, int border, Resource* out) {
    int margin = std::max(radius, border) + 1;
    int size = 2 * margin + 1;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size;
    bmi.bmiHeader.biHeight = -size;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        return false;
    }

    const Rgba fill = g_fill[style];
    const Rgba line = g_border[style];
    auto* pixels = static_cast<BYTE*>(bits);
    float s = static_cast<float>(size);
    float r = static_cast<float>(radius);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float px = x + 0.5f;
            float py = y + 0.5f;
            float inside;
            if (r > 0 && (px < r || px > s - r) && (py < r || py > s - r)) {
                float cx = std::clamp(px, r, s - r);
                float cy = std::clamp(py, r, s - r);
                inside = r - std::hypot(px - cx, py - cy);
            } else {
                inside = std::min(std::min(px, s - px), std::min(py, s - py));
            }
            float coverage = std::clamp(inside + 0.5f, 0.0f, 1.0f);
            float t = border > 0 ? std::clamp(border - inside + 0.5f, 0.0f,
                                              1.0f)
                                 : 0.0f;
            float a = fill.a * (1 - t) + line.a * t;
            float pr = fill.r * fill.a * (1 - t) + line.r * line.a * t;
            float pg = fill.g * fill.a * (1 - t) + line.g * line.a * t;
            float pb = fill.b * fill.a * (1 - t) + line.b * line.a * t;
            BYTE* p = pixels + (y * size + x) * 4;
            p[0] = static_cast<BYTE>(std::lround(pb * coverage * 255));
            p[1] = static_cast<BYTE>(std::lround(pg * coverage * 255));
            p[2] = static_cast<BYTE>(std::lround(pr * coverage * 255));
            p[3] = static_cast<BYTE>(std::lround(a * coverage * 255));
        }
    }

    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        DeleteObject(bitmap);
        return false;
    }

    *out = {style, radius, border, dc, bitmap, SelectObject(dc, bitmap),
            margin};
    return true;
}

// Draws the style into the rectangle. Returns false if nothing was drawn.
bool Draw(HDC hdc, RECT rect, int style, int radius, const RECT* clip) {
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return true;

    int border = 1;
    AcquireSRWLockExclusive(&g_lock);

    Resource* resource = nullptr;
    for (auto& r : g_resources) {
        if (r.style == style && r.radius == radius && r.border == border) {
            resource = &r;
            break;
        }
    }
    if (!resource) {
        if (g_resources.size() > 32)
            FreeLocked();
        Resource created;
        if (!CreateResourceLocked(style, radius, border, &created)) {
            ReleaseSRWLockExclusive(&g_lock);
            return false;
        }
        g_resources.push_back(created);
        resource = &g_resources.back();
    }

    int saved = SaveDC(hdc);
    if (clip) {
        IntersectClipRect(hdc, clip->left, clip->top, clip->right,
                          clip->bottom);
    }

    HDC src = resource->dc;
    int m = resource->margin;
    int d = std::min({m, width / 2, height / 2});
    int midW = width - 2 * d;
    int midH = height - 2 * d;
    int x = rect.left;
    int y = rect.top;
    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    // Corners.
    AlphaBlend(hdc, x, y, d, d, src, 0, 0, m, m, blend);
    AlphaBlend(hdc, x + width - d, y, d, d, src, m + 1, 0, m, m, blend);
    AlphaBlend(hdc, x, y + height - d, d, d, src, 0, m + 1, m, m, blend);
    AlphaBlend(hdc, x + width - d, y + height - d, d, d, src, m + 1, m + 1,
               m, m, blend);
    // Edges.
    if (midW > 0) {
        AlphaBlend(hdc, x + d, y, midW, d, src, m, 0, 1, m, blend);
        AlphaBlend(hdc, x + d, y + height - d, midW, d, src, m, m + 1, 1, m,
                   blend);
    }
    if (midH > 0) {
        AlphaBlend(hdc, x, y + d, d, midH, src, 0, m, m, 1, blend);
        AlphaBlend(hdc, x + width - d, y + d, d, midH, src, m + 1, m, m, 1,
                   blend);
    }
    // Center.
    if (midW > 0 && midH > 0)
        AlphaBlend(hdc, x + d, y + d, midW, midH, src, m, m, 1, 1, blend);

    RestoreDC(hdc, saved);
    ReleaseSRWLockExclusive(&g_lock);
    return true;
}

}  // namespace NinePatch

////////////////////////////////////////////////////////////////////////////////
// File list hooks (uxtheme and DirectUI)

using GetThemeClass_t = HRESULT(WINAPI*)(HTHEME, LPWSTR, int);
GetThemeClass_t g_getThemeClass;

// Matches "ListView", "ItemsView::ListView", "DarkMode_ItemsView::ListView"...
bool IsThemeClass(HTHEME theme, PCWSTR expected) {
    WCHAR className[96];
    if (!g_getThemeClass ||
        FAILED(g_getThemeClass(theme, className, ARRAYSIZE(className)))) {
        return false;
    }
    size_t length = wcslen(className);
    size_t expectedLength = wcslen(expected);
    if (length < expectedLength)
        return false;
    PCWSTR tail = className + length - expectedLength;
    if (_wcsicmp(tail, expected) != 0)
        return false;
    return tail == className || (tail - className >= 2 && tail[-1] == L':');
}

int SelectionRadiusPx() {
    return MulDiv(g_settings.selectionRadius, t_dpi, 96);
}

BYTE PanelDarkAlpha();
std::atomic<COLORREF> g_viewKey{RGB(0x19, 0x19, 0x19)};
COLORREF GlassPanelColor(COLORREF key);
// Fills a rectangle with a color and an alpha (GDI fills leave the alpha at
// zero), as the file list's background is shown on glass.
bool FillGlassRect(HDC hdc, RECT rect, COLORREF color, BYTE alpha);
// Draws a scroll bar thumb as a rounded line on a glass background (see
// FillGlassRect). rect and clip are in logical coordinates.
bool DrawGlassThumb(HDC hdc,
                    RECT rect,
                    const RECT* clip,
                    bool vertical,
                    int stateId,
                    COLORREF background,
                    BYTE backgroundAlpha);

// The theme part DirectUI uses for its fading transition between the hot and
// selected states. It's square, so it's hidden when selections are rounded.
constexpr int kItemsViewTransitionPart = 3;

int SelectionRadiusPx();

// With the Mica panel style, the file list is drawn on glass, where the
// column header's opaque background would show as a dark band. Its normal
// states are replaced by a divider line; hot and pressed stay as they are.
bool TryDrawColumnHeader(HTHEME theme,
                         HDC hdc,
                         int partId,
                         int stateId,
                         const RECT* rect,
                         const RECT* clip) {
    // The columns' filter arrows (a Windows menu the Finder doesn't have,
    // drawn in the old light style): not drawn, in any state.
    if ((partId == HP_HEADERDROPDOWN || partId == HP_HEADERDROPDOWNFILTER) &&
        IsThemeClass(theme, L"Header")) {
        return true;
    }
    if (!g_darkMode)
        return false;
    // The header's background (part 0) is left out.
    bool skip = partId == 0;
    bool item = partId == HP_HEADERITEM &&
                (stateId == HIS_NORMAL || stateId == HIS_SORTEDNORMAL ||
                 stateId == HIS_ICONNORMAL || stateId == HIS_ICONSORTEDNORMAL);
    if ((!skip && !item) || !IsThemeClass(theme, L"Header"))
        return false;
    if (skip)
        return true;

    // GDI colors on glass are added to the backdrop: a dim gray shows as a
    // slightly lighter line.
    int saved = SaveDC(hdc);
    if (clip)
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);
    int inset = MulDiv(6, t_dpi, 96);
    RECT line{rect->right - 1, rect->top + inset, rect->right,
              rect->bottom - inset};
    HBRUSH brush = CreateSolidBrush(RGB(0x30, 0x30, 0x30));
    FillRect(hdc, &line, brush);
    DeleteObject(brush);
    RestoreDC(hdc, saved);
    return true;
}

bool TryDrawListItem(HTHEME theme,
                     HDC hdc,
                     int partId,
                     int stateId,
                     const RECT* rect,
                     const RECT* clip) {
    if (t_attachedWindows <= 0 || g_unloading || !hdc || !rect)
        return false;

    if (TryDrawColumnHeader(theme, hdc, partId, stateId, rect, clip))
        return true;


    // Over glass, the scroll bar's opaque tracks would show as dark bands.
    // The tracks, the corner box and the arrow buttons' normal background are
    // replaced by the file list's background, so that only the thumb (and the
    // arrows when hot or pressed) shows. With the Dark panel style, that's the
    // list's color with the panel's alpha: the scroll bar paints straight to
    // its window, so its pixels don't get the darkening of BitBlt_Hook, and
    // left empty they'd show the bare backdrop, a darker band than the list.
    // With the Mica style, the list's background is the bare backdrop, so the
    // parts are cleared to zero (fully transparent). They can't just be left
    // out: the window keeps whatever was painted there before, e.g. the light
    // track drawn while Windows was in light mode.
    // Disabled arrows, and the hover states (the mouse over the scroll bar
    // but not over the arrow), get the same background: their theme images
    // are opaque tiles, which showed as boxes at the ends of the scroll bar.
    bool arrowNormal =
        partId == SBP_ARROWBTN &&
        (stateId == ABS_UPNORMAL || stateId == ABS_DOWNNORMAL ||
         stateId == ABS_LEFTNORMAL || stateId == ABS_RIGHTNORMAL ||
         stateId == ABS_UPDISABLED || stateId == ABS_DOWNDISABLED ||
         stateId == ABS_LEFTDISABLED || stateId == ABS_RIGHTDISABLED ||
         stateId == ABS_UPHOVER || stateId == ABS_DOWNHOVER ||
         stateId == ABS_LEFTHOVER || stateId == ABS_RIGHTHOVER);
    if (g_darkMode &&
        (partId == SBP_LOWERTRACKHORZ || partId == SBP_UPPERTRACKHORZ ||
         partId == SBP_LOWERTRACKVERT || partId == SBP_UPPERTRACKVERT ||
         partId == SBP_SIZEBOX || arrowNormal) &&
        IsThemeClass(theme, L"ScrollBar")) {
        BYTE alpha = PanelDarkAlpha();
        RECT r = *rect;
        if (clip && !IntersectRect(&r, &r, clip))
            return true;
        POINT corners[2] = {{r.left, r.top}, {r.right, r.bottom}};
        LPtoDP(hdc, corners, 2);
        int saved = SaveDC(hdc);
        SetViewportOrgEx(hdc, 0, 0, nullptr);
        SetWindowOrgEx(hdc, 0, 0, nullptr);
        FillGlassRect(hdc,
                      {corners[0].x, corners[0].y, corners[1].x, corners[1].y},
                      alpha ? GlassPanelColor(g_viewKey) : 0, alpha);
        RestoreDC(hdc, saved);
        return true;
    }

    // The thumb's theme image is a thin line on an opaque dark tile, which
    // would show as a band beside it. It's drawn instead as a rounded line on
    // the same background as the tracks: thin at rest, wider while the mouse
    // is over the scroll bar, like overlay scroll bars.
    if (g_darkMode &&
        (partId == SBP_THUMBBTNVERT || partId == SBP_THUMBBTNHORZ ||
         partId == SBP_GRIPPERVERT || partId == SBP_GRIPPERHORZ) &&
        IsThemeClass(theme, L"ScrollBar")) {
        if (partId == SBP_GRIPPERVERT || partId == SBP_GRIPPERHORZ)
            return true;
        BYTE alpha = PanelDarkAlpha();
        return DrawGlassThumb(hdc, *rect, clip, partId == SBP_THUMBBTNVERT,
                              stateId,
                              alpha ? GlassPanelColor(g_viewKey) : 0,
                              alpha);
    }

    if (!g_settings.roundedSelection)
        return false;

    if (partId == kItemsViewTransitionPart &&
        IsThemeClass(theme, L"ItemsView")) {
        return true;
    }

    if (partId != LVP_LISTITEM)
        return false;

    int style;
    switch (stateId) {
        case LISS_HOT:
            style = NinePatch::kHot;
            break;
        case LISS_SELECTED:
            style = NinePatch::kSelected;
            break;
        case LISS_HOTSELECTED:
            style = NinePatch::kSelectedHot;
            break;
        case LISS_SELECTEDNOTFOCUS:
            style = NinePatch::kSelectedInactive;
            break;
        default:
            return false;
    }

    if (!IsThemeClass(theme, L"ListView"))
        return false;

    RECT r = *rect;
    int inset = std::max(1, MulDiv(1, t_dpi, 96));
    InflateRect(&r, -inset, -inset);
    return NinePatch::Draw(hdc, r, style, SelectionRadiusPx(), clip);
}

using DrawThemeBackground_t = decltype(&DrawThemeBackground);
DrawThemeBackground_t DrawThemeBackground_Original;
HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme,
                                        HDC hdc,
                                        int partId,
                                        int stateId,
                                        const RECT* rect,
                                        const RECT* clip) {
    if (TryDrawListItem(theme, hdc, partId, stateId, rect, clip))
        return S_OK;
    return DrawThemeBackground_Original(theme, hdc, partId, stateId, rect,
                                        clip);
}

using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original;
HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme,
                                          HDC hdc,
                                          int partId,
                                          int stateId,
                                          const RECT* rect,
                                          const DTBGOPTS* options) {
    const RECT* clip =
        options && (options->dwFlags & DTBG_CLIPRECT) ? &options->rcClip
                                                       : nullptr;
    if (TryDrawListItem(theme, hdc, partId, stateId, rect, clip))
        return S_OK;
    return DrawThemeBackgroundEx_Original(theme, hdc, partId, stateId, rect,
                                          options);
}

// DirectUI (dui70.dll exports).
using Element_Paint_t = void(WINAPI*)(void* element,
                                      HDC hdc,
                                      const RECT* bounds,
                                      const RECT* invalid,
                                      RECT* skipBorder,
                                      RECT* skipContent);
using Element_GetChildren_t = void*(WINAPI*)(void* element, void** value);
using Element_GetPadding_t = const RECT*(WINAPI*)(void* element, void** value);
using Element_SetPadding_t =
    HRESULT(WINAPI*)(void* element, int left, int top, int right, int bottom);
using Value_Release_t = void(WINAPI*)(void* value);

Element_Paint_t Element_Paint_Original;
Element_GetChildren_t Element_GetChildren;
Element_GetPadding_t Element_GetPadding;
Element_SetPadding_t Element_SetPadding;
Value_Release_t Value_Release;

// The vtable of ExplorerFrame's UIMarqueeSelector, the drag-selection
// rectangle. It doesn't override Element::Paint.
void* g_marqueeVtable;

void WINAPI Element_Paint_Hook(void* element,
                               HDC hdc,
                               const RECT* bounds,
                               const RECT* invalid,
                               RECT* skipBorder,
                               RECT* skipContent) {
    bool marquee = g_marqueeVtable && element && hdc && bounds &&
                   t_attachedWindows > 0 && !g_unloading &&
                   g_settings.roundedMarquee &&
                   *reinterpret_cast<void**>(element) == g_marqueeVtable;
    if (!marquee) {
        Element_Paint_Original(element, hdc, bounds, invalid, skipBorder,
                               skipContent);
        return;
    }

    // Drawn by the mod instead of DirectUI: a rounded fill and border. The
    // out rectangles, when requested, are left empty, as for an element
    // without a border or content.
    int radius = std::max(2, MulDiv(4, t_dpi, 96));
    if (skipBorder)
        SetRectEmpty(skipBorder);
    if (skipContent)
        SetRectEmpty(skipContent);
    NinePatch::Draw(hdc, *bounds, NinePatch::kMarquee, radius, nullptr);
}

// Row padding. DirectUI reads an element's padding inline while measuring it,
// so instead of hooking the getter, the rows of an ItemRowLayout (Details,
// List and Content views) get a local padding value right before the layout
// measures them. The padding a row had before is remembered for each value the
// mod set, so a change of the setting is applied to rows already padded.
namespace RowPadding {

struct RectKey {
    int l, t, r, b;
    bool operator<(RectKey const& o) const {
        return std::tie(l, t, r, b) < std::tie(o.l, o.t, o.r, o.b);
    }
    bool operator==(RectKey const& o) const {
        return l == o.l && t == o.t && r == o.r && b == o.b;
    }
};

SRWLOCK g_lock = SRWLOCK_INIT;
// The padding the mod set, and the row's own padding before it.
std::map<RectKey, RectKey> g_baseForPadded;
// Set when the mod is unloaded: the rows measured from then on get their own
// padding back (see Wh_ModBeforeUninit).
std::atomic<bool> g_restore;

RectKey Padded(RectKey base) {
    return {base.l + g_settings.itemPaddingLeft,
            base.t + g_settings.itemPaddingTop,
            base.r + g_settings.itemPaddingRight,
            base.b + g_settings.itemPaddingBottom};
}

void Apply(void* layout) {
    if (!Element_GetChildren || !Element_GetPadding || !Element_SetPadding ||
        !Value_Release) {
        return;
    }

    // The children list is read by its layout in this Windows build
    // (DirectUI's DynamicArray: a count with flags, then the items or a
    // pointer to them), which Windows doesn't document. What doesn't look
    // like a row's children (a count out of range, a misaligned pointer)
    // turns the padding off for good, instead of reading memory that isn't
    // a list.
    static std::atomic<bool> layoutUnknown;
    if (layoutUnknown)
        return;
    void* childrenValue = nullptr;
    void* children = Element_GetChildren(layout, &childrenValue);
    if (children) {
        DWORD header = *reinterpret_cast<DWORD*>(children);
        DWORD count = header & 0x0FFFFFFF;
        void** items =
            (header & 0x10000000)
                ? *reinterpret_cast<void***>(static_cast<BYTE*>(children) + 8)
                : reinterpret_cast<void**>(static_cast<BYTE*>(children) + 8);
        if (count > 1024 ||
            (reinterpret_cast<UINT_PTR>(items) & (sizeof(void*) - 1)) != 0) {
            if (!layoutUnknown.exchange(true)) {
                Wh_Log(L"Unexpected row layout (%08X): row padding is off",
                       header);
            }
            count = 0;
        }
        for (DWORD i = 0; items && i < count; i++) {
            void* element = items[i];
            if (!element)
                continue;

            void* paddingValue = nullptr;
            const RECT* padding = Element_GetPadding(element, &paddingValue);
            RectKey current = padding ? RectKey{padding->left, padding->top,
                                                padding->right, padding->bottom}
                                      : RectKey{0, 0, 0, 0};
            if (paddingValue)
                Value_Release(paddingValue);

            RectKey want;
            AcquireSRWLockExclusive(&g_lock);
            auto it = g_baseForPadded.find(current);
            RectKey base = it != g_baseForPadded.end() ? it->second : current;
            want = g_restore ? base : Padded(base);
            if (!g_restore && !(want == base)) {
                auto known = g_baseForPadded.find(want);
                if (known == g_baseForPadded.end() || !(known->second == base)) {
                    if (g_baseForPadded.size() < 256) {
                        g_baseForPadded[want] = base;
                    } else {
                        // A padding that can't be recorded isn't applied:
                        // the next measure would take it for the row's own
                        // and pad the row again, making it taller each time.
                        want = current;
                    }
                }
            }
            ReleaseSRWLockExclusive(&g_lock);

            if (!(want == current))
                Element_SetPadding(element, want.l, want.t, want.r, want.b);
        }
    }
    if (childrenValue)
        Value_Release(childrenValue);
}

}  // namespace RowPadding

using ItemRowLayout_SelfLayoutUpdateDesiredSize_t =
    SIZE*(WINAPI*)(void* pThis, SIZE* result, int cx, int cy, void* surface);
ItemRowLayout_SelfLayoutUpdateDesiredSize_t
    ItemRowLayout_SelfLayoutUpdateDesiredSize_Original;
SIZE* WINAPI ItemRowLayout_SelfLayoutUpdateDesiredSize_Hook(void* pThis,
                                                            SIZE* result,
                                                            int cx,
                                                            int cy,
                                                            void* surface) {
    if (pThis &&
        (RowPadding::g_restore || (t_attachedWindows > 0 && !g_unloading))) {
        RowPadding::Apply(pThis);
    }
    return ItemRowLayout_SelfLayoutUpdateDesiredSize_Original(pThis, result, cx,
                                                              cy, surface);
}

// Horizontal row padding. In the Details view the cells of a row are placed
// at the positions of the header's columns, so a row's left and right padding
// doesn't move them. Instead, while an ItemRowLayout which stacks its rows
// vertically lays them out, each row is placed further left by the left
// padding (its width already includes both paddings, from the padding set
// above): the cells stay under their columns and the row - its hover and
// selection - reaches past them on both sides.
using ItemLayout_GetVirtualDirection_t = int(WINAPI*)(void* pThis);
ItemLayout_GetVirtualDirection_t ItemLayout_GetVirtualDirection;

using Layout_UpdateLayoutRect_t = void(WINAPI*)(void* container,
                                                int cxContainer,
                                                int cyContainer,
                                                void* child,
                                                int x,
                                                int y,
                                                int cx,
                                                int cy);
Layout_UpdateLayoutRect_t Layout_UpdateLayoutRect_Original;

thread_local void* t_rowLayoutInDoLayout;
// File Explorer's inset before the first cell's icon, in DIPs.
constexpr int kRowEndInset = 4;

void WINAPI Layout_UpdateLayoutRect_Hook(void* container,
                                         int cxContainer,
                                         int cyContainer,
                                         void* child,
                                         int x,
                                         int y,
                                         int cx,
                                         int cy) {
    if (container && container == t_rowLayoutInDoLayout && x == 0) {
        int left = g_settings.itemPaddingLeft;
        int right = g_settings.itemPaddingRight;
        // A row as wide as the list (no item width) doesn't include the
        // padding: it's widened by it.
        if (cx >= cxContainer) {
            cx += left + right;
        } else {
            // The first cell has an inset of its own before its icon, the
            // last one none after its text (Size is right aligned): the row
            // reaches that much further right, so both ends look the same.
            cx += MulDiv(kRowEndInset, t_dpi, 96);
        }
        x -= left;
    }
    Layout_UpdateLayoutRect_Original(container, cxContainer, cyContainer, child,
                                     x, y, cx, cy);
}

using ItemRowLayout_SelfLayoutDoLayout_t = void(WINAPI*)(void* pThis,
                                                         int cx,
                                                         int cy);
ItemRowLayout_SelfLayoutDoLayout_t ItemRowLayout_SelfLayoutDoLayout_Original;
void WINAPI ItemRowLayout_SelfLayoutDoLayout_Hook(void* pThis, int cx, int cy) {
    // Direction 1 places the items in columns (the List view); the others
    // stack rows from the top.
    bool apply = t_attachedWindows > 0 && !g_unloading && pThis &&
                 Layout_UpdateLayoutRect_Original &&
                 ItemLayout_GetVirtualDirection &&
                 (g_settings.itemPaddingLeft != 0 || g_settings.itemPaddingRight != 0) &&
                 ItemLayout_GetVirtualDirection(pThis) != 1;
    void* previous = t_rowLayoutInDoLayout;
    t_rowLayoutInDoLayout = apply ? pThis : nullptr;
    ItemRowLayout_SelfLayoutDoLayout_Original(pThis, cx, cy);
    t_rowLayoutInDoLayout = previous;
}

////////////////////////////////////////////////////////////////////////////////
// Rendering resources shared by all windows

winrt::com_ptr<ID2D1Factory> g_d2dFactory;
winrt::com_ptr<IDWriteFactory> g_dwriteFactory;
winrt::com_ptr<IDWriteRenderingParams> g_textParams;

// The mod's text is drawn on transparent pixels (over Mica), so without
// ClearType: grayscale antialiasing. The default natural rendering spreads
// the stems and the baseline over two gray pixels (blurry next to File
// Explorer's ClearType text); GDI classic rendering puts them on whole
// pixels but thin and gray (pixelated). Natural symmetric rendering with the
// glyphs fitted to the pixel grid vertically keeps the baseline and the
// horizontal strokes sharp and the curves smooth, and a higher grayscale
// contrast gives the stems their full color, like WinUI's text.
// Made once, in InitRendering, before any window draws.
void CreateTextParams() {
    if (!g_textParams && g_dwriteFactory) {
        winrt::com_ptr<IDWriteRenderingParams> defaults;
        g_dwriteFactory->CreateRenderingParams(defaults.put());
        float gamma = defaults ? defaults->GetGamma() : 1.8f;
        float contrast = defaults ? defaults->GetEnhancedContrast() : 0.5f;
        if (auto factory2 = g_dwriteFactory.try_as<IDWriteFactory2>()) {
            winrt::com_ptr<IDWriteRenderingParams2> params;
            if (SUCCEEDED(factory2->CreateCustomRenderingParams(
                    gamma, std::max(contrast, 1.0f), 1.0f, 0.0f,
                    DWRITE_PIXEL_GEOMETRY_FLAT,
                    DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC,
                    DWRITE_GRID_FIT_MODE_ENABLED, params.put()))) {
                g_textParams.copy_from(params.get());
            }
        }
        if (!g_textParams) {
            g_dwriteFactory->CreateCustomRenderingParams(
                gamma, contrast, 0.0f, DWRITE_PIXEL_GEOMETRY_FLAT,
                DWRITE_RENDERING_MODE_GDI_CLASSIC, g_textParams.put());
        }
    }
}

void SetCrispText(ID2D1RenderTarget* rt) {
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    if (g_textParams)
        rt->SetTextRenderingParams(g_textParams.get());
}

struct TextFormats {
    winrt::com_ptr<IDWriteTextFormat> label;     // 13, left
    winrt::com_ptr<IDWriteTextFormat> header;    // 13 semibold, left
    winrt::com_ptr<IDWriteTextFormat> tile;      // 12, centered
    winrt::com_ptr<IDWriteTextFormat> status;    // 12, left
    winrt::com_ptr<IDWriteTextFormat> statusCenter;  // 12, centered
    winrt::com_ptr<IDWriteTextFormat> finderHeader;  // 11 semibold, left
    winrt::com_ptr<IDWriteTextFormat> center;    // 13, centered
    winrt::com_ptr<IDWriteTextFormat> title;     // 22 semibold, left
    winrt::com_ptr<IDWriteTextFormat> section;   // 14 semibold, left
    winrt::com_ptr<IDWriteTextFormat> icon12;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon14;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon16;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon18;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> icon32;    // glyphs
    winrt::com_ptr<IDWriteTextFormat> chevron;   // glyphs
    winrt::com_ptr<IDWriteTextFormat> address;   // 14, left
    // The single-tab title, the path menu and Quick Look.
    winrt::com_ptr<IDWriteTextFormat> finderTitle;    // 15 bold display, left
    winrt::com_ptr<IDWriteTextFormat> semibold13Center;
    winrt::com_ptr<IDWriteTextFormat> center12;
    winrt::com_ptr<IDWriteTextFormat> icon11;
    winrt::com_ptr<IDWriteTextFormat> cardName;  // 18 semibold display, left
    winrt::com_ptr<IDWriteInlineObject> ellipsis;
} g_text;

PCWSTR IconFontFamily() {
    static PCWSTR family = []() -> PCWSTR {
        winrt::com_ptr<IDWriteFontCollection> fonts;
        if (g_dwriteFactory &&
            SUCCEEDED(g_dwriteFactory->GetSystemFontCollection(fonts.put(),
                                                               FALSE))) {
            UINT32 index;
            BOOL exists = FALSE;
            if (SUCCEEDED(fonts->FindFamilyName(L"Segoe Fluent Icons", &index,
                                                &exists)) &&
                exists) {
                return L"Segoe Fluent Icons";
            }
        }
        return L"Segoe MDL2 Assets";
    }();
    return family;
}

winrt::com_ptr<IDWriteTextFormat> CreateFormat(PCWSTR family,
                                               float size,
                                               DWRITE_FONT_WEIGHT weight,
                                               DWRITE_TEXT_ALIGNMENT align) {
    winrt::com_ptr<IDWriteTextFormat> format;
    if (FAILED(g_dwriteFactory->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", format.put()))) {
        return nullptr;
    }
    format->SetTextAlignment(align);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    if (g_text.ellipsis) {
        DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
        format->SetTrimming(&trimming, g_text.ellipsis.get());
    }
    return format;
}

bool InitRendering() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
                                 g_d2dFactory.put()))) {
        return false;
    }
    if (FAILED(DWriteCreateFactory(
            DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
            reinterpret_cast<IUnknown**>(g_dwriteFactory.put())))) {
        return false;
    }
    CreateTextParams();

    PCWSTR uiFont = L"Segoe UI Variable Text";
    auto base = CreateFormat(uiFont, 14, DWRITE_FONT_WEIGHT_NORMAL,
                             DWRITE_TEXT_ALIGNMENT_LEADING);
    if (!base)
        return false;
    g_dwriteFactory->CreateEllipsisTrimmingSign(base.get(),
                                                g_text.ellipsis.put());
    // Created again, now with the ellipsis.
    g_text.address = CreateFormat(uiFont, 14, DWRITE_FONT_WEIGHT_NORMAL,
                                  DWRITE_TEXT_ALIGNMENT_LEADING);

    auto icon = [](float size) {
        return CreateFormat(IconFontFamily(), size, DWRITE_FONT_WEIGHT_NORMAL,
                            DWRITE_TEXT_ALIGNMENT_CENTER);
    };
    g_text.label = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_NORMAL,
                                DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.header = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                 DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.tile = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                               DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.status = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.statusCenter = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                                       DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.finderHeader = CreateFormat(uiFont, 11, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                       DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.center = CreateFormat(uiFont, 13, DWRITE_FONT_WEIGHT_NORMAL,
                                 DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.title = CreateFormat(L"Segoe UI Variable Display", 22,
                                DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.section = CreateFormat(uiFont, 14, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                  DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.icon12 = icon(12);
    g_text.icon14 = icon(14);
    g_text.icon16 = icon(16);
    g_text.icon18 = icon(18);
    g_text.icon32 = icon(32);
    g_text.chevron = icon(10);
    g_text.finderTitle =
        CreateFormat(L"Segoe UI Variable Display", 15, DWRITE_FONT_WEIGHT_BOLD,
                     DWRITE_TEXT_ALIGNMENT_LEADING);
    g_text.semibold13Center = CreateFormat(uiFont, 13,
                                           DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                           DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.center12 = CreateFormat(uiFont, 12, DWRITE_FONT_WEIGHT_NORMAL,
                                   DWRITE_TEXT_ALIGNMENT_CENTER);
    g_text.icon11 = icon(11);
    g_text.cardName = CreateFormat(L"Segoe UI Variable Display", 18,
                                   DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                   DWRITE_TEXT_ALIGNMENT_LEADING);
    return g_text.label && g_text.header && g_text.tile && g_text.status &&
           g_text.center && g_text.title && g_text.section && g_text.icon14 &&
           g_text.icon16 && g_text.icon18 && g_text.icon32 && g_text.chevron &&
           g_text.address && g_text.icon12 && g_text.statusCenter &&
           g_text.finderHeader;
}

void UninitRendering() {
    g_text = {};
    g_textParams = nullptr;
    g_dwriteFactory = nullptr;
    g_d2dFactory = nullptr;
}

D2D1_COLOR_F ColorF(COLORREF color, float alpha = 1.0f) {
    return D2D1::ColorF(GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
                        GetBValue(color) / 255.0f, alpha);
}

D2D1_COLOR_F ColorF(UINT32 rgb, float alpha = 1.0f) {
    return D2D1::ColorF(((rgb >> 16) & 0xFF) / 255.0f,
                        ((rgb >> 8) & 0xFF) / 255.0f, (rgb & 0xFF) / 255.0f,
                        alpha);
}

struct Palette {
    D2D1_COLOR_F text;
    D2D1_COLOR_F textSecondary;
    D2D1_COLOR_F hover;
    D2D1_COLOR_F pressed;
    D2D1_COLOR_F selectedFill;
    D2D1_COLOR_F selectedBorder;
    D2D1_COLOR_F separator;
    D2D1_COLOR_F panel;
    D2D1_COLOR_F dropFill;
    D2D1_COLOR_F dropBorder;
    D2D1_COLOR_F tint;
    D2D1_COLOR_F card;
    D2D1_COLOR_F accent;
};

Palette GetPalette() {
    bool dark = g_darkMode;
    COLORREF neutral = dark ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    Palette p;
    p.text = ColorF(neutral, dark ? 1.0f : 0.9f);
    p.textSecondary = ColorF(neutral, dark ? 0.6f : 0.6f);
    p.hover = ColorF(neutral, dark ? 0.055f : 0.045f);
    p.pressed = ColorF(neutral, dark ? 0.035f : 0.03f);
    p.selectedFill = ColorF(neutral, dark ? 0.075f : 0.06f);
    p.selectedBorder = ColorF(neutral, dark ? 0.07f : 0.06f);
    p.separator = ColorF(neutral, dark ? 0.09f : 0.1f);
    p.panel = ColorF(PanelColor());
    BackdropTintColor tint = BackdropTint();
    p.tint = ColorF(tint.color, tint.alpha);
    p.card = dark ? ColorF(neutral, 0.05f)
                  : ColorF(RGB(0xFF, 0xFF, 0xFF), 0.6f);
    p.accent = ColorF(SelectionColor());
    p.dropFill = ColorF(SelectionColor(), 0.16f);
    p.dropBorder = ColorF(SelectionColor(), 0.6f);
    return p;
}

////////////////////////////////////////////////////////////////////////////////
// Sidebar data

struct SideItem {
    std::wstring name;
    std::wstring parsing;
    PIDLIST_ABSOLUTE pidl = nullptr;
    HICON icon = nullptr;
    PCWSTR glyph = nullptr;
    UINT32 glyphColor = 0;
    // OneDrive, Network or Linux, listed after the drives in Locations.
    bool place = false;
    // Of these, OneDrive: listed in Cloud Storage. Known by where it comes
    // from, not by its name, which newer versions show as "Name - Personal".
    bool cloud = false;
    // A drive that can be ejected (USB, SD card, disc): an eject button in
    // the sidebar, like the Finder's.
    bool ejectable = false;
};

void FreeItems(std::vector<SideItem>& items) {
    for (auto& item : items) {
        if (item.pidl)
            ILFree(item.pidl);
        if (item.icon)
            DestroyIcon(item.icon);
    }
    items.clear();
}

struct SideData {
    std::vector<SideItem> favorites;
    std::vector<SideItem> drives;
};

struct KnownFolderGlyph {
    const KNOWNFOLDERID* id;
    PCWSTR glyph;
    UINT32 color;
};

const KnownFolderGlyph kKnownFolderGlyphs[] = {
    {&FOLDERID_Desktop, L"\uE7F4", 0x4CC2FF},
    {&FOLDERID_Downloads, L"\uE896", 0x6CCB5F},
    {&FOLDERID_Documents, L"\uE8A5", 0x7AA7FF},
    {&FOLDERID_Pictures, L"\uEB9F", 0xC890F0},
    {&FOLDERID_Videos, L"\uE714", 0xF5739A},
    {&FOLDERID_Music, L"\uE8D6", 0xFF9C5A},
};

HICON GetPidlIcon(PCIDLIST_ABSOLUTE pidl) {
    SHFILEINFOW info{};
    if (!SHGetFileInfoW(reinterpret_cast<PCWSTR>(pidl), 0, &info,
                        sizeof(info),
                        SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON)) {
        return nullptr;
    }
    return info.hIcon;
}

std::wstring GetPidlName(PCIDLIST_ABSOLUTE pidl, SIGDN type) {
    std::wstring result;
    PWSTR name = nullptr;
    if (SUCCEEDED(SHGetNameFromIDList(pidl, type, &name)) && name) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

void LoadFavorites(std::vector<SideItem>& favorites) {
    // The Frequent Places folder lists the pinned folders first, followed by
    // the frequently used ones; only pinned items are shown.
    PIDLIST_ABSOLUTE folderPidl = nullptr;
    if (FAILED(SHParseDisplayName(
            L"shell:::{3936E9E4-D92C-4EEE-A85A-BC16D5EA0819}", nullptr,
            &folderPidl, 0, nullptr))) {
        return;
    }

    winrt::com_ptr<IShellFolder> folder;
    HRESULT hr = SHBindToObject(nullptr, folderPidl, nullptr,
                                IID_PPV_ARGS(folder.put()));
    winrt::com_ptr<IEnumIDList> enumerator;
    if (SUCCEEDED(hr)) {
        hr = folder->EnumObjects(nullptr, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
                                 enumerator.put());
    }
    if (FAILED(hr) || !enumerator) {
        ILFree(folderPidl);
        return;
    }

    PROPERTYKEY isPinnedKey{};
    bool haveIsPinned =
        SUCCEEDED(PSGetPropertyKeyFromName(L"System.Home.IsPinned",
                                           &isPinnedKey));

    std::vector<std::pair<std::wstring, std::wstring>> knownPaths;
    for (auto const& known : kKnownFolderGlyphs) {
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(*known.id, KF_FLAG_DEFAULT, nullptr,
                                           &path)) &&
            path) {
            knownPaths.push_back({path, known.glyph});
            CoTaskMemFree(path);
        } else {
            knownPaths.push_back({L"", known.glyph});
        }
    }

    PITEMID_CHILD child = nullptr;
    while (favorites.size() < 48 && enumerator->Next(1, &child, nullptr) == S_OK) {
        PIDLIST_ABSOLUTE pidl = ILCombine(folderPidl, child);
        CoTaskMemFree(child);
        if (!pidl)
            continue;

        winrt::com_ptr<IShellItem2> item;
        if (FAILED(SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put())))) {
            ILFree(pidl);
            continue;
        }

        if (haveIsPinned) {
            BOOL pinned = FALSE;
            if (SUCCEEDED(item->GetBool(isPinnedKey, &pinned)) && !pinned) {
                ILFree(pidl);
                continue;
            }
        }

        // Use the target's own ID list, so that navigating and context menus
        // act on the folder itself rather than on the Quick access entry.
        SideItem side;
        side.name = GetPidlName(pidl, SIGDN_NORMALDISPLAY);
        side.parsing = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
        PIDLIST_ABSOLUTE target = nullptr;
        if (!side.parsing.empty() &&
            SUCCEEDED(SHParseDisplayName(side.parsing.c_str(), nullptr,
                                         &target, 0, nullptr)) &&
            target) {
            ILFree(pidl);
            side.pidl = target;
        } else {
            side.pidl = pidl;
        }

        for (size_t i = 0; i < knownPaths.size(); i++) {
            if (!knownPaths[i].first.empty() &&
                _wcsicmp(knownPaths[i].first.c_str(), side.parsing.c_str()) ==
                    0) {
                side.glyph = kKnownFolderGlyphs[i].glyph;
                side.glyphColor = kKnownFolderGlyphs[i].color;
                break;
            }
        }
        // The shell icon is loaded for special folders too.
        side.icon = GetPidlIcon(side.pidl);

        favorites.push_back(std::move(side));
    }

    ILFree(folderPidl);
}


// OneDrive, Network and the other devices, shown after This PC when turned
// on (and there: OneDrive set up).
void LoadPlaces(std::vector<SideItem>& drives,
                bool oneDrive,
                bool network,
                bool otherDevices) {
    auto add = [&](PIDLIST_ABSOLUTE pidl, bool cloud = false) {
        if (!pidl)
            return;
        SideItem item;
        item.cloud = cloud;
        item.pidl = pidl;
        item.parsing = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
        item.name = GetPidlName(pidl, SIGDN_NORMALDISPLAY);
        item.icon = GetPidlIcon(pidl);
        item.place = true;
        // A location that doesn't resolve (OneDrive uninstalled, its shell
        // folder left registered) shows its CLSID as its name: skipped.
        if (item.name.empty() || item.name.rfind(L"::", 0) == 0 ||
            item.name.rfind(L"{", 0) == 0) {
            ILFree(pidl);
            if (item.icon)
                DestroyIcon(item.icon);
            return;
        }
        drives.push_back(std::move(item));
    };
    auto known = [](KNOWNFOLDERID const& id) -> PIDLIST_ABSOLUTE {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (FAILED(SHGetKnownFolderIDList(id, 0, nullptr, &pidl)))
            return nullptr;
        return pidl;
    };
    if (oneDrive) {
        // OneDrive's own root (its name and cloud icon), only while OneDrive
        // is installed and has a folder: after it's uninstalled the root
        // doesn't resolve (skipped by `add`) even if the folder is left.
        PWSTR path = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_SkyDrive, 0, nullptr,
                                           &path)) &&
            path && *path && PathIsDirectoryW(path)) {
            add(known(FOLDERID_SkyDrive), true);
        }
        CoTaskMemFree(path);
    }
    if (network)
        add(known(FOLDERID_NetworkFolder));
    if (otherDevices) {
        // The other roots of File Explorer's navigation pane: the desktop's
        // items enumerated for it, the shell folders among them (Linux, a
        // phone from Phone Link, cloud storage providers, ...), without the
        // ones the sidebar shows otherwise or File Explorer's own.
        static PCWSTR const kSkipped[] = {
            L"20D04FE0-3AEA-1069-A2D8-08002B30309D",  // This PC
            L"F02C1A0D-BE21-4350-88B0-7367FC96EF3C",  // Network
            L"208D2C60-3AEA-1069-A2D7-08002B30309D",  // Network (old)
            L"018D5C66-4533-4307-9B53-224DE2ED1FE6",  // OneDrive
            L"F874310E-B6B7-47DC-BC84-B9E6B38F5903",  // Home
            L"E88865EA-0E1C-4E20-9AA6-EDCD0212C87C",  // Gallery
            L"679F85CB-0220-4080-B29B-5540CC05AAB6",  // Quick access
            L"031E4825-7B94-4DC3-B131-E946B44C8DD5",  // Libraries
            L"645FF040-5081-101B-9F08-00AA002F954E",  // Recycle Bin
            L"26EE0668-A00A-44D7-9371-BEB064C98683",  // Control Panel
            L"21EC2020-3AEA-1069-A2DD-08002B30309D",  // All Control Panel items
            L"59031A47-3F72-44A7-89C5-5595FE6B30EE",  // User files
            L"5399E694-6CE5-4D6C-8FCE-1D8870FDCBA0",  // Control Panel (home)
            L"4336A54D-038B-4685-AB02-99BB52D3FB8B",  // Public
        };
        winrt::com_ptr<IShellFolder> desktop;
        winrt::com_ptr<IEnumIDList> items;
        if (SUCCEEDED(SHGetDesktopFolder(desktop.put())) &&
            SUCCEEDED(desktop->EnumObjects(
                nullptr, SHCONTF_FOLDERS | SHCONTF_NAVIGATION_ENUM,
                items.put())) &&
            items) {
            PITEMID_CHILD child = nullptr;
            while (!g_unloading && items->Next(1, &child, nullptr) == S_OK) {
                PIDLIST_ABSOLUTE pidl =
                    reinterpret_cast<PIDLIST_ABSOLUTE>(ILClone(child));
                CoTaskMemFree(child);
                if (!pidl)
                    continue;
                std::wstring parsing =
                    GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
                bool keep = parsing.rfind(L"::{", 0) == 0;
                for (PCWSTR clsid : kSkipped) {
                    if (keep && _wcsnicmp(parsing.c_str() + 3, clsid,
                                          wcslen(clsid)) == 0) {
                        keep = false;
                    }
                }
                // OneDrive for work or school accounts (a root per account),
                // shown with the OneDrive setting instead.
                if (keep) {
                    std::wstring name = GetPidlName(pidl, SIGDN_NORMALDISPLAY);
                    if (name.rfind(L"OneDrive", 0) == 0)
                        keep = false;
                }
                if (keep)
                    add(pidl);
                else
                    ILFree(pidl);
            }
        }
    }
}

// Removable drives and discs, and fixed disks on USB, FireWire or a card
// reader (which Windows reports as fixed); never the Windows drive. Runs on
// the loading thread: asking the disk's bus can take a moment.
bool IsEjectableDrive(PCWSTR root, UINT type) {
    if (type == DRIVE_REMOVABLE || type == DRIVE_CDROM)
        return true;
    if (type != DRIVE_FIXED)
        return false;
    WCHAR windows[MAX_PATH];
    if (GetWindowsDirectoryW(windows, ARRAYSIZE(windows)) &&
        towupper(windows[0]) == towupper(root[0])) {
        return false;
    }
    WCHAR device[] = {L'\\', L'\\', L'.', L'\\', root[0], L':', 0};
    HANDLE volume =
        CreateFileW(device, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                    OPEN_EXISTING, 0, nullptr);
    if (volume == INVALID_HANDLE_VALUE)
        return false;
    STORAGE_PROPERTY_QUERY query{};
    query.PropertyId = StorageDeviceProperty;
    query.QueryType = PropertyStandardQuery;
    alignas(8) BYTE buffer[1024] = {};
    DWORD returned = 0;
    bool external = false;
    if (DeviceIoControl(volume, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                        sizeof(query), buffer, sizeof(buffer), &returned,
                        nullptr) &&
        returned >= offsetof(STORAGE_DEVICE_DESCRIPTOR, BusType) +
                        sizeof(STORAGE_BUS_TYPE)) {
        auto* descriptor =
            reinterpret_cast<STORAGE_DEVICE_DESCRIPTOR*>(buffer);
        external = descriptor->RemovableMedia ||
                   descriptor->BusType == BusTypeUsb ||
                   descriptor->BusType == BusType1394 ||
                   descriptor->BusType == BusTypeSd ||
                   descriptor->BusType == BusTypeMmc;
    }
    CloseHandle(volume);
    return external;
}

void LoadDrives(std::vector<SideItem>& drives, bool userFolder) {
    // The user, above the drives: opens the profile folder.
    PIDLIST_ABSOLUTE profile = nullptr;
    if (userFolder &&
        SUCCEEDED(SHGetKnownFolderIDList(FOLDERID_Profile, 0, nullptr,
                                         &profile)) &&
        profile) {
        SideItem item;
        item.pidl = profile;
        item.parsing = GetPidlName(profile, SIGDN_DESKTOPABSOLUTEPARSING);
        WCHAR user[257] = {};
        DWORD length = ARRAYSIZE(user);
        if (GetUserNameW(user, &length) && user[0])
            item.name = user;
        else
            item.name = GetPidlName(profile, SIGDN_NORMALDISPLAY);
        item.glyph = L"\uE77B";
        item.glyphColor = 0xC890F0;
        item.icon = GetPidlIcon(profile);
        drives.push_back(std::move(item));
    }

    DWORD mask = GetLogicalDrives();
    for (int i = 0; i < 26; i++) {
        if (!(mask & (1u << i)))
            continue;
        WCHAR root[] = {static_cast<WCHAR>(L'A' + i), L':', L'\\', 0};
        UINT type = GetDriveTypeW(root);
        if (type == DRIVE_NO_ROOT_DIR || type == DRIVE_UNKNOWN)
            continue;

        SideItem drive;
        drive.parsing = root;
        drive.pidl = ILCreateFromPathW(root);
        if (!drive.pidl)
            continue;
        drive.name = GetPidlName(drive.pidl, SIGDN_NORMALDISPLAY);
        if (drive.name.empty())
            drive.name = root;
        drive.icon = GetPidlIcon(drive.pidl);
        drive.ejectable = IsEjectableDrive(root, type);
        drives.push_back(std::move(drive));
    }
}

// Worker threads (sidebar data, which can block on slow drives, downloads,
// launches): every handle is kept, so that unloading waits for all of them
// to leave the module's code (WaitForWorkerThreads).
std::mutex g_workerThreadsMutex;
std::vector<HANDLE> g_workerThreads;

// Starts a tracked worker thread; returns false if it couldn't be started.
bool StartWorkerThread(LPTHREAD_START_ROUTINE proc, LPVOID param) {
    std::lock_guard<std::mutex> lock(g_workerThreadsMutex);
    // None once the mod is unloading: WaitForWorkerThreads may have run.
    if (g_unloading)
        return false;
    // Handles of finished threads are closed as new ones start.
    std::erase_if(g_workerThreads, [](HANDLE thread) {
        if (WaitForSingleObject(thread, 0) != WAIT_OBJECT_0)
            return false;
        CloseHandle(thread);
        return true;
    });
    HANDLE thread = CreateThread(nullptr, 0, proc, param, 0, nullptr);
    if (!thread)
        return false;
    g_workerThreads.push_back(thread);
    return true;
}

// Held while a tag's file is written, so that unloading doesn't cancel it half
// way.
std::mutex g_fileWriteMutex;

// Called on unload, with g_unloading set: waits until every worker thread
// has exited. Threads started meanwhile are waited for too.
void WaitForWorkerThreads() {
    // For CoCancelCall.
    HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    for (;;) {
        std::vector<HANDLE> threads;
        {
            std::lock_guard<std::mutex> lock(g_workerThreadsMutex);
            threads.swap(g_workerThreads);
        }
        if (threads.empty())
            break;
        for (HANDLE thread : threads) {
            // Still running after a moment: blocked in file I/O, as on a
            // network share that stopped answering. The I/O is cancelled
            // (again each second) and fails like any other; the work stops
            // early anyway once g_unloading is set. Or in a call to a preview
            // handler that hangs, which is cancelled likewise (PreviewThread
            // allows it).
            if (WaitForSingleObject(thread, 250) == WAIT_TIMEOUT) {
                do {
                    if (std::unique_lock write(g_fileWriteMutex,
                                               std::try_to_lock);
                        write) {
                        CancelSynchronousIo(thread);
                    }
                    CoCancelCall(GetThreadId(thread), 0);
                } while (WaitForSingleObject(thread, 1000) == WAIT_TIMEOUT);
            }
            CloseHandle(thread);
        }
    }
    if (SUCCEEDED(co))
        CoUninitialize();
}


////////////////////////////////////////////////////////////////////////////////
// Window state

constexpr WCHAR kOverlayClassName[] = L"MacOSFinderExplorer_" WH_MOD_ID;
ATOM g_overlayAtom;  // The sidebar window's class.
constexpr UINT kMsgRelayout = WM_APP + 1;
constexpr UINT kMsgSideData = WM_APP + 2;
constexpr UINT kMsgFavoritesChanged = WM_APP + 5;
constexpr UINT kMsgFavoritesReordered = WM_APP + 7;
// The shell's notification of a drive added, removed or changed
// (SHChangeNotifyRegister): the drives are loaded again.
constexpr UINT kMsgDrivesChanged = WM_APP + 17;
// The size of the selected folders, counted by FolderSizeThread (wParam: the
// job's number, kFolderSizeDone set when finished; lParam: bytes so far).
constexpr UINT kMsgFolderSize = WM_APP + 30;
constexpr WPARAM kFolderSizeDone = 0x80000000;
// With kFolderSizeDone: counting stopped at kFolderSizeMaxItems or
// kFolderSizeMaxMs (a whole system or user folder), so there's no size.
constexpr WPARAM kFolderSizeTooBig = 0x40000000;
constexpr ULONGLONG kFolderSizeMaxItems = 250000;
constexpr ULONGLONG kFolderSizeMaxMs = 15000;
// The free space of the folder's drive, asked by FreeSpaceThread.
constexpr UINT kMsgFreeSpace = WM_APP + 31;

// A free space request: filled in on a worker thread, read by the window.
struct FreeSpaceJob {
    HWND overlay = nullptr;
    std::wstring path;
    std::mutex mutex;
    bool done = false;
    std::wstring text;
};
constexpr UINT_PTR kTimerTick = 1;
constexpr UINT_PTR kTimerUnnudge = 2;
constexpr UINT_PTR kTimerReloadFavorites = 3;
// Starts renaming the item New Folder or New Text Document (More menu) made.
constexpr UINT_PTR kTimerEditNewItem = 4;
// Single window: a folder of a window that was closed, opened in a new tab
// (lParam: PIDLIST_ABSOLUTE, freed by the receiver), and the timer waiting
// for the new tab.
constexpr UINT kMsgOpenInTab = WM_APP + 11;
// After the active tab changes: File Explorer resets the command bar's
// background, which is styled again right away instead of on the next tick.
constexpr UINT_PTR kTimerSettle = 7;
// Follows the mouse over the caption buttons (UpdateCaptionTint).
constexpr UINT_PTR kTimerCaption = 8;
// Asks File Explorer for the header's height again after XAML laid out a
// change of the header's rows (ScheduleHeaderHeight).
constexpr UINT_PTR kTimerHeaderHeight = 9;
// Right after a click or a key in the window: the current folder, the
// sidebar's highlight, the toolbar and the navigation buttons are checked
// every 40 ms for a moment, instead of only on the next tick (300 ms).
constexpr UINT_PTR kTimerQuick = 12;
// A click on the folder's name opens its path menu once the double-click time
// has passed without a second click (a double-click zooms the window).
constexpr UINT_PTR kTimerTitleClick = 13;
constexpr UINT kMsgGetShellBrowser = WM_USER + 7;

// Width of the collapsed sidebar, and room made left of the tabs for the
// sidebar button, in DIPs.
constexpr int kRailWidth = 52;
constexpr int kToggleSize = 34;
constexpr int kTabNavButtonW = 32;  // A navigation button in the tab row.
constexpr double kTabsShift = 48;

// Finder look, in DIPs: the macOS window buttons at the left of the tab row,
// and the Finder toolbar at its right (four pills: 134 + 50 + 116 + 30, with
// gaps of 8).
constexpr int kTrafficLeftDip = 14;
constexpr int kTrafficDotDip = 12;
constexpr int kTrafficGapDip = 8;
constexpr int kTrafficWidthDip = 3 * kTrafficDotDip + 2 * kTrafficGapDip;
constexpr int kFinderBarWidthDip = 392;
// The Tags button's part of it, which goes with the tags (g_tagsEnabled).
constexpr int kFinderTagButtonDip = 36;
// The tab row is made this much taller (half above, half below the tabs),
// so that the tabs line up with the taller pills.
constexpr int kFinderTabRowExtraDip = 10;
// The search pill: closed (a round button) and open (the search field).
constexpr int kSearchClosedDip = 34;
constexpr int kSearchOpenDip = 240;
// The magnifier's part of the open search pill.
constexpr int kSearchIconDip = 30;
// The Finder's back / forward pill: two buttons, a divider, and 1 DIP of
// border and 2 of padding on each side.
constexpr int kFinderNavButtonDip = 34;
constexpr int kFinderNavPillDip = 2 * kFinderNavButtonDip + 1 + 6;
constexpr int kFinderBarHeightDip = 34;
// The icon size slider of the Finder status bar.
// From 48: smaller, File Explorer switches to its Small icons view (names
// beside the icons), which the Finder's icon view doesn't have.
constexpr int kSliderMinIcon = 48;
constexpr int kSliderMaxIcon = 256;
// A command of the Finder toolbar (wParam: XamlCommand), run outside of the
// XAML click.
constexpr UINT kMsgFinderCommand = WM_APP + 40;
// The Finder search field's text (lParam: heap std::wstring*).
constexpr UINT kMsgFinderSearch = WM_APP + 41;
// The Finder tab bar appeared or went away: laid out again.
constexpr UINT kMsgFinderRelayout = WM_APP + 42;
// The Finder tab bar's height, in DIPs.
constexpr int kFinderTabBarDip = 30;

// The commands of the mod's XAML buttons over File Explorer's header, and of
// the Finder toolbar.
enum XamlCommand {
    kCmdToggle,
    kCmdNav,  // kCmdNav + 0..3: back, forward, up, refresh.
    // Finder look.
    kCmdWindow = 20,      // kCmdWindow + 0..2: close, minimize, maximize.
    kCmdFinderView = 30,  // kCmdFinderView + 0..3: the views.
    kCmdFinderGroup = 40,
    kCmdFinderShare,
    kCmdFinderTag,
    kCmdFinderMore,
    kCmdFinderSearch,
    kCmdFinderDrag,  // The folder's name was pressed: move the window.
    kCmdFinderPathMenu,  // The folder's name was clicked: its path menu.
    kCmdFinderSearchCancel,  // Escape in the search field: back to the folder.
    kCmdFinderCloseTab,      // Closes the active tab (Ctrl+W).
    kCmdFinderGoTo,          // Go to Folder (Ctrl+Shift+G).
    kCmdFinderToggleHidden,  // Hidden items (Ctrl+Shift+Period).
    kCmdFinderBack,          // Back (Ctrl+[), like the Finder's Cmd+[.
    kCmdFinderForward,       // Forward (Ctrl+]).
    kCmdFinderGetInfo,       // Properties (Ctrl+I), the Finder's Get Info.
    kCmdFinderQuickLook,     // Quick Look on the selected item (Space).
    kCmdFinderWindowMenu,    // The window menu (Alt+Space).
    // kCmdFinderPlace + 0..3: your user folder, Desktop, Documents,
    // Downloads (Ctrl+Shift+H, D, O, L).
    kCmdFinderPlace = 60,
};
// Hidden items or extensions were turned on or off: every tab of the window
// is refreshed.
constexpr UINT kMsgRefreshViews = WM_APP + 47;
// The folder's name was painted at another place or size (finderNamePx): its
// mouse area and the sidebar window's shape follow.
constexpr UINT kMsgFinderNameMoved = WM_APP + 48;
// The mod's settings changed (LoadSettings).
constexpr UINT kMsgSettingsChanged = WM_APP + 49;
// The path typed in Go to Folder (lParam: heap std::wstring*).
constexpr UINT kMsgFinderGoTo = WM_APP + 43;
// Spring-loaded folders: a dragged item was held over a favorite (wParam: its
// index), whose folder opens in the window.
constexpr UINT kMsgSpringLoad = WM_APP + 44;
// The mouse over the folder's name, read from the system (TitleMouseHookProc):
// wParam the mouse message, lParam the point in screen pixels.
constexpr UINT kMsgTitleMouse = WM_APP + 45;
// A touchpad swipe over a File Explorer window (wParam 1: back, 0: forward),
// posted by the touchpad's thread (TouchpadSwipe::TriggerSwipe).
UINT SwipeMessage() {
    static const UINT message =
        RegisterWindowMessageW(L"MacOSFinderExplorerSwipeMessage_" WH_MOD_ID);
    return message;
}

// Spring-loading's delay, like the Finder's default.
constexpr ULONGLONG kSpringDelayMs = 700;

enum HitKind {
    kHitNone,
    kHitFavorite,
    kHitDrive,
    kHitFavoritesHeader,
    kHitDrivesHeader,
    kHitToggle,
    kHitNav,
    kHitThisPcOpen,   // The button on the This PC header: opens This PC.
    kHitIconSlider,  // The Finder status bar's icon size slider.
    kHitFinder,      // A Finder toolbar button; index: its XamlCommand.
    kHitFinderPlace,  // Quick access, Recents or Applications (sidebar).
    kHitFinderTitle,  // The folder's name in place of a single tab.
    kHitFinderProxy,  // The folder's icon before the name (proxy icon).
    kHitFinderTab,       // A tab of the Finder tab bar; index: its position.
    kHitFinderTabClose,  // Its close button.
    kHitFinderTabNew,    // The bar's + button.
    kHitEject,           // A drive's eject button; index: in s->drives.
    kHitPathSegment,     // A folder of the path bar; index: in pathSegments.
    kHitTag,             // A color tag of the sidebar; index: 0..6.
};

struct Hit {
    D2D1_RECT_F rect;
    HitKind kind;
    int index;
};

struct SavedValue {
    winrt::weak_ref<wf::IInspectable> object;
    mux::DependencyProperty property{nullptr};
    wf::IInspectable value{nullptr};
};

struct SidebarDropTarget;

// A folder of the path bar: the current folder and each folder above it.
struct PathSegment {
    std::wstring name;
    std::vector<BYTE> pidl;
    PCWSTR glyph = nullptr;
    float width = 0;  // The name's width, in DIPs.
};

namespace Accessibility {
struct Root;
}

struct WindowState {
    HWND hWnd = nullptr;
    HWND overlay = nullptr;
    HWND tooltip = nullptr;
    UINT dpi = 96;

    // Geometry in client pixels of the File Explorer window.
    int clientW = 0;
    int clientH = 0;
    int asideW = 0;
    int tabTop = 0;
    int panelTop = 0;
    // The top of the address bar row; with the glass panel, the panel starts
    // a few pixels below it, level with the top of the sidebar.
    int zoneTop = 0;
    // The selected tab, which gets the panel's background (glass panel).
    RECT selectedTabRect{};
    int panelRight = 0;
    int panelBottom = 0;
    int contentBottom = 0;
    bool translucent = false;
    // The backdrop and caption color were applied again once the window was
    // shown (see OnTick).
    RECT regionKey[9] = {};
    int regionCorner = 0;  // ContentCornerPx in the region.
    RECT geometryKey[2] = {};

    // Measured from the active tab: the width of the native navigation pane
    // with its splitter, and the height of the native status bar. Both are
    // pushed out of view.
    int navOffset = 0;
    int statusH = 0;
    // The classic command bar (and a library's header) above the file list,
    // in the tab window: moved up out of view and cut off by the tab's region
    // ("Hide the classic command bar").
    int topBand = 0;
    // The quick refresh (kTimerQuick) runs until then.
    ULONGLONG quickUntil = 0;
    bool quickTimer = false;

    // The rectangle File Explorer wants for each tab window.
    std::unordered_map<HWND, RECT> intended;
    // The top of the region given to each tab window (ApplyTabRegion).
    struct TabRegion {
        int top = -1;     // Cut off above it; -1 for no region.
        int cornerX = 0;  // The rounded corner (ContentCornerPx), at `top`.
        int radius = 0;
        bool operator==(TabRegion const&) const = default;
    };
    std::unordered_map<HWND, TabRegion> tabRegion;
    // The file area is opaque (Home, which has no file list), not drawn over
    // the glass: for the edge of its rounded corner.
    bool contentOpaque = false;
    // A new folder or file to rename once the view lists it.
    std::wstring editPath;
    int editTries = 0;


    // With a translucent panel: the file list background color, which is made
    // transparent in the tab window, and the window drawing the panel color
    // underneath it.
    COLORREF viewKey = 0;
    ULONGLONG lastKeyCheck = 0;
    bool islandHover = false;
    // The left button went down over a zone of the island and that press was
    // handed to the sidebar window (RedirectIslandInput): its moves and its
    // release go there too. Input of a press that began elsewhere doesn't.
    bool islandPressed = false;
    // The sidebar window's UI Automation provider, made on the first
    // request (Accessibility::HandleGetObject).
    Accessibility::Root* accessibleRoot = nullptr;
    // The window is going: no provider is made anymore.
    bool accessibleGone = false;
    // The folder's name was clicked at this time and point: a second click
    // in time zooms the window instead (kTimerTitleClick).
    ULONGLONG titleClickTime = 0;
    POINT titleClickPoint{};
    // The mouse over the folder's name as read from the system
    // (HandleTitleMouse): input File Explorer also gets there is ignored
    // until this time, the name is hovered, and its button is down.
    ULONGLONG titleRawUntil = 0;
    bool titleRawHover = false;
    bool titleRawDown = false;

    // XAML elements of the mod over File Explorer's XAML island: the top of
    // the sidebar (Home, the navigation buttons, the Favorites header), the
    // sidebar button in the tab row, and the backdrop tint right of the
    // panel. Elements drawn by the sidebar window can't be clicked there.
    muxc::Primitives::Popup zonePopup{nullptr};
    muxc::Primitives::Popup togglePopup{nullptr};
    muxc::Primitives::Popup rightPopup{nullptr};
    std::vector<std::pair<winrt::weak_ref<wf::IInspectable>,
                          winrt::event_token>>
        xamlClicks;
    std::wstring xamlKey;
    // Removes the XAML event handlers of the input catcher.
    std::vector<std::function<void()>> xamlRevokers;

    // Rounded tabs: the tab items styled so far, the hovered ones, and the
    // event handlers to remove.
    std::vector<winrt::weak_ref<wf::IInspectable>> styledTabs;
    // The rounded background added to each tab: (tab item, pill).
    std::vector<std::pair<winrt::weak_ref<wf::IInspectable>,
                          winrt::weak_ref<wf::IInspectable>>>
        tabPills;
    winrt::weak_ref<wf::IInspectable> addButton;
    double addButtonShift = 0;
    // The shifts this window last stored (StoreShift), times 10.
    int storedTabShift10 = INT_MIN;
    int storedAddShift10 = INT_MIN;
    RECT addButtonRect{};      // In client pixels, measured with the shift.
    HWND hookedTitleBar = nullptr;  // The subclassed title bar window.
    // The passthrough region added for the new tab button, if any.
    RECT addButtonPassthrough{};
    std::set<void*> hoveredTabs;
    std::vector<std::tuple<winrt::weak_ref<wf::IInspectable>,
                           winrt::event_token, winrt::event_token>>
        tabPointerTokens;
    // Keeps the tabs' TabContainer border at 0 when a visual state (hover,
    // selected) sets it back; see WatchTabBorder.
    std::vector<std::tuple<winrt::weak_ref<wf::IInspectable>,
                           mux::DependencyProperty, int64_t>>
        tabBorderCallbacks;
    winrt::weak_ref<wf::IInspectable> tabSelector;
    winrt::event_token tabSelectionToken{};
    bool xamlZone = false;       // The top of the sidebar is XAML.
    bool xamlFavHeader = false;  // Including the Favorites header.
    bool xamlToggle = false;     // The sidebar button in the tab row is XAML.
    // The navigation buttons in the tab row, right of the sidebar button, in
    // client pixels (empty when not there), and their XAML buttons.
    RECT tabNavRect{};
    muxc::Primitives::Popup tabNavPopup{nullptr};
    winrt::weak_ref<wf::IInspectable> tabNavButtons[4];

    MARGINS appliedMargins{-2, -2, -2, -2};
    MARGINS explorerMargins{};
    bool haveExplorerMargins = false;
    int explorerBackdrop = -1;

    // XAML header.
    bool headerApplied = false;
    // Revokes the LayoutUpdated handler of the header.
    std::function<void()> layoutRevoker;
    // The tab row's tint, cleared under the caption button the mouse is
    // over (see UpdateCaptionTint).
    muxm::LinearGradientBrush tintGradient{nullptr};
    winrt::weak_ref<wf::IInspectable> tintRow;
    // An element of the mod at the bottom of the tab row which puts the tint
    // back under the cleared band below the caption buttons.
    winrt::weak_ref<wf::IInspectable> captionPatch;
    int captionHover = -1;
    // The caption timer runs only for a while after the mouse moved over the
    // window or the window changed (see StartCaptionTimer).
    bool captionTimer = false;
    ULONGLONG captionActive = 0;
    // Solid themes: where the tint was last kept off the caption buttons, in
    // the row's 0..1 range (left) and DIPs (top).
    double captionBand[2]{-1, -1};
    // Where the caption buttons start and end, in pixels from the left of
    // their bounds: minimize, maximize and close start, close ends. Measured
    // once for bounds of this size (see MeasureCaptionButtons).
    SIZE captionLayoutSize{};
    int captionEdges[4]{};
    bool layoutPosted = false;
    int headerHeightRefreshes = 0;
    std::vector<SavedValue> saved;
    // When the entries of XAML objects that are gone (closed tabs) were last
    // dropped from the lists above and below (PruneDeadXamlRefs).
    ULONGLONG lastXamlPrune = 0;
    winrt::weak_ref<wf::IInspectable> navBar;
    winrt::weak_ref<wf::IInspectable> commandBarControl;
    // The command bar given the address bar's background while the header
    // stays above the panel.
    winrt::weak_ref<wf::IInspectable> clearedCommandBar;
    muxm::Brush commandBarBrush{nullptr};  // The address bar's background.
    winrt::weak_ref<wf::IInspectable> tabList;
    mux::Thickness tabListBase{};  // Its margin before the mod.
    double tabListShift = 0;       // The room left of the tabs, in DIPs.
    // The TabView's margin before the mod: the Finder toolbar's room is kept
    // right of it, so that the new tab button stays next to the last tab.
    mux::Thickness tabViewBase{};
    bool tabViewBaseKnown = false;
    // How far the tabs are moved up or down (render transform of the tab
    // list), in DIPs, so that they're centered in the row.
    double tabRowShift = 0;
    // The Finder tab bar: the tabs (title, active) in File Explorer's order,
    // their XAML items, and the bar's height in pixels (0 when hidden).
    struct FinderTab {
        std::wstring title;
        bool selected = false;
    };
    std::vector<FinderTab> finderTabs;
    std::vector<winrt::weak_ref<wf::IInspectable>> finderTabItems;
    int tabBarPx = 0;
    // An empty TabStripHeader of that width, if the TabView had none.
    winrt::weak_ref<wf::IInspectable> tabSpacer;
    // Back, forward, up and refresh in the address bar row, and whether File
    // Explorer has them enabled.
    winrt::weak_ref<wf::IInspectable> navButtons[4];
    mux::Thickness navButtonBase[4]{};  // Their margins before the mod.
    bool navEnabled[4] = {true, true, true, true};
    mux::Thickness navBase{};
    mux::Thickness commandBase{};
    bool islandTinted = false;  // The whole island has the backdrop tint.
    bool tabRowTinted = false;  // Only the tab row has it.
    int headerTopPx = -1;
    RECT toggleRect{};  // In client pixels; empty while the tabs aren't moved.

    // Finder look, in client pixels: the macOS window buttons, the Finder
    // toolbar and the folder's name shown instead of a single tab.
    RECT trafficRect{};
    RECT finderBarRect{};
    RECT finderTitleRect{};
    // Within it, the folder's icon and name as last painted (client pixels):
    // the only part that takes the mouse. The rest is File Explorer's drag
    // area (moved, snapped and zoomed by the system). FinderNameRect.
    RECT finderNamePx{};
    muxc::Primitives::Popup trafficPopup{nullptr};
    muxc::Primitives::Popup finderBarPopup{nullptr};
    muxc::Primitives::Popup finderTitlePopup{nullptr};
    winrt::weak_ref<wf::IInspectable> trafficGlyphs[3];
    winrt::weak_ref<wf::IInspectable> finderViewButtons[4];
    winrt::weak_ref<wf::IInspectable> finderShareButton;
    winrt::weak_ref<wf::IInspectable> finderTagButton;
    winrt::weak_ref<wf::IInspectable> finderSearchBox;
    winrt::weak_ref<wf::IInspectable> finderTitleText;
    winrt::weak_ref<wf::IInspectable> finderTitleIcon;
    // The passthrough region given to the toolbar (see SetFinderPassthrough).
    RECT finderPassthrough{};
    // When the Finder tab bar last read File Explorer's tabs.
    ULONGLONG finderTabsReadAt = 0;
    ULONGLONG finderPassthroughChecked = 0;
    // The passthrough region given to the folder's name (SetTitlePassthrough).
    RECT titlePassthrough{};
    ULONGLONG titlePassthroughChecked = 0;
    // The rest of the folder's name row, where the hidden tab and its new
    // tab button were: a caption region, so the system moves the window from
    // there too (SetTitleCaption).
    RECT titleCaption{};
    ULONGLONG titleCaptionChecked = 0;
    // Room kept right of the tabs for the toolbar, in DIPs.
    double tabRightMargin = 0;
    bool singleTabHidden = false;
    // WS_SYSMENU was taken off the window, which hides the Windows buttons.
    bool sysMenuRemoved = false;
    // The current folder: Finder view (0 icons, 1 list, 2 columns, 3
    // gallery, -1 other), icon size, selected items, name and free space.
    int finderView = -1;
    int iconSize = 0;
    int selectedCount = 0;
    std::wstring folderTitle;
    std::wstring freeSpaceText;
    // What the toolbar shows (updated when these differ).
    int finderShownView = -2;
    int finderShownSel = -1;
    std::wstring finderShownTitle;
    // The slider's track in DIPs.
    float sliderLeft = 0;
    float sliderRight = 0;
    // The search field opened by the toolbar's search button, the folder it
    // searches (from when it opened) and whether results were shown.
    HWND searchWindow = nullptr;
    HWND goToWindow = nullptr;  // Go to Folder (Ctrl+Shift+G).
    PIDLIST_ABSOLUTE searchScope = nullptr;
    bool searched = false;
    // The bottom of File Explorer's address row, in client pixels.
    int navBottomPx = -1;
    HWND lastActiveTab = nullptr;
    ULONGLONG settleUntil = 0;
    ULONGLONG attachTime = 0;
    // The window was just created (not open before the mod loaded).
    bool fresh = false;
    bool nudged = false;
    HWND nudgedIsland = nullptr;
    SIZE nudgedSize{};

    // Sidebar.
    bool collapsed = false;
    std::vector<SideItem> favorites;
    std::vector<SideItem> drives;
    bool loading = false;
    ULONGLONG lastLoad = 0;
    ULONG drivesNotify = 0;
    std::wstring currentParsing;
    // File Explorer's icons switched to the other mode's file (ApplyThemeIcons),
    // with their original file.
    std::vector<std::pair<winrt::weak_ref<wf::IInspectable>, winrt::hstring>>
        themeIcons;
    std::wstring statusText;
    // The active folder view's mode: 0 Details, 1 Large icons, 2 another
    // mode, -1 no folder view.
    int viewMode = -1;
    // The names of the current folder (UpdateViewInfo), by its ID list.
    struct {
        std::vector<BYTE> pidl;
        std::wstring parsing;
        std::wstring title;
        std::wstring fileSystemPath;
        ULONGLONG time = 0;
    } folderNames;
    // The path bar's folders, from the top one (This PC) to the current one.
    std::vector<PathSegment> pathSegments;
    // The free space shown in the status bar, for this folder: asked on a
    // worker thread when the folder changes or the shell reports a change
    // of free space (SHCNE_FREESPACE), never on the window's thread.
    struct {
        std::wstring path;
        std::wstring text;
        std::shared_ptr<FreeSpaceJob> job;
    } freeSpaceCache;
    struct {
        int count = -1;
        int selected = -1;
        int first = -2;
        int focused = -2;
        std::wstring folder;
        ULONGLONG time = 0;
    } statusKey;
    // The size of the selected folders (showFolderSize): the folders counted
    // (their paths, each followed by |), the job counting them, and the bytes
    // counted so far.
    struct {
        std::wstring key;
        UINT job = 0;
        std::shared_ptr<std::atomic<bool>> cancel;
        ULONGLONG size = 0;
        bool done = true;
        // Too many items to count (kFolderSizeTooBig): no size is shown.
        bool tooBig = false;
    } folderSize;
    // Reordering favorites by dragging them.
    bool favDragging = false;
    int favDragIndex = -1;    // The favorite being dragged.
    int favDropAnchor = -1;   // Dropped before or after this favorite.
    bool favDropAfter = false;
    D2D1_POINT_2F favDragPoint{};
    D2D1_POINT_2F favGrabOffset{};  // Pointer from the tile's corner.
    D2D1_SIZE_F favDragSize{};      // The tile's size.

    // Rendering.
    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    std::unordered_map<HICON, winrt::com_ptr<ID2D1Bitmap>> bitmaps;

    // Interaction.
    std::vector<Hit> hits;
    D2D1_RECT_F favoritesZone{};
    int hover = -1;
    int pressed = -1;
    POINT pressPoint{};
    bool trackingMouse = false;
    float scrollY = 0;
    float maxScroll = 0;
    bool favoritesExpanded = true;
    bool drivesExpanded = true;
    bool favoritesDropHover = false;
    // The favorite whose folder the dragged items would be dropped into.
    int favoriteFolderDrop = -1;
    // The tag files are dragged over in the sidebar, or -1.
    int tagDrop = -1;
    bool sideLoaded = false;
    winrt::com_ptr<IContextMenu2> menu2;
    winrt::com_ptr<IContextMenu3> menu3;
    SidebarDropTarget* dropTarget = nullptr;
};

std::mutex g_windowsMutex;
std::unordered_map<HWND, WindowState*> g_windows;

// Set while the mod moves a tab window itself, so that the move isn't taken
// for File Explorer's layout.
thread_local bool t_ownTabMove;
thread_local HHOOK t_keyboardHook;
thread_local HHOOK t_messageHook;
thread_local bool t_inRelayout;
// Set while mouse input taken from the XAML island is handed to the sidebar.
thread_local bool t_forwardingInput;

int Scale(WindowState* s, int value) {
    return MulDiv(value, s->dpi, 96);
}

float PxToDip(WindowState* s, int px) {
    return px * 96.0f / s->dpi;
}

LONG DipToPx(WindowState* s, float dip) {
    return static_cast<LONG>(std::lround(dip * s->dpi / 96.0f));
}

void UpdateXamlSidebar(WindowState* s);
void TeardownXamlSidebar(WindowState* s);

bool NavButtonsInSidebar(WindowState* s);

// Like the Finder's Hide Sidebar, the collapsed sidebar is hidden instead of
// a column of icons: the panel then starts the panel gap from the window's
// edge, as on the right. Only while the toggle is in the title bar, where it
// can bring the sidebar back (and Ctrl+B).
bool SidebarCanHide(WindowState* s) {
    return (g_settings.finderSidebar ||
            (!g_settings.showFavorites && !g_settings.showDrives)) &&
           !IsRectEmpty(&s->toggleRect) && !NavButtonsInSidebar(s);
}

int SidebarDip(WindowState* s) {
    if (s->collapsed)
        return SidebarCanHide(s) ? g_settings.panelGap : kRailWidth;
    if (!g_settings.showFavorites && !g_settings.showDrives &&
        SidebarCanHide(s)) {
        return kRailWidth;
    }
    return g_settings.sidebarWidth;
}

// The extra room left of the tabs when they're lined up with the panel
// ("Tabs alignment": Content panel), in DIPs: from the collapsed sidebar's
// edge to the panel's. The remembered shift (tabShift10) is without it, so
// that it stays valid for every sidebar width.
// With the navigation buttons in the tab row, the tabs start right of them.
double PanelTabsExtraDip(WindowState* s) {
    int rail = Scale(s, kRailWidth);
    int target = rail;
    if (!IsRectEmpty(&s->toggleRect))
        target = std::max<int>(target, s->toggleRect.right + Scale(s, 6));
    if (g_settings.navButtonsInTabs && !IsRectEmpty(&s->tabNavRect))
        target = std::max<int>(target, s->tabNavRect.right + Scale(s, 6));
    if (g_settings.tabsAlignPanel && s->asideW > 0)
        target = std::max(target, s->asideW);
    return (target - rail) * 96.0 / s->dpi;
}

WindowState* FindWindowState(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    auto it = g_windows.find(hWnd);
    return it != g_windows.end() ? it->second : nullptr;
}

constexpr UINT kMsgTryHeader = WM_APP + 9;
// The header was laid out again: the panel follows it right away.
constexpr UINT kMsgHeaderLayout = WM_APP + 10;
// The command bar was hidden: File Explorer measures its header again.
constexpr UINT kMsgHeaderHeight = WM_APP + 12;

// Where the tabs and the new tab button were moved to, in DIPs, remembered
// across windows and sessions so that a new window puts them there from the
// start instead of moving them once they're measured.
constexpr double kUnknownShift = -1e9;
// Shared by every window, each on its own thread.
std::atomic<double> g_tabShiftDip{kUnknownShift};
std::atomic<double> g_addButtonShiftDip{kUnknownShift};

double LoadShift(PCWSTR name, std::atomic<double>* cache) {
    double value = cache->load();
    if (value == kUnknownShift) {
        int stored = Wh_GetIntValue(name, INT_MIN);
        if (stored != INT_MIN) {
            value = stored / 10.0;
            cache->store(value);
        }
    }
    return value;
}

// Stored when this window's own value changes, not whenever it differs from
// the shared one: two windows with different values (on monitors with
// different scaling) don't write over each other again and again.
void StoreShift(PCWSTR name,
                std::atomic<double>* cache,
                int* windowStored,
                double value) {
    int stored = static_cast<int>(std::lround(value * 10));
    if (stored == *windowStored)
        return;
    *windowStored = stored;
    cache->store(value);
    Wh_SetIntValue(name, stored);
}

void PostToThreadOverlays(DWORD threadId) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    for (auto const& [hWnd, s] : g_windows) {
        if (s->overlay &&
            GetWindowThreadProcessId(s->overlay, nullptr) == threadId) {
            PostMessageW(s->overlay, kMsgTryHeader, 0, 0);
        }
    }
}

void PostToAllOverlays(UINT message) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    for (auto const& [hWnd, s] : g_windows) {
        if (s->overlay)
            PostMessageW(s->overlay, message, 0, 0);
    }
}

// The order of the favorites, by parsing name. Quick access has no API to
// reorder its pins, so the order the favorites were dragged into is kept in
// the mod's storage ("favoriteOrder0", "favoriteOrder1", ... and their count
// in "favoriteOrderCount") and applied on top of Quick access's order.
// Folders not in it (pinned later) come after the others.
std::mutex g_favoriteOrderMutex;
std::vector<std::wstring> g_favoriteOrder;

std::wstring FavoriteOrderValueName(int index) {
    return L"favoriteOrder" + std::to_wstring(index);
}

// A string from the mod's storage; full parsing paths can be long.
std::wstring ReadStoredString(PCWSTR name) {
    std::vector<WCHAR> buffer(32768);
    Wh_GetStringValue(name, buffer.data(), buffer.size());
    buffer.back() = 0;
    return buffer.data();
}

void LoadFavoriteOrder() {
    std::vector<std::wstring> order;

    int count = Wh_GetIntValue(L"favoriteOrderCount", 0);
    for (int i = 0; i < count && i < 200; i++) {
        // Full parsing paths, which can be long.
        std::wstring parsing =
            ReadStoredString(FavoriteOrderValueName(i).c_str());
        if (!parsing.empty())
            order.push_back(std::move(parsing));
    }
    std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
    g_favoriteOrder = std::move(order);
}

void SaveFavoriteOrder(std::vector<std::wstring> order) {
    {
        std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
        if (order == g_favoriteOrder)
            return;
        int previous = Wh_GetIntValue(L"favoriteOrderCount", 0);
        int count = static_cast<int>(order.size());
        for (int i = 0; i < count; i++) {
            Wh_SetStringValue(FavoriteOrderValueName(i).c_str(),
                              order[i].c_str());
        }
        Wh_SetIntValue(L"favoriteOrderCount", count);
        for (int i = count; i < previous; i++)
            Wh_DeleteValue(FavoriteOrderValueName(i).c_str());
        g_favoriteOrder = std::move(order);
    }
    PostToAllOverlays(kMsgFavoritesReordered);
}

////////////////////////////////////////////////////////////////////////////////
// DWM

using DwmExtendFrameIntoClientArea_t = decltype(&DwmExtendFrameIntoClientArea);
DwmExtendFrameIntoClientArea_t DwmExtendFrameIntoClientArea_Original;
HRESULT WINAPI DwmExtendFrameIntoClientArea_Hook(HWND hWnd,
                                                 const MARGINS* margins) {
    MARGINS ours{};
    bool replace = false;
    if (!g_unloading && margins) {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        auto it = g_windows.find(hWnd);
        if (it != g_windows.end()) {
            WindowState* s = it->second;
            s->explorerMargins = *margins;
            s->haveExplorerMargins = true;
            if (s->appliedMargins.cxLeftWidth != -2) {
                ours = s->appliedMargins;
                replace = true;
            }
        }
    }
    return DwmExtendFrameIntoClientArea_Original(hWnd,
                                                 replace ? &ours : margins);
}

using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
bool IsAttachedWindow(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_windowsMutex);
    return g_windows.count(hWnd) != 0;
}

// No caption color (see ApplyBackdrop).
void ApplyCaptionColor(HWND hWnd) {
    {
        // No caption color at all, so that the backdrop (Mica) shows under
        // the whole tab row, never the accent color ("Show accent color on
        // title bars"). DWMWA_COLOR_NONE isn't accepted for the caption on
        // every Windows build: the system's default is kept then.
        COLORREF none = 0xFFFFFFFE;  // DWMWA_COLOR_NONE
        if (FAILED(DwmSetWindowAttribute_Original(hWnd, kDwmwaCaptionColor,
                                                  &none, sizeof(none)))) {
            COLORREF caption = kDwmColorDefault;
            DwmSetWindowAttribute_Original(hWnd, kDwmwaCaptionColor, &caption,
                                           sizeof(caption));
        }
    }
    // The window's border: a thin gray line, like the Finder's, instead of
    // the accent color.
    COLORREF border = g_darkMode ? RGB(0x3A, 0x3A, 0x3A)
                                 : RGB(0xC8, 0xC8, 0xC8);
    DwmSetWindowAttribute_Original(hWnd, 34 /* DWMWA_BORDER_COLOR */,
                                   &border, sizeof(border));
}

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hWnd,
                                          DWORD attribute,
                                          LPCVOID value,
                                          DWORD size) {
    // Solid themes: File Explorer setting its frame up (dark mode, the
    // caption color) while a window opens would undo the theme's caption
    // color, which the buttons are drawn on: it's set again after.
    // Finder look: with any theme (the accent color is kept off the tab
    // row, see ApplyCaptionColor).
    if (!g_unloading &&
        (attribute == kDwmwaCaptionColor ||
         attribute == 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */) &&
        IsAttachedWindow(hWnd)) {
        HRESULT result = S_OK;
        if (attribute != kDwmwaCaptionColor) {
            result =
                DwmSetWindowAttribute_Original(hWnd, attribute, value, size);
        }
        ApplyCaptionColor(hWnd);
        return result;
    }
    if (!g_unloading && attribute == kDwmwaSystemBackdropType && value &&
        size == sizeof(int) && EffectiveBackdrop() != kBackdropDefault) {
        bool replace = false;
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            auto it = g_windows.find(hWnd);
            if (it != g_windows.end()) {
                it->second->explorerBackdrop = *static_cast<const int*>(value);
                replace = true;
            }
        }
        if (replace) {
            int backdrop = EffectiveBackdrop();
            HRESULT result = DwmSetWindowAttribute_Original(
                hWnd, attribute, &backdrop, sizeof(backdrop));
            ApplyCaptionColor(hWnd);
            return result;
        }
    }
    return DwmSetWindowAttribute_Original(hWnd, attribute, value, size);
}

void ApplyBackdrop(WindowState* s) {
    // Solid themes: the caption buttons are drawn on the window's own
    // background, which the theme's opaque tint can't cover without hiding
    // them; without a backdrop it's the caption color, set to the theme's.
    ApplyCaptionColor(s->hWnd);
    int backdrop = EffectiveBackdrop();
    if (backdrop == kBackdropDefault) {
        if (s->explorerBackdrop < 0)
            return;
        backdrop = s->explorerBackdrop;
    }
    DwmSetWindowAttribute_Original(s->hWnd, kDwmwaSystemBackdropType,
                                   &backdrop, sizeof(backdrop));
}

////////////////////////////////////////////////////////////////////////////////
// XAML header (tabs, address bar and command bar)

// XAML elements reported by the File Explorer hooks, with their thread. A
// window's tick looks for its own header among the ones of its thread.
struct XamlSource {
    DWORD threadId;
    winrt::weak_ref<wf::IInspectable> object;
};
std::mutex g_xamlSourcesMutex;
std::vector<XamlSource> g_xamlSources;
std::atomic<bool> g_xamlHooked;

// Asks the windows of a thread to look for their header right away, instead
// of at the next tick, so that it doesn't visibly move after the window is
// shown.
void PostToThreadOverlays(DWORD threadId);

void AddXamlSourceLocked(wf::IInspectable const& object);
void ApplyHeaderNow(DWORD threadId);

// Styles the header the moment File Explorer reports a part of it, before
// the window shows it. A window which isn't handled yet is attached first.
void AddXamlSource(wf::IInspectable const& object) {
    if (g_unloading || !object)
        return;
    AddXamlSourceLocked(object);
    ApplyHeaderNow(GetCurrentThreadId());
    // Again once the element is in the tree, if it isn't yet.
    PostToThreadOverlays(GetCurrentThreadId());
}

void AddXamlSourceLocked(wf::IInspectable const& object) {
    winrt::weak_ref<wf::IInspectable> weak;
    try {
        weak = TryMakeWeak(object);
    } catch (...) {
        return;
    }
    if (!weak)
        return;

    DWORD threadId = GetCurrentThreadId();
    wf::IUnknown identity{nullptr};
    try {
        identity = object.as<wf::IUnknown>();
    } catch (...) {
    }
    std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
    // Only this thread's entries are resolved (the others are elements of
    // other windows' threads): the ones gone are removed, and an element
    // reported again (each DPI change) isn't added twice.
    bool present = false;
    std::erase_if(g_xamlSources, [&](XamlSource const& source) {
        if (source.threadId != threadId)
            return false;
        auto existing = source.object.get();
        if (!existing)
            return true;
        try {
            if (identity && existing.as<wf::IUnknown>() == identity)
                present = true;
        } catch (...) {
        }
        return false;
    });
    if (!present)
        g_xamlSources.push_back({threadId, std::move(weak)});
}

mux::XamlRoot GetXamlRootOf(wf::IInspectable const& object) {
    if (auto root = object.try_as<mux::XamlRoot>())
        return root;
    if (auto element = object.try_as<mux::UIElement>())
        return element.XamlRoot();
    return nullptr;
}

HWND GetXamlRootWindow(mux::XamlRoot const& xamlRoot) {
    auto environment = xamlRoot.ContentIslandEnvironment();
    if (!environment)
        return nullptr;
    HWND hWnd = reinterpret_cast<HWND>(
        static_cast<uintptr_t>(environment.AppWindowId().Value));
    return hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
}

mux::FrameworkElement FindElement(mux::DependencyObject const& root,
                                  std::initializer_list<PCWSTR> classNames,
                                  PCWSTR name,
                                  int depth = 0) {
    if (!root || depth > 48)
        return nullptr;
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (!child)
            continue;
        if (auto element = child.try_as<mux::FrameworkElement>()) {
            bool match = false;
            if (name) {
                match = element.Name() == name;
            } else {
                auto className = winrt::get_class_name(child);
                for (PCWSTR candidate : classNames) {
                    if (className == candidate) {
                        match = true;
                        break;
                    }
                }
            }
            if (match)
                return element;
        }
        if (auto found = FindElement(child, classNames, name, depth + 1))
            return found;
    }
    return nullptr;
}

mux::FrameworkElement FindByName(mux::DependencyObject const& root,
                                 PCWSTR name) {
    return FindElement(root, {}, name);
}

// All elements with the name, depth first.
void FindAllByName(mux::DependencyObject const& root,
                   PCWSTR name,
                   std::vector<mux::FrameworkElement>* found) {
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto element = child.try_as<mux::FrameworkElement>();
            element && element.Name() == name) {
            found->push_back(element);
        }
        FindAllByName(child, name, found);
    }
}

void SaveAndSet(WindowState* s,
                mux::DependencyObject const& object,
                mux::DependencyProperty const& property,
                wf::IInspectable const& value) {
    // The property is compared first: resolving each weak reference is a
    // call into XAML, and this runs for every tab at every tick.
    bool known = false;
    for (auto const& saved : s->saved) {
        if (saved.property != property)
            continue;
        auto savedObject = saved.object.get();
        if (savedObject && savedObject == object) {
            known = true;
            break;
        }
    }
    if (!known) {
        auto weak = TryMakeWeak(object);
        if (!weak)
            return;
        s->saved.push_back(
            {std::move(weak), property, object.ReadLocalValue(property)});
    }
    object.SetValue(property, value);
}

void TeardownRoundedTabs(WindowState* s);
void UpdateRoundedTabs(WindowState* s);

// In light mode, the panel's part of the header is opaque. The address bar's
// grid reaches above its row, into the gap below the tabs, where the sidebar
// window draws the backdrop's tint over it, cutting off its rounded corners.
// The grid is left transparent, and this border, from the row's top, draws
// the panel's top with its corners.
constexpr WCHAR kPanelTopName[] = L"MacOSFinderExplorerPanelTop";

winrt::Windows::UI::Color XamlColor(COLORREF color, BYTE alpha);

muxc::Grid PanelTopGrid(mux::FrameworkElement const& navBar) {
    return FindByName(navBar, L"NavigationBarControlGrid").try_as<muxc::Grid>();
}

muxc::Border FindPanelTop(muxc::Grid const& grid) {
    for (auto const& child : grid.Children()) {
        if (auto border = child.try_as<muxc::Border>();
            border && border.Name() == kPanelTopName) {
            return border;
        }
    }
    return nullptr;
}

void ApplyPanelTop(WindowState* s, mux::FrameworkElement const& navBar) {
    if (g_darkMode)
        return;
    auto grid = PanelTopGrid(navBar);
    if (!grid)
        return;
    // Around the corners, the tab row's tint.
    if (s->tabRowTinted) {
        BackdropTintColor tint = BackdropTint();
        auto color = XamlColor(
            tint.color, static_cast<BYTE>(std::lround(tint.alpha * 255)));
        auto brush = grid.Background().try_as<muxm::SolidColorBrush>();
        if (!brush || brush.Color() != color) {
            SaveAndSet(s, grid, muxc::Panel::BackgroundProperty(),
                       muxm::SolidColorBrush(color));
        }
    }
    auto border = FindPanelTop(grid);
    if (!border) {
        double radius = g_settings.panelRadius;
        border = muxc::Border();
        border.Name(kPanelTopName);
        border.IsHitTestVisible(false);
        border.CornerRadius(mux::CornerRadius{radius, radius, 0, 0});
        border.Background(
            muxm::SolidColorBrush(XamlColor(PanelColor(), 255)));
        muxc::Grid::SetRowSpan(border, 16);
        muxc::Grid::SetColumnSpan(border, 16);
        grid.Children().InsertAt(0, border);
    }
    // Over the grid's padding too.
    auto padding = grid.Padding();
    double top = navBar.TransformToVisual(grid).TransformPoint({0, 0}).Y;
    mux::Thickness margin{-padding.Left, std::max(top, 0.0) - padding.Top,
                          -padding.Right, -padding.Bottom};
    auto current = border.Margin();
    if (current.Left != margin.Left || current.Top != margin.Top ||
        current.Right != margin.Right || current.Bottom != margin.Bottom) {
        border.Margin(margin);
    }
}

void RemovePanelTop(WindowState* s) {
    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto grid = navBar ? PanelTopGrid(navBar) : nullptr;
        auto border = grid ? FindPanelTop(grid) : nullptr;
        uint32_t index;
        if (border && grid.Children().IndexOf(border, index))
            grid.Children().RemoveAt(index);
    } catch (...) {
    }
}

void RestoreThemeIcons(WindowState* s);

void RestoreHeader(WindowState* s) {
    if (s->layoutRevoker) {
        try {
            s->layoutRevoker();
        } catch (...) {
        }
        s->layoutRevoker = nullptr;
    }
    try {
        auto object = s->captionPatch.get();
        auto patch = object ? object.try_as<mux::UIElement>() : nullptr;
        auto parent =
            patch ? muxm::VisualTreeHelper::GetParent(patch).try_as<muxc::Panel>()
                  : nullptr;
        uint32_t index;
        if (parent && parent.Children().IndexOf(patch, index))
            parent.Children().RemoveAt(index);
    } catch (...) {
    }
    s->captionPatch = nullptr;
    RemovePanelTop(s);
    RestoreThemeIcons(s);
    s->tintGradient = nullptr;
    s->tintRow = nullptr;
    s->captionHover = -1;
    TeardownXamlSidebar(s);
    TeardownRoundedTabs(s);
    for (auto it = s->saved.rbegin(); it != s->saved.rend(); ++it) {
        try {
            auto object = it->object.get();
            auto dependencyObject =
                object ? object.try_as<mux::DependencyObject>() : nullptr;
            if (!dependencyObject)
                continue;
            if (it->value == mux::DependencyProperty::UnsetValue())
                dependencyObject.ClearValue(it->property);
            else
                dependencyObject.SetValue(it->property, it->value);
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
    s->saved.clear();
    // Laid out now, so that the header's height asked for next (the rows may
    // have been hidden) is the restored one.
    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        if (auto content = xamlRoot ? xamlRoot.Content() : nullptr)
            content.UpdateLayout();
    } catch (...) {
    }
    s->navBar = nullptr;
    s->commandBarControl = nullptr;
    s->clearedCommandBar = nullptr;
    s->commandBarBrush = nullptr;
    s->tabList = nullptr;
    for (auto& button : s->navButtons)
        button = nullptr;
    for (bool& enabled : s->navEnabled)
        enabled = true;
    s->headerApplied = false;
    s->islandTinted = false;
    s->tabRowTinted = false;
    s->headerTopPx = -1;
    s->toggleRect = {};
    s->tabSpacer = nullptr;
}

mux::Thickness AddThickness(mux::Thickness t, double left, double right) {
    t.Left += left;
    t.Right += right;
    return t;
}

// Finder look: the tab row is taller, the tabs centered in it.
mux::Thickness FinderTabRow(mux::Thickness t) {
    if (g_settings.finderToolbar) {
        t.Top += kFinderTabRowExtraDip / 2.0;
        t.Bottom += kFinderTabRowExtraDip / 2.0;
    }
    return t;
}

// Makes s->tabListShift DIPs of room left of the tabs. Through the TabView's
// header when it has none: the TabView leaves the header's width out of the
// room it gives the tabs, so with many tabs the new tab button still ends
// where File Explorer's drag area starts. A left margin on the tab list would
// push the button into the drag area, where it can't be clicked.
void ApplyTabShift(WindowState* s, mux::FrameworkElement const& tabList) {
    if (!s->tabSpacer) {
        mux::DependencyObject node = tabList;
        muxc::TabView tabView{nullptr};
        while (node && !tabView) {
            node = muxm::VisualTreeHelper::GetParent(node);
            tabView = node ? node.try_as<muxc::TabView>() : nullptr;
        }
        if (tabView && !tabView.TabStripHeader()) {
            muxc::Border spacer;
            spacer.IsHitTestVisible(false);
            SaveAndSet(s, tabView, muxc::TabView::TabStripHeaderProperty(),
                       spacer);
            s->tabSpacer = TryMakeWeak(spacer);
        }
    }
    auto object = s->tabSpacer.get();
    if (auto spacer = object ? object.try_as<muxc::Border>() : nullptr) {
        // A negative shift (never expected) goes to the margin.
        spacer.Width(std::max(0.0, s->tabListShift));
        tabList.Margin(FinderTabRow(AddThickness(
            s->tabListBase, std::min(0.0, s->tabListShift), 0)));
        return;
    }
    tabList.Margin(
        FinderTabRow(AddThickness(s->tabListBase, s->tabListShift, 0)));
}

winrt::Windows::UI::Color XamlColor(COLORREF color, BYTE alpha) {
    return {alpha, GetRValue(color), GetGValue(color), GetBValue(color)};
}

// Updates the parts of the header which depend on the sidebar width.
bool HeaderGapActive();
constexpr int kHeaderGapDip = 6;

double CommandBarTrimDip();
double CommandBarFirstMarginDip();

void UpdateHeaderMargins(WindowState* s) {
    if (!s->headerApplied)
        return;
    double left = SidebarDip(s);
    double right = g_settings.panelGap;
    try {
        if (auto object = s->navBar.get()) {
            auto margin = AddThickness(s->navBase, left, right);
            if (HeaderGapActive())
                margin.Top += kHeaderGapDip;
            object.as<mux::FrameworkElement>().Margin(margin);
        }
        if (auto object = s->commandBarControl.get()) {
            auto margin = AddThickness(s->commandBase, left, right);
            margin.Top -= CommandBarTrimDip();
            margin.Top += CommandBarFirstMarginDip();
            object.as<mux::FrameworkElement>().Margin(margin);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// The leftmost and rightmost controls inside a bar (buttons, the search box),
// with their left and right edges in the bar's coordinates. Controls nearly
// as wide as the bar (the bar's own parts) are skipped.
struct BarExtents {
    mux::FrameworkElement first{nullptr};
    mux::FrameworkElement last{nullptr};
    double left = 0;
    double right = 0;
};

void FindBarExtents(mux::FrameworkElement const& bar,
                    mux::DependencyObject const& node,
                    BarExtents& extents,
                    int depth = 0) {
    if (depth > 40)
        return;
    double barWidth = bar.ActualWidth();
    int count = muxm::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(node, i)
                         .try_as<mux::FrameworkElement>();
        if (!child || child.Visibility() != mux::Visibility::Visible)
            continue;
        double width = child.ActualWidth();
        // Containers of items (the command bar's CommandBars, holding e.g.
        // Details) are wider than what they show; only their items count.
        bool container = child.try_as<muxc::CommandBar>() ||
                         (child.try_as<muxc::ItemsControl>() &&
                          !child.try_as<muxc::AutoSuggestBox>());
        if (!container && child.try_as<muxc::Control>() && width > 0 &&
            child.ActualHeight() > 0 && width < barWidth * 0.8) {
            auto origin = child.TransformToVisual(bar).TransformPoint({0, 0});
            double left = origin.X;
            double right = left + width;
            if (right > 0 && left < barWidth) {
                if (!extents.first || left < extents.left - 0.5) {
                    extents.first = child;
                    extents.left = left;
                }
                if (!extents.last || right > extents.right + 0.5) {
                    extents.last = child;
                    extents.right = right;
                }
            }
        }
        FindBarExtents(bar, child, extents, depth + 1);
    }
}

// The visible left edge of a control in `bar`'s coordinates. A command bar
// button draws its background on an inner border, inset from its bounds.
double VisibleLeft(mux::FrameworkElement const& control,
                   mux::FrameworkElement const& bar) {
    mux::FrameworkElement visible = control;
    for (PCWSTR name : {L"AppBarButtonInnerBorder",
                        L"AppBarToggleButtonInnerBorder"}) {
        if (auto inner = FindByName(control, name)) {
            if (inner.Visibility() == mux::Visibility::Visible &&
                inner.ActualWidth() > 0) {
                visible = inner;
                break;
            }
        }
    }
    return visible.TransformToVisual(bar).TransformPoint({0, 0}).X;
}

// File Explorer pads the address bar row differently from the command bar,
// so its first button and the search box are moved to leave the same space
// to the panel's edges as the command bar's first button (from its visible
// background, not its bounds). Checked each time the header is laid out, so
// that it follows the command bar's items as they load; once lined up, the
// differences are 0 and nothing changes.
void AlignHeaderInsets(WindowState* s) {
    if (!s->headerApplied)
        return;
    try {
        auto navObject = s->navBar.get();
        auto commandObject = s->commandBarControl.get();
        if (!navObject || !commandObject)
            return;
        auto navBar = navObject.as<mux::FrameworkElement>();
        auto commandBar = commandObject.as<mux::FrameworkElement>();
        double commandWidth = commandBar.ActualWidth();
        // Only against a shown command bar: just after it's hidden (or the
        // address bar), its old size is still there until the next layout,
        // and its items' positions are wrong.
        if (navBar.ActualWidth() <= 0 || commandWidth <= 0 ||
            commandBar.Visibility() != mux::Visibility::Visible ||
            navBar.Visibility() != mux::Visibility::Visible ||
            commandBar.ActualHeight() <= 0 || !g_settings.showCommandBar ||
            !g_settings.showAddressBar) {
            return;
        }
        BarExtents nav, command;
        FindBarExtents(navBar, navBar, nav);
        FindBarExtents(commandBar, commandBar, command);
        if (!nav.first || !nav.last || !command.first || !command.last)
            return;
        // Everything in the command bar's coordinates, whose edges are the
        // panel's.
        double inset = VisibleLeft(command.first, commandBar);
        double navLeft =
            nav.first.TransformToVisual(commandBar).TransformPoint({0, 0}).X;
        double navRight = nav.last.TransformToVisual(commandBar)
                              .TransformPoint({0, 0})
                              .X +
                          nav.last.ActualWidth();
        double leftDelta = navLeft - inset;
        double rightDelta = (commandWidth - navRight) - inset;
        if (std::abs(leftDelta) >= 1) {
            auto margin = nav.first.Margin();
            margin.Left -= leftDelta;
            SaveAndSet(s, nav.first, mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(margin));
        }
        if (std::abs(rightDelta) >= 1) {
            auto margin = nav.last.Margin();
            margin.Right -= rightDelta;
            SaveAndSet(s, nav.last, mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(margin));
        }
        if (std::abs(leftDelta) >= 1 || std::abs(rightDelta) >= 1) {
            Wh_Log(L"Address bar insets moved by %.1f, %.1f to %.1f (%s .. "
                   L"%s, %s .. %s)",
                   leftDelta, rightDelta, inset,
                   winrt::get_class_name(nav.first).c_str(),
                   winrt::get_class_name(nav.last).c_str(),
                   winrt::get_class_name(command.first).c_str(),
                   winrt::get_class_name(command.last).c_str());
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

void SetBackgroundOf(WindowState* s,
                     mux::DependencyObject const& object,
                     muxm::Brush const& brush) {
    if (auto panel = object.try_as<muxc::Panel>())
        SaveAndSet(s, panel, muxc::Panel::BackgroundProperty(), brush);
    else if (auto control = object.try_as<muxc::Control>())
        SaveAndSet(s, control, muxc::Control::BackgroundProperty(), brush);
    else if (auto border = object.try_as<muxc::Border>())
        SaveAndSet(s, border, muxc::Border::BackgroundProperty(), brush);
}

void StyleCommandBar(WindowState* s,
                     mux::FrameworkElement const& commandBarControl);
void TryApplyHeader(WindowState* s);
void Relayout(WindowState* s);

HWND FindIsland(HWND hWnd);
HWND WindowFromPointReal(POINT pt);

constexpr WCHAR kCaptionPatchName[] = L"MacOSFinderExplorerCaptionPatch";

// A horizontal gradient: `color` between `left` and `right` (fractions of the
// width), transparent elsewhere.
muxm::LinearGradientBrush BandBrush(double left, double right,
                                   winrt::Windows::UI::Color color) {
    muxm::LinearGradientBrush brush;
    brush.StartPoint(wf::Point{0, 0});
    brush.EndPoint(wf::Point{1, 0});
    auto clear = color;
    clear.A = 0;
    double offsets[4] = {left, left, right, right};
    for (int i = 0; i < 4; i++) {
        muxm::GradientStop stop;
        stop.Color(i == 1 || i == 2 ? color : clear);
        stop.Offset(offsets[i]);
        brush.GradientStops().Append(stop);
    }
    return brush;
}

// The element of the mod at the bottom of the tab row (see captionPatch),
// found by its name so there's only one.
muxc::Border EnsureCaptionPatch(WindowState* s,
                                mux::FrameworkElement const& row) {
    auto grid = row.try_as<muxc::Grid>();
    if (!grid)
        return nullptr;
    auto children = grid.Children();
    for (uint32_t i = 0; i < children.Size(); i++) {
        auto border = children.GetAt(i).try_as<muxc::Border>();
        if (border && border.Name() == kCaptionPatchName)
            return border;
    }
    muxc::Border patch;
    patch.Name(kCaptionPatchName);
    patch.IsHitTestVisible(false);
    patch.Visibility(mux::Visibility::Collapsed);
    // The background inside the border only: the border is the part below
    // the caption buttons.
    patch.BackgroundSizing(muxc::BackgroundSizing::InnerBorderEdge);
    // Covers the whole row like its background, padding included.
    auto padding = grid.Padding();
    patch.Margin(mux::Thickness{-padding.Left, -padding.Top, -padding.Right,
                                -padding.Bottom});
    muxc::Grid::SetRowSpan(patch, 16);
    muxc::Grid::SetColumnSpan(patch, 16);
    children.InsertAt(0, patch);
    s->captionPatch = TryMakeWeak(patch);
    return patch;
}

// The window of File Explorer's title bar which handles the caption buttons:
// it hit-tests them as HTMINBUTTON, HTMAXBUTTON and HTCLOSE, at the same
// places the system draws them and their hover.
HWND FindTitleBarWindow(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child, L"TITLE_BAR_SCAFFOLDING_WINDOW_CLASS")) {
            return child;
        }
    }
    return nullptr;
}

// The caption button at a point in screen pixels: 0 minimize, 1 maximize,
// 2 close, -1 none.
int CaptionButtonAt(HWND titleBar, int x, int y) {
    DWORD_PTR result = HTNOWHERE;
    if (!SendMessageTimeoutW(titleBar, WM_NCHITTEST, 0, MAKELPARAM(x, y),
                             SMTO_ABORTIFHUNG, 50, &result)) {
        return -1;
    }
    switch (static_cast<LRESULT>(result)) {
        case HTMINBUTTON:
            return 0;
        case HTMAXBUTTON:
            return 1;
        case HTCLOSE:
            return 2;
    }
    return -1;
}

// Without the title bar window: the buttons are at the right of their
// bounds, which have some extra room left of them (about 8 DIPs at 125%).
double EstimateCaptionButtonWidth(HWND hWnd, RECT const& bounds) {
    UINT dpi = GetDpiForWindow(hWnd);
    double extra = 8.0 * (dpi ? dpi : 96) / 96;
    int width = bounds.right - bounds.left;
    return (width > extra * 2 ? width - extra : width) / 3.0;
}

// Finds the caption buttons' edges (captionEdges) by hit-testing the title
// bar, once for each size of their bounds. Hit-testing also moves the title
// bar's hover to the point tested, so this tests as few points as it can
// (a binary search per edge) and then tests the cursor again, which puts the
// hover back on the button under it before anything is drawn.
bool MeasureCaptionButtons(WindowState* s,
                           HWND titleBar,
                           RECT const& bounds,
                           POINT cursor) {
    SIZE size{bounds.right - bounds.left, bounds.bottom - bounds.top};
    if (size.cx == s->captionLayoutSize.cx &&
        size.cy == s->captionLayoutSize.cy) {
        return true;
    }
    // Along a row the hit-test goes: caption, minimize, maximize, close.
    // Edge k is the first x whose button is k or further right.
    int edges[4];
    for (int k = 0; k < 3; k++) {
        int lo = bounds.left, hi = bounds.right;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (CaptionButtonAt(titleBar, mid, cursor.y) >= k)
                hi = mid;
            else
                lo = mid + 1;
        }
        edges[k] = lo - bounds.left;
    }
    edges[3] = size.cx;
    CaptionButtonAt(titleBar, cursor.x, cursor.y);
    for (int k = 0; k < 3; k++) {
        if (edges[k] >= edges[k + 1])
            return false;
    }
    std::copy(std::begin(edges), std::end(edges), s->captionEdges);
    s->captionLayoutSize = size;
    return true;
}

// Clears the tab row's tint under the caption button the mouse is over
// (minimize, maximize, close), and puts it back once the mouse leaves.
// Solid themes: their opaque tint would hide the buttons, which the system
// draws under the island. It's kept off all three for good (kCaptionAll):
// there the window's caption color is the theme's (ApplyBackdrop), and the
// buttons and their own hover show as they are.
constexpr int kCaptionAll = 3;

// The caption tint follows the mouse with a short timer, which only runs
// while there's something to follow: it's started by the mouse moving over
// the window and by the window changing, and stops itself once neither
// happened for a while and no button is hovered (see OnCaptionTimer).
void StartCaptionTimer(WindowState* s) {
    s->captionActive = GetTickCount64();
    if (!s->captionTimer && s->overlay && !g_unloading)
        s->captionTimer = SetTimer(s->overlay, kTimerCaption, 40, nullptr);
}

void UpdateCaptionTint(WindowState* s);

void OnCaptionTimer(WindowState* s) {
    // Nothing of a minimized window is shown: it's updated once restored.
    if (!IsIconic(s->hWnd))
        UpdateCaptionTint(s);
    // A hovered button is followed until the mouse leaves it, which may be
    // to another window, sending this one nothing.
    bool hovered = s->captionHover >= 0 && s->captionHover < kCaptionAll;
    if (!hovered && GetTickCount64() - s->captionActive > 500) {
        KillTimer(s->overlay, kTimerCaption);
        s->captionTimer = false;
    }
}

void UpdateTitleMouseHook(WindowState* s);

// Mouse input of the window's thread (GetMessageHookProc).
void HandleCaptionMouse(MSG const* msg) {
    switch (msg->message) {
        case WM_MOUSEMOVE:
        case WM_NCMOUSEMOVE:
        case WM_POINTERUPDATE:
        case WM_NCPOINTERUPDATE:
            break;
        default:
            return;
    }
    HWND root = msg->hwnd ? GetAncestor(msg->hwnd, GA_ROOT) : nullptr;
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (s && s->tintGradient)
        StartCaptionTimer(s);
    if (s)
        UpdateTitleMouseHook(s);
}

void UpdateCaptionTint(WindowState* s) {
    if (!s->tintGradient)
        return;
    int hover = -1;
    RECT bounds{};
    RECT window{};
    POINT cursor{};
    HWND titleBar = nullptr;
    double buttonWidth = 0;
    // Most ticks the cursor is elsewhere and no button is tinted: nothing to
    // do, without asking DWM for the buttons or looking up the window under
    // the cursor.
    if (s->captionHover == -1 &&
        GetWindowRect(s->hWnd, &window) && GetCursorPos(&cursor) &&
        !PtInRect(&window, cursor)) {
        return;
    }
    bool haveBounds =
        GetWindowRect(s->hWnd, &window) &&
        SUCCEEDED(DwmGetWindowAttribute(s->hWnd, DWMWA_CAPTION_BUTTON_BOUNDS,
                                        &bounds, sizeof(bounds))) &&
        bounds.right > bounds.left;
    if (haveBounds)
        OffsetRect(&bounds, window.left, window.top);
    if (haveBounds && GetCursorPos(&cursor) &&
        GetAncestor(WindowFromPointReal(cursor), GA_ROOT) == s->hWnd) {
        if (PtInRect(&bounds, cursor)) {
            titleBar = FindTitleBarWindow(s->hWnd);
            if (titleBar) {
                hover = CaptionButtonAt(titleBar, cursor.x, cursor.y);
            } else {
                buttonWidth = EstimateCaptionButtonWidth(s->hWnd, bounds);
                int fromRight =
                    buttonWidth > 0
                        ? (int)((bounds.right - cursor.x) / buttonWidth)
                        : 3;
                if (fromRight < 3)
                    hover = 2 - fromRight;
            }
        }
    }
    // The band under all three buttons follows the window's size (below).
    if (hover == s->captionHover && hover != kCaptionAll)
        return;

    // The hovered button's left and right edges, in screen pixels.
    double buttonLeft = 0, buttonRight = 0;
    if (hover == kCaptionAll) {
        buttonLeft = bounds.left;
        buttonRight = bounds.right;
    } else if (hover >= 0 && titleBar && MeasureCaptionButtons(s, titleBar, bounds,
                                                        cursor)) {
        buttonLeft = bounds.left + s->captionEdges[hover];
        buttonRight = bounds.left + s->captionEdges[hover + 1];
    } else if (hover >= 0) {
        if (buttonWidth <= 0)
            buttonWidth = EstimateCaptionButtonWidth(s->hWnd, bounds);
        buttonLeft = bounds.right - (3 - hover) * buttonWidth;
        buttonRight = bounds.right - (2 - hover) * buttonWidth;
    }

    try {
        auto object = s->tintRow.get();
        auto row = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        HWND island = FindIsland(s->hWnd);
        RECT islandRect{};
        double width = row ? row.ActualWidth() : 0;
        double height = row ? row.ActualHeight() : 0;
        if (!row || !row.XamlRoot() || !island ||
            !GetWindowRect(island, &islandRect) || width <= 0) {
            return;
        }
        auto stops = s->tintGradient.GradientStops();
        if (stops.Size() != 6)
            return;
        auto tintColor = stops.GetAt(0).Color();
        auto clearColor = tintColor;
        clearColor.A = 0;
        // Close: cleared, its own red is opaque. Minimize and maximize: their
        // hover is a faint white, so cleared they'd show the bare backdrop;
        // the tint stays there, lighter and weaker, so the button brightens
        // while keeping the theme's color.
        auto hoverColor = clearColor;
        if (hover != 2 && hover != kCaptionAll) {
            COLORREF lighter = MixColor(
                RGB(tintColor.R, tintColor.G, tintColor.B),
                g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0), 0.08f);
            hoverColor = XamlColor(
                lighter, static_cast<BYTE>(std::lround(tintColor.A * 0.55)));
        }
        double left = 1, right = 1, top = 0;
        if (hover >= 0) {
            double scale = row.XamlRoot().RasterizationScale();
            auto origin = row.TransformToVisual(nullptr).TransformPoint(
                wf::Point{0, 0});
            auto toRow = [&](double screenX) {
                double x = (screenX - islandRect.left) / scale - origin.X;
                return std::clamp(x / width, 0.0, 1.0);
            };
            left = toRow(buttonLeft);
            right = hover == 2 || hover == kCaptionAll ? 1.0
                                                       : toRow(buttonRight);
            // The tab row is taller than the buttons.
            top = std::clamp(
                (bounds.bottom - islandRect.top) / scale - origin.Y, 0.0,
                std::max(height, 0.0));
        }
        if (hover == kCaptionAll && s->captionHover == kCaptionAll &&
            std::abs(left - s->captionBand[0]) < 1e-4 &&
            std::abs(top - s->captionBand[1]) < 0.5) {
            return;
        }
        s->captionHover = hover;
        s->captionBand[0] = left;
        s->captionBand[1] = top;

        // The row's gradient is cleared between left and right, over its
        // whole height. The patch puts the hover color back above the
        // buttons' bottom and the tint below it. Without the patch the hover
        // color is used over the whole height.
        muxc::Border patch{nullptr};
        try {
            patch = EnsureCaptionPatch(s, row);
        } catch (...) {
        }
        auto bandColor = patch ? clearColor : hoverColor;
        double offsets[6] = {0, left, left, right, right, 1};
        for (uint32_t i = 0; i < 6; i++) {
            auto stop = stops.GetAt(i);
            stop.Offset(offsets[i]);
            stop.Color(hover >= 0 && (i == 2 || i == 3) ? bandColor : tintColor);
        }
        if (patch) {
            if (hover < 0) {
                patch.Visibility(mux::Visibility::Collapsed);
            } else {
                patch.Background(BandBrush(left, right, hoverColor));
                patch.BorderBrush(BandBrush(left, right, tintColor));
                patch.BorderThickness(
                    mux::Thickness{0, 0, 0, std::max(height - top, 0.0)});
                patch.Visibility(mux::Visibility::Visible);
            }
        }
    } catch (...) {
    }
}

// In light mode, the address bar and the search box have a 70% white
// background, made for File Explorer's gray header: on the panel (white by
// default) they would not show. They get a faint gray instead.
void ApplyLightInputs(WindowState* s, mux::FrameworkElement const& navBar) {
    if (g_darkMode)
        return;
    muxm::SolidColorBrush fill(XamlColor(RGB(0, 0, 0), 0x0D));
    muxm::SolidColorBrush border(XamlColor(RGB(0, 0, 0), 0x0F));
    if (auto address = FindByName(navBar, L"FileExplorerAddressBarGrid")) {
        if (auto root = FindByName(address, L"PART_LayoutRoot")
                            .try_as<muxc::Panel>()) {
            if (root.Background() != fill)
                SaveAndSet(s, root, muxc::Panel::BackgroundProperty(), fill);
        }
    }
    if (auto search = FindByName(navBar, L"FileExplorerSearchBox")
                          .try_as<muxc::Control>()) {
        if (search.Background() != fill) {
            SaveAndSet(s, search, muxc::Control::BackgroundProperty(), fill);
            SaveAndSet(s, search, muxc::Control::BorderBrushProperty(), border);
        }
    }
}

// Some of File Explorer's icons (New, Details, the preview pane, the address
// bar's root) are SVG files of its dark or light mode, chosen when they're
// created: after a mode change (the color mode setting, or Windows), they keep
// the other mode's colors, white on light or dark on dark. Their files are
// switched to the current mode's.
void ApplyThemeIcons(WindowState* s, mux::DependencyObject const& root) {
    PCWSTR want = g_darkMode ? L"/theme-dark/" : L"/theme-light/";
    PCWSTR other = g_darkMode ? L"/theme-light/" : L"/theme-dark/";
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto image = child.try_as<muxc::Image>()) {
            auto svg = image.Source().try_as<muxm::Imaging::SvgImageSource>();
            auto uri = svg ? svg.UriSource() : nullptr;
            if (uri) {
                std::wstring text(uri.AbsoluteUri());
                size_t at = text.find(other);
                if (at != std::wstring::npos) {
                    auto weak = TryMakeWeak(svg);
                    if (weak) {
                        s->themeIcons.push_back({weak, uri.AbsoluteUri()});
                        text.replace(at, wcslen(other), want);
                        svg.UriSource(wf::Uri(text));
                    }
                }
            }
            continue;
        }
        ApplyThemeIcons(s, child);
    }
}

void RestoreThemeIcons(WindowState* s) {
    for (auto const& [weak, original] : s->themeIcons) {
        try {
            if (auto object = weak.get()) {
                object.as<muxm::Imaging::SvgImageSource>().UriSource(
                    wf::Uri(original));
            }
        } catch (...) {
        }
    }
    s->themeIcons.clear();
}

void ApplyAddressBarParts(WindowState* s, mux::FrameworkElement const& navBar) {
    try {
        ApplyThemeIcons(s, navBar);
        if (auto object = s->commandBarControl.get())
            ApplyThemeIcons(s, object.as<mux::DependencyObject>());
        ApplyLightInputs(s, navBar);
        ApplyPanelTop(s, navBar);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// Hides the address bar's navigation buttons, or sets the gap between them.
// Also run each time the header is laid out: when the header is first
// applied the buttons may not be created yet, and they may be recreated.
void ApplyNavButtons(WindowState* s, mux::FrameworkElement const& navBar) {
    static PCWSTR const kNavButtonNames[] = {L"backButton", L"forwardButton",
                                             L"upButton", L"refreshButton"};
    ApplyAddressBarParts(s, navBar);
    for (int i = 0; i < 4; i++) try {
        mux::FrameworkElement button{nullptr};
        if (auto object = s->navButtons[i].get())
            button = object.try_as<mux::FrameworkElement>();
        if (!button || !muxm::VisualTreeHelper::GetParent(button)) {
            button = FindByName(navBar, kNavButtonNames[i]);
            s->navButtons[i] = button ? TryMakeWeak(button) : nullptr;
            s->navButtonBase[i] = button ? button.Margin() : mux::Thickness{};
        }
        if (!button)
            continue;
        if (g_settings.navButtonsInSidebar || g_settings.navButtonsInTabs) {
            if (button.Visibility() != mux::Visibility::Collapsed) {
                SaveAndSet(s, button, mux::UIElement::VisibilityProperty(),
                           winrt::box_value(mux::Visibility::Collapsed));
            }
        } else if (g_settings.navButtonGap != 0 && i < 3) {
            // Only the right side: AlignHeaderInsets moves the first
            // button's left side.
            auto margin = button.Margin();
            double right = s->navButtonBase[i].Right + g_settings.navButtonGap;
            if (margin.Right != right) {
                margin.Right = right;
                SaveAndSet(s, button, mux::FrameworkElement::MarginProperty(),
                           winrt::box_value(margin));
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

bool ApplyHeader(WindowState* s, mux::XamlRoot const& xamlRoot) {
    auto content = xamlRoot.Content();
    if (!content)
        return false;

    auto navBar =
        FindElement(content, {L"FileExplorerExtensions.NavigationBarControl"},
                    nullptr);
    if (!navBar)
        return false;
    auto commandBarControl = FindElement(
        content,
        {L"FileExplorerExtensions.CommandBarControl_Wave1",
         L"FileExplorerExtensions.CommandBarControl"},
        nullptr);

    double radius = g_settings.panelRadius;
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
    // A translucent panel is drawn as a whole by the sidebar window, behind
    // the header; an opaque one by ApplyPanelTop.

    s->navBase = navBar.Margin();
    SaveAndSet(s, navBar, mux::FrameworkElement::MarginProperty(),
               winrt::box_value(s->navBase));
    s->navBar = TryMakeWeak(navBar);

    ApplyNavButtons(s, navBar);
    if (auto grid = FindByName(navBar, L"NavigationBarControlGrid")
                        .try_as<muxc::Grid>()) {
        // In light mode, the panel's top is drawn by ApplyPanelTop.
        SaveAndSet(s, grid, muxc::Panel::BackgroundProperty(), transparent);
        SaveAndSet(s, grid, muxc::Grid::CornerRadiusProperty(),
                   winrt::box_value(mux::CornerRadius{radius, radius, 0, 0}));
    }

    s->headerApplied = true;
    if (commandBarControl)
        StyleCommandBar(s, commandBarControl);

    // Room for the sidebar button left of the tabs, where the tabs were last
    // lined up.
    if (auto tabList = FindByName(content, L"TabListView")) {
        s->tabListBase = tabList.Margin();
        double cached = LoadShift(L"tabShift10", &g_tabShiftDip);
        if (cached != kUnknownShift)
            s->storedTabShift10 = static_cast<int>(std::lround(cached * 10));
        s->tabListShift = (cached != kUnknownShift ? cached : kTabsShift) +
                          PanelTabsExtraDip(s);
        // Saved for the restore; ApplyTabShift sets it.
        SaveAndSet(s, tabList, mux::FrameworkElement::MarginProperty(),
                   winrt::box_value(s->tabListBase));
        ApplyTabShift(s, tabList);
        s->tabList = TryMakeWeak(tabList);
    }

    // The tab row shows the backdrop directly; give it the same tint as the
    // sidebar.
    if (BackdropTintColor tint = BackdropTint(); tint.alpha > 0) {
        muxm::SolidColorBrush tintBrush(XamlColor(
            tint.color, static_cast<BYTE>(std::lround(tint.alpha * 255))));
        // Only the tab row, so that the panel part of the header has the same
        // backdrop under it as the file list. The whole island otherwise.
        size_t before = s->saved.size();
        if (auto tabRow = FindByName(content, L"TabContainerGrid")) {
            // The caption buttons are drawn by the system under the island,
            // so the tint dims them, hover colors included. The tint is a
            // gradient whose middle stops (hard edges) are moved under the
            // caption button the mouse is over and made transparent there,
            // so its hover and pressed colors show (UpdateCaptionTint).
            auto color = XamlColor(
                tint.color, static_cast<BYTE>(std::lround(tint.alpha * 255)));
            muxm::LinearGradientBrush gradient;
            // Horizontal: the default is diagonal, which slants the edges.
            gradient.StartPoint(wf::Point{0, 0});
            gradient.EndPoint(wf::Point{1, 0});
            for (double offset : {0.0, 1.0, 1.0, 1.0, 1.0, 1.0}) {
                muxm::GradientStop stop;
                stop.Color(color);
                stop.Offset(offset);
                gradient.GradientStops().Append(stop);
            }
            SetBackgroundOf(s, tabRow, gradient);
            s->tabRowTinted = s->saved.size() > before;
            if (s->tabRowTinted) {
                s->tintGradient = gradient;
                s->tintRow = TryMakeWeak(tabRow);
                s->captionHover = -1;
                StartCaptionTimer(s);
            }
        }
        if (!s->tabRowTinted) {
            SetBackgroundOf(s, content, tintBrush);
            s->islandTinted = s->saved.size() > before;
        }
    }

    // The panel follows the header as soon as it's laid out.
    try {
        HWND hWnd = s->hWnd;
        auto token = navBar.LayoutUpdated(
            [hWnd](wf::IInspectable const&, wf::IInspectable const&) {
                if (g_unloading)
                    return;
                WindowState* state = FindWindowState(hWnd);
                if (!state || state->layoutPosted || !state->overlay)
                    return;
                state->layoutPosted = true;
                PostMessageW(state->overlay, kMsgHeaderLayout, 0, 0);
            });
        auto weakNav = TryMakeWeak(navBar);
        s->layoutRevoker = [weakNav, token]() {
            if (auto object = weakNav.get())
                object.as<mux::FrameworkElement>().LayoutUpdated(token);
        };
    } catch (...) {
    }

    UpdateHeaderMargins(s);
    UpdateRoundedTabs(s);
    // The margins (the gap) change the header's height, which File Explorer
    // only asks for again on a resize: a window that was open while the mod
    // was reloaded would keep the height it had without the mod, its rows
    // squeezed.
    if (s->overlay)
        PostMessageW(s->overlay, kMsgHeaderHeight, 0, 0);
    Wh_Log(L"Header moved into the panel for window %08X",
           (DWORD)(ULONG_PTR)s->hWnd);
    return true;
}

// The "Show the command bar" setting: hidden, the command bar is collapsed.
// File Explorer's header is a grid: the tabs (Auto), then the address bar and
// the command bar, which share the rest (star rows). So the command bar's row
// is made Auto (nothing, collapsed), and the header is shortened so that the
// address bar's row keeps the height it has with the command bar shown
// (GetDesiredSize hook). The tab row's height and the address bar's share are
// measured (and remembered, for windows where it's hidden from the start).
constexpr int kHeaderGap = 6;
std::atomic<int> g_tabRowDip{-1};
std::atomic<int> g_navSharePct{-1};

int StoredInt(std::atomic<int>& cache, PCWSTR name, int min, int max) {
    int value = cache;
    if (value < 0) {
        value = Wh_GetIntValue(name, 0);
        if (value < min || value > max)
            value = 0;
        cache = value;
    }
    return value;
}

void StoreInt(std::atomic<int>& cache, PCWSTR name, int value, int min, int max) {
    if (value < min || value > max ||
        value == StoredInt(cache, name, min, max)) {
        return;
    }
    Wh_Log(L"%s: %d", name, value);
    cache = value;
    Wh_SetIntValue(name, value);
}

// The height of the tab row, in DIPs; 0 if not known yet.
int TabRowDip() {
    return StoredInt(g_tabRowDip, L"tabRow", 16, 120);
}

// The address bar's share of the room below the tabs with the command bar
// shown, in percent; 0 if not known yet.
int NavSharePct() {
    return StoredInt(g_navSharePct, L"navShare", 10, 90);
}

// With both rows shown, the gap above the command bar's buttons (to the
// address bar) is made the same as the one below them (to the command bar's
// bottom line): File Explorer's gap above is larger. The header is shortened
// by the difference, the trim. Measured once, in tenths of DIPs, on File
// Explorer's own layout (star rows) in a new window, and remembered, for the
// header gap on and off (it changes the address bar's row): the address bar's
// row height, the command bar's row height, and the trim. Then the address
// bar's row gets its height (fixed), the command bar's row its height minus
// the trim, and the command bar a negative top margin of the trim, so that it
// keeps its height and what's inside it doesn't move.
struct RowLayout {
    std::atomic<int> nav{-1};
    std::atomic<int> commandBar{-1};
    std::atomic<int> trim{INT_MIN};
    // The stored trim was read (it may be unknown: INT_MIN). Without this,
    // an unknown trim was read from the mod's storage on every layout.
    std::atomic<bool> trimRead{false};
};
RowLayout g_rowLayout[2];

bool HeaderGapActive();
extern std::atomic<bool> g_headerGapHooked;

// Whether the header gap is on with the address bar shown: the row heights
// are measured and used for that state.
int RowLayoutGap() {
    return g_headerGapHooked && g_settings.headerInPanel ? 1 : 0;
}

struct RowLayoutValues {
    double nav = 0;
    double commandBar = 0;
    double trim = 0;
    bool heightsKnown = false;
    bool known = false;
};

RowLayoutValues GetRowLayout() {
    int gap = HeaderGapActive() ? 1 : 0;
    auto& layout = g_rowLayout[gap];
    std::wstring suffix = gap ? L"Gap" : L"";
    int nav = StoredInt(layout.nav, (L"navRow10" + suffix).c_str(), 200, 1500);
    int commandBar = StoredInt(layout.commandBar,
                               (L"commandRow10" + suffix).c_str(), 200, 1500);
    int trim = layout.trim;
    if (trim == INT_MIN && !layout.trimRead) {
        trim = Wh_GetIntValue((L"commandTrim10" + suffix).c_str(), INT_MIN);
        if (trim != INT_MIN && (trim < 0 || trim > 300))
            trim = INT_MIN;
        layout.trim = trim;
        layout.trimRead = true;
    }
    RowLayoutValues values;
    values.heightsKnown = nav && commandBar;
    values.known =
        values.heightsKnown && trim != INT_MIN && trim < commandBar;
    if (values.heightsKnown) {
        values.nav = nav / 10.0;
        values.commandBar = commandBar / 10.0;
    }
    if (values.known)
        values.trim = trim / 10.0;
    return values;
}

// With a row hidden, the shown one gets the height it has with both shown,
// so the header's height is exact (no share of the rest, which would depend
// on how far the rows were laid out when File Explorer asks).
bool HiddenRowLayoutActive() {
    return (!g_settings.showAddressBar || !g_settings.showCommandBar) &&
           GetRowLayout().heightsKnown;
}

// With the address bar hidden, the command bar is the header's first row and
// is placed like the address bar: the gap above the panel, then its buttons as
// far below the panel's top as the address bar is (the inset). The command
// bar's buttons are further down in it than the address bar is in its row;
// the difference, in tenths of DIPs, is measured with both rows shown.
std::atomic<int> g_commandInset10{INT_MIN};

double CommandInsetDip() {
    int value = g_commandInset10;
    if (value == INT_MIN) {
        value = Wh_GetIntValue(L"commandInset10", INT_MIN);
        if (value != INT_MIN && (value < -200 || value > 200))
            value = INT_MIN;
        g_commandInset10 = value;
    }
    return value == INT_MIN ? 0 : value / 10.0;
}

bool CommandInsetKnown() {
    CommandInsetDip();
    return g_commandInset10 != INT_MIN;
}

// Whether the command bar is the header's first row, below the gap.
bool CommandBarFirstWithGap() {
    return !g_settings.showAddressBar && g_settings.showCommandBar &&
           HeaderGapActive();
}

// The command bar's top margin, added to its own, in that case: the gap,
// minus the part of the command bar above the inset.
double CommandBarFirstMarginDip() {
    return CommandBarFirstWithGap() ? kHeaderGap - CommandInsetDip() : 0;
}

// Whether the header's rows get the layout above.
bool RowLayoutActive() {
    return g_settings.showAddressBar && g_settings.showCommandBar &&
           GetRowLayout().known;
}

double CommandBarTrimDip() {
    return RowLayoutActive() ? GetRowLayout().trim : 0;
}

void StoreRowLayout(double nav, double commandBar, double trim) {
    int gap = HeaderGapActive() ? 1 : 0;
    auto& layout = g_rowLayout[gap];
    std::wstring suffix = gap ? L"Gap" : L"";
    int trim10 = static_cast<int>(std::lround(trim * 10));
    int commandBar10 = static_cast<int>(std::lround(commandBar * 10));
    if (trim >= 0 && (trim10 > 300 || trim10 >= commandBar10))
        return;
    StoreInt(layout.nav, (L"navRow10" + suffix).c_str(),
             static_cast<int>(std::lround(nav * 10)), 200, 1500);
    StoreInt(layout.commandBar, (L"commandRow10" + suffix).c_str(),
             commandBar10, 200, 1500);
    if (trim < 0)  // Only the heights.
        return;
    Wh_Log(L"commandTrim10%s: %d", suffix.c_str(), trim10);
    layout.trim = trim10;
    Wh_SetIntValue((L"commandTrim10" + suffix).c_str(), trim10);
}

// The header grid, and the rows of the tabs, the address bar and the command
// bar.
struct HeaderRows {
    muxc::Grid grid{nullptr};
    mux::FrameworkElement navBar{nullptr};
    int tabs = -1;
    int nav = -1;
    int commandBar = -1;
};

HeaderRows GetHeaderRows(mux::FrameworkElement const& commandBarControl) {
    HeaderRows rows;
    auto grid =
        muxm::VisualTreeHelper::GetParent(commandBarControl).try_as<muxc::Grid>();
    if (!grid)
        return rows;
    int count = static_cast<int>(grid.RowDefinitions().Size());
    int children = muxm::VisualTreeHelper::GetChildrenCount(grid);
    for (int i = 0; i < children; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(grid, i)
                         .try_as<mux::FrameworkElement>();
        if (!child)
            continue;
        auto name = winrt::get_class_name(child);
        int row = muxc::Grid::GetRow(child);
        if (name == L"FileExplorerExtensions.FileExplorerTabControl")
            rows.tabs = row;
        else if (name == L"FileExplorerExtensions.NavigationBarControl") {
            rows.nav = row;
            rows.navBar = child;
        }
    }
    rows.commandBar = muxc::Grid::GetRow(commandBarControl);
    if (rows.tabs < 0 || rows.nav < 0 || rows.tabs >= count ||
        rows.nav >= count || rows.commandBar >= count ||
        rows.nav == rows.commandBar) {
        return {};
    }
    rows.grid = grid;
    return rows;
}

// The room the Finder look added to the tab row (the tab list's extra top and
// bottom margins), in DIPs.
double FinderTabRowAdded(WindowState* s) {
    try {
        auto object = s->tabList.get();
        if (auto tabList =
                object ? object.try_as<mux::FrameworkElement>() : nullptr) {
            auto margin = tabList.Margin();
            return std::max(0.0, margin.Top - s->tabListBase.Top) +
                   std::max(0.0, margin.Bottom - s->tabListBase.Bottom);
        }
    } catch (...) {
    }
    return 0;
}

// Measures the tab row, and the share of the address bar while the command
// bar's row is still a star row.
void MeasureHeaderRows(HeaderRows const& rows, double extra = 0) {
    auto definitions = rows.grid.RowDefinitions();
    // File Explorer's own tab row, without the room the Finder look adds
    // (added again to the header's height, XamlIslandViewAdapter hook).
    double tabs = definitions.GetAt(rows.tabs).ActualHeight() - extra;
    if (tabs > 0) {
        StoreInt(g_tabRowDip, L"tabRow", static_cast<int>(std::lround(tabs)),
                 16, 120);
    }
    auto nav = definitions.GetAt(rows.nav).Height();
    auto commandBar = definitions.GetAt(rows.commandBar).Height();
    if (nav.GridUnitType == mux::GridUnitType::Star &&
        commandBar.GridUnitType == mux::GridUnitType::Star &&
        nav.Value + commandBar.Value > 0) {
        StoreInt(g_navSharePct, L"navShare",
                 static_cast<int>(std::lround(
                     100 * nav.Value / (nav.Value + commandBar.Value))),
                 10, 90);
    }
}

muxc::Grid CommandBarRootGrid(mux::FrameworkElement const& commandBarControl);
void ApplyCommandBarVisibility(WindowState* s,
                               mux::FrameworkElement const& commandBarControl);

// Measures the row layout (RowLayout) in a new window, on File Explorer's own
// layout, and applies it.
void MeasureCommandInset(WindowState* s) {
    if (!g_settings.showAddressBar || !g_settings.showCommandBar ||
        CommandInsetKnown()) {
        return;
    }
    try {
        auto navObject = s->navBar.get();
        auto commandObject = s->commandBarControl.get();
        auto navBar =
            navObject ? navObject.try_as<mux::FrameworkElement>() : nullptr;
        auto commandBar = commandObject
                              ? commandObject.try_as<mux::FrameworkElement>()
                              : nullptr;
        if (!navBar || !commandBar ||
            navBar.Visibility() != mux::Visibility::Visible ||
            commandBar.Visibility() != mux::Visibility::Visible) {
            return;
        }
        auto address = FindByName(navBar, L"FileExplorerAddressBarGrid");
        mux::FrameworkElement inner{nullptr};
        if (auto details = FindByName(commandBar, L"PaneToggle")) {
            for (PCWSTR name : {L"AppBarToggleButtonInnerBorder",
                                L"AppBarButtonInnerBorder"}) {
                if ((inner = FindByName(details, name)))
                    break;
            }
        }
        if (!address || !inner || address.ActualHeight() <= 0 ||
            inner.ActualHeight() <= 0) {
            return;
        }
        auto y = [](mux::FrameworkElement const& e,
                    mux::FrameworkElement const& in) {
            return e.TransformToVisual(in).TransformPoint({0, 0}).Y;
        };
        double inset = y(inner, commandBar) - y(address, navBar);
        int value = static_cast<int>(std::lround(inset * 10));
        if (value < -200 || value > 200)
            return;
        Wh_Log(L"commandInset10: %d", value);
        g_commandInset10 = value;
        Wh_SetIntValue(L"commandInset10", value);
    } catch (...) {
    }
}

void MeasureRowLayout(WindowState* s) {
    MeasureCommandInset(s);
    if (!s->fresh || !g_settings.showAddressBar || !g_settings.showCommandBar ||
        GetRowLayout().known) {
        return;
    }
    try {
        auto navObject = s->navBar.get();
        auto commandObject = s->commandBarControl.get();
        auto navBar =
            navObject ? navObject.try_as<mux::FrameworkElement>() : nullptr;
        auto commandBar = commandObject
                              ? commandObject.try_as<mux::FrameworkElement>()
                              : nullptr;
        if (!navBar || !commandBar)
            return;
        HeaderRows rows = GetHeaderRows(commandBar);
        if (!rows.grid)
            return;
        auto definitions = rows.grid.RowDefinitions();
        auto navRow = definitions.GetAt(rows.nav);
        auto commandRow = definitions.GetAt(rows.commandBar);
        if (navRow.Height().GridUnitType != mux::GridUnitType::Star ||
            commandRow.Height().GridUnitType != mux::GridUnitType::Star) {
            return;
        }
        auto address = FindByName(navBar, L"FileExplorerAddressBarGrid");
        auto rootGrid = CommandBarRootGrid(commandBar);
        // A plain button of the command bar; its inner border is what
        // hovering it shows.
        mux::FrameworkElement inner{nullptr};
        if (auto details = FindByName(commandBar, L"PaneToggle")) {
            for (PCWSTR name : {L"AppBarToggleButtonInnerBorder",
                                L"AppBarButtonInnerBorder"}) {
                if ((inner = FindByName(details, name)))
                    break;
            }
        }
        if (!address || !rootGrid || !inner || address.ActualHeight() <= 0 ||
            inner.ActualHeight() <= 0 || navRow.ActualHeight() <= 0 ||
            commandRow.ActualHeight() <= 0) {
            return;
        }
        auto y = [&](mux::FrameworkElement const& e) {
            return e.TransformToVisual(rows.grid).TransformPoint({0, 0}).Y;
        };
        double above = y(inner) - (y(address) + address.ActualHeight());
        double line = y(rootGrid) + rootGrid.ActualHeight() -
                      rootGrid.BorderThickness().Bottom;
        double below = line - (y(inner) + inner.ActualHeight());
        if (above < 0 || below < 0)
            return;
        StoreRowLayout(navRow.ActualHeight(), commandRow.ActualHeight(),
                       std::max(above - below, 0.0));
        if (GetRowLayout().known) {
            ApplyCommandBarVisibility(s, commandBar);
            UpdateHeaderMargins(s);
        }
    } catch (...) {
    }
}

// With the command bar hidden from the start, the tab row may only be laid
// out later: measured then, and the header shortened.
void MeasureHiddenCommandBarHeader(WindowState* s) {
    if ((g_settings.showCommandBar && g_settings.showAddressBar) || TabRowDip())
        return;
    try {
        auto object = s->commandBarControl.get();
        auto commandBar =
            object ? object.try_as<mux::FrameworkElement>() : nullptr;
        HeaderRows rows =
            commandBar ? GetHeaderRows(commandBar) : HeaderRows{};
        if (!rows.grid)
            return;
        MeasureHeaderRows(rows, FinderTabRowAdded(s));
        if (TabRowDip() && s->overlay)
            PostMessageW(s->overlay, kMsgHeaderHeight, 0, 0);
    } catch (...) {
    }
}

// Whether a header row is hidden: its element collapsed, its row Auto.
bool HeaderRowHidden(HeaderRows const& rows,
                     mux::FrameworkElement const& element,
                     int row) {
    if (element.Visibility() != mux::Visibility::Collapsed)
        return false;
    return !rows.grid || rows.grid.RowDefinitions().GetAt(row).Height()
                                 .GridUnitType == mux::GridUnitType::Auto;
}

// Whether the "Show the command bar" and "Show the address bar" settings are
// applied (also checked with the command bar's styling, which is done again
// when File Explorer resets it).
bool CommandBarVisibilityApplied(
    mux::FrameworkElement const& commandBarControl) {
    HeaderRows rows = GetHeaderRows(commandBarControl);
    if (g_settings.showCommandBar && g_settings.showAddressBar) {
        // The row layout (RowLayout).
        if (!rows.grid || !RowLayoutActive())
            return true;
        auto definitions = rows.grid.RowDefinitions();
        return definitions.GetAt(rows.nav).Height().GridUnitType ==
                   mux::GridUnitType::Pixel &&
               definitions.GetAt(rows.commandBar).Height().GridUnitType ==
                   mux::GridUnitType::Pixel;
    }
    if (!g_settings.showCommandBar &&
        !HeaderRowHidden(rows, commandBarControl, rows.commandBar)) {
        return false;
    }
    if (!g_settings.showAddressBar && rows.grid &&
        !HeaderRowHidden(rows, rows.navBar, rows.nav)) {
        return false;
    }
    if (HiddenRowLayoutActive() && rows.grid) {
        auto definitions = rows.grid.RowDefinitions();
        int shown = g_settings.showAddressBar   ? rows.nav
                    : g_settings.showCommandBar ? rows.commandBar
                                                : -1;
        if (shown >= 0 && definitions.GetAt(shown).Height().GridUnitType !=
                              mux::GridUnitType::Pixel) {
            return false;
        }
    }
    return true;
}

void ApplyCommandBarVisibility(WindowState* s,
                               mux::FrameworkElement const& commandBarControl) {
    try {
        HeaderRows rows = GetHeaderRows(commandBarControl);
        if (rows.grid) {
            MeasureHeaderRows(rows, FinderTabRowAdded(s));
            // The row heights for hidden rows, while File Explorer's own
            // layout is still there (in a new window: one open before may
            // still have the header's height it had without the mod).
            auto definitions = rows.grid.RowDefinitions();
            auto navRow = definitions.GetAt(rows.nav);
            auto commandRow = definitions.GetAt(rows.commandBar);
            if (s->fresh && !GetRowLayout().heightsKnown &&
                navRow.Height().GridUnitType == mux::GridUnitType::Star &&
                commandRow.Height().GridUnitType == mux::GridUnitType::Star &&
                rows.navBar.Visibility() == mux::Visibility::Visible &&
                commandBarControl.Visibility() == mux::Visibility::Visible &&
                navRow.ActualHeight() > 0 && commandRow.ActualHeight() > 0 &&
                RowLayoutGap() == (HeaderGapActive() ? 1 : 0)) {
                StoreRowLayout(navRow.ActualHeight(),
                               commandRow.ActualHeight(), -1);
            }
        }
        if (CommandBarVisibilityApplied(commandBarControl))
            return;
        auto hide = [&](mux::FrameworkElement const& element, int row) {
            SaveAndSet(s, element, mux::UIElement::VisibilityProperty(),
                       winrt::box_value(mux::Visibility::Collapsed));
            if (rows.grid) {
                SaveAndSet(s, rows.grid.RowDefinitions().GetAt(row),
                           muxc::RowDefinition::HeightProperty(),
                           winrt::box_value(mux::GridLengthHelper::Auto()));
            }
        };
        if (RowLayoutActive() && rows.grid) {
            RowLayoutValues layout = GetRowLayout();
            auto definitions = rows.grid.RowDefinitions();
            SaveAndSet(s, definitions.GetAt(rows.nav),
                       muxc::RowDefinition::HeightProperty(),
                       winrt::box_value(mux::GridLength{
                           layout.nav, mux::GridUnitType::Pixel}));
            SaveAndSet(s, definitions.GetAt(rows.commandBar),
                       muxc::RowDefinition::HeightProperty(),
                       winrt::box_value(mux::GridLength{
                           layout.commandBar - layout.trim,
                           mux::GridUnitType::Pixel}));
        }
        if (!g_settings.showCommandBar)
            hide(commandBarControl, rows.commandBar);
        if (!g_settings.showAddressBar && rows.grid)
            hide(rows.navBar, rows.nav);
        if (HiddenRowLayoutActive() && rows.grid) {
            RowLayoutValues layout = GetRowLayout();
            auto definitions = rows.grid.RowDefinitions();
            if (g_settings.showAddressBar) {
                SaveAndSet(s, definitions.GetAt(rows.nav),
                           muxc::RowDefinition::HeightProperty(),
                           winrt::box_value(mux::GridLength{
                               layout.nav, mux::GridUnitType::Pixel}));
            }
            if (g_settings.showCommandBar) {
                SaveAndSet(s, definitions.GetAt(rows.commandBar),
                           muxc::RowDefinition::HeightProperty(),
                           winrt::box_value(mux::GridLength{
                               layout.commandBar + CommandBarFirstMarginDip(),
                               mux::GridUnitType::Pixel}));
            }
        }
        if (s->overlay)
            PostMessageW(s->overlay, kMsgHeaderHeight, 0, 0);
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

muxc::Grid CommandBarRootGrid(mux::FrameworkElement const& commandBarControl) {
    muxc::Grid rootGrid =
        FindByName(commandBarControl, L"CommandBarControlRootGrid")
            .try_as<muxc::Grid>();
    if (!rootGrid &&
        muxm::VisualTreeHelper::GetChildrenCount(commandBarControl) > 0) {
        rootGrid = muxm::VisualTreeHelper::GetChild(commandBarControl, 0)
                       .try_as<muxc::Grid>();
    }
    return rootGrid;
}

// Whether a background is still the one the mod set: transparent, or the
// panel color in light mode.
bool IsPanelBackground(muxm::Brush const& brush, bool allowPanel) {
    auto solid = brush ? brush.try_as<muxm::SolidColorBrush>() : nullptr;
    if (!solid)
        return false;
    auto color = solid.Color();
    if (color.A == 0)
        return true;
    COLORREF panel = PanelColor();
    return allowPanel && color.A == 255 && color.R == GetRValue(panel) &&
           color.G == GetGValue(panel) && color.B == GetBValue(panel);
}

// File Explorer may give the command bar its background back (it's dark
// then, instead of showing the panel), or replace it.
bool CommandBarStillStyled(mux::FrameworkElement const& commandBarControl) {
    if (!muxm::VisualTreeHelper::GetParent(commandBarControl))
        return false;
    if (!CommandBarVisibilityApplied(commandBarControl))
        return false;
    bool light = !g_darkMode;
    if (auto rootGrid = CommandBarRootGrid(commandBarControl)) {
        if (!IsPanelBackground(rootGrid.Background(), light))
            return false;
    }
    for (PCWSTR name :
         {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
        if (auto commandBar = FindByName(commandBarControl, name)
                                  .try_as<muxc::Control>()) {
            if (!IsPanelBackground(commandBar.Background(), false))
                return false;
        }
    }
    return true;
}

// The command bar can be created after the address bar.
void StyleCommandBar(WindowState* s,
                     mux::FrameworkElement const& commandBarControl) {
    double radius = g_settings.panelRadius;
    ApplyCommandBarVisibility(s, commandBarControl);
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
    muxm::SolidColorBrush panelBrush =
        g_darkMode ? transparent
                   : muxm::SolidColorBrush(XamlColor(PanelColor(), 255));
    {
        // Styled again when File Explorer resets its background; the margin
        // it had before is kept then, as the current one includes the
        // sidebar.
        auto previous = s->commandBarControl.get();
        if (!previous || previous != commandBarControl) {
            s->commandBase = commandBarControl.Margin();
            SaveAndSet(s, commandBarControl,
                       mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(s->commandBase));
            s->commandBarControl = TryMakeWeak(commandBarControl);
        }
        muxc::Grid rootGrid = CommandBarRootGrid(commandBarControl);
        if (rootGrid) {
            SaveAndSet(s, rootGrid, muxc::Panel::BackgroundProperty(),
                       panelBrush);
            // The panel's top corners, when it's the header's first row.
            double top = g_settings.showAddressBar ? 0 : radius;
            SaveAndSet(s, rootGrid, muxc::Grid::CornerRadiusProperty(),
                       winrt::box_value(mux::CornerRadius{top, top, 0, 0}));
            if (!g_settings.separatorAfterNavigationBar ||
                !g_settings.separatorAfterCommandBar) {
                // Its top edge is the line between the address bar and the
                // command bar, its bottom edge the line below the command bar.
                auto border = rootGrid.BorderThickness();
                if (!g_settings.separatorAfterNavigationBar)
                    border.Top = 0;
                if (!g_settings.separatorAfterCommandBar)
                    border.Bottom = 0;
                SaveAndSet(s, rootGrid, muxc::Grid::BorderThicknessProperty(),
                           winrt::box_value(border));
            }
        }
        for (PCWSTR name :
             {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
            if (auto commandBar = FindByName(commandBarControl, name)
                                      .try_as<muxc::Control>()) {
                SaveAndSet(s, commandBar, muxc::Control::BackgroundProperty(),
                           transparent);
            }
        }
    }
    UpdateHeaderMargins(s);
}

// The background of the address bar row (the navigation bar's grid), or
// null.
muxm::Brush AddressBarBackground(mux::DependencyObject const& content) {
    auto navBar = FindElement(
        content, {L"FileExplorerExtensions.NavigationBarControl"}, nullptr);
    if (!navBar)
        return nullptr;
    auto grid =
        FindByName(navBar, L"NavigationBarControlGrid").try_as<muxc::Grid>();
    return grid ? grid.Background() : nullptr;
}

// Whether the command bar still has the background the mod gave it.
bool CommandBarHasBackground(mux::FrameworkElement const& commandBarControl,
                             muxm::Brush const& brush) {
    if (!muxm::VisualTreeHelper::GetParent(commandBarControl))
        return false;
    if (!CommandBarVisibilityApplied(commandBarControl))
        return false;
    if (auto rootGrid = CommandBarRootGrid(commandBarControl)) {
        if (rootGrid.Background() != brush)
            return false;
    }
    for (PCWSTR name :
         {L"FileExplorerCommandBar", L"FileExplorerSecondaryCommandBar"}) {
        if (auto commandBar = FindByName(commandBarControl, name)
                                  .try_as<muxc::Control>()) {
            if (!IsPanelBackground(commandBar.Background(), false))
                return false;
        }
    }
    return true;
}

// While the header stays above the panel, the command bar gets the address
// bar's background, so both rows look the same.
void TryClearCommandBar(WindowState* s) {
    try {
        if (auto object = s->clearedCommandBar.get()) {
            auto current = object.try_as<mux::FrameworkElement>();
            if (current && s->commandBarBrush &&
                CommandBarHasBackground(current, s->commandBarBrush))
                return;
        }
        std::vector<wf::IInspectable> candidates;
        {
            DWORD threadId = GetCurrentThreadId();
            std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
            for (auto const& source : g_xamlSources) {
                if (source.threadId != threadId)
                    continue;
                if (auto object = source.object.get())
                    candidates.push_back(std::move(object));
            }
        }
        for (auto const& candidate : candidates) {
            auto xamlRoot = GetXamlRootOf(candidate);
            if (!xamlRoot || GetXamlRootWindow(xamlRoot) != s->hWnd)
                continue;
            auto content = xamlRoot.Content();
            if (!content)
                continue;
            auto commandBarControl = FindElement(
                content,
                {L"FileExplorerExtensions.CommandBarControl_Wave1",
                 L"FileExplorerExtensions.CommandBarControl"},
                nullptr);
            if (!commandBarControl)
                continue;
            ApplyCommandBarVisibility(s, commandBarControl);
            muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));
            muxm::Brush brush = AddressBarBackground(content);
            if (!brush)
                brush = transparent;
            if (muxc::Grid rootGrid = CommandBarRootGrid(commandBarControl)) {
                SaveAndSet(s, rootGrid, muxc::Panel::BackgroundProperty(),
                           brush);
            }
            for (PCWSTR name : {L"FileExplorerCommandBar",
                                L"FileExplorerSecondaryCommandBar"}) {
                if (auto commandBar = FindByName(commandBarControl, name)
                                          .try_as<muxc::Control>()) {
                    SaveAndSet(s, commandBar,
                               muxc::Control::BackgroundProperty(),
                               transparent);
                }
            }
            s->clearedCommandBar = TryMakeWeak(commandBarControl);
            s->commandBarBrush = brush;
            return;
        }
    } catch (...) {
    }
}

// Styles a command bar created after the header was styled.
void TryStyleCommandBar(WindowState* s) {
    if (!s->headerApplied) {
        if (!g_settings.headerInPanel && !g_unloading)
            TryClearCommandBar(s);
        return;
    }
    try {
        if (auto object = s->commandBarControl.get()) {
            auto current = object.try_as<mux::FrameworkElement>();
            if (current && CommandBarStillStyled(current))
                return;
            if (current && muxm::VisualTreeHelper::GetParent(current)) {
                StyleCommandBar(s, current);
                return;
            }
        }
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        if (!content)
            return;
        auto commandBarControl = FindElement(
            content,
            {L"FileExplorerExtensions.CommandBarControl_Wave1",
             L"FileExplorerExtensions.CommandBarControl"},
            nullptr);
        if (commandBarControl)
            StyleCommandBar(s, commandBarControl);
    } catch (...) {
    }
}

void ApplyHeaderNow(DWORD threadId) {
    if (g_unloading || !g_settings.headerInPanel)
        return;
    std::vector<WindowState*> states;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, s] : g_windows) {
            if (GetWindowThreadProcessId(hWnd, nullptr) == threadId)
                states.push_back(s);
        }
    }
    // A window is attached once it's created, before it's shown, and looks
    // for its header then.
    for (WindowState* s : states) {
        if (!s->headerApplied) {
            TryApplyHeader(s);
            if (s->headerApplied)
                Relayout(s);
        } else {
            TryStyleCommandBar(s);
        }
    }
}

// Rounded tabs. The template's own selected background (curved shapes on a
// canvas) is hidden, and the item's root gets a rounded background which
// follows the selection and the mouse.
void* AbiKey(wf::IInspectable const& object) {
    return winrt::get_abi(object.as<winrt::Windows::Foundation::IUnknown>());
}

void FindTabItems(mux::DependencyObject const& root,
                  std::vector<muxc::TabViewItem>& items,
                  int depth = 0) {
    if (!root || depth > 32)
        return;
    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto item = child.try_as<muxc::TabViewItem>()) {
            items.push_back(item);
            continue;
        }
        FindTabItems(child, items, depth + 1);
    }
}

muxc::Grid TabLayoutRoot(muxc::TabViewItem const& item) {
    if (muxm::VisualTreeHelper::GetChildrenCount(item) == 0)
        return nullptr;
    auto root = muxm::VisualTreeHelper::GetChild(item, 0).try_as<muxc::Grid>();
    if (root && root.Name() == L"LayoutRoot")
        return root;
    return FindByName(item, L"LayoutRoot").try_as<muxc::Grid>();
}

muxm::SolidColorBrush XamlBrush(COLORREF color, float alpha);

constexpr WCHAR kTabPillName[] = L"MacOSFinderExplorerTabPill";

// The tab's rounded background: an element of the mod at the bottom of the
// tab's layout root, which the tab's template never touches, so its own
// visual states can't override it. Found by its name, so there's exactly one
// even if the template is re-applied; extra ones are removed.
muxc::Border EnsureTabPill(WindowState* s, muxc::TabViewItem const& item) {
    auto root = TabLayoutRoot(item);
    if (!root)
        return nullptr;
    SaveAndSet(s, root, muxc::Panel::BackgroundProperty(),
               XamlBrush(RGB(0, 0, 0), 0));

    muxc::Border pill{nullptr};
    auto children = root.Children();
    for (int i = (int)children.Size() - 1; i >= 0; i--) {
        auto border = children.GetAt(i).try_as<muxc::Border>();
        if (!border || border.Name() != kTabPillName)
            continue;
        if (!pill) {
            pill = border;
            continue;
        }
        children.RemoveAt(i);
    }
    if (pill)
        return pill;

    pill = muxc::Border();
    pill.Name(kTabPillName);
    pill.CornerRadius(mux::CornerRadius{8, 8, 8, 8});
    pill.Margin(mux::Thickness{1, 0, 1, 1});
    pill.IsHitTestVisible(false);
    muxc::Grid::SetRowSpan(pill, 16);
    muxc::Grid::SetColumnSpan(pill, 16);
    root.Children().InsertAt(0, pill);
    s->tabPills.push_back({TryMakeWeak(item), TryMakeWeak(pill)});
    return pill;
}

bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect);
void UpdateRegion(WindowState* s);

void HideTabBorders(WindowState* s, muxc::TabViewItem const& item);

void UpdateTabBackgrounds(WindowState* s) {
    COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
    RECT selectedRect{};
    for (auto const& weak : s->styledTabs) {
        try {
            auto object = weak.get();
            auto item = object ? object.try_as<muxc::TabViewItem>() : nullptr;
            auto pill = item ? EnsureTabPill(s, item) : nullptr;
            if (!pill)
                continue;
            HideTabBorders(s, item);
            bool selected = item.IsSelected();
            // Over glass, the sidebar window draws the selected tab's
            // background, in the panel's color.
            float alpha = selected ? (g_darkMode ? 0.1f : 0.08f)
                          : s->hoveredTabs.count(AbiKey(item))
                              ? (g_darkMode ? 0.05f : 0.04f)
                              : 0.0f;
            auto color =
                XamlColor(neutral, static_cast<BYTE>(std::lround(alpha * 255)));
            auto brush = pill.Background().try_as<muxm::SolidColorBrush>();
            if (!brush || brush.Color() != color)
                pill.Background(muxm::SolidColorBrush(color));
        } catch (...) {
        }
    }
    if (!EqualRect(&selectedRect, &s->selectedTabRect)) {
        s->selectedTabRect = selectedRect;
        if (s->overlay) {
            UpdateRegion(s);
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
    }
}

bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect);

// Lines the first tab up with the panel's left edge of the collapsed
// sidebar, whether the sidebar is collapsed or not, so that the tabs never
// move; or with the panel's left edge ("Tabs alignment": Content panel).
void AlignTabs(WindowState* s) {
    try {
        auto object = s->tabList.get();
        auto tabList = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!tabList || IsRectEmpty(&s->toggleRect))
            return;
        // The leftmost tab, measured by its current rounded background.
        RECT pillRect{};
        bool found = false;
        for (auto const& weak : s->styledTabs) {
            auto object = weak.get();
            auto item = object ? object.try_as<muxc::TabViewItem>() : nullptr;
            auto pill = item ? EnsureTabPill(s, item) : nullptr;
            RECT r;
            if (pill && MeasureXamlElement(s, TryMakeWeak(pill), &r) &&
                (!found || r.left < pillRect.left)) {
                pillRect = r;
                found = true;
            }
        }
        if (!found)
            return;
        double extra = PanelTabsExtraDip(s);
        int target = Scale(s, kRailWidth) +
                     static_cast<int>(std::lround(extra * s->dpi / 96.0));
        int difference = target - pillRect.left;
        if (std::abs(difference) <= 1) {
            StoreShift(L"tabShift10", &g_tabShiftDip, &s->storedTabShift10,
                       s->tabListShift - extra);
            return;
        }
        double scale = s->dpi / 96.0;
        s->tabListShift += difference / scale;
        ApplyTabShift(s, tabList);
    } catch (...) {
    }
}

void HookTitleBar(WindowState* s);

// The part of the folder's name area that takes the mouse (finderNamePx),
// or the whole area until the name was painted.
RECT FinderNameRect(WindowState* s) {
    RECT name;
    if (!IsRectEmpty(&s->finderNamePx) &&
        IntersectRect(&name, &s->finderNamePx, &s->finderTitleRect)) {
        return name;
    }
    return s->finderTitleRect;
}

bool SameRect(winrt::Windows::Graphics::RectInt32 const& a, RECT const& b) {
    return a.X == b.left && a.Y == b.top && a.Width == b.right - b.left &&
           a.Height == b.bottom - b.top;
}

// File Explorer marks the tab row right of the tabs as caption (the drag
// area) for the XAML island too, from the tabs without the room the mod makes
// for the sidebar button, so the island turns clicks on most of the new tab
// button into window drags. A passthrough region wins over the caption
// region. `rect` is in client pixels; an empty one removes the region.
void SetAddButtonPassthrough(WindowState* s, RECT rect) {
    namespace mui = winrt::Microsoft::UI::Input;
    try {
        auto source = mui::InputNonClientPointerSource::GetForWindowId(
            winrt::Microsoft::UI::WindowId{
                reinterpret_cast<uint64_t>(s->hWnd)});
        auto current = source.GetRegionRects(mui::NonClientRegionKind::Passthrough);
        bool present = false;
        std::vector<winrt::Windows::Graphics::RectInt32> rects;
        for (auto const& r : current) {
            if (!IsRectEmpty(&rect) && SameRect(r, rect)) {
                present = true;
            } else if (!IsRectEmpty(&s->addButtonPassthrough) &&
                       SameRect(r, s->addButtonPassthrough)) {
                continue;  // The button's previous place.
            }
            rects.push_back(r);
        }
        bool stale = !IsRectEmpty(&s->addButtonPassthrough) &&
                     !EqualRect(&s->addButtonPassthrough, &rect);
        if ((present || IsRectEmpty(&rect)) && !stale)
            return;
        if (!present && !IsRectEmpty(&rect)) {
            rects.push_back({rect.left, rect.top, rect.right - rect.left,
                             rect.bottom - rect.top});
        }
        source.SetRegionRects(mui::NonClientRegionKind::Passthrough, rects);
        s->addButtonPassthrough = rect;

        Wh_Log(L"add button passthrough %d,%d-%d,%d", rect.left, rect.top,
               rect.right, rect.bottom);
    } catch (...) {
        Wh_Log(L"add button passthrough: error %08X",
               winrt::to_hresult().value);
    }
}

// A passthrough region over File Explorer's drag area, like the new tab
// button's (SetAddButtonPassthrough): the mouse there goes to the window
// below instead of moving the window. stored is the region given last time,
// taken out when it moves.
// Called at every layout (each tick, each size change): when the place is
// the one given last time, the system's regions are read again at most once
// a second (checkedAt), not at every call.
void SetPassthroughRect(WindowState* s,
                        RECT rect,
                        RECT* stored,
                        ULONGLONG* checkedAt,
                        PCWSTR what,
                        bool caption = false) {
    namespace mui = winrt::Microsoft::UI::Input;
    auto kind = caption ? mui::NonClientRegionKind::Caption
                        : mui::NonClientRegionKind::Passthrough;
    ULONGLONG now = GetTickCount64();
    if (EqualRect(stored, &rect) && now - *checkedAt < 1000)
        return;
    *checkedAt = now;
    try {
        auto source = mui::InputNonClientPointerSource::GetForWindowId(
            winrt::Microsoft::UI::WindowId{
                reinterpret_cast<uint64_t>(s->hWnd)});
        auto current = source.GetRegionRects(kind);
        bool present = false;
        std::vector<winrt::Windows::Graphics::RectInt32> rects;
        for (auto const& r : current) {
            if (!IsRectEmpty(&rect) && SameRect(r, rect)) {
                present = true;
            } else if (!IsRectEmpty(stored) && SameRect(r, *stored)) {
                continue;  // The previous place.
            }
            rects.push_back(r);
        }
        bool stale = !IsRectEmpty(stored) && !EqualRect(stored, &rect);
        if ((present || IsRectEmpty(&rect)) && !stale)
            return;
        if (!present && !IsRectEmpty(&rect)) {
            rects.push_back({rect.left, rect.top, rect.right - rect.left,
                             rect.bottom - rect.top});
        }
        source.SetRegionRects(kind, rects);
        *stored = rect;
        Wh_Log(L"%s passthrough %d,%d-%d,%d", what, rect.left, rect.top,
               rect.right, rect.bottom);
    } catch (...) {
        Wh_Log(L"%s passthrough: error %08X", what,
               winrt::to_hresult().value);
    }
}

// The Finder toolbar lies over File Explorer's drag area too.
void SetFinderPassthrough(WindowState* s, RECT rect) {
    SetPassthroughRect(s, rect, &s->finderPassthrough,
                       &s->finderPassthroughChecked, L"Finder toolbar");
}

// The folder's name in place of a single tab lies over the drag area: without
// a passthrough region, the system takes its clicks to move the window.
void SetTitlePassthrough(WindowState* s, RECT rect) {
    SetPassthroughRect(s, rect, &s->titlePassthrough,
                       &s->titlePassthroughChecked, L"Folder name");
}

void SetTitleCaption(WindowState* s, RECT rect) {
    SetPassthroughRect(s, rect, &s->titleCaption, &s->titleCaptionChecked,
                       L"Folder name row caption", true);
}

// Right of the folder's name, to the end of its row.
RECT TitleCaptionRect(WindowState* s) {
    if (!s->singleTabHidden || IsRectEmpty(&s->finderNamePx))
        return {};
    RECT name = FinderNameRect(s);
    RECT row = s->finderTitleRect;
    if (name.right >= row.right)
        return {};
    return {name.right, row.top, row.right, row.bottom};
}

// Centers File Explorer's new tab button on the rounded tabs.
void AlignAddButton(WindowState* s, mux::UIElement const& content) {
    try {
        auto object = s->addButton.get();
        auto button = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!button) {
            button = FindByName(content, L"AddButton");
            if (!button)
                return;
            s->addButton = TryMakeWeak(button);
            s->addButtonShift = 0;
            if (auto control = button.try_as<muxc::Control>()) {
                SaveAndSet(s, control, muxc::Control::CornerRadiusProperty(),
                           winrt::box_value(mux::CornerRadius{8, 8, 8, 8}));
            }
            double cached = LoadShift(L"addButtonShift10", &g_addButtonShiftDip);
            if (cached != kUnknownShift)
                s->storedAddShift10 = static_cast<int>(std::lround(cached * 10));
            if (cached != kUnknownShift && cached != 0) {
                muxm::TranslateTransform transform;
                transform.Y(cached);
                SaveAndSet(s, button, mux::UIElement::RenderTransformProperty(),
                           transform);
                s->addButtonShift = cached;
            }
        }
        // Where the button is, for the title bar's hit test.
        if (!MeasureXamlElement(s, s->addButton, &s->addButtonRect))
            s->addButtonRect = {};
        HookTitleBar(s);
        SetAddButtonPassthrough(s, s->addButtonRect);
        muxc::Border pill{nullptr};
        for (auto const& [itemWeak, pillWeak] : s->tabPills) {
            if (auto pillObject = pillWeak.get()) {
                pill = pillObject.try_as<muxc::Border>();
                if (pill && pill.ActualHeight() > 0)
                    break;
            }
        }
        if (!pill || button.ActualHeight() <= 0)
            return;
        double pillCenter =
            pill.TransformToVisual(nullptr).TransformPoint({0, 0}).Y +
            pill.ActualHeight() / 2;
        // The position includes the shift applied so far.
        double buttonCenter =
            button.TransformToVisual(nullptr).TransformPoint({0, 0}).Y +
            button.ActualHeight() / 2;
        // Finder look: "New tab button vertical offset" on top.
        double offset = g_settings.finderToolbar ? g_settings.addOffset : 0;
        double shift = s->addButtonShift + pillCenter + offset - buttonCenter;
        if (std::abs(shift - s->addButtonShift) < 0.5) {
            StoreShift(L"addButtonShift10", &g_addButtonShiftDip,
                       &s->storedAddShift10, s->addButtonShift);
            return;
        }
        muxm::TranslateTransform transform;
        transform.Y(shift);
        SaveAndSet(s, button, mux::UIElement::RenderTransformProperty(),
                   transform);
        s->addButtonShift = shift;
    } catch (...) {
    }
}

// File Explorer covers the tab row right of the tabs with its title bar
// window, which is the drag area. It sizes that window from the tabs without
// the room the mod makes for the sidebar button, so the window covers the
// new tab button too, except for a few pixels at its bottom. Clicks on the
// button go through it to the XAML island below.
LRESULT CALLBACK TitleBarSubclassProc(HWND hWnd,
                                      UINT uMsg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      UINT_PTR uIdSubclass,
                                      DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    switch (uMsg) {
        case WM_NCHITTEST: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (ScreenToClient(s->hWnd, &pt)) {
                if (!IsRectEmpty(&s->addButtonRect) &&
                    PtInRect(&s->addButtonRect, pt)) {
                    return HTTRANSPARENT;
                }
                // The macOS window buttons.
                if (!IsRectEmpty(&s->trafficRect) &&
                    PtInRect(&s->trafficRect, pt)) {
                    return HTTRANSPARENT;
                }
                // The folder's name in place of a single tab.
                RECT name = FinderNameRect(s);
                if (s->singleTabHidden && PtInRect(&name, pt))
                    return HTTRANSPARENT;
            }
            if (s->sysMenuRemoved) {
                LRESULT result =
                    DefSubclassProc(hWnd, uMsg, wParam, lParam);
                if (result == HTMINBUTTON || result == HTMAXBUTTON ||
                    result == HTCLOSE) {
                    return HTCAPTION;
                }
                return result;
            }
            break;
        }

        case WM_NCDESTROY:
            if (s->hookedTitleBar == hWnd)
                s->hookedTitleBar = nullptr;
            RemoveWindowSubclass(hWnd, TitleBarSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void UnhookTitleBar(WindowState* s);

void HookTitleBar(WindowState* s) {
    HWND titleBar = FindTitleBarWindow(s->hWnd);
    if (!titleBar || titleBar == s->hookedTitleBar)
        return;
    UnhookTitleBar(s);
    if (SetWindowSubclass(titleBar, TitleBarSubclassProc, 0,
                          reinterpret_cast<DWORD_PTR>(s))) {
        s->hookedTitleBar = titleBar;
    }
}

void UnhookTitleBar(WindowState* s) {
    if (s->hookedTitleBar && IsWindow(s->hookedTitleBar))
        RemoveWindowSubclass(s->hookedTitleBar, TitleBarSubclassProc, 0);
    s->hookedTitleBar = nullptr;
}

void RefreshTabsOfWindow(HWND hWnd) {
    if (g_unloading)
        return;
    if (WindowState* s = FindWindowState(hWnd))
        UpdateTabBackgrounds(s);
}

// The selected tab's border (its visual state sets it again, so it's set
// back each time the tabs are updated), and the small arcs at its bottom
// corners, which join it to the line below the tabs. Faint in dark mode,
// they show as a frame around the pill in light mode.
void HideTabBorders(WindowState* s, muxc::TabViewItem const& item) {
    if (auto container =
            FindByName(item, L"TabContainer").try_as<muxc::Grid>()) {
        auto thickness = container.BorderThickness();
        if (thickness.Left || thickness.Top || thickness.Right ||
            thickness.Bottom) {
            SaveAndSet(s, container, muxc::Grid::BorderThicknessProperty(),
                       winrt::box_value(mux::Thickness{0, 0, 0, 0}));
        }
    }
    for (PCWSTR name : {L"LeftRadiusRenderArc", L"RightRadiusRenderArc",
                        L"BottomBorderLine"}) {
        if (auto element = FindByName(item, name)) {
            if (element.Visibility() != mux::Visibility::Collapsed) {
                SaveAndSet(s, element, mux::UIElement::VisibilityProperty(),
                           winrt::box_value(mux::Visibility::Collapsed));
            }
        }
    }
}

// The tab's visual states (hover, selected) give its TabContainer a border
// again (1,1,1,0), which moved the tab's content by a pixel until the next
// UpdateTabBackgrounds set it back to 0: the tabs jumped on hover. It's set
// back to 0 right when it changes, before the layout.
void WatchTabBorder(WindowState* s, muxc::TabViewItem const& item) {
    auto container = FindByName(item, L"TabContainer").try_as<muxc::Grid>();
    if (!container)
        return;
    auto property = muxc::Grid::BorderThicknessProperty();
    HWND hWnd = s->hWnd;
    int64_t token = container.RegisterPropertyChangedCallback(
        property, [hWnd](mux::DependencyObject const& sender,
                         mux::DependencyProperty const&) {
            if (g_unloading || !FindWindowState(hWnd))
                return;
            auto grid = sender.try_as<muxc::Grid>();
            if (!grid)
                return;
            auto thickness = grid.BorderThickness();
            if (!thickness.Left && !thickness.Top && !thickness.Right &&
                !thickness.Bottom) {
                return;
            }
            grid.BorderThickness(mux::Thickness{0, 0, 0, 0});
        });
    s->tabBorderCallbacks.push_back(
        {TryMakeWeak(container), property, token});
}

void StyleTab(WindowState* s, muxc::TabViewItem const& item) {
    auto root = TabLayoutRoot(item);
    if (!root)
        return;
    muxm::SolidColorBrush transparent(XamlColor(RGB(0, 0, 0), 0));

    // File Explorer's own tab background is hidden: the rounded pill of the
    // mod (EnsureTabPill) is the only one.
    SaveAndSet(s, root, muxc::Panel::BackgroundProperty(), transparent);

    int count = muxm::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = muxm::VisualTreeHelper::GetChild(root, i);
        if (auto canvas = child.try_as<muxc::Canvas>()) {
            SaveAndSet(s, canvas, mux::UIElement::VisibilityProperty(),
                       winrt::box_value(mux::Visibility::Collapsed));
        }
    }
    if (auto container =
            FindByName(item, L"TabContainer").try_as<muxc::Grid>()) {
        SaveAndSet(s, container, muxc::Panel::BackgroundProperty(),
                   transparent);
        SaveAndSet(s, container, muxc::Grid::CornerRadiusProperty(),
                   winrt::box_value(mux::CornerRadius{8, 8, 8, 8}));
    }
    HideTabBorders(s, item);
    WatchTabBorder(s, item);

    HWND hWnd = s->hWnd;
    void* key = AbiKey(item);
    auto entered = item.PointerEntered(
        [hWnd, key](wf::IInspectable const&,
                    mux::Input::PointerRoutedEventArgs const&) {
            if (WindowState* st = g_unloading ? nullptr : FindWindowState(hWnd)) {
                st->hoveredTabs.insert(key);
                UpdateTabBackgrounds(st);
            }
        });
    auto exited = item.PointerExited(
        [hWnd, key](wf::IInspectable const&,
                    mux::Input::PointerRoutedEventArgs const&) {
            if (WindowState* st = g_unloading ? nullptr : FindWindowState(hWnd)) {
                st->hoveredTabs.erase(key);
                UpdateTabBackgrounds(st);
            }
        });
    s->tabPointerTokens.push_back({TryMakeWeak(item), entered, exited});
    s->styledTabs.push_back(TryMakeWeak(item));
}

void UpdateRoundedTabs(WindowState* s) {
    if (!s->headerApplied || !g_settings.roundedTabs || g_unloading)
        return;
    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        auto content = xamlRoot ? xamlRoot.Content() : nullptr;
        if (!content)
            return;

        // The selection changes the backgrounds right away.
        if (!s->tabSelector.get()) {
            if (auto list = FindByName(content, L"TabListView")
                                .try_as<muxc::Primitives::Selector>()) {
                HWND hWnd = s->hWnd;
                s->tabSelectionToken = list.SelectionChanged(
                    [hWnd](wf::IInspectable const&,
                           muxc::SelectionChangedEventArgs const&) {
                        RefreshTabsOfWindow(hWnd);
                    });
                s->tabSelector = TryMakeWeak(list);

                // Also the ones at the ends of the tab list, which show as
                // dots next to the tabs in light mode.
                for (PCWSTR name :
                     {L"LeftBottomBorderLine", L"RightBottomBorderLine"}) {
                    std::vector<mux::FrameworkElement> lines;
                    FindAllByName(content, name, &lines);
                    for (auto const& line : lines) {
                        SaveAndSet(
                            s, line, mux::UIElement::VisibilityProperty(),
                            winrt::box_value(mux::Visibility::Collapsed));
                    }
                }
            }
        }

        // Tabs opened since the last time.
        std::vector<muxc::TabViewItem> items;
        FindTabItems(content, items);

        bool added = false;
        for (auto const& item : items) {
            bool known = false;
            for (auto const& weak : s->styledTabs) {
                auto styled = weak.get();
                if (styled && AbiKey(styled) == AbiKey(item)) {
                    known = true;
                    break;
                }
            }
            if (!known) {
                StyleTab(s, item);
                added = true;
            }
        }
        // Closed tabs.
        s->styledTabs.erase(
            std::remove_if(s->styledTabs.begin(), s->styledTabs.end(),
                           [](auto const& weak) { return !weak.get(); }),
            s->styledTabs.end());
        // Every time: the tab's template can be re-applied, and the selection
        // can change without an event the mod sees.
        UpdateTabBackgrounds(s);
        AlignAddButton(s, content);
        AlignTabs(s);


        (void)added;
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
    }
}

// Entries of XAML objects that no longer exist (the tabs closed since)
// can't be restored or unregistered anymore: dropped, so that the lists,
// scanned at every tick, don't grow with every tab ever opened. From OnTick,
// now and then.
void PruneDeadXamlRefs(WindowState* s) {
    auto dead = [](winrt::weak_ref<wf::IInspectable> const& weak) {
        try {
            return !weak.get();
        } catch (...) {
            return true;
        }
    };
    std::erase_if(s->saved,
                  [&](SavedValue const& saved) { return dead(saved.object); });
    std::erase_if(s->styledTabs, dead);
    std::erase_if(s->tabPills, [&](auto const& pair) {
        return dead(pair.second);
    });
    std::erase_if(s->tabPointerTokens, [&](auto const& entry) {
        return dead(std::get<0>(entry));
    });
    std::erase_if(s->tabBorderCallbacks, [&](auto const& entry) {
        return dead(std::get<0>(entry));
    });
}

void TeardownRoundedTabs(WindowState* s) {
    for (auto& [weak, entered, exited] : s->tabPointerTokens) {
        try {
            if (auto object = weak.get()) {
                if (auto item = object.try_as<mux::UIElement>()) {
                    item.PointerEntered(entered);
                    item.PointerExited(exited);
                }
            }
        } catch (...) {
        }
    }
    s->tabPointerTokens.clear();
    for (auto& [weak, property, token] : s->tabBorderCallbacks) {
        try {
            if (auto object = weak.get()) {
                if (auto element = object.try_as<mux::DependencyObject>())
                    element.UnregisterPropertyChangedCallback(property, token);
            }
        } catch (...) {
        }
    }
    s->tabBorderCallbacks.clear();
    try {
        if (auto object = s->tabSelector.get()) {
            if (auto list = object.try_as<muxc::Primitives::Selector>())
                list.SelectionChanged(s->tabSelectionToken);
        }
    } catch (...) {
    }
    s->tabSelector = nullptr;
    for (auto const& [itemWeak, pillWeak] : s->tabPills) {
        try {
            auto object = pillWeak.get();
            auto pill = object ? object.try_as<mux::UIElement>() : nullptr;
            auto parent =
                pill ? muxm::VisualTreeHelper::GetParent(pill).try_as<muxc::Panel>()
                     : nullptr;
            uint32_t index;
            if (parent && parent.Children().IndexOf(pill, index))
                parent.Children().RemoveAt(index);
        } catch (...) {
        }
    }
    s->tabPills.clear();
    s->selectedTabRect = {};
    s->addButton = nullptr;
    s->addButtonShift = 0;
    s->addButtonRect = {};
    SetAddButtonPassthrough(s, {});
    UnhookTitleBar(s);
    s->styledTabs.clear();
    s->hoveredTabs.clear();
}

void TryApplyHeader(WindowState* s) {
    if (s->headerApplied || !g_settings.headerInPanel)
        return;

    std::vector<wf::IInspectable> candidates;
    {
        DWORD threadId = GetCurrentThreadId();
        std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
        for (auto const& source : g_xamlSources) {
            if (source.threadId != threadId)
                continue;
            if (auto object = source.object.get())
                candidates.push_back(std::move(object));
        }
    }

    for (auto const& candidate : candidates) {
        try {
            auto xamlRoot = GetXamlRootOf(candidate);
            if (!xamlRoot || GetXamlRootWindow(xamlRoot) != s->hWnd)
                continue;
            if (ApplyHeader(s, xamlRoot))
                return;
        } catch (...) {
            Wh_Log(L"Error %08X", winrt::to_hresult().value);
        }
    }
}

HWND FindIsland(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child,
                          L"Microsoft.UI.Content.DesktopChildSiteBridge")) {
            return child;
        }
    }
    return nullptr;
}

// The position of a XAML element in client pixels of the File Explorer
// window.
bool MeasureXamlElement(WindowState* s,
                        winrt::weak_ref<wf::IInspectable> const& weak,
                        RECT* rect) {
    try {
        auto object = weak.get();
        auto element = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!element || element.ActualHeight() <= 0)
            return false;
        auto xamlRoot = element.XamlRoot();
        HWND island = FindIsland(s->hWnd);
        if (!xamlRoot || !island)
            return false;
        double scale = xamlRoot.RasterizationScale();
        auto point = element.TransformToVisual(nullptr).TransformPoint({0, 0});
        RECT islandRect = GetChildRectInParent(island);
        rect->left = islandRect.left + static_cast<LONG>(std::lround(point.X * scale));
        rect->top = islandRect.top + static_cast<LONG>(std::lround(point.Y * scale));
        rect->right =
            rect->left +
            static_cast<LONG>(std::lround(element.ActualWidth() * scale));
        rect->bottom =
            rect->top +
            static_cast<LONG>(std::lround(element.ActualHeight() * scale));
        return true;
    } catch (...) {
        return false;
    }
}

// The header's first shown row: the address bar, or the command bar.
double CommandInsetDip();
bool CommandBarFirstWithGap();

winrt::weak_ref<wf::IInspectable> HeaderTopElement(WindowState* s);

// The panel's top in the window: the top of the header's first row; for the
// command bar placed like the address bar, below the part above its inset.
bool MeasureHeaderTop(WindowState* s, RECT* rect) {
    if (!MeasureXamlElement(s, HeaderTopElement(s), rect))
        return false;
    if (CommandBarFirstWithGap())
        rect->top +=
            static_cast<LONG>(std::lround(CommandInsetDip() * s->dpi / 96));
    return true;
}

winrt::weak_ref<wf::IInspectable> HeaderTopElement(WindowState* s) {
    if (g_settings.showAddressBar)
        return s->navBar;
    if (g_settings.showCommandBar)
        return s->commandBarControl;
    return nullptr;
}

// Where the visible part of a maximized window starts, in client pixels (its
// frame can reach a few pixels past the screen's work area); -1 when the
// window isn't maximized.
int MaximizedVisibleTop(WindowState* s) {
    MONITORINFO info{sizeof(info)};
    POINT origin{0, 0};
    if (!IsZoomed(s->hWnd) || !ClientToScreen(s->hWnd, &origin) ||
        !GetMonitorInfoW(MonitorFromWindow(s->hWnd, MONITOR_DEFAULTTONEAREST),
                         &info)) {
        return -1;
    }
    return std::max<int>(info.rcWork.top - origin.y, 0);
}

void MeasureHeader(WindowState* s) {
    // While the header is applied, a failed measurement (the address bar
    // being rebuilt for a moment) keeps the last position: dropping it moves
    // the panel's top down to the file list for a frame, which flickers.
    int lastTop = s->headerApplied ? s->headerTopPx : -1;
    int lastBottom = s->headerApplied ? s->navBottomPx : -1;
    s->headerTopPx = -1;
    s->toggleRect = {};
    s->tabNavRect = {};
    s->trafficRect = {};
    s->finderBarRect = {};
    s->finderTitleRect = {};
    // Not finderNamePx: kept until the name is painted again, the mouse
    // areas set from it would switch between the whole row and the name at
    // each measurement (FinderNameRect keeps it inside the new row).
    if (!s->headerApplied)
        return;

    RECT navRect;
    s->navBottomPx = -1;
    if (!HeaderTopElement(s)) {
        // Neither row shown: the panel starts below the tabs.
        lastTop = lastBottom = -1;
    }
    if (MeasureHeaderTop(s, &navRect)) {
        s->headerTopPx = navRect.top;
        s->navBottomPx = g_settings.showAddressBar ? navRect.bottom : -1;
    } else {
        s->headerTopPx = lastTop;
        s->navBottomPx = lastBottom;
    }

    RECT tabsRect;
    if (s->tabList && MeasureXamlElement(s, s->tabList, &tabsRect)) {
        int size = Scale(s, kToggleSize);
        int left = Scale(s, (kRailWidth - kToggleSize) / 2);
        // The middle of the tab row (the tab list, centered in it; its
        // transform, AlignFinderTabs, taken out), moved by "Buttons vertical
        // offset".
        int centerY = (tabsRect.top + tabsRect.bottom) / 2 -
                      static_cast<int>(std::lround(s->tabRowShift * s->dpi /
                                                   96.0));
        if (g_settings.finderToolbar)
            centerY += Scale(s, g_settings.buttonsOffset);
        // Maximized, File Explorer moves its tabs up to the screen's edge:
        // the mod's buttons are centered in the visible part of the row.
        if (int visibleTop = MaximizedVisibleTop(s);
            visibleTop >= 0 && visibleTop < s->tabTop) {
            centerY = (visibleTop + s->tabTop) / 2;
        }
        // The macOS window buttons first, the sidebar button right of them.
        if (g_settings.macWindowButtons) {
            int x = Scale(s, kTrafficLeftDip);
            int half = Scale(s, 10);
            s->trafficRect = {x, centerY - half,
                              x + Scale(s, kTrafficWidthDip), centerY + half};
            left = s->trafficRect.right + Scale(s, 10);
        }
        s->toggleRect = {left, centerY - size / 2, left + size,
                         centerY - size / 2 + size};
        if (g_settings.navButtonsInTabs && g_settings.finderToolbar) {
            // The Finder's pill, as tall as the toolbar's, where the panel
            // starts (right of the sidebar), like the Finder's.
            int x = std::max<int>(s->toggleRect.right + Scale(s, 8),
                                  s->asideW + Scale(s, 10));
            int height = Scale(s, kFinderBarHeightDip);
            s->tabNavRect = {x, centerY - height / 2,
                             x + Scale(s, kFinderNavPillDip),
                             centerY - height / 2 + height};
        } else if (g_settings.navButtonsInTabs) {
            int x = s->toggleRect.right + Scale(s, 2);
            s->tabNavRect = {x, s->toggleRect.top,
                             x + 4 * Scale(s, kTabNavButtonW),
                             s->toggleRect.bottom};
        }
        int startX = std::max<int>(s->toggleRect.right, s->tabNavRect.right);

        // The Finder toolbar at the right: left of the Windows buttons while
        // they're shown.
        if (g_settings.finderToolbar && s->clientW > 0) {
            int right = s->clientW - Scale(s, 10);
            RECT bounds{};
            RECT window{};
            POINT origin{0, 0};
            if (!s->sysMenuRemoved && GetWindowRect(s->hWnd, &window) &&
                ClientToScreen(s->hWnd, &origin) &&
                SUCCEEDED(DwmGetWindowAttribute(
                    s->hWnd, DWMWA_CAPTION_BUTTON_BOUNDS, &bounds,
                    sizeof(bounds))) &&
                bounds.right > bounds.left) {
                int captionLeft = bounds.left + window.left - origin.x;
                right = std::min<int>(right, captionLeft - Scale(s, 8));
            }
            int width = Scale(
                s, kFinderBarWidthDip -
                       (g_tagsEnabled ? 0 : kFinderTagButtonDip) +
                       (s->searchWindow ? kSearchOpenDip - kSearchClosedDip
                                        : 0));
            int height = Scale(s, kFinderBarHeightDip);
            // Not when the window is too narrow for it.
            if (right - width >= startX + Scale(s, 80)) {
                s->finderBarRect = {right - width, centerY - height / 2, right,
                                    centerY - height / 2 + height};
            }
        }

        // The folder's name, shown instead of a single tab.
        if (g_settings.hideSingleTab) {
            int x = startX + Scale(s, 12);
            if (g_settings.tabsAlignPanel)
                x = std::max<int>(x, s->asideW + Scale(s, 14));
            int right = !IsRectEmpty(&s->finderBarRect)
                            ? s->finderBarRect.left - Scale(s, 12)
                            : s->clientW - Scale(s, 160);
            int half = Scale(s, 15);
            if (right - x >= Scale(s, 60))
                s->finderTitleRect = {x, centerY - half, right, centerY + half};
        }
    }
}

// An already open window doesn't rebuild its header, so the hooks might not
// see it. Resizing its XAML island by a pixel raises XamlRoot.Changed, which
// File Explorer handles with the XamlRoot as a parameter.
void NudgeIsland(WindowState* s) {
    s->nudged = true;
    HWND island = FindIsland(s->hWnd);
    RECT rect;
    if (!island || !GetWindowRect(island, &rect))
        return;
    s->nudgedIsland = island;
    s->nudgedSize = {rect.right - rect.left, rect.bottom - rect.top};
    SetWindowPos(island, nullptr, 0, 0, s->nudgedSize.cx + 1,
                 s->nudgedSize.cy,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_NOOWNERZORDER);
    SetTimer(s->overlay, kTimerUnnudge, 150, nullptr);
}

void Unnudge(WindowState* s) {
    if (s->overlay)
        KillTimer(s->overlay, kTimerUnnudge);
    if (s->nudgedIsland && IsWindow(s->nudgedIsland)) {
        SetWindowPos(s->nudgedIsland, nullptr, 0, 0, s->nudgedSize.cx,
                     s->nudgedSize.cy,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER);
    }
    s->nudgedIsland = nullptr;
}

// FileExplorerExtensions.dll hooks.

using CommandBarManager_CommandBar_t = void(WINAPI*)(void* pThis,
                                                     void* commandBar);
CommandBarManager_CommandBar_t CommandBarManager_CommandBar_Original;
void WINAPI CommandBarManager_CommandBar_Hook(void* pThis, void* commandBar) {
    CommandBarManager_CommandBar_Original(pThis, commandBar);
    if (g_unloading || !commandBar)
        return;
    try {
        auto const& element =
            *reinterpret_cast<muxc::CommandBar const*>(commandBar);
        AddXamlSource(element);
    } catch (...) {
    }
}

using NavigationBarControl_OnApplyTemplate_t = int(WINAPI*)(void* pThis);
NavigationBarControl_OnApplyTemplate_t
    NavigationBarControl_OnApplyTemplate_Original;
int WINAPI NavigationBarControl_OnApplyTemplate_Hook(void* pThis) {
    int result = NavigationBarControl_OnApplyTemplate_Original(pThis);
    if (g_unloading || !pThis)
        return result;
    try {
        wf::IInspectable object;
        winrt::copy_from_abi(object, pThis);
        AddXamlSource(object);
    } catch (...) {
    }
    return result;
}

// A member function returning a class type gets a hidden return pointer after
// `this`, and a by-value WinRT parameter is passed as a pointer to a
// temporary. The XamlRoot is read before the original runs, since the
// coroutine moves it into its frame.
using CommandBarControl_OnDpiChanged_t = void*(WINAPI*)(void* pThis,
                                                        void* pRet,
                                                        void* sender,
                                                        void* args);
CommandBarControl_OnDpiChanged_t CommandBarControl_OnDpiChanged_Original;
CommandBarControl_OnDpiChanged_t CommandBarControl_Wave1_OnDpiChanged_Original;

void AddXamlSourceFromByValueParam(void* param) {
    if (g_unloading || !param)
        return;
    try {
        wf::IInspectable object;
        winrt::copy_from_abi(object, *(void**)param);
        AddXamlSource(object);
    } catch (...) {
    }
}

void* WINAPI CommandBarControl_OnDpiChanged_Hook(void* pThis,
                                                 void* pRet,
                                                 void* sender,
                                                 void* args) {
    AddXamlSourceFromByValueParam(sender);
    return CommandBarControl_OnDpiChanged_Original(pThis, pRet, sender, args);
}

void* WINAPI CommandBarControl_Wave1_OnDpiChanged_Hook(void* pThis,
                                                       void* pRet,
                                                       void* sender,
                                                       void* args) {
    AddXamlSourceFromByValueParam(sender);
    return CommandBarControl_Wave1_OnDpiChanged_Original(pThis, pRet, sender,
                                                         args);
}

////////////////////////////////////////////////////////////////////////////////
// Layout

HWND GetActiveTab(HWND hWnd) {
    for (HWND child = GetWindow(hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child) &&
            IsWindowClass(child, L"ShellTabWindowClass")) {
            return child;
        }
    }
    return FindWindowExW(hWnd, nullptr, L"ShellTabWindowClass", nullptr);
}

HWND FindVisibleDescendant(HWND parent, PCWSTR className) {
    struct Param {
        PCWSTR className;
        HWND found;
    } param{className, nullptr};
    EnumChildWindows(
        parent,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto* p = reinterpret_cast<Param*>(lParam);
            if (IsWindowVisible(hWnd) && IsWindowClass(hWnd, p->className)) {
                p->found = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&param);
    return param.found;
}

// The height of the Finder path bar, above the status bar.
constexpr int kPathBarDip = 24;

// The Finder status bar below the file list, with the path bar.
int BarHeight(WindowState* s) {
    return g_settings.showStatusBar
               ? Scale(s, 30 + (g_settings.finderPathBar ? kPathBarDip : 0))
               : Scale(s, g_settings.panelRadius);
}

RECT AdjustTabRect(WindowState* s, HWND tab, RECT r) {
    RECT adjusted;
    adjusted.left = r.left + s->asideW - s->navOffset;
    // The classic command bar goes above the panel's top, where the tab's
    // region cuts it off (ApplyTabRegion).
    adjusted.top = r.top - s->topBand + s->tabBarPx;
    adjusted.right = std::max<LONG>(r.right - Scale(s, g_settings.panelGap),
                                    adjusted.left + 1);
    adjusted.bottom = std::max<LONG>(
        r.bottom - Scale(s, g_settings.panelGap) - BarHeight(s) + s->statusH,
        adjusted.top + 1);
    return adjusted;
}

LRESULT CALLBACK TabSubclassProc(HWND hWnd,
                                 UINT uMsg,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 UINT_PTR uIdSubclass,
                                 DWORD_PTR dwRefData);

// The radius of the file area's top left corner, next to the sidebar.
constexpr int kContentCornerDip = 12;

// That radius in pixels, or 0 for a square corner. Dark mode only: in light
// mode the window isn't glass there, so nothing could show in the corner.
int ContentCornerPx(WindowState* s) {
    int radius = Scale(s, kContentCornerDip);
    return s->translucent && s->headerApplied && s->panelTop == s->tabTop &&
                   s->tabTop >= radius && s->panelRight - s->asideW > radius * 4
               ? radius
               : 0;
}

// How many pixels at the left of a row of the corner (0 at the top) aren't
// fully inside its curve: the sidebar window draws those, antialiased, and
// the tab window under it leaves them out.
int ContentCornerCut(int radius, int row) {
    int x = 0;
    while (x < radius && radius - std::hypot(radius - x - 0.5f,
                                             radius - row - 0.5f) < 0.5f) {
        x++;
    }
    return x;
}

// Adds those pixels to a region, or takes them out of it.
void CombineContentCorner(HRGN region, int x, int y, int radius, int mode) {
    for (int row = 0; row < radius; row++) {
        int cut = ContentCornerCut(radius, row);
        if (cut <= 0)
            continue;
        if (HRGN piece = CreateRectRgn(x, y + row, x + cut, y + row + 1)) {
            CombineRgn(region, region, piece, mode);
            DeleteObject(piece);
        }
    }
}

// The region of a tab window. "Hide the classic command bar": the window is
// moved up by topBand (AdjustTabRect) and its region cuts that band off. The
// file area's rounded corner is cut off too, unless the Finder tab bar is
// above it (which then has the corner).
void ApplyTabRegion(WindowState* s, HWND tab) {
    WindowState::TabRegion want;
    auto intended = s->intended.find(tab);
    int radius = s->tabBarPx > 0 || intended == s->intended.end()
                     ? 0
                     : ContentCornerPx(s);
    if (s->topBand > 0 || radius > 0)
        want.top = std::clamp(s->topBand, 0, 0x7FFF);
    if (radius > 0) {
        want.cornerX =
            s->asideW - AdjustTabRect(s, tab, intended->second).left;
        want.radius = radius;
    }
    auto it = s->tabRegion.find(tab);
    if (want == (it == s->tabRegion.end() ? WindowState::TabRegion{}
                                          : it->second)) {
        return;
    }
    if (want.top < 0) {
        SetWindowRgn(tab, nullptr, TRUE);
        s->tabRegion.erase(tab);
        return;
    }
    HRGN region = CreateRectRgn(0, want.top, 0x7FFF, 0x7FFF);
    if (!region)
        return;
    if (want.radius > 0) {
        CombineContentCorner(region, want.cornerX, want.top, want.radius,
                             RGN_DIFF);
    }
    // The system owns the region from here on.
    if (SetWindowRgn(tab, region, TRUE))
        s->tabRegion[tab] = want;
    else
        DeleteObject(region);
}

void ClearTabRegions(WindowState* s) {
    for (auto const& [tab, region] : s->tabRegion) {
        if (IsWindow(tab))
            SetWindowRgn(tab, nullptr, TRUE);
    }
    s->tabRegion.clear();
}

void MoveTab(WindowState* s, HWND tab) {
    auto it = s->intended.find(tab);
    if (it == s->intended.end())
        return;
    RECT want = AdjustTabRect(s, tab, it->second);
    RECT current = GetChildRectInParent(tab);
    if (EqualRect(&want, &current))
        return;
    t_ownTabMove = true;
    SetWindowPos(tab, nullptr, want.left, want.top, want.right - want.left,
                 want.bottom - want.top,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    t_ownTabMove = false;
}

COLORREF DefaultViewKey() {
    return g_darkMode ? RGB(0x19, 0x19, 0x19) : RGB(0xFF, 0xFF, 0xFF);
}

// The file list's background color, sampled from a few points near the
// bottom of the view, which are empty in most folders. Text and icons stay
// opaque; only pixels of exactly this color become transparent.
bool DetectViewKey(WindowState* s, HWND tab, COLORREF* key) {
    HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView");
    HWND view =
        defView ? FindWindowExW(defView, nullptr, L"DirectUIHWND", nullptr)
                : nullptr;
    RECT rect;
    if (!view || !GetClientRect(view, &rect) || rect.right < 120 ||
        rect.bottom < 120) {
        return false;
    }
    int w = rect.right;
    int h = rect.bottom;
    int margin = Scale(s, 28);
    // A grid of points, so a selected or hovered row near the bottom (e.g. the
    // file "Open file location" selects) can't be taken for the background.
    POINT points[9];
    int xs[] = {margin, w / 2 + margin, w - margin};
    int ys[] = {h - 3, h * 3 / 4, h * 5 / 8};
    for (int i = 0; i < 9; i++)
        points[i] = {xs[i % 3], ys[i / 3]};
    HDC dc = GetDC(view);
    if (!dc)
        return false;
    std::map<COLORREF, int> counts;
    for (auto const& point : points) {
        COLORREF color = GetPixel(dc, point.x, point.y);
        if (color != CLR_INVALID)
            counts[color]++;
    }
    ReleaseDC(view, dc);
    for (auto const& [color, count] : counts) {
        if (count < 5)
            continue;
        COLORREF candidate = color;
        // The list's background is a gray; the selection is the accent color.
        int r = GetRValue(candidate), g = GetGValue(candidate),
            b = GetBValue(candidate);
        if (std::max({r, g, b}) - std::min({r, g, b}) > 8)
            return false;
        *key = candidate;
        return true;
    }
    return false;
}

// The deepest window of the active tab at a screen point, ignoring that parts
// of it are transparent.
HWND FindViewTarget(WindowState* s, POINT screen) {
    HWND current = GetActiveTab(s->hWnd);
    for (int depth = 0; current && depth < 16; depth++) {
        POINT pt = screen;
        ScreenToClient(current, &pt);
        HWND child = ChildWindowFromPointEx(
            current, pt, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED);
        if (!child || child == current)
            break;
        current = child;
    }
    return current;
}

// The window under the mouse without the WindowFromPoint hook's substitution.
HWND WindowFromPointReal(POINT pt);

// How long after a tab is added or comes in front the layout is checked
// every few milliseconds.
constexpr ULONGLONG kSettleMs = 3000;

void TrackTabs(WindowState* s) {
    for (HWND child = GetWindow(s->hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        if (s->intended.count(child) ||
            !IsWindowClass(child, L"ShellTabWindowClass")) {
            continue;
        }
        s->intended[child] = GetChildRectInParent(child);
        SetWindowSubclass(child, TabSubclassProc, 0, (DWORD_PTR)s);
        // A new tab: its contents show up over the next moments (slowly on
        // a slow PC), and the measurements are checked again meanwhile.
        if (s->overlay) {
            s->settleUntil = GetTickCount64() + kSettleMs;
            SetTimer(s->overlay, kTimerSettle, 15, nullptr);
        }
    }
    for (auto it = s->intended.begin(); it != s->intended.end();) {
        if (!IsWindow(it->first)) {
            it = s->intended.erase(it);
        } else {
            ++it;
        }
    }
}

// Returns whether navOffset or statusH changed. While a tab is still being
// created (a new tab on a slow PC), neither its file list nor its navigation
// pane is there or laid out yet: the last measurement is kept then, instead
// of moving every tab so that the navigation pane shows.
bool MeasureActiveTab(WindowState* s, HWND tab) {
    RECT tabRect;
    if (!GetWindowRect(tab, &tabRect) || tabRect.right <= tabRect.left)
        return false;
    int oldNav = s->navOffset;
    int oldStatus = s->statusH;
    int oldBand = s->topBand;

    RECT viewRect{};
    HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView");
    if (defView && GetWindowRect(GetParent(defView), &viewRect) &&
        viewRect.right > viewRect.left && viewRect.bottom > viewRect.top) {
        int nav = viewRect.left - tabRect.left;
        RECT treeRect{};
        HWND tree = FindVisibleDescendant(tab, L"NamespaceTreeControl");
        bool treeLaidOut = tree &&
                           GetWindowRect(GetParent(tree), &treeRect) &&
                           treeRect.right > treeRect.left;
        // The file list at the tab's left edge while the navigation pane is
        // visible: not laid out yet.
        if (!(nav <= 0 && treeLaidOut)) {
            s->topBand = g_settings.hideClassicBar
                             ? std::clamp<int>(viewRect.top - tabRect.top, 0,
                                               Scale(s, 160))
                             : 0;
            s->navOffset = std::clamp<int>(nav, 0, Scale(s, 800));
            s->statusH = std::clamp<int>(tabRect.bottom - viewRect.bottom, 0,
                                         Scale(s, 80));
        }
    } else {
        RECT treeRect{};
        HWND tree = FindVisibleDescendant(tab, L"NamespaceTreeControl");
        if (tree && GetWindowRect(GetParent(tree), &treeRect) &&
            treeRect.right > treeRect.left) {
            s->navOffset = std::clamp<int>(
                treeRect.right - tabRect.left + Scale(s, 4), 0, Scale(s, 800));
        }
    }
    return s->navOffset != oldNav || s->statusH != oldStatus ||
           s->topBand != oldBand;
}

bool NavButtonsInTabs(WindowState* s);

// The sidebar button in the tab row and the navigation buttons next to it,
// when the sidebar window draws them (not XAML).
RECT ToggleZone(WindowState* s) {
    if (s->xamlToggle)
        return {};
    RECT zone = s->toggleRect;
    if (NavButtonsInTabs(s))
        UnionRect(&zone, &zone, &s->tabNavRect);
    return zone;
}

// Where the sidebar window's part of the sidebar starts.
int SidebarTop(WindowState* s) {
    return s->xamlZone ? s->tabTop : s->panelTop;
}

// Where the sidebar window's area (sidebar, backdrop tint) starts.
int AreaTop(WindowState* s) {
    return s->xamlZone ? s->tabTop : s->zoneTop;
}

// The Finder tab bar, at the top of the panel (the tab windows are moved
// below it, AdjustTabRect); empty when it's hidden.
RECT FinderTabBarRect(WindowState* s) {
    if (s->tabBarPx <= 0)
        return {};
    return {s->asideW, s->tabTop, s->panelRight, s->tabTop + s->tabBarPx};
}

RECT PanelRect(WindowState* s) {
    return {s->asideW, s->panelTop, s->panelRight, s->panelBottom};
}

// Where the panel's header area ends.
LONG HeaderBottom(WindowState* s, int) {
    return s->tabTop;
}

// The rounded panel.
int PanelShapeCount(WindowState*) {
    return 1;
}

RECT PanelShape(WindowState* s, int) {
    return PanelRect(s);
}

RECT FinderTabBarRect(WindowState* s);

void UpdateRegion(WindowState* s) {
    RECT parts[9] = {
        s->translucent ? RECT{s->asideW, s->zoneTop, s->panelRight, s->tabTop}
                       : RECT{s->asideW, s->zoneTop, s->panelRight, s->panelTop},
        s->translucent ? s->selectedTabRect : RECT{},
        {0, AreaTop(s), s->asideW, s->clientH},
        {s->panelRight, AreaTop(s), s->clientW, s->clientH},
        s->finderBarRect,
        {s->asideW, s->contentBottom, s->panelRight, s->clientH},
        ToggleZone(s),
        // The folder's name and icon, drawn by the sidebar window
        // (PaintFinderTitle). Not the rest of their row: File Explorer's
        // title bar there, which moves the window.
        s->singleTabHidden ? FinderNameRect(s) : RECT{},
        // The Finder tab bar (PaintFinderTabBar).
        FinderTabBarRect(s),
    };
    // The file area's rounded corner; the Finder tab bar's when it's shown,
    // which is in the region already.
    int corner = s->tabBarPx > 0 ? 0 : ContentCornerPx(s);
    if (corner != s->regionCorner) {
        s->regionCorner = corner;
        memset(s->regionKey, 0, sizeof(s->regionKey));
    }
    if (memcmp(parts, s->regionKey, sizeof(parts)) == 0)
        return;
    memcpy(s->regionKey, parts, sizeof(parts));

    HRGN region = CreateRectRgn(0, 0, 0, 0);
    auto add = [region](RECT const& part, int mode) {
        if (IsRectEmpty(&part))
            return;
        HRGN piece = CreateRectRgnIndirect(&part);
        CombineRgn(region, region, piece, mode);
        DeleteObject(piece);
    };
    for (RECT const& part : parts)
        add(part, RGN_OR);
    CombineContentCorner(region, s->asideW, s->tabTop, corner, RGN_OR);
    // The system owns the region from here on.
    if (!SetWindowRgn(s->overlay, region, TRUE))
        DeleteObject(region);
}

void RelayoutNow(WindowState* s);


void Relayout(WindowState* s) {
    if (t_inRelayout || !s->overlay || IsIconic(s->hWnd))
        return;
    t_inRelayout = true;
    RelayoutNow(s);
    t_inRelayout = false;
}

// "macOS window buttons": the system draws no caption buttons for a window
// without WS_SYSMENU. Put back when the setting is turned off, the header
// isn't applied or the window is detached.
void ApplyMacWindowButtons(WindowState* s) {
    bool want = g_settings.macWindowButtons && s->headerApplied &&
                !g_unloading;
    LONG_PTR style = GetWindowLongPtrW(s->hWnd, GWL_STYLE);
    bool changed = false;
    if (want && (style & WS_SYSMENU)) {
        SetWindowLongPtrW(s->hWnd, GWL_STYLE, style & ~WS_SYSMENU);
        s->sysMenuRemoved = true;
        changed = true;
    } else if (!want && s->sysMenuRemoved) {
        if (!(style & WS_SYSMENU))
            SetWindowLongPtrW(s->hWnd, GWL_STYLE, style | WS_SYSMENU);
        s->sysMenuRemoved = false;
        changed = true;
    }
    if (changed) {
        SetWindowPos(s->hWnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_FRAMECHANGED);
        // The frame change can drop the backdrop for a moment.
        ApplyBackdrop(s);
    }
}

void RelayoutNow(WindowState* s) {
    UINT dpi = GetDpiForWindow(s->hWnd);
    if (dpi && dpi != s->dpi) {
        s->dpi = dpi;
        s->bitmaps.clear();
    }
    t_dpi = s->dpi;

    TrackTabs(s);
    HWND activeTab = GetActiveTab(s->hWnd);
    if (!activeTab)
        return;

    RECT client;
    GetClientRect(s->hWnd, &client);
    s->clientW = client.right;
    s->clientH = client.bottom;
    if (s->clientW <= 0 || s->clientH <= 0)
        return;

    MeasureActiveTab(s, activeTab);

    RECT intended = s->intended.count(activeTab)
                        ? s->intended[activeTab]
                        : GetChildRectInParent(activeTab);
    int gap = Scale(s, g_settings.panelGap);
    bool wasTranslucent = s->translucent;
    s->translucent = g_darkMode;
    // The file list and its scroll bars may have painted before (e.g. a
    // window opened from another app's "Open file location"), opaque, and
    // they keep that until something repaints them.
    if (s->translucent != wasTranslucent) {
        RedrawWindow(activeTab, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    s->asideW = std::min(Scale(s, SidebarDip(s)), s->clientW / 2);
    s->tabTop = intended.top;
    s->panelRight = std::max<int>(intended.right - gap, s->asideW + 1);
    s->panelBottom = std::max<int>(intended.bottom - gap, s->tabTop + 1);
    s->contentBottom = std::max(s->panelBottom - BarHeight(s), s->tabTop);
    if (activeTab != s->lastActiveTab) {
        s->lastActiveTab = activeTab;
        s->settleUntil = GetTickCount64() + kSettleMs;
        SetTimer(s->overlay, kTimerSettle, 15, nullptr);
    }

    ApplyMacWindowButtons(s);
    MeasureHeader(s);
    // The toggle was just measured, which can hide the sidebar.
    if (int asideW = std::min(Scale(s, SidebarDip(s)), s->clientW / 2);
        asideW != s->asideW) {
        s->asideW = asideW;
        s->panelRight = std::max<int>(intended.right - gap, s->asideW + 1);
        UpdateHeaderMargins(s);
    }
    s->panelTop = s->headerTopPx >= 0 && s->headerTopPx < s->tabTop
                      ? s->headerTopPx
                      : s->tabTop;
    s->zoneTop = s->panelTop;
    if (s->panelTop < s->tabTop) {
        if (HeaderGapActive() && s->headerApplied) {
            // The address bar was moved down by the gap; the gap is above it.
            // Without the translucent panel, the sidebar window only draws
            // the backdrop's tint in it (UpdateRegion).
            s->zoneTop = std::max(s->panelTop - Scale(s, kHeaderGapDip), 0);
        } else if (s->translucent) {
            s->panelTop = std::min(s->zoneTop + Scale(s, 6), s->tabTop);
        }
    }
    UpdateXamlSidebar(s);

    if (s->translucent && !s->viewKey)
        s->viewKey = DefaultViewKey();
    for (auto const& [tab, rect] : s->intended) {
        MoveTab(s, tab);
        ApplyTabRegion(s, tab);
    }

    // Keep the overlay above File Explorer's windows. Its region only covers
    // the sidebar, the edges of the panel and the sidebar button.
    bool raise = false;
    for (HWND child = GetWindow(s->hWnd, GW_CHILD);
         child && child != s->overlay; child = GetWindow(child, GW_HWNDNEXT)) {
        if (IsWindowVisible(child)) {
            raise = true;
            break;
        }
    }
    RECT overlayRect = GetChildRectInParent(s->overlay);
    if (raise || overlayRect.right != s->clientW ||
        overlayRect.bottom != s->clientH || overlayRect.left != 0 ||
        overlayRect.top != 0) {
        SetWindowPos(s->overlay, HWND_TOP, 0, 0, s->clientW, s->clientH,
                     SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                         (raise ? 0 : SWP_NOZORDER));
    }
    UpdateRegion(s);

    // Anything drawn depends on these; a partial repaint after they change
    // leaves stale pixels, which show through the file list too.
    RECT geometry[2] = {
        {s->clientW, s->clientH, s->asideW, s->panelTop},
        {s->tabTop, s->panelRight, s->panelBottom, s->contentBottom},
    };
    if (memcmp(geometry, s->geometryKey, sizeof(geometry)) != 0) {
        memcpy(s->geometryKey, geometry, sizeof(geometry));
        InvalidateRect(s->overlay, nullptr, FALSE);
    }

    MARGINS margins = s->translucent
                          ? MARGINS{-1, -1, -1, -1}
                          : MARGINS{s->asideW, s->clientW - s->panelRight,
                                    s->tabTop, s->clientH - s->contentBottom};
    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        changed = memcmp(&margins, &s->appliedMargins, sizeof(margins)) != 0;
        s->appliedMargins = margins;
    }
    if (changed) {
        DwmExtendFrameIntoClientArea_Original(s->hWnd, &margins);
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
}

LRESULT CALLBACK TabSubclassProc(HWND hWnd,
                                 UINT uMsg,
                                 WPARAM wParam,
                                 LPARAM lParam,
                                 UINT_PTR uIdSubclass,
                                 DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    switch (uMsg) {
        case WM_WINDOWPOSCHANGING: {
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            if (t_ownTabMove || g_unloading ||
                ((pos->flags & SWP_NOMOVE) && (pos->flags & SWP_NOSIZE))) {
                break;
            }
            auto found = s->intended.find(hWnd);
            if (found == s->intended.end())
                break;
            RECT& intended = found->second;
            int width = intended.right - intended.left;
            int height = intended.bottom - intended.top;
            if (!(pos->flags & SWP_NOMOVE)) {
                intended.left = pos->x;
                intended.top = pos->y;
            }
            if (!(pos->flags & SWP_NOSIZE)) {
                width = pos->cx;
                height = pos->cy;
            }
            intended.right = intended.left + width;
            intended.bottom = intended.top + height;

            RECT adjusted = AdjustTabRect(s, hWnd, intended);
            pos->x = adjusted.left;
            pos->y = adjusted.top;
            pos->cx = adjusted.right - adjusted.left;
            pos->cy = adjusted.bottom - adjusted.top;
            pos->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
            break;
        }

        case WM_WINDOWPOSCHANGED: {
            // Right away, so that a tab brought to the front doesn't show the
            // previous one through it.
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
            if (!t_ownTabMove && !(pos->flags & SWP_NOZORDER))
                Relayout(s);
            else if (s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            return result;
        }

        case WM_SHOWWINDOW:
            if (s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            break;

        case WM_NCDESTROY:
            s->intended.erase(hWnd);
            s->tabRegion.erase(hWnd);
            RemoveWindowSubclass(hWnd, TabSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Shell view: navigation, current folder and the status text

winrt::com_ptr<IShellBrowser> GetShellBrowser(WindowState* s) {
    HWND tab = GetActiveTab(s->hWnd);
    if (!tab)
        return nullptr;
    auto* browser = reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kMsgGetShellBrowser, 0, 0));
    winrt::com_ptr<IShellBrowser> result;
    result.copy_from(browser);
    return result;
}

void Navigate(WindowState* s, PCIDLIST_ABSOLUTE pidl, bool newWindow) {
    if (!pidl)
        return;
    auto browser = GetShellBrowser(s);
    if (!browser)
        return;
    browser->BrowseObject(
        pidl, (newWindow ? SBSP_NEWBROWSER : SBSP_SAMEBROWSER) | SBSP_ABSOLUTE);
}

void NavigateParsingName(WindowState* s, PCWSTR name, bool newWindow) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(name, nullptr, &pidl, 0, nullptr))) {
        Navigate(s, pidl, newWindow);
        ILFree(pidl);
    }
}

PROPERTYKEY GetSizeKey() {
    static PROPERTYKEY key = []() {
        PROPERTYKEY k{};
        PSGetPropertyKeyFromName(L"System.Size", &k);
        return k;
    }();
    return key;
}

// Counts the size of folders on a worker thread (showFolderSize), and of the
// selected files whose size the view doesn't have (read from the file).
struct FolderSizeParams {
    HWND overlay;
    UINT job;
    std::shared_ptr<std::atomic<bool>> cancel;
    std::vector<std::wstring> paths;
    std::vector<std::wstring> files;
};

// A path FindFirstFileEx takes even when longer than MAX_PATH.
std::wstring LongPath(std::wstring const& path) {
    if (path.starts_with(L"\\\\?\\"))
        return path;
    if (path.starts_with(L"\\\\"))
        return L"\\\\?\\UNC\\" + path.substr(2);
    return L"\\\\?\\" + path;
}

// A network share (UNC) or a mapped network drive.
bool IsRemotePath(PCWSTR path) {
    if (path[0] == L'\\' && path[1] == L'\\')
        return true;
    if (path[0] && path[1] == L':') {
        WCHAR root[] = {path[0], L':', L'\\', 0};
        return GetDriveTypeW(root) == DRIVE_REMOTE;
    }
    return false;
}

DWORD WINAPI FolderSizeThread(LPVOID param) {
    auto* p = static_cast<FolderSizeParams*>(param);
    auto cancelled = [p]() {
        return g_unloading || p->cancel->load() || !IsWindow(p->overlay);
    };

    ULONGLONG size = 0;
    for (auto const& file : p->files) {
        if (cancelled())
            break;
        WIN32_FILE_ATTRIBUTE_DATA data;
        if (GetFileAttributesExW(LongPath(file).c_str(), GetFileExInfoStandard,
                                 &data) &&
            !(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            size += (static_cast<ULONGLONG>(data.nFileSizeHigh) << 32) |
                    data.nFileSizeLow;
        }
    }
    ULONGLONG start = GetTickCount64();
    ULONGLONG lastPost = start;
    ULONGLONG items = 0;
    bool tooBig = false;
    std::vector<std::wstring> stack;
    for (auto const& path : p->paths)
        stack.push_back(LongPath(path));
    while (!stack.empty() && !cancelled() && !tooBig) {
        std::wstring folder = std::move(stack.back());
        stack.pop_back();
        if (!folder.empty() && folder.back() != L'\\')
            folder += L'\\';
        WIN32_FIND_DATAW data;
        HANDLE find = FindFirstFileExW((folder + L'*').c_str(),
                                       FindExInfoBasic, &data,
                                       FindExSearchNameMatch, nullptr,
                                       FIND_FIRST_EX_LARGE_FETCH);
        if (find == INVALID_HANDLE_VALUE)
            continue;
        do {
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                // Junctions and links aren't followed: what they point to
                // is counted where it is (and loops are avoided).
                if (!(data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
                    wcscmp(data.cFileName, L".") != 0 &&
                    wcscmp(data.cFileName, L"..") != 0) {
                    stack.push_back(folder + data.cFileName);
                }
            } else {
                size += (static_cast<ULONGLONG>(data.nFileSizeHigh) << 32) |
                        data.nFileSizeLow;
            }
            // A whole system or user folder (C:\Windows, C:\Users): the
            // disk isn't kept busy for minutes for a status bar.
            if (++items >= kFolderSizeMaxItems) {
                tooBig = true;
                break;
            }
        } while (!cancelled() && FindNextFileW(find, &data));
        FindClose(find);

        ULONGLONG now = GetTickCount64();
        if (now - start >= kFolderSizeMaxMs && !stack.empty())
            tooBig = true;
        if (now - lastPost >= 300) {
            lastPost = now;
            PostMessageW(p->overlay, kMsgFolderSize, p->job,
                         static_cast<LPARAM>(size));
        }
    }
    if (!cancelled()) {
        WPARAM flags = kFolderSizeDone | (tooBig ? kFolderSizeTooBig : 0);
        PostMessageW(p->overlay, kMsgFolderSize, p->job | flags,
                     static_cast<LPARAM>(tooBig ? 0 : size));
    }
    delete p;
    return 0;
}

// Starts counting the size of the given folders, unless they are the ones
// already counted; an empty list stops counting.
void UpdateFolderSize(WindowState* s,
                      std::wstring key,
                      std::vector<std::wstring> paths,
                      std::vector<std::wstring> files) {
    auto& f = s->folderSize;
    if (key == f.key)
        return;
    if (f.cancel)
        f.cancel->store(true);
    f.cancel = nullptr;
    f.key = std::move(key);
    f.job = static_cast<UINT>((f.job + 1) &
                              ~(kFolderSizeDone | kFolderSizeTooBig));
    f.size = 0;
    f.done = true;
    f.tooBig = false;
    if ((paths.empty() && files.empty()) || !s->overlay)
        return;
    auto* p = new FolderSizeParams{s->overlay, f.job,
                                   std::make_shared<std::atomic<bool>>(false),
                                   std::move(paths), std::move(files)};
    auto cancel = p->cancel;
    if (!StartWorkerThread(FolderSizeThread, p)) {
        delete p;
        f.key.clear();
        return;
    }
    f.cancel = std::move(cancel);
    f.done = false;
}

std::wstring FormatStatus(int count,
                          int selected,
                          ULONGLONG size,
                          bool haveSize,
                          bool sizePending) {
    std::wstring text = TrN(L"{0} item|{0} items", count);
    if (selected > 0) {
        text += L"     ";
        text += TrN(L"{0} selected|{0} selected", selected);
        if (sizePending && size == 0) {
            text += L" \u00B7 " + std::wstring(Tr(L"Calculating size\u2026"));
        } else if (haveSize || sizePending) {
            WCHAR sizeText[64];
            if (StrFormatByteSizeEx(size,
                                    SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT,
                                    sizeText, ARRAYSIZE(sizeText)) == S_OK) {
                text += L" \u00B7 ";
                text += sizeText;
                if (sizePending)
                    text += L"\u2026";
            }
        }
    }
    return text;
}

////////////////////////////////////////////////////////////////////////////////
// Tabs

void UpdateXamlSidebar(WindowState* s);

void UpdateTooltipRect(WindowState* s);

// The icon size File Explorer's "Large icons" command uses.
constexpr int kLargeIconSize = 96;

int ViewModeIndex(FOLDERVIEWMODE mode, int iconSize) {
    if (mode == FVM_DETAILS)
        return 0;
    if (mode == FVM_ICON && iconSize >= kLargeIconSize &&
        iconSize < 2 * kLargeIconSize) {
        return 1;
    }
    return 2;
}

bool IsThisPc(std::wstring const& parsing) {
    return _wcsicmp(parsing.c_str(),
                    L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}") == 0;
}

void UpdateFinderBarVisual(WindowState* s);

// The Finder toolbar's views: 0 Icons, 1 List (Details), 2 Columns (File
// Explorer's List view, which flows in columns), 3 Gallery (Extra large
// icons).
// Keys sent with SendInput go to whatever window is in the foreground, and
// add up with keys held down: they're only sent while this File Explorer
// window is the foreground window and no modifier is physically held, so a
// shortcut can't land in another program (Ctrl+W closing a browser tab).
bool CanSendKeysTo(WindowState* s) {
    for (int key : {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LWIN, VK_RWIN}) {
        if (GetAsyncKeyState(key) & 0x8000)
            return false;
    }
    HWND foreground = GetForegroundWindow();
    if (foreground && GetAncestor(foreground, GA_ROOT) == s->hWnd)
        return true;
    SetForegroundWindow(s->hWnd);
    foreground = GetForegroundWindow();
    return foreground && GetAncestor(foreground, GA_ROOT) == s->hWnd;
}

void FinderSetView(WindowState* s, int index) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return;
    auto folderView = view.try_as<IFolderView2>();
    if (!folderView)
        return;
    HRESULT hr = E_FAIL;
    switch (index) {
        case 0: {
            int size = s->iconSize >= kSliderMinIcon && s->iconSize < 240
                           ? s->iconSize
                           : kLargeIconSize;
            hr = folderView->SetViewModeAndIconSize(FVM_ICON, size);
            break;
        }
        case 1:
            hr = folderView->SetViewModeAndIconSize(FVM_DETAILS, -1);
            break;
        case 2:
            hr = folderView->SetViewModeAndIconSize(FVM_LIST, -1);
            break;
        case 3:
            hr = folderView->SetViewModeAndIconSize(FVM_ICON, 256);
            break;
    }
    // Some folders (Home, Recent items, search results) refuse or ignore it:
    // File Explorer's own shortcut then (Ctrl+Shift+2 large icons, 6
    // details, 5 list, 1 extra large icons), which every folder takes.
    FOLDERVIEWMODE mode = FVM_AUTO;
    int iconSize = 0;
    bool applied = SUCCEEDED(hr) &&
                   SUCCEEDED(folderView->GetViewModeAndIconSize(&mode,
                                                                &iconSize)) &&
                   mode == (index == 1   ? FVM_DETAILS
                            : index == 2 ? FVM_LIST
                                         : FVM_ICON);
    if (!applied) {
        Wh_Log(L"Finder view %d: %08X, using the shortcut", index, (UINT)hr);
        static const WORD digits[] = {'2', '6', '5', '1'};
        if (HWND tab = GetActiveTab(s->hWnd)) {
            if (HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView"))
                SetFocus(defView);
        }
        if (!CanSendKeysTo(s)) {
            MessageBeep(MB_ICONWARNING);
            return;
        }
        INPUT inputs[6] = {};
        WORD keys[3] = {VK_CONTROL, VK_SHIFT, digits[index]};
        for (int i = 0; i < 3; i++) {
            inputs[i].type = INPUT_KEYBOARD;
            inputs[i].ki.wVk = keys[i];
            inputs[5 - i].type = INPUT_KEYBOARD;
            inputs[5 - i].ki.wVk = keys[i];
            inputs[5 - i].ki.dwFlags = KEYEVENTF_KEYUP;
        }
        SendInput(6, inputs, sizeof(INPUT));
    }
    s->finderView = index;
    UpdateFinderBarVisual(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

// The Finder status bar's slider: the icon size at a point of its track.
void ApplyIconSlider(WindowState* s, float x) {
    if (s->sliderRight <= s->sliderLeft)
        return;
    float t = std::clamp((x - s->sliderLeft) / (s->sliderRight - s->sliderLeft),
                         0.0f, 1.0f);
    int size = static_cast<int>(
        std::lround(kSliderMinIcon + t * (kSliderMaxIcon - kSliderMinIcon)));
    if (size == s->iconSize ||
        (std::abs(size - s->iconSize) < 4 && t > 0 && t < 1)) {
        return;
    }
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return;
    auto folderView = view.try_as<IFolderView2>();
    if (!folderView ||
        FAILED(folderView->SetViewModeAndIconSize(FVM_ICON, size))) {
        return;
    }
    s->iconSize = size;
    s->finderView = size >= 240 ? 3 : 0;
    UpdateFinderBarVisual(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

////////////////////////////////////////////////////////////////////////////////
// The current folder: name, item count, selection size and free space

void UpdateFinderBarVisual(WindowState* s);

// The folders of the path bar, from the top one to `pidl`. The desktop, the
// root of every ID list, is left out, like the Finder leaves out the
// Computer.
std::vector<PathSegment> BuildPathSegments(PCIDLIST_ABSOLUTE pidl) {
    std::vector<PathSegment> segments;
    PIDLIST_ABSOLUTE current = ILClone(pidl);
    while (current && current->mkid.cb && segments.size() < 32) {
        PathSegment segment;
        segment.name = GetPidlName(current, SIGDN_NORMALDISPLAY);
        auto* bytes = reinterpret_cast<const BYTE*>(current);
        segment.pidl.assign(bytes, bytes + ILGetSize(current));
        std::wstring path = GetPidlName(current, SIGDN_FILESYSPATH);
        if (IsThisPc(GetPidlName(current, SIGDN_DESKTOPABSOLUTEPARSING)))
            segment.glyph = L"\uE7F8";
        else if (!path.empty() && PathIsRootW(path.c_str()))
            segment.glyph = L"\uEDA2";
        else
            segment.glyph = L"\uE8B7";
        winrt::com_ptr<IDWriteTextLayout> layout;
        if (g_dwriteFactory && g_text.status && !segment.name.empty() &&
            SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                segment.name.c_str(), static_cast<UINT32>(segment.name.size()),
                g_text.status.get(), 2000, kPathBarDip, layout.put()))) {
            DWRITE_TEXT_METRICS metrics{};
            layout->GetMetrics(&metrics);
            segment.width = std::ceil(metrics.width);
        }
        segments.push_back(std::move(segment));
        if (!ILRemoveLastID(current))
            break;
    }
    ILFree(current);
    std::reverse(segments.begin(), segments.end());
    return segments;
}

DWORD WINAPI FreeSpaceThread(LPVOID param) {
    auto* job = static_cast<std::shared_ptr<FreeSpaceJob>*>(param);
    std::wstring text;
    ULARGE_INTEGER available{};
    WCHAR sizeText[64];
    if (!g_unloading &&
        GetDiskFreeSpaceExW((*job)->path.c_str(), &available, nullptr,
                            nullptr) &&
        StrFormatByteSizeEx(available.QuadPart,
                            SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT,
                            sizeText, ARRAYSIZE(sizeText)) == S_OK) {
        text = TrF(L"{0} available", {sizeText});
    }
    {
        std::lock_guard<std::mutex> lock((*job)->mutex);
        (*job)->text = std::move(text);
        (*job)->done = true;
    }
    if (!g_unloading)
        PostMessageW((*job)->overlay, kMsgFreeSpace, 0, 0);
    delete job;
    return 0;
}

void StartFreeSpace(WindowState* s, std::wstring const& path) {
    auto job = std::make_shared<FreeSpaceJob>();
    job->overlay = s->overlay;
    job->path = path;
    auto* param = new std::shared_ptr<FreeSpaceJob>(job);
    if (!StartWorkerThread(FreeSpaceThread, param)) {
        delete param;
        return;
    }
    s->freeSpaceCache.job = std::move(job);
}

namespace Tags {
PCWSTR Name(int i);
int FolderTag(std::wstring const& path);
}  // namespace Tags

void UpdateViewInfo(WindowState* s) {
    std::wstring parsing;
    std::wstring status = s->statusText;
    int viewMode = -1;
    int finderView = -1;
    int iconSize = 0;
    int selectedCount = 0;
    std::wstring folderTitle;
    std::wstring fileSystemPath;
    std::wstring freeSpace = s->freeSpaceText;

    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (browser)
        browser->QueryActiveShellView(view.put());
    auto folderView = view ? view.try_as<IFolderView2>() : nullptr;

    if (folderView) {
        winrt::com_ptr<IPersistFolder2> folder;
        if (SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(folder.put())))) {
            PIDLIST_ABSOLUTE pidl = nullptr;
            if (SUCCEEDED(folder->GetCurFolder(&pidl)) && pidl) {
                // The names are asked again only when the folder changes
                // (or every few seconds, for a drive's new label): this runs
                // every tick, and every 40 ms after a click.
                auto* bytes = reinterpret_cast<const BYTE*>(pidl);
                UINT size = ILGetSize(pidl);
                auto& names = s->folderNames;
                ULONGLONG nameTime = GetTickCount64();
                bool folderChanged =
                    names.pidl.size() != size ||
                    memcmp(names.pidl.data(), bytes, size) != 0;
                // The path bar is built again only when the folder changes
                // (a renamed folder has a new ID list).
                if (g_settings.finderPathBar &&
                    (folderChanged || s->pathSegments.empty())) {
                    s->pathSegments = BuildPathSegments(pidl);
                    InvalidateRect(s->overlay, nullptr, FALSE);
                }
                if (folderChanged || nameTime - names.time > 5000) {
                    names.time = nameTime;
                    names.pidl.assign(bytes, bytes + size);
                    names.parsing =
                        GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
                    names.title = GetPidlName(pidl, SIGDN_NORMALDISPLAY);
                    names.fileSystemPath = GetPidlName(pidl, SIGDN_FILESYSPATH);
                }
                // A tag's folder: the tag's name in the mod's language (File
                // Explorer keeps the one it read first), and only that in
                // the path bar, without the mod's own storage folders.
                int tag = Tags::FolderTag(names.fileSystemPath);
                if (tag >= 0) {
                    names.title = Tags::Name(tag);
                    auto& segments = s->pathSegments;
                    if (segments.size() > 1)
                        segments.erase(segments.begin(), segments.end() - 1);
                    if (!segments.empty())
                        segments.back().name = names.title;
                }
                parsing = names.parsing;
                folderTitle = names.title;
                fileSystemPath = names.fileSystemPath;
                ILFree(pidl);
            }
        }

        int count = 0;
        int selected = 0;
        int first = -1;
        int focused = -1;
        folderView->ItemCount(SVGIO_ALLVIEW, &count);
        folderView->ItemCount(SVGIO_SELECTION, &selected);
        if (selected > 0)
            folderView->GetSelectedItem(-1, &first);
        folderView->GetFocusedItem(&focused);

        FOLDERVIEWMODE mode = FVM_AUTO;
        selectedCount = selected;
        if (SUCCEEDED(folderView->GetViewModeAndIconSize(&mode, &iconSize))) {
            viewMode = ViewModeIndex(mode, iconSize);
            switch (mode) {
                case FVM_DETAILS:
                    finderView = 1;
                    break;
                case FVM_LIST:
                    finderView = 2;
                    break;
                case FVM_ICON:
                case FVM_SMALLICON:
                case FVM_THUMBNAIL:
                    finderView = iconSize >= 240 ? 3 : 0;
                    break;
                default:
                    finderView = -1;
                    break;
            }
            // The slider stays in Small icons too, to bring the icons back.
            if (mode != FVM_ICON && mode != FVM_SMALLICON &&
                mode != FVM_THUMBNAIL) {
                iconSize = 0;
            }
        }
        // No view buttons on This PC.
        if (IsThisPc(parsing))
            viewMode = -1;

        auto& key = s->statusKey;
        ULONGLONG now = GetTickCount64();
        // Made again when the view or its selection changes, or when asked
        // (key.time set to 0: a folder size or free space arrived).
        if (key.count != count || key.selected != selected ||
            key.first != first || key.focused != focused ||
            key.folder != parsing || key.time == 0) {
            key.count = count;
            key.selected = selected;
            key.first = first;
            key.focused = focused;
            key.folder = parsing;
            key.time = now;

            ULONGLONG size = 0;
            bool haveSize = false;
            std::wstring folderKey;
            std::vector<std::wstring> folderPaths;
            std::vector<std::wstring> filePaths;
            winrt::com_ptr<IShellItemArray> selection;
            // Read on the window's thread at each change of the selection
            // (every 40 ms while a rectangle selects): kept small, and a
            // bigger selection shows its count without a size.
            if (selected > 0 && selected <= 500 &&
                SUCCEEDED(folderView->GetSelection(FALSE, selection.put())) &&
                selection) {
                DWORD items = 0;
                selection->GetCount(&items);
                for (DWORD i = 0; i < items; i++) {
                    winrt::com_ptr<IShellItem> item;
                    if (FAILED(selection->GetItemAt(i, item.put())))
                        continue;
                    SFGAOF attributes = 0;
                    if (FAILED(item->GetAttributes(
                            SFGAO_FOLDER | SFGAO_STREAM | SFGAO_FILESYSTEM,
                            &attributes))) {
                        attributes = 0;
                    }
                    // Zip and other archives are folders and streams; they
                    // count as files.
                    if ((attributes & SFGAO_FOLDER) &&
                        !(attributes & SFGAO_STREAM)) {
                        PWSTR path = nullptr;
                        if (g_settings.showFolderSize &&
                            (attributes & SFGAO_FILESYSTEM) &&
                            SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH,
                                                           &path)) &&
                            path) {
                            // Whole drives would take too long, and so
                            // would network shares.
                            if (!PathIsRootW(path) && !IsRemotePath(path)) {
                                folderKey += path;
                                folderKey += L'|';
                                folderPaths.push_back(path);
                            }
                        }
                        CoTaskMemFree(path);
                        continue;
                    }
                    auto item2 = item.try_as<IShellItem2>();
                    ULONGLONG itemSize = 0;
                    if (item2 &&
                        SUCCEEDED(item2->GetUInt64(GetSizeKey(), &itemSize))) {
                        size += itemSize;
                        haveSize = true;
                        continue;
                    }
                    // Some files have no System.Size in the view (archives
                    // among them): their size is read from the file, on the
                    // worker thread that counts the folders.
                    PWSTR path = nullptr;
                    if ((attributes & SFGAO_FILESYSTEM) &&
                        SUCCEEDED(
                            item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                        path) {
                        folderKey += L'>';
                        folderKey += path;
                        folderKey += L'|';
                        filePaths.push_back(path);
                    }
                    CoTaskMemFree(path);
                }
            }
            UpdateFolderSize(s, std::move(folderKey), std::move(folderPaths),
                             std::move(filePaths));
            auto const& folderSize = s->folderSize;
            if (folderSize.tooBig) {
                // Not counted to the end: no size at all, rather than a
                // wrong one.
                haveSize = false;
            } else if (!folderSize.key.empty()) {
                size += folderSize.size;
                haveSize = haveSize || folderSize.done;
            }
            status = FormatStatus(count, selected, size, haveSize,
                                  !folderSize.key.empty() && !folderSize.done);
            // The Finder status bar: "18 items, 274 GB available".
            auto& space = s->freeSpaceCache;
            if (fileSystemPath != space.path) {
                space.path = fileSystemPath;
                space.text.clear();
                space.job = nullptr;
                if (g_settings.finderStatusBar && !fileSystemPath.empty() &&
                    s->overlay) {
                    StartFreeSpace(s, fileSystemPath);
                }
            }
            freeSpace = space.text;
        }
    } else {
        status.clear();
    }

    if (!folderView) {
        freeSpace.clear();
        if (!s->pathSegments.empty()) {
            s->pathSegments.clear();
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
    }

    if (parsing != s->currentParsing ||
        status != s->statusText || viewMode != s->viewMode ||
        finderView != s->finderView || iconSize != s->iconSize ||
        selectedCount != s->selectedCount || freeSpace != s->freeSpaceText) {
        s->viewMode = viewMode;
        s->finderView = finderView;
        s->iconSize = iconSize;
        s->selectedCount = selectedCount;
        s->freeSpaceText = std::move(freeSpace);
        s->currentParsing = std::move(parsing);
        s->statusText = std::move(status);
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
    if (folderTitle != s->folderTitle) {
        s->folderTitle = std::move(folderTitle);
        InvalidateRect(s->overlay, nullptr, FALSE);
    }
    UpdateFinderBarVisual(s);
}

////////////////////////////////////////////////////////////////////////////////
// Sidebar data loading

struct LoadParams {
    HWND overlay;
    bool favorites;
    bool drives;
    bool userFolder;
    bool oneDrive;
    bool network;
    bool otherDevices;
};

DWORD WINAPI LoadThread(LPVOID param) {
    auto* p = static_cast<LoadParams*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    auto* data = new SideData;
    if (p->favorites)
        LoadFavorites(data->favorites);
    if (p->drives)
        LoadDrives(data->drives, p->userFolder);
    // Shown after This PC, whether it's shown or not.
    LoadPlaces(data->drives, p->oneDrive, p->network, p->otherDevices);

    if (g_unloading ||
        !PostMessageW(p->overlay, kMsgSideData, 0, (LPARAM)data)) {
        FreeItems(data->favorites);
        FreeItems(data->drives);
        delete data;
    }

    if (SUCCEEDED(hr))
        CoUninitialize();
    delete p;
    return 0;
}

void RequestLoad(WindowState* s, bool force) {
    if (g_unloading || s->loading || !s->overlay)
        return;
    ULONGLONG now = GetTickCount64();
    if (!force && now - s->lastLoad < 3000)
        return;

    auto* params = new LoadParams{s->overlay, g_settings.showFavorites,
                                  g_settings.showDrives,
                                  g_settings.showUserFolder,
                                  g_settings.showOneDrive,
                                  g_settings.showNetwork,
                                  g_settings.showOtherDevices};
    if (!StartWorkerThread(LoadThread, params)) {
        delete params;
        return;
    }
    s->loading = true;
    s->lastLoad = now;
}

void ReleaseIconBitmaps(WindowState* s, std::vector<SideItem> const& items) {
    for (auto const& item : items) {
        if (item.icon)
            s->bitmaps.erase(item.icon);
    }
}

// Sorts the favorites by the stored order; the others keep Quick access's
// order after them.
void ApplyFavoriteOrder(std::vector<SideItem>& favorites) {
    std::vector<std::wstring> order;
    {
        std::lock_guard<std::mutex> lock(g_favoriteOrderMutex);
        order = g_favoriteOrder;
    }
    if (order.empty())
        return;
    auto rank = [&](SideItem const& item) {
        for (size_t i = 0; i < order.size(); i++) {
            if (!item.parsing.empty() &&
                _wcsicmp(order[i].c_str(), item.parsing.c_str()) == 0) {
                return i;
            }
        }
        return order.size();
    };
    std::vector<std::pair<size_t, size_t>> keys;  // Rank, index.
    for (size_t i = 0; i < favorites.size(); i++)
        keys.push_back({rank(favorites[i]), i});
    std::stable_sort(keys.begin(), keys.end(),
                     [](auto const& a, auto const& b) {
                         return a.first < b.first;
                     });
    std::vector<SideItem> sorted;
    sorted.reserve(favorites.size());
    for (auto const& key : keys)
        sorted.push_back(std::move(favorites[key.second]));
    favorites = std::move(sorted);
}

void CancelFavoriteDrag(WindowState* s) {
    if (!s->favDragging)
        return;
    s->favDragging = false;
    s->favDragIndex = -1;
    s->favDropAnchor = -1;
    if (GetCapture() == s->overlay)
        ReleaseCapture();
    InvalidateRect(s->overlay, nullptr, FALSE);
}

// Messages with a heap payload that are still queued for an overlay being
// destroyed are taken off the queue and their payload freed.
void FreePendingOverlayPayloads(HWND overlay) {
    MSG msg;
    while (PeekMessageW(&msg, overlay, kMsgSideData, kMsgSideData,
                        PM_REMOVE)) {
        auto* data = reinterpret_cast<SideData*>(msg.lParam);
        if (data) {
            FreeItems(data->favorites);
            FreeItems(data->drives);
            delete data;
        }
    }
    while (PeekMessageW(&msg, overlay, kMsgOpenInTab, kMsgOpenInTab,
                        PM_REMOVE)) {
        ILFree(reinterpret_cast<PIDLIST_ABSOLUTE>(msg.lParam));
    }
    // The text typed in the search field and in Go to Folder.
    for (UINT message : {kMsgFinderSearch, kMsgFinderGoTo}) {
        while (PeekMessageW(&msg, overlay, message, message, PM_REMOVE))
            delete reinterpret_cast<std::wstring*>(msg.lParam);
    }
}

void OnSideData(WindowState* s, SideData* data) {
    // The indexes of a drag in progress would no longer match.
    CancelFavoriteDrag(s);
    ApplyFavoriteOrder(data->favorites);
    s->loading = false;
    s->sideLoaded = true;
    ReleaseIconBitmaps(s, s->favorites);
    ReleaseIconBitmaps(s, s->drives);
    FreeItems(s->favorites);
    FreeItems(s->drives);
    s->favorites = std::move(data->favorites);
    s->drives = std::move(data->drives);
    delete data;
    InvalidateRect(s->overlay, nullptr, FALSE);
}

std::wstring ExpandEnv(std::wstring const& value) {
    if (value.find(L'%') == std::wstring::npos)
        return value;
    WCHAR buffer[4096];
    DWORD length =
        ExpandEnvironmentStringsW(value.c_str(), buffer, ARRAYSIZE(buffer));
    return length && length <= ARRAYSIZE(buffer) ? buffer : value;
}

////////////////////////////////////////////////////////////////////////////////
// Pinning folders to Quick access

// Runs the folder's "Pin to Quick access" verb, the same one as in its
// context menu.
bool PinToQuickAccess(PCWSTR parsing) {
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(parsing, nullptr, &pidl, 0, nullptr)) ||
        !pidl) {
        return false;
    }
    winrt::com_ptr<IShellItem> item;
    HRESULT hr = SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put()));
    ILFree(pidl);
    winrt::com_ptr<IContextMenu> menu;
    if (SUCCEEDED(hr)) {
        hr = item->BindToHandler(nullptr, BHID_SFUIObject,
                                 IID_PPV_ARGS(menu.put()));
    }
    if (FAILED(hr) || !menu)
        return false;

    HMENU popup = CreatePopupMenu();
    if (popup)
        menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL);
    CMINVOKECOMMANDINFOEX info{sizeof(info)};
    info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_FLAG_NO_UI;
    info.lpVerb = "pintohome";
    info.lpVerbW = L"pintohome";
    info.nShow = SW_SHOWNORMAL;
    hr = InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    if (popup)
        DestroyMenu(popup);
    return SUCCEEDED(hr);
}

DWORD WINAPI PinThread(LPVOID param) {
    auto* paths = static_cast<std::vector<std::wstring>*>(param);
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    for (auto const& path : *paths) {
        if (g_unloading)
            break;
        if (!PinToQuickAccess(path.c_str()))
            Wh_Log(L"Pinning %s failed", path.c_str());
    }
    if (!g_unloading)
        PostToAllOverlays(kMsgFavoritesChanged);
    if (SUCCEEDED(hr))
        CoUninitialize();
    delete paths;
    return 0;
}

// Pinning goes through the shell, which may take a moment, so it's done off
// the window's thread, and outside of the drag and drop loop.
void PinFolders(std::vector<std::wstring> paths) {
    if (paths.empty() || g_unloading)
        return;
    auto* param = new std::vector<std::wstring>(std::move(paths));
    if (!StartWorkerThread(PinThread, param)) {
        delete param;
        return;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Drag and drop onto the favorites

// {4657278A-411B-11D2-839A-00C04FD918D0}
constexpr CLSID kClsidDragDropHelper = {
    0x4657278a,
    0x411b,
    0x11d2,
    {0x83, 0x9a, 0x00, 0xc0, 0x4f, 0xd9, 0x18, 0xd0}};

bool FavoritesVertical(WindowState* s);

// The drop target of a folder, as File Explorer's navigation pane uses it:
// dropped items are moved or copied into the folder like in File Explorer
// (moved on the same drive, Shift / Ctrl to choose, right drag for a menu).
winrt::com_ptr<IDropTarget> GetFolderDropTarget(HWND hWnd,
                                                SideItem const& item) {
    PIDLIST_ABSOLUTE owned = nullptr;
    PCIDLIST_ABSOLUTE pidl = item.pidl;
    if (!pidl) {
        if (FAILED(SHParseDisplayName(item.parsing.c_str(), nullptr, &owned, 0,
                                      nullptr))) {
            return nullptr;
        }
        pidl = owned;
    }
    winrt::com_ptr<IDropTarget> target;
    winrt::com_ptr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    if (SUCCEEDED(SHBindToParent(pidl, IID_PPV_ARGS(parent.put()), &child))) {
        parent->GetUIObjectOf(hWnd, 1, &child, IID_IDropTarget, nullptr,
                              target.put_void());
    }
    if (owned)
        ILFree(owned);
    return target;
}

////////////////////////////////////////////////////////////////////////////////
// Folder icons
//
// Folders show as plain folders, like in the Finder, not with a picture of
// what's inside them (RegQueryValueExW_Hook). The icons themselves are
// Windows' own: for Mac icons, the Resource Redirect mod with a macOS icon
// theme changes all of them.

namespace FolderIcons {

// Windows forgets the icons it extracted: the folders are drawn again, as
// plain folders (or, once the mod is gone, with a picture of their contents).
void RefreshIconCache() {
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST | SHCNF_FLUSHNOWAIT,
                   nullptr, nullptr);
}

// Folders as plain folders, like in the Finder, instead of a picture of
// what's inside them (which Windows draws on its yellow folder): File
// Explorer shows the folder icon when the "Logo" value of the AllFolders\Shell
// bag is set. The value is given to File Explorer when it reads it, without
// writing it to the registry. This follows the Resource Redirect mod by m417z
// (GPL-3.0).
std::wstring KeyPath(HKEY key) {
    using NtQueryKey_t = LONG(NTAPI*)(HANDLE, int, PVOID, ULONG, PULONG);
    static NtQueryKey_t ntQueryKey = reinterpret_cast<NtQueryKey_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryKey"));
    if (!key || !ntQueryKey)
        return {};
    constexpr int kKeyNameInformation = 3;
    ULONG size = 0;
    ntQueryKey(key, kKeyNameInformation, nullptr, 0, &size);
    if (size < sizeof(ULONG) || size > 64 * 1024)
        return {};
    std::vector<BYTE> buffer(size);
    if (ntQueryKey(key, kKeyNameInformation, buffer.data(), size, &size) != 0 ||
        size < sizeof(ULONG)) {
        return {};
    }
    ULONG nameLength = *reinterpret_cast<ULONG*>(buffer.data());
    if (size < sizeof(ULONG) + nameLength)
        return {};
    return std::wstring(reinterpret_cast<PCWSTR>(buffer.data() + sizeof(ULONG)),
                        nameLength / sizeof(WCHAR));
}

bool IsAllFoldersShellKey(HKEY key) {
    constexpr std::wstring_view kSuffix =
        L"\\Local Settings\\Software\\Microsoft\\Windows\\Shell\\Bags\\AllFolders\\Shell";
    std::wstring path = KeyPath(key);
    if (path.size() < kSuffix.size() ||
        _wcsicmp(path.c_str() + path.size() - kSuffix.size(),
                 std::wstring(kSuffix).c_str()) != 0) {
        return false;
    }
    // The user's classes (\REGISTRY\USER\<SID>_Classes) or the machine's.
    std::wstring_view rest(path.c_str(), path.size() - kSuffix.size());
    return (rest.size() > 8 &&
            _wcsicmp(std::wstring(rest.substr(rest.size() - 8)).c_str(),
                     L"_Classes") == 0) ||
           _wcsicmp(std::wstring(rest).c_str(),
                    L"\\REGISTRY\\MACHINE\\SOFTWARE\\Classes") == 0;
}

using RegQueryValueExW_t = decltype(&RegQueryValueExW);
RegQueryValueExW_t RegQueryValueExW_Original;

LSTATUS WINAPI RegQueryValueExW_Hook(HKEY key,
                                     LPCWSTR valueName,
                                     LPDWORD reserved,
                                     LPDWORD type,
                                     LPBYTE data,
                                     LPDWORD dataSize) {
    DWORD bufferSize = data && dataSize ? *dataSize : 0;
    LSTATUS result = RegQueryValueExW_Original(key, valueName, reserved, type,
                                               data, dataSize);
    if ((result != ERROR_SUCCESS && result != ERROR_MORE_DATA &&
         result != ERROR_FILE_NOT_FOUND) ||
        g_unloading || !valueName || _wcsicmp(valueName, L"Logo") != 0 ||
        !IsAllFoldersShellKey(key)) {
        return result;
    }
    constexpr WCHAR kLogo[] = L"imageres.dll,-3";
    DWORD needed = sizeof(kLogo);
    if (type)
        *type = REG_SZ;
    if (!data) {
        if (dataSize)
            *dataSize = needed;
        return ERROR_SUCCESS;
    }
    if (!dataSize)
        return result;
    if (bufferSize < needed) {
        *dataSize = needed;
        return ERROR_MORE_DATA;
    }
    memcpy(data, kLogo, needed);
    *dataSize = needed;
    return ERROR_SUCCESS;
}

void Hook() {
    if (HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto regQueryValueExW = reinterpret_cast<RegQueryValueExW_t>(
                GetProcAddress(kernelBase, "RegQueryValueExW"))) {
            WindhawkUtils::SetFunctionHook(regQueryValueExW,
                                           RegQueryValueExW_Hook,
                                           &RegQueryValueExW_Original);
        }
    }
}

}  // namespace FolderIcons

////////////////////////////////////////////////////////////////////////////////
// Tags
//
// The Finder's seven color tags. Windows has no tags of its own, so a tagged
// item is a shortcut to it in a folder per color, under Tags\\<account SID>
// in the mod's storage folder (Wh_GetModStoragePath, removed by Windhawk with
// the mod, and shared by every account on the PC): a
// tag in the sidebar opens its folder, and the shortcuts work in any program. Items are tagged with the
// toolbar's Tags button, the Tags item of the classic right-click menu
// ("Show more options"), or by dropping them on a tag in the sidebar. The
// shortcut folders and the right-click item follow the "Explorer Tags" mod
// by buedgik (MIT license).

namespace Tags {

constexpr int kCount = 7;
constexpr UINT kRemoveAll = kCount;  // Menu command after the colors.
// Plus the separators and the Tags item of the right-click menu (kOpenTags).
constexpr UINT kIdRange = kCount + 5;
constexpr UINT kOpenTags = kCount + 4;

struct TagColor {
    PCWSTR name;
    UINT32 light;
    UINT32 dark;
};

const TagColor kColors[kCount] = {
    {L"Red", 0xFF3B30, 0xFF453A},    {L"Orange", 0xFF9500, 0xFF9F0A},
    {L"Yellow", 0xFFCC00, 0xFFD60A}, {L"Green", 0x28CD41, 0x32D74B},
    {L"Blue", 0x007AFF, 0x0A84FF},   {L"Purple", 0xAF52DE, 0xBF5AF2},
    {L"Gray", 0x8E8E93, 0x98989D},
};

D2D1_COLOR_F Color(int i) {
    return ColorF(g_darkMode ? kColors[i].dark : kColors[i].light);
}

COLORREF Rgb(int i) {
    UINT32 c = g_darkMode ? kColors[i].dark : kColors[i].light;
    return RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
}

PCWSTR Name(int i) {
    return Tr(kColors[i].name);
}

// The security identifier of the account File Explorer runs as.
std::wstring UserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return {};
    std::wstring result;
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (size) {
        std::vector<BYTE> buffer(size);
        if (GetTokenInformation(token, TokenUser, buffer.data(), size, &size)) {
            PWSTR text = nullptr;
            auto user = reinterpret_cast<TOKEN_USER*>(buffer.data());
            if (ConvertSidToStringSidW(user->User.Sid, &text)) {
                result = text;
                LocalFree(text);
            }
        }
    }
    CloseHandle(token);
    return result;
}

// The account's own tag folder, which only the account (and SYSTEM and
// administrators) can open: the storage folder is shared by every account on
// the PC and writable by all of them, and the tag folders hold the list of the
// account's tagged files and the shortcuts File Explorer reads. Made protected
// from the start. One that's there already is used only if it's a real folder
// that belongs to the account or to administrators, not one another account
// left there; its access list is set again if it isn't the expected one.
bool SecureFolder(std::wstring const& path, std::wstring const& sid) {
    std::wstring sddl = L"O:" + sid + L"D:P(A;OICI;FA;;;" + sid +
                        L")(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)";
    PSECURITY_DESCRIPTOR wanted = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(
            sddl.c_str(), SDDL_REVISION_1, &wanted, nullptr)) {
        return false;
    }
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), wanted, FALSE};
    CreateDirectoryW(path.c_str(), &attributes);

    bool ok = false;
    // The folder itself, not what a link in its place points to.
    HANDLE folder = CreateFileW(
        path.c_str(), FILE_READ_ATTRIBUTES | READ_CONTROL | WRITE_DAC,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (folder != INVALID_HANDLE_VALUE) {
        BY_HANDLE_FILE_INFORMATION info{};
        PSECURITY_DESCRIPTOR current = nullptr;
        PSID owner = nullptr;
        PACL dacl = nullptr;
        BOOL ownerDefaulted = FALSE;
        PSID account = nullptr;
        GetSecurityDescriptorOwner(wanted, &account, &ownerDefaulted);
        if (GetFileInformationByHandle(folder, &info) &&
            (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
            GetSecurityInfo(folder, SE_FILE_OBJECT,
                            OWNER_SECURITY_INFORMATION |
                                DACL_SECURITY_INFORMATION,
                            &owner, nullptr, &dacl, nullptr,
                            &current) == ERROR_SUCCESS) {
            // The account, or who can open the folder anyway.
            auto trusted = [account](PSID who) {
                return who && account &&
                       (EqualSid(who, account) ||
                        IsWellKnownSid(who, WinBuiltinAdministratorsSid) ||
                        IsWellKnownSid(who, WinLocalSystemSid));
            };
            if (trusted(owner)) {
                SECURITY_DESCRIPTOR_CONTROL control = 0;
                DWORD revision = 0;
                bool expected =
                    dacl &&
                    GetSecurityDescriptorControl(current, &control,
                                                 &revision) &&
                    (control & SE_DACL_PROTECTED);
                bool hasAccount = false;
                for (DWORD i = 0; expected && i < dacl->AceCount; i++) {
                    ACCESS_ALLOWED_ACE* ace = nullptr;
                    expected = GetAce(dacl, i, (LPVOID*)&ace) &&
                               ace->Header.AceType ==
                                   ACCESS_ALLOWED_ACE_TYPE &&
                               trusted(&ace->SidStart);
                    if (expected && EqualSid(&ace->SidStart, account))
                        hasAccount = true;
                }
                ok = expected && hasAccount;
                PACL wantedDacl = nullptr;
                BOOL present = FALSE, defaulted = FALSE;
                if (!ok &&
                    GetSecurityDescriptorDacl(wanted, &present, &wantedDacl,
                                              &defaulted) &&
                    present) {
                    // Reaches what is already inside.
                    ok = SetSecurityInfo(
                             folder, SE_FILE_OBJECT,
                             DACL_SECURITY_INFORMATION |
                                 PROTECTED_DACL_SECURITY_INFORMATION,
                             nullptr, nullptr, wantedDacl,
                             nullptr) == ERROR_SUCCESS;
                }
            }
        }
        if (current)
            LocalFree(current);
        CloseHandle(folder);
    }
    if (!ok) {
        Wh_Log(L"The tags folder isn't the account's own (or can't be "
               L"protected): no tags");
    }
    LocalFree(wanted);
    return ok;
}

// In the mod's own storage folder, so Windhawk removes the tags with the mod.
// That folder is shared by every account on the PC, so each account has its own
// subfolder, named after its security identifier. Empty when it can't be used
// (SecureFolder).
std::wstring const& Root() {
    static const std::wstring root = [] {
        WCHAR storage[MAX_PATH];
        size_t length = Wh_GetModStoragePath(storage, ARRAYSIZE(storage));
        std::wstring sid = UserSid();
        if (!length || sid.empty())
            return std::wstring();
        // Windhawk may not have made the storage folder yet.
        std::wstring tags = std::wstring(storage, length);
        CreateDirectoryW(tags.c_str(), nullptr);
        tags += L"\\Tags";
        CreateDirectoryW(tags.c_str(), nullptr);
        std::wstring own = tags + L"\\" + sid;
        return SecureFolder(own, sid) ? own : std::wstring();
    }();
    return root;
}

bool Available() {
    return !Root().empty();
}

// The folders keep the English names whatever the display language, so a
// tag isn't lost when the language changes.
std::wstring Folder(int i) {
    if (Root().empty() || i < 0 || i >= kCount)
        return {};
    return Root() + L"\\" + kColors[i].name;
}

// Which tag's folder a path is; -1 for any other.
int FolderTag(std::wstring const& path) {
    if (path.empty() || !g_tagsEnabled)
        return -1;
    for (int i = 0; i < kCount; i++) {
        if (_wcsicmp(path.c_str(), Folder(i).c_str()) == 0)
            return i;
    }
    return -1;
}

// The folder's name as File Explorer shows it (its title, the address bar,
// the path at the bottom) in the display language, as Windows does for
// Documents: LocalizedResourceName in the folder's desktop.ini, which File
// Explorer reads in a system folder (not a read-only one, which can't simply be
// deleted with the mod). Written again only when it changed (the display
// language did).
void LocalizeFolder(int i) {
    std::wstring folder = Folder(i);
    DWORD attributes = folder.empty() ? INVALID_FILE_ATTRIBUTES
                                      : GetFileAttributesW(folder.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        !(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return;
    }
    DWORD wantedAttributes =
        (attributes & ~FILE_ATTRIBUTE_READONLY) | FILE_ATTRIBUTE_SYSTEM;
    if (attributes != wantedAttributes)
        SetFileAttributesW(folder.c_str(), wantedAttributes);
    std::wstring ini = folder + L"\\desktop.ini";
    std::wstring wanted = L"\uFEFF[.ShellClassInfo]\r\nLocalizedResourceName=";
    wanted += Tr(kColors[i].name);
    wanted += L"\r\n";
    HANDLE file = CreateFileW(ini.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, 0, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        std::wstring current(wanted.size() + 1, L'\0');
        DWORD read = 0;
        BOOL ok = ReadFile(file, current.data(),
                           (DWORD)(current.size() * sizeof(WCHAR)), &read,
                           nullptr);
        CloseHandle(file);
        if (ok && read == wanted.size() * sizeof(WCHAR) &&
            memcmp(current.data(), wanted.data(), read) == 0) {
            return;
        }
        SetFileAttributesW(ini.c_str(), FILE_ATTRIBUTE_NORMAL);
    }
    std::unique_lock<std::mutex> write(g_fileWriteMutex);
    if (g_unloading)
        return;
    file = CreateFileW(ini.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return;
    DWORD written = 0;
    WriteFile(file, wanted.data(), (DWORD)(wanted.size() * sizeof(WCHAR)),
              &written, nullptr);
    CloseHandle(file);
    SetFileAttributesW(ini.c_str(),
                       FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    write.unlock();
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                   folder.c_str(), nullptr);
}

bool EnsureFolder(int i) {
    std::wstring folder = Folder(i);
    if (folder.empty())
        return false;
    // Made again, protected, if it was deleted meanwhile.
    if (!SecureFolder(Root(), UserSid()))
        return false;
    CreateDirectoryW(folder.c_str(), nullptr);
    DWORD attributes = GetFileAttributesW(folder.c_str());
    bool ok = attributes != INVALID_FILE_ATTRIBUTES &&
              (attributes & FILE_ATTRIBUTE_DIRECTORY);
    if (ok)
        LocalizeFolder(i);
    return ok;
}

// Paths compared without case and without a final backslash.
std::wstring Key(std::wstring path) {
    while (path.size() > 3 && path.back() == L'\\')
        path.pop_back();
    // Upper case by the invariant table, as the file system compares names:
    // the display language's rules (Turkish i and I) don't apply to paths.
    if (!path.empty()) {
        LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_UPPERCASE, path.data(),
                      (int)path.size(), path.data(), (int)path.size(), nullptr,
                      nullptr, 0);
    }
    return path;
}

bool ReadTarget(std::wstring const& lnk, std::wstring& target) {
    winrt::com_ptr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put())))) {
        return false;
    }
    auto file = link.try_as<IPersistFile>();
    std::vector<WCHAR> buffer(32768);
    if (!file || FAILED(file->Load(lnk.c_str(), STGM_READ)) ||
        FAILED(link->GetPath(buffer.data(), (int)buffer.size(), nullptr,
                             SLGP_RAWPATH)) ||
        !buffer[0]) {
        return false;
    }
    target = buffer.data();
    return true;
}

bool WriteShortcut(std::wstring const& lnk, std::wstring const& target) {
    winrt::com_ptr<IShellLinkW> link;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(link.put()))) ||
        FAILED(link->SetPath(target.c_str()))) {
        return false;
    }
    auto file = link.try_as<IPersistFile>();
    std::lock_guard<std::mutex> write(g_fileWriteMutex);
    return !g_unloading && file && SUCCEEDED(file->Save(lnk.c_str(), TRUE));
}

// The shortcuts of each tag, read again when its folder changes.
struct Link {
    std::wstring lnk;
    std::wstring key;  // Of the target.
};

// Two locks, so that a window's thread never waits on a file:
// - g_ioMutex is held by the background work (reading the tag folders,
//   tagging, untagging) for as long as it reads or writes shortcuts, one
//   piece of work at a time. A window's thread never takes it.
// - g_mutex guards what was read (g_stamps, g_read, g_links) and is only
//   held to read or change it, never while a file is read or written.
std::mutex g_ioMutex;
std::mutex g_mutex;
FILETIME g_stamps[kCount];
bool g_read[kCount];
std::vector<Link> g_links[kCount];

FILETIME FolderStamp(int i) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    std::wstring folder = Folder(i);
    if (folder.empty() ||
        !GetFileAttributesExW(folder.c_str(), GetFileExInfoStandard, &data)) {
        return {};
    }
    return data.ftLastWriteTime;
}

// Reads again the tag folders that changed since they were read. On a worker
// thread, with g_ioMutex held (it opens every shortcut of a changed folder).
void Refresh() {
    for (int i = 0; i < kCount; i++) {
        FILETIME stamp = FolderStamp(i);
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            if (g_read[i] && CompareFileTime(&stamp, &g_stamps[i]) == 0)
                continue;
        }
        std::vector<Link> links;
        std::wstring folder = Folder(i);
        if (!folder.empty() && (stamp.dwLowDateTime || stamp.dwHighDateTime)) {
            WIN32_FIND_DATAW data;
            HANDLE find = FindFirstFileExW((folder + L"\\*.lnk").c_str(),
                                           FindExInfoBasic, &data,
                                           FindExSearchNameMatch, nullptr, 0);
            if (find != INVALID_HANDLE_VALUE) {
                do {
                    if (g_unloading)
                        break;
                    if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
                        continue;
                    std::wstring lnk = folder + L"\\" + data.cFileName;
                    std::wstring target;
                    if (ReadTarget(lnk, target))
                        links.push_back({lnk, Key(target)});
                } while (FindNextFileW(find, &data) && links.size() < 100000);
                FindClose(find);
            }
        }
        // Stopped part way: not kept as the folder's contents.
        if (g_unloading)
            return;
        std::lock_guard<std::mutex> lock(g_mutex);
        g_read[i] = true;
        g_stamps[i] = stamp;
        g_links[i] = std::move(links);
    }
}

// Asked for before each Tags menu: a tag folder changed outside the mod (a
// shortcut deleted by hand) is read again in the background, for the next
// menu. At most one such read waits at a time.
std::atomic<bool> g_refreshQueued;

DWORD WINAPI RefreshThread(LPVOID) {
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        // Behind tagging in progress, if any. Menus shown meanwhile don't
        // start more threads: this one is still the one asked for.
        std::lock_guard<std::mutex> io(g_ioMutex);
        // A change from now on asks for another read.
        g_refreshQueued = false;
        // The folders' names in the display language, once per load.
        static bool localized = false;
        if (!localized && !g_unloading) {
            localized = true;
            for (int i = 0; i < kCount; i++)
                LocalizeFolder(i);
        }
        if (!g_unloading)
            Refresh();
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

void RequestRefresh() {
    if (g_unloading || g_refreshQueued.exchange(true))
        return;
    if (!StartWorkerThread(RefreshThread, nullptr))
        g_refreshQueued = false;
}

// A shortcut in a tag folder stands for its item.
std::wstring Resolve(std::wstring const& path) {
    std::wstring const& root = Root();
    if (root.empty() || path.size() <= root.size() + 1 ||
        _wcsnicmp(path.c_str(), root.c_str(), root.size()) != 0 ||
        path[root.size()] != L'\\' ||
        _wcsicmp(PathFindExtensionW(path.c_str()), L".lnk") != 0) {
        return path;
    }
    std::wstring target;
    return ReadTarget(path, target) ? target : path;
}

struct Counts {
    size_t perTag[kCount]{};
    bool any = false;
};

// How many of the items have each tag, from the tag folders as last read: it
// runs on the window's thread before a menu shows, so it reads no file and
// never waits for tagging in progress (whose shortcuts are counted as they
// are made). A tag folder that changed otherwise is read again for the next
// menu.
Counts Count(std::vector<std::wstring> const& paths) {
    Counts counts;
    std::unordered_set<std::wstring> keys;
    for (auto const& path : paths)
        keys.insert(Key(path));
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (int i = 0; i < kCount; i++) {
            std::unordered_set<std::wstring> found;
            for (auto const& link : g_links[i]) {
                if (keys.count(link.key))
                    found.insert(link.key);
            }
            counts.perTag[i] = found.size();
            if (!found.empty())
                counts.any = true;
        }
    }
    RequestRefresh();
    return counts;
}

// The shortcut's name: the item's own name, with " (2)" and so on when
// another item has the same name.
std::wstring FreeLinkName(std::wstring const& folder, std::wstring const& path) {
    std::wstring name = PathFindFileNameW(path.c_str());
    while (!name.empty() && name.back() == L'\\')
        name.pop_back();
    if (name.empty() || name.size() > 200)
        name = name.empty() ? L"Item" : name.substr(0, 200);
    for (auto& c : name) {
        if (wcschr(L"\\/:*?\"<>|", c) || c < 32)
            c = L'_';
    }
    std::wstring lnk = folder + L"\\" + name + L".lnk";
    for (int n = 2; GetFileAttributesW(lnk.c_str()) != INVALID_FILE_ATTRIBUTES &&
                    n < 10000;
         n++) {
        lnk = folder + L"\\" + name + L" (" + std::to_wstring(n) + L").lnk";
    }
    return lnk;
}

// On a worker thread (JobThread). Each shortcut made is counted right away;
// stops early when the mod unloads.
void AddNow(int tag, std::vector<std::wstring> const& paths) {
    if (tag < 0 || tag >= kCount || !EnsureFolder(tag))
        return;
    std::wstring folder = Folder(tag);
    std::lock_guard<std::mutex> io(g_ioMutex);
    Refresh();
    std::unordered_set<std::wstring> have;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto const& link : g_links[tag])
            have.insert(link.key);
    }
    bool added = false;
    for (auto const& path : paths) {
        if (g_unloading)
            break;
        std::wstring key = Key(path);
        if (path.empty() || !have.insert(key).second)
            continue;
        std::wstring lnk = FreeLinkName(folder, path);
        if (WriteShortcut(lnk, path)) {
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                g_links[tag].push_back({lnk, key});
            }
            added = true;
            SHChangeNotify(SHCNE_CREATE, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                           lnk.c_str(), nullptr);
        }
    }
    if (added) {
        FILETIME stamp = FolderStamp(tag);
        std::lock_guard<std::mutex> lock(g_mutex);
        g_stamps[tag] = stamp;
    }
}

// tag -1: every tag. On a worker thread (JobThread), like AddNow.
void RemoveNow(int tag, std::vector<std::wstring> const& paths) {
    std::unordered_set<std::wstring> keys;
    for (auto const& path : paths)
        keys.insert(Key(path));
    std::lock_guard<std::mutex> io(g_ioMutex);
    Refresh();
    for (int i = 0; i < kCount; i++) {
        if (tag >= 0 && i != tag)
            continue;
        // A copy: the shortcuts are deleted without g_mutex held.
        std::vector<Link> links;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            links = g_links[i];
        }
        std::unordered_set<std::wstring> removed;
        for (auto const& link : links) {
            if (g_unloading)
                break;
            if (keys.count(link.key) && DeleteFileW(link.lnk.c_str())) {
                SHChangeNotify(SHCNE_DELETE, SHCNF_PATHW | SHCNF_FLUSHNOWAIT,
                               link.lnk.c_str(), nullptr);
                removed.insert(link.lnk);
            }
        }
        if (!removed.empty()) {
            FILETIME stamp = FolderStamp(i);
            std::lock_guard<std::mutex> lock(g_mutex);
            std::erase_if(g_links[i], [&](Link const& link) {
                return removed.count(link.lnk) != 0;
            });
            g_stamps[i] = stamp;
        }
        if (g_unloading)
            break;
    }
}

// Tagging runs on a worker thread, so a big selection doesn't hold the
// window.
struct Job {
    int tag;
    bool add;
    std::vector<std::wstring> paths;
};

DWORD WINAPI JobThread(LPVOID param) {
    std::unique_ptr<Job> job(static_cast<Job*>(param));
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (!g_unloading) {
        if (job->add)
            AddNow(job->tag, job->paths);
        else
            RemoveNow(job->tag, job->paths);
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    return 0;
}

void Queue(int tag, bool add, std::vector<std::wstring> paths) {
    if (paths.empty() || g_unloading)
        return;
    auto* job = new Job{tag, add, std::move(paths)};
    if (!StartWorkerThread(JobThread, job))
        delete job;
}

// The file system items of a selection or a drop, shortcuts in the tag
// folders standing for their items, each once.
std::vector<std::wstring> ItemPaths(IShellItemArray* items) {
    std::vector<std::wstring> paths;
    std::unordered_set<std::wstring> seen;
    DWORD count = 0;
    if (!items || FAILED(items->GetCount(&count)))
        return paths;
    for (DWORD i = 0; i < count && i < 100000; i++) {
        winrt::com_ptr<IShellItem> item;
        PWSTR path = nullptr;
        if (FAILED(items->GetItemAt(i, item.put())) ||
            FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) || !path) {
            continue;
        }
        std::wstring resolved = Resolve(path);
        CoTaskMemFree(path);
        if (seen.insert(Key(resolved)).second)
            paths.push_back(std::move(resolved));
    }
    return paths;
}

// The selection of the window's current folder; with `defView`, only if
// that's the view the selection is read from (a menu could be another's).
std::vector<std::wstring> SelectedPaths(WindowState* s, HWND defView = nullptr) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return {};
    if (defView) {
        HWND viewWnd = nullptr;
        if (FAILED(view->GetWindow(&viewWnd)) || viewWnd != defView)
            return {};
    }
    auto folderView = view.try_as<IFolderView2>();
    winrt::com_ptr<IShellItemArray> items;
    if (!folderView ||
        FAILED(folderView->GetSelection(FALSE, items.put())) || !items) {
        return {};
    }
    return ItemPaths(items.get());
}

// More selected items than this and the Tags menus show without check marks
// (a color adds its tag, Remove All Tags stays available): reading every
// item's path and counting its tags before the menu would hold it, as after
// Ctrl+A in a big folder and a right-click to copy. The paths are then read
// only if a tag command is chosen.
constexpr int kCountLimit = 500;

// How many items are selected in the window's current folder; with
// `defView`, only if that's the view (as SelectedPaths). -1 when unknown.
int SelectionCount(WindowState* s, HWND defView = nullptr) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return -1;
    if (defView) {
        HWND viewWnd = nullptr;
        if (FAILED(view->GetWindow(&viewWnd)) || viewWnd != defView)
            return -1;
    }
    auto folderView = view.try_as<IFolderView>();
    int count = 0;
    if (!folderView || FAILED(folderView->ItemCount(SVGIO_SELECTION, &count)))
        return -1;
    return count;
}

void Open(WindowState* s, int tag, bool newWindow) {
    if (!EnsureFolder(tag))
        return;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(Folder(tag).c_str(), nullptr, &pidl, 0,
                                     nullptr)) &&
        pidl) {
        Navigate(s, pidl, newWindow);
        ILFree(pidl);
    }
}

// A round dot for the menu, premultiplied. With `checked`, a bigger one with a
// check mark in it, like the Finder's: Windows draws none of its own for an
// item with a picture.
HBITMAP DotBitmap(int tag, int size, bool checked) {
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits)
        return bitmap;
    COLORREF color = Rgb(tag);
    auto* px = static_cast<BYTE*>(bits);
    double center = size / 2.0;
    double radius = size * (checked ? 0.44 : 0.32);
    // The check mark's two strokes, from the center. Dark on yellow, white on
    // the other colors.
    const double mark[3][2] = {{-0.20 * size, 0.01 * size},
                               {-0.05 * size, 0.16 * size},
                               {0.21 * size, -0.15 * size}};
    double stroke = std::max(size * 0.06, 0.8);
    double ink = tag == 2 ? 0x30 : 0xFF;
    auto distance = [&mark](double x, double y, int i) {
        double ax = mark[i][0], ay = mark[i][1];
        double bx = mark[i + 1][0] - ax, by = mark[i + 1][1] - ay;
        double t = std::clamp(((x - ax) * bx + (y - ay) * by) /
                                  (bx * bx + by * by),
                              0.0, 1.0);
        return std::hypot(x - ax - t * bx, y - ay - t * by);
    };
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            double dx = x + 0.5 - center, dy = y + 0.5 - center;
            double a = std::clamp(radius + 0.5 - std::sqrt(dx * dx + dy * dy),
                                  0.0, 1.0);
            double m = checked ? std::clamp(stroke + 0.5 -
                                                std::min(distance(dx, dy, 0),
                                                         distance(dx, dy, 1)),
                                            0.0, 1.0)
                               : 0.0;
            BYTE* p = px + (y * size + x) * 4;
            p[0] = (BYTE)((GetBValue(color) * (1 - m) + ink * m) * a);
            p[1] = (BYTE)((GetGValue(color) * (1 - m) + ink * m) * a);
            p[2] = (BYTE)((GetRValue(color) * (1 - m) + ink * m) * a);
            p[3] = (BYTE)(255 * a);
        }
    }
    return bitmap;
}

std::wstring MenuText(PCWSTR text) {
    std::wstring result;
    for (; *text; text++) {
        result += *text;
        if (*text == L'&')
            result += L'&';
    }
    return result;
}

// The seven colors (checked when every item has the tag) and Remove All
// Tags, with commands base + 0..7.
void FillMenu(HMENU menu,
              UINT base,
              Counts const& counts,
              size_t items,
              int dpi,
              std::vector<HBITMAP>& bitmaps) {
    int size = GetSystemMetricsForDpi(SM_CXSMICON, dpi ? dpi : 96);
    for (int i = 0; i < kCount; i++) {
        std::wstring text = MenuText(Name(i));
        MENUITEMINFOW mii{sizeof(mii)};
        mii.fMask = MIIM_ID | MIIM_STRING | MIIM_STATE | MIIM_BITMAP;
        mii.wID = base + i;
        mii.dwTypeData = text.data();
        bool checked = items && counts.perTag[i] == items;
        mii.fState = checked ? MFS_CHECKED : 0;
        mii.hbmpItem = DotBitmap(i, size, checked);
        if (mii.hbmpItem)
            bitmaps.push_back(mii.hbmpItem);
        InsertMenuItemW(menu, i, TRUE, &mii);
    }
    AppendMenuW(menu, MF_SEPARATOR, base + kCount + 1, nullptr);
    AppendMenuW(menu, MF_STRING | (counts.any ? 0 : MF_GRAYED),
                base + kRemoveAll, Tr(L"Remove All Tags"));
}

// A color adds the tag to every item, or takes it off when all have it.
void RunCommand(UINT index,
                Counts const& counts,
                std::vector<std::wstring> paths) {
    if (index == kRemoveAll) {
        Queue(-1, false, std::move(paths));
    } else if (index < (UINT)kCount) {
        bool all = counts.perTag[index] == paths.size();
        Queue((int)index, !all, std::move(paths));
    }
}

// The toolbar's Tags button.
void ShowButtonMenu(WindowState* s, POINT pt) {
    int selected = SelectionCount(s);
    if (selected == 0) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    // Unknown (-1) is read as before, like a small selection.
    bool counted = selected <= kCountLimit;
    std::vector<std::wstring> paths;
    Counts counts;
    if (counted) {
        paths = SelectedPaths(s);
        if (paths.empty()) {
            MessageBeep(MB_ICONWARNING);
            return;
        }
        counts = Count(paths);
    } else {
        counts.any = true;
    }
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    std::vector<HBITMAP> bitmaps;
    FillMenu(popup, 1, counts, paths.size(), GetDpiForWindow(s->hWnd),
             bitmaps);
    HWND hWnd = s->hWnd;
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    for (HBITMAP bitmap : bitmaps)
        DeleteObject(bitmap);
    if (!command)
        return;
    if (!counted) {
        // The window may have closed during the menu.
        s = FindWindowState(hWnd);
        if (!s)
            return;
        paths = SelectedPaths(s);
    }
    if (!paths.empty())
        RunCommand(command - 1, counts, std::move(paths));
}

// Files dropped on a tag in the sidebar.
void TagDropped(int tag, IDataObject* data) {
    winrt::com_ptr<IShellItemArray> items;
    if (data && SUCCEEDED(SHCreateShellItemArrayFromDataObject(
                    data, IID_PPV_ARGS(items.put())))) {
        Queue(tag, true, ItemPaths(items.get()));
    }
}

////////////////////////////////////////////////////////////////////////////////
// The Tags item of File Explorer's classic right-click menu

bool HasClass(HWND hWnd, PCWSTR name) {
    WCHAR className[64];
    return hWnd && GetClassNameW(hWnd, className, ARRAYSIZE(className)) &&
           wcscmp(className, name) == 0;
}

HWND DefViewFor(HWND owner) {
    if (HasClass(owner, L"SHELLDLL_DefView"))
        return owner;
    HWND parent = owner ? GetParent(owner) : nullptr;
    if (HasClass(owner, L"DirectUIHWND") &&
        HasClass(parent, L"SHELLDLL_DefView")) {
        return parent;
    }
    return nullptr;
}

// Only the menu of the selected items: the right-drag menu ("Copy here")
// has an item with command 0 (Cancel), and menus without a default item
// aren't an item's menu (it has Open in bold).
bool LooksLikeItemMenu(HMENU menu) {
    if (GetMenuDefaultItem(menu, FALSE, GMDI_USEDISABLED) == (UINT)-1)
        return false;
    int count = GetMenuItemCount(menu);
    for (int i = 0; i < count; i++) {
        MENUITEMINFOW mii{sizeof(mii)};
        mii.fMask = MIIM_ID | MIIM_FTYPE | MIIM_SUBMENU;
        if (GetMenuItemInfoW(menu, i, TRUE, &mii) &&
            !(mii.fType & MFT_SEPARATOR) && !mii.hSubMenu && mii.wID == 0) {
            return false;
        }
    }
    return true;
}

void CollectIds(HMENU menu, std::vector<UINT>& ids, int depth) {
    if (depth >= 8)
        return;
    int count = GetMenuItemCount(menu);
    for (int i = 0; i < count; i++) {
        MENUITEMINFOW mii{sizeof(mii)};
        mii.fMask = MIIM_ID | MIIM_SUBMENU;
        if (GetMenuItemInfoW(menu, i, TRUE, &mii)) {
            ids.push_back(mii.wID);
            if (mii.hSubMenu)
                CollectIds(mii.hSubMenu, ids, depth + 1);
        }
    }
}

// A block of commands the menu doesn't use.
UINT FreeIdBase(HMENU menu) {
    std::vector<UINT> ids;
    CollectIds(menu, ids, 0);
    for (UINT base = 0xE700; base + kIdRange <= 0xFF00; base += kIdRange) {
        bool used = std::any_of(ids.begin(), ids.end(), [&](UINT id) {
            return id >= base && id < base + kIdRange;
        });
        if (!used)
            return base;
    }
    return 0;
}

// Marks the mod's own items in File Explorer's menu (their item data).
constexpr ULONG_PTR kMenuMarker = 0x54414753;  // "TAGS"

void InsertSeparator(HMENU menu, int pos, UINT id) {
    MENUITEMINFOW mii{sizeof(mii)};
    mii.fMask = MIIM_ID | MIIM_FTYPE | MIIM_DATA;
    mii.dwItemData = kMenuMarker;
    mii.fType = MFT_SEPARATOR;
    mii.wID = id;
    InsertMenuItemW(menu, pos, TRUE, &mii);
}

using TrackPopupMenuEx_t = decltype(&TrackPopupMenuEx);
TrackPopupMenuEx_t TrackPopupMenuEx_Original;
using TrackPopupMenu_t = decltype(&TrackPopupMenu);
TrackPopupMenu_t TrackPopupMenu_Original;

// Each call is a modal loop with the hook on the stack (ModalCalls), owned
// by the window that owns the menu; and the depth, since TrackPopupMenu can
// call TrackPopupMenuEx.
thread_local int t_depth;

struct CallScope {
    explicit CallScope(HWND owner)
        : modal(ModalCalls::Kind::Menu, owner) {
        t_depth++;
    }
    ~CallScope() { t_depth--; }
    ModalCalls::Scope modal;
};

// The Tags menu, on its own once File Explorer's menu has closed. With the
// selection's paths and counts, its check marks; for a selection too big to
// count (kCountLimit), none, and the paths are read once a command was
// chosen.
void ShowTagsMenu(WindowState* s,
                  HWND defView,
                  Counts counts,
                  std::vector<std::wstring> paths) {
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    bool counted = !paths.empty();
    if (!counted)
        counts.any = true;
    std::vector<HBITMAP> bitmaps;
    constexpr UINT kBase = 1;
    FillMenu(popup, kBase, counts, paths.size(), GetDpiForWindow(defView),
             bitmaps);
    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(s->hWnd);
    UINT id = (UINT)TrackPopupMenuEx(
        popup, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, pt.x, pt.y,
        s->overlay, nullptr);
    DestroyMenu(popup);
    for (HBITMAP bitmap : bitmaps)
        DeleteObject(bitmap);
    if (id < kBase || id >= kBase + kIdRange || g_unloading)
        return;
    if (!counted) {
        WindowState* now = IsWindow(defView)
                               ? FindWindowState(GetAncestor(defView, GA_ROOT))
                               : nullptr;
        if (!now)
            return;
        paths = SelectedPaths(now, defView);
    }
    if (!paths.empty())
        RunCommand(id - kBase, counts, std::move(paths));
}

template <typename Original>
BOOL TrackWithTags(HMENU menu, UINT flags, HWND owner, Original original) {
    // Without TPM_RETURNCMD the command would go to the view, which doesn't
    // know it.
    if (t_depth != 1 || g_unloading || !g_tagsEnabled || !menu ||
        !(flags & TPM_RETURNCMD)) {
        return original();
    }
    HWND defView = DefViewFor(owner);
    WindowState* s =
        defView ? FindWindowState(GetAncestor(defView, GA_ROOT)) : nullptr;
    if (!s || !LooksLikeItemMenu(menu))
        return original();
    // A big selection isn't read before the menu (kCountLimit): every
    // right-click on it, even to copy, would wait for it.
    int selected = SelectionCount(s, defView);
    if (selected == 0)
        return original();
    bool counted = selected <= kCountLimit;
    std::vector<std::wstring> paths;
    Counts counts;
    if (counted) {
        paths = SelectedPaths(s, defView);
        if (paths.empty())
            return original();
        counts = Count(paths);
    } else {
        counts.any = true;
    }
    UINT base = FreeIdBase(menu);
    if (!base)
        return original();
    // Tags is a plain item, and its menu is the mod's own, shown once File
    // Explorer's has closed (ShowTagsMenu). As a submenu of File Explorer's
    // menu, the view and the shell extensions (WinRAR's, OneDrive's...) get
    // its messages: one drew it as a wide white band and File Explorer
    // crashed, or hung with hundreds of items selected.
    // Before the last item (Properties), between separators.
    int count = GetMenuItemCount(menu);
    int pos = count >= 2 ? count - 1 : std::max(count, 0);
    MENUITEMINFOW prev{sizeof(prev)};
    prev.fMask = MIIM_FTYPE;
    bool prevSeparator = pos > 0 &&
                         GetMenuItemInfoW(menu, pos - 1, TRUE, &prev) &&
                         (prev.fType & MFT_SEPARATOR);
    if (pos > 0 && !prevSeparator)
        InsertSeparator(menu, pos++, base + kCount + 2);
    std::wstring label = MenuText(Tr(L"Tags")) + L"\u2026";
    MENUITEMINFOW mii{sizeof(mii)};
    mii.fMask = MIIM_ID | MIIM_STRING | MIIM_DATA;
    mii.wID = base + kOpenTags;
    mii.dwItemData = kMenuMarker;
    mii.dwTypeData = label.data();
    bool inserted = InsertMenuItemW(menu, pos, TRUE, &mii);
    if (inserted && pos + 1 < GetMenuItemCount(menu))
        InsertSeparator(menu, pos + 1, base + kCount + 3);

    BOOL result = original();

    // The Tags item was chosen, unless a shell submenu that filled in its
    // items later (Send to, Open with) has the same command: it's theirs then.
    bool openTags = inserted && (UINT)result == base + kOpenTags;
    if (IsMenu(menu)) {
        if (openTags) {
            std::vector<UINT> ids;
            CollectIds(menu, ids, 0);
            openTags = std::count(ids.begin(), ids.end(),
                                  base + kOpenTags) == 1;
        }
        // The mod's items don't stay in File Explorer's menu.
        for (int i = GetMenuItemCount(menu) - 1; i >= 0; i--) {
            MENUITEMINFOW item{sizeof(item)};
            item.fMask = MIIM_ID | MIIM_DATA;
            if (GetMenuItemInfoW(menu, i, TRUE, &item) &&
                item.dwItemData == kMenuMarker && item.wID >= base &&
                item.wID < base + kIdRange) {
                DeleteMenu(menu, i, MF_BYPOSITION);
            }
        }
    }
    if (openTags) {
        WindowState* now = IsWindow(defView)
                               ? FindWindowState(GetAncestor(defView, GA_ROOT))
                               : nullptr;
        if (now && now->overlay)
            ShowTagsMenu(now, defView, counts, std::move(paths));
        return 0;
    }
    return result;
}

BOOL WINAPI TrackPopupMenuEx_Hook(HMENU menu,
                                  UINT flags,
                                  int x,
                                  int y,
                                  HWND hWnd,
                                  LPTPMPARAMS params) {
    CallScope scope(hWnd);
    return TrackWithTags(menu, flags, hWnd, [&]() {
        return TrackPopupMenuEx_Original(menu, flags, x, y, hWnd, params);
    });
}

BOOL WINAPI TrackPopupMenu_Hook(HMENU menu,
                                UINT flags,
                                int x,
                                int y,
                                int reserved,
                                HWND hWnd,
                                const RECT* rect) {
    CallScope scope(hWnd);
    return TrackWithTags(menu, flags, hWnd, [&]() {
        return TrackPopupMenu_Original(menu, flags, x, y, reserved, hWnd,
                                       rect);
    });
}

void Hook() {
    WindhawkUtils::SetFunctionHook(TrackPopupMenuEx, TrackPopupMenuEx_Hook,
                                   &TrackPopupMenuEx_Original);
    WindhawkUtils::SetFunctionHook(TrackPopupMenu, TrackPopupMenu_Hook,
                                   &TrackPopupMenu_Original);
}

}  // namespace Tags

bool IsCurrent(WindowState* s, std::wstring const& parsing);

struct SidebarDropTarget final : public IDropTarget {
    LONG refCount = 1;
    WindowState* s;
    winrt::com_ptr<IDropTargetHelper> helper;
    bool hasFiles = false;
    // Folders of the dragged items that can be added to the favorites.
    std::vector<std::wstring> folders;
    // The dragged data and the effects its source allows.
    winrt::com_ptr<IDataObject> data;
    DWORD allowed = DROPEFFECT_NONE;
    // The favorite the items are over, and its folder's drop target.
    int folderIndex = -1;
    winrt::com_ptr<IDropTarget> folderTarget;
    // Spring-loading: the favorite held over, since when, and whether it
    // was already opened.
    int springIndex = -1;
    ULONGLONG springStart = 0;
    bool sprung = false;

    enum Zone { kNone, kFavorites, kFavoriteFolder, kTag };

    explicit SidebarDropTarget(WindowState* state) : s(state) {
        CoCreateInstance(kClsidDragDropHelper, nullptr, CLSCTX_INPROC_SERVER,
                         IID_PPV_ARGS(helper.put()));
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppv) override {
        if (riid == IID_IUnknown || riid == IID_IDropTarget) {
            *ppv = static_cast<IDropTarget*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&refCount);
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG count = InterlockedDecrement(&refCount);
        if (count == 0)
            delete this;
        return count;
    }

    static bool InRect(D2D1_RECT_F const& r, float x, float y) {
        return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
    }

    // The favorite under the pointer which the items would be dropped into.
    // When there are folders to pin, the edges of the tiles (the gaps between
    // them) are left for pinning, like the insertion line of File Explorer's
    // Quick access.
    int FavoriteAt(float x, float y) {
        if (!data || !g_settings.showFavorites || !InRect(s->favoritesZone, x, y))
            return -1;
        bool vertical = FavoritesVertical(s);
        for (auto const& hit : s->hits) {
            if (hit.kind != kHitFavorite || hit.index < 0 ||
                hit.index >= (int)s->favorites.size()) {
                continue;
            }
            D2D1_RECT_F r = hit.rect;
            if (!folders.empty()) {
                if (vertical) {
                    float inset = (r.bottom - r.top) / 4;
                    r.top += inset;
                    r.bottom -= inset;
                } else {
                    float inset = (r.right - r.left) / 4;
                    r.left += inset;
                    r.right -= inset;
                }
            }
            if (InRect(r, x, y))
                return hit.index;
        }
        return -1;
    }

    Zone ZoneAt(POINTL pt, int* favorite = nullptr) {
        if (favorite)
            *favorite = -1;
        if (!s)
            return kNone;
        POINT p{pt.x, pt.y};
        ScreenToClient(s->overlay, &p);
        float x = PxToDip(s, p.x);
        float y = PxToDip(s, p.y);
        if (int index = FavoriteAt(x, y); index >= 0) {
            if (favorite)
                *favorite = index;
            return kFavoriteFolder;
        }
        if (!hasFiles && folders.empty())
            return kNone;
        // A tag: the files get it.
        if (hasFiles) {
            for (auto const& hit : s->hits) {
                if (hit.kind == kHitTag && InRect(hit.rect, x, y)) {
                    if (favorite)
                        *favorite = hit.index;
                    return kTag;
                }
            }
        }
        if (g_settings.showFavorites && InRect(s->favoritesZone, x, y))
            return folders.empty() ? kNone : kFavorites;
        return kNone;
    }

    // Folders, libraries and the like, but not zip files, which are folders
    // too. Those already pinned are left out.
    void CollectFolders(IDataObject* data) {
        folders.clear();
        winrt::com_ptr<IShellItemArray> items;
        if (!s || !data ||
            FAILED(SHCreateShellItemArrayFromDataObject(
                data, IID_PPV_ARGS(items.put())))) {
            return;
        }
        DWORD count = 0;
        items->GetCount(&count);
        for (DWORD i = 0; i < count && i < 100; i++) {
            winrt::com_ptr<IShellItem> item;
            if (FAILED(items->GetItemAt(i, item.put())))
                continue;
            SFGAOF attributes = 0;
            item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attributes);
            if (!(attributes & SFGAO_FOLDER) || (attributes & SFGAO_STREAM))
                continue;
            PWSTR name = nullptr;
            if (FAILED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                            &name)) ||
                !name) {
                continue;
            }
            std::wstring parsing = name;
            CoTaskMemFree(name);
            auto same = [&](std::wstring const& other) {
                return _wcsicmp(other.c_str(), parsing.c_str()) == 0;
            };
            bool known =
                std::any_of(folders.begin(), folders.end(), same) ||
                std::any_of(s->favorites.begin(), s->favorites.end(),
                            [&](SideItem const& f) { return same(f.parsing); });
            if (!known)
                folders.push_back(std::move(parsing));
        }
    }

    DWORD Effect(Zone zone) {
        switch (zone) {
            case kFavorites:
            case kTag:
                return DROPEFFECT_LINK;
            default:
                return DROPEFFECT_NONE;
        }
    }

    void LeaveFolder() {
        if (folderTarget)
            folderTarget->DragLeave();
        folderTarget = nullptr;
        folderIndex = -1;
    }

    // Follows the pointer into, over and out of a favorite's folder; returns
    // the effect the folder would have.
    DWORD TrackFolder(int index, DWORD keyState, POINTL pt) {
        if (index != folderIndex) {
            LeaveFolder();
            if (index < 0 || index >= (int)s->favorites.size())
                return DROPEFFECT_NONE;
            folderIndex = index;
            folderTarget = GetFolderDropTarget(s->overlay, s->favorites[index]);
            if (!folderTarget)
                return DROPEFFECT_NONE;
            DWORD effect = allowed;
            if (FAILED(folderTarget->DragEnter(data.get(), keyState, pt,
                                               &effect))) {
                folderTarget = nullptr;
                return DROPEFFECT_NONE;
            }
            return effect;
        }
        if (!folderTarget)
            return DROPEFFECT_NONE;
        DWORD effect = allowed;
        if (FAILED(folderTarget->DragOver(keyState, pt, &effect)))
            return DROPEFFECT_NONE;
        return effect;
    }

    void SetHover(Zone zone, int favorite = -1) {
        if (!s)
            return;
        bool favorites = zone == kFavorites;
        int tag = zone == kTag ? favorite : -1;
        if (zone != kFavoriteFolder)
            favorite = -1;
        if (s->favoritesDropHover != favorites ||
            s->favoriteFolderDrop != favorite || s->tagDrop != tag) {
            s->favoritesDropHover = favorites;
            s->favoriteFolderDrop = favorite;
            s->tagDrop = tag;
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
    }

    // Where the pointer is: the hover and the effect.
    DWORD Track(DWORD keyState, POINTL pt) {
        int favorite;
        Zone zone = ZoneAt(pt, &favorite);
        DWORD effect;
        if (zone == kFavoriteFolder) {
            effect = TrackFolder(favorite, keyState, pt);
        } else {
            LeaveFolder();
            effect = Effect(zone);
        }
        // A folder which takes nothing isn't highlighted.
        SetHover(zone == kFavoriteFolder && effect == DROPEFFECT_NONE ? kNone
                                                                      : zone,
                 favorite);
        // Held over a favorite which takes the items: its folder opens in
        // the window, like the Finder's spring-loaded folders, and the drag
        // goes on there. DoDragDrop calls DragOver now and then even while
        // the mouse doesn't move.
        if (zone == kFavoriteFolder && effect != DROPEFFECT_NONE) {
            ULONGLONG now = GetTickCount64();
            if (favorite != springIndex) {
                springIndex = favorite;
                springStart = now;
                sprung = false;
            } else if (!sprung && now - springStart >= kSpringDelayMs) {
                sprung = true;
                if (favorite < (int)s->favorites.size() &&
                    !IsCurrent(s, s->favorites[favorite].parsing)) {
                    PostMessageW(s->overlay, kMsgSpringLoad, favorite, 0);
                }
            }
        } else {
            springIndex = -1;
            sprung = false;
        }
        return effect;
    }

    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* dataObject,
                                        DWORD keyState,
                                        POINTL pt,
                                        DWORD* effect) override {
        FORMATETC format{CF_HDROP, nullptr, DVASPECT_CONTENT, -1,
                         TYMED_HGLOBAL};
        data.copy_from(dataObject);
        allowed = *effect;
        folderIndex = -1;
        folderTarget = nullptr;
        springIndex = -1;
        sprung = false;
        hasFiles = dataObject && dataObject->QueryGetData(&format) == S_OK;
        if (g_settings.showFavorites)
            CollectFolders(dataObject);
        else
            folders.clear();
        *effect = Track(keyState, pt);
        if (helper && s) {
            POINT p{pt.x, pt.y};
            helper->DragEnter(s->overlay, dataObject, &p, *effect);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragOver(DWORD keyState,
                                       POINTL pt,
                                       DWORD* effect) override {
        *effect = Track(keyState, pt);
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->DragOver(&p, *effect);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE DragLeave() override {
        SetHover(kNone);
        LeaveFolder();
        springIndex = -1;
        sprung = false;
        folders.clear();
        data = nullptr;
        if (helper)
            helper->DragLeave();
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE Drop(IDataObject* dataObject,
                                   DWORD keyState,
                                   POINTL pt,
                                   DWORD* effect) override {
        int favorite;
        Zone zone = ZoneAt(pt, &favorite);
        DWORD allowedEffects = *effect;
        *effect = zone == kFavoriteFolder ? DROPEFFECT_NONE : Effect(zone);
        SetHover(kNone);
        springIndex = -1;
        sprung = false;
        // Into a favorite's folder: the folder does the move or copy (and
        // shows its menu for a right drag).
        winrt::com_ptr<IDropTarget> target;
        if (zone == kFavoriteFolder && favorite == folderIndex)
            target = folderTarget;
        else
            LeaveFolder();
        folderTarget = nullptr;
        folderIndex = -1;
        if (helper) {
            POINT p{pt.x, pt.y};
            helper->Drop(dataObject, &p, *effect);
        }
        if (zone == kFavoriteFolder) {
            folders.clear();
            data = nullptr;
            if (target) {
                *effect = allowedEffects;
                if (FAILED(target->Drop(dataObject, keyState, pt, effect)))
                    *effect = DROPEFFECT_NONE;
            }
            return S_OK;
        }
        data = nullptr;
        if (zone == kTag)
            Tags::TagDropped(favorite, dataObject);
        if (zone == kFavorites)
            PinFolders(std::move(folders));
        folders.clear();
        return S_OK;
    }
};

////////////////////////////////////////////////////////////////////////////////
// Navigation buttons in the sidebar

bool NavButtonsInSidebar(WindowState* s) {
    return g_settings.navButtonsInSidebar && s->headerApplied;
}

bool NavButtonsInTabs(WindowState* s) {
    return g_settings.navButtonsInTabs && s->headerApplied &&
           !IsRectEmpty(&s->tabNavRect);
}

void UpdateTabNavEnabled(WindowState* s);

// The enabled state of File Explorer's own (hidden) buttons.
void UpdateNavEnabled(WindowState* s) {
    UpdateTabNavEnabled(s);
    if (!NavButtonsInSidebar(s) && !NavButtonsInTabs(s))
        return;
    bool changed = false;
    for (int i = 0; i < 4; i++) {
        bool enabled = true;
        try {
            auto object = s->navButtons[i].get();
            if (auto control =
                    object ? object.try_as<muxc::Control>() : nullptr) {
                enabled = control.IsEnabled();
            }
        } catch (...) {
        }
        if (enabled != s->navEnabled[i]) {
            s->navEnabled[i] = enabled;
            changed = true;
        }
    }
    if (changed) {
        InvalidateRect(s->overlay, nullptr, FALSE);
        UpdateTabNavEnabled(s);
    }
}

// Whether a navigation button (back, forward, up, refresh) can be clicked.
bool NavEnabled(WindowState* s, int command) {
    if (command < 0 || command > 3)
        return false;
    return s->navEnabled[command];
}

void RunNavCommand(WindowState* s, int command) {
    if (!NavEnabled(s, command))
        return;
    auto browser = GetShellBrowser(s);
    if (!browser)
        return;
    switch (command) {
        case 0:
            browser->BrowseObject(nullptr, SBSP_NAVIGATEBACK);
            break;
        case 1:
            browser->BrowseObject(nullptr, SBSP_NAVIGATEFORWARD);
            break;
        case 2:
            browser->BrowseObject(nullptr, SBSP_PARENT | SBSP_SAMEBROWSER);
            break;
        case 3: {
            winrt::com_ptr<IShellView> view;
            if (SUCCEEDED(browser->QueryActiveShellView(view.put())) && view)
                view->Refresh();
            return;
        }
    }
}

PCWSTR const kNavGlyphs[] = {L"\uE72B", L"\uE72A", L"\uE74A", L"\uE72C"};
PCWSTR const kNavTooltips[] = {L"Back (Alt+Left)", L"Forward (Alt+Right)",
                               L"Up (Alt+Up)", L"Refresh (F5)"};

////////////////////////////////////////////////////////////////////////////////
// Painting

winrt::com_ptr<ID2D1Bitmap> CreateBitmapFromPixels(ID2D1RenderTarget* rt,
                                                   DWORD* pixels,
                                                   int width,
                                                   int height) {
    // Images without an alpha channel leave it empty.
    bool hasAlpha = false;
    for (int i = 0; i < width * height; i++) {
        if (pixels[i] & 0xFF000000) {
            hasAlpha = true;
            break;
        }
    }
    if (!hasAlpha) {
        for (int i = 0; i < width * height; i++)
            pixels[i] |= 0xFF000000;
    }

    // Some images (shell thumbnails and icons from the image factory) have a
    // straight alpha channel, recognizable by colors brighter than their
    // alpha. Direct2D takes premultiplied alpha.
    bool straight = false;
    for (int i = 0; i < width * height && !straight; i++) {
        DWORD pixel = pixels[i];
        BYTE a = pixel >> 24;
        straight = ((pixel >> 16) & 0xFF) > a || ((pixel >> 8) & 0xFF) > a ||
                   (pixel & 0xFF) > a;
    }
    if (straight) {
        for (int i = 0; i < width * height; i++) {
            DWORD pixel = pixels[i];
            DWORD a = pixel >> 24;
            DWORD r = ((pixel >> 16) & 0xFF) * a / 255;
            DWORD g = ((pixel >> 8) & 0xFF) * a / 255;
            DWORD b = (pixel & 0xFF) * a / 255;
            pixels[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }

    winrt::com_ptr<ID2D1Bitmap> bitmap;
    rt->CreateBitmap(
        D2D1::SizeU(width, height), pixels, width * 4,
        D2D1::BitmapProperties(D2D1::PixelFormat(
            DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
        bitmap.put());
    return bitmap;
}

ID2D1Bitmap* GetIconBitmap(WindowState* s, HICON icon) {
    if (!icon || !s->rt)
        return nullptr;
    auto it = s->bitmaps.find(icon);
    if (it != s->bitmaps.end())
        return it->second.get();

    ICONINFO info{};
    if (!GetIconInfo(icon, &info))
        return nullptr;
    BITMAP bm{};
    int width = 32;
    int height = 32;
    if (info.hbmColor && GetObjectW(info.hbmColor, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight;
    } else if (info.hbmMask && GetObjectW(info.hbmMask, sizeof(bm), &bm)) {
        width = bm.bmWidth;
        height = bm.bmHeight / 2;
    }
    if (info.hbmColor)
        DeleteObject(info.hbmColor);
    if (info.hbmMask)
        DeleteObject(info.hbmMask);
    if (width <= 0 || height <= 0 || width > 256 || height > 256)
        return nullptr;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib)
            DeleteObject(dib);
        return nullptr;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(dc, dib);
    DrawIconEx(dc, 0, 0, icon, width, height, 0, nullptr, DI_NORMAL);
    GdiFlush();

    auto bitmap = CreateBitmapFromPixels(s->rt.get(),
                                         static_cast<DWORD*>(bits), width,
                                         height);
    SelectObject(dc, old);
    DeleteDC(dc);
    DeleteObject(dib);
    if (!bitmap)
        return nullptr;
    s->bitmaps[icon] = bitmap;
    return bitmap.get();
}

////////////////////////////////////////////////////////////////////////////////
// Icon bitmaps

// The pixels of a shell item's image from its image factory, `size` pixels
// large (top-down, 32 bits).
bool ReadImageFactoryPixels(IShellItemImageFactory* factory,
                            int size,
                            SIIGBF flags,
                            std::vector<DWORD>* pixels,
                            int* width,
                            int* height) {
    bool ok = false;
    HBITMAP hBitmap = nullptr;
    if (factory && SUCCEEDED(factory->GetImage({size, size}, flags, &hBitmap)) &&
        hBitmap) {
        BITMAP bm{};
        GetObjectW(hBitmap, sizeof(bm), &bm);
        int w = bm.bmWidth;
        int h = std::abs(bm.bmHeight);
        if (w > 0 && h > 0 && w <= 512 && h <= 512) {
            pixels->assign((size_t)w * h, 0);
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = w;
            bmi.bmiHeader.biHeight = -h;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            HDC dc = GetDC(nullptr);
            if (GetDIBits(dc, hBitmap, 0, h, pixels->data(), &bmi,
                          DIB_RGB_COLORS)) {
                *width = w;
                *height = h;
                ok = true;
            }
            ReleaseDC(nullptr, dc);
        }
        DeleteObject(hBitmap);
    }
    if (!ok)
        pixels->clear();
    return ok;
}

// An image of a shell item from its image factory, `size` pixels large.
winrt::com_ptr<ID2D1Bitmap> CreateImageFactoryBitmap(
    ID2D1RenderTarget* rt,
    IShellItemImageFactory* factory,
    int size,
    SIIGBF flags) {
    std::vector<DWORD> pixels;
    int width = 0, height = 0;
    if (!ReadImageFactoryPixels(factory, size, flags, &pixels, &width,
                                &height)) {
        return nullptr;
    }
    return CreateBitmapFromPixels(rt, pixels.data(), width, height);
}

struct Painter {
    WindowState* s;
    ID2D1RenderTarget* rt;
    ID2D1SolidColorBrush* brush;
    Palette palette;
    // The part being repainted, in DIPs: drawing calls wholly outside it are
    // skipped (the hit list is still built), so a hover change doesn't lay
    // out and render the text of the whole sidebar.
    D2D1_RECT_F clip{-1e9f, -1e9f, 1e9f, 1e9f};
    // The hovered item, saved before the hits are built again (s->hover
    // indexes the old list while they are).
    std::optional<Hit> hoverHit;
    // The pressed one, likewise (s->pressed).
    std::optional<Hit> pressedHit;

    bool Outside(D2D1_RECT_F const& r) const {
        return r.right < clip.left - 1 || r.left > clip.right + 1 ||
               r.bottom < clip.top - 1 || r.top > clip.bottom + 1;
    }

    void Fill(D2D1_RECT_F r, D2D1_COLOR_F color, float radius) {
        if (Outside(r))
            return;
        brush->SetColor(color);
        if (radius > 0)
            rt->FillRoundedRectangle(D2D1::RoundedRect(r, radius, radius),
                                     brush);
        else
            rt->FillRectangle(r, brush);
    }

    void Stroke(D2D1_RECT_F r, D2D1_COLOR_F color, float radius) {
        if (Outside(r))
            return;
        brush->SetColor(color);
        D2D1_RECT_F inner{r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                          r.bottom - 0.5f};
        rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, radius, radius),
                                 brush, 1.0f);
    }

    void Text(PCWSTR text,
              IDWriteTextFormat* format,
              D2D1_RECT_F r,
              D2D1_COLOR_F color) {
        if (!text || !*text || r.right <= r.left || Outside(r))
            return;
        brush->SetColor(color);
        rt->DrawText(text, static_cast<UINT32>(wcslen(text)), format, r, brush,
                     D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }

    void Bitmap(ID2D1Bitmap* bitmap, D2D1_RECT_F r, float opacity = 1.0f) {
        if (bitmap && !Outside(r)) {
            rt->DrawBitmap(bitmap, r, opacity,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
    }

    void Icon(HICON icon, D2D1_RECT_F r) {
        if (!Outside(r))
            Bitmap(GetIconBitmap(s, icon), r);
    }

    // Draws what's painted until PopOpacity() with the given opacity.
    void PushOpacity(float opacity) {
        rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                            D2D1::IdentityMatrix(), opacity),
                      nullptr);
    }
    void PopOpacity() { rt->PopLayer(); }

    // Hover, pressed and current-location backgrounds.
    void ItemBackground(int hitIndex,
                        D2D1_RECT_F r,
                        bool current,
                        float radius) {
        if (current) {
            Fill(r, palette.selectedFill, radius);
            Stroke(r, palette.selectedBorder, radius);
        } else if (hitIndex >= 0 && hitIndex == s->pressed &&
                   hitIndex == s->hover) {
            Fill(r, palette.pressed, radius);
        } else if (hitIndex >= 0 && hitIndex == s->hover) {
            Fill(r, palette.hover, radius);
        }
    }

    int AddHit(D2D1_RECT_F r, HitKind kind, int index) {
        s->hits.push_back({r, kind, index});
        int hit = static_cast<int>(s->hits.size()) - 1;
        // The hovered and pressed items get their new index here, before
        // they're drawn: an item added earlier in the list (the icon size
        // slider) moves the others' indices, and the one before the hovered
        // one would be drawn as hovered instead. Of two hits for the same
        // item, the one at the same place.
        auto find = [&](std::optional<Hit> const& old, int* current) {
            if (!old || old->kind != kind || old->index != index)
                return;
            bool samePlace =
                r.left < old->rect.right && r.right > old->rect.left &&
                r.top < old->rect.bottom && r.bottom > old->rect.top;
            if (*current < 0 || samePlace)
                *current = hit;
        };
        find(hoverHit, &s->hover);
        find(pressedHit, &s->pressed);
        return hit;
    }
};

bool IsCurrent(WindowState* s, std::wstring const& parsing) {
    return !parsing.empty() && !s->currentParsing.empty() &&
           _wcsicmp(parsing.c_str(), s->currentParsing.c_str()) == 0;
}


// Font glyphs are hinted and look heavier than a 1 DIP border at the same
// color, so the outline is drawn close to full strength to match them.
float ToggleIconAlpha() {
    return 0.9f;
}

// The sidebar button's glyph: DockLeft from Segoe Fluent Icons, a window
// outline with a full-height sidebar line.
constexpr PCWSTR kToggleGlyph = L"\uE90C";
constexpr float kToggleGlyphSize = 16;

void PaintToggle(Painter& p, D2D1_RECT_F r) {
    int hit = p.AddHit(r, kHitToggle, 0);
    p.ItemBackground(hit, r, false, 6);
    D2D1_COLOR_F color = ColorF(g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0),
                                ToggleIconAlpha());
    p.Text(kToggleGlyph, g_text.icon16.get(), r, color);
}

// Back, forward, up and refresh, right-aligned to `right`. Returns the left
// edge of the first button.
float PaintNavButtonsRow(Painter& p,
                         float right,
                         float top,
                         float height,
                         float width = 28) {
    float left = right - 4 * width;
    for (int i = 0; i < 4; i++) {
        D2D1_RECT_F r{left + i * width, top, left + (i + 1) * width,
                      top + height};
        bool enabled = NavEnabled(p.s, i);
        int hit = enabled ? p.AddHit(r, kHitNav, i) : -1;
        p.ItemBackground(hit, r, false, 6);
        D2D1_COLOR_F color = p.palette.text;
        if (!enabled)
            color.a *= 0.35f;
        p.Text(kNavGlyphs[i], g_text.icon14.get(), r, color);
    }
    return left;
}

// Draws an item's glyph or icon centered in the rectangle.
void PaintItemIcon(Painter& p, SideItem const& item, D2D1_RECT_F r,
                   float size) {
    float cx = (r.left + r.right) / 2;
    float cy = (r.top + r.bottom) / 2;
    if (item.glyph && (g_settings.favoriteSpecialIcons || !item.icon)) {
        p.Text(item.glyph, g_text.icon18.get(),
               {cx - size, cy - size, cx + size, cy + size},
               ColorF(item.glyphColor));
    } else if (item.icon) {
        p.Icon(item.icon, {cx - size / 2, cy - size / 2, cx + size / 2,
                           cy + size / 2});
    } else {
        p.Text(L"\uE8B7", g_text.icon18.get(),
               {cx - size, cy - size, cx + size, cy + size},
               ColorF(0xF8C847U));
    }
}

void InvalidateSidebar(WindowState* s);

// How far the sidebar scrolls, known once it's drawn. When it got shorter (a
// section turned off, a drive removed, a taller window), it's drawn again
// from the new end: it would stay scrolled past it until the next change.
void SetSidebarScrollRange(WindowState* s, float range) {
    s->maxScroll = std::max(0.0f, range);
    if (s->scrollY > s->maxScroll) {
        s->scrollY = s->maxScroll;
        InvalidateSidebar(s);
    }
}

// Hits outside the visible scroll area can't be clicked.
void ClipHits(WindowState* s, size_t first, float top, float bottom) {
    for (size_t i = first; i < s->hits.size(); i++) {
        auto& hit = s->hits[i];
        hit.rect.top = std::max(hit.rect.top, top);
        hit.rect.bottom = std::min(hit.rect.bottom, bottom);
    }
}

bool FavoriteDragged(WindowState* s, size_t index) {
    return s->favDragging && static_cast<int>(index) == s->favDragIndex;
}

// Favorites are laid out in a single column (list, rail, or a grid of one
// column), so the drop position is above or below a favorite.
bool FavoritesVertical(WindowState* s) {
    return s->collapsed || g_settings.favoritesList ||
           g_settings.finderSidebar ||
           g_settings.favoriteColumns == 1;
}

// Where the dragged favorite goes: a bar in the gap before or after the anchor,
// among the hits from `firstHit` on.
void PaintFavoriteDropBar(Painter& p, size_t firstHit) {
    WindowState* s = p.s;
    if (!s->favDragging || s->favDropAnchor < 0)
        return;
    bool vertical = FavoritesVertical(s);
    D2D1_COLOR_F color = ColorF(SelectionColor(), 1.0f);
    for (size_t i = firstHit; i < s->hits.size(); i++) {
        auto const& hit = s->hits[i];
        if (hit.kind != kHitFavorite || hit.index != s->favDropAnchor)
            continue;
        auto const& r = hit.rect;
        if (vertical) {
            float y = s->favDropAfter ? r.bottom + 1 : r.top - 1;
            p.Fill({r.left + 4, y - 1.5f, r.right - 4, y + 1.5f}, color, 1.5f);
        } else {
            float x = s->favDropAfter ? r.right + 2 : r.left - 2;
            p.Fill({x - 1.5f, r.top + 6, x + 1.5f, r.bottom - 6}, color, 1.5f);
        }
        break;
    }
}

// The favorite whose folder the dragged files would be dropped into.
void PaintFavoriteFolderDrop(Painter& p, size_t firstHit) {
    WindowState* s = p.s;
    if (s->favoriteFolderDrop < 0)
        return;
    float radius = s->collapsed || g_settings.favoritesList ? 6.0f : 8.0f;
    for (size_t i = firstHit; i < s->hits.size(); i++) {
        auto const& hit = s->hits[i];
        if (hit.kind != kHitFavorite || hit.index != s->favoriteFolderDrop)
            continue;
        p.Fill(hit.rect, p.palette.dropFill, radius);
        p.Stroke(hit.rect, p.palette.dropBorder, radius);
        break;
    }
}

// The dragged favorite follows the pointer.
void PaintFavoriteDragGhost(Painter& p) {
    WindowState* s = p.s;
    if (!s->favDragging || s->favDragIndex < 0 ||
        s->favDragIndex >= (int)s->favorites.size()) {
        return;
    }
    // A translucent copy of the tile, held where it was grabbed.
    auto const& item = s->favorites[s->favDragIndex];
    D2D1_POINT_2F pt = s->favDragPoint;
    float left = pt.x - s->favGrabOffset.x;
    float top = pt.y - s->favGrabOffset.y;
    D2D1_RECT_F r{left, top, left + s->favDragSize.width,
                  top + s->favDragSize.height};
    bool grid = !s->collapsed && !g_settings.favoritesList;
    float radius = grid ? 8 : 6;
    p.PushOpacity(0.75f);
    p.Fill(r, p.palette.selectedFill, radius);
    p.Stroke(r, p.palette.selectedBorder, radius);
    if (s->collapsed) {
        PaintItemIcon(p, item, r, 18);
    } else if (g_settings.favoritesList) {
        PaintItemIcon(p, item, {r.left + 4, r.top, r.left + 28, r.bottom}, 16);
        p.Text(item.name.c_str(), g_text.label.get(),
               {r.left + 36, r.top, r.right - 8, r.bottom}, p.palette.text);
    } else if (g_settings.favoriteLabels) {
        PaintItemIcon(p, item, {r.left, r.top + 8, r.right, r.top + 30}, 18);
        p.Text(item.name.c_str(), g_text.tile.get(),
               {r.left + 4, r.top + 33, r.right - 4, r.top + 52},
               p.palette.text);
    } else {
        PaintItemIcon(p, item, r, 18);
    }
    p.PopOpacity();
}

////////////////////////////////////////////////////////////////////////////////
// Finder sidebar
//
// Favorites (Recents, Applications, the Quick access folders and the user
// folder), Cloud Storage (OneDrive) and Locations (This PC, the drives and
// the other places), each under a small gray title. Icons are blue in
// Favorites and Cloud Storage; the current item has a gray background and
// blue text.

struct FinderPlace {
    const KNOWNFOLDERID* id;  // Or nullptr: `parsing` instead.
    PCWSTR parsing;
    PCWSTR label;
    PCWSTR glyph;
};

const FinderPlace kFinderPlaces[] = {
    {nullptr, nullptr, L"Quick access", L"\uE734"},
    {&FOLDERID_Recent, nullptr, L"Recents", L"\uE823"},
    {&FOLDERID_AppsFolder, nullptr, L"Applications", L"\uE71D"},
};
constexpr int kFinderPlaceCount = ARRAYSIZE(kFinderPlaces);

COLORREF NeutralColor();

D2D1_COLOR_F FinderBlue() {
    return ColorF(g_darkMode ? 0x0A84FFu : 0x007AFFu);
}

// Quick access has no known folder, and its name differs between Windows
// versions: these are tried in turn (the last one is the folder behind it,
// which lists the pinned and frequent folders).
PCWSTR const kQuickAccessNames[] = {
    L"shell:::{679F85CB-0220-4080-B29B-5540CC05AAB6}",
    L"::{679F85CB-0220-4080-B29B-5540CC05AAB6}",
    L"shell:::{3936E9E4-D92C-4EEE-A85A-BC16D5EA0819}",
};

// The folder of a fixed Favorites item (Quick access, Recents,
// Applications); `skip` names of Quick access are passed over. The caller
// frees it.
PIDLIST_ABSOLUTE FinderPlacePidl(int index, int skip = 0) {
    if (index < 0 || index >= kFinderPlaceCount)
        return nullptr;
    PIDLIST_ABSOLUTE pidl = nullptr;
    auto const& place = kFinderPlaces[index];
    if (place.id) {
        if (skip == 0 &&
            SUCCEEDED(SHGetKnownFolderIDList(*place.id, 0, nullptr, &pidl))) {
            return pidl;
        }
        return nullptr;
    }
    for (int i = skip; i < (int)ARRAYSIZE(kQuickAccessNames); i++) {
        if (SUCCEEDED(SHParseDisplayName(kQuickAccessNames[i], nullptr, &pidl,
                                         0, nullptr)) &&
            pidl) {
            return pidl;
        }
    }
    return nullptr;
}

// Its parsing name, for the current highlight.
std::wstring const& FinderPlaceParsing(int index) {
    static const std::array<std::wstring, kFinderPlaceCount> parsings = [] {
        std::array<std::wstring, kFinderPlaceCount> result;
        for (int i = 0; i < kFinderPlaceCount; i++) {
            if (PIDLIST_ABSOLUTE pidl = FinderPlacePidl(i)) {
                result[i] = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
                ILFree(pidl);
            }
        }
        return result;
    }();
    return parsings[index];
}

void OpenFinderPlace(WindowState* s, int index, bool newWindow) {
    auto browser = GetShellBrowser(s);
    if (!browser)
        return;
    // A name that parses can still fail to open: the next one is tried.
    for (int skip = 0; skip < (int)ARRAYSIZE(kQuickAccessNames); skip++) {
        PIDLIST_ABSOLUTE pidl = FinderPlacePidl(index, skip);
        if (!pidl)
            break;
        HRESULT hr = browser->BrowseObject(
            pidl, (newWindow ? SBSP_NEWBROWSER : SBSP_SAMEBROWSER) |
                      SBSP_ABSOLUTE);
        ILFree(pidl);
        if (SUCCEEDED(hr))
            return;
        Wh_Log(L"Opening sidebar place %d failed: %08X", index, (UINT)hr);
        if (kFinderPlaces[index].id)
            break;
    }
}

// The Finder's eject button at the end of a drive's row: an upward triangle
// over a bar, with a round background while hovered.
void PaintEjectButton(Painter& p, int hit, D2D1_RECT_F r, D2D1_COLOR_F color) {
    WindowState* s = p.s;
    if (p.Outside(r))
        return;
    if (hit >= 0 && hit == s->hover) {
        float size = std::min(r.right - r.left, r.bottom - r.top);
        float cx = (r.left + r.right) / 2;
        float cy = (r.top + r.bottom) / 2;
        p.Fill({cx - size / 2, cy - size / 2, cx + size / 2, cy + size / 2},
               hit == s->pressed ? p.palette.pressed : p.palette.hover,
               size / 2);
        color.a = std::min(1.0f, color.a + 0.15f);
    }
    float cx = std::round((r.left + r.right) / 2);
    float cy = std::round((r.top + r.bottom) / 2);
    // 10 x 10 DIPs: the triangle on top, a gap, the bar under it.
    winrt::com_ptr<ID2D1PathGeometry> triangle;
    winrt::com_ptr<ID2D1GeometrySink> sink;
    if (g_d2dFactory &&
        SUCCEEDED(g_d2dFactory->CreatePathGeometry(triangle.put())) &&
        SUCCEEDED(triangle->Open(sink.put()))) {
        sink->BeginFigure({cx, cy - 5}, D2D1_FIGURE_BEGIN_FILLED);
        D2D1_POINT_2F points[] = {{cx + 5, cy + 1}, {cx - 5, cy + 1}};
        sink->AddLines(points, ARRAYSIZE(points));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        if (SUCCEEDED(sink->Close())) {
            p.brush->SetColor(color);
            p.rt->FillGeometry(triangle.get(), p.brush);
        }
    }
    p.Fill({cx - 5, cy + 3, cx + 5, cy + 5}, color, 0.5f);
}

void PaintSidebarFinder(Painter& p, float width, float top, float bottom) {
    WindowState* s = p.s;
    const float x0 = 10;
    const float x1 = width - 10;
    const float radius = 6;
    const float rowH = 26;
    D2D1_COLOR_F blue = FinderBlue();
    D2D1_COLOR_F plain = p.palette.text;
    plain.a = g_darkMode ? 0.85f : 0.75f;

    float scrollBottom = bottom - 6;

    p.rt->PushAxisAlignedClip({0, top, width, scrollBottom},
                              D2D1_ANTIALIAS_MODE_ALIASED);
    size_t firstHit = s->hits.size();
    float y = top - s->scrollY + 4;

    // A small gray title; clicking it shows or hides the section.
    auto header = [&](PCWSTR title, HitKind kind) {
        D2D1_RECT_F r{x0, y, x1, y + 24};
        if (kind != kHitNone)
            p.AddHit(r, kind, 0);
        p.Text(title, g_text.finderHeader.get(),
               {r.left + 6, r.top + 4, r.right - 4, r.bottom},
               p.palette.textSecondary);
        y = r.bottom;
    };
    auto row = [&](int hit, bool current, PCWSTR glyph, D2D1_COLOR_F glyphColor,
                   HICON icon, PCWSTR name, float trailing = 0) {
        D2D1_RECT_F r = hit >= 0 ? s->hits[hit].rect
                                 : D2D1_RECT_F{x0, y, x1, y + rowH};
        if (current) {
            p.Fill(r, ColorF(NeutralColor(), g_darkMode ? 0.10f : 0.08f),
                   radius);
        } else if (hit >= 0 && hit == s->hover) {
            p.Fill(r, hit == s->pressed ? p.palette.pressed : p.palette.hover,
                   radius);
        }
        D2D1_RECT_F iconRect{r.left + 4, r.top, r.left + 26, r.bottom};
        if (glyph) {
            p.Text(glyph, g_text.icon16.get(), iconRect,
                   current ? blue : glyphColor);
        } else if (icon) {
            float cx = (iconRect.left + iconRect.right) / 2;
            float cy = (iconRect.top + iconRect.bottom) / 2;
            p.Icon(icon, {cx - 8, cy - 8, cx + 8, cy + 8});
        }
        p.Text(name, g_text.label.get(),
               {r.left + 32, r.top, r.right - 6 - trailing, r.bottom},
               current ? blue : p.palette.text);
        y = r.bottom;
    };

    // Favorites.
    if (g_settings.showFavorites) {
        float favoritesTop = y;
        header(Tr(L"Favorites"), kHitFavoritesHeader);
        size_t firstFavoriteHit = s->hits.size();
        if (s->favoritesExpanded) {
            for (int i = 0; i < kFinderPlaceCount; i++) {
                int hit = p.AddHit({x0, y, x1, y + rowH}, kHitFinderPlace, i);
                row(hit, IsCurrent(s, FinderPlaceParsing(i)),
                    kFinderPlaces[i].glyph, blue, nullptr,
                    Tr(kFinderPlaces[i].label));
            }
            firstFavoriteHit = s->hits.size();
            for (size_t i = 0; i < s->favorites.size(); i++) {
                auto const& item = s->favorites[i];
                int hit = p.AddHit({x0, y, x1, y + rowH}, kHitFavorite,
                                   static_cast<int>(i));
                bool dragged = FavoriteDragged(s, i);
                if (dragged)
                    p.PushOpacity(0.4f);
                row(dragged ? -1 : hit, IsCurrent(s, item.parsing),
                    item.glyph ? item.glyph : L"\uE8B7", blue, nullptr,
                    item.name.c_str());
                if (dragged) {
                    p.PopOpacity();
                    y = s->hits[hit].rect.bottom;
                }
            }
            // The user folder, from This PC's list.
            for (size_t i = 0; i < s->drives.size(); i++) {
                auto const& drive = s->drives[i];
                if (!drive.glyph || drive.place)
                    continue;
                int hit = p.AddHit({x0, y, x1, y + rowH}, kHitDrive,
                                   static_cast<int>(i));
                row(hit, IsCurrent(s, drive.parsing), L"\uE80F", blue,
                    nullptr, drive.name.c_str());
            }
        }
        PaintFavoriteDropBar(p, firstFavoriteHit);
        PaintFavoriteFolderDrop(p, firstFavoriteHit);
        D2D1_RECT_F favoritesZone{x0, favoritesTop, x1, y};
        s->favoritesZone = favoritesZone;
        if (s->favoritesDropHover) {
            p.Fill(favoritesZone, p.palette.dropFill, 8);
            p.Stroke(favoritesZone, p.palette.dropBorder, 8);
        }
        y += 10;
    }

    // Cloud Storage: OneDrive.
    {
        bool any = false;
        for (size_t i = 0; i < s->drives.size(); i++) {
            auto const& place = s->drives[i];
            if (!place.cloud)
                continue;
            if (!any) {
                header(Tr(L"Cloud Storage"), kHitNone);
                any = true;
            }
            int hit = p.AddHit({x0, y, x1, y + rowH}, kHitDrive,
                               static_cast<int>(i));
            row(hit, IsCurrent(s, place.parsing), L"\uE753", blue, nullptr,
                place.name.c_str());
        }
        if (any)
            y += 10;
    }

    // Locations: This PC, the drives and the other places.
    if (g_settings.showDrives) {
        header(Tr(L"Locations"), kHitDrivesHeader);
        if (s->drivesExpanded) {
            int hit = p.AddHit({x0, y, x1, y + rowH}, kHitThisPcOpen, 0);
            row(hit, IsThisPc(s->currentParsing), L"\uE7F8",
                plain, nullptr, Tr(L"This PC"));
            for (size_t i = 0; i < s->drives.size(); i++) {
                auto const& drive = s->drives[i];
                if (drive.glyph || drive.cloud)
                    continue;
                // The eject button's hit first, so that it wins over the
                // row's.
                D2D1_RECT_F eject{x1 - 28, y + (rowH - 22) / 2, x1 - 6,
                                  y + (rowH + 22) / 2};
                int ejectHit = drive.ejectable
                                   ? p.AddHit(eject, kHitEject,
                                              static_cast<int>(i))
                                   : -1;
                int driveHit = p.AddHit({x0, y, x1, y + rowH}, kHitDrive,
                                        static_cast<int>(i));
                bool current = IsCurrent(s, drive.parsing);
                // The other places (Network, Linux, ...) keep their icons.
                row(driveHit, current, drive.place ? nullptr : L"\uEDA2",
                    plain, drive.icon, drive.name.c_str(),
                    ejectHit >= 0 ? 24.0f : 0.0f);
                if (ejectHit >= 0)
                    PaintEjectButton(p, ejectHit, eject, current ? blue : plain);
            }
        }
        y += 10;
    }

    // Tags: the Finder's seven colors, each a dot and its name.
    if (g_tagsEnabled) {
        header(Tr(L"Tags"), kHitNone);
        for (int i = 0; i < Tags::kCount; i++) {
            int hit = p.AddHit({x0, y, x1, y + rowH}, kHitTag, i);
            D2D1_RECT_F r = s->hits[hit].rect;
            row(hit, IsCurrent(s, Tags::Folder(i)), nullptr, plain, nullptr,
                Tags::Name(i));
            float cx = r.left + 15, cy = (r.top + r.bottom) / 2;
            p.Fill({cx - 5, cy - 5, cx + 5, cy + 5}, Tags::Color(i), 5);
            if (s->tagDrop == i) {
                p.Fill(r, p.palette.dropFill, radius);
                p.Stroke(r, p.palette.dropBorder, radius);
            }
        }
        y += 10;
    }

    p.rt->PopAxisAlignedClip();

    float contentHeight = y + s->scrollY - top;
    SetSidebarScrollRange(s, contentHeight - (scrollBottom - top));
    ClipHits(s, firstHit, top, scrollBottom);
    PaintFavoriteDragGhost(p);
}

// The collapsed sidebar: a column of icon buttons.
void PaintSidebarRail(Painter& p, float width, float top, float bottom) {
    WindowState* s = p.s;
    const float size = 36;
    const float x0 = (width - size) / 2;
    const float x1 = x0 + size;
    const float radius = 6;
    bool toggleInSidebar = IsRectEmpty(&s->toggleRect);

    float scrollBottom = bottom - 6;

    p.rt->PushAxisAlignedClip({0, top, width, scrollBottom},
                              D2D1_ANTIALIAS_MODE_ALIASED);
    size_t firstHit = s->hits.size();
    float y = top - s->scrollY;

    if (toggleInSidebar && !s->xamlZone) {
        PaintToggle(p, {x0, y, x1, y + size});
        y += size + 4;
    }

    if (NavButtonsInSidebar(s)) {
        for (int i = 0; i < 4; i++) {
            D2D1_RECT_F r{x0, y, x1, y + 32};
            bool enabled = NavEnabled(s, i);
            int hit = enabled ? p.AddHit(r, kHitNav, i) : -1;
            p.ItemBackground(hit, r, false, radius);
            D2D1_COLOR_F color = p.palette.text;
            if (!enabled)
                color.a *= 0.35f;
            p.Text(kNavGlyphs[i], g_text.icon14.get(), r, color);
            y += 32;
        }
        p.Fill({x0 + 6, y + 3, x1 - 6, y + 4}, p.palette.separator, 0);
        y += 10;
    }

    auto separator = [&]() {
        p.Fill({x0 + 6, y, x1 - 6, y + 1}, p.palette.separator, 0);
        y += 7;
    };
    if (g_settings.showFavorites) {
        float favoritesTop = y;
        if (g_settings.showFavoritesLabel) {
            p.Text(L"\uE718", g_text.icon14.get(), {x0, y, x1, y + 26},
                   p.palette.textSecondary);
            y += 28;
        }
        size_t firstFavoriteHit = s->hits.size();
        for (size_t i = 0; i < s->favorites.size(); i++) {
            auto const& item = s->favorites[i];
            D2D1_RECT_F r{x0, y, x1, y + size};
            int hit = p.AddHit(r, kHitFavorite, static_cast<int>(i));
            bool dragged = FavoriteDragged(s, i);
            if (dragged)
                p.PushOpacity(0.4f);
            p.ItemBackground(dragged ? -1 : hit, r,
                             IsCurrent(s, item.parsing), radius);
            PaintItemIcon(p, item, r, 18);
            if (dragged)
                p.PopOpacity();
            y += size + 2;
        }
        PaintFavoriteDropBar(p, firstFavoriteHit);
        PaintFavoriteFolderDrop(p, firstFavoriteHit);
        if (s->favorites.empty())
            y += size;
        D2D1_RECT_F favoritesZone{x0, favoritesTop, x1, y};
        s->favoritesZone = favoritesZone;
        if (s->favoritesDropHover) {
            p.Fill(favoritesZone, p.palette.dropFill, radius);
            p.Stroke(favoritesZone, p.palette.dropBorder, radius);
        }
        separator();
    }

    // The drives, then OneDrive, Network and Linux (shown on their own).
    for (int pass = 0; pass < 2; pass++) {
        bool places = pass == 1;
        if (!places && !g_settings.showDrives)
            continue;
        bool any = false;
        for (size_t i = 0; i < s->drives.size(); i++) {
            auto const& drive = s->drives[i];
            if (drive.place != places)
                continue;
            any = true;
            D2D1_RECT_F r{x0, y, x1, y + size};
            int hit = p.AddHit(r, kHitDrive, static_cast<int>(i));
            p.ItemBackground(hit, r, IsCurrent(s, drive.parsing), radius);
            PaintItemIcon(p, drive, r, 18);
            y += size + 2;
        }
        if (!places || any)
            separator();
    }

    p.rt->PopAxisAlignedClip();
    PaintFavoriteDragGhost(p);

    float contentHeight = y + s->scrollY - top;
    SetSidebarScrollRange(s, contentHeight - (scrollBottom - top));
    ClipHits(s, firstHit, top, scrollBottom);
}

// The translucent panel: one rounded rectangle under the header, the file
// list and the item count, and the backdrop tint in its corners.
void PaintTranslucentPanelShape(Painter& p, RECT shape);

void PaintTranslucentPanel(Painter& p) {
    for (int i = 0; i < PanelShapeCount(p.s); i++)
        PaintTranslucentPanelShape(p, PanelShape(p.s, i));
}

void PaintTranslucentPanelShape(Painter& p, RECT shape) {
    WindowState* s = p.s;
    D2D1_RECT_F r{PxToDip(s, shape.left), PxToDip(s, shape.top),
                  PxToDip(s, shape.right), PxToDip(s, shape.bottom)};
    if (r.right <= r.left || r.bottom <= r.top)
        return;
    float radius = static_cast<float>(g_settings.panelRadius);

    if (radius > 0 && BackdropTint().alpha > 0) {
        winrt::com_ptr<ID2D1Factory> factory;
        p.rt->GetFactory(factory.put());
        // The file area's corner next to the sidebar has its own radius.
        int content = ContentCornerPx(s);
        struct Corner {
            float x, y, dx, dy, radius;
        } corners[] = {{r.left, r.top, 1, 1,
                        content > 0 ? PxToDip(s, content) : radius},
                       {r.right, r.top, -1, 1, radius},
                       {r.left, r.bottom, 1, -1, radius},
                       {r.right, r.bottom, -1, -1, radius}};
        for (auto const& c : corners) {
            float radius = c.radius;
            winrt::com_ptr<ID2D1PathGeometry> path;
            winrt::com_ptr<ID2D1GeometrySink> sink;
            if (FAILED(factory->CreatePathGeometry(path.put())) ||
                FAILED(path->Open(sink.put()))) {
                continue;
            }
            // The corner square minus the quarter circle.
            sink->BeginFigure({c.x, c.y}, D2D1_FIGURE_BEGIN_FILLED);
            sink->AddLine({c.x + c.dx * radius, c.y});
            sink->AddArc(D2D1::ArcSegment(
                {c.x, c.y + c.dy * radius}, {radius, radius}, 0,
                c.dx * c.dy > 0 ? D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE
                                : D2D1_SWEEP_DIRECTION_CLOCKWISE,
                D2D1_ARC_SIZE_SMALL));
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            sink->Close();
            p.brush->SetColor(p.palette.tint);
            p.rt->FillGeometry(path.get(), p.brush);
        }
    }

    // The curve's edge pixels over an opaque file area (Home); the glass
    // one's are added in PaintPanelOverGlass.
    int content = s->tabBarPx > 0 ? 0 : ContentCornerPx(s);
    if (content > 0 && s->contentOpaque) {
        float c = PxToDip(s, content);
        p.rt->PushAxisAlignedClip({r.left, r.top, r.left + c, r.top + c},
                                  D2D1_ANTIALIAS_MODE_ALIASED);
        p.Fill({r.left, r.top, r.left + c * 3, r.top + c * 3},
               p.palette.panel, c);
        p.rt->PopAxisAlignedClip();
    }
}

BYTE PanelDarkAlpha();

// Coverage of a pixel by a rounded rectangle, for antialiased edges.
float RoundedRectCoverage(float px,
                          float py,
                          float left,
                          float top,
                          float right,
                          float bottom,
                          float radius) {
    float inside;
    if (radius > 0 && (px < left + radius || px > right - radius) &&
        (py < top + radius || py > bottom - radius)) {
        float cx = std::clamp(px, left + radius, right - radius);
        float cy = std::clamp(py, top + radius, bottom - radius);
        inside = radius - std::hypot(px - cx, py - cy);
    } else {
        inside = std::min(std::min(px - left, right - px),
                          std::min(py - top, bottom - py));
    }
    return std::clamp(inside + 0.5f, 0.0f, 1.0f);
}

// With a translucent panel, the window is glass and the file list's
// background is drawn with GDI, which leaves the alpha at zero: DWM adds such
// colors to the backdrop. The parts of the panel drawn here (the header area
// under the address bar and the command bar, the status bar)
// get the same color added, so the panel looks the same everywhere. That
// can't be expressed with Direct2D's premultiplied colors, so it's written
// into the paint buffer directly.
void PaintPanelOverGlass(WindowState* s, HPAINTBUFFER buffer,
                         RECT const& dirty) {
    RGBQUAD* bits = nullptr;
    int rowPixels = 0;
    if (FAILED(GetBufferedPaintBits(buffer, &bits, &rowPixels)) || !bits)
        return;
    // Only the part being repainted.
    RECT client;
    GetClientRect(s->overlay, &client);
    IntersectRect(&client, &client, &dirty);

    COLORREF color =
        s->viewKey ? GlassPanelColor(s->viewKey) : PanelColor();
    int addR = GetRValue(color);
    int addG = GetGValue(color);
    int addB = GetBValue(color);
    int addA = PanelDarkAlpha();
    if (!addR && !addG && !addB && !addA)
        return;

    float radius = static_cast<float>(Scale(s, g_settings.panelRadius));

    struct Area {
        RECT rect;
        float left, top, right, bottom, radius;
    };
    RECT tab = s->selectedTabRect;
    int corner =
        s->tabBarPx > 0 || s->contentOpaque ? 0 : ContentCornerPx(s);
    // The header and bottom bar areas of the panel.
    RECT shape = PanelShape(s, 0);
    float e[4] = {(float)shape.left, (float)shape.top, (float)shape.right,
                  (float)shape.bottom};
    Area areas[] = {
        {{shape.left, s->panelTop, shape.right, HeaderBottom(s, 0)},
         e[0], e[1], e[2], e[3], radius},
        {{shape.left, s->contentBottom, shape.right, s->panelBottom},
         e[0], e[1], e[2], e[3], radius},
        // The selected tab has the panel's background.
        {tab, (float)tab.left, (float)tab.top, (float)tab.right,
         (float)tab.bottom, (float)Scale(s, 8)},
        // The file area's rounded corner.
        {corner > 0 ? RECT{shape.left, shape.top, shape.left + corner,
                           shape.top + corner}
                    : RECT{},
         e[0], e[1], e[2], e[3], (float)corner},
    };
    // A pixel fully inside: added without the coverage math (this runs over
    // every repainted pixel of the header and bottom bar areas).
    auto add = [&](RGBQUAD& pixel, float coverage) {
        if (coverage >= 1.0f) {
            pixel.rgbRed = static_cast<BYTE>(std::min(255, pixel.rgbRed + addR));
            pixel.rgbGreen =
                static_cast<BYTE>(std::min(255, pixel.rgbGreen + addG));
            pixel.rgbBlue =
                static_cast<BYTE>(std::min(255, pixel.rgbBlue + addB));
            pixel.rgbReserved = static_cast<BYTE>(
                pixel.rgbReserved + addA * (255 - pixel.rgbReserved) / 255);
            return;
        }
        pixel.rgbRed = static_cast<BYTE>(
            std::min(255, pixel.rgbRed + (int)(addR * coverage)));
        pixel.rgbGreen = static_cast<BYTE>(
            std::min(255, pixel.rgbGreen + (int)(addG * coverage)));
        pixel.rgbBlue = static_cast<BYTE>(
            std::min(255, pixel.rgbBlue + (int)(addB * coverage)));
        int a = (int)(addA * coverage);
        pixel.rgbReserved = static_cast<BYTE>(
            pixel.rgbReserved + a * (255 - pixel.rgbReserved) / 255);
    };
    for (Area const& area0 : areas) {
        RECT area = area0.rect;
        if (!IntersectRect(&area, &area, &client))
            continue;
        float r = area0.radius;
        for (int y = area.top; y < area.bottom; y++) {
            RGBQUAD* row = bits + static_cast<size_t>(y) * rowPixels;
            float py = y + 0.5f;
            bool rowInside = py - area0.top >= 0.5f &&
                             area0.bottom - py >= 0.5f;
            bool cornerRow = r > 0 && (py < area0.top + r ||
                                       py > area0.bottom - r);
            for (int x = area.left; x < area.right; x++) {
                float px = x + 0.5f;
                bool inside = rowInside && px - area0.left >= 0.5f &&
                              area0.right - px >= 0.5f &&
                              (!cornerRow || (px >= area0.left + r &&
                                              px <= area0.right - r));
                float coverage =
                    inside ? 1.0f
                           : RoundedRectCoverage(px, py, area0.left,
                                                 area0.top, area0.right,
                                                 area0.bottom, r);
                if (coverage > 0)
                    add(row[x], coverage);
            }
        }
    }
}

D2D1_RECT_F PxRectToDip(WindowState* s, RECT const& r) {
    return {PxToDip(s, r.left), PxToDip(s, r.top), PxToDip(s, r.right),
            PxToDip(s, r.bottom)};
}

// The Finder's path bar: the current folder and the folders above it, each
// with its icon and separated by chevrons. When they don't fit, the first
// ones show only their icons, like the Finder's.
void PaintPathBar(Painter& p, float left, float right, float top,
                  float bottom) {
    WindowState* s = p.s;
    D2D1_COLOR_F line = p.palette.text;
    line.a = g_darkMode ? 0.14f : 0.10f;
    p.Fill({left, bottom - 0.5f, right, bottom + 0.5f}, line, 0);
    auto const& segments = s->pathSegments;
    if (segments.empty())
        return;

    const float pad = 6;     // Inside each segment.
    const float iconW = 16;  // The folder's icon.
    const float gap = 4;     // Between the icon and the name.
    const float sepW = 14;   // The chevron between segments.
    float x0 = left + 8;
    float x1 = right - 8;
    float available = x1 - x0;
    size_t n = segments.size();
    std::vector<bool> named(n, true);
    auto total = [&]() {
        float sum = 0;
        for (size_t i = 0; i < n; i++) {
            sum += pad * 2 + iconW +
                   (named[i] ? gap + segments[i].width : 0);
            if (i + 1 < n)
                sum += sepW;
        }
        return sum;
    };
    for (size_t i = 0; i + 1 < n && total() > available; i++)
        named[i] = false;

    D2D1_COLOR_F blue = FinderBlue();
    float x = x0;
    float cy0 = top + 3;
    float cy1 = bottom - 3;
    for (size_t i = 0; i < n && x < x1; i++) {
        auto const& segment = segments[i];
        bool last = i + 1 == n;
        float w = pad * 2 + iconW + (named[i] ? gap + segment.width : 0);
        float segRight = std::min(x + w, x1);
        D2D1_RECT_F r{x, cy0, segRight, cy1};
        int hit = p.AddHit(r, kHitPathSegment, static_cast<int>(i));
        if (!p.Outside(r)) {
            p.ItemBackground(hit, r, false, 4);
            p.Text(segment.glyph, g_text.icon12.get(),
                   {x + pad, top, x + pad + iconW, bottom}, blue);
            if (named[i]) {
                p.Text(segment.name.c_str(), g_text.status.get(),
                       {x + pad + iconW + gap, top, segRight - pad + 1,
                        bottom},
                       last ? p.palette.text : p.palette.textSecondary);
            }
        }
        x = segRight;
        if (!last && x + sepW < x1) {
            p.Text(L"\uE76C", g_text.chevron.get(), {x, top, x + sepW, bottom},
                   p.palette.textSecondary);
            x += sepW;
        }
    }
}

void PaintStatusBar(Painter& p) {
    WindowState* s = p.s;
    RECT span = PanelShape(s, 0);
    float left = PxToDip(s, span.left);
    float right = PxToDip(s, span.right);
    float spanCenter = (left + right) / 2;
    s->sliderLeft = s->sliderRight = 0;
    float top = PxToDip(s, s->contentBottom);
    float bottom = PxToDip(s, s->panelBottom);
    if (bottom <= top || right <= left)
        return;

    if (!s->translucent) {
        float radius = static_cast<float>(g_settings.panelRadius);
        p.rt->PushAxisAlignedClip({left, top, right, bottom},
                                  D2D1_ANTIALIAS_MODE_ALIASED);
        p.Fill({left, top - radius - 1, right, bottom}, p.palette.panel,
               radius);
        p.rt->PopAxisAlignedClip();
    }

    // The path bar, then the status bar below it.
    if (g_settings.showStatusBar && g_settings.finderPathBar &&
        bottom - top > kPathBarDip) {
        PaintPathBar(p, left, right, top, top + kPathBarDip);
        top += kPathBarDip;
    }

    float textRight = right - 14;
    const float margin = 4;
    // The Finder status bar's icon size slider, in the Icons and Gallery
    // views.
    if (g_settings.finderStatusBar && s->iconSize > 0 &&
        (s->finderView == 0 || s->finderView == 3)) {
        const float width = 96;
        float sliderRight = right - margin - 10;
        D2D1_RECT_F r{sliderRight - width, top, sliderRight, bottom};
        p.AddHit(r, kHitIconSlider, 0);
        float cy = std::round((top + bottom) / 2);
        float trackLeft = r.left + 6;
        float trackRight = r.right - 6;
        D2D1_COLOR_F track = p.palette.text;
        track.a = 0.22f;
        p.Fill({trackLeft, cy - 1.5f, trackRight, cy + 1.5f}, track, 1.5f);
        float t = std::clamp(static_cast<float>(s->iconSize - kSliderMinIcon) /
                                 (kSliderMaxIcon - kSliderMinIcon),
                             0.0f, 1.0f);
        float x = trackLeft + t * (trackRight - trackLeft);
        D2D1_COLOR_F filled = p.palette.text;
        filled.a = 0.5f;
        p.Fill({trackLeft, cy - 1.5f, x, cy + 1.5f}, filled, 1.5f);
        p.Fill({x - 6, cy - 6, x + 6, cy + 6},
               ColorF(RGB(0xFF, 0xFF, 0xFF), g_darkMode ? 0.92f : 1.0f), 6);
        D2D1_COLOR_F ring = p.palette.text;
        ring.a = 0.25f;
        p.Stroke({x - 6, cy - 6, x + 6, cy + 6}, ring, 6);
        s->sliderLeft = trackLeft;
        s->sliderRight = trackRight;
        right = r.left;
        textRight = right - 8;
    }

    float textLeft = left + 14;
    if (g_settings.showStatusBar) {
        std::wstring text = s->statusText;
        if (g_settings.finderStatusBar) {
            // Centered on the panel, like the Finder's; with the free space
            // when nothing is selected.
            if (s->selectedCount == 0 && !s->freeSpaceText.empty() &&
                !text.empty()) {
                text += L", " + s->freeSpaceText;
            }
            float half = std::min(spanCenter - textLeft, textRight - spanCenter);
            if (half > 20) {
                p.Text(text.c_str(), g_text.statusCenter.get(),
                       {spanCenter - half, top, spanCenter + half, bottom},
                       p.palette.textSecondary);
                return;
            }
        }
        p.Text(text.c_str(), g_text.status.get(),
               {textLeft, top, std::max(textLeft, textRight), bottom},
               p.palette.textSecondary);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Home-style drag image
//
// Windows draws dragged items in a window of its own (SysDragImage), which in
// File Explorer puts them on a white box, whatever image it is given. So for
// drags started in the file list that window is cloaked, and the mod shows a
// layered window of its own instead, a tile like a dragged item on the Home
// page with the drop description ("Move to ...") below it. DoDragDrop calls
// the drop source's GiveFeedback after every pointer move, which is where the
// window follows the pointer.

constexpr float kHomeTileW = 104;  // The dragged tile.
constexpr float kHomeTileH = 96;
constexpr float kDragImageMargin = 12;  // Room for the count badge.
constexpr float kDragCaptionGap = 6;
constexpr float kDragCaptionH = 26;
constexpr PCWSTR kDragImageClassName =
    L"MacOSFinderExplorerDragImage_" WH_MOD_ID;
std::atomic<bool> g_dragImageClassRegistered;
std::atomic<int> g_customDrags;  // Drags showing the mod's window.

struct DragImage {
    HWND hWnd = nullptr;
    winrt::com_ptr<IDataObject> data;
    winrt::com_ptr<IShellItem> first;
    std::wstring name;
    UINT count = 0;
    float scale = 1;
    std::wstring caption;
    bool rendered = false;
    SIZE size{};
    POINT hotspot{};  // The pointer in the window.
    std::vector<HWND> cloaked;
    // The first item's icon or thumbnail, read once per drag (at iconSize
    // pixels): the image is drawn again at each new caption, as the pointer
    // goes over targets, and reading a thumbnail can take a while.
    std::vector<DWORD> iconPixels;
    int iconW = 0;
    int iconH = 0;
    int iconSize = 0;
};

// "Move to %1" with its insert, as the drop target set it.
std::wstring ReadDropDescription(IDataObject* data) {
    static CLIPFORMAT format = static_cast<CLIPFORMAT>(
        RegisterClipboardFormatW(CFSTR_DROPDESCRIPTION));
    FORMATETC fe{format, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM medium{};
    if (!data || FAILED(data->GetData(&fe, &medium)))
        return {};
    std::wstring text;
    if (medium.tymed == TYMED_HGLOBAL && medium.hGlobal &&
        GlobalSize(medium.hGlobal) >= sizeof(DROPDESCRIPTION)) {
        if (auto* desc =
                static_cast<DROPDESCRIPTION*>(GlobalLock(medium.hGlobal))) {
            if (desc->type != DROPIMAGE_INVALID &&
                desc->type != DROPIMAGE_NONE) {
                WCHAR message[MAX_PATH];
                WCHAR insert[MAX_PATH];
                wcsncpy_s(message, desc->szMessage, _TRUNCATE);
                wcsncpy_s(insert, desc->szInsert, _TRUNCATE);
                text = message;
                size_t at = text.find(L"%1");
                if (at != std::wstring::npos)
                    text.replace(at, 2, insert);
            }
            GlobalUnlock(medium.hGlobal);
        }
    }
    ReleaseStgMedium(&medium);
    return text;
}

// Draws the tile (and the caption) into the window, sized to fit.
void RenderDragImage(DragImage* d) {
    float scale = d->scale;
    float tileW = kHomeTileW + 2 * kDragImageMargin;
    float tileH = kHomeTileH + 2 * kDragImageMargin;

    winrt::com_ptr<IDWriteTextLayout> layout;
    float captionW = 0;
    if (!d->caption.empty() && g_dwriteFactory && g_text.status) {
        if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                d->caption.c_str(), static_cast<UINT32>(d->caption.size()),
                g_text.status.get(), 480, kDragCaptionH, layout.put()))) {
            DWRITE_TEXT_METRICS metrics{};
            layout->GetMetrics(&metrics);
            captionW = std::min(480.0f, metrics.width) + 20;
            layout->SetMaxWidth(captionW - 20);
            layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
    }
    float widthDip = std::max(tileW, captionW + 2);
    float heightDip =
        tileH + (layout ? kDragCaptionGap + kDragCaptionH + 2 - kDragImageMargin
                        : 0);
    UINT width = static_cast<UINT>(std::ceil(widthDip * scale));
    UINT height = static_cast<UINT>(std::ceil(heightDip * scale));

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = static_cast<LONG>(width);
    bmi.bmiHeader.biHeight = -static_cast<LONG>(height);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP dib =
        CreateDIBSection(screen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib)
            DeleteObject(dib);
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        return;
    }
    HGDIOBJ old = SelectObject(dc, dib);

    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    bool drawn = false;
    auto props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        96 * scale, 96 * scale);
    RECT bounds{0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
    if (g_d2dFactory &&
        SUCCEEDED(g_d2dFactory->CreateDCRenderTarget(&props, rt.put())) &&
        SUCCEEDED(rt->BindDC(dc, &bounds)) &&
        SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0),
                                            brush.put()))) {
        SetCrispText(rt.get());

        // Read from the item once per drag (or per scale).
        int iconPx = static_cast<int>(std::lround(40 * scale));
        if (d->iconSize != iconPx) {
            d->iconSize = iconPx;
            d->iconPixels.clear();
            winrt::com_ptr<IShellItemImageFactory> imageFactory;
            if (d->first && SUCCEEDED(d->first->QueryInterface(
                                IID_PPV_ARGS(imageFactory.put())))) {
                ReadImageFactoryPixels(imageFactory.get(), iconPx,
                                       SIIGBF_BIGGERSIZEOK, &d->iconPixels,
                                       &d->iconW, &d->iconH);
            }
        }
        winrt::com_ptr<ID2D1Bitmap> icon;
        if (!d->iconPixels.empty()) {
            // A copy: the pixels are changed in place (premultiplied).
            std::vector<DWORD> pixels = d->iconPixels;
            icon = CreateBitmapFromPixels(rt.get(), pixels.data(), d->iconW,
                                          d->iconH);
        }

        Palette palette = GetPalette();
        COLORREF neutral = g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
        auto fill = [&](D2D1_RECT_F rect, D2D1_COLOR_F color, float radius) {
            brush->SetColor(color);
            rt->FillRoundedRectangle(D2D1::RoundedRect(rect, radius, radius),
                                     brush.get());
        };
        auto stroke = [&](D2D1_RECT_F rect, float radius) {
            brush->SetColor(ColorF(neutral, g_darkMode ? 0.12f : 0.1f));
            D2D1_RECT_F inner{rect.left + 0.5f, rect.top + 0.5f,
                              rect.right - 0.5f, rect.bottom - 0.5f};
            rt->DrawRoundedRectangle(D2D1::RoundedRect(inner, radius, radius),
                                     brush.get(), 1);
        };
        float tileLeft = (widthDip - tileW) / 2 + kDragImageMargin;
        D2D1_RECT_F r{tileLeft, kDragImageMargin, tileLeft + kHomeTileW,
                      kDragImageMargin + kHomeTileH};

        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        // Translucent, with the panel color as part of the tile, so it reads
        // on any backdrop.
        rt->PushLayer(D2D1::LayerParameters(D2D1::InfiniteRect(), nullptr,
                                            D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
                                            D2D1::IdentityMatrix(), 0.9f),
                      nullptr);
        fill(r, palette.panel, 8);
        fill(r, palette.selectedFill, 8);
        stroke(r, 8);
        float cx = (r.left + r.right) / 2;
        ID2D1Bitmap* iconBitmap = icon.get();
        if (iconBitmap) {
            D2D1_SIZE_U px = iconBitmap->GetPixelSize();
            float fit = std::min(40.0f / std::max(1u, px.width),
                                 40.0f / std::max(1u, px.height));
            float w = px.width * fit;
            float h = px.height * fit;
            float top = r.top + 12 + (40 - h) / 2;
            rt->DrawBitmap(iconBitmap, {cx - w / 2, top, cx + w / 2, top + h},
                           1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else if (g_text.icon32) {
            brush->SetColor(palette.textSecondary);
            PCWSTR glyph = L"\uE8A5";  // Document.
            rt->DrawText(glyph, 1, g_text.icon32.get(),
                         {cx - 24, r.top + 8, cx + 24, r.top + 56},
                         brush.get());
        }
        if (!d->name.empty() && g_text.tile) {
            brush->SetColor(palette.text);
            rt->DrawText(d->name.c_str(), static_cast<UINT32>(d->name.size()),
                         g_text.tile.get(),
                         {r.left + 6, r.top + 60, r.right - 6, r.top + 82},
                         brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        rt->PopLayer();

        if (d->count > 1 && g_text.tile) {
            WCHAR text[16];
            swprintf_s(text, ARRAYSIZE(text), L"%u", d->count);
            float badgeW = std::max(24.0f, 12.0f + 7.0f * wcslen(text));
            D2D1_RECT_F badge{r.right - badgeW + 10, r.top - 8, r.right + 10,
                              r.top + 12};
            fill(badge, ColorF(SelectionColor(), 1.0f), 10);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
            rt->DrawText(text, static_cast<UINT32>(wcslen(text)),
                         g_text.tile.get(), badge, brush.get(),
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }

        if (layout) {
            float top = r.bottom + kDragCaptionGap;
            float left = (widthDip - captionW) / 2;
            D2D1_RECT_F pill{left, top, left + captionW, top + kDragCaptionH};
            D2D1_COLOR_F back = palette.panel;
            back.a = 0.95f;
            fill(pill, back, 6);
            fill(pill, palette.selectedFill, 6);
            stroke(pill, 6);
            brush->SetColor(palette.text);
            rt->DrawTextLayout({left + 10, top}, layout.get(), brush.get(),
                               D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        drawn = SUCCEEDED(rt->EndDraw());
    }

    if (drawn) {
        float tileCenter = widthDip / 2;
        d->hotspot = {static_cast<LONG>(tileCenter * scale),
                      static_cast<LONG>((kDragImageMargin + 58) * scale)};
        d->size = {static_cast<LONG>(width), static_cast<LONG>(height)};
        POINT cursor{};
        GetCursorPos(&cursor);
        POINT dst{cursor.x - d->hotspot.x, cursor.y - d->hotspot.y};
        POINT src{0, 0};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(d->hWnd, screen, &dst, &d->size, dc, &src, 0,
                            &blend, ULW_ALPHA);
        d->rendered = true;
    }
    SelectObject(dc, old);
    DeleteObject(dib);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
}

void MoveDragImage(DragImage* d) {
    std::wstring caption = ReadDropDescription(d->data.get());
    if (!d->rendered || caption != d->caption) {
        d->caption = std::move(caption);
        RenderDragImage(d);
        if (d->rendered)
            ShowWindow(d->hWnd, SW_SHOWNOACTIVATE);
        return;
    }
    POINT cursor{};
    GetCursorPos(&cursor);
    SetWindowPos(d->hWnd, HWND_TOPMOST, cursor.x - d->hotspot.x,
                 cursor.y - d->hotspot.y, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

void CloakWindow(HWND hWnd, bool cloak) {
    BOOL value = cloak;
    auto set = DwmSetWindowAttribute_Original ? DwmSetWindowAttribute_Original
                                              : DwmSetWindowAttribute;
    set(hWnd, DWMWA_CLOAK, &value, sizeof(value));
}

// Windows' drag image windows of this process.
std::vector<HWND> SystemDragImageWindows() {
    std::vector<HWND> result;
    EnumWindows(
        [](HWND hWnd, LPARAM param) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(hWnd, &pid);
            if (pid == GetCurrentProcessId() &&
                IsWindowClass(hWnd, L"SysDragImage")) {
                reinterpret_cast<std::vector<HWND>*>(param)->push_back(hWnd);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

// Wraps File Explorer's drop source to move the window with the pointer.
class DragImageDropSource final : public IDropSource,
                                  public IDropSourceNotify {
   public:
    DragImageDropSource(IDropSource* inner, DragImage* image)
        : image(image) {
        this->inner.copy_from(inner);
        notify = this->inner.try_as<IDropSourceNotify>();
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IDropSource) {
            *ppv = static_cast<IDropSource*>(this);
            AddRef();
            return S_OK;
        }
        // Answered by the wrapper itself, so that it keeps one identity;
        // only when File Explorer's drop source has it.
        if (riid == __uuidof(IDropSourceNotify)) {
            if (!notify) {
                *ppv = nullptr;
                return E_NOINTERFACE;
            }
            *ppv = static_cast<IDropSourceNotify*>(this);
            AddRef();
            return S_OK;
        }
        // Anything else goes to File Explorer's.
        return inner->QueryInterface(riid, ppv);
    }
    HRESULT STDMETHODCALLTYPE DragEnterTarget(HWND target) override {
        return notify ? notify->DragEnterTarget(target) : S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeaveTarget() override {
        return notify ? notify->DragLeaveTarget() : S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --refs;
        if (!count)
            delete this;
        return count;
    }
    HRESULT STDMETHODCALLTYPE QueryContinueDrag(BOOL escape,
                                                DWORD keys) override {
        if (g_unloading)
            return DRAGDROP_S_CANCEL;
        return inner->QueryContinueDrag(escape, keys);
    }
    HRESULT STDMETHODCALLTYPE GiveFeedback(DWORD effect) override {
        if (image && image->hWnd)
            MoveDragImage(image);
        return inner->GiveFeedback(effect);
    }

    DragImage* image;

   private:
    std::atomic<ULONG> refs{1};
    winrt::com_ptr<IDropSource> inner;
    winrt::com_ptr<IDropSourceNotify> notify;
};

LRESULT CALLBACK DragImageWndProc(HWND hWnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    if (msg == WM_NCHITTEST)
        return HTTRANSPARENT;
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// Registered in Wh_ModInit, unregistered in Wh_ModUninit.
void RegisterDragImageClass() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = DragImageWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.lpszClassName = kDragImageClassName;
    g_dragImageClassRegistered = RegisterClassExW(&wc) != 0;
    if (!g_dragImageClassRegistered)
        Wh_Log(L"RegisterClassEx failed for the drag image: %u",
               GetLastError());
}

// The File Explorer window a drag on this thread starts from, if any.
HWND DragSourceExplorerWindow() {
    HWND hWnd = GetForegroundWindow();
    if (!hWnd ||
        GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId()) {
        return nullptr;
    }
    return IsWindowClass(hWnd, L"CabinetWClass") ? hWnd : nullptr;
}

// Sets the drag up, or returns false to leave it to Windows.
bool BeginDragImage(DragImage* d, IDataObject* data) {
    HWND explorer = DragSourceExplorerWindow();
    if (!explorer)
        return false;
    winrt::com_ptr<IShellItemArray> items;
    DWORD count = 0;
    if (FAILED(SHCreateShellItemArrayFromDataObject(
            data, IID_PPV_ARGS(items.put()))) ||
        FAILED(items->GetCount(&count)) || count == 0 ||
        FAILED(items->GetItemAt(0, d->first.put()))) {
        return false;
    }
    PWSTR display = nullptr;
    if (SUCCEEDED(d->first->GetDisplayName(SIGDN_NORMALDISPLAY, &display)) &&
        display) {
        d->name = display;
        CoTaskMemFree(display);
    }
    d->count = count;
    d->data.copy_from(data);
    UINT dpi = GetDpiForWindow(explorer);
    d->scale = (dpi ? dpi : 96) / 96.0f;

    if (!g_dragImageClassRegistered)
        return false;
    d->hWnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kDragImageClassName, L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!d->hWnd)
        return false;

    g_customDrags++;
    d->cloaked = SystemDragImageWindows();
    for (HWND hWnd : d->cloaked)
        CloakWindow(hWnd, true);
    MoveDragImage(d);
    return true;
}

void EndDragImage(DragImage* d) {
    if (d->hWnd)
        DestroyWindow(d->hWnd);
    d->hWnd = nullptr;
    if (--g_customDrags == 0) {
        for (HWND hWnd : SystemDragImageWindows())
            CloakWindow(hWnd, false);
    }
}

// Called for each new window: one Windows creates for a drag the mod shows.
void OnWindowCreatedForDrag(HWND hWnd) {
    if (g_customDrags > 0 && IsWindowClass(hWnd, L"SysDragImage"))
        CloakWindow(hWnd, true);
}

using DoDragDrop_t = decltype(&DoDragDrop);
DoDragDrop_t DoDragDrop_Original;
HRESULT WINAPI DoDragDrop_Hook(LPDATAOBJECT data,
                               LPDROPSOURCE source,
                               DWORD okEffects,
                               LPDWORD effect) {
    // The drag's loop runs with this hook on the stack (ModalCalls): the
    // wrapped drop source cancels it when the mod unloads.
    ModalCalls::Scope modal(ModalCalls::Kind::Other, nullptr);
    if (g_unloading || !data || !source)
        return DoDragDrop_Original(data, source, okEffects, effect);
    DragImage image;
    bool custom = g_settings.homeStyleDragImage && BeginDragImage(&image, data);
    auto* wrapper = new DragImageDropSource(source, custom ? &image : nullptr);
    HRESULT hr = DoDragDrop_Original(data, wrapper, okEffects, effect);
    wrapper->image = nullptr;
    wrapper->Release();
    if (custom)
        EndDragImage(&image);
    return hr;
}

void PaintBackdropTint(Painter& p) {
    WindowState* s = p.s;
    if (p.palette.tint.a <= 0)
        return;
    // The island draws the tint itself where it has it.
    int tintTop = s->islandTinted  ? s->tabTop
                  : s->tabRowTinted ? s->zoneTop
                                    : 0;
    RECT parts[] = {
        {s->asideW, s->zoneTop, s->panelRight, s->panelTop},
        {0, std::max(AreaTop(s), tintTop), s->asideW, s->clientH},
        {s->panelRight, std::max(AreaTop(s), tintTop), s->clientW,
         s->clientH},
        {s->asideW, s->panelBottom, s->panelRight, s->clientH},
        ToggleZone(s),
    };
    for (auto const& part : parts) {
        RECT r = part;
        r.top = std::max<LONG>(r.top, tintTop);
        if (r.right <= r.left || r.bottom <= r.top)
            continue;
        p.Fill({PxToDip(s, r.left), PxToDip(s, r.top), PxToDip(s, r.right),
                PxToDip(s, r.bottom)},
               p.palette.tint, 0);
    }
}

COLORREF NeutralColor();

////////////////////////////////////////////////////////////////////////////////
// Finder toolbar
//
// Four pills at the right of the tab row: the views; group / sort; share,
// tags and more; search. Drawn by the sidebar window, whose region covers
// them; the input over them is handed to it (InIslandZone).

PCWSTR const kFinderViewGlyphs[] = {L"\uF0E2", L"\uE8FD", L"\uE89A",
                                    L"\uE8B9"};
PCWSTR const kFinderViewTooltips[] = {L"as Icons", L"as List", L"as Columns",
                                      L"as Gallery"};

COLORREF SearchBackColor();

PCWSTR FinderTooltip(int command) {
    if (command >= kCmdFinderView && command < kCmdFinderView + 4)
        return Tr(kFinderViewTooltips[command - kCmdFinderView]);
    switch (command) {
        case kCmdFinderGroup:
            return Tr(L"Group and sort");
        case kCmdFinderShare:
            return Tr(L"Share");
        case kCmdFinderTag:
            return Tr(L"Tags");
        case kCmdFinderMore:
            return Tr(L"More");
        case kCmdFinderSearch:
            return Tr(L"Search");
    }
    return L"";
}

void PaintFinderBar(Painter& p) {
    WindowState* s = p.s;
    if (IsRectEmpty(&s->finderBarRect))
        return;
    D2D1_RECT_F bar = PxRectToDip(s, s->finderBarRect);
    // The overlay hides the tab row's own tint here.
    if (p.palette.tint.a > 0)
        p.Fill(bar, p.palette.tint, 0);

    bool dark = g_darkMode;
    COLORREF neutral = NeutralColor();
    D2D1_COLOR_F pillFill = ColorF(neutral, dark ? 0.07f : 0.05f);
    D2D1_COLOR_F pillBorder = ColorF(neutral, dark ? 0.09f : 0.08f);
    D2D1_COLOR_F activeFill = ColorF(neutral, dark ? 0.16f : 0.12f);
    D2D1_COLOR_F hoverFill = ColorF(neutral, dark ? 0.10f : 0.07f);
    D2D1_COLOR_F pressedFill = ColorF(neutral, dark ? 0.14f : 0.10f);

    float height = bar.bottom - bar.top;
    float radius = height / 2;
    float x = bar.left;
    auto pill = [&](float width) {
        D2D1_RECT_F r{x, bar.top, x + width, bar.bottom};
        p.Fill(r, pillFill, radius);
        p.Stroke(r, pillBorder, radius);
        x += width + 8;
        return r;
    };
    // `left` and `width` within the pill; 1 DIP border and 2 of padding.
    auto button = [&](D2D1_RECT_F const& pillRect, float left, float width,
                      int command, PCWSTR glyph, bool chevron, bool active,
                      bool enabled) {
        D2D1_RECT_F r{pillRect.left + 3 + left, pillRect.top + 3,
                      pillRect.left + 3 + left + width, pillRect.bottom - 3};
        float buttonRadius = (r.bottom - r.top) / 2;
        int hit = enabled ? p.AddHit(r, kHitFinder, command) : -1;
        if (active) {
            p.Fill(r, activeFill, buttonRadius);
        } else if (hit >= 0 && hit == s->hover) {
            p.Fill(r, hit == s->pressed ? pressedFill : hoverFill,
                   buttonRadius);
        }
        D2D1_COLOR_F color = p.palette.text;
        if (!enabled)
            color.a *= 0.35f;
        if (chevron) {
            p.Text(glyph, g_text.icon16.get(),
                   {r.left, r.top, r.right - 12, r.bottom}, color);
            p.Text(L"\uE70D", g_text.chevron.get(),
                   {r.right - 18, r.top + 1, r.right - 4, r.bottom + 1}, color);
        } else {
            p.Text(glyph, g_text.icon16.get(), r, color);
        }
    };

    bool folder = true;
    // 150 + 56 + 128 + 34 with gaps of 8: kFinderBarWidthDip.
    D2D1_RECT_F views = pill(150);
    for (int i = 0; i < 4; i++) {
        button(views, i * 36.0f, 36, kCmdFinderView + i, kFinderViewGlyphs[i],
               false, folder && s->finderView == i, folder);
    }
    D2D1_RECT_F group = pill(56);
    button(group, 0, 50, kCmdFinderGroup, L"\uE8A9", true, false, folder);
    // Tags (Windows has none of its own: shortcut folders, Tags::).
    bool tags = g_tagsEnabled;
    float tagsWidth = tags ? (float)kFinderTagButtonDip : 0.0f;
    D2D1_RECT_F actions = pill(92 + tagsWidth);
    button(actions, 0, 36, kCmdFinderShare, L"\uE72D", false, false,
           folder && s->selectedCount > 0);
    if (tags) {
        button(actions, 36, tagsWidth, kCmdFinderTag, L"\uE8EC", false, false,
               folder && s->selectedCount > 0);
    }
    button(actions, 36 + tagsWidth, 50, kCmdFinderMore, L"\uE712", true,
           false, folder);
    if (!s->searchWindow) {
        D2D1_RECT_F search = pill(kSearchClosedDip);
        button(search, 0, kSearchClosedDip - 6, kCmdFinderSearch, L"\uE721",
               false, false, true);
        return;
    }
    // Open: a field with the magnifier at its left and a focus ring; the
    // edit window of the search field (OpenFinderSearch) lies right of the
    // magnifier, in the same color.
    D2D1_RECT_F field{x, bar.top, x + kSearchOpenDip, bar.bottom};
    p.Fill(field, ColorF(SearchBackColor()), radius);
    D2D1_COLOR_F ring = p.palette.accent;
    ring.a = 1.0f;
    p.Stroke(field, ring, radius);
    p.Stroke({field.left + 1, field.top + 1, field.right - 1,
              field.bottom - 1},
             ring, radius - 1);
    D2D1_RECT_F icon{field.left + 4, field.top, field.left + kSearchIconDip,
                     field.bottom};
    p.AddHit(icon, kHitFinder, kCmdFinderSearch);
    p.Text(L"\uE721", g_text.icon16.get(), icon, p.palette.textSecondary);
}

// The width of the folder's icon shown before its name (the Finder's proxy
// icon), with its gap.
constexpr float kProxyIconDip = 22;

// The folder's name in place of a single tab, in bold. Pressing it and
// moving the mouse moves the window; a click opens the path menu. While the
// The folder's icon shows before the name: dragging the icon drags the
// folder, like the Finder's proxy icon. It is always shown, not only under
// the mouse: forwarded island input doesn't always reach the title's hover.
void PaintFinderTitle(Painter& p) {
    WindowState* s = p.s;
    if (!s->singleTabHidden || IsRectEmpty(&s->finderTitleRect))
        return;
    auto const& format = g_text.finderTitle;
    D2D1_RECT_F r = PxRectToDip(s, s->finderTitleRect);
    // Only where the tab row has no tint of its own: this window is drawn
    // over it, and a second one showed as a darker box behind the name.
    if (p.palette.tint.a > 0 && !s->tabRowTinted && !s->islandTinted)
        p.Fill(r, p.palette.tint, 0);
    std::wstring const& title = s->folderTitle;
    // The icon's hit is always added (empty while it's hidden), so that the
    // hits keep their indices.
    bool proxy = !title.empty() &&
                 r.right - r.left > kProxyIconDip + 40;
    D2D1_RECT_F proxyRect =
        proxy ? D2D1_RECT_F{r.left - 4, r.top, r.left + kProxyIconDip - 2,
                            r.bottom}
              : D2D1_RECT_F{0, 0, 0, 0};
    int proxyHit = p.AddHit(proxyRect, kHitFinderProxy, 0);
    // Under the mouse and pressed: a faint rounded background, like the
    // Finder toolbar's buttons.
    auto highlight = [&](int hitIndex, D2D1_RECT_F rect) {
        COLORREF neutral = NeutralColor();
        bool dark = g_darkMode;
        if (s->pressed == hitIndex)
            p.Fill(rect, ColorF(neutral, dark ? 0.16f : 0.13f), 6);
        else if (s->hover == hitIndex)
            p.Fill(rect, ColorF(neutral, dark ? 0.09f : 0.07f), 6);
    };
    if (proxy)
        highlight(proxyHit, {proxyRect.left + 1, proxyRect.top + 4,
                             proxyRect.right - 1, proxyRect.bottom - 4});
    if (proxy) {
        PCWSTR glyph = !s->pathSegments.empty() && s->pathSegments.back().glyph
                           ? s->pathSegments.back().glyph
                           : L"\uE8B7";
        p.Text(glyph, g_text.icon16.get(),
               {r.left, r.top, r.left + kProxyIconDip - 6, r.bottom},
               FinderBlue());
        r.left += kProxyIconDip;
    }
    // The hit covers the name only; the rest stays a drag area.
    float textWidth = 0;
    winrt::com_ptr<IDWriteTextLayout> layout;
    if (format && !title.empty() &&
        SUCCEEDED(g_dwriteFactory->CreateTextLayout(
            title.c_str(), (UINT32)title.size(), format.get(),
            r.right - r.left, r.bottom - r.top, layout.put()))) {
        DWRITE_TEXT_METRICS metrics{};
        if (SUCCEEDED(layout->GetMetrics(&metrics)))
            textWidth = metrics.widthIncludingTrailingWhitespace;
    }
    D2D1_RECT_F hit{r.left - 6, r.top, std::min(r.left + textWidth + 6,
                                                 r.right),
                    r.bottom};
    int titleHit = p.AddHit(hit, kHitFinderTitle, 0);
    {
        RECT name{};
        if (!title.empty()) {
            float left = proxy ? proxyRect.left : hit.left;
            name = {DipToPx(s, left), DipToPx(s, hit.top),
                    DipToPx(s, hit.right), DipToPx(s, hit.bottom)};
        }
        if (!EqualRect(&name, &s->finderNamePx)) {
            s->finderNamePx = name;
            PostMessageW(s->overlay, kMsgFinderNameMoved, 0, 0);
        }
    }
    if (!title.empty())
        highlight(titleHit, {hit.left, hit.top + 4, hit.right, hit.bottom - 4});
    if (format && !title.empty()) {
        D2D1_COLOR_F color = p.palette.text;
        color.a = g_darkMode ? 0.95f : 0.9f;
        p.Text(title.c_str(), format.get(), r, color);
    }
}

// The Finder tab bar: the tabs share the panel's width, each title centered;
// the active tab has the panel's color, the others are a little lighter
// (darker in light mode), with a line between them. A tab's close button
// shows at its left while the mouse is over it; + at the right end.
void PaintFinderTabBar(Painter& p) {
    WindowState* s = p.s;
    RECT barPx = FinderTabBarRect(s);
    if (IsRectEmpty(&barPx) || s->finderTabs.size() < 2)
        return;
    D2D1_RECT_F bar = PxRectToDip(s, barPx);
    bool dark = g_darkMode;
    COLORREF neutral = NeutralColor();
    D2D1_COLOR_F panel = p.palette.panel;
    D2D1_COLOR_F inactive = ColorF(
        MixColor(PanelColor(), neutral, dark ? 0.06f : 0.05f));
    D2D1_COLOR_F line = ColorF(neutral, dark ? 0.10f : 0.12f);
    D2D1_COLOR_F hover = ColorF(neutral, dark ? 0.05f : 0.04f);

    const float plusW = 30;
    p.Fill(bar, inactive, 0);
    int count = (int)s->finderTabs.size();
    float tabsRight = bar.right - plusW;
    float width = (tabsRight - bar.left) / count;
    // The hovered tab (for its close button).
    int hoverTab = -1;
    if (p.hoverHit && (p.hoverHit->kind == kHitFinderTab ||
                       p.hoverHit->kind == kHitFinderTabClose)) {
        hoverTab = p.hoverHit->index;
    }
    std::vector<int> tabHits(count, -1);
    for (int i = 0; i < count; i++) {
        auto const& tab = s->finderTabs[i];
        D2D1_RECT_F r{bar.left + i * width, bar.top, bar.left + (i + 1) * width,
                      bar.bottom};
        // The close button's hit first, so that it wins over the tab's.
        D2D1_RECT_F close{r.left + 6, r.top + (r.bottom - r.top - 18) / 2,
                          r.left + 24, r.top + (r.bottom - r.top + 18) / 2};
        p.AddHit(close, kHitFinderTabClose, i);
        int hit = p.AddHit(r, kHitFinderTab, i);
        tabHits[i] = hit;
        if (tab.selected)
            p.Fill(r, panel, 0);
        else if (hoverTab == i)
            p.Fill(r, hover, 0);
        if (i > 0)
            p.Fill({r.left, r.top + 6, r.left + 1, r.bottom - 6}, line, 0);
        D2D1_COLOR_F color = tab.selected ? p.palette.text
                                          : p.palette.textSecondary;
        p.Text(tab.title.c_str(), g_text.statusCenter.get(),
               {r.left + 28, r.top, r.right - 28, r.bottom}, color);
        // The close button: always there, faint; clearer on the hovered
        // tab and the active one.
        {
            if (p.hoverHit && p.hoverHit->kind == kHitFinderTabClose &&
                p.hoverHit->index == i)
                p.Fill(close, ColorF(neutral, dark ? 0.14f : 0.12f), 4);
            D2D1_COLOR_F closeColor = p.palette.textSecondary;
            if (hoverTab != i && !tab.selected)
                closeColor.a *= 0.45f;
            p.Text(L"\uE711", g_text.chevron.get(), close, closeColor);
        }
    }
    // The line under the inactive tabs, joining the active one to the
    // panel.
    D2D1_RECT_F plus{tabsRight, bar.top, bar.right, bar.bottom};
    p.AddHit(plus, kHitFinderTabNew, 0);
    if (p.hoverHit && p.hoverHit->kind == kHitFinderTabNew)
        p.Fill(plus, hover, 0);
    p.Fill({plus.left, plus.top + 6, plus.left + 1, plus.bottom - 6}, line, 0);
    p.Text(L"\uE710", g_text.icon12.get(), plus, p.palette.textSecondary);
    p.Fill({bar.left, bar.top, bar.right, bar.top + 1}, line, 0);
}

// The tab bar has the file area's rounded corner while it's shown.
void PaintFinderTabBarRounded(Painter& p) {
    WindowState* s = p.s;
    RECT barPx = FinderTabBarRect(s);
    int corner = IsRectEmpty(&barPx) ? 0 : ContentCornerPx(s);
    winrt::com_ptr<ID2D1Factory> factory;
    winrt::com_ptr<ID2D1RoundedRectangleGeometry> shape;
    winrt::com_ptr<ID2D1Layer> layer;
    if (corner > 0) {
        // Past the bar at the right and the bottom: only its top left corner
        // is round.
        D2D1_RECT_F bar = PxRectToDip(s, barPx);
        float radius = PxToDip(s, corner);
        p.rt->GetFactory(factory.put());
        if (FAILED(factory->CreateRoundedRectangleGeometry(
                D2D1::RoundedRect({bar.left, bar.top, bar.right + radius * 2,
                                   bar.bottom + radius * 2},
                                  radius, radius),
                shape.put())) ||
            FAILED(p.rt->CreateLayer(layer.put()))) {
            layer = nullptr;
        }
    }
    if (layer) {
        p.rt->PushLayer(
            D2D1::LayerParameters(D2D1::InfiniteRect(), shape.get()),
            layer.get());
    }
    PaintFinderTabBar(p);
    if (layer)
        p.rt->PopLayer();
}

void Paint(WindowState* s, HDC hdc, RECT const& paintRect) {
    RECT client;
    GetClientRect(s->overlay, &client);
    if (IsRectEmpty(&client))
        return;
    // Everything is still laid out (the hit list is rebuilt), but Direct2D
    // renders and reads back only the invalid part.
    RECT dirty;
    if (!IntersectRect(&dirty, &client, &paintRect))
        return;
    ULONGLONG startTime = GetTickCount64();

    // The buffer covers the client area (PaintPanelOverGlass indexes its
    // bits in client coordinates), but only the invalid part is cleared:
    // erasing the whole buffer cleared megabytes on every hover change.
    // What lies outside it never reaches the screen: the paint DC is clipped
    // to the update region.
    BP_PAINTPARAMS params{sizeof(params), 0, nullptr, nullptr};
    HDC memDc = nullptr;
    HPAINTBUFFER buffer = BeginBufferedPaint(hdc, &client, BPBF_TOPDOWNDIB,
                                             &params, &memDc);
    if (!buffer)
        return;
    BufferedPaintClear(buffer, &dirty);

    if (!s->rt) {
        // Software: a hardware DC target reads the whole bound area back from
        // the GPU on every paint, which made dragging lag.
        auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_PREMULTIPLIED));
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&properties,
                                                      s->rt.put()))) {
            s->rt = nullptr;
        } else {
            s->rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0, 0),
                                         s->brush.put());
            s->bitmaps.clear();
        }
    }

    if (s->rt && s->brush && SUCCEEDED(s->rt->BindDC(memDc, &dirty))) {
        s->rt->SetDpi(static_cast<float>(s->dpi), static_cast<float>(s->dpi));
        SetCrispText(s->rt.get());
        s->rt->BeginDraw();
        // The target's origin is the dirty rect's corner; keep drawing in
        // client coordinates.
        s->rt->SetTransform(D2D1::Matrix3x2F::Translation(
            -PxToDip(s, dirty.left), -PxToDip(s, dirty.top)));
        s->rt->Clear(D2D1::ColorF(0, 0, 0, 0));

        Painter painter{s, s->rt.get(), s->brush.get(), GetPalette()};
        painter.clip = {PxToDip(s, dirty.left), PxToDip(s, dirty.top),
                        PxToDip(s, dirty.right), PxToDip(s, dirty.bottom)};
        // The pressed and hovered items, found again as the hits are rebuilt
        // (AddHit): their indices can move between two paints (a hit that's
        // only there sometimes), and a click would then be lost.
        auto savedHit = [s](int i) {
            return i >= 0 && i < (int)s->hits.size()
                       ? std::optional<Hit>(s->hits[i])
                       : std::nullopt;
        };
        painter.hoverHit = savedHit(s->hover);
        painter.pressedHit = savedHit(s->pressed);
        s->hover = -1;
        s->pressed = -1;
        s->hits.clear();
        PaintBackdropTint(painter);
        if (s->translucent)
            PaintTranslucentPanel(painter);
        PaintStatusBar(painter);
        PaintFinderBar(painter);
        PaintFinderTitle(painter);
        PaintFinderTabBarRounded(painter);
        if (!IsRectEmpty(&s->toggleRect) && !s->xamlToggle) {
            PaintToggle(painter, {PxToDip(s, s->toggleRect.left),
                                  PxToDip(s, s->toggleRect.top),
                                  PxToDip(s, s->toggleRect.right),
                                  PxToDip(s, s->toggleRect.bottom)});
            if (NavButtonsInTabs(s) && !g_settings.finderToolbar) {
                PaintNavButtonsRow(painter, PxToDip(s, s->tabNavRect.right),
                                   PxToDip(s, s->tabNavRect.top),
                                   PxToDip(s, s->tabNavRect.bottom) -
                                       PxToDip(s, s->tabNavRect.top),
                                   kTabNavButtonW);
            }
        }
        float width = PxToDip(s, s->asideW);
        float top = PxToDip(s, SidebarTop(s));
        float bottom = PxToDip(s, s->clientH);
        if (!s->collapsed)
            PaintSidebarFinder(painter, width, top, bottom);
        else if (!SidebarCanHide(s))
            PaintSidebarRail(painter, width, top, bottom);

        if (s->rt->EndDraw() == D2DERR_RECREATE_TARGET) {
            s->bitmaps.clear();
            s->brush = nullptr;
            s->rt = nullptr;
        }
    }

    if (s->translucent) {
        GdiFlush();
        PaintPanelOverGlass(s, buffer, dirty);
    }
    EndBufferedPaint(buffer, TRUE);
    ULONGLONG elapsed = GetTickCount64() - startTime;
    if (elapsed >= 16) {
        Wh_Log(L"Slow overlay paint: %llu ms for %dx%d", elapsed,
               dirty.right - dirty.left, dirty.bottom - dirty.top);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Sidebar interaction

int HitTest(WindowState* s, LPARAM lParam) {
    float x = PxToDip(s, GET_X_LPARAM(lParam));
    float y = PxToDip(s, GET_Y_LPARAM(lParam));
    for (size_t i = 0; i < s->hits.size(); i++) {
        auto const& r = s->hits[i].rect;
        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom)
            return static_cast<int>(i);
    }
    return -1;
}

void UpdateTooltipRect(WindowState* s);

void ToggleSidebar(WindowState* s) {
    s->collapsed = !s->collapsed;
    Wh_SetIntValue(L"sidebarCollapsed", s->collapsed ? 1 : 0);
    s->scrollY = 0;
    s->hover = -1;
    UpdateHeaderMargins(s);
    Relayout(s);
    // Tabs lined up with the panel follow its new left edge.
    if (g_settings.tabsAlignPanel)
        AlignTabs(s);
    UpdateTooltipRect(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
}

////////////////////////////////////////////////////////////////////////////////
// Reordering favorites by dragging them

// Which favorite a drag would drop the dragged one next to: the nearest
// other favorite, while the pointer is over the favorites.
void UpdateFavoriteDrop(WindowState* s, D2D1_POINT_2F pt) {
    s->favDragPoint = pt;
    s->favDropAnchor = -1;
    auto const& zone = s->favoritesZone;
    if (pt.x < 0 || pt.x >= PxToDip(s, s->asideW) || pt.y < zone.top - 24 ||
        pt.y >= zone.bottom + 24) {
        return;
    }
    bool vertical = FavoritesVertical(s);
    float best = FLT_MAX;
    for (auto const& hit : s->hits) {
        if (hit.kind != kHitFavorite || hit.index < 0 ||
            hit.index >= (int)s->favorites.size() ||
            hit.index == s->favDragIndex || hit.rect.bottom <= hit.rect.top) {
            continue;
        }
        float cx = (hit.rect.left + hit.rect.right) / 2;
        float cy = (hit.rect.top + hit.rect.bottom) / 2;
        float dx = std::max(0.0f, std::abs(pt.x - cx) -
                                      (hit.rect.right - hit.rect.left) / 2);
        float dy = std::max(0.0f, std::abs(pt.y - cy) -
                                      (hit.rect.bottom - hit.rect.top) / 2);
        // Rows count more, so that the end of a row wins over the next row.
        float distance = vertical ? dy : dx + dy * 4;
        if (distance < best) {
            best = distance;
            s->favDropAnchor = hit.index;
            s->favDropAfter = vertical ? pt.y > cy : pt.x > cx;
        }
    }
    // Next to the dragged favorite's own place: nothing would change.
    int target = s->favDropAnchor + (s->favDropAfter ? 1 : 0);
    if (s->favDropAnchor >= 0 &&
        (target == s->favDragIndex || target == s->favDragIndex + 1)) {
        s->favDropAnchor = -1;
    }
}

void InvalidateSidebar(WindowState* s) {
    RECT area{0, 0, s->asideW, s->clientH};
    InvalidateRect(s->overlay, &area, FALSE);
}

// Moves the favorite `from` before or after `anchor`, and stores the order.
void MoveFavorite(WindowState* s, int from, int anchor, bool after) {
    int count = static_cast<int>(s->favorites.size());
    if (from < 0 || from >= count || anchor < 0 || anchor >= count ||
        from == anchor) {
        return;
    }
    SideItem moving = std::move(s->favorites[from]);
    s->favorites.erase(s->favorites.begin() + from);
    if (anchor > from)
        anchor--;
    s->favorites.insert(s->favorites.begin() + anchor + (after ? 1 : 0),
                        std::move(moving));
    std::vector<std::wstring> order;
    for (auto const& item : s->favorites) {
        if (!item.parsing.empty())
            order.push_back(item.parsing);
    }
    SaveFavoriteOrder(std::move(order));
}

void HandleFinderCommand(WindowState* s, int command);
void SendExplorerShortcut(WindowState* s, std::initializer_list<WORD> keys);
void SelectFinderTab(WindowState* s, int index);
void ShowFinderTabMenu(WindowState* s, int index, POINT pt);

// Runs the drive's "Eject" verb, the same one as in its context menu, so
// Windows shows its own message when the drive is in use.
void EjectDrive(WindowState* s, PCIDLIST_ABSOLUTE pidl) {
    winrt::com_ptr<IShellItem> item;
    winrt::com_ptr<IContextMenu> menu;
    HRESULT hr = SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put()));
    if (SUCCEEDED(hr)) {
        hr = item->BindToHandler(nullptr, BHID_SFUIObject,
                                 IID_PPV_ARGS(menu.put()));
    }
    if (SUCCEEDED(hr) && menu) {
        HMENU popup = CreatePopupMenu();
        if (popup)
            menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL);
        CMINVOKECOMMANDINFOEX info{sizeof(info)};
        info.fMask = CMIC_MASK_UNICODE;
        info.hwnd = s->hWnd;
        info.lpVerb = "eject";
        info.lpVerbW = L"eject";
        info.nShow = SW_SHOWNORMAL;
        hr = InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
        if (popup)
            DestroyMenu(popup);
    }
    if (FAILED(hr) || !menu)
        MessageBeep(MB_ICONWARNING);
}

void Activate(WindowState* s, Hit const& hit, bool newWindow, POINT screenPt) {
    switch (hit.kind) {
        case kHitEject:
            if (hit.index < (int)s->drives.size() && s->drives[hit.index].pidl)
                EjectDrive(s, s->drives[hit.index].pidl);
            break;
        case kHitPathSegment:
            if (hit.index < (int)s->pathSegments.size()) {
                // A copy: navigating builds the path bar again.
                std::vector<BYTE> pidl = s->pathSegments[hit.index].pidl;
                Navigate(s, reinterpret_cast<PCIDLIST_ABSOLUTE>(pidl.data()),
                         newWindow);
            }
            break;
        case kHitFavorite:
            if (hit.index < (int)s->favorites.size())
                Navigate(s, s->favorites[hit.index].pidl, newWindow);
            break;
        case kHitDrive:
            if (hit.index < (int)s->drives.size())
                Navigate(s, s->drives[hit.index].pidl, newWindow);
            break;
        case kHitTag:
            Tags::Open(s, hit.index, newWindow);
            break;
        case kHitFavoritesHeader:
            s->favoritesExpanded = !s->favoritesExpanded;
            break;
        case kHitDrivesHeader:
            s->drivesExpanded = !s->drivesExpanded;
            break;
        case kHitThisPcOpen:
            NavigateParsingName(s, L"::{20D04FE0-3AEA-1069-A2D8-08002B30309D}",
                                newWindow);
            break;
        case kHitFinderTitle:
            // Opened once no second click comes (a double-click zooms).
            s->titleClickTime = GetTickCount64();
            GetCursorPos(&s->titleClickPoint);
            SetTimer(s->overlay, kTimerTitleClick, GetDoubleClickTime(),
                     nullptr);
            break;
        case kHitFinderProxy:
            // A moment later, like the name: shown while the click is still
            // being handled, the menu lost the focus and closed at once.
            s->titleClickTime = GetTickCount64();
            GetCursorPos(&s->titleClickPoint);
            SetTimer(s->overlay, kTimerTitleClick, 150, nullptr);
            break;
        case kHitFinderTab:
            SelectFinderTab(s, hit.index);
            break;
        case kHitFinderTabClose:
            // The tab is made the active one, then closed (Ctrl+W).
            SelectFinderTab(s, hit.index);
            PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderCloseTab, 0);
            break;
        case kHitFinderTabNew:
            SendExplorerShortcut(s, {VK_CONTROL, 'T'});
            break;
        case kHitFinderPlace:
            OpenFinderPlace(s, hit.index, newWindow);
            break;
        case kHitToggle:
            ToggleSidebar(s);
            break;
        case kHitNav:
            RunNavCommand(s, hit.index);
            break;
        case kHitFinder:
            // Posted: the menus shouldn't run inside the click.
            PostMessageW(s->overlay, kMsgFinderCommand, hit.index, 0);
            break;
        default:
            break;
    }
    if (s->overlay)
        InvalidateRect(s->overlay, nullptr, FALSE);
}

// Menu-replacing shell extensions (Nilesoft Shell) take over a context menu
// only when its owner window looks like a folder view: a SHELLDLL_DefView
// that answers WM_GETISHELLBROWSER with a browser whose active view reports
// the selection. The sidebar's menus are owned by such a window, made just
// for the menu, which reports the clicked item as the selection.
constexpr UINT kWmGetIShellBrowser = WM_USER + 7;
constexpr WCHAR kMenuOwnerClassName[] = L"SHELLDLL_DefView";
bool g_menuOwnerClassRegistered;

// Lives on the stack while the menu is shown, so references aren't counted.
class MenuOwnerView final : public IShellView, public IFolderView2 {
   public:
    winrt::com_ptr<IShellItem> item;
    winrt::com_ptr<IShellItem> folder;
    HWND hWnd = nullptr;

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IOleWindow) ||
            riid == __uuidof(IShellView)) {
            *ppv = static_cast<IShellView*>(this);
        } else if (riid == __uuidof(IFolderView) ||
                   riid == __uuidof(IFolderView2)) {
            *ppv = static_cast<IFolderView2*>(this);
        } else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        return S_OK;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return 1; }
    IFACEMETHODIMP_(ULONG) Release() override { return 1; }

    // IOleWindow
    IFACEMETHODIMP GetWindow(HWND* phwnd) override {
        if (!phwnd)
            return E_POINTER;
        *phwnd = hWnd;
        return S_OK;
    }
    IFACEMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }

    // IShellView
    IFACEMETHODIMP TranslateAccelerator(MSG*) override { return S_FALSE; }
    IFACEMETHODIMP EnableModeless(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP UIActivate(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP Refresh() override { return E_NOTIMPL; }
    IFACEMETHODIMP CreateViewWindow(IShellView*,
                                    LPCFOLDERSETTINGS,
                                    IShellBrowser*,
                                    RECT*,
                                    HWND*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP DestroyViewWindow() override { return E_NOTIMPL; }
    IFACEMETHODIMP GetCurrentInfo(LPFOLDERSETTINGS) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP AddPropertySheetPages(DWORD,
                                         LPFNSVADDPROPSHEETPAGE,
                                         LPARAM) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SaveViewState() override { return E_NOTIMPL; }
    IFACEMETHODIMP SelectItem(PCUITEMID_CHILD, SVSIF) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetItemObject(UINT, REFIID, void** ppv) override {
        if (ppv)
            *ppv = nullptr;
        return E_NOTIMPL;
    }

    // IFolderView
    IFACEMETHODIMP GetCurrentViewMode(UINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetCurrentViewMode(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetFolder(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        if (!folder)
            return E_FAIL;
        if (riid == __uuidof(IShellItemArray)) {
            return SHCreateShellItemArrayFromShellItem(folder.get(), riid,
                                                       ppv);
        }
        return folder->QueryInterface(riid, ppv);
    }
    IFACEMETHODIMP Item(int, PITEMID_CHILD*) override { return E_NOTIMPL; }
    IFACEMETHODIMP ItemCount(UINT, int* pcItems) override {
        if (!pcItems)
            return E_POINTER;
        *pcItems = 1;
        return S_OK;
    }
    IFACEMETHODIMP Items(UINT, REFIID, void** ppv) override {
        if (ppv)
            *ppv = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSelectionMarkedItem(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetFocusedItem(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetItemPosition(PCUITEMID_CHILD, POINT*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSpacing(POINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetDefaultSpacing(POINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetAutoArrange() override { return S_FALSE; }
    IFACEMETHODIMP SelectItem(int, DWORD) override { return E_NOTIMPL; }
    IFACEMETHODIMP SelectAndPositionItems(UINT,
                                          PCUITEMID_CHILD_ARRAY,
                                          POINT*,
                                          DWORD) override {
        return E_NOTIMPL;
    }

    // IFolderView2
    IFACEMETHODIMP SetGroupBy(REFPROPERTYKEY, BOOL) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetGroupBy(PROPERTYKEY*, BOOL*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetViewProperty(PCUITEMID_CHILD,
                                   REFPROPERTYKEY,
                                   REFPROPVARIANT) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewProperty(PCUITEMID_CHILD,
                                   REFPROPERTYKEY,
                                   PROPVARIANT*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetTileViewProperties(PCUITEMID_CHILD, LPCWSTR) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetExtendedTileViewProperties(PCUITEMID_CHILD,
                                                 LPCWSTR) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetText(FVTEXTTYPE, LPCWSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetCurrentFolderFlags(DWORD, DWORD) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetCurrentFolderFlags(DWORD* pdwFlags) override {
        if (!pdwFlags)
            return E_POINTER;
        *pdwFlags = 0;
        return S_OK;
    }
    IFACEMETHODIMP GetSortColumnCount(int*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetSortColumns(const SORTCOLUMN*, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSortColumns(SORTCOLUMN*, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetItem(int iItem, REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        *ppv = nullptr;
        if (iItem != 0 || !item)
            return E_INVALIDARG;
        return item->QueryInterface(riid, ppv);
    }
    IFACEMETHODIMP GetVisibleItem(int, BOOL, int*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetSelectedItem(int iStart, int* piItem) override {
        if (!piItem)
            return E_POINTER;
        *piItem = -1;
        if (iStart > 0)
            return S_FALSE;
        *piItem = 0;
        return S_OK;
    }
    IFACEMETHODIMP GetSelection(BOOL, IShellItemArray** ppsia) override {
        if (!ppsia)
            return E_POINTER;
        *ppsia = nullptr;
        if (!item)
            return E_FAIL;
        return SHCreateShellItemArrayFromShellItem(item.get(),
                                                   IID_PPV_ARGS(ppsia));
    }
    IFACEMETHODIMP GetSelectionState(PCUITEMID_CHILD, DWORD*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP InvokeVerbOnSelection(LPCSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetViewModeAndIconSize(FOLDERVIEWMODE, int) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewModeAndIconSize(FOLDERVIEWMODE*, int*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetGroupSubsetCount(UINT) override { return E_NOTIMPL; }
    IFACEMETHODIMP GetGroupSubsetCount(UINT*) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetRedraw(BOOL) override { return S_OK; }
    IFACEMETHODIMP IsMoveInSameFolder() override { return S_FALSE; }
    IFACEMETHODIMP DoRename() override { return E_NOTIMPL; }
};

// Also on the stack while the menu is shown. WM_GETISHELLBROWSER hands out
// the pointer without a reference.
class MenuOwnerBrowser final : public IShellBrowser {
   public:
    MenuOwnerView* view = nullptr;
    HWND hWnd = nullptr;

    IFACEMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IOleWindow) ||
            riid == __uuidof(IShellBrowser)) {
            *ppv = static_cast<IShellBrowser*>(this);
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    IFACEMETHODIMP_(ULONG) AddRef() override { return 1; }
    IFACEMETHODIMP_(ULONG) Release() override { return 1; }

    IFACEMETHODIMP GetWindow(HWND* phwnd) override {
        if (!phwnd)
            return E_POINTER;
        *phwnd = hWnd;
        return S_OK;
    }
    IFACEMETHODIMP ContextSensitiveHelp(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP InsertMenusSB(HMENU, LPOLEMENUGROUPWIDTHS) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetMenuSB(HMENU, HOLEMENU, HWND) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP RemoveMenusSB(HMENU) override { return E_NOTIMPL; }
    IFACEMETHODIMP SetStatusTextSB(LPCWSTR) override { return E_NOTIMPL; }
    IFACEMETHODIMP EnableModelessSB(BOOL) override { return E_NOTIMPL; }
    IFACEMETHODIMP TranslateAcceleratorSB(MSG*, WORD) override {
        return S_FALSE;
    }
    IFACEMETHODIMP BrowseObject(PCUIDLIST_RELATIVE, UINT) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetViewStateStream(DWORD, IStream** ppStrm) override {
        if (ppStrm)
            *ppStrm = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP GetControlWindow(UINT, HWND* phwnd) override {
        if (phwnd)
            *phwnd = nullptr;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SendControlMsg(UINT,
                                  UINT,
                                  WPARAM,
                                  LPARAM,
                                  LRESULT* pret) override {
        if (pret)
            *pret = 0;
        return E_NOTIMPL;
    }
    IFACEMETHODIMP QueryActiveShellView(IShellView** ppshv) override {
        if (!ppshv)
            return E_POINTER;
        *ppshv = view;
        return view ? S_OK : E_FAIL;
    }
    IFACEMETHODIMP OnViewWindowActive(IShellView*) override {
        return E_NOTIMPL;
    }
    IFACEMETHODIMP SetToolbarItems(LPTBBUTTONSB, UINT, UINT) override {
        return E_NOTIMPL;
    }
};

struct MenuOwnerData {
    WindowState* s = nullptr;
    MenuOwnerBrowser* browser = nullptr;
};

LRESULT CALLBACK MenuOwnerWndProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)create->lpCreateParams);
    }
    auto* data =
        reinterpret_cast<MenuOwnerData*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    if (!data)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    if (uMsg == kWmGetIShellBrowser) {
        return (LRESULT) static_cast<IShellBrowser*>(data->browser);
    }

    // Owner-drawn items and submenus of the shell menu, like the overlay.
    WindowState* s = data->s;
    if (s && (s->menu3 || s->menu2) &&
        (uMsg == WM_INITMENUPOPUP || uMsg == WM_DRAWITEM ||
         uMsg == WM_MEASUREITEM || uMsg == WM_MENUCHAR)) {
        LRESULT result = 0;
        if (s->menu3 &&
            SUCCEEDED(s->menu3->HandleMenuMsg2(uMsg, wParam, lParam,
                                               &result))) {
            return result;
        }
        if (s->menu2 &&
            SUCCEEDED(s->menu2->HandleMenuMsg(uMsg, wParam, lParam))) {
            return 0;
        }
    }
    if (uMsg == WM_NCDESTROY)
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// Registered in Wh_ModInit (RegisterMenuOwnerClass).
void RegisterMenuOwnerClass() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = MenuOwnerWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.lpszClassName = kMenuOwnerClassName;
    g_menuOwnerClassRegistered = RegisterClassExW(&wc) != 0;
    if (!g_menuOwnerClassRegistered)
        Wh_Log(L"RegisterClassEx failed for the menu owner: %u",
               GetLastError());
}

bool EnsureMenuOwnerClass() {
    return g_menuOwnerClassRegistered;
}

// The context menu of a folder's entry in Quick access, which has "Unpin from
// Quick access" (the folder's own menu always offers "Pin to Quick access").
winrt::com_ptr<IContextMenu> GetQuickAccessEntryMenu(HWND hWnd,
                                                     std::wstring const& parsing) {
    PIDLIST_ABSOLUTE folderPidl = nullptr;
    if (parsing.empty() ||
        FAILED(SHParseDisplayName(
            L"shell:::{3936E9E4-D92C-4EEE-A85A-BC16D5EA0819}", nullptr,
            &folderPidl, 0, nullptr))) {
        return nullptr;
    }
    winrt::com_ptr<IShellFolder> folder;
    winrt::com_ptr<IEnumIDList> enumerator;
    if (SUCCEEDED(SHBindToObject(nullptr, folderPidl, nullptr,
                                 IID_PPV_ARGS(folder.put())))) {
        folder->EnumObjects(nullptr, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
                            enumerator.put());
    }
    winrt::com_ptr<IContextMenu> menu;
    PITEMID_CHILD child = nullptr;
    while (enumerator && !menu && enumerator->Next(1, &child, nullptr) == S_OK) {
        if (PIDLIST_ABSOLUTE pidl = ILCombine(folderPidl, child)) {
            if (_wcsicmp(GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING).c_str(),
                         parsing.c_str()) == 0) {
                PCUITEMID_CHILD constChild = child;
                folder->GetUIObjectOf(hWnd, 1, &constChild,
                                      __uuidof(IContextMenu), nullptr,
                                      menu.put_void());
            }
            ILFree(pidl);
        }
        CoTaskMemFree(child);
    }
    ILFree(folderPidl);
    return menu;
}

// The menu item of a verb, by its canonical name, or 0.
UINT FindVerbCommand(IContextMenu* menu, HMENU popup, UINT first,
                     PCWSTR verb) {
    int count = GetMenuItemCount(popup);
    for (int i = 0; i < count; i++) {
        UINT id = GetMenuItemID(popup, i);
        if (id == (UINT)-1 || id < first)
            continue;
        WCHAR name[128] = L"";
        if (SUCCEEDED(menu->GetCommandString(id - first, GCS_VERBW, nullptr,
                                             reinterpret_cast<LPSTR>(name),
                                             ARRAYSIZE(name))) &&
            _wcsicmp(name, verb) == 0) {
            return id;
        }
    }
    return 0;
}

bool InvokeVerb(IContextMenu* menu, HWND hWnd, PCSTR verb, PCWSTR verbW) {
    HMENU popup = CreatePopupMenu();
    if (popup)
        menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL);
    CMINVOKECOMMANDINFOEX info{sizeof(info)};
    info.fMask = CMIC_MASK_UNICODE;
    info.hwnd = hWnd;
    info.lpVerb = verb;
    info.lpVerbW = verbW;
    info.nShow = SW_SHOWNORMAL;
    HRESULT hr =
        InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    if (popup)
        DestroyMenu(popup);
    return SUCCEEDED(hr);
}

// pinnedParsing: the item is a pinned favorite (its parsing name). Its menu is
// the folder's own, with "Pin to Quick access" turned into "Unpin from Quick
// access" (run on the folder's Quick access entry).
void ShowShellContextMenu(WindowState* s, PCIDLIST_ABSOLUTE pidl, POINT pt,
                          std::wstring pinnedParsing = {}) {
    winrt::com_ptr<IShellFolder> parent;
    PCUITEMID_CHILD child = nullptr;
    if (!pidl ||
        FAILED(SHBindToParent(pidl, IID_PPV_ARGS(parent.put()), &child))) {
        return;
    }
    winrt::com_ptr<IContextMenu> menu;
    if (FAILED(parent->GetUIObjectOf(s->overlay, 1, &child,
                                     __uuidof(IContextMenu), nullptr,
                                     menu.put_void()))) {
        return;
    }
    HWND hWnd = s->hWnd;

    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    if (SUCCEEDED(menu->QueryContextMenu(popup, 0, 1, 0x7FFF, CMF_NORMAL))) {
        UINT unpinCommand = 0;
        winrt::com_ptr<IContextMenu> entryMenu;
        if (!pinnedParsing.empty()) {
            unpinCommand = FindVerbCommand(menu.get(), popup, 1, L"pintohome");
            if (unpinCommand)
                entryMenu = GetQuickAccessEntryMenu(s->overlay, pinnedParsing);
            if (!entryMenu)
                unpinCommand = 0;
        }
        if (unpinCommand) {
            // The entry's own text, so it's in the system's language.
            std::wstring text = Tr(L"Unpin from &Quick access");
            if (HMENU entryPopup = CreatePopupMenu()) {
                if (SUCCEEDED(entryMenu->QueryContextMenu(entryPopup, 0, 1,
                                                          0x7FFF, CMF_NORMAL))) {
                    if (UINT id = FindVerbCommand(entryMenu.get(), entryPopup, 1,
                                                  L"unpinfromhome")) {
                        WCHAR buffer[256] = L"";
                        if (GetMenuStringW(entryPopup, id, buffer,
                                           ARRAYSIZE(buffer), MF_BYCOMMAND) > 0)
                            text = buffer;
                    }
                }
                DestroyMenu(entryPopup);
            }
            ModifyMenuW(popup, unpinCommand, MF_BYCOMMAND | MF_STRING,
                        unpinCommand, text.c_str());
        }
        // The clicked item is the view's selection, in its parent folder.
        MenuOwnerView view;
        MenuOwnerBrowser browser;
        MenuOwnerData data{s, &browser};
        SHCreateItemFromIDList(pidl, IID_PPV_ARGS(view.item.put()));
        if (PIDLIST_ABSOLUTE folderPidl = ILClone(pidl)) {
            if (ILRemoveLastID(folderPidl)) {
                SHCreateItemFromIDList(folderPidl,
                                       IID_PPV_ARGS(view.folder.put()));
            }
            ILFree(folderPidl);
        }
        HWND owner = nullptr;
        if (view.item && view.folder &&
            EnsureMenuOwnerClass()) {
            owner = CreateWindowExW(0, kMenuOwnerClassName, L"", WS_CHILD, 0,
                                    0, 0, 0, s->overlay, nullptr,
                                    GetCurrentModuleHandle(), &data);
        }
        view.hWnd = owner ? owner : s->overlay;
        browser.hWnd = view.hWnd;
        browser.view = &view;

        s->menu2 = menu.try_as<IContextMenu2>();
        s->menu3 = menu.try_as<IContextMenu3>();
        UINT command =
            TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x,
                             pt.y, owner ? owner : s->overlay, nullptr);
        if (owner && IsWindow(owner))
            DestroyWindow(owner);
        // The window may have been detached (the mod unloading) during the
        // menu's loop, which deletes its state.
        s = FindWindowState(hWnd);
        if (!s) {
            DestroyMenu(popup);
            return;
        }
        s->menu2 = nullptr;
        s->menu3 = nullptr;
        if (command && command == unpinCommand) {
            if (!InvokeVerb(entryMenu.get(), s->hWnd, "unpinfromhome",
                            L"unpinfromhome")) {
                Wh_Log(L"Unpinning %s failed", pinnedParsing.c_str());
            }
            PostToAllOverlays(kMsgFavoritesChanged);
        } else if (command) {
            CMINVOKECOMMANDINFOEX info{sizeof(info)};
            info.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
            info.hwnd = s->hWnd;
            info.lpVerb = MAKEINTRESOURCEA(command - 1);
            info.lpVerbW = MAKEINTRESOURCEW(command - 1);
            info.nShow = SW_SHOWNORMAL;
            info.ptInvoke = pt;
            InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
        }
    }
    DestroyMenu(popup);
    // The command may show a dialog (Format, a delete confirmation), during
    // which the window can be detached.
    if ((s = FindWindowState(hWnd)))
        RequestLoad(s, true);
}

// Invalidates a DIP rect, grown by a couple of pixels for the stroke and
// antialiasing.
void InvalidateDipRect(WindowState* s, D2D1_RECT_F r) {
    RECT px{DipToPx(s, r.left) - 3, DipToPx(s, r.top) - 3,
            DipToPx(s, r.right) + 3, DipToPx(s, r.bottom) + 3};
    InvalidateRect(s->overlay, &px, FALSE);
}

std::wstring TooltipText(WindowState* s, Hit const& hit) {
    switch (hit.kind) {
        case kHitToggle:
            return s->collapsed ? Tr(L"Expand sidebar (Ctrl+B)")
                                : Tr(L"Collapse sidebar (Ctrl+B)");
        case kHitNav:
            return hit.index >= 0 && hit.index < 4 ? Tr(kNavTooltips[hit.index])
                                                   : L"";
        case kHitFavorite:
            return hit.index < (int)s->favorites.size()
                       ? s->favorites[hit.index].name
                       : L"";
        case kHitThisPcOpen:
            return Tr(L"Open This PC");
        case kHitIconSlider:
            return Tr(L"Icon size");
        case kHitFinder:
            return FinderTooltip(hit.index);
        case kHitFinderTab:
            return hit.index < (int)s->finderTabs.size()
                       ? s->finderTabs[hit.index].title
                       : L"";
        case kHitFinderTabClose:
            return Tr(L"Close tab (Ctrl+W)");
        case kHitFinderTabNew:
            return Tr(L"New tab (Ctrl+T)");
        case kHitEject:
            return Tr(L"Eject");
        case kHitPathSegment:
            return hit.index < (int)s->pathSegments.size()
                       ? s->pathSegments[hit.index].name
                       : L"";
        default:
            break;
    }
    if (!s->collapsed)
        return L"";
    switch (hit.kind) {
        case kHitDrive:
            return hit.index < (int)s->drives.size()
                       ? s->drives[hit.index].name
                       : L"";
        default:
            return L"";
    }
}

// The tooltip has a single tool which is moved to the hovered item, so that
// each item gets its own delay.
void UpdateTooltipRect(WindowState* s) {
    if (!s->tooltip)
        return;
    SendMessageW(s->tooltip, TTM_POP, 0, 0);
    TTTOOLINFOW info{sizeof(info)};
    info.hwnd = s->overlay;
    info.uId = 1;
    if (s->hover >= 0 && s->hover < (int)s->hits.size()) {
        auto const& r = s->hits[s->hover].rect;
        info.rect = {Scale(s, (int)r.left), Scale(s, (int)r.top),
                     Scale(s, (int)std::ceil(r.right)),
                     Scale(s, (int)std::ceil(r.bottom))};
    }
    SendMessageW(s->tooltip, TTM_NEWTOOLRECTW, 0, (LPARAM)&info);
}

////////////////////////////////////////////////////////////////////////////////
// Accessibility of the sidebar window
//
// The sidebar window draws the Finder sidebar, toolbar, tab bar and path bar
// itself (Direct2D), where File Explorer's own accessible controls are hidden.
// So that screen readers (Narrator, NVDA) and other UI Automation clients
// still find them, the window is a UI Automation provider: each clickable
// item is an element with its name, its place on the screen and the Invoke
// pattern, which clicks it. Every call comes on the window's thread
// (ProviderOptions_UseComThreading), where the hits live. When the window
// goes, its elements are disconnected (Disconnect); unloading waits until
// none is referenced anymore (WaitForProviders).

// An element was invoked (wParam: its HitKind, lParam: its index, and its
// Identity in the high half).
constexpr UINT kMsgAccessibleInvoke = WM_APP + 46;

namespace Accessibility {

using UiaReturnRawElementProvider_t =
    LRESULT(WINAPI*)(HWND, WPARAM, LPARAM, IRawElementProviderSimple*);
using UiaHostProviderFromHwnd_t =
    HRESULT(WINAPI*)(HWND, IRawElementProviderSimple**);
using UiaDisconnectProvider_t = HRESULT(WINAPI*)(IRawElementProviderSimple*);

UiaReturnRawElementProvider_t g_returnProvider;
UiaHostProviderFromHwnd_t g_hostProvider;
UiaDisconnectProvider_t g_disconnectProvider;

// UIAutomationCore.dll, kept loaded once used (File Explorer has it loaded
// anyway). Found at run time, so the mod needs no new library to link.
bool LoadApi() {
    static const bool loaded = [] {
        HMODULE module = LoadLibraryExW(L"UIAutomationCore.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module)
            return false;
        g_returnProvider = reinterpret_cast<UiaReturnRawElementProvider_t>(
            GetProcAddress(module, "UiaReturnRawElementProvider"));
        g_hostProvider = reinterpret_cast<UiaHostProviderFromHwnd_t>(
            GetProcAddress(module, "UiaHostProviderFromHwnd"));
        g_disconnectProvider = reinterpret_cast<UiaDisconnectProvider_t>(
            GetProcAddress(module, "UiaDisconnectProvider"));
        return g_returnProvider && g_hostProvider && g_disconnectProvider;
    }();
    return loaded;
}

// Provider objects alive, waited for when the mod unloads.
std::atomic<int> g_objects;

// The name read for an item: its tooltip, or its label where the sidebar
// shows one. Empty: not an element (the proxy icon, which only drags, and
// the icon size slider, which has no Invoke).
std::wstring AccessibleName(WindowState* s, Hit const& hit) {
    switch (hit.kind) {
        case kHitFinderProxy:
        case kHitIconSlider:
            return L"";
        case kHitFavorite:
            return hit.index >= 0 && hit.index < (int)s->favorites.size()
                       ? s->favorites[hit.index].name
                       : L"";
        case kHitDrive:
            return hit.index >= 0 && hit.index < (int)s->drives.size()
                       ? s->drives[hit.index].name
                       : L"";
        case kHitEject:
            return hit.index >= 0 && hit.index < (int)s->drives.size()
                       ? Tr(L"Eject") + (L" " + s->drives[hit.index].name)
                       : L"";
        case kHitFinderPlace:
            return hit.index >= 0 && hit.index < kFinderPlaceCount
                       ? Tr(kFinderPlaces[hit.index].label)
                       : L"";
        case kHitTag:
            return hit.index >= 0 && hit.index < Tags::kCount
                       ? Tags::Name(hit.index)
                       : L"";
        case kHitFavoritesHeader:
            return Tr(L"Favorites");
        case kHitDrivesHeader:
            return Tr(L"Locations");
        case kHitFinderTitle:
            return s->folderTitle;
        default:
            return TooltipText(s, hit);
    }
}

// The window's state while its window is there.
WindowState* StateOf(HWND overlay) {
    if (!overlay || !IsWindow(overlay))
        return nullptr;
    auto* s = reinterpret_cast<WindowState*>(
        GetWindowLongPtrW(overlay, GWLP_USERDATA));
    return s && s->overlay == overlay ? s : nullptr;
}

struct Entry {
    HitKind kind;
    int index;
    D2D1_RECT_F rect;
};

// The elements, in reading order: top to bottom, then left to right. A kind
// and index drawn twice is one element.
std::vector<Entry> Entries(WindowState* s) {
    std::vector<Entry> entries;
    if (s->accessibleGone)
        return entries;
    for (auto const& hit : s->hits) {
        if (hit.rect.right <= hit.rect.left || hit.rect.bottom <= hit.rect.top)
            continue;
        bool seen = std::any_of(entries.begin(), entries.end(),
                                [&](Entry const& e) {
                                    return e.kind == hit.kind &&
                                           e.index == hit.index;
                                });
        if (seen || AccessibleName(s, hit).empty())
            continue;
        entries.push_back({hit.kind, hit.index, hit.rect});
    }
    std::stable_sort(entries.begin(), entries.end(),
                     [](Entry const& a, Entry const& b) {
                         int ta = (int)std::floor(a.rect.top);
                         int tb = (int)std::floor(b.rect.top);
                         if (ta != tb)
                             return ta < tb;
                         return a.rect.left < b.rect.left;
                     });
    return entries;
}

// What a favorite, a drive or a folder of the path bar is, whatever its place
// in the list (0 for the others, whose place is what they are): an element
// kept by a client doesn't become another item when the list changes.
int Identity(WindowState* s, HitKind kind, int index) {
    std::wstring const* text = nullptr;
    if (kind == kHitFavorite && index >= 0 &&
        index < (int)s->favorites.size()) {
        text = &s->favorites[index].parsing;
    } else if ((kind == kHitDrive || kind == kHitEject) && index >= 0 &&
               index < (int)s->drives.size()) {
        text = &s->drives[index].parsing;
    } else if (kind == kHitPathSegment && index >= 0 &&
               index < (int)s->pathSegments.size()) {
        text = &s->pathSegments[index].name;
    }
    return text ? static_cast<int>(std::hash<std::wstring>()(*text)) : 0;
}

std::optional<Hit> FindHit(WindowState* s, HitKind kind, int index) {
    for (auto const& hit : s->hits) {
        if (hit.kind == kind && hit.index == index)
            return hit;
    }
    return std::nullopt;
}

// A DIP rectangle of the window as screen pixels.
UiaRect ScreenRect(WindowState* s, D2D1_RECT_F const& r) {
    POINT topLeft{DipToPx(s, r.left), DipToPx(s, r.top)};
    POINT bottomRight{DipToPx(s, r.right), DipToPx(s, r.bottom)};
    ClientToScreen(s->overlay, &topLeft);
    ClientToScreen(s->overlay, &bottomRight);
    return {(double)topLeft.x, (double)topLeft.y,
            (double)(bottomRight.x - topLeft.x),
            (double)(bottomRight.y - topLeft.y)};
}

void SetString(VARIANT* v, std::wstring const& text) {
    v->vt = VT_BSTR;
    v->bstrVal = SysAllocStringLen(text.c_str(), (UINT)text.size());
    if (!v->bstrVal)
        v->vt = VT_EMPTY;
}

void SetBool(VARIANT* v, bool value) {
    v->vt = VT_BOOL;
    v->boolVal = value ? VARIANT_TRUE : VARIANT_FALSE;
}

void SetInt(VARIANT* v, int value) {
    v->vt = VT_I4;
    v->lVal = value;
}

struct Root;
Root* RootOf(WindowState* s);
IRawElementProviderFragment* MakeItem(WindowState* s, Entry const& entry);

// One clickable item.
struct Item final : IRawElementProviderSimple,
                    IRawElementProviderFragment,
                    IInvokeProvider {
    std::atomic<ULONG> refs{1};
    // Cleared when the window goes (Disconnect).
    std::atomic<HWND> overlay;
    HitKind kind;
    int index;
    int identity;

    Item(HWND overlay, HitKind kind, int index, int identity);
    ~Item();

    // The window's state and the item's current hit, if both are still there.
    WindowState* Live(Hit* hit) {
        WindowState* s = StateOf(overlay);
        if (!s)
            return nullptr;
        auto found = FindHit(s, kind, index);
        if (!found || Identity(s, kind, index) != identity)
            return nullptr;
        if (hit)
            *hit = *found;
        return s;
    }

    // IUnknown
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** object) override {
        if (!object)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(IRawElementProviderSimple)) {
            *object = static_cast<IRawElementProviderSimple*>(this);
        } else if (riid == __uuidof(IRawElementProviderFragment)) {
            *object = static_cast<IRawElementProviderFragment*>(this);
        } else if (riid == __uuidof(IInvokeProvider)) {
            *object = static_cast<IInvokeProvider*>(this);
        } else {
            *object = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --refs;
        if (count == 0)
            delete this;
        return count;
    }

    // IRawElementProviderSimple
    HRESULT STDMETHODCALLTYPE
    get_ProviderOptions(ProviderOptions* options) override {
        if (!options)
            return E_POINTER;
        *options = static_cast<ProviderOptions>(
            ProviderOptions_ServerSideProvider |
            ProviderOptions_UseComThreading);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID pattern,
                                                 IUnknown** provider) override {
        if (!provider)
            return E_POINTER;
        *provider = nullptr;
        if (pattern == UIA_InvokePatternId) {
            *provider = static_cast<IInvokeProvider*>(this);
            AddRef();
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID property,
                                               VARIANT* value) override {
        if (!value)
            return E_POINTER;
        VariantInit(value);
        Hit hit{};
        WindowState* s = Live(&hit);
        if (!s)
            return UIA_E_ELEMENTNOTAVAILABLE;
        switch (property) {
            case UIA_NamePropertyId:
                SetString(value, AccessibleName(s, hit));
                break;
            case UIA_ControlTypePropertyId:
                SetInt(value, UIA_ButtonControlTypeId);
                break;
            case UIA_AutomationIdPropertyId:
                SetString(value, L"MacOSFinderExplorer." +
                                     std::to_wstring((int)kind) + L"." +
                                     std::to_wstring(index));
                break;
            case UIA_IsEnabledPropertyId:
                SetBool(value, true);
                break;
            case UIA_IsKeyboardFocusablePropertyId:
            case UIA_HasKeyboardFocusPropertyId:
                SetBool(value, false);
                break;
            case UIA_IsOffscreenPropertyId: {
                RECT client;
                GetClientRect(s->overlay, &client);
                RECT r{DipToPx(s, hit.rect.left), DipToPx(s, hit.rect.top),
                       DipToPx(s, hit.rect.right), DipToPx(s, hit.rect.bottom)};
                RECT visible;
                SetBool(value, !IntersectRect(&visible, &r, &client) ||
                                   !IsWindowVisible(s->overlay));
                break;
            }
            default:
                break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    get_HostRawElementProvider(IRawElementProviderSimple** host) override {
        if (!host)
            return E_POINTER;
        *host = nullptr;
        return S_OK;
    }

    // IRawElementProviderFragment
    HRESULT STDMETHODCALLTYPE
    Navigate(NavigateDirection direction,
             IRawElementProviderFragment** result) override;
    HRESULT STDMETHODCALLTYPE GetRuntimeId(SAFEARRAY** id) override {
        if (!id)
            return E_POINTER;
        *id = nullptr;
        int parts[4] = {UiaAppendRuntimeId, (int)kind, index, identity};
        SAFEARRAY* array = SafeArrayCreateVector(VT_I4, 0, 4);
        if (!array)
            return E_OUTOFMEMORY;
        for (LONG i = 0; i < 4; i++)
            SafeArrayPutElement(array, &i, &parts[i]);
        *id = array;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_BoundingRectangle(UiaRect* rect) override {
        if (!rect)
            return E_POINTER;
        *rect = {};
        Hit hit{};
        WindowState* s = Live(&hit);
        if (!s)
            return UIA_E_ELEMENTNOTAVAILABLE;
        *rect = ScreenRect(s, hit.rect);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    GetEmbeddedFragmentRoots(SAFEARRAY** roots) override {
        if (!roots)
            return E_POINTER;
        *roots = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFocus() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE
    get_FragmentRoot(IRawElementProviderFragmentRoot** root) override;

    // IInvokeProvider: the click, posted (Invoke must return at once, and
    // menus shouldn't run inside it).
    HRESULT STDMETHODCALLTYPE Invoke() override {
        WindowState* s = Live(nullptr);
        if (!s)
            return UIA_E_ELEMENTNOTAVAILABLE;
        if (!PostMessageW(s->overlay, kMsgAccessibleInvoke, (WPARAM)kind,
                          static_cast<LPARAM>(
                              (static_cast<UINT64>(
                                   static_cast<UINT32>(identity))
                               << 32) |
                              static_cast<UINT32>(index)))) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        return S_OK;
    }
};

// Live items, so that the window's can be disconnected when it goes.
std::mutex g_itemsMutex;
std::vector<Item*> g_items;

Item::Item(HWND overlay, HitKind kind, int index, int identity)
    : overlay(overlay), kind(kind), index(index), identity(identity) {
    g_objects++;
    std::lock_guard<std::mutex> lock(g_itemsMutex);
    g_items.push_back(this);
}

Item::~Item() {
    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        std::erase(g_items, this);
    }
    g_objects--;
}

IRawElementProviderFragment* MakeItem(WindowState* s, Entry const& entry) {
    return static_cast<IRawElementProviderFragment*>(
        new Item(s->overlay, entry.kind, entry.index,
                 Identity(s, entry.kind, entry.index)));
}

// The window itself: the elements' parent, hosted by the window's own
// provider (its place, its focus).
struct Root final : IRawElementProviderSimple,
                    IRawElementProviderFragment,
                    IRawElementProviderFragmentRoot {
    std::atomic<ULONG> refs{1};
    // Cleared when the window goes (Disconnect).
    std::atomic<HWND> overlay;

    explicit Root(HWND overlay) : overlay(overlay) { g_objects++; }
    ~Root() { g_objects--; }

    // IUnknown
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid,
                                             void** object) override {
        if (!object)
            return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(IRawElementProviderSimple)) {
            *object = static_cast<IRawElementProviderSimple*>(this);
        } else if (riid == __uuidof(IRawElementProviderFragment)) {
            *object = static_cast<IRawElementProviderFragment*>(this);
        } else if (riid == __uuidof(IRawElementProviderFragmentRoot)) {
            *object = static_cast<IRawElementProviderFragmentRoot*>(this);
        } else {
            *object = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = --refs;
        if (count == 0)
            delete this;
        return count;
    }

    // IRawElementProviderSimple
    HRESULT STDMETHODCALLTYPE
    get_ProviderOptions(ProviderOptions* options) override {
        if (!options)
            return E_POINTER;
        *options = static_cast<ProviderOptions>(
            ProviderOptions_ServerSideProvider |
            ProviderOptions_UseComThreading);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPatternProvider(PATTERNID,
                                                 IUnknown** provider) override {
        if (!provider)
            return E_POINTER;
        *provider = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetPropertyValue(PROPERTYID property,
                                               VARIANT* value) override {
        if (!value)
            return E_POINTER;
        VariantInit(value);
        if (!StateOf(overlay))
            return UIA_E_ELEMENTNOTAVAILABLE;
        switch (property) {
            case UIA_NamePropertyId:
                SetString(value, L"Finder");
                break;
            case UIA_ControlTypePropertyId:
                SetInt(value, UIA_PaneControlTypeId);
                break;
            default:
                break;
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    get_HostRawElementProvider(IRawElementProviderSimple** host) override {
        if (!host)
            return E_POINTER;
        *host = nullptr;
        HWND hWnd = overlay;
        if (!hWnd || !g_hostProvider)
            return UIA_E_ELEMENTNOTAVAILABLE;
        return g_hostProvider(hWnd, host);
    }

    // IRawElementProviderFragment
    HRESULT STDMETHODCALLTYPE
    Navigate(NavigateDirection direction,
             IRawElementProviderFragment** result) override {
        if (!result)
            return E_POINTER;
        *result = nullptr;
        WindowState* s = StateOf(overlay);
        if (!s)
            return UIA_E_ELEMENTNOTAVAILABLE;
        if (direction != NavigateDirection_FirstChild &&
            direction != NavigateDirection_LastChild) {
            return S_OK;
        }
        auto entries = Entries(s);
        if (!entries.empty()) {
            *result = MakeItem(s,
                               direction == NavigateDirection_FirstChild
                                   ? entries.front()
                                   : entries.back());
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetRuntimeId(SAFEARRAY** id) override {
        if (!id)
            return E_POINTER;
        // The host's.
        *id = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_BoundingRectangle(UiaRect* rect) override {
        if (!rect)
            return E_POINTER;
        // The host's.
        *rect = {};
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    GetEmbeddedFragmentRoots(SAFEARRAY** roots) override {
        if (!roots)
            return E_POINTER;
        *roots = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE SetFocus() override { return S_OK; }
    HRESULT STDMETHODCALLTYPE
    get_FragmentRoot(IRawElementProviderFragmentRoot** root) override {
        if (!root)
            return E_POINTER;
        *root = static_cast<IRawElementProviderFragmentRoot*>(this);
        AddRef();
        return S_OK;
    }

    // IRawElementProviderFragmentRoot
    HRESULT STDMETHODCALLTYPE
    ElementProviderFromPoint(double x,
                             double y,
                             IRawElementProviderFragment** result) override {
        if (!result)
            return E_POINTER;
        *result = nullptr;
        WindowState* s = StateOf(overlay);
        if (!s)
            return UIA_E_ELEMENTNOTAVAILABLE;
        POINT pt{(LONG)std::lround(x), (LONG)std::lround(y)};
        ScreenToClient(s->overlay, &pt);
        float dx = PxToDip(s, pt.x);
        float dy = PxToDip(s, pt.y);
        for (auto const& entry : Entries(s)) {
            auto const& r = entry.rect;
            if (dx >= r.left && dx < r.right && dy >= r.top && dy < r.bottom) {
                *result = MakeItem(s, entry);
                break;
            }
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE
    GetFocus(IRawElementProviderFragment** result) override {
        if (!result)
            return E_POINTER;
        *result = nullptr;
        return S_OK;
    }
};

HRESULT STDMETHODCALLTYPE
Item::Navigate(NavigateDirection direction,
               IRawElementProviderFragment** result) {
    if (!result)
        return E_POINTER;
    *result = nullptr;
    WindowState* s = Live(nullptr);
    if (!s)
        return UIA_E_ELEMENTNOTAVAILABLE;
    if (direction == NavigateDirection_Parent) {
        if (Root* root = RootOf(s)) {
            *result = static_cast<IRawElementProviderFragment*>(root);
            root->AddRef();
        }
        return S_OK;
    }
    if (direction != NavigateDirection_NextSibling &&
        direction != NavigateDirection_PreviousSibling) {
        return S_OK;
    }
    auto entries = Entries(s);
    for (size_t i = 0; i < entries.size(); i++) {
        if (entries[i].kind != kind || entries[i].index != index)
            continue;
        if (direction == NavigateDirection_NextSibling &&
            i + 1 < entries.size()) {
            *result = MakeItem(s, entries[i + 1]);
        } else if (direction == NavigateDirection_PreviousSibling && i > 0) {
            *result = MakeItem(s, entries[i - 1]);
        }
        break;
    }
    return S_OK;
}

HRESULT STDMETHODCALLTYPE
Item::get_FragmentRoot(IRawElementProviderFragmentRoot** result) {
    if (!result)
        return E_POINTER;
    *result = nullptr;
    WindowState* s = Live(nullptr);
    if (!s)
        return UIA_E_ELEMENTNOTAVAILABLE;
    if (Root* root = RootOf(s)) {
        *result = static_cast<IRawElementProviderFragmentRoot*>(root);
        root->AddRef();
    }
    return S_OK;
}

Root* RootOf(WindowState* s) {
    return s->accessibleRoot;
}

// WM_GETOBJECT on the sidebar window (UiaRootObjectId): its provider, made
// on the first request.
bool HandleGetObject(WindowState* s,
                     HWND hWnd,
                     WPARAM wParam,
                     LPARAM lParam,
                     LRESULT* result) {
    if (static_cast<long>(lParam) != static_cast<long>(UiaRootObjectId) ||
        g_unloading || s->accessibleGone || !LoadApi()) {
        return false;
    }
    if (!s->accessibleRoot)
        s->accessibleRoot = new Root(hWnd);
    *result = g_returnProvider(
        hWnd, wParam, lParam,
        static_cast<IRawElementProviderSimple*>(s->accessibleRoot));
    return true;
}

// The sidebar window goes (WM_DESTROY): UI Automation lets go of its
// elements, which answer that they're gone if still asked.
void Disconnect(WindowState* s, HWND hWnd) {
    // No element is handed out from here on (Entries).
    s->accessibleGone = true;
    Root* root = s->accessibleRoot;
    if (!root)
        return;  // Never asked for: nothing was handed out.
    std::vector<Item*> items;
    {
        std::lock_guard<std::mutex> lock(g_itemsMutex);
        for (Item* item : g_items) {
            if (item->overlay == hWnd) {
                item->AddRef();
                items.push_back(item);
            }
        }
    }
    // The window is cleared after each call: UI Automation asks the elements
    // who they are while it disconnects them.
    auto disconnect = [](IRawElementProviderSimple* provider) {
        HRESULT hr = g_disconnectProvider(provider);
        if (FAILED(hr))
            Wh_Log(L"UiaDisconnectProvider: %08X", (UINT)hr);
    };
    for (Item* item : items) {
        disconnect(static_cast<IRawElementProviderSimple*>(item));
        item->overlay = nullptr;
        item->Release();
    }
    disconnect(static_cast<IRawElementProviderSimple*>(root));
    g_returnProvider(hWnd, 0, 0, nullptr);
    root->overlay = nullptr;
    s->accessibleRoot = nullptr;
    root->Release();
}

// An element's Invoke (kMsgAccessibleInvoke): the item is clicked.
void Invoked(WindowState* s, WPARAM wParam, LPARAM lParam) {
    auto kind = static_cast<HitKind>(wParam);
    int index = static_cast<int>(lParam & 0xFFFFFFFF);
    int identity = static_cast<int>(lParam >> 32);
    auto hit = FindHit(s, kind, index);
    if (!hit || Identity(s, kind, index) != identity)
        return;
    POINT pt{DipToPx(s, (hit->rect.left + hit->rect.right) / 2),
             DipToPx(s, (hit->rect.top + hit->rect.bottom) / 2)};
    ClientToScreen(s->overlay, &pt);
    Activate(s, *hit, false, pt);
}

// Unloading, after every window was detached: the disconnected elements are
// let go by UI Automation on their windows' threads. Waited for without a
// limit: they can't be released anymore once the mod's code is gone.
void WaitForProviders() {
    for (int i = 0; g_objects > 0; i++) {
        if (i % 150 == 149)
            Wh_Log(L"UI Automation still holds %d elements", (int)g_objects);
        Sleep(20);
    }
}

}  // namespace Accessibility

void CreateTooltip(WindowState* s) {
    s->tooltip = CreateWindowExW(
        WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
        WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, CW_USEDEFAULT, s->overlay, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!s->tooltip)
        return;
    if (g_darkMode)
        SetWindowTheme(s->tooltip, L"DarkMode_Explorer", nullptr);
    TTTOOLINFOW info{sizeof(info)};
    info.uFlags = TTF_SUBCLASS;
    info.hwnd = s->overlay;
    info.uId = 1;
    info.lpszText = LPSTR_TEXTCALLBACKW;
    SendMessageW(s->tooltip, TTM_ADDTOOLW, 0, (LPARAM)&info);
}

////////////////////////////////////////////////////////////////////////////////
// XAML part of the sidebar

// The commands of the mod's XAML buttons over File Explorer's header
// (XamlCommand) are defined with the window state.

void OpenFinderSearch(WindowState* s);

void RunXamlCommand(HWND hWnd, int command) {
    if (g_unloading)
        return;
    WindowState* s = FindWindowState(hWnd);
    if (!s)
        return;
    switch (command) {
        case kCmdToggle:
            ToggleSidebar(s);
            break;
        case kCmdFinderTag:
            break;
        default:
            if (command >= kCmdNav && command < kCmdNav + 4) {
                RunNavCommand(s, command - kCmdNav);
            } else if (command >= kCmdWindow && command < kCmdWindow + 3) {
                // Posted: the window shouldn't close or move inside the
                // XAML click.
                WPARAM sysCommand = command == kCmdWindow ? SC_CLOSE
                                    : command == kCmdWindow + 1
                                        ? SC_MINIMIZE
                                    : IsZoomed(hWnd) ? SC_RESTORE
                                                     : SC_MAXIMIZE;
                PostMessageW(hWnd, WM_SYSCOMMAND, sysCommand, 0);
            } else if (command >= kCmdFinderView &&
                       command <= kCmdFinderDrag && s->overlay) {
                PostMessageW(s->overlay, kMsgFinderCommand, command, 0);
            }
            break;
    }
}

COLORREF NeutralColor() {
    return g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0, 0, 0);
}

muxm::SolidColorBrush XamlBrush(COLORREF color, float alpha) {
    return muxm::SolidColorBrush(
        XamlColor(color, static_cast<BYTE>(std::lround(alpha * 255))));
}

muxc::Button MakeXamlButton(WindowState* s,
                            int command,
                            double width,
                            double height,
                            PCWSTR tooltip) {
    muxc::Button button;
    if (width > 0)
        button.Width(width);
    button.Height(height);
    button.Padding(mux::Thickness{0, 0, 0, 0});
    button.CornerRadius(mux::CornerRadius{6, 6, 6, 6});
    button.BorderThickness(mux::Thickness{0, 0, 0, 0});
    auto transparent = XamlBrush(RGB(0, 0, 0), 0);
    auto resources = button.Resources();
    for (PCWSTR key : {L"ButtonBackground", L"ButtonBackgroundDisabled",
                       L"ButtonBorderBrush", L"ButtonBorderBrushPointerOver",
                       L"ButtonBorderBrushPressed",
                       L"ButtonBorderBrushDisabled"}) {
        resources.Insert(winrt::box_value(key), transparent);
    }
    if (tooltip && *tooltip) {
        muxc::ToolTipService::SetToolTip(button, winrt::box_value(tooltip));
        // The button shows a glyph or a colored dot only: this is what
        // screen readers (Narrator, NVDA) read for it.
        mux::Automation::AutomationProperties::SetName(button, tooltip);
    }
    HWND hWnd = s->hWnd;
    auto token = button.Click(
        [hWnd, command](wf::IInspectable const&, mux::RoutedEventArgs const&) {
            RunXamlCommand(hWnd, command);
        });
    s->xamlClicks.push_back({TryMakeWeak(button), token});
    return button;
}

// Disabled buttons are dimmed (their glyph has a brush of its own).
void UpdateTabNavEnabled(WindowState* s) {
    for (int i = 0; i < 4; i++) {
        try {
            auto object = s->tabNavButtons[i].get();
            auto button = object ? object.try_as<muxc::Button>() : nullptr;
            if (!button)
                continue;
            bool enabled = NavEnabled(s, i);
            if (button.IsEnabled() != enabled) {
                button.IsEnabled(enabled);
                button.Opacity(enabled ? 1.0 : 0.35);
            }
        } catch (...) {
        }
    }
}

muxc::FontIcon MakeGlyph(PCWSTR glyph, double size, muxm::Brush const& brush) {
    muxc::FontIcon icon;
    icon.Glyph(glyph);
    icon.FontSize(size);
    if (brush)
        icon.Foreground(brush);
    return icon;
}

// The sidebar button's glyph, like the sidebar window draws it.
mux::UIElement MakeToggleIcon(muxm::Brush const& brush) {
    return MakeGlyph(kToggleGlyph, kToggleGlyphSize, brush);
}

PCWSTR ToggleTooltip(WindowState* s) {
    return s->collapsed ? Tr(L"Expand sidebar (Ctrl+B)")
                        : Tr(L"Collapse sidebar (Ctrl+B)");
}

void RevokeXamlClicks(WindowState* s) {
    for (auto& [weak, token] : s->xamlClicks) {
        try {
            if (auto object = weak.get()) {
                if (auto button = object.try_as<muxc::Button>())
                    button.Click(token);
            }
        } catch (...) {
        }
    }
    s->xamlClicks.clear();
}

// The top of the sidebar lies over File Explorer's XAML island, which takes
// the mouse input there. A transparent XAML element covers that area and
// hands its pointer input to the sidebar window, which draws everything.
enum class ZoneInput { Move, Press, Release, Leave, Wheel };

void ForwardZoneInput(HWND hWnd,
                      mux::UIElement const& root,
                      mux::Input::PointerRoutedEventArgs const& e,
                      ZoneInput kind) {
    if (g_unloading)
        return;
    WindowState* s = FindWindowState(hWnd);
    if (!s || !s->overlay)
        return;
    auto point = e.GetCurrentPoint(root);
    auto position = point.Position();
    auto properties = point.Properties();
    double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1;
    POINT origin{0, s->zoneTop};
    POINT client{origin.x + static_cast<LONG>(std::lround(position.X * scale)),
                 origin.y + static_cast<LONG>(std::lround(position.Y * scale))};

    WPARAM keys = 0;
    if (properties.IsLeftButtonPressed())
        keys |= MK_LBUTTON;
    if (GetKeyState(VK_CONTROL) & 0x8000)
        keys |= MK_CONTROL;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        keys |= MK_SHIFT;

    UINT message = 0;
    WPARAM wParam = keys;
    LPARAM lParam = MAKELPARAM(client.x, client.y);
    using winrt::Microsoft::UI::Input::PointerUpdateKind;
    switch (kind) {
        case ZoneInput::Move:
            message = WM_MOUSEMOVE;
            break;
        case ZoneInput::Press:
            if (properties.IsLeftButtonPressed()) {
                message = WM_LBUTTONDOWN;
                root.CapturePointer(e.Pointer());
            }
            break;
        case ZoneInput::Release:
            switch (properties.PointerUpdateKind()) {
                case PointerUpdateKind::LeftButtonReleased:
                    message = WM_LBUTTONUP;
                    break;
                case PointerUpdateKind::RightButtonReleased:
                    message = WM_RBUTTONUP;
                    break;
                case PointerUpdateKind::MiddleButtonReleased:
                    message = WM_MBUTTONUP;
                    break;
                default:
                    break;
            }
            root.ReleasePointerCapture(e.Pointer());
            break;
        case ZoneInput::Leave:
            message = WM_MOUSELEAVE;
            break;
        case ZoneInput::Wheel: {
            POINT screen = client;
            ClientToScreen(s->hWnd, &screen);
            message = WM_MOUSEWHEEL;
            wParam = MAKEWPARAM(keys, properties.MouseWheelDelta());
            lParam = MAKELPARAM(screen.x, screen.y);
            break;
        }
    }
    if (!message)
        return;
    e.Handled(true);
    // A right click opens a menu, a modal loop: posted, so that it doesn't
    // run inside XAML's own handling of the pointer event.
    if (message == WM_RBUTTONUP) {
        PostMessageW(s->overlay, message, wParam, lParam);
        return;
    }
    t_forwardingInput = true;
    SendMessageW(s->overlay, message, wParam, lParam);
    t_forwardingInput = false;
}

mux::UIElement BuildZoneCatcher(WindowState* s,
                                double width,
                                double height,
                                bool = false) {
    muxc::Grid root;
    root.Width(width);
    root.Height(height);
    // A background makes the whole area take the input.
    root.Background(XamlBrush(RGB(0, 0, 0), 0));

    HWND hWnd = s->hWnd;
    auto weak = winrt::make_weak(root);
    auto handler = [hWnd, weak](ZoneInput kind) {
        return [hWnd, weak, kind](
                   wf::IInspectable const&,
                   mux::Input::PointerRoutedEventArgs const& e) {
            if (auto element = weak.get())
                ForwardZoneInput(hWnd, element, e, kind);
        };
    };
    auto moved = root.PointerMoved(handler(ZoneInput::Move));
    auto pressed = root.PointerPressed(handler(ZoneInput::Press));
    auto released = root.PointerReleased(handler(ZoneInput::Release));
    auto exited = root.PointerExited(handler(ZoneInput::Leave));
    auto wheel = root.PointerWheelChanged(handler(ZoneInput::Wheel));
    s->xamlRevokers.push_back([weak, moved, pressed, released, exited, wheel]() {
        if (auto element = weak.get()) {
            element.PointerMoved(moved);
            element.PointerPressed(pressed);
            element.PointerReleased(released);
            element.PointerExited(exited);
            element.PointerWheelChanged(wheel);
        }
    });
    return root;
}

void ClosePopup(muxc::Primitives::Popup& popup) {
    if (!popup)
        return;
    try {
        popup.IsOpen(false);
        popup.Child(nullptr);
    } catch (...) {
    }
    popup = nullptr;
}

void TeardownXamlSidebar(WindowState* s) {
    RevokeXamlClicks(s);
    for (auto& revoke : s->xamlRevokers) {
        try {
            revoke();
        } catch (...) {
        }
    }
    s->xamlRevokers.clear();
    ClosePopup(s->zonePopup);
    ClosePopup(s->togglePopup);
    ClosePopup(s->tabNavPopup);
    for (auto& weak : s->tabNavButtons)
        weak = nullptr;
    ClosePopup(s->rightPopup);
    ClosePopup(s->trafficPopup);
    ClosePopup(s->finderBarPopup);
    ClosePopup(s->finderTitlePopup);
    for (auto& weak : s->trafficGlyphs)
        weak = nullptr;
    for (auto& weak : s->finderViewButtons)
        weak = nullptr;
    s->finderShareButton = nullptr;
    s->finderTagButton = nullptr;
    s->finderSearchBox = nullptr;
    s->finderTitleText = nullptr;
    s->finderTitleIcon = nullptr;
    s->finderShownView = -2;
    s->finderShownSel = -1;
    s->finderShownTitle.clear();
    s->singleTabHidden = false;
    s->tabRightMargin = 0;
    s->tabViewBaseKnown = false;
    s->tabRowShift = 0;
    s->finderTabs.clear();
    s->finderTabItems.clear();
    s->tabBarPx = 0;
    SetFinderPassthrough(s, {});
    SetTitlePassthrough(s, {});
    SetTitleCaption(s, {});
    s->xamlKey.clear();
    s->xamlZone = false;
    s->xamlFavHeader = false;
    s->xamlToggle = false;
}

muxc::Primitives::Popup EnsurePopup(muxc::Primitives::Popup& popup,
                                    mux::XamlRoot const& xamlRoot) {
    if (!popup) {
        popup = muxc::Primitives::Popup();
        popup.XamlRoot(xamlRoot);
        popup.IsLightDismissEnabled(false);
    }
    return popup;
}

////////////////////////////////////////////////////////////////////////////////
// Finder look: the macOS window buttons, the Finder toolbar and the folder's
// name in place of a single tab. They're XAML elements over File Explorer's
// tab row, like the sidebar button.

// Back and forward in one pill, like the Finder's: thin chevrons and a
// divider between them. Disabled ones are dimmed (UpdateTabNavEnabled).
mux::UIElement BuildFinderNavPill(WindowState* s, double height) {
    double inner = height - 6;
    muxc::StackPanel row;
    row.Orientation(muxc::Orientation::Horizontal);
    row.VerticalAlignment(mux::VerticalAlignment::Center);
    static PCWSTR const glyphs[2] = {L"\uE76B", L"\uE76C"};
    auto glyphBrush = XamlBrush(NeutralColor(), g_darkMode ? 0.9f : 0.8f);
    for (int i = 0; i < 2; i++) {
        if (i == 1) {
            muxc::Border divider;
            divider.Width(1);
            divider.Height(inner - 10);
            divider.VerticalAlignment(mux::VerticalAlignment::Center);
            divider.Background(
                XamlBrush(NeutralColor(), g_darkMode ? 0.16f : 0.14f));
            divider.IsHitTestVisible(false);
            row.Children().Append(divider);
        }
        auto button = MakeXamlButton(s, kCmdNav + i, kFinderNavButtonDip,
                                     inner, Tr(kNavTooltips[i]));
        button.MinWidth(0);
        button.MinHeight(0);
        // Rounded on the pill's outer side only.
        double r = inner / 2;
        button.CornerRadius(i == 0 ? mux::CornerRadius{r, 0, 0, r}
                                   : mux::CornerRadius{0, r, r, 0});
        button.Content(MakeGlyph(glyphs[i], 13, glyphBrush));
        row.Children().Append(button);
        s->tabNavButtons[i] = TryMakeWeak(button);
    }
    s->tabNavButtons[2] = nullptr;
    s->tabNavButtons[3] = nullptr;

    muxc::Border pill;
    pill.Height(height);
    pill.CornerRadius(mux::CornerRadius{height / 2, height / 2, height / 2,
                                        height / 2});
    pill.Padding(mux::Thickness{2, 2, 2, 2});
    pill.BorderThickness(mux::Thickness{1, 1, 1, 1});
    pill.Background(XamlBrush(NeutralColor(), g_darkMode ? 0.07f : 0.05f));
    pill.BorderBrush(XamlBrush(NeutralColor(), g_darkMode ? 0.09f : 0.08f));
    pill.Child(row);
    return pill;
}

// Red, yellow and green: close, minimize and maximize. Their symbols show
// while the mouse is over the three, like in macOS.
mux::UIElement BuildTrafficLights(WindowState* s, double height) {
    static COLORREF const colors[3] = {RGB(0xFF, 0x5F, 0x57),
                                       RGB(0xFE, 0xBC, 0x2E),
                                       RGB(0x28, 0xC8, 0x40)};
    static COLORREF const pressedColors[3] = {RGB(0xBF, 0x47, 0x42),
                                              RGB(0xBF, 0x8D, 0x22),
                                              RGB(0x1E, 0x96, 0x30)};
    static PCWSTR const glyphs[3] = {L"\uE8BB", L"\uE921", L"\uE740"};
    static PCWSTR const tooltips[3] = {L"Close", L"Minimize", L"Maximize"};

    muxc::StackPanel row;
    row.Orientation(muxc::Orientation::Horizontal);
    row.Spacing(kTrafficGapDip);
    row.Height(height);
    // A background makes the gaps take the mouse too.
    row.Background(XamlBrush(RGB(0, 0, 0), 0));
    for (int i = 0; i < 3; i++) {
        double d = kTrafficDotDip;
        auto button = MakeXamlButton(s, kCmdWindow + i, d, d, Tr(tooltips[i]));
        button.MinWidth(0);
        button.MinHeight(0);
        button.CornerRadius(mux::CornerRadius{d / 2, d / 2, d / 2, d / 2});
        button.VerticalAlignment(mux::VerticalAlignment::Center);
        auto fill = XamlBrush(colors[i], 1.0f);
        auto resources = button.Resources();
        resources.Insert(winrt::box_value(L"ButtonBackgroundPointerOver"),
                         fill);
        resources.Insert(winrt::box_value(L"ButtonBackgroundPressed"),
                         XamlBrush(pressedColors[i], 1.0f));
        button.Background(fill);
        auto glyph =
            MakeGlyph(glyphs[i], 7, XamlBrush(RGB(0x40, 0x10, 0x08), 0.8f));
        glyph.Opacity(0);
        button.Content(glyph);
        s->trafficGlyphs[i] = TryMakeWeak(glyph);
        row.Children().Append(button);
    }

    HWND hWnd = s->hWnd;
    auto showGlyphs = [hWnd](double opacity) {
        WindowState* s = FindWindowState(hWnd);
        if (!s)
            return;
        for (auto& weak : s->trafficGlyphs) {
            auto object = weak.get();
            if (auto glyph = object ? object.try_as<mux::UIElement>() : nullptr)
                glyph.Opacity(opacity);
        }
    };
    auto weakRow = winrt::make_weak(row);
    auto entered = row.PointerEntered(
        [showGlyphs](wf::IInspectable const&,
                     mux::Input::PointerRoutedEventArgs const&) {
            showGlyphs(1.0);
        });
    auto exited = row.PointerExited(
        [showGlyphs](wf::IInspectable const&,
                     mux::Input::PointerRoutedEventArgs const&) {
            showGlyphs(0.0);
        });
    s->xamlRevokers.push_back([weakRow, entered, exited]() {
        if (auto element = weakRow.get()) {
            element.PointerEntered(entered);
            element.PointerExited(exited);
        }
    });
    return row;
}

// The folder's name in place of a single tab. Pressing it moves the window,
// a double-click maximizes it, like a title bar.
// The title's icon: a folder.
PCWSTR FinderTitleGlyph(WindowState*) {
    return L"\uE8D5";
}

// Hides the tab row's tab and new tab button while there's a single tab.
void UpdateSingleTab(WindowState* s) {
    try {
        auto object = s->tabList.get();
        auto tabList = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        bool hide = false;
        if (tabList && g_settings.hideSingleTab &&
            !IsRectEmpty(&s->finderTitleRect)) {
            size_t count = 0;
            if (auto listView = tabList.try_as<muxc::ListView>()) {
                count = listView.Items().Size();
            } else {
                std::vector<muxc::TabViewItem> items;
                FindTabItems(tabList, items);
                count = items.size();
            }
            // With the Finder tab bar, File Explorer's tabs are never shown.
            hide = count == 1 || (g_settings.finderTabBar && count > 0);
        }
        if (!hide && !s->singleTabHidden)
            return;
        auto apply = [s, hide](mux::UIElement const& element) {
            if (!element)
                return;
            double opacity = hide ? 0.0 : 1.0;
            if (element.Opacity() != opacity) {
                SaveAndSet(s, element, mux::UIElement::OpacityProperty(),
                           winrt::box_value(opacity));
            }
            if (element.IsHitTestVisible() == hide) {
                SaveAndSet(s, element,
                           mux::UIElement::IsHitTestVisibleProperty(),
                           winrt::box_value(!hide));
            }
        };
        apply(tabList);
        auto addObject = s->addButton.get();
        apply(addObject ? addObject.try_as<mux::UIElement>() : nullptr);
        if (s->singleTabHidden != hide && s->overlay) {
            s->singleTabHidden = hide;
            UpdateRegion(s);
            InvalidateRect(s->overlay, nullptr, FALSE);
        }
        s->singleTabHidden = hide;
    } catch (...) {
    }
}

// The toolbar's current view, the share button (only with a selection) and
// the folder's name.
void UpdateFinderBarVisual(WindowState* s) {
    try {
        int view = s->finderView;
        if (view != s->finderShownView) {
            for (int i = 0; i < 4; i++) {
                auto object = s->finderViewButtons[i].get();
                auto button = object ? object.try_as<muxc::Button>() : nullptr;
                if (!button)
                    continue;
                if (i == view) {
                    button.Background(XamlBrush(NeutralColor(),
                                                g_darkMode ? 0.16f : 0.12f));
                } else {
                    button.ClearValue(muxc::Control::BackgroundProperty());
                }
            }
            s->finderShownView = view;
        }
        int selection = s->selectedCount > 0 ? 1 : 0;
        if (selection != s->finderShownSel) {
            if (auto object = s->finderShareButton.get()) {
                if (auto button = object.try_as<muxc::Button>()) {
                    button.IsEnabled(selection != 0);
                    button.Opacity(selection ? 1.0 : 0.35);
                }
            }
            // Tags, like Share, are for the selected items.
            if (auto object = s->finderTagButton.get()) {
                if (auto button = object.try_as<muxc::Button>()) {
                    button.IsEnabled(selection != 0);
                    button.Opacity(selection ? 1.0 : 0.35);
                }
            }
            s->finderShownSel = selection;
        }
        std::wstring const& title = s->folderTitle;
        if (title != s->finderShownTitle) {
            if (auto object = s->finderTitleText.get()) {
                if (auto text = object.try_as<muxc::TextBlock>()) {
                    text.Text(title);
                    s->finderShownTitle = title;
                }
            }
            if (auto object = s->finderTitleIcon.get()) {
                if (auto icon = object.try_as<muxc::FontIcon>())
                    icon.Glyph(FinderTitleGlyph(s));
            }
        }
    } catch (...) {
    }
}

// The title of a tab item: its header, or the first text in it.
std::wstring TabItemTitle(muxc::TabViewItem const& item) {
    try {
        auto header = item.Header();
        if (header) {
            if (auto text = header.try_as<wf::IPropertyValue>()) {
                if (text.Type() == wf::PropertyType::String)
                    return std::wstring(text.GetString());
            }
        }
        std::vector<mux::DependencyObject> stack{item};
        int visited = 0;
        while (!stack.empty() && visited++ < 400) {
            auto node = stack.back();
            stack.pop_back();
            if (auto block = node.try_as<muxc::TextBlock>()) {
                std::wstring text(block.Text());
                if (!text.empty())
                    return text;
            }
            int count = muxm::VisualTreeHelper::GetChildrenCount(node);
            for (int i = count - 1; i >= 0; i--)
                stack.push_back(muxm::VisualTreeHelper::GetChild(node, i));
        }
    } catch (...) {
    }
    return {};
}

// The Finder tab bar: File Explorer's tabs read from its tab list. Shown with
// two or more tabs; laid out again when it appears or goes away.
void UpdateFinderTabs(WindowState* s) {
    std::vector<WindowState::FinderTab> tabs;
    std::vector<winrt::weak_ref<wf::IInspectable>> items;
    if (g_settings.finderTabBar && g_settings.finderToolbar) {
        try {
            auto object = s->tabList.get();
            auto tabList = object ? object.try_as<mux::FrameworkElement>()
                                  : nullptr;
            std::vector<muxc::TabViewItem> found;
            // The tab list's own items, in order: its containers of closed
            // tabs can stay in the tree for a while (recycled), and would be
            // found as tabs.
            auto listView = tabList ? tabList.try_as<muxc::ListView>()
                                    : nullptr;
            if (listView) {
                uint32_t count = listView.Items().Size();
                for (uint32_t i = 0; i < count; i++) {
                    auto container = listView.ContainerFromIndex(i);
                    auto item = container
                                    ? container.try_as<muxc::TabViewItem>()
                                    : nullptr;
                    // Tabs added as items are their own containers.
                    if (!item)
                        item = listView.Items().GetAt(i)
                                   .try_as<muxc::TabViewItem>();
                    if (item)
                        found.push_back(item);
                }
            } else if (tabList) {
                std::vector<muxc::TabViewItem> all;
                FindTabItems(tabList, all);
                for (auto const& item : all) {
                    if (item.Visibility() == mux::Visibility::Visible &&
                        item.ActualWidth() > 1) {
                        found.push_back(item);
                    }
                }
            }
            for (auto const& item : found) {
                WindowState::FinderTab tab;
                tab.title = TabItemTitle(item);
                tab.selected = item.IsSelected();
                tabs.push_back(std::move(tab));
                items.push_back(TryMakeWeak(item));
            }
        } catch (...) {
        }
    }
    bool changed = tabs.size() != s->finderTabs.size();
    for (size_t i = 0; !changed && i < tabs.size(); i++) {
        changed = tabs[i].title != s->finderTabs[i].title ||
                  tabs[i].selected != s->finderTabs[i].selected;
    }
    s->finderTabItems = std::move(items);
    int barPx = tabs.size() >= 2 ? Scale(s, kFinderTabBarDip) : 0;
    if (!changed && barPx == s->tabBarPx)
        return;
    s->finderTabs = std::move(tabs);
    if (barPx != s->tabBarPx) {
        s->tabBarPx = barPx;
        if (s->overlay)
            PostMessageW(s->overlay, kMsgFinderRelayout, 0, 0);
    }
    if (s->overlay)
        InvalidateRect(s->overlay, nullptr, FALSE);
}

// A tab of the bar clicked: File Explorer's tab selected.
void SelectFinderTab(WindowState* s, int index) {
    if (index < 0 || index >= (int)s->finderTabItems.size())
        return;
    try {
        auto object = s->finderTabItems[index].get();
        if (auto item = object ? object.try_as<muxc::TabViewItem>() : nullptr)
            item.IsSelected(true);
    } catch (...) {
    }
}

// The tabs sit lower than the middle of the tab list: moved (a render
// transform, which leaves the layout alone) until their rounded backgrounds
// are centered on it, like the pills and buttons of the row. The new tab
// button follows them (AlignAddButton).
void AlignFinderTabs(WindowState* s) {
    // "Tabs vertical offset": a fixed move, no measuring.
    double shift = g_settings.finderToolbar ? g_settings.tabsOffset : 0;
    if (shift == s->tabRowShift)
        return;
    try {
        auto object = s->tabList.get();
        auto tabList = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        if (!tabList)
            return;
        muxm::TranslateTransform transform;
        transform.Y(shift);
        SaveAndSet(s, tabList, mux::UIElement::RenderTransformProperty(),
                   transform);
        s->tabRowShift = shift;
    } catch (...) {
    }
}

void UpdateFinderXaml(WindowState* s,
                      mux::XamlRoot const& xamlRoot,
                      RECT const& islandRect,
                      double scale,
                      bool rebuild) {
    auto dip = [scale](int px) { return px / scale; };
    if (rebuild) {
        s->finderShownView = -2;
        s->finderShownSel = -1;
    }

    // The macOS window buttons.
    if (!IsRectEmpty(&s->trafficRect)) {
        auto popup = EnsurePopup(s->trafficPopup, xamlRoot);
        if (rebuild || !popup.Child()) {
            popup.Child(BuildTrafficLights(
                s, dip(s->trafficRect.bottom - s->trafficRect.top)));
        }
        popup.HorizontalOffset(dip(s->trafficRect.left - islandRect.left));
        popup.VerticalOffset(dip(s->trafficRect.top - islandRect.top));
        if (!popup.IsOpen())
            popup.IsOpen(true);
    } else {
        ClosePopup(s->trafficPopup);
        for (auto& weak : s->trafficGlyphs)
            weak = nullptr;
    }

    // The Finder toolbar is drawn by the sidebar window (PaintFinderBar);
    // the tabs keep clear of it.
    double margin = 0;
    ClosePopup(s->finderBarPopup);
    SetFinderPassthrough(s, {});
    if (!IsRectEmpty(&s->finderBarRect))
        margin = std::round(PxToDip(s, s->finderBarRect.right -
                                           s->finderBarRect.left)) +
                 12;
    if (margin != s->tabRightMargin) {
        auto object = s->tabList.get();
        auto tabList =
            object ? object.try_as<mux::FrameworkElement>() : nullptr;
        mux::DependencyObject node = tabList;
        muxc::TabView tabView{nullptr};
        while (node && !tabView) {
            node = muxm::VisualTreeHelper::GetParent(node);
            tabView = node ? node.try_as<muxc::TabView>() : nullptr;
        }
        if (tabView) {
            if (!s->tabViewBaseKnown) {
                s->tabViewBase = tabView.Margin();
                s->tabViewBaseKnown = true;
            }
            mux::Thickness thickness = s->tabViewBase;
            thickness.Right += margin;
            SaveAndSet(s, tabView, mux::FrameworkElement::MarginProperty(),
                       winrt::box_value(thickness));
            s->tabRightMargin = margin;
        }
    }

    AlignFinderTabs(s);
    // Reading the tabs walks each one's XAML tree: at most every 150 ms,
    // not at every layout (many a second while the window is resized). The
    // tick, every 300 ms, catches what a skipped call would have seen.
    ULONGLONG tabsNow = GetTickCount64();
    if (tabsNow - s->finderTabsReadAt >= 150) {
        s->finderTabsReadAt = tabsNow;
        UpdateFinderTabs(s);
    }

    // The folder's name in place of a single tab.
    UpdateSingleTab(s);
    SetTitlePassthrough(s, s->singleTabHidden ? FinderNameRect(s) : RECT{});
    SetTitleCaption(s, TitleCaptionRect(s));
    // The name is drawn by the sidebar window (PaintFinderTitle).
    ClosePopup(s->finderTitlePopup);
    s->finderTitleText = nullptr;
    s->finderTitleIcon = nullptr;
    s->finderShownTitle.clear();

    UpdateFinderBarVisual(s);
}

void UpdateXamlSidebar(WindowState* s) {
    if (!s->headerApplied || g_unloading) {
        if (s->zonePopup || s->togglePopup || s->tabNavPopup ||
            s->rightPopup ||
            s->trafficPopup || s->finderBarPopup || s->finderTitlePopup ||
            !IsRectEmpty(&s->finderPassthrough) ||
            !IsRectEmpty(&s->titlePassthrough) ||
            !IsRectEmpty(&s->titleCaption))
            TeardownXamlSidebar(s);
        return;
    }

    try {
        auto object = s->navBar.get();
        auto navBar = object ? object.try_as<mux::FrameworkElement>() : nullptr;
        auto xamlRoot = navBar ? navBar.XamlRoot() : nullptr;
        HWND island = FindIsland(s->hWnd);
        if (!xamlRoot || !island) {
            TeardownXamlSidebar(s);
            return;
        }
        double scale = xamlRoot.RasterizationScale();
        RECT islandRect = GetChildRectInParent(island);
        auto dip = [scale](int px) { return px / scale; };

        bool toggleInZone = IsRectEmpty(&s->toggleRect);
        double zoneHeight = dip(s->tabTop - s->zoneTop);
        double needed = s->collapsed ? 6 + (toggleInZone ? 40 : 0) + 36 + 13
                                     : 6 + 34 + 13;
        bool zone = s->zoneTop < s->tabTop && zoneHeight >= 1 && needed > 0;
        bool favHeader = zone && !s->collapsed && g_settings.showFavorites &&
                         g_settings.showFavoritesLabel &&
                         zoneHeight >= needed + 30;
        bool toggle = !IsRectEmpty(&s->toggleRect);
        // The elements are rebuilt when the tint changes.
        BackdropTintColor tintColor = BackdropTint();

        WCHAR key[200];
        swprintf_s(key, ARRAYSIZE(key),
                   L"%d%d%d%d%d%d%d%d|%d|%d|%d|%d|%06X|%d%d%d|%d|%d",
                   zone, favHeader, toggle, toggleInZone, s->collapsed,
                   NavButtonsInSidebar(s), NavButtonsInTabs(s),
                   g_darkMode.load(),
                   (int)dip(s->asideW), (int)zoneHeight,
                   (int)dip(s->clientW - s->panelRight),
                   (int)std::lround(tintColor.alpha * 100),
                   (UINT)tintColor.color, !IsRectEmpty(&s->trafficRect),
                   !IsRectEmpty(&s->finderBarRect),
                   !IsRectEmpty(&s->finderTitleRect),
                   (int)dip(s->finderBarRect.bottom - s->finderBarRect.top),
                   (int)dip(s->finderTitleRect.bottom -
                            s->finderTitleRect.top));
        bool rebuild = s->xamlKey != key;
        if (rebuild) {
            RevokeXamlClicks(s);
            for (auto& revoke : s->xamlRevokers) {
                try {
                    revoke();
                } catch (...) {
                }
            }
            s->xamlRevokers.clear();
            s->xamlKey = key;
        }

        // The top of the sidebar.
        if (zone) {
            auto popup = EnsurePopup(s->zonePopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                popup.Child(
                    BuildZoneCatcher(s, dip(s->asideW), zoneHeight));
            }
            popup.HorizontalOffset(dip(0 - islandRect.left));
            popup.VerticalOffset(dip(s->zoneTop - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->zonePopup);
        }

        ClosePopup(s->rightPopup);

        // The sidebar button in the tab row.
        if (toggle) {
            auto popup = EnsurePopup(s->togglePopup, xamlRoot);
            if (rebuild || !popup.Child()) {
                double size = dip(s->toggleRect.right - s->toggleRect.left);
                auto button =
                    MakeXamlButton(s, kCmdToggle, size, size, ToggleTooltip(s));
                button.Content(MakeToggleIcon(
                    XamlBrush(NeutralColor(), ToggleIconAlpha())));
                popup.Child(button);
            }
            popup.HorizontalOffset(dip(s->toggleRect.left - islandRect.left));
            popup.VerticalOffset(dip(s->toggleRect.top - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
        } else {
            ClosePopup(s->togglePopup);
        }

        // The navigation buttons in the tab row, right of it.
        if (toggle && NavButtonsInTabs(s)) {
            auto popup = EnsurePopup(s->tabNavPopup, xamlRoot);
            if ((rebuild || !popup.Child()) && g_settings.finderToolbar) {
                popup.Child(BuildFinderNavPill(
                    s, dip(s->tabNavRect.bottom - s->tabNavRect.top)));
            } else if (rebuild || !popup.Child()) {
                muxc::StackPanel row;
                row.Orientation(muxc::Orientation::Horizontal);
                double width = dip(Scale(s, kTabNavButtonW));
                double height = dip(s->tabNavRect.bottom - s->tabNavRect.top);
                for (int i = 0; i < 4; i++) {
                    auto button = MakeXamlButton(s, kCmdNav + i, width, height,
                                                 Tr(kNavTooltips[i]));
                    button.Content(MakeGlyph(
                        kNavGlyphs[i], 14,
                        XamlBrush(NeutralColor(), g_darkMode ? 1.0f : 0.9f)));
                    row.Children().Append(button);
                    s->tabNavButtons[i] = TryMakeWeak(button);
                }
                popup.Child(row);
            }
            popup.HorizontalOffset(dip(s->tabNavRect.left - islandRect.left));
            popup.VerticalOffset(dip(s->tabNavRect.top - islandRect.top));
            if (!popup.IsOpen())
                popup.IsOpen(true);
            UpdateTabNavEnabled(s);
        } else {
            ClosePopup(s->tabNavPopup);
            for (auto& weak : s->tabNavButtons)
                weak = nullptr;
        }

        UpdateFinderXaml(s, xamlRoot, islandRect, scale, rebuild);

        s->xamlZone = false;
        s->xamlFavHeader = false;
        s->xamlToggle = toggle;
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult().value);
        TeardownXamlSidebar(s);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Finder menus and commands

struct MenuContext {
    std::wstring folder;  // File system path; empty for virtual folders.
    std::vector<std::wstring> selected;
    int files = 0;
    int folders = 0;
    winrt::com_ptr<IShellView> view;
    winrt::com_ptr<IFolderView2> folderView;
    winrt::com_ptr<IShellItemArray> selection;
};

std::wstring GetShellItemPath(IShellItem* item) {
    std::wstring result;
    PWSTR name = nullptr;
    if ((SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &name)) ||
         SUCCEEDED(item->GetDisplayName(SIGDN_DESKTOPABSOLUTEPARSING,
                                        &name))) &&
        name) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

void CopyTextToClipboard(HWND owner, std::wstring const& text) {
    if (!OpenClipboard(owner))
        return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(WCHAR);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory) {
        if (void* data = GlobalLock(memory)) {
            memcpy(data, text.c_str(), bytes);
            GlobalUnlock(memory);
            if (!SetClipboardData(CF_UNICODETEXT, memory))
                GlobalFree(memory);
        } else {
            GlobalFree(memory);
        }
    }
    CloseClipboard();
}

void GetMenuContext(WindowState* s, MenuContext& c) {
    auto browser = GetShellBrowser(s);
    if (!browser ||
        FAILED(browser->QueryActiveShellView(c.view.put())) || !c.view) {
        return;
    }
    c.folderView = c.view.try_as<IFolderView2>();
    if (!c.folderView)
        return;

    winrt::com_ptr<IPersistFolder2> folder;
    if (SUCCEEDED(c.folderView->GetFolder(IID_PPV_ARGS(folder.put())))) {
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(folder->GetCurFolder(&pidl)) && pidl) {
            c.folder = GetPidlName(pidl, SIGDN_FILESYSPATH);
            ILFree(pidl);
        }
    }

    int selected = 0;
    c.folderView->ItemCount(SVGIO_SELECTION, &selected);
    if (selected <= 0 ||
        FAILED(c.folderView->GetSelection(FALSE, c.selection.put())) ||
        !c.selection) {
        c.selection = nullptr;
        return;
    }
    DWORD count = 0;
    c.selection->GetCount(&count);
    for (DWORD i = 0; i < count && i < 10000; i++) {
        winrt::com_ptr<IShellItem> item;
        if (FAILED(c.selection->GetItemAt(i, item.put())) || !item)
            continue;
        std::wstring path = GetShellItemPath(item.get());
        if (path.empty())
            continue;
        SFGAOF attributes = 0;
        // Zip files are folders and streams; they count as files here.
        if (SUCCEEDED(item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM,
                                          &attributes)) &&
            (attributes & SFGAO_FOLDER) && !(attributes & SFGAO_STREAM)) {
            c.folders++;
        } else {
            c.files++;
        }
        c.selected.push_back(std::move(path));
    }
}

// Selects the new item once the view lists it and starts renaming it.
bool TryEditNewItem(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return false;
    auto folderView = view.try_as<IFolderView2>();
    if (!folderView)
        return false;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(s->editPath.c_str(), nullptr, &pidl, 0,
                                  nullptr)) ||
        !pidl) {
        return false;
    }
    PCUITEMID_CHILD child = ILFindLastID(pidl);
    bool done = false;
    view->SelectItem(child, SVSI_SELECT | SVSI_DESELECTOTHERS |
                                SVSI_ENSUREVISIBLE | SVSI_FOCUSED);
    winrt::com_ptr<IShellItemArray> selection;
    int selected = 0;
    folderView->ItemCount(SVGIO_SELECTION, &selected);
    if (selected == 1 &&
        SUCCEEDED(folderView->GetSelection(FALSE, selection.put())) &&
        selection) {
        winrt::com_ptr<IShellItem> item;
        if (SUCCEEDED(selection->GetItemAt(0, item.put())) && item &&
            _wcsicmp(GetShellItemPath(item.get()).c_str(),
                     s->editPath.c_str()) == 0) {
            view->SelectItem(child, SVSI_EDIT);
            done = true;
        }
    }
    ILFree(pidl);
    return done;
}

void OnEditNewItemTimer(WindowState* s) {
    if (s->editPath.empty() || TryEditNewItem(s) || ++s->editTries > 30) {
        KillTimer(s->overlay, kTimerEditNewItem);
        s->editPath.clear();
    }
}

// A new item made through the shell (IFileOperation), like File Explorer's
// own New commands: Ctrl+Z undoes it, and a protected folder asks for
// administrator rights instead of failing.
bool ShellNewItem(HWND owner,
                  std::wstring const& folder,
                  std::wstring const& name,
                  bool isFolder) {
    winrt::com_ptr<IFileOperation> operation;
    winrt::com_ptr<IShellItem> parent;
    if (FAILED(CoCreateInstance(CLSID_FileOperation, nullptr, CLSCTX_ALL,
                                IID_PPV_ARGS(operation.put()))) ||
        FAILED(SHCreateItemFromParsingName(folder.c_str(), nullptr,
                                           IID_PPV_ARGS(parent.put())))) {
        return false;
    }
    operation->SetOwnerWindow(owner);
    operation->SetOperationFlags(FOF_ALLOWUNDO | FOF_NOCONFIRMMKDIR |
                                 FOF_SILENT | FOFX_ADDUNDORECORD);
    // It can ask for administrator rights, on this thread.
    ModalCalls::Scope modal(ModalCalls::Kind::Other, nullptr);
    BOOL aborted = FALSE;
    return SUCCEEDED(operation->NewItem(
               parent.get(),
               isFolder ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL,
               name.c_str(), nullptr, nullptr)) &&
           SUCCEEDED(operation->PerformOperations()) &&
           SUCCEEDED(operation->GetAnyOperationsAborted(&aborted)) &&
           !aborted;
}

void CreateNewItem(WindowState* s, MenuContext const& c, bool folder) {
    if (c.folder.empty()) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    std::wstring base = folder ? Tr(L"New folder") : Tr(L"New Text Document");
    PCWSTR extension = folder ? L"" : L".txt";
    std::wstring dir = c.folder;
    if (dir.back() != L'\\')
        dir += L'\\';
    // The first free name: "New folder", "New folder (2)"...
    std::wstring name;
    for (int n = 1; n < 1000 && name.empty(); n++) {
        std::wstring candidate = base;
        if (n > 1)
            candidate += L" (" + std::to_wstring(n) + L")";
        candidate += extension;
        if (GetFileAttributesW((dir + candidate).c_str()) ==
                INVALID_FILE_ATTRIBUTES &&
            GetLastError() == ERROR_FILE_NOT_FOUND) {
            name = candidate;
        }
    }
    HWND overlay = s->overlay;
    HWND hWnd = s->hWnd;
    std::wstring path = dir + name;
    // The operation can show a window (administrator rights) and run this
    // thread's messages meanwhile: the window state is looked up again.
    bool created = !name.empty() && ShellNewItem(hWnd, c.folder, name, folder);
    s = FindWindowState(hWnd);
    if (!s || s->overlay != overlay)
        return;
    if (!created ||
        GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        Wh_Log(L"Creating %s failed", path.c_str());
        MessageBeep(MB_ICONWARNING);
        return;
    }
    // Selected and renamed once the view has it (OnEditNewItemTimer).
    s->editPath = path;
    s->editTries = 0;
    SetTimer(s->overlay, kTimerEditNewItem, 100, nullptr);
}

bool IsShowingHidden() {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, SSF_SHOWALLOBJECTS, FALSE);
    return state.fShowAllObjects;
}

bool IsShowingExtensions() {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, SSF_SHOWEXTENSIONS, FALSE);
    return state.fShowExtensions;
}

void ToggleShellState(DWORD mask) {
    SHELLSTATEW state{};
    SHGetSetSettings(&state, mask, FALSE);
    if (mask == SSF_SHOWALLOBJECTS)
        state.fShowAllObjects = !state.fShowAllObjects;
    else
        state.fShowExtensions = !state.fShowExtensions;
    SHGetSetSettings(&state, mask, TRUE);
    // Every tab of every window shows the change, not only this one.
    PostToAllOverlays(kMsgRefreshViews);
}

void ShowProperties(WindowState* s, MenuContext const& c) {
    if (c.selection) {
        winrt::com_ptr<IDataObject> data;
        if (SUCCEEDED(c.selection->BindToHandler(nullptr, BHID_DataObject,
                                                 IID_PPV_ARGS(data.put()))) &&
            data) {
            SHMultiFileProperties(data.get(), 0);
        }
        return;
    }
    if (!c.folder.empty())
        SHObjectProperties(s->hWnd, SHOP_FILEPATH, c.folder.c_str(), nullptr);
}

////////////////////////////////////////////////////////////////////////////////
// Finder toolbar: menus and actions

// Runs a verb of the file list's own context menu: of the selection
// (SVGIO_SELECTION) or of the folder's background (SVGIO_BACKGROUND). The
// view's menu works with the view, so Rename edits the name in place.
bool InvokeViewVerb(WindowState* s,
                    IShellView* view,
                    UINT what,
                    PCSTR verb,
                    PCWSTR verbW) {
    if (!view)
        return false;
    winrt::com_ptr<IContextMenu> menu;
    if (FAILED(view->GetItemObject(what, IID_PPV_ARGS(menu.put()))) || !menu)
        return false;
    HMENU popup = CreatePopupMenu();
    if (popup) {
        menu->QueryContextMenu(popup, 0, 1, 0x7FFF,
                               CMF_NORMAL | CMF_CANRENAME);
    }
    CMINVOKECOMMANDINFOEX info{sizeof(info)};
    info.fMask = CMIC_MASK_UNICODE;
    info.hwnd = s->hWnd;
    info.lpVerb = verb;
    info.lpVerbW = verbW;
    info.nShow = SW_SHOWNORMAL;
    HRESULT hr =
        InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    if (popup)
        DestroyMenu(popup);
    if (FAILED(hr))
        Wh_Log(L"Verb %s failed: %08X", verbW, (UINT)hr);
    return SUCCEEDED(hr);
}

bool SamePropertyKey(PROPERTYKEY const& a, PROPERTYKEY const& b) {
    return IsEqualGUID(a.fmtid, b.fmtid) && a.pid == b.pid;
}

// Group / sort, the second pill.
void ShowFinderGroupMenu(WindowState* s, POINT pt) {
    MenuContext c;
    GetMenuContext(s, c);
    if (!c.folderView)
        return;
    static PCWSTR const names[] = {L"System.ItemNameDisplay",
                                   L"System.ItemTypeText",
                                   L"System.DateModified", L"System.Size"};
    static PCWSTR const labels[] = {L"Name", L"Kind", L"Date Modified",
                                    L"Size"};
    constexpr int kCount = ARRAYSIZE(names);
    PROPERTYKEY keys[kCount]{};
    bool known[kCount]{};
    for (int i = 0; i < kCount; i++)
        known[i] = SUCCEEDED(PSGetPropertyKeyFromName(names[i], &keys[i]));

    PROPERTYKEY groupKey{};
    BOOL groupAscending = TRUE;
    bool haveGroup =
        SUCCEEDED(c.folderView->GetGroupBy(&groupKey, &groupAscending));
    SORTCOLUMN sort{};
    bool haveSort = SUCCEEDED(c.folderView->GetSortColumns(&sort, 1));

    enum {
        kGroupNone = 1,
        kGroupFirst = 2,
        kSortFirst = 20,
        kSortAscending = 40,
        kSortDescending,
    };
    HMENU popup = CreatePopupMenu();
    HMENU groupMenu = CreatePopupMenu();
    HMENU sortMenu = CreatePopupMenu();
    if (!popup || !groupMenu || !sortMenu) {
        if (popup)
            DestroyMenu(popup);
        if (groupMenu)
            DestroyMenu(groupMenu);
        if (sortMenu)
            DestroyMenu(sortMenu);
        return;
    }
    AppendMenuW(groupMenu, MF_STRING, kGroupNone, Tr(L"None"));
    UINT groupChecked = kGroupNone;
    UINT sortChecked = 0;
    for (int i = 0; i < kCount; i++) {
        UINT flags = MF_STRING | (known[i] ? 0 : MF_GRAYED);
        AppendMenuW(groupMenu, flags, kGroupFirst + i, Tr(labels[i]));
        AppendMenuW(sortMenu, flags, kSortFirst + i, Tr(labels[i]));
        if (known[i] && haveGroup && SamePropertyKey(groupKey, keys[i]))
            groupChecked = kGroupFirst + i;
        if (known[i] && haveSort && SamePropertyKey(sort.propkey, keys[i]))
            sortChecked = kSortFirst + i;
    }
    CheckMenuRadioItem(groupMenu, kGroupNone, kGroupFirst + kCount - 1,
                       groupChecked, MF_BYCOMMAND);
    if (sortChecked) {
        CheckMenuRadioItem(sortMenu, kSortFirst, kSortFirst + kCount - 1,
                           sortChecked, MF_BYCOMMAND);
    }
    AppendMenuW(sortMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(sortMenu, MF_STRING | (haveSort ? 0 : MF_GRAYED),
                kSortAscending, Tr(L"Ascending"));
    AppendMenuW(sortMenu, MF_STRING | (haveSort ? 0 : MF_GRAYED),
                kSortDescending, Tr(L"Descending"));
    if (haveSort) {
        CheckMenuRadioItem(sortMenu, kSortAscending, kSortDescending,
                           sort.direction == SORT_DESCENDING ? kSortDescending
                                                             : kSortAscending,
                           MF_BYCOMMAND);
    }
    AppendMenuW(popup, MF_POPUP, reinterpret_cast<UINT_PTR>(groupMenu),
                Tr(L"Group By"));
    AppendMenuW(popup, MF_POPUP, reinterpret_cast<UINT_PTR>(sortMenu),
                Tr(L"Sort By"));

    HWND hWnd = s->hWnd;
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    // Destroys the submenus too.
    DestroyMenu(popup);
    if (!command || !FindWindowState(hWnd))
        return;
    if (command == kGroupNone) {
        PROPERTYKEY none{};
        c.folderView->SetGroupBy(none, TRUE);
    } else if (command >= kGroupFirst && command < kGroupFirst + kCount) {
        c.folderView->SetGroupBy(keys[command - kGroupFirst], TRUE);
    } else if (command >= kSortFirst && command < kSortFirst + kCount) {
        SORTCOLUMN column{keys[command - kSortFirst],
                          haveSort ? sort.direction : SORT_ASCENDING};
        c.folderView->SetSortColumns(&column, 1);
    } else if ((command == kSortAscending || command == kSortDescending) &&
               haveSort) {
        sort.direction =
            command == kSortDescending ? SORT_DESCENDING : SORT_ASCENDING;
        c.folderView->SetSortColumns(&sort, 1);
    }
}

// Presses a shortcut of File Explorer's (modifiers first) with the file list
// focused.
void SendExplorerShortcut(WindowState* s, std::initializer_list<WORD> keys) {
    if (!CanSendKeysTo(s)) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    if (HWND tab = GetActiveTab(s->hWnd)) {
        if (HWND defView = FindVisibleDescendant(tab, L"SHELLDLL_DefView"))
            SetFocus(defView);
    }
    std::vector<INPUT> inputs;
    for (WORD key : keys) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = key;
        inputs.push_back(input);
    }
    for (auto it = keys.end(); it != keys.begin();) {
        --it;
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = *it;
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(input);
    }
    SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT));
}

// Right-click on a tab of the Finder tab bar: close it, or a new tab.
void ShowFinderTabMenu(WindowState* s, int index, POINT pt) {
    enum { kClose = 1, kNew };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    int count = (int)s->finderTabs.size();
    UINT onTab = index >= 0 && index < count ? 0 : MF_GRAYED;
    AppendMenuW(popup, MF_STRING | onTab, kClose, Tr(L"Close tab\tCtrl+W"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kNew, Tr(L"New tab\tCtrl+T"));
    HWND hWnd = s->hWnd;
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    s = FindWindowState(hWnd);
    if (!s || !command)
        return;
    switch (command) {
        case kClose:
            SelectFinderTab(s, index);
            PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderCloseTab, 0);
            break;
        case kNew:
            SendExplorerShortcut(s, {VK_CONTROL, 'T'});
            break;
    }
}

// More (…), the end of the third pill: what the hidden command bar did.
void ShowFinderMoreMenu(WindowState* s, POINT pt) {
    MenuContext c;
    GetMenuContext(s, c);
    if (!c.view)
        return;
    bool selection = c.selection != nullptr;
    bool fileSystem = !c.folder.empty();
    enum {
        kNewFolder = 1,
        kNewText,
        kCut,
        kCopy,
        kPaste,
        kRename,
        kDelete,
        kCopyPath,
        kProperties,
        kHidden,
        kExtensions,
        kPreviewPane,
        kDetailsPane,
        kRefresh,
        kNewTab,
        kCloseTab,
        kGoTo,
    };
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    UINT needsSelection = selection ? 0 : MF_GRAYED;
    AppendMenuW(popup, MF_STRING, kNewTab, Tr(L"New tab\tCtrl+T"));
    AppendMenuW(popup, MF_STRING, kCloseTab, Tr(L"Close tab\tCtrl+W"));
    AppendMenuW(popup, MF_STRING, kGoTo,
                Tr(L"Go to folder\u2026\tCtrl+Shift+G"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING | (fileSystem ? 0 : MF_GRAYED), kNewFolder,
                Tr(L"New folder"));
    AppendMenuW(popup, MF_STRING | (fileSystem ? 0 : MF_GRAYED), kNewText,
                Tr(L"New text document"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING | needsSelection, kCut, Tr(L"Cut"));
    AppendMenuW(popup, MF_STRING | needsSelection, kCopy, Tr(L"Copy"));
    AppendMenuW(popup, MF_STRING, kPaste, Tr(L"Paste"));
    AppendMenuW(popup, MF_STRING | needsSelection, kRename, Tr(L"Rename"));
    AppendMenuW(popup, MF_STRING | needsSelection, kDelete, Tr(L"Delete"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kCopyPath, Tr(L"Copy path"));
    AppendMenuW(popup, MF_STRING, kProperties, Tr(L"Properties\tCtrl+I"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING | (IsShowingHidden() ? MF_CHECKED : 0),
                kHidden, Tr(L"Hidden items"));
    AppendMenuW(popup, MF_STRING | (IsShowingExtensions() ? MF_CHECKED : 0),
                kExtensions, Tr(L"File name extensions"));
    AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(popup, MF_STRING, kPreviewPane,
                Tr(L"Preview pane\tAlt+P"));
    AppendMenuW(popup, MF_STRING, kDetailsPane,
                Tr(L"Details pane\tAlt+Shift+P"));
    AppendMenuW(popup, MF_STRING, kRefresh, Tr(L"Refresh"));

    HWND hWnd = s->hWnd;
    UINT command = TrackPopupMenuEx(popup, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                    pt.x, pt.y, s->overlay, nullptr);
    DestroyMenu(popup);
    if (!command)
        return;
    s = FindWindowState(hWnd);
    if (!s)
        return;
    switch (command) {
        case kNewFolder:
        case kNewText:
            CreateNewItem(s, c, command == kNewFolder);
            return;
        case kCut:
            InvokeViewVerb(s, c.view.get(), SVGIO_SELECTION, "cut", L"cut");
            return;
        case kCopy:
            InvokeViewVerb(s, c.view.get(), SVGIO_SELECTION, "copy", L"copy");
            return;
        case kPaste:
            InvokeViewVerb(s, c.view.get(), SVGIO_BACKGROUND, "paste",
                           L"paste");
            return;
        case kRename:
            InvokeViewVerb(s, c.view.get(), SVGIO_SELECTION, "rename",
                           L"rename");
            return;
        case kDelete:
            InvokeViewVerb(s, c.view.get(), SVGIO_SELECTION, "delete",
                           L"delete");
            return;
        case kCopyPath: {
            std::vector<std::wstring> paths = c.selected;
            if (paths.empty() && !c.folder.empty())
                paths.push_back(c.folder);
            std::wstring text;
            for (auto const& path : paths) {
                if (!text.empty())
                    text += L"\r\n";
                text += path;
            }
            if (!text.empty())
                CopyTextToClipboard(s->hWnd, text);
            return;
        }
        case kProperties:
            ShowProperties(s, c);
            return;
        case kHidden:
        case kExtensions:
            ToggleShellState(command == kHidden ? SSF_SHOWALLOBJECTS
                                                : SSF_SHOWEXTENSIONS);
            return;
        case kRefresh:
            c.view->Refresh();
            return;
        case kPreviewPane:
            // File Explorer's own shortcuts: they show or hide the pane at
            // the right of the file list.
            SendExplorerShortcut(s, {VK_MENU, 'P'});
            return;
        case kDetailsPane:
            SendExplorerShortcut(s, {VK_MENU, VK_SHIFT, 'P'});
            return;
        case kNewTab:
            SendExplorerShortcut(s, {VK_CONTROL, 'T'});
            return;
        case kCloseTab:
            SendExplorerShortcut(s, {VK_CONTROL, 'W'});
            return;
        case kGoTo:
            PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderGoTo, 0);
            return;
        default:
            return;
    }
}

PCWSTR IconFontFamily();

constexpr WCHAR kHomeFolderParsingName[] =
    L"::{F874310E-B6B7-47DC-BC84-B9E6B38F5903}";

// The line icon of a folder of the path menu.
PCWSTR PathMenuGlyph(PCIDLIST_ABSOLUTE pidl) {
    std::wstring parsing = GetPidlName(pidl, SIGDN_DESKTOPABSOLUTEPARSING);
    if (IsThisPc(parsing))
        return L"\uE7F8";  // This PC: a monitor.
    if (parsing.size() <= 3 && parsing.size() >= 2 && parsing[1] == L':')
        return L"\uEDA2";  // A drive.
    if (parsing.rfind(L"\\\\", 0) == 0 && parsing.find(L'\\', 2) ==
                                              std::wstring::npos) {
        return L"\uE968";  // A network computer.
    }
    if (_wcsicmp(parsing.c_str(), kHomeFolderParsingName) == 0)
        return L"\uE80F";
    return L"\uE8B7";  // A folder.
}

// The path menu, drawn like the Finder's: a dark rounded panel with a thin
// border, line icons, a rounded highlight, a separator before "Copy as
// Pathname". Mouse and keyboard (arrows, Enter, Escape); it closes when it
// loses the focus.
namespace FinderPathMenu {

constexpr WCHAR kClassName[] = L"MacOSFinderExplorerPathMenu_" WH_MOD_ID;
bool g_registered = false;  // In Wh_ModInit.
// Per File Explorer window thread: the open menu and when the last one closed.
thread_local HWND t_open = nullptr;
thread_local ULONGLONG t_closedAt = 0;
// Menus alive, waited for when the mod unloads.
std::atomic<int> g_live;

struct Item {
    std::wstring text;
    PCWSTR glyph = nullptr;
    PIDLIST_ABSOLUTE pidl = nullptr;
    bool copy = false;
    // Adds the folder to the sidebar's Favorites (1) or removes it (2).
    int favorite = 0;
    std::wstring parsing;
    bool enabled = true;
};

struct Menu {
    HWND explorer = nullptr;
    UINT dpi = 96;
    std::vector<Item> items;
    std::wstring path;
    int hover = -1;
    bool tracking = false;
    float width = 0;
};

constexpr float kPad = 5;
constexpr float kItemH = 26;
constexpr float kSeparatorH = 9;

// The separator goes between the folders and the commands (Favorites, Copy
// as Pathname).
float ItemTop(Menu* m, int index) {
    int firstCommand = (int)m->items.size();
    for (int i = 0; i < (int)m->items.size(); i++) {
        if (m->items[i].copy || m->items[i].favorite) {
            firstCommand = i;
            break;
        }
    }
    float y = kPad + index * kItemH;
    if (index >= firstCommand)
        y += kSeparatorH;
    return y;
}

float MenuHeight(Menu* m) {
    return ItemTop(m, (int)m->items.size()) + kPad;
}

int HitTest(Menu* m, float y) {
    for (int i = 0; i < (int)m->items.size(); i++) {
        float top = ItemTop(m, i);
        if (y >= top && y < top + kItemH)
            return m->items[i].enabled ? i : -1;
    }
    return -1;
}

void Colors(D2D1_COLOR_F* back,
            D2D1_COLOR_F* text,
            D2D1_COLOR_F* icon,
            D2D1_COLOR_F* hover,
            D2D1_COLOR_F* separator) {
    bool dark = g_darkMode;
    *back = ColorF(dark ? RGB(0x1F, 0x1F, 0x1F) : RGB(0xF6, 0xF6, 0xF6));
    *text = ColorF(dark ? RGB(0xEE, 0xEE, 0xEE) : RGB(0x1C, 0x1C, 0x1C));
    *icon = ColorF(dark ? RGB(0xD8, 0xD8, 0xD8) : RGB(0x3A, 0x3A, 0x3A));
    *hover = ColorF(dark ? RGB(0x3A, 0x3A, 0x3A) : RGB(0xDF, 0xDF, 0xDF));
    *separator = ColorF(dark ? RGB(0x3C, 0x3C, 0x3C) : RGB(0xD6, 0xD6, 0xD6));
}

// The shared formats (InitRendering), released in UninitRendering.
winrt::com_ptr<IDWriteTextFormat> TextFormat() {
    return g_text.label;
}

winrt::com_ptr<IDWriteTextFormat> IconFormat() {
    return g_text.icon14;
}

void Paint(HWND hWnd, Menu* m) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT client;
    GetClientRect(hWnd, &client);
    auto properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    if (g_d2dFactory &&
        SUCCEEDED(g_d2dFactory->CreateDCRenderTarget(&properties,
                                                     rt.put())) &&
        SUCCEEDED(rt->BindDC(hdc, &client)) &&
        SUCCEEDED(rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0),
                                            brush.put()))) {
        rt->SetDpi((float)m->dpi, (float)m->dpi);
        rt->BeginDraw();
        D2D1_COLOR_F back, text, icon, hover, separator;
        Colors(&back, &text, &icon, &hover, &separator);
        rt->Clear(back);
        float width = m->width;
        int firstCommand = -1;
        for (int i = 0; i < (int)m->items.size(); i++) {
            if (m->items[i].copy || m->items[i].favorite) {
                firstCommand = i;
                break;
            }
        }
        for (int i = 0; i < (int)m->items.size(); i++) {
            auto const& item = m->items[i];
            float top = ItemTop(m, i);
            if (i == firstCommand && i > 0) {
                brush->SetColor(separator);
                rt->FillRectangle({kPad + 6, top - kSeparatorH / 2 - 0.5f,
                                   width - kPad - 6,
                                   top - kSeparatorH / 2 + 0.5f},
                                  brush.get());
            }
            D2D1_RECT_F r{kPad, top, width - kPad, top + kItemH};
            if (i == m->hover) {
                brush->SetColor(hover);
                rt->FillRoundedRectangle(D2D1::RoundedRect(r, 5, 5),
                                         brush.get());
            }
            D2D1_COLOR_F textColor = text;
            D2D1_COLOR_F iconColor = icon;
            if (!item.enabled)
                textColor.a = iconColor.a = 0.4f;
            if (item.glyph) {
                brush->SetColor(iconColor);
                rt->DrawText(item.glyph, (UINT32)wcslen(item.glyph),
                             IconFormat().get(),
                             {r.left + 4, r.top, r.left + 28, r.bottom},
                             brush.get());
            }
            brush->SetColor(textColor);
            rt->DrawText(item.text.c_str(), (UINT32)item.text.size(),
                         TextFormat().get(),
                         {r.left + 34, r.top, r.right - 8, r.bottom},
                         brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        rt->EndDraw();
    }
    EndPaint(hWnd, &ps);
}

void Close(HWND hWnd) {
    if (IsWindow(hWnd))
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
}

void Pick(HWND hWnd, Menu* m, int index) {
    if (index < 0 || index >= (int)m->items.size() ||
        !m->items[index].enabled) {
        return;
    }
    WindowState* s = FindWindowState(m->explorer);
    auto const& item = m->items[index];
    if (s && item.copy) {
        CopyTextToClipboard(s->hWnd, m->path);
    } else if (s && item.favorite == 1) {
        // Pinned to Quick access, like a folder dropped on the Favorites.
        PinFolders({item.parsing});
    } else if (s && item.favorite == 2) {
        std::wstring parsing = item.parsing;
        HWND overlay = s->overlay;
        Close(hWnd);
        if (auto entry = GetQuickAccessEntryMenu(overlay, parsing)) {
            if (!InvokeVerb(entry.get(), overlay, "unpinfromhome",
                            L"unpinfromhome")) {
                Wh_Log(L"Unpinning %s failed", parsing.c_str());
            }
        }
        PostToAllOverlays(kMsgFavoritesChanged);
        return;
    } else if (s && item.pidl && index > 0) {
        // The first item is the current folder.
        Navigate(s, item.pidl, false);
    }
    Close(hWnd);
}

void MoveHover(HWND hWnd, Menu* m, int step) {
    int count = (int)m->items.size();
    int index = m->hover;
    for (int tries = 0; tries < count; tries++) {
        index = index < 0 ? (step > 0 ? 0 : count - 1)
                          : (index + step + count) % count;
        if (m->items[index].enabled)
            break;
    }
    m->hover = index;
    InvalidateRect(hWnd, nullptr, FALSE);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* m = reinterpret_cast<Menu*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (msg) {
        case WM_PAINT:
            if (m) {
                Paint(hWnd, m);
                return 0;
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEMOVE:
            if (m) {
                if (!m->tracking) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                    m->tracking = TrackMouseEvent(&track);
                }
                float y = GET_Y_LPARAM(lParam) * 96.0f / m->dpi;
                int hit = HitTest(m, y);
                if (hit != m->hover) {
                    m->hover = hit;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            if (m) {
                m->tracking = false;
                m->hover = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
            if (m)
                Pick(hWnd, m, HitTest(m, GET_Y_LPARAM(lParam) * 96.0f / m->dpi));
            return 0;
        case WM_KEYDOWN:
            if (!m)
                break;
            switch (wParam) {
                case VK_UP:
                    MoveHover(hWnd, m, -1);
                    return 0;
                case VK_DOWN:
                    MoveHover(hWnd, m, 1);
                    return 0;
                case VK_RETURN:
                case VK_SPACE:
                    Pick(hWnd, m, m->hover);
                    return 0;
                case VK_ESCAPE:
                    Close(hWnd);
                    return 0;
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE)
                Close(hWnd);
            break;
        case WM_CLOSE:
            t_closedAt = GetTickCount64();
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY:
            if (t_open == hWnd)
                t_open = nullptr;
            if (m) {
                for (auto& item : m->items) {
                    if (item.pidl)
                        ILFree(item.pidl);
                }
                delete m;
                SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
                g_live--;
            }
            break;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

void Show(WindowState* s,
          std::vector<Item> items,
          std::wstring path,
          POINT screenPt) {
    auto freeItems = [&items]() {
        for (auto& item : items) {
            if (item.pidl)
                ILFree(item.pidl);
        }
    };
    // A click on the name while it's open closes it (the click took the
    // focus away first): not opened again right away.
    if (t_open || GetTickCount64() - t_closedAt < 250) {
        if (t_open)
            DestroyWindow(t_open);
        freeItems();
        return;
    }
    if (!g_registered || g_unloading) {
        freeItems();
        return;
    }

    auto* m = new Menu;
    m->explorer = s->hWnd;
    m->dpi = s->dpi ? s->dpi : 96;
    m->items = std::move(items);
    m->path = std::move(path);
    // As wide as the longest name.
    float textWidth = 0;
    for (auto const& item : m->items) {
        winrt::com_ptr<IDWriteTextLayout> layout;
        if (g_dwriteFactory && TextFormat() &&
            SUCCEEDED(g_dwriteFactory->CreateTextLayout(
                item.text.c_str(), (UINT32)item.text.size(),
                TextFormat().get(), 2000, 40, layout.put()))) {
            DWRITE_TEXT_METRICS metrics{};
            if (SUCCEEDED(layout->GetMetrics(&metrics)))
                textWidth = std::max(textWidth, metrics.widthIncludingTrailingWhitespace);
        }
    }
    m->width = std::clamp(textWidth + kPad * 2 + 34 + 16, 180.0f, 520.0f);
    float scale = m->dpi / 96.0f;
    int width = (int)std::ceil(m->width * scale);
    int height = (int)std::ceil(MenuHeight(m) * scale);

    HWND hWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kClassName, L"", WS_POPUP,
        screenPt.x, screenPt.y, width, height, s->hWnd, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!hWnd) {
        for (auto& item : m->items) {
            if (item.pidl)
                ILFree(item.pidl);
        }
        delete m;
        return;
    }
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(m));
    g_live++;
    DWORD corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(hWnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    COLORREF border = g_darkMode ? RGB(0x48, 0x48, 0x48) : RGB(0xC6, 0xC6, 0xC6);
    DwmSetWindowAttribute(hWnd, 34 /* DWMWA_BORDER_COLOR */, &border,
                          sizeof(border));
    BOOL dark = g_darkMode;
    DwmSetWindowAttribute(hWnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark,
                          sizeof(dark));
    t_open = hWnd;
    ShowWindow(hWnd, SW_SHOW);
    SetForegroundWindow(hWnd);
    SetFocus(hWnd);
}

void RegisterWindowClass() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    g_registered = RegisterClassExW(&wc) != 0;
    if (!g_registered)
        Wh_Log(L"RegisterClassEx failed for the path menu: %u", GetLastError());
}

// On the File Explorer window's thread (Detach): its open menu goes.
void CloseFor(HWND explorer) {
    if (!t_open || !IsWindow(t_open))
        return;
    auto* m = reinterpret_cast<Menu*>(GetWindowLongPtrW(t_open, GWLP_USERDATA));
    if (m && m->explorer == explorer)
        DestroyWindow(t_open);
}

// After every window was detached: no menu is left with this module's
// window procedure.
void Uninitialize() {
    while (g_live > 0)
        Sleep(20);
    if (g_registered)
        UnregisterClassW(kClassName, GetCurrentModuleHandle());
    g_registered = false;
}

}  // namespace FinderPathMenu

// The folder's name clicked: the current folder and the folders above it,
// down to This PC (or the namespace root), and "Copy as Pathname", like the
// Finder's title menu. Under the name.
void ShowFinderPathMenu(WindowState* s) {
    MenuContext c;
    GetMenuContext(s, c);
    if (!c.folderView)
        return;
    PIDLIST_ABSOLUTE current = nullptr;
    // From the file system path when there's one: a folder opened through
    // its known folder (the user folder) would miss This PC and the drive.
    if (!c.folder.empty())
        SHParseDisplayName(c.folder.c_str(), nullptr, &current, 0, nullptr);
    if (!current) {
        winrt::com_ptr<IPersistFolder2> folder;
        if (SUCCEEDED(c.folderView->GetFolder(IID_PPV_ARGS(folder.put()))))
            folder->GetCurFolder(&current);
    }
    if (!current)
        return;

    std::vector<PIDLIST_ABSOLUTE> chain;
    PIDLIST_ABSOLUTE pidl = ILCloneFull(current);
    while (pidl && !ILIsEmpty(pidl) && chain.size() < 64) {
        chain.push_back(ILCloneFull(pidl));
        if (!ILRemoveLastID(pidl))
            break;
    }
    if (pidl)
        ILFree(pidl);
    ILFree(current);
    if (chain.empty())
        return;

    std::wstring name = GetPidlName(chain[0], SIGDN_NORMALDISPLAY);
    std::wstring path = GetPidlName(chain[0], SIGDN_FILESYSPATH);
    if (path.empty())
        path = GetPidlName(chain[0], SIGDN_DESKTOPABSOLUTEEDITING);

    std::vector<FinderPathMenu::Item> items;
    for (auto folderPidl : chain) {
        FinderPathMenu::Item item;
        item.text = GetPidlName(folderPidl, SIGDN_NORMALDISPLAY);
        item.glyph = PathMenuGlyph(folderPidl);
        item.pidl = folderPidl;  // Owned by the menu from here on.
        items.push_back(std::move(item));
    }
    // Add to / Remove from the Favorites, as with the Finder's sidebar.
    std::wstring parsing = GetPidlName(chain[0], SIGDN_DESKTOPABSOLUTEPARSING);
    if (!parsing.empty()) {
        bool pinned = false;
        for (auto const& favorite : s->favorites) {
            if (CompareStringOrdinal(favorite.parsing.c_str(), -1,
                                     parsing.c_str(), -1, TRUE) == CSTR_EQUAL) {
                pinned = true;
                break;
            }
        }
        FinderPathMenu::Item favorite;
        favorite.text = pinned ? Tr(L"Remove from Favorites")
                               : Tr(L"Add to Favorites");
        favorite.glyph = pinned ? L"\uE735" : L"\uE734";
        favorite.favorite = pinned ? 2 : 1;
        favorite.parsing = std::move(parsing);
        items.push_back(std::move(favorite));
    }
    FinderPathMenu::Item copy;
    copy.text = TrF(L"Copy \u201C{0}\u201D as Pathname", {name});
    copy.glyph = L"\uE71B";
    copy.copy = true;
    copy.enabled = !path.empty();
    items.push_back(std::move(copy));

    // Under the name, like a dropdown.
    POINT pt{s->finderTitleRect.left, s->finderTitleRect.bottom + 2};
    if (IsRectEmpty(&s->finderTitleRect))
        GetCursorPos(&pt);
    else
        ClientToScreen(s->hWnd, &pt);
    FinderPathMenu::Show(s, std::move(items), std::move(path), pt);
}

// Windows' share window, opened for a File Explorer window with the
// selected files and folders (IDataTransferManagerInterop, as desktop apps
// do). Each window's DataTransferManager is made once; its DataRequested
// handler hands over the files of the last share.
namespace FinderShareUi {

namespace wadt = winrt::Windows::ApplicationModel::DataTransfer;
namespace ws = winrt::Windows::Storage;
namespace wfo = winrt::Windows::Foundation;

struct IInterop : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetForWindow(HWND appWindow,
                                                   REFIID riid,
                                                   void** dataTransferManager) = 0;
    virtual HRESULT STDMETHODCALLTYPE ShowShareUIForWindow(HWND appWindow) = 0;
};

// IID_IDataTransferManagerInterop.
constexpr GUID kInteropIid = {0x3A3DCD6C, 0x3EAB, 0x43DC,
                              {0xBC, 0xDE, 0x45, 0x67, 0x1C, 0xE8, 0x00, 0xC8}};

struct Entry {
    winrt::com_ptr<IInterop> interop;
    wadt::DataTransferManager manager{nullptr};
    winrt::event_token token{};
    std::vector<std::wstring> paths;
    std::wstring title;
};

// By File Explorer window. A plain map under a lock (not thread_local), so
// nothing of the mod's is left on File Explorer's threads after it unloads.
// It holds WinRT objects of the File Explorer windows' threads, so it isn't
// released by the automatic destructor at process exit, when those threads
// are gone. Emptied by Forget (Detach), then reset in Wh_ModUninit.
std::mutex g_entriesMutex;
[[clang::no_destroy]] std::optional<std::unordered_map<HWND, Entry>> g_entries;

struct Job {
    std::mutex mutex;
    std::vector<ws::IStorageItem> items;
    size_t pending = 0;
    wadt::DataPackage data{nullptr};
    wadt::DataRequestDeferral deferral{nullptr};
};

void FinishOne(std::shared_ptr<Job> const& job, ws::IStorageItem item) {
    std::lock_guard<std::mutex> lock(job->mutex);
    if (item)
        job->items.push_back(item);
    if (--job->pending > 0)
        return;
    try {
        if (!job->items.empty()) {
            job->data.SetStorageItems(
                winrt::single_threaded_vector<ws::IStorageItem>(
                    std::move(job->items)));
        }
    } catch (...) {
    }
    job->deferral.Complete();
}

void OnDataRequested(HWND hWnd, wadt::DataRequestedEventArgs const& args) {
    std::vector<std::wstring> paths;
    std::wstring title;
    {
        std::lock_guard<std::mutex> lock(g_entriesMutex);
        if (!g_entries)
            return;
        auto it = g_entries->find(hWnd);
        if (it == g_entries->end() || it->second.paths.empty())
            return;
        paths = it->second.paths;
        title = it->second.title;
    }
    auto request = args.Request();
    auto data = request.Data();
    data.Properties().Title(title);
    auto job = std::make_shared<Job>();
    job->data = data;
    job->deferral = request.GetDeferral();
    job->pending = paths.size();
    for (auto const& path : paths) {
        try {
            DWORD attributes = GetFileAttributesW(path.c_str());
            if (attributes != INVALID_FILE_ATTRIBUTES &&
                (attributes & FILE_ATTRIBUTE_DIRECTORY)) {
                ws::StorageFolder::GetFolderFromPathAsync(path).Completed(
                    [job](auto const& operation, wfo::AsyncStatus status) {
                        ws::IStorageItem item{nullptr};
                        if (status == wfo::AsyncStatus::Completed)
                            item = operation.GetResults();
                        FinishOne(job, item);
                    });
            } else {
                ws::StorageFile::GetFileFromPathAsync(path).Completed(
                    [job](auto const& operation, wfo::AsyncStatus status) {
                        ws::IStorageItem item{nullptr};
                        if (status == wfo::AsyncStatus::Completed)
                            item = operation.GetResults();
                        FinishOne(job, item);
                    });
            }
        } catch (...) {
            FinishOne(job, nullptr);
        }
    }
}

bool Share(HWND hWnd,
           std::vector<std::wstring> paths,
           std::wstring title) {
    try {
        winrt::com_ptr<IInterop> shareInterop;
        {
            std::lock_guard<std::mutex> lock(g_entriesMutex);
            if (!g_entries)
                g_entries.emplace();
            Entry& entry = (*g_entries)[hWnd];
            entry.paths = std::move(paths);
            entry.title = std::move(title);
            if (!entry.manager) {
                auto factory =
                    winrt::get_activation_factory<wadt::DataTransferManager>();
                winrt::com_ptr<IInterop> interop;
                winrt::check_hresult(
                    static_cast<::IUnknown*>(winrt::get_abi(factory))
                        ->QueryInterface(kInteropIid, interop.put_void()));
                wadt::DataTransferManager manager{nullptr};
                winrt::check_hresult(interop->GetForWindow(
                    hWnd, winrt::guid_of<wadt::DataTransferManager>(),
                    winrt::put_abi(manager)));
                entry.token = manager.DataRequested(
                    [hWnd](wadt::DataTransferManager const&,
                           wadt::DataRequestedEventArgs const& args) {
                        OnDataRequested(hWnd, args);
                    });
                entry.interop = interop;
                entry.manager = manager;
            }
            shareInterop = entry.interop;
        }
        // Outside the lock: the share window can ask for the data right away
        // (OnDataRequested).
        winrt::check_hresult(shareInterop->ShowShareUIForWindow(hWnd));
        return true;
    } catch (...) {
        Wh_Log(L"Share window: error %08X", winrt::to_hresult().value);
        return false;
    }
}

// The window is detached or closed.
void Forget(HWND hWnd) {
    Entry entry;
    {
        std::lock_guard<std::mutex> lock(g_entriesMutex);
        if (!g_entries)
            return;
        auto it = g_entries->find(hWnd);
        if (it == g_entries->end())
            return;
        entry = std::move(it->second);
        g_entries->erase(it);
    }
    try {
        if (entry.manager)
            entry.manager.DataRequested(entry.token);
    } catch (...) {
    }
}

}  // namespace FinderShareUi

// Share: Windows' share window for the selection.
void FinderShare(WindowState* s) {
    MenuContext c;
    GetMenuContext(s, c);
    if (!c.view || !c.selection)
        return;
    if (!c.selected.empty()) {
        std::wstring title =
            c.selected.size() == 1
                ? std::wstring(PathFindFileNameW(c.selected[0].c_str()))
                : TrN(L"{0} item|{0} items", (int)c.selected.size());
        if (FinderShareUi::Share(s->hWnd, c.selected, title))
            return;
    }
    if (InvokeViewVerb(s, c.view.get(), SVGIO_SELECTION, "Windows.ModernShare",
                       L"Windows.ModernShare")) {
        return;
    }
    // The selection's own context menu, with the extended verbs, which has
    // Share when the view's menu doesn't.
    winrt::com_ptr<IContextMenu> menu;
    if (FAILED(c.selection->BindToHandler(nullptr, BHID_SFUIObject,
                                          IID_PPV_ARGS(menu.put()))) ||
        !menu) {
        return;
    }
    HMENU popup = CreatePopupMenu();
    if (!popup)
        return;
    menu->QueryContextMenu(popup, 0, 1, 0x7FFF,
                           CMF_NORMAL | CMF_EXTENDEDVERBS);
    CMINVOKECOMMANDINFOEX info{sizeof(info)};
    info.fMask = CMIC_MASK_UNICODE;
    info.hwnd = s->hWnd;
    info.lpVerb = "Windows.ModernShare";
    info.lpVerbW = L"Windows.ModernShare";
    info.nShow = SW_SHOWNORMAL;
    HRESULT hr =
        InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    if (FAILED(hr)) {
        // Older builds call it "Share".
        info.lpVerb = "Share";
        info.lpVerbW = L"Share";
        hr = InvokeModal(menu, reinterpret_cast<CMINVOKECOMMANDINFO*>(&info));
    }
    DestroyMenu(popup);
    if (FAILED(hr))
        Wh_Log(L"Share failed: %08X", (UINT)hr);
}

// The search field: Windows Search in the current folder, in this tab.
// The condition factory of Windows Search (structuredquery.h), declared
// here: an item whose name contains the text.
struct IFinderConditionFactory : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE MakeNot(ICondition* sub,
                                              BOOL simplify,
                                              ICondition** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeAndOr(int type,
                                                IEnumUnknown* subs,
                                                BOOL simplify,
                                                ICondition** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeLeaf(LPCWSTR propertyName,
                                               int operation,
                                               LPCWSTR valueType,
                                               PROPVARIANT const* value,
                                               ::IUnknown* propertyTerm,
                                               ::IUnknown* operationTerm,
                                               ::IUnknown* valueTerm,
                                               BOOL expand,
                                               ICondition** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE Resolve(ICondition* condition,
                                              int options,
                                              SYSTEMTIME const* reference,
                                              ICondition** result) = 0;
};
constexpr CLSID kClsidConditionFactory = {
    0xE03E85B0, 0x7BE3, 0x4000, {0xBA, 0x98, 0x6C, 0x13, 0xDE, 0x9F, 0xA4, 0x86}};
constexpr IID kIidConditionFactory = {
    0xA5EFE073, 0xB16F, 0x474F, {0x9F, 0x3E, 0x9F, 0x8B, 0x49, 0x7A, 0x3E, 0x08}};
constexpr int kCopValueContains = 9;  // COP_VALUE_CONTAINS

void FocusFinderSearch(WindowState* s);

// The current folder, as the search's scope (the caller frees it).
PIDLIST_ABSOLUTE CurrentFolderPidl(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return nullptr;
    auto folderView = view.try_as<IFolderView2>();
    winrt::com_ptr<IPersistFolder2> folder;
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (folderView &&
        SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(folder.put())))) {
        folder->GetCurFolder(&pidl);
    }
    return pidl;
}

// Searches the folder the field was opened in, in this tab: a search folder
// of Windows Search (ISearchFolderItemFactory) with the items whose name
// contains the text. Typing again searches again; an empty field goes back
// to the folder.
void RunFinderSearch(WindowState* s, std::wstring const& query) {
    // Before navigating: the field stays open while the view takes the
    // focus, and gets it back after.
    FocusFinderSearch(s);
    if (!s->searchScope)
        s->searchScope = CurrentFolderPidl(s);
    if (!s->searchScope)
        return;
    if (query.empty()) {
        if (s->searched) {
            s->searched = false;
            Navigate(s, s->searchScope, false);
            FocusFinderSearch(s);
        }
        return;
    }
    try {
        winrt::com_ptr<ISearchFolderItemFactory> factory;
        // CLSID_SearchFolderItemFactory.
        constexpr CLSID kClsidSearchFolderItemFactory = {
            0x14010E02, 0xBBBD, 0x41F0,
            {0x88, 0xE3, 0xED, 0xA3, 0x71, 0x21, 0x65, 0x84}};
        winrt::check_hresult(CoCreateInstance(
            kClsidSearchFolderItemFactory, nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(factory.put())));
        std::wstring title = TrF(L"Search Results in {0}",
                                 {GetPidlName(s->searchScope,
                                              SIGDN_NORMALDISPLAY)});
        factory->SetDisplayName(title.c_str());

        winrt::com_ptr<IShellItem> scopeItem;
        winrt::check_hresult(SHCreateItemFromIDList(
            s->searchScope, IID_PPV_ARGS(scopeItem.put())));
        winrt::com_ptr<IShellItemArray> scope;
        winrt::check_hresult(SHCreateShellItemArrayFromShellItem(
            scopeItem.get(), IID_PPV_ARGS(scope.put())));
        winrt::check_hresult(factory->SetScope(scope.get()));

        winrt::com_ptr<IFinderConditionFactory> conditions;
        winrt::check_hresult(CoCreateInstance(
            kClsidConditionFactory, nullptr, CLSCTX_INPROC_SERVER,
            kIidConditionFactory, conditions.put_void()));
        PROPVARIANT value{};
        value.vt = VT_LPWSTR;
        value.pwszVal = const_cast<LPWSTR>(query.c_str());
        winrt::com_ptr<ICondition> condition;
        winrt::check_hresult(conditions->MakeLeaf(
            L"System.ItemNameDisplay", kCopValueContains, nullptr, &value,
            nullptr, nullptr, nullptr, FALSE, condition.put()));
        winrt::check_hresult(factory->SetCondition(condition.get()));

        PIDLIST_ABSOLUTE results = nullptr;
        winrt::check_hresult(factory->GetIDList(&results));
        Navigate(s, results, false);
        ILFree(results);
        s->searched = true;
    } catch (...) {
        Wh_Log(L"Search: error %08X", winrt::to_hresult().value);
    }
    // The view took the focus: back to the field, to keep typing.
    FocusFinderSearch(s);
}

constexpr WCHAR kSearchClassName[] = L"MacOSFinderExplorerSearch_" WH_MOD_ID;
constexpr WCHAR kSearchFontProp[] = L"MacOSFinderExplorerSearchFont";
constexpr WCHAR kSearchBrushProp[] = L"MacOSFinderExplorerSearchBrush";
bool g_searchClassRegistered = false;
// The search's navigation moves the focus to the file list for a moment: the
// field doesn't close until then.
ULONGLONG g_searchKeepUntil = 0;
constexpr UINT_PTR kSearchTypeTimer = 1;
constexpr UINT kMsgSearchFocus = WM_APP + 1;

COLORREF SearchBackColor() {
    return g_darkMode ? RGB(0x2C, 0x2C, 0x2C) : RGB(0xF7, 0xF7, 0xF7);
}

COLORREF SearchTextColor() {
    return g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x1A, 0x1A, 0x1A);
}

// The overlay (GWLP_USERDATA of the search window), and its window state.
WindowState* SearchOwnerState(HWND search) {
    HWND overlay =
        reinterpret_cast<HWND>(GetWindowLongPtrW(search, GWLP_USERDATA));
    if (!overlay || !IsWindow(overlay))
        return nullptr;
    return reinterpret_cast<WindowState*>(
        GetWindowLongPtrW(overlay, GWLP_USERDATA));
}

void CloseFinderSearch(HWND search) {
    if (search && IsWindow(search))
        PostMessageW(search, WM_CLOSE, 0, 0);
}

LRESULT CALLBACK SearchEditSubclassProc(HWND hWnd,
                                        UINT uMsg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT_PTR uIdSubclass,
                                        DWORD_PTR dwRefData) {
    HWND search = reinterpret_cast<HWND>(dwRefData);
    switch (uMsg) {
        case WM_KEYDOWN:
            if (wParam == VK_RETURN) {
                // Right away, instead of after the typing pause.
                KillTimer(search, kSearchTypeTimer);
                SendMessageW(search, WM_TIMER, kSearchTypeTimer, 0);
                return 0;
            }
            if (wParam == VK_ESCAPE) {
                KillTimer(search, kSearchTypeTimer);
                WindowState* s = SearchOwnerState(search);
                if (s && s->overlay) {
                    PostMessageW(s->overlay, kMsgFinderCommand,
                                 kCmdFinderSearchCancel, 0);
                }
                g_searchKeepUntil = 0;
                CloseFinderSearch(search);
                return 0;
            }
            break;
        case WM_CHAR:
            // No beep for Enter and Escape.
            if (wParam == L'\r' || wParam == 27)
                return 0;
            break;
        case WM_KILLFOCUS:
            if (GetTickCount64() > g_searchKeepUntil)
                CloseFinderSearch(search);
            break;
        case WM_NCDESTROY:
            RemoveWindowSubclass(hWnd, SearchEditSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK SearchWndProc(HWND hWnd,
                               UINT uMsg,
                               WPARAM wParam,
                               LPARAM lParam) {
    switch (uMsg) {
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetTextColor(dc, SearchTextColor());
            SetBkColor(dc, SearchBackColor());
            return reinterpret_cast<LRESULT>(GetPropW(hWnd, kSearchBrushProp));
        }
        case WM_ERASEBKGND: {
            RECT rect;
            GetClientRect(hWnd, &rect);
            FillRect(reinterpret_cast<HDC>(wParam), &rect,
                     static_cast<HBRUSH>(GetPropW(hWnd, kSearchBrushProp)));
            return 1;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE &&
                GetTickCount64() > g_searchKeepUntil) {
                CloseFinderSearch(hWnd);
            }
            break;
        case WM_COMMAND:
            // Typing: the search runs once the typing pauses.
            if (HIWORD(wParam) == EN_CHANGE)
                SetTimer(hWnd, kSearchTypeTimer, 300, nullptr);
            break;
        case WM_TIMER:
            if (wParam == kSearchTypeTimer) {
                KillTimer(hWnd, kSearchTypeTimer);
                HWND edit = GetWindow(hWnd, GW_CHILD);
                int length = edit ? GetWindowTextLengthW(edit) : 0;
                std::wstring text(length + 1, L'\0');
                if (edit)
                    GetWindowTextW(edit, text.data(), length + 1);
                text.resize(length);
                WindowState* s = SearchOwnerState(hWnd);
                if (s && s->overlay) {
                    auto* payload = new std::wstring(std::move(text));
                    if (!PostMessageW(s->overlay, kMsgFinderSearch, 0,
                                      reinterpret_cast<LPARAM>(payload))) {
                        delete payload;
                    }
                }
                return 0;
            }
            break;
        case kMsgSearchFocus:
            SetForegroundWindow(hWnd);
            if (HWND edit = GetWindow(hWnd, GW_CHILD))
                SetFocus(edit);
            return 0;
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY: {
            WindowState* s = SearchOwnerState(hWnd);
            if (s && s->searchWindow == hWnd) {
                s->searchWindow = nullptr;
                if (s->overlay && !g_unloading) {
                    Relayout(s);
                    InvalidateRect(s->overlay, nullptr, FALSE);
                }
            }
            if (HANDLE font = RemovePropW(hWnd, kSearchFontProp))
                DeleteObject(font);
            if (HANDLE brush = RemovePropW(hWnd, kSearchBrushProp))
                DeleteObject(brush);
            break;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void FocusFinderSearch(WindowState* s) {
    if (s->searchWindow && IsWindow(s->searchWindow)) {
        g_searchKeepUntil = GetTickCount64() + 1500;
        PostMessageW(s->searchWindow, kMsgSearchFocus, 0, 0);
    }
}

// Opens the search field: the search pill widens to the left (the other pills
// move with it) and an edit window of the mod's own fills it, right of the
// magnifier.
void OpenFinderSearch(WindowState* s) {
    if (s->searchWindow && IsWindow(s->searchWindow)) {
        SetForegroundWindow(s->searchWindow);
        SetFocus(GetWindow(s->searchWindow, GW_CHILD));
        return;
    }
    if (IsRectEmpty(&s->finderBarRect))
        return;
    if (!g_searchClassRegistered || g_unloading)
        return;

    // A new search: of the folder shown now.
    if (s->searchScope)
        ILFree(s->searchScope);
    s->searchScope = CurrentFolderPidl(s);
    s->searched = false;

    HWND search = CreateWindowExW(
        WS_EX_TOOLWINDOW, kSearchClassName, L"", WS_POPUP, 0, 0, 0, 0,
        s->hWnd, nullptr, GetCurrentModuleHandle(), nullptr);
    if (!search)
        return;
    SetWindowLongPtrW(search, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(s->overlay));
    SetPropW(search, kSearchBrushProp, CreateSolidBrush(SearchBackColor()));
    // A plain rectangle inside the pill: no rounding, border or shadow.
    DWORD corner = 1;  // DWMWCP_DONOTROUND
    DwmSetWindowAttribute(search, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    COLORREF noBorder = 0xFFFFFFFE;  // DWMWA_COLOR_NONE
    DwmSetWindowAttribute(search, 34 /* DWMWA_BORDER_COLOR */, &noBorder,
                          sizeof(noBorder));

    // The pill widens now (MeasureHeader), the rest of the toolbar moves.
    s->searchWindow = search;
    Relayout(s);
    InvalidateRect(s->overlay, nullptr, FALSE);
    if (IsRectEmpty(&s->finderBarRect)) {
        DestroyWindow(search);
        return;
    }

    int fontHeight = Scale(s, 14);
    HFONT font = CreateFontW(-fontHeight, 0, 0, 0, FW_NORMAL, FALSE, FALSE,
                             FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                             DEFAULT_PITCH, L"Segoe UI Variable Text");
    if (font)
        SetPropW(search, kSearchFontProp, font);
    int editHeight = fontHeight + Scale(s, 6);
    int left = s->finderBarRect.right - Scale(s, kSearchOpenDip) +
               Scale(s, kSearchIconDip);
    int right = s->finderBarRect.right - Scale(s, 14);
    int barHeight = s->finderBarRect.bottom - s->finderBarRect.top;
    POINT origin{left,
                 s->finderBarRect.top + (barHeight - editHeight) / 2};
    ClientToScreen(s->hWnd, &origin);
    SetWindowPos(search, HWND_TOP, origin.x, origin.y, right - left,
                 editHeight, SWP_NOACTIVATE);

    HWND edit = CreateWindowExW(
        0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 0, 0,
        right - left, editHeight, search, nullptr, GetCurrentModuleHandle(),
        nullptr);
    if (!edit) {
        DestroyWindow(search);
        return;
    }
    if (font)
        SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    SendMessageW(edit, EM_SETCUEBANNER, TRUE,
                 reinterpret_cast<LPARAM>(Tr(L"Find")));
    SetWindowSubclass(edit, SearchEditSubclassProc, 0,
                      reinterpret_cast<DWORD_PTR>(search));
    ShowWindow(search, SW_SHOW);
    SetForegroundWindow(search);
    SetFocus(edit);
}

// The open search field, put back over its pill when File Explorer's window
// moves or changes size (it's a window of its own, placed in screen
// coordinates); Go to Folder closes then, like a sheet would.
void FollowFinderPopups(WindowState* s) {
    if (s->goToWindow && IsWindow(s->goToWindow))
        PostMessageW(s->goToWindow, WM_CLOSE, 0, 0);
    HWND search = s->searchWindow;
    if (!search || !IsWindow(search))
        return;
    if (IsRectEmpty(&s->finderBarRect) || IsIconic(s->hWnd)) {
        CloseFinderSearch(search);
        return;
    }
    int editHeight = Scale(s, 14) + Scale(s, 6);
    int left = s->finderBarRect.right - Scale(s, kSearchOpenDip) +
               Scale(s, kSearchIconDip);
    int right = s->finderBarRect.right - Scale(s, 14);
    int barHeight = s->finderBarRect.bottom - s->finderBarRect.top;
    POINT origin{left, s->finderBarRect.top + (barHeight - editHeight) / 2};
    ClientToScreen(s->hWnd, &origin);
    SetWindowPos(search, HWND_TOP, origin.x, origin.y, right - left,
                 editHeight, SWP_NOACTIVATE);
    if (HWND edit = GetWindow(search, GW_CHILD)) {
        SetWindowPos(edit, nullptr, 0, 0, right - left, editHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Go to Folder (Ctrl+Shift+G)
//
// File Explorer's address bar is hidden, like the Finder's; its Go to Folder
// sheet takes its place: a field under the toolbar where a path is typed
// (with File Explorer's own autocomplete), %variables% and ~ included.

constexpr WCHAR kGoToClassName[] = L"MacOSFinderExplorerGoTo_" WH_MOD_ID;
bool g_goToClassRegistered = false;

// Whether the focus or activation moving to `to` keeps Go to Folder open: it
// stays while the autocomplete list (a window of its own) is used.
bool GoToKeepsOpen(HWND window, HWND to) {
    return to && (GetAncestor(to, GA_ROOT) == window ||
                  IsWindowClass(to, L"Auto-Suggest Dropdown") ||
                  IsWindowClass(GetAncestor(to, GA_ROOT),
                                L"Auto-Suggest Dropdown"));
}

LRESULT CALLBACK GoToEditSubclassProc(HWND hWnd,
                                      UINT uMsg,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      UINT_PTR uIdSubclass,
                                      DWORD_PTR dwRefData) {
    HWND window = reinterpret_cast<HWND>(dwRefData);
    switch (uMsg) {
        case WM_KEYDOWN:
            if (wParam == VK_RETURN) {
                int length = GetWindowTextLengthW(hWnd);
                std::wstring text(length + 1, L'\0');
                GetWindowTextW(hWnd, text.data(), length + 1);
                text.resize(length);
                WindowState* s = SearchOwnerState(window);
                if (s && s->overlay && !text.empty()) {
                    auto* payload = new std::wstring(std::move(text));
                    if (!PostMessageW(s->overlay, kMsgFinderGoTo, 0,
                                      reinterpret_cast<LPARAM>(payload))) {
                        delete payload;
                    }
                }
                PostMessageW(window, WM_CLOSE, 0, 0);
                return 0;
            }
            if (wParam == VK_ESCAPE) {
                PostMessageW(window, WM_CLOSE, 0, 0);
                return 0;
            }
            break;
        case WM_CHAR:
            if (wParam == L'\r' || wParam == 27)
                return 0;
            break;
        case WM_KILLFOCUS: {
            // Not when the focus goes to the autocomplete list.
            if (!GoToKeepsOpen(window, reinterpret_cast<HWND>(wParam)))
                PostMessageW(window, WM_CLOSE, 0, 0);
            break;
        }
        case WM_NCDESTROY:
            RemoveWindowSubclass(hWnd, GoToEditSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK GoToWndProc(HWND hWnd,
                             UINT uMsg,
                             WPARAM wParam,
                             LPARAM lParam) {
    switch (uMsg) {
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetTextColor(dc, SearchTextColor());
            SetBkColor(dc, SearchBackColor());
            return reinterpret_cast<LRESULT>(GetPropW(hWnd, kSearchBrushProp));
        }
        case WM_ERASEBKGND: {
            RECT rect;
            GetClientRect(hWnd, &rect);
            FillRect(reinterpret_cast<HDC>(wParam), &rect,
                     static_cast<HBRUSH>(GetPropW(hWnd, kSearchBrushProp)));
            return 1;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE) {
                if (!GoToKeepsOpen(hWnd, reinterpret_cast<HWND>(lParam)))
                    PostMessageW(hWnd, WM_CLOSE, 0, 0);
            }
            break;
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY: {
            WindowState* s = SearchOwnerState(hWnd);
            if (s && s->goToWindow == hWnd)
                s->goToWindow = nullptr;
            if (HANDLE font = RemovePropW(hWnd, kSearchFontProp))
                DeleteObject(font);
            if (HANDLE brush = RemovePropW(hWnd, kSearchBrushProp))
                DeleteObject(brush);
            break;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

void OpenGoToFolder(WindowState* s) {
    if (s->goToWindow && IsWindow(s->goToWindow)) {
        SetForegroundWindow(s->goToWindow);
        SetFocus(GetWindow(s->goToWindow, GW_CHILD));
        return;
    }
    if (!g_goToClassRegistered || g_unloading)
        return;
    // Centered over the panel, just under the toolbar.
    RECT panel = PanelRect(s);
    int width = std::min<int>(Scale(s, 460), panel.right - panel.left -
                                                 Scale(s, 32));
    if (width < Scale(s, 120))
        return;
    int fontHeight = Scale(s, 14);
    int pad = Scale(s, 8);
    int editHeight = fontHeight + Scale(s, 6);
    int height = editHeight + 2 * pad;
    POINT origin{(panel.left + panel.right - width) / 2,
                 std::max<int>(panel.top, s->tabTop) + Scale(s, 8)};
    ClientToScreen(s->hWnd, &origin);

    HWND window = CreateWindowExW(WS_EX_TOOLWINDOW, kGoToClassName, L"",
                                  WS_POPUP, origin.x, origin.y, width, height,
                                  s->hWnd, nullptr, GetCurrentModuleHandle(),
                                  nullptr);
    if (!window)
        return;
    SetWindowLongPtrW(window, GWLP_USERDATA,
                      reinterpret_cast<LONG_PTR>(s->overlay));
    SetPropW(window, kSearchBrushProp, CreateSolidBrush(SearchBackColor()));
    // A rounded sheet with the system's shadow.
    DWORD corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(window, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    BOOL dark = g_darkMode;
    DwmSetWindowAttribute(window, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */,
                          &dark, sizeof(dark));
    HFONT font = CreateFontW(-fontHeight, 0, 0, 0, FW_NORMAL, FALSE, FALSE,
                             FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                             DEFAULT_PITCH, L"Segoe UI Variable Text");
    if (font)
        SetPropW(window, kSearchFontProp, font);
    HWND edit = CreateWindowExW(
        0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, pad, pad,
        width - 2 * pad, editHeight, window, nullptr,
        GetCurrentModuleHandle(), nullptr);
    if (!edit) {
        DestroyWindow(window);
        return;
    }
    s->goToWindow = window;
    if (font)
        SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    SendMessageW(edit, EM_SETCUEBANNER, TRUE,
                 reinterpret_cast<LPARAM>(Tr(L"Go to folder")));
    // The current folder, selected, like the Finder's sheet keeps the last
    // path typed.
    if (PIDLIST_ABSOLUTE pidl = CurrentFolderPidl(s)) {
        std::wstring path = GetPidlName(pidl, SIGDN_FILESYSPATH);
        ILFree(pidl);
        if (!path.empty()) {
            SetWindowTextW(edit, path.c_str());
            SendMessageW(edit, EM_SETSEL, 0, -1);
        }
    }
    SHAutoComplete(edit, SHACF_FILESYS_DIRS | SHACF_AUTOSUGGEST_FORCE_ON |
                             SHACF_AUTOAPPEND_FORCE_OFF);
    SetWindowSubclass(edit, GoToEditSubclassProc, 0,
                      reinterpret_cast<DWORD_PTR>(window));
    ShowWindow(window, SW_SHOW);
    SetForegroundWindow(window);
    SetFocus(edit);
}

// Navigates to a typed path: %variables% and a leading ~ expanded; anything
// SHParseDisplayName takes (paths, shell: folders, ::{CLSID}) goes. A path
// that doesn't exist beeps.
void GoToTypedPath(WindowState* s, std::wstring path) {
    while (!path.empty() && iswspace(path.back()))
        path.pop_back();
    size_t start = 0;
    while (start < path.size() && iswspace(path[start]))
        start++;
    path.erase(0, start);
    if (path.size() >= 2 && path.front() == L'"' && path.back() == L'"')
        path = path.substr(1, path.size() - 2);
    if (path.empty())
        return;
    if (path[0] == L'~' && (path.size() == 1 || path[1] == L'\\' ||
                            path[1] == L'/')) {
        path = ExpandEnv(L"%USERPROFILE%") + path.substr(1);
    }
    path = ExpandEnv(path);
    for (auto& c : path) {
        if (c == L'/')
            c = L'\\';
    }
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (FAILED(SHParseDisplayName(path.c_str(), nullptr, &pidl, 0, nullptr)) ||
        !pidl) {
        MessageBeep(MB_ICONWARNING);
        return;
    }
    // A file: the folder it's in.
    SFGAOF attributes = SFGAO_FOLDER;
    winrt::com_ptr<IShellItem> item;
    if (SUCCEEDED(SHCreateItemFromIDList(pidl, IID_PPV_ARGS(item.put()))) &&
        SUCCEEDED(item->GetAttributes(SFGAO_FOLDER, &attributes)) &&
        !(attributes & SFGAO_FOLDER)) {
        ILRemoveLastID(pidl);
    }
    Navigate(s, pidl, false);
    ILFree(pidl);
}

// Drags the current folder from the title's icon, like the Finder's proxy
// icon: dropped on a folder it's copied there, with Alt a shortcut is made.
// Moving isn't offered, so that the open folder can't be moved away by
// mistake.
namespace QuickLook {
bool Show(WindowState* s);
}

// The window menu (Restore, Move, Size, Minimize, Maximize, Close) at the
// window's top left, as Alt+Space shows it: Windows doesn't for a window
// without WS_SYSMENU. Its items are enabled for the window's state here,
// which Windows would do itself.
void ShowWindowMenu(WindowState* s) {
    HWND hWnd = s->hWnd;
    // The window has no system menu of its own without WS_SYSMENU (taken
    // away for the macOS window buttons): Windows' standard one, in the
    // user's language, is borrowed from a hidden window made for it.
    HWND helper = CreateWindowExW(WS_EX_TOOLWINDOW, L"STATIC", L"",
                                  WS_OVERLAPPEDWINDOW, 0, 0, 0, 0, nullptr,
                                  nullptr, nullptr, nullptr);
    HMENU menu = helper ? GetSystemMenu(helper, FALSE) : nullptr;
    if (!menu) {
        if (helper)
            DestroyWindow(helper);
        return;
    }
    bool zoomed = IsZoomed(hWnd);
    bool iconic = IsIconic(hWnd);
    auto enable = [menu](UINT command, bool on) {
        EnableMenuItem(menu, command,
                       MF_BYCOMMAND | (on ? MF_ENABLED : MF_GRAYED));
    };
    enable(SC_RESTORE, zoomed || iconic);
    enable(SC_MOVE, !zoomed && !iconic);
    enable(SC_SIZE, !zoomed && !iconic);
    enable(SC_MINIMIZE, !iconic);
    enable(SC_MAXIMIZE, !zoomed);
    enable(SC_CLOSE, true);
    RECT window;
    GetWindowRect(hWnd, &window);
    POINT pt{window.left + Scale(s, 8), window.top + Scale(s, 8)};
    if (s->tabTop > 0) {
        POINT top{0, s->tabTop};
        ClientToScreen(hWnd, &top);
        pt.y = top.y;
    }
    UINT command = TrackPopupMenuEx(
        menu, TPM_RETURNCMD | TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RIGHTBUTTON,
        pt.x, pt.y, hWnd, nullptr);
    DestroyWindow(helper);
    if (command && IsWindow(hWnd))
        PostMessageW(hWnd, WM_SYSCOMMAND, command, 0);
}

void HandleFinderCommand(WindowState* s, int command) {
    if (g_unloading)
        return;
    POINT pt;
    GetCursorPos(&pt);
    if (command >= kCmdFinderView && command < kCmdFinderView + 4) {
        FinderSetView(s, command - kCmdFinderView);
        return;
    }
    if (command >= kCmdFinderPlace && command < kCmdFinderPlace + 4) {
        static const KNOWNFOLDERID* const kPlaces[] = {
            &FOLDERID_Profile, &FOLDERID_Desktop, &FOLDERID_Documents,
            &FOLDERID_Downloads};
        PIDLIST_ABSOLUTE pidl = nullptr;
        if (SUCCEEDED(SHGetKnownFolderIDList(
                *kPlaces[command - kCmdFinderPlace], 0, nullptr, &pidl)) &&
            pidl) {
            Navigate(s, pidl, false);
            ILFree(pidl);
        }
        return;
    }
    switch (command) {
        case kCmdFinderBack:
            RunNavCommand(s, 0);
            break;
        case kCmdFinderForward:
            RunNavCommand(s, 1);
            break;
        case kCmdFinderGetInfo: {
            MenuContext c;
            GetMenuContext(s, c);
            if (c.selection || !c.folder.empty())
                ShowProperties(s, c);
            else
                MessageBeep(MB_ICONWARNING);
            break;
        }
        case kCmdFinderGroup:
            ShowFinderGroupMenu(s, pt);
            break;
        case kCmdFinderShare:
            FinderShare(s);
            break;
        case kCmdFinderTag:
            if (g_tagsEnabled)
                Tags::ShowButtonMenu(s, pt);
            break;
        case kCmdFinderMore:
            ShowFinderMoreMenu(s, pt);
            break;
        case kCmdFinderSearch:
            OpenFinderSearch(s);
            break;
        case kCmdFinderPathMenu:
            ShowFinderPathMenu(s);
            break;
        case kCmdFinderCloseTab:
            SendExplorerShortcut(s, {VK_CONTROL, 'W'});
            break;
        case kCmdFinderGoTo:
            OpenGoToFolder(s);
            break;
        case kCmdFinderQuickLook:
            if (g_quickLookEnabled)
                QuickLook::Show(s);
            break;
        case kCmdFinderWindowMenu:
            ShowWindowMenu(s);
            break;
        case kCmdFinderToggleHidden:
            ToggleShellState(SSF_SHOWALLOBJECTS);
            break;
        case kCmdFinderSearchCancel:
            // Escape: back to the folder that was searched.
            if (s->searched && s->searchScope)
                Navigate(s, s->searchScope, false);
            s->searched = false;
            break;
        case kCmdFinderDrag:
            // The mouse button is still down (physically: the queue's state
            // can lag behind): the system moves the window until it's
            // released. Started with the button up, the move would follow
            // the mouse until the next click.
            if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
                ReleaseCapture();
                HWND hWnd = s->hWnd;
                ModalCalls::Scope modal(ModalCalls::Kind::Move, hWnd);
                SendMessageW(hWnd, WM_SYSCOMMAND, SC_MOVE | HTCAPTION, 0);
            }
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Quick Look
//
// Space shows the selected item in a window over the middle of File Explorer,
// like the Finder's Quick Look: pictures as a big picture, PDF, Office and
// text files through the preview handlers Windows' preview pane uses, other
// text files as text, videos and documents without a handler as their
// thumbnail, and anything else (folders too) as a card with its icon, kind,
// size and date. With the window open, the arrow keys move through the files
// and the window follows; Space or Escape close it. Finding and starting the
// preview handler follows the "Quick Look" mod by David Ravelo (MIT license).

namespace QuickLook {

constexpr WCHAR kClassName[] = L"MacOSFinderExplorerQuickLook_" WH_MOD_ID;
constexpr UINT kMsgLoaded = WM_APP + 1;
// The preview handler thread started (lParam 1) or couldn't start (0) the
// handler of a load (wParam: its generation).
constexpr UINT kMsgHandlerDone = WM_APP + 2;
constexpr UINT_PTR kTimerFollow = 1;
constexpr UINT_PTR kTimerShow = 2;
// A preview handler that doesn't answer is given up after this long.
constexpr UINT_PTR kTimerHandler = 3;
constexpr UINT kHandlerTimeoutMs = 12000;
constexpr float kHeaderH = 44;
constexpr float kButton = 26;
constexpr int kTextLimit = 512 * 1024;

bool g_registered = false;
std::mutex g_windowsMutex;
std::vector<HWND> g_windows;

enum class Kind { Loading, Image, Handler, Text, Card };

// A load, done on a worker thread: the picture, the text or the card's
// details. Posted back to the window (kMsgLoaded), which drops it if another
// item was chosen meanwhile.
struct Load {
    HWND hWnd = nullptr;
    unsigned generation = 0;
    std::shared_ptr<std::atomic<unsigned>> current;
    std::wstring parsing;
    std::wstring path;
    bool folder = false;
    bool picture = false;  // A picture: the image itself, not a thumbnail.
    bool tryText = false;
    // Only in the cloud: nothing may read its contents (that downloads it).
    bool cloudOnly = false;
    int pixels = 1600;
    // Results.
    std::vector<BYTE> bgra;  // Premultiplied, top-down.
    int width = 0;
    int height = 0;
    bool card = false;
    std::wstring text;
    std::wstring kind, size, modified, items;
};

struct PreviewHost;

struct View {
    HWND hWnd = nullptr;
    HWND explorer = nullptr;
    UINT dpi = 96;
    unsigned generation = 0;
    std::shared_ptr<std::atomic<unsigned>> current =
        std::make_shared<std::atomic<unsigned>>(0);
    std::wstring parsing, path, name, openLabel;
    PIDLIST_ABSOLUTE pidl = nullptr;
    bool folder = false;
    Kind kind = Kind::Loading;
    std::vector<BYTE> bgra;
    int imageW = 0;
    int imageH = 0;
    std::wstring info[3];
    winrt::com_ptr<ID2D1DCRenderTarget> rt;
    winrt::com_ptr<ID2D1Bitmap> bitmap;
    // The thread that owns this window's preview handler, made with the
    // first one (EnsureHost). The handler itself never comes to this thread.
    PreviewHost* host = nullptr;
    // When the last preview handler was asked for or shown: its program can
    // come to the front for a moment (IsHandlerWindow).
    ULONGLONG handlerTime = 0;
    CLSID handlerClsid{};
    // A load waiting for its handler: what to show instead if none starts.
    bool fallbackTryText = false;
    // WM_DESTROY came: no new handler thread.
    bool closing = false;
    HWND edit = nullptr;
    HFONT editFont = nullptr;
    HBRUSH editBrush = nullptr;
    int hover = 0;  // 1: close, 2: full screen, 3: open.
    bool tracking = false;
    bool shown = false;
    bool userSized = false;
    bool fullScreen = false;
    RECT restore{};
    // Set during LoadItemNow: a shell item's own code (a namespace
    // extension's, asked for names and attributes) can call another
    // apartment, and COM handles this thread's messages meanwhile; a load or
    // a close that comes then waits. Preview handlers aren't started here
    // anymore (PreviewHost).
    bool busy = false;
    // The window was destroyed during a load (with its File Explorer
    // window): `delete` waits until the load returns (LoadItem).
    bool destroyed = false;
    bool closePending = false;
};

thread_local View* t_view;

// PKEY_ItemTypeText, PKEY_Size, PKEY_DateModified.
constexpr GUID kStorageProps = {
    0xB725F130,
    0x47EF,
    0x101A,
    {0xA5, 0xF1, 0x02, 0x60, 0x8C, 0x9E, 0xEB, 0xAC}};
constexpr PROPERTYKEY kKeyKind = {kStorageProps, 4};
constexpr PROPERTYKEY kKeySize = {kStorageProps, 12};
constexpr PROPERTYKEY kKeyModified = {kStorageProps, 14};

float Scale(View* v) {
    return v->dpi / 96.0f;
}

// Header buttons, in DIPs: close and full screen at the left, Open at the
// right.
D2D1_RECT_F CloseRect() {
    return {12, (kHeaderH - kButton) / 2, 12 + kButton,
            (kHeaderH + kButton) / 2};
}

D2D1_RECT_F FullScreenRect() {
    return {44, (kHeaderH - kButton) / 2, 44 + kButton,
            (kHeaderH + kButton) / 2};
}

// The shared formats (InitRendering), released in UninitRendering.
winrt::com_ptr<IDWriteTextFormat> TitleFormat() {
    return g_text.semibold13Center;
}

winrt::com_ptr<IDWriteTextFormat> ButtonFormat() {
    return g_text.center12;
}

winrt::com_ptr<IDWriteTextFormat> GlyphFormat() {
    return g_text.icon11;
}

winrt::com_ptr<IDWriteTextFormat> CardNameFormat() {
    return g_text.cardName;
}

winrt::com_ptr<IDWriteTextFormat> CardInfoFormat() {
    return g_text.label;
}

float TextWidth(IDWriteTextFormat* format, std::wstring const& text) {
    winrt::com_ptr<IDWriteTextLayout> layout;
    DWRITE_TEXT_METRICS metrics{};
    if (format && g_dwriteFactory &&
        SUCCEEDED(g_dwriteFactory->CreateTextLayout(
            text.c_str(), (UINT32)text.size(), format, 4000, 40,
            layout.put())) &&
        SUCCEEDED(layout->GetMetrics(&metrics))) {
        return metrics.widthIncludingTrailingWhitespace;
    }
    return text.size() * 7.0f;
}

D2D1_RECT_F OpenRect(View* v) {
    RECT client;
    GetClientRect(v->hWnd, &client);
    float width = client.right / Scale(v);
    float w = std::min(TextWidth(ButtonFormat().get(), v->openLabel) + 24,
                       std::max(60.0f, width / 2 - 90));
    return {width - 12 - w, (kHeaderH - kButton) / 2, width - 12,
            (kHeaderH + kButton) / 2};
}

bool InRect(D2D1_RECT_F const& r, float x, float y) {
    return x >= r.left && x < r.right && y >= r.top && y < r.bottom;
}

int HitButton(View* v, float x, float y) {
    if (InRect(CloseRect(), x, y))
        return 1;
    if (InRect(FullScreenRect(), x, y))
        return 2;
    if (!v->openLabel.empty() && InRect(OpenRect(v), x, y))
        return 3;
    return 0;
}

// The part under the header, in pixels.
RECT BodyRect(View* v) {
    RECT client;
    GetClientRect(v->hWnd, &client);
    client.top = std::min<LONG>(client.bottom,
                                (LONG)std::lround(kHeaderH * Scale(v)));
    return client;
}

////////////////////////////////////////////////////////////////////////////////
// Loading (worker thread)

// An HBITMAP as premultiplied, top-down pixels. A picture without any alpha
// (most JPEG thumbnails) comes fully transparent and is made opaque.
bool BitmapPixels(HBITMAP bitmap, Load* r) {
    BITMAP info{};
    if (!GetObjectW(bitmap, sizeof(info), &info) || info.bmWidth <= 0 ||
        info.bmHeight == 0) {
        return false;
    }
    int w = info.bmWidth;
    int h = std::abs(info.bmHeight);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    r->bgra.resize((size_t)w * h * 4);
    HDC dc = GetDC(nullptr);
    int lines = GetDIBits(dc, bitmap, 0, h, r->bgra.data(), &bi,
                          DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (lines != h) {
        r->bgra.clear();
        return false;
    }
    bool anyAlpha = false;
    for (size_t i = 3; i < r->bgra.size(); i += 4) {
        if (r->bgra[i]) {
            anyAlpha = true;
            break;
        }
    }
    for (size_t i = 0; i < r->bgra.size(); i += 4) {
        BYTE* p = &r->bgra[i];
        if (!anyAlpha) {
            p[3] = 255;
        } else {
            p[0] = std::min(p[0], p[3]);
            p[1] = std::min(p[1], p[3]);
            p[2] = std::min(p[2], p[3]);
        }
    }
    r->width = w;
    r->height = h;
    return true;
}

bool GetImage(IShellItem* item, int size, SIIGBF flags, Load* r) {
    winrt::com_ptr<IShellItemImageFactory> factory;
    HBITMAP bitmap = nullptr;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(factory.put()))) ||
        FAILED(factory->GetImage({size, size}, flags, &bitmap)) || !bitmap) {
        return false;
    }
    bool ok = BitmapPixels(bitmap, r);
    DeleteObject(bitmap);
    return ok;
}

// Text: what has no zero bytes and almost no control characters in its first
// 8 KB, or starts with a byte order mark. Files only in the cloud aren't read
// (that would download them).
bool ReadText(Load* r) {
    DWORD attributes = GetFileAttributesW(r->path.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES ||
        (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_OFFLINE |
                       0x00400000 /* RECALL_ON_DATA_ACCESS */ |
                       0x00040000 /* RECALL_ON_OPEN */))) {
        return false;
    }
    HANDLE file = CreateFileW(r->path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE |
                                  FILE_SHARE_DELETE,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return false;
    LARGE_INTEGER fileSize{};
    GetFileSizeEx(file, &fileSize);
    std::string bytes;
    bytes.resize((size_t)std::min<LONGLONG>(fileSize.QuadPart, kTextLimit));
    DWORD read = 0;
    bool ok = bytes.empty() ||
              ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read, nullptr);
    CloseHandle(file);
    if (!ok || fileSize.QuadPart == 0)
        return false;
    bytes.resize(read);
    bool truncated = fileSize.QuadPart > (LONGLONG)bytes.size();

    std::wstring text;
    auto bom = [&](const char* mark, size_t n) {
        return bytes.size() >= n && memcmp(bytes.data(), mark, n) == 0;
    };
    if (bom("\xFF\xFE", 2) || bom("\xFE\xFF", 2)) {
        bool bigEndian = bytes[0] == '\xFE';
        for (size_t i = 2; i + 1 < bytes.size(); i += 2) {
            BYTE a = bytes[i], b = bytes[i + 1];
            text += (WCHAR)(bigEndian ? (a << 8 | b) : (b << 8 | a));
        }
    } else {
        size_t start = bom("\xEF\xBB\xBF", 3) ? 3 : 0;
        size_t check = std::min<size_t>(bytes.size(), 8192);
        size_t control = 0;
        for (size_t i = start; i < check; i++) {
            BYTE c = bytes[i];
            if (c == 0)
                return false;
            if (c < 0x09 || (c > 0x0D && c < 0x20 && c != 0x1B))
                control++;
        }
        if (control * 100 > check)
            return false;
        if (truncated) {
            // Not in the middle of a character: cut after the last line, or,
            // in a file without lines (minified JSON), before a character
            // whose UTF-8 bytes were cut off.
            size_t end = bytes.rfind('\n');
            if (end != std::string::npos && end > start) {
                bytes.resize(end + 1);
            } else {
                size_t keep = bytes.size();
                while (keep > start &&
                       (static_cast<BYTE>(bytes[keep - 1]) & 0xC0) == 0x80) {
                    keep--;
                }
                if (keep > start && static_cast<BYTE>(bytes[keep - 1]) >= 0xC0)
                    keep--;
                // Only when the bytes cut were a character's: plain ASCII
                // or another code page keeps them.
                if (bytes.size() - keep <= 3)
                    bytes.resize(keep);
            }
        }
        auto decode = [&](UINT codePage, DWORD flags) {
            int n = MultiByteToWideChar(codePage, flags, bytes.data() + start,
                                        (int)(bytes.size() - start), nullptr,
                                        0);
            if (n <= 0)
                return false;
            text.resize(n);
            MultiByteToWideChar(codePage, flags, bytes.data() + start,
                                (int)(bytes.size() - start), text.data(), n);
            return true;
        };
        if (!decode(CP_UTF8, MB_ERR_INVALID_CHARS) && !decode(CP_ACP, 0))
            return false;
    }
    // The edit control wants CR LF.
    r->text.reserve(text.size() + text.size() / 16 + 8);
    for (size_t i = 0; i < text.size(); i++) {
        WCHAR c = text[i];
        if (c == L'\0')
            c = L' ';
        if (c == L'\n' && (i == 0 || text[i - 1] != L'\r'))
            r->text += L'\r';
        r->text += c;
        if (c == L'\r' && (i + 1 >= text.size() || text[i + 1] != L'\n'))
            r->text += L'\n';
    }
    if (truncated)
        r->text += L"\r\n\u2026";
    return true;
}

std::wstring FormatDate(FILETIME const& time) {
    FILETIME local;
    SYSTEMTIME st;
    if (!FileTimeToLocalFileTime(&time, &local) ||
        !FileTimeToSystemTime(&local, &st)) {
        return {};
    }
    WCHAR date[128] = L"", clock[64] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &st, nullptr,
                    date, ARRAYSIZE(date), nullptr);
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &st, nullptr,
                    clock, ARRAYSIZE(clock));
    return std::wstring(date) + L", " + clock;
}

// From the file system's own properties only (GPS_FASTPROPERTIESONLY): a
// property handler would open the file, which downloads one only in the
// cloud.
void ReadDetails(IShellItem* item, Load* r) {
    winrt::com_ptr<IShellItem2> item2;
    winrt::com_ptr<IPropertyStore> store;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(item2.put()))) ||
        FAILED(item2->GetPropertyStore(GPS_FASTPROPERTIESONLY,
                                       IID_PPV_ARGS(store.put())))) {
        return;
    }
    PROPVARIANT value;
    PropVariantInit(&value);
    if (SUCCEEDED(store->GetValue(kKeyKind, &value))) {
        PWSTR kind = nullptr;
        if (SUCCEEDED(PropVariantToStringAlloc(value, &kind)) && kind) {
            r->kind = kind;
            CoTaskMemFree(kind);
        }
        PropVariantClear(&value);
    }
    ULONGLONG size = 0;
    bool hasSize = false;
    if (!r->folder && SUCCEEDED(store->GetValue(kKeySize, &value))) {
        hasSize = SUCCEEDED(PropVariantToUInt64(value, &size));
        PropVariantClear(&value);
    }
    WCHAR sizeText[64];
    if (hasSize &&
        SUCCEEDED(StrFormatByteSizeEx(size, SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT,
                                      sizeText, ARRAYSIZE(sizeText)))) {
        r->size = sizeText;
    }
    FILETIME modified{};
    bool hasModified = false;
    if (SUCCEEDED(store->GetValue(kKeyModified, &value))) {
        // A file system date: a FILETIME in UTC.
        if (value.vt == VT_FILETIME) {
            modified = value.filetime;
            hasModified = true;
        }
        PropVariantClear(&value);
    }
    if (hasModified && (modified.dwLowDateTime || modified.dwHighDateTime)) {
        std::wstring date = FormatDate(modified);
        if (!date.empty())
            r->modified = TrF(L"Modified {0}", {date});
    }
    // A folder's items, counted for a moment at most.
    if (r->folder && !r->path.empty()) {
        WIN32_FIND_DATAW data;
        std::wstring pattern = r->path;
        if (pattern.back() != L'\\')
            pattern += L'\\';
        pattern += L'*';
        HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &data,
                                       FindExSearchNameMatch, nullptr,
                                       FIND_FIRST_EX_LARGE_FETCH);
        if (find != INVALID_HANDLE_VALUE) {
            int count = 0;
            bool complete = true;
            ULONGLONG start = GetTickCount64();
            do {
                if (wcscmp(data.cFileName, L".") != 0 &&
                    wcscmp(data.cFileName, L"..") != 0 &&
                    !(data.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN)) {
                    count++;
                }
                if (GetTickCount64() - start > 500 ||
                    r->current->load() != r->generation) {
                    complete = false;
                    break;
                }
            } while (FindNextFileW(find, &data));
            FindClose(find);
            if (complete)
                r->items = TrN(L"{0} item|{0} items", count);
        }
    }
}

// The card of a file only in the cloud, from what Windows knows without the
// file: the icon of its type, its type's name and the file system's size and
// date. Not the shell item's icon or properties: their handlers may read the
// file, which downloads it.
void CloudCard(Load* r) {
    r->card = true;
    PCWSTR extension = PathFindExtensionW(r->path.c_str());
    SHFILEINFOW info{};
    if (SHGetFileInfoW(*extension ? extension : L".", FILE_ATTRIBUTE_NORMAL,
                       &info, sizeof(info),
                       SHGFI_USEFILEATTRIBUTES | SHGFI_SYSICONINDEX)) {
        winrt::com_ptr<IImageList> list;
        HICON icon = nullptr;
        if (SUCCEEDED(SHGetImageList(SHIL_JUMBO, IID_PPV_ARGS(list.put()))) &&
            SUCCEEDED(list->GetIcon(info.iIcon, ILD_TRANSPARENT, &icon)) &&
            icon) {
            BITMAPINFO bi{};
            bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
            bi.bmiHeader.biWidth = 256;
            bi.bmiHeader.biHeight = -256;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            void* bits = nullptr;
            HDC dc = CreateCompatibleDC(nullptr);
            HBITMAP bitmap =
                CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (dc && bitmap) {
                HGDIOBJ old = SelectObject(dc, bitmap);
                DrawIconEx(dc, 0, 0, icon, 256, 256, 0, nullptr, DI_NORMAL);
                SelectObject(dc, old);
                BitmapPixels(bitmap, r);
            }
            if (bitmap)
                DeleteObject(bitmap);
            if (dc)
                DeleteDC(dc);
            DestroyIcon(icon);
        }
    }
    WCHAR kind[256] = L"";
    DWORD length = ARRAYSIZE(kind);
    if (*extension &&
        SUCCEEDED(AssocQueryStringW(ASSOCF_INIT_IGNOREUNKNOWN,
                                    ASSOCSTR_FRIENDLYDOCNAME, extension,
                                    nullptr, kind, &length))) {
        r->kind = kind;
    }
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (GetFileAttributesExW(r->path.c_str(), GetFileExInfoStandard, &data)) {
        WCHAR sizeText[64];
        ULONGLONG size =
            (ULONGLONG(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
        if (SUCCEEDED(StrFormatByteSizeEx(
                size, SFBS_FLAGS_ROUND_TO_NEAREST_DISPLAYED_DIGIT, sizeText,
                ARRAYSIZE(sizeText)))) {
            r->size = sizeText;
        }
        std::wstring date = FormatDate(data.ftLastWriteTime);
        if (!date.empty())
            r->modified = TrF(L"Modified {0}", {date});
    }
}

DWORD WINAPI LoadThread(LPVOID param) {
    auto* r = static_cast<Load*>(param);
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    // In a block of its own: the item is released before CoUninitialize.
    {
        winrt::com_ptr<IShellItem> item;
        if (!g_unloading && r->current->load() == r->generation &&
            SUCCEEDED(SHCreateItemFromParsingName(r->parsing.c_str(), nullptr,
                                                  IID_PPV_ARGS(item.put())))) {
            bool done = false;
            if (r->tryText && !r->path.empty())
                done = ReadText(r);
            // A file only in the cloud gets no picture of its contents: even
            // a cached thumbnail can be refreshed by Windows afterwards,
            // which reads the file and so downloads it. Its card instead,
            // as the Finder shows a file that's only in iCloud.
            if (!done && !r->folder && !r->cloudOnly) {
                SIIGBF flags = SIIGBF_RESIZETOFIT;
                if (!r->picture)
                    flags |= SIIGBF_THUMBNAILONLY;
                done = GetImage(item.get(), r->pixels, flags, r);
            }
            if (!done && r->cloudOnly) {
                CloudCard(r);
            } else if (!done) {
                r->card = true;
                GetImage(item.get(), 256, SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK,
                         r);
                ReadDetails(item.get(), r);
            }
        }
    }
    if (SUCCEEDED(co))
        CoUninitialize();
    if (g_unloading || r->current->load() != r->generation ||
        !PostMessageW(r->hWnd, kMsgLoaded, 0, reinterpret_cast<LPARAM>(r))) {
        delete r;
    }
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Preview handlers

constexpr WCHAR kPreviewHandlerKey[] =
    L"{8895b1c6-b41f-4c1c-a562-0d564250836f}";

bool FindHandler(std::wstring const& extension, CLSID* clsid) {
    if (extension.empty())
        return false;
    WCHAR value[128] = L"";
    DWORD length = ARRAYSIZE(value);
    if (SUCCEEDED(AssocQueryStringW(ASSOCF_INIT_DEFAULTTOSTAR,
                                    ASSOCSTR_SHELLEXTENSION, extension.c_str(),
                                    kPreviewHandlerKey, value, &length)) &&
        value[0] && SUCCEEDED(CLSIDFromString(value, clsid))) {
        return true;
    }
    std::wstring key = L"SystemFileAssociations\\" + extension +
                       L"\\ShellEx\\" + kPreviewHandlerKey;
    DWORD size = sizeof(value);
    return RegGetValueW(HKEY_CLASSES_ROOT, key.c_str(), nullptr, RRF_RT_REG_SZ,
                        nullptr, value, &size) == ERROR_SUCCESS &&
           value[0] && SUCCEEDED(CLSIDFromString(value, clsid));
}

// A handler may have an interface and still refuse it, so each way of giving
// it the file is tried: by stream (what Office uses), by path, by item.
HRESULT InitHandler(winrt::com_ptr<IUnknown> const& unknown,
                    std::wstring const& path,
                    std::wstring const& parsing) {
    HRESULT hr = E_NOINTERFACE;
    if (auto init = unknown.try_as<IInitializeWithStream>()) {
        winrt::com_ptr<IStream> stream;
        hr = SHCreateStreamOnFileEx(
            path.c_str(), STGM_READ | STGM_SHARE_DENY_NONE,
            FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, stream.put());
        if (SUCCEEDED(hr))
            hr = init->Initialize(stream.get(), STGM_READ);
        if (SUCCEEDED(hr))
            return hr;
    }
    if (auto init = unknown.try_as<IInitializeWithFile>()) {
        hr = init->Initialize(path.c_str(), STGM_READ);
        if (SUCCEEDED(hr))
            return hr;
    }
    if (auto init = unknown.try_as<IInitializeWithItem>()) {
        winrt::com_ptr<IShellItem> item;
        hr = SHCreateItemFromParsingName(parsing.c_str(), nullptr,
                                         IID_PPV_ARGS(item.put()));
        if (SUCCEEDED(hr))
            hr = init->Initialize(item.get(), STGM_READ);
    }
    return hr;
}

// Started out of process only (prevhost.exe, like the preview pane), so a
// handler that crashes can't take File Explorer down; and on the handler's
// own thread (PreviewThread), so one that is slow to start (a big PDF, an
// Office file) or hangs doesn't hold the File Explorer window either.
winrt::com_ptr<IPreviewHandler> StartHandlerOnce(CLSID const& clsid,
                                                 DWORD context,
                                                 std::wstring const& path,
                                                 std::wstring const& parsing,
                                                 HWND hWnd,
                                                 RECT const& body,
                                                 HRESULT* error) {
    winrt::com_ptr<IUnknown> unknown;
    HRESULT hr = CoCreateInstance(clsid, nullptr, context, IID_IUnknown,
                                  unknown.put_void());
    PCWSTR step = L"start";
    if (SUCCEEDED(hr) && unknown) {
        step = L"open the file";
        hr = InitHandler(unknown, path, parsing);
    }
    if (SUCCEEDED(hr)) {
        step = L"show";
        auto handler = unknown.try_as<IPreviewHandler>();
        RECT rect = body;
        hr = handler ? handler->SetWindow(hWnd, &rect) : E_NOINTERFACE;
        if (SUCCEEDED(hr))
            hr = handler->DoPreview();
        if (SUCCEEDED(hr))
            return handler;
        if (handler && hr != RPC_E_CALL_CANCELED)
            handler->Unload();
    }
    Wh_Log(L"Preview handler (context %X) couldn't %s: %08X", context, step,
           (UINT)hr);
    *error = hr;
    return nullptr;
}

// Whether the handler's process went away during a call, as when it was
// closing after the last file: another one is started then.
bool HandlerProcessGone(HRESULT hr) {
    return hr == RPC_E_DISCONNECTED || hr == RPC_E_SERVER_DIED ||
           hr == RPC_E_SERVER_DIED_DNE || hr == CO_E_OBJNOTCONNECTED ||
           hr == CO_E_SERVER_STOPPING || hr == CO_E_SERVER_EXEC_FAILURE ||
           hr == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) ||
           hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED) ||
           hr == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED_DNE);
}

winrt::com_ptr<IPreviewHandler> StartHandler(
    CLSID const& clsid,
    std::wstring const& path,
    std::wstring const& parsing,
    HWND hWnd,
    RECT const& body,
    std::atomic<unsigned> const& current,
    unsigned generation) {
    constexpr DWORD k32Bit = 0x40000;  // CLSCTX_ACTIVATE_32_BIT_SERVER
    for (DWORD context : {(DWORD)CLSCTX_LOCAL_SERVER,
                          (DWORD)CLSCTX_LOCAL_SERVER | k32Bit}) {
        for (int attempt = 0;; attempt++) {
            if (g_unloading || current != generation)
                return nullptr;
            HRESULT error = S_OK;
            auto handler = StartHandlerOnce(clsid, context, path, parsing,
                                            hWnd, body, &error);
            if (handler)
                return handler;
            if (error == RPC_E_CALL_CANCELED)
                return nullptr;
            if (!HandlerProcessGone(error))
                break;
            // Once: gone again, it's the file that ends it.
            if (attempt == 1)
                return nullptr;
            Sleep(150);
        }
    }
    return nullptr;
}

// The preview handler thread of a Quick Look window: one per window, made
// with its first handler. The window only asks (Ask); the thread creates the
// handler, gives it the file and the window, shows, resizes and unloads it,
// and answers with kMsgHandlerDone. A request replaces an earlier one of the
// same kind: the arrow keys can go through files faster than handlers start.
// The handler, and the file stream it reads, are objects of this thread's
// apartment, so the thread handles its messages while it waits.
struct PreviewHost {
    std::atomic<int> refs{2};  // The window's and the thread's.
    // The thread, for cancelling a call to a handler that hangs.
    std::atomic<DWORD> threadId{0};
    HANDLE wake = nullptr;     // Auto-reset: a request came.
    HWND hWnd = nullptr;
    // The window's current load (View::current): a load for another one is
    // dropped, and so is a handler that starts after its load was left.
    std::shared_ptr<std::atomic<unsigned>> current;
    // The requests, guarded by `mutex`.
    std::mutex mutex;
    bool quit = false;
    bool unload = false;
    bool load = false;
    unsigned loadGeneration = 0;
    CLSID loadClsid{};
    std::wstring loadPath;
    std::wstring loadParsing;
    RECT loadRect{};
    bool resize = false;
    RECT rect{};
};

void ReleaseHost(PreviewHost* host) {
    if (--host->refs == 0) {
        CloseHandle(host->wake);
        delete host;
    }
}

template <typename Fill>
void Ask(PreviewHost* host, Fill fill) {
    {
        std::lock_guard<std::mutex> lock(host->mutex);
        fill(*host);
    }
    SetEvent(host->wake);
}

// Handlers given up on (HandlerTimedOut) whose thread is still waiting for
// them: not started again meanwhile.
std::mutex g_stuckMutex;
std::vector<std::pair<PreviewHost*, CLSID>> g_stuckHandlers;

bool HandlerStuck(CLSID const& clsid) {
    std::lock_guard<std::mutex> lock(g_stuckMutex);
    return std::any_of(
        g_stuckHandlers.begin(), g_stuckHandlers.end(),
        [&](auto const& stuck) { return stuck.second == clsid; });
}

DWORD WINAPI PreviewThread(LPVOID param) {
    auto* host = static_cast<PreviewHost*>(param);
    HRESULT co = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    // A call that hangs in the handler's process can be ended from another
    // thread (CoCancelCall).
    CoEnableCallCancellation(nullptr);
    host->threadId = GetCurrentThreadId();
    // In a block of its own: the handler is released before CoUninitialize.
    {
        winrt::com_ptr<IPreviewHandler> handler;
        for (;;) {
            MsgWaitForMultipleObjectsEx(1, &host->wake, INFINITE, QS_ALLINPUT,
                                        MWMO_INPUTAVAILABLE);
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            bool quit, unload, load, resize;
            unsigned generation;
            CLSID clsid;
            std::wstring path, parsing;
            RECT loadRect, rect;
            {
                std::lock_guard<std::mutex> lock(host->mutex);
                quit = host->quit;
                unload = host->unload;
                load = host->load;
                resize = host->resize;
                generation = host->loadGeneration;
                clsid = host->loadClsid;
                path = std::move(host->loadPath);
                parsing = std::move(host->loadParsing);
                loadRect = host->loadRect;
                rect = host->rect;
                host->unload = false;
                host->load = false;
                host->resize = false;
            }
            if ((quit || unload || load) && handler) {
                handler->Unload();
                handler = nullptr;
            }
            if (quit || g_unloading)
                break;
            if (load && host->current->load() == generation) {
                auto started =
                    StartHandler(clsid, path, parsing, host->hWnd, loadRect,
                                 *host->current, generation);
                bool current =
                    host->current->load() == generation && !g_unloading;
                if (started && !current) {
                    started->Unload();
                    started = nullptr;
                }
                handler = std::move(started);
                if (current) {
                    PostMessageW(host->hWnd, kMsgHandlerDone, generation,
                                 handler ? 1 : 0);
                }
            }
            if (resize && handler)
                handler->SetRect(&rect);
        }
        if (handler)
            handler->Unload();
    }
    host->threadId = 0;
    CoDisableCallCancellation(nullptr);
    if (SUCCEEDED(co))
        CoUninitialize();
    {
        std::lock_guard<std::mutex> lock(g_stuckMutex);
        std::erase_if(g_stuckHandlers, [host](auto const& stuck) {
            return stuck.first == host;
        });
    }
    ReleaseHost(host);
    return 0;
}

// The window's handler thread, started when it's first needed; null if it
// can't be (the window is closing, the mod unloading).
PreviewHost* EnsureHost(View* v) {
    if (v->host)
        return v->host;
    if (v->closing || g_unloading)
        return nullptr;
    HANDLE wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!wake)
        return nullptr;
    auto* host = new PreviewHost;
    host->wake = wake;
    host->hWnd = v->hWnd;
    host->current = v->current;
    if (!StartWorkerThread(PreviewThread, host)) {
        CloseHandle(wake);
        delete host;
        return nullptr;
    }
    v->host = host;
    return host;
}

// The window goes: its thread unloads the handler and ends.
void StopHost(View* v) {
    if (!v->host)
        return;
    Ask(v->host, [](PreviewHost& h) { h.quit = true; });
    ReleaseHost(v->host);
    v->host = nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// The window

void HideHandlerWindows(View* v) {
    for (HWND child = GetWindow(v->hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        ShowWindowAsync(child, SW_HIDE);
    }
}

void ClearContent(View* v) {
    if (v->edit) {
        DestroyWindow(v->edit);
        v->edit = nullptr;
    }
    if (v->host) {
        // The handler is unloaded on its thread (with a load still waiting
        // for it dropped). Its window, prevhost.exe's child of this one, is
        // hidden at once, without waiting for that process.
        Ask(v->host, [](PreviewHost& h) {
            h.unload = true;
            h.load = false;
            h.resize = false;
        });
        HideHandlerWindows(v);
    }
    v->bitmap = nullptr;
    v->bgra.clear();
    v->imageW = v->imageH = 0;
    for (auto& line : v->info)
        line.clear();
}

RECT WorkArea(View* v) {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(v->explorer, MONITOR_DEFAULTTONEAREST),
                    &mi);
    return mi.rcWork;
}

// Sizes the window for its content, around its current center (or File
// Explorer's, the first time), unless it was resized by hand or is full
// screen. Sizes are the body's, in DIPs.
void Place(View* v, float bodyW, float bodyH) {
    if (v->userSized || v->fullScreen)
        return;
    float s = Scale(v);
    RECT work = WorkArea(v);
    int maxW = (int)((work.right - work.left) * 0.92f);
    int maxH = (int)((work.bottom - work.top) * 0.92f);
    int w = std::min(maxW, (int)std::lround(bodyW * s));
    int h = std::min(maxH, (int)std::lround((bodyH + kHeaderH) * s));
    RECT around;
    GetWindowRect(v->shown ? v->hWnd : v->explorer, &around);
    int cx = (around.left + around.right) / 2;
    int cy = (around.top + around.bottom) / 2;
    int x = std::clamp(cx - w / 2, (int)work.left, (int)work.right - w);
    int y = std::clamp(cy - h / 2, (int)work.top, (int)work.bottom - h);
    SetWindowPos(v->hWnd, nullptr, x, y, w, h,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

void PlaceForContent(View* v) {
    float s = Scale(v);
    RECT work = WorkArea(v);
    float workW = (work.right - work.left) / s;
    float workH = (work.bottom - work.top) / s;
    switch (v->kind) {
        case Kind::Card:
            Place(v, 560, 210);
            break;
        case Kind::Image: {
            // At its size (1 pixel per pixel), made smaller to fit.
            float w = v->imageW / s, h = v->imageH / s;
            float maxW = workW * 0.8f, maxH = workH * 0.85f - kHeaderH;
            float fit = std::min({1.0f, maxW / std::max(w, 1.0f),
                                  maxH / std::max(h, 1.0f)});
            Place(v, std::max(w * fit, 320.0f), std::max(h * fit, 200.0f));
            break;
        }
        default:
            Place(v, std::min(900.0f, workW * 0.7f),
                  std::min(1000.0f, workH * 0.85f) - kHeaderH);
            break;
    }
}

void LayoutChildren(View* v) {
    RECT body = BodyRect(v);
    if (v->host && v->kind == Kind::Handler) {
        Ask(v->host, [&body](PreviewHost& h) {
            h.resize = true;
            h.rect = body;
        });
    }
    if (v->edit) {
        int pad = (int)std::lround(12 * Scale(v));
        MoveWindow(v->edit, body.left + pad, body.top + pad / 2,
                   std::max(0L, body.right - body.left - pad * 2),
                   std::max(0L, body.bottom - body.top - pad), TRUE);
    }
}

void Reveal(View* v) {
    if (v->shown)
        return;
    v->shown = true;
    KillTimer(v->hWnd, kTimerShow);
    ShowWindow(v->hWnd, SW_SHOWNOACTIVATE);
}

void ShowText(View* v, std::wstring const& text) {
    // Lines are wrapped when one is very long (minified JSON, a log on one
    // line): an edit control draws and scrolls a line of hundreds of
    // kilobytes very slowly.
    size_t longest = 0;
    for (size_t start = 0; start < text.size();) {
        size_t end = text.find(L'\n', start);
        if (end == std::wstring::npos)
            end = text.size();
        longest = std::max(longest, end - start);
        start = end + 1;
    }
    DWORD scroll = longest > 4000 ? 0 : WS_HSCROLL | ES_AUTOHSCROLL;
    v->edit = CreateWindowExW(
        0, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY |
            ES_AUTOVSCROLL | ES_NOHIDESEL | scroll,
        0, 0, 0, 0, v->hWnd, nullptr, GetCurrentModuleHandle(), nullptr);
    if (!v->edit)
        return;
    if (!v->editFont) {
        PCWSTR face = L"Cascadia Mono";
        LOGFONTW lf{};
        lf.lfHeight = -(LONG)std::lround(13 * Scale(v));
        lf.lfCharSet = DEFAULT_CHARSET;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcscpy_s(lf.lfFaceName, face);
        HDC dc = GetDC(nullptr);
        bool found = false;
        EnumFontFamiliesExW(
            dc, &lf,
            [](const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM found) {
                *reinterpret_cast<bool*>(found) = true;
                return 0;
            },
            reinterpret_cast<LPARAM>(&found), 0);
        ReleaseDC(nullptr, dc);
        if (!found)
            wcscpy_s(lf.lfFaceName, L"Consolas");
        v->editFont = CreateFontIndirectW(&lf);
    }
    SendMessageW(v->edit, WM_SETFONT, (WPARAM)v->editFont, FALSE);
    SendMessageW(v->edit, EM_SETLIMITTEXT, 0, 0);
    SendMessageW(v->edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELPARAM(4, 4));
    if (g_darkMode)
        SetWindowTheme(v->edit, L"DarkMode_Explorer", nullptr);
    SetWindowTextW(v->edit, text.c_str());
    LayoutChildren(v);
}

// The focused item of the current tab when it's selected, or else the first
// selected item.
winrt::com_ptr<IShellItem> SelectedItem(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return nullptr;
    auto folderView = view.try_as<IFolderView2>();
    int selected = 0;
    if (!folderView ||
        FAILED(folderView->ItemCount(SVGIO_SELECTION, &selected)) ||
        selected <= 0) {
        return nullptr;
    }
    int focused = -1, index = -1;
    folderView->GetFocusedItem(&focused);
    if (focused < 0 || FAILED(folderView->GetSelectedItem(focused, &index)) ||
        index != focused) {
        if (FAILED(folderView->GetSelectedItem(0, &index)))
            return nullptr;
    }
    winrt::com_ptr<IShellItem> item;
    if (index < 0 ||
        FAILED(folderView->GetItem(index, IID_PPV_ARGS(item.put())))) {
        return nullptr;
    }
    return item;
}

std::wstring ItemName(IShellItem* item, SIGDN type) {
    PWSTR name = nullptr;
    std::wstring result;
    if (SUCCEEDED(item->GetDisplayName(type, &name)) && name) {
        result = name;
        CoTaskMemFree(name);
    }
    return result;
}

// The picture, the text or the card of the current load, read on a worker
// thread (LoadThread) and shown when it comes (Loaded).
bool IsCloudOnly(View* v);

void StartLoad(View* v, bool picture, bool tryText) {
    auto* r = new Load;
    r->cloudOnly = IsCloudOnly(v);
    r->hWnd = v->hWnd;
    r->generation = v->generation;
    r->current = v->current;
    r->parsing = v->parsing;
    r->path = v->path;
    r->folder = v->folder;
    r->picture = picture;
    r->tryText = tryText;
    RECT work = WorkArea(v);
    r->pixels = std::clamp(
        (int)std::max(work.right - work.left, work.bottom - work.top), 512,
        2048);
    v->kind = Kind::Loading;
    if (!StartWorkerThread(LoadThread, r)) {
        delete r;
        v->kind = Kind::Card;
        PlaceForContent(v);
        Reveal(v);
    } else if (!v->shown) {
        // Shown when the content comes, so the window doesn't jump to its
        // size; or after a moment if it takes longer.
        SetTimer(v->hWnd, kTimerShow, 250, nullptr);
    }
    InvalidateRect(v->hWnd, nullptr, FALSE);
}

bool IsCloudOnly(View* v) {
    if (v->folder || v->path.empty() || IsRemotePath(v->path.c_str()))
        return false;
    DWORD attributes = GetFileAttributesW(v->path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & (FILE_ATTRIBUTE_OFFLINE |
                          0x00400000 /* RECALL_ON_DATA_ACCESS */ |
                          0x00040000 /* RECALL_ON_OPEN */));
}

void LoadItemNow(View* v, IShellItem* item) {
    KillTimer(v->hWnd, kTimerHandler);
    ClearContent(v);
    v->generation++;
    v->current->store(v->generation);
    v->parsing = ItemName(item, SIGDN_DESKTOPABSOLUTEPARSING);
    v->path = ItemName(item, SIGDN_FILESYSPATH);
    v->name = ItemName(item, SIGDN_NORMALDISPLAY);
    if (v->pidl)
        ILFree(v->pidl);
    v->pidl = nullptr;
    SHGetIDListFromObject(item, &v->pidl);
    SFGAOF attributes = 0;
    item->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &attributes);
    // A zip file is a folder and a file: shown as a file.
    v->folder = (attributes & SFGAO_FOLDER) && !(attributes & SFGAO_STREAM);
    std::wstring extension =
        PathFindExtensionW(v->path.empty() ? v->name.c_str() : v->path.c_str());

    v->openLabel = Tr(L"Open");
    if (!v->folder && !extension.empty()) {
        WCHAR app[256] = L"";
        DWORD length = ARRAYSIZE(app);
        if (SUCCEEDED(AssocQueryStringW(ASSOCF_INIT_IGNOREUNKNOWN,
                                        ASSOCSTR_FRIENDLYAPPNAME,
                                        extension.c_str(), nullptr, app,
                                        &length)) &&
            app[0]) {
            v->openLabel = TrF(L"Open with {0}", {app});
        }
    }

    PERCEIVED perceived = PERCEIVED_TYPE_UNSPECIFIED;
    PERCEIVEDFLAG flags = 0;
    if (!extension.empty())
        AssocGetPerceivedType(extension.c_str(), &perceived, &flags, nullptr);
    bool picture = !v->folder && perceived == PERCEIVED_TYPE_IMAGE;
    // Read as text unless Windows knows it's something else.
    bool tryText = !v->folder && !picture && !v->path.empty() &&
                   (perceived == PERCEIVED_TYPE_TEXT ||
                    perceived == PERCEIVED_TYPE_UNSPECIFIED ||
                    perceived == PERCEIVED_TYPE_UNKNOWN ||
                    perceived == PERCEIVED_TYPE_DOCUMENT);
    // A file only in the cloud (OneDrive's files on demand) would be
    // downloaded whole for its handler: it gets its card (CloudCard).
    // Checked on local paths only (a network share
    // can take a while to answer).
    bool cloudOnly = IsCloudOnly(v);
    if (cloudOnly) {
        tryText = false;
        picture = false;
    }
    CLSID clsid;
    if (!v->folder && !picture && !cloudOnly && !v->path.empty() &&
        FindHandler(extension, &clsid) && !HandlerStuck(clsid)) {
        // Its preview handler, started on the window's handler thread;
        // shown when it answers (HandlerDone), as text or a thumbnail if it
        // doesn't start.
        if (PreviewHost* host = EnsureHost(v)) {
            RECT body = BodyRect(v);
            v->kind = Kind::Loading;
            v->fallbackTryText = tryText;
            v->handlerTime = GetTickCount64();
            v->handlerClsid = clsid;
            Ask(host, [&](PreviewHost& h) {
                h.load = true;
                h.loadGeneration = v->generation;
                h.loadClsid = clsid;
                h.loadPath = v->path;
                h.loadParsing = v->parsing;
                h.loadRect = body;
            });
            SetTimer(v->hWnd, kTimerHandler, kHandlerTimeoutMs, nullptr);
            if (!v->shown)
                SetTimer(v->hWnd, kTimerShow, 250, nullptr);
            InvalidateRect(v->hWnd, nullptr, FALSE);
            return;
        }
    }
    StartLoad(v, picture, tryText);
}

// The handler thread's answer for a load (kMsgHandlerDone).
void HandlerDone(View* v, unsigned generation, bool started) {
    if (generation != v->generation || v->kind != Kind::Loading)
        return;
    KillTimer(v->hWnd, kTimerHandler);
    if (started) {
        v->kind = Kind::Handler;
        v->handlerTime = GetTickCount64();
        PlaceForContent(v);
        LayoutChildren(v);
        Reveal(v);
        InvalidateRect(v->hWnd, nullptr, FALSE);
        return;
    }
    // No handler would show it: as text, a thumbnail or the card.
    StartLoad(v, false, v->fallbackTryText);
}

// Whether the window in front is there because of the preview handler, and not
// because the user left File Explorer: one inside Quick Look or owned by it,
// one of the program that draws the preview, or any for a moment while a
// handler starts (a PDF reader's can come to the front by itself).
bool IsHandlerWindow(View* v, HWND foreground) {
    if (v->kind != Kind::Handler && !(v->kind == Kind::Loading && v->host))
        return false;
    if (GetAncestor(foreground, GA_ROOTOWNER) == v->hWnd ||
        GetAncestor(foreground, GA_ROOT) == v->hWnd) {
        return true;
    }
    DWORD process = 0;
    GetWindowThreadProcessId(foreground, &process);
    for (HWND child = GetWindow(v->hWnd, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        DWORD childProcess = 0;
        GetWindowThreadProcessId(child, &childProcess);
        if (process && process == childProcess &&
            process != GetCurrentProcessId()) {
            return true;
        }
    }
    return v->kind == Kind::Loading ||
           GetTickCount64() - v->handlerTime < 1500;
}

// The handler didn't answer in time (kTimerHandler): its thread is left to
// end by itself, and the next file gets a new one. If the handler does start
// later, its load isn't the current one anymore and it's unloaded.
void HandlerTimedOut(View* v) {
    KillTimer(v->hWnd, kTimerHandler);
    if (v->kind != Kind::Loading || !v->host)
        return;
    Wh_Log(L"Preview handler didn't answer in %u ms", kHandlerTimeoutMs);
    HideHandlerWindows(v);
    {
        std::lock_guard<std::mutex> lock(g_stuckMutex);
        g_stuckHandlers.push_back({v->host, v->handlerClsid});
    }
    // Asked to end first, so that it doesn't start another call after the one
    // cancelled here.
    v->current->store(0);
    Ask(v->host, [](PreviewHost& h) { h.quit = true; });
    if (DWORD threadId = v->host->threadId)
        CoCancelCall(threadId, 0);
    StopHost(v);
    v->generation++;
    v->current->store(v->generation);
    StartLoad(v, false, v->fallbackTryText);
}

// Loads the item, unless a load is already running (the follow timer tries
// again). False when the window was closed meanwhile (`v` is gone then).
bool LoadItem(View* v, IShellItem* item) {
    if (v->busy)
        return true;
    HWND hWnd = v->hWnd;
    v->busy = true;
    LoadItemNow(v, item);
    v->busy = false;
    if (v->destroyed) {
        ClearContent(v);
        StopHost(v);
        delete v;
        return false;
    }
    if (v->closePending) {
        DestroyWindow(hWnd);
        return false;
    }
    return true;
}

void Loaded(View* v, Load* r) {
    if (r->generation != v->generation)
        return;
    v->bitmap = nullptr;
    v->bgra = std::move(r->bgra);
    v->imageW = r->width;
    v->imageH = r->height;
    if (!r->text.empty()) {
        v->kind = Kind::Text;
        ShowText(v, r->text);
    } else if (!r->card && !v->bgra.empty()) {
        v->kind = Kind::Image;
    } else {
        v->kind = Kind::Card;
        v->info[0] = r->kind;
        if (!r->size.empty())
            v->info[0] += (v->info[0].empty() ? L"" : L" \u2013 ") + r->size;
        if (!r->items.empty())
            v->info[0] += (v->info[0].empty() ? L"" : L" \u2013 ") + r->items;
        v->info[1] = r->modified;
    }
    PlaceForContent(v);
    LayoutChildren(v);
    Reveal(v);
    InvalidateRect(v->hWnd, nullptr, FALSE);
}

void Close(View* v) {
    if (v && IsWindow(v->hWnd))
        PostMessageW(v->hWnd, WM_CLOSE, 0, 0);
}

// The view can be gone once the item is opened (Windows' dialogs run this
// thread's messages): nothing of it is used from then on.
void Open(View* v) {
    PIDLIST_ABSOLUTE pidl = v->pidl ? ILCloneFull(v->pidl) : nullptr;
    if (!pidl)
        return;
    HWND hWnd = v->hWnd;
    HWND explorer = v->explorer;
    ModalCalls::Scope modal(ModalCalls::Kind::Other, nullptr);
    if (v->folder) {
        if (WindowState* s = FindWindowState(explorer))
            Navigate(s, pidl, false);
    } else {
        SHELLEXECUTEINFOW info{sizeof(info)};
        // With Windows' own messages (no program to open it: "How do you
        // want to open this file?").
        info.fMask = SEE_MASK_INVOKEIDLIST;
        info.lpIDList = pidl;
        info.hwnd = explorer;
        info.nShow = SW_SHOWNORMAL;
        ShellExecuteExW(&info);
    }
    ILFree(pidl);
    if (IsWindow(hWnd))
        PostMessageW(hWnd, WM_CLOSE, 0, 0);
}

void ToggleFullScreen(View* v) {
    DWORD corner;
    if (!v->fullScreen) {
        GetWindowRect(v->hWnd, &v->restore);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(MonitorFromWindow(v->hWnd, MONITOR_DEFAULTTONEAREST),
                        &mi);
        v->fullScreen = true;
        corner = 1;  // DWMWCP_DONOTROUND
        SetWindowPos(v->hWnd, nullptr, mi.rcMonitor.left, mi.rcMonitor.top,
                     mi.rcMonitor.right - mi.rcMonitor.left,
                     mi.rcMonitor.bottom - mi.rcMonitor.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        v->fullScreen = false;
        corner = 2;  // DWMWCP_ROUND
        RECT r = v->restore;
        SetWindowPos(v->hWnd, nullptr, r.left, r.top, r.right - r.left,
                     r.bottom - r.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    DwmSetWindowAttribute(v->hWnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    InvalidateRect(v->hWnd, nullptr, FALSE);
}

void Paint(HWND hWnd, View* v) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    RECT client;
    GetClientRect(hWnd, &client);
    if (!v->rt && g_d2dFactory) {
        auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                              D2D1_ALPHA_MODE_IGNORE));
        g_d2dFactory->CreateDCRenderTarget(&properties, v->rt.put());
        v->bitmap = nullptr;
    }
    winrt::com_ptr<ID2D1SolidColorBrush> brush;
    if (v->rt && SUCCEEDED(v->rt->BindDC(hdc, &client)) &&
        SUCCEEDED(v->rt->CreateSolidColorBrush(D2D1::ColorF(0, 0, 0),
                                               brush.put()))) {
        auto* rt = v->rt.get();
        float s = Scale(v);
        float width = client.right / s, height = client.bottom / s;
        bool dark = g_darkMode;
        D2D1_COLOR_F back =
            ColorF(dark ? RGB(0x1E, 0x1E, 0x1E) : RGB(0xFB, 0xFB, 0xFB));
        D2D1_COLOR_F header =
            ColorF(dark ? RGB(0x2A, 0x2A, 0x2A) : RGB(0xEE, 0xEE, 0xEE));
        D2D1_COLOR_F line =
            ColorF(dark ? RGB(0x3A, 0x3A, 0x3A) : RGB(0xD9, 0xD9, 0xD9));
        D2D1_COLOR_F text =
            ColorF(dark ? RGB(0xEE, 0xEE, 0xEE) : RGB(0x1C, 0x1C, 0x1C));
        D2D1_COLOR_F secondary =
            ColorF(dark ? RGB(0xA8, 0xA8, 0xA8) : RGB(0x6E, 0x6E, 0x6E));
        D2D1_COLOR_F hover =
            ColorF(dark ? RGB(0x40, 0x40, 0x40) : RGB(0xDC, 0xDC, 0xDC));
        D2D1_COLOR_F button =
            ColorF(dark ? RGB(0x38, 0x38, 0x38) : RGB(0xFF, 0xFF, 0xFF));
        rt->SetDpi((float)v->dpi, (float)v->dpi);
        rt->BeginDraw();
        rt->Clear(back);

        // Header.
        brush->SetColor(header);
        rt->FillRectangle({0, 0, width, kHeaderH}, brush.get());
        brush->SetColor(line);
        rt->FillRectangle({0, kHeaderH - 1, width, kHeaderH}, brush.get());
        auto glyphButton = [&](D2D1_RECT_F r, PCWSTR glyph, bool hot) {
            if (hot) {
                brush->SetColor(hover);
                rt->FillRoundedRectangle(D2D1::RoundedRect(r, 6, 6),
                                         brush.get());
            }
            brush->SetColor(text);
            rt->DrawText(glyph, (UINT32)wcslen(glyph), GlyphFormat().get(), r,
                         brush.get());
        };
        glyphButton(CloseRect(), L"\uE8BB", v->hover == 1);
        glyphButton(FullScreenRect(), v->fullScreen ? L"\uE73F" : L"\uE740",
                    v->hover == 2);
        float titleRight = width - 12;
        if (!v->openLabel.empty()) {
            D2D1_RECT_F r = OpenRect(v);
            titleRight = r.left - 8;
            brush->SetColor(v->hover == 3 ? hover : button);
            rt->FillRoundedRectangle(D2D1::RoundedRect(r, 6, 6), brush.get());
            brush->SetColor(line);
            rt->DrawRoundedRectangle(
                D2D1::RoundedRect({r.left + 0.5f, r.top + 0.5f, r.right - 0.5f,
                                   r.bottom - 0.5f},
                                  6, 6),
                brush.get());
            brush->SetColor(text);
            rt->DrawText(v->openLabel.c_str(), (UINT32)v->openLabel.size(),
                         ButtonFormat().get(), {r.left + 8, r.top, r.right - 8,
                                                r.bottom},
                         brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        // The title, centered on the window when there's room.
        float side = std::max(FullScreenRect().right + 8, width - titleRight);
        brush->SetColor(text);
        rt->DrawText(v->name.c_str(), (UINT32)v->name.size(),
                     TitleFormat().get(),
                     {side, 0, std::max(side, width - side), kHeaderH},
                     brush.get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);

        // Body.
        if (!v->bitmap && !v->bgra.empty() && v->imageW > 0) {
            rt->CreateBitmap(
                D2D1::SizeU(v->imageW, v->imageH), v->bgra.data(),
                v->imageW * 4,
                D2D1::BitmapProperties(D2D1::PixelFormat(
                    DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
                v->bitmap.put());
        }
        if (v->kind == Kind::Image && v->bitmap) {
            float bw = width, bh = height - kHeaderH;
            float w = v->imageW / s, h = v->imageH / s;
            float fit = std::min({bw / w, bh / h, 1.0f});
            float dw = w * fit, dh = h * fit;
            float x = (bw - dw) / 2, y = kHeaderH + (bh - dh) / 2;
            rt->DrawBitmap(v->bitmap.get(), {x, y, x + dw, y + dh}, 1.0f,
                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        } else if (v->kind == Kind::Card) {
            float icon = 128;
            float bodyTop = kHeaderH, bodyH = height - kHeaderH;
            float ix = 28, iy = bodyTop + (bodyH - icon) / 2;
            if (v->bitmap) {
                rt->DrawBitmap(v->bitmap.get(), {ix, iy, ix + icon, iy + icon},
                               1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
            float tx = ix + icon + 24, ty = bodyTop + bodyH / 2 - 34;
            brush->SetColor(text);
            rt->DrawText(v->name.c_str(), (UINT32)v->name.size(),
                         CardNameFormat().get(),
                         {tx, ty, width - 20, ty + 28}, brush.get(),
                         D2D1_DRAW_TEXT_OPTIONS_CLIP);
            brush->SetColor(secondary);
            for (int i = 0; i < 2; i++) {
                auto const& info = v->info[i];
                float y = ty + 32 + i * 20;
                rt->DrawText(info.c_str(), (UINT32)info.size(),
                             CardInfoFormat().get(),
                             {tx, y, width - 20, y + 20}, brush.get(),
                             D2D1_DRAW_TEXT_OPTIONS_CLIP);
            }
        }
        if (rt->EndDraw() == (HRESULT)D2DERR_RECREATE_TARGET) {
            v->rt = nullptr;
            v->bitmap = nullptr;
        }
    }
    EndPaint(hWnd, &ps);
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* v = reinterpret_cast<View*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCALCSIZE:
            if (wParam)
                return 0;
            break;
        case WM_NCHITTEST: {
            if (!v)
                break;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hWnd, &pt);
            RECT client;
            GetClientRect(hWnd, &client);
            if (!v->fullScreen) {
                int edge = (int)std::lround(6 * Scale(v));
                bool left = pt.x < edge, right = pt.x >= client.right - edge;
                bool top = pt.y < edge, bottom = pt.y >= client.bottom - edge;
                if (top && left)
                    return HTTOPLEFT;
                if (top && right)
                    return HTTOPRIGHT;
                if (bottom && left)
                    return HTBOTTOMLEFT;
                if (bottom && right)
                    return HTBOTTOMRIGHT;
                if (left)
                    return HTLEFT;
                if (right)
                    return HTRIGHT;
                if (top)
                    return HTTOP;
                if (bottom)
                    return HTBOTTOM;
            }
            float x = pt.x / Scale(v), y = pt.y / Scale(v);
            if (y < kHeaderH && !HitButton(v, x, y))
                return v->fullScreen ? HTCLIENT : HTCAPTION;
            return HTCLIENT;
        }
        case WM_NCLBUTTONDBLCLK:
            if (v && wParam == HTCAPTION) {
                ToggleFullScreen(v);
                return 0;
            }
            break;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_SIZING:
            if (v)
                v->userSized = true;
            break;
        case WM_DPICHANGED:
            // Moved to a monitor with another scale.
            if (v) {
                v->dpi = HIWORD(wParam) ? HIWORD(wParam) : 96;
                if (v->editFont) {
                    if (v->edit)
                        SendMessageW(v->edit, WM_SETFONT, 0, FALSE);
                    DeleteObject(v->editFont);
                    v->editFont = nullptr;
                }
                auto* r = reinterpret_cast<RECT*>(lParam);
                SetWindowPos(hWnd, nullptr, r->left, r->top,
                             r->right - r->left, r->bottom - r->top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                if (v->edit) {
                    // The text keeps its place; a new font at the new size.
                    std::wstring text(GetWindowTextLengthW(v->edit) + 1, L'\0');
                    GetWindowTextW(v->edit, text.data(), (int)text.size());
                    text.pop_back();
                    DestroyWindow(v->edit);
                    v->edit = nullptr;
                    ShowText(v, text);
                }
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;
        case WM_SIZE:
            if (v) {
                LayoutChildren(v);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            break;
        case WM_PAINT:
            if (v) {
                Paint(hWnd, v);
                return 0;
            }
            break;
        case WM_ERASEBKGND:
            return 1;
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLOREDIT:
            if (v && (HWND)lParam == v->edit) {
                COLORREF back = g_darkMode ? RGB(0x1E, 0x1E, 0x1E)
                                           : RGB(0xFB, 0xFB, 0xFB);
                if (!v->editBrush)
                    v->editBrush = CreateSolidBrush(back);
                SetBkColor((HDC)wParam, back);
                SetTextColor((HDC)wParam, g_darkMode ? RGB(0xE6, 0xE6, 0xE6)
                                                     : RGB(0x1C, 0x1C, 0x1C));
                return (LRESULT)v->editBrush;
            }
            break;
        case WM_MOUSEMOVE:
            if (v) {
                if (!v->tracking) {
                    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                    v->tracking = TrackMouseEvent(&track);
                }
                int hit = HitButton(v, GET_X_LPARAM(lParam) / Scale(v),
                                    GET_Y_LPARAM(lParam) / Scale(v));
                if (hit != v->hover) {
                    v->hover = hit;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        case WM_MOUSELEAVE:
            if (v) {
                v->tracking = false;
                if (v->hover) {
                    v->hover = 0;
                    InvalidateRect(hWnd, nullptr, FALSE);
                }
            }
            return 0;
        case WM_LBUTTONDBLCLK:
            // In full screen the header isn't a caption.
            if (v && GET_Y_LPARAM(lParam) / Scale(v) < kHeaderH &&
                !HitButton(v, GET_X_LPARAM(lParam) / Scale(v),
                           GET_Y_LPARAM(lParam) / Scale(v))) {
                ToggleFullScreen(v);
            }
            return 0;
        case WM_LBUTTONUP:
            if (v) {
                int hit = HitButton(v, GET_X_LPARAM(lParam) / Scale(v),
                                    GET_Y_LPARAM(lParam) / Scale(v));
                if (hit == 1)
                    Close(v);
                else if (hit == 2)
                    ToggleFullScreen(v);
                else if (hit == 3)
                    Open(v);
            }
            return 0;
        case WM_TIMER:
            if (!v)
                break;
            if (wParam == kTimerShow) {
                PlaceForContent(v);
                Reveal(v);
                return 0;
            }
            if (wParam == kTimerHandler) {
                HandlerTimedOut(v);
                return 0;
            }
            if (wParam == kTimerFollow) {
                // Closed when File Explorer is left; follows the selection.
                HWND foreground = GetForegroundWindow();
                WindowState* s = FindWindowState(v->explorer);
                // A window of the mod over File Explorer (the path menu,
                // the search field) is owned by it and doesn't count.
                if (!s || !IsWindow(v->explorer) ||
                    (foreground && foreground != v->explorer &&
                     foreground != hWnd &&
                     GetWindow(foreground, GW_OWNER) != v->explorer &&
                     !IsHandlerWindow(v, foreground))) {
                    WCHAR className[64] = L"";
                    GetClassNameW(foreground, className, ARRAYSIZE(className));
                    Wh_Log(L"Quick Look closed: %s is in front", className);
                    Close(v);
                    return 0;
                }
                auto item = SelectedItem(s);
                if (!item) {
                    Wh_Log(L"Quick Look closed: nothing is selected");
                    Close(v);
                    return 0;
                }
                if (ItemName(item.get(), SIGDN_DESKTOPABSOLUTEPARSING) !=
                    v->parsing) {
                    LoadItem(v, item.get());
                }
                return 0;
            }
            break;
        case kMsgLoaded: {
            auto* r = reinterpret_cast<Load*>(lParam);
            if (v)
                Loaded(v, r);
            delete r;
            return 0;
        }
        case kMsgHandlerDone:
            if (v)
                HandlerDone(v, (unsigned)wParam, lParam != 0);
            return 0;
        case WM_CLOSE:
            if (v && v->busy) {
                v->closePending = true;
                return 0;
            }
            DestroyWindow(hWnd);
            return 0;
        case WM_DESTROY:
            if (v) {
                KillTimer(hWnd, kTimerFollow);
                KillTimer(hWnd, kTimerShow);
                KillTimer(hWnd, kTimerHandler);
                v->current->store(0);
                v->closing = true;
                // Not during a load: LoadItem clears it once the load
                // returns.
                if (!v->busy)
                    ClearContent(v);
                // The handler thread unloads its handler and ends.
                StopHost(v);
            }
            break;
        case WM_NCDESTROY: {
            // Loads posted and not handled yet: their results are freed.
            MSG pending;
            while (PeekMessageW(&pending, hWnd, kMsgLoaded, kMsgLoaded,
                                PM_REMOVE)) {
                delete reinterpret_cast<Load*>(pending.lParam);
            }
            if (v) {
                if (v->pidl)
                    ILFree(v->pidl);
                if (v->editFont)
                    DeleteObject(v->editFont);
                if (v->editBrush)
                    DeleteObject(v->editBrush);
                if (t_view == v)
                    t_view = nullptr;
                if (v->busy) {
                    v->destroyed = true;
                } else {
                    StopHost(v);
                    delete v;
                }
                SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            }
            {
                std::lock_guard<std::mutex> lock(g_windowsMutex);
                std::erase(g_windows, hWnd);
            }
            break;
        }
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

bool IsOpen() {
    return t_view && IsWindow(t_view->hWnd);
}

void CloseOpen() {
    if (IsOpen())
        Close(t_view);
}

// Opens Quick Look on the selected item; false when nothing is selected.
bool Show(WindowState* s) {
    if (g_unloading)
        return false;
    // One at a time: whoever opens it, an open one goes first.
    if (IsOpen())
        Close(t_view);
    if (!g_registered)
        return false;
    auto item = SelectedItem(s);
    if (!item)
        return false;
    auto* v = new View;
    v->explorer = s->hWnd;
    v->dpi = GetDpiForWindow(s->hWnd);
    if (!v->dpi)
        v->dpi = 96;
    HWND hWnd = CreateWindowExW(
        WS_EX_NOACTIVATE, kClassName, L"Quick Look",
        WS_POPUP | WS_THICKFRAME | WS_CLIPCHILDREN, 0, 0, 100, 100, s->hWnd,
        nullptr, GetCurrentModuleHandle(), nullptr);
    if (!hWnd) {
        delete v;
        return false;
    }
    v->hWnd = hWnd;
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(v));
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_windows.push_back(hWnd);
    }
    t_view = v;
    DWORD corner = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(hWnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */,
                          &corner, sizeof(corner));
    BOOL dark = g_darkMode;
    DwmSetWindowAttribute(hWnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark,
                          sizeof(dark));
    // The frame comes back as the client area (WM_NCCALCSIZE).
    SetWindowPos(hWnd, nullptr, 0, 0, 0, 0,
                 SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE);
    if (LoadItem(v, item.get()) && IsWindow(hWnd))
        SetTimer(hWnd, kTimerFollow, 120, nullptr);
    return true;
}

// Space in the file list: opens or closes Quick Look. Not while an item is
// being renamed, and not while a name is being typed to find it (a space can
// be part of the name).
thread_local ULONGLONG t_lastTyped;

// A text box other than Quick Look's own text view.
bool InOtherEdit(HWND focus) {
    WCHAR className[16];
    return focus &&
           GetClassNameW(focus, className, ARRAYSIZE(className)) &&
           _wcsicmp(className, L"Edit") == 0 &&
           !(t_view && focus == t_view->edit);
}

bool InFileList(HWND focus) {
    for (HWND w = focus; w; w = GetParent(w)) {
        WCHAR className[32];
        if (!GetClassNameW(w, className, ARRAYSIZE(className)))
            return false;
        if (_wcsicmp(className, L"Edit") == 0)
            return false;
        if (wcscmp(className, L"SHELLDLL_DefView") == 0)
            return true;
    }
    return false;
}

void RegisterWindowClass() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kClassName;
    g_registered = RegisterClassExW(&wc) != 0;
    if (!g_registered)
        Wh_Log(L"RegisterClassEx failed for Quick Look: %u", GetLastError());
}

// On the File Explorer window's thread (Detach): its Quick Look windows
// close. One in the middle of a load (LoadItem) closes as soon as the load
// returns; their preview handler threads end with them (StopHost).
void CloseFor(HWND explorer) {
    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        windows = g_windows;
    }
    for (HWND hWnd : windows) {
        auto* v = reinterpret_cast<View*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        if (!v || v->explorer != explorer ||
            GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId()) {
            continue;
        }
        if (v->busy)
            v->closePending = true;
        else
            DestroyWindow(hWnd);
    }
}

// After every window was detached: waits, without a limit, until no Quick
// Look window is left with this module's window procedure.
void Uninitialize() {
    for (;;) {
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            if (g_windows.empty())
                break;
        }
        Sleep(20);
    }
    if (g_registered)
        UnregisterClassW(kClassName, GetCurrentModuleHandle());
    g_registered = false;
}

}  // namespace QuickLook

////////////////////////////////////////////////////////////////////////////////
// Keyboard shortcuts
//
// The Finder's Cmd shortcuts, with Ctrl. Ctrl+B: the sidebar. Ctrl+F, Ctrl+E
// and F3: the Finder search (File Explorer's own search box is hidden).
// Ctrl+Shift+G, Ctrl+L, Alt+D and F4: Go to Folder (File Explorer's address
// bar is hidden). Ctrl+Shift+Period: show or hide hidden items.
// Ctrl+Shift+H, D, O, L: your user folder, Desktop, Documents, Downloads.
// Ctrl+[ and Ctrl+]: back and forward. Ctrl+I: Properties (Get Info).
// The Finder's Cmd+1..4 (views) aren't taken: Ctrl+1..9 switch tabs in File
// Explorer. Space: Quick Look on the selected item (Space or Escape close it).

void OpenGoToFolder(WindowState* s);

// A Space press taken by Quick Look: its release is taken too. File
// Explorer's file list acts on Space when it's released, and what it does
// reads the file, which downloads one that's only in the cloud.
thread_local bool t_spaceTaken;

LRESULT CALLBACK KeyboardHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == VK_SPACE && (lParam & 0x80000000) &&
        t_spaceTaken) {
        t_spaceTaken = false;
        return 1;
    }
    // Key down only; repeats are swallowed below without acting again.
    if (code != HC_ACTION || g_unloading || (lParam & 0x80000000))
        return CallNextHookEx(nullptr, code, wParam, lParam);
    bool ctrl = GetKeyState(VK_CONTROL) & 0x8000;
    bool shift = GetKeyState(VK_SHIFT) & 0x8000;
    bool alt = GetKeyState(VK_MENU) & 0x8000;
    // Quick Look. A space typed while finding an item by its name is left to
    // the list (a name can have spaces).
    if (!ctrl && !alt &&
        ((wParam >= '0' && wParam <= 'Z') ||
         (wParam >= VK_OEM_1 && wParam <= VK_OEM_8))) {
        QuickLook::t_lastTyped = GetTickCount64();
    }
    if (wParam == VK_SPACE) {
        // Space still held down after a press Quick Look took: its repeats
        // are taken too, whether that press opened or closed it.
        if (t_spaceTaken && (lParam & 0x40000000))
            return 1;
        t_spaceTaken = false;
    }
    if (wParam == VK_SPACE && !ctrl && !shift && !alt) {
        if (QuickLook::IsOpen()) {
            // In a text box (the search field, a rename) the space is typed.
            bool typing = QuickLook::InOtherEdit(GetFocus());
            if (!(lParam & 0x40000000))
                QuickLook::CloseOpen();
            if (!typing) {
                t_spaceTaken = true;
                return 1;
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        }
        // Opened from the overlay's messages, not inside the hook: opening
        // it asks the shell about the item.
        HWND focus = GetFocus();
        if (g_quickLookEnabled && !(lParam & 0x40000000) &&
            QuickLook::InFileList(focus) &&
            GetTickCount64() - QuickLook::t_lastTyped > 1000) {
            WindowState* s = FindWindowState(GetAncestor(focus, GA_ROOT));
            if (s && s->overlay && QuickLook::SelectedItem(s)) {
                PostMessageW(s->overlay, kMsgFinderCommand,
                             kCmdFinderQuickLook, 0);
                t_spaceTaken = true;
                return 1;
            }
        }
        return CallNextHookEx(nullptr, code, wParam, lParam);
    }
    // Alt+Space: the window menu (move and size with the keyboard), which
    // Windows doesn't show for a window without WS_SYSMENU (the macOS window
    // buttons take its caption buttons away).
    if (wParam == VK_SPACE && alt && !ctrl && !shift &&
        g_settings.macWindowButtons) {
        HWND focus = GetFocus();
        HWND root = focus ? GetAncestor(focus, GA_ROOT) : GetActiveWindow();
        WindowState* s = root ? FindWindowState(root) : nullptr;
        if (s && s->overlay && s->sysMenuRemoved) {
            if (!(lParam & 0x40000000)) {
                PostMessageW(s->overlay, kMsgFinderCommand,
                             kCmdFinderWindowMenu, 0);
            }
            return 1;
        }
    }
    if (wParam == VK_ESCAPE && QuickLook::IsOpen()) {
        if (!QuickLook::InOtherEdit(GetFocus())) {
            if (!(lParam & 0x40000000))
                QuickLook::CloseOpen();
            return 1;
        }
    }
    enum {
        kNone,
        kSidebar,
        kSearch,
        kGoTo,
        kHidden,
        kPlace,
        kBack,
        kForward,
        kGetInfo
    } action = kNone;
    int index = 0;
    // Ctrl+[ and Ctrl+] (the Finder's Cmd+[ and Cmd+]): the keys that type
    // [ and ] without Shift in the keyboard layout, so they work on ABNT2 and
    // other layouts too; the US keys otherwise.
    if (ctrl && !shift && !alt) {
        // A layout that types [ or ] only with AltGr or Shift (German,
        // French) has no such shortcut: the US key there is another one.
        auto bracketKey = [](WCHAR ch, WPARAM fallback) -> WPARAM {
            SHORT scan = VkKeyScanExW(ch, GetKeyboardLayout(0));
            if (scan == -1)
                return fallback;
            if (scan & 0xFF00)
                return 0;
            return scan & 0xFF;
        };
        if (wParam == bracketKey(L'[', VK_OEM_4))
            action = kBack;
        else if (wParam == bracketKey(L']', VK_OEM_6))
            action = kForward;
    }
    switch (action == kNone ? wParam : 0) {
        case 'I':
            if (ctrl && !shift && !alt)
                action = kGetInfo;
            break;
        case 'H':
        case 'D':
        case 'O':
            if (ctrl && shift && !alt) {
                action = kPlace;
                index = wParam == 'H' ? 0 : wParam == 'D' ? 1 : 2;
                break;
            }
            if (wParam == 'D' && alt && !ctrl && !shift)
                action = kGoTo;
            break;
        case 'B':
            if (ctrl && !shift && !alt)
                action = kSidebar;
            break;
        case 'F':
        case 'E':
            if (ctrl && !shift && !alt)
                action = kSearch;
            break;
        case VK_F3:
            if (!ctrl && !shift && !alt)
                action = kSearch;
            break;
        case 'G':
            if (ctrl && shift && !alt)
                action = kGoTo;
            break;
        case 'L':
            if (ctrl && !shift && !alt) {
                action = kGoTo;
            } else if (ctrl && shift && !alt) {
                action = kPlace;
                index = 3;
            }
            break;
        case VK_F4:
            if (!ctrl && !shift && !alt)
                action = kGoTo;
            break;
        case VK_OEM_PERIOD:
            if (ctrl && shift && !alt)
                action = kHidden;
            break;
    }
    if (action == kNone)
        return CallNextHookEx(nullptr, code, wParam, lParam);
    HWND focus = GetFocus();
    HWND root = focus ? GetAncestor(focus, GA_ROOT) : GetActiveWindow();
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay)
        return CallNextHookEx(nullptr, code, wParam, lParam);
    // While renaming an item, the edit box keeps its own keys (Ctrl+E and
    // Ctrl+L aren't text keys, but F3/F4/Alt+D are left alone too).
    if (action != kSidebar && focus) {
        WCHAR className[16];
        if (GetClassNameW(focus, className, ARRAYSIZE(className)) &&
            _wcsicmp(className, L"Edit") == 0) {
            return CallNextHookEx(nullptr, code, wParam, lParam);
        }
    }
    if (!(lParam & 0x40000000)) {
        switch (action) {
            case kSidebar:
                ToggleSidebar(s);
                break;
            case kSearch:
                PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderSearch,
                             0);
                break;
            case kGoTo:
                PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderGoTo,
                             0);
                break;
            case kHidden:
                PostMessageW(s->overlay, kMsgFinderCommand,
                             kCmdFinderToggleHidden, 0);
                break;
            case kPlace:
                PostMessageW(s->overlay, kMsgFinderCommand,
                             kCmdFinderPlace + index, 0);
                break;
            case kBack:
            case kForward:
                PostMessageW(s->overlay, kMsgFinderCommand,
                             action == kBack ? kCmdFinderBack
                                             : kCmdFinderForward,
                             0);
                break;
            case kGetInfo:
                PostMessageW(s->overlay, kMsgFinderCommand, kCmdFinderGetInfo,
                             0);
                break;
            default:
                break;
        }
    }
    return 1;
}

////////////////////////////////////////////////////////////////////////////////
// Mouse input over the XAML island

// The sidebar's top part and the sidebar button lie over File Explorer's XAML
// island. The island takes the mouse input there even though the sidebar
// window is on top of it, so the input is taken from the thread's message
// queue before it's dispatched and handed to the sidebar window instead.
bool InIslandZone(WindowState* s, POINT pt) {
    if (PtInRect(&s->toggleRect, pt))
        return true;
    // The Finder toolbar, over File Explorer's drag area, and the folder's
    // name.
    if (PtInRect(&s->finderBarRect, pt))
        return true;
    RECT name = FinderNameRect(s);
    if (s->singleTabHidden && PtInRect(&name, pt))
        return true;
    // The Finder tab bar: File Explorer's header (XAML island) reaches over
    // it and would take its clicks.
    RECT tabBar = FinderTabBarRect(s);
    if (PtInRect(&tabBar, pt))
        return true;
    if (!s->xamlToggle && NavButtonsInTabs(s) && PtInRect(&s->tabNavRect, pt))
        return true;
    return pt.y >= s->panelTop && pt.y < s->tabTop && pt.x >= 0 &&
           pt.x < s->asideW;
}

bool IsPointerMessage(UINT message) {
    return message == WM_POINTERUPDATE || message == WM_POINTERDOWN ||
           message == WM_POINTERUP || message == WM_POINTERWHEEL;
}

// File Explorer takes the mouse as pointer input, so over its title bar's
// drag area (where the folder's name is) it gets these.
bool IsNonClientPointerMessage(UINT message) {
    return message == WM_NCPOINTERUPDATE || message == WM_NCPOINTERDOWN ||
           message == WM_NCPOINTERUP;
}

bool IsNonClientMouseMessage(UINT message) {
    return message == WM_NCMOUSEMOVE ||
           (message >= WM_NCLBUTTONDOWN && message <= WM_NCMBUTTONDBLCLK);
}

bool IsClientMouseMessage(UINT message) {
    return message == WM_MOUSEMOVE ||
           (message >= WM_LBUTTONDOWN && message <= WM_MBUTTONDBLCLK) ||
           message == WM_MOUSEWHEEL;
}

void RedirectIslandInput(MSG* msg) {
    UINT message = msg->message;
    bool ncPointer = IsNonClientPointerMessage(message);
    bool pointer = IsPointerMessage(message) || ncPointer;
    bool nonClient = IsNonClientMouseMessage(message);
    if (!pointer && !nonClient && !IsClientMouseMessage(message))
        return;
    if (!msg->hwnd)
        return;

    HWND root = GetAncestor(msg->hwnd, GA_ROOT);
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay || msg->hwnd == s->overlay)
        return;

    // Another window of the thread has the mouse captured: the file list
    // during a selection rectangle, a scroll bar's thumb being dragged, the
    // island itself during a press of its own. Its input stays with it, the
    // release included, even over the zones: taken away, that window would
    // never see the button go up and would go on following the mouse.
    HWND capture = GetCapture();
    if (capture && capture != s->overlay)
        return;

    // Whether the left button is down with this message. A pointer message
    // carries it; the queue's state is the mouse messages' own.
    bool leftDown = pointer ? IS_POINTER_FIRSTBUTTON_WPARAM(msg->wParam)
                            : (GetKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool release = message == WM_LBUTTONUP || message == WM_NCLBUTTONUP ||
                   message == WM_POINTERUP || message == WM_NCPOINTERUP;
    // The button is up: whatever press there was is over, even one whose
    // release went straight to the sidebar window (which had the capture).
    if (!leftDown && !release)
        s->islandPressed = false;

    POINT screen;
    if (pointer || nonClient || message == WM_MOUSEWHEEL) {
        screen = {GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
    } else {
        screen = {GET_X_LPARAM(msg->lParam), GET_Y_LPARAM(msg->lParam)};
        ClientToScreen(msg->hwnd, &screen);
    }
    POINT client = screen;
    ScreenToClient(s->hWnd, &client);

    // The title bar's own pointer input is taken only over the folder's
    // name: elsewhere the window is still moved and zoomed by the system.
    RECT name = FinderNameRect(s);
    bool inZone = ncPointer ? s->singleTabHidden && PtInRect(&name, client)
                            : InIslandZone(s, client);
    if (!inZone) {
        if (s->islandHover) {
            s->islandHover = false;
            SendMessageW(s->overlay, WM_MOUSELEAVE, 0, 0);
        }
        return;
    }

    UINT target = 0;
    if (pointer) {
        POINTER_INFO info{};
        POINTER_BUTTON_CHANGE_TYPE change = POINTER_CHANGE_NONE;
        if (message != WM_POINTERWHEEL &&
            GetPointerInfo(GET_POINTERID_WPARAM(msg->wParam), &info)) {
            change = info.ButtonChangeType;
        }
        switch (message) {
            case WM_POINTERWHEEL:
                target = WM_MOUSEWHEEL;
                break;
            default:
                switch (change) {
                    case POINTER_CHANGE_FIRSTBUTTON_DOWN:
                        target = WM_LBUTTONDOWN;
                        break;
                    case POINTER_CHANGE_FIRSTBUTTON_UP:
                        target = WM_LBUTTONUP;
                        break;
                    case POINTER_CHANGE_SECONDBUTTON_UP:
                        target = WM_RBUTTONUP;
                        break;
                    case POINTER_CHANGE_THIRDBUTTON_UP:
                        target = WM_MBUTTONUP;
                        break;
                    case POINTER_CHANGE_NONE:
                        target = WM_MOUSEMOVE;
                        break;
                    default:
                        // Other buttons going down are only swallowed.
                        target = WM_NULL;
                        break;
                }
                break;
        }
    } else {
        switch (message) {
            case WM_MOUSEMOVE:
            case WM_NCMOUSEMOVE:
                target = WM_MOUSEMOVE;
                break;
            case WM_LBUTTONDOWN:
            case WM_LBUTTONDBLCLK:
            case WM_NCLBUTTONDOWN:
            case WM_NCLBUTTONDBLCLK:
                target = WM_LBUTTONDOWN;
                break;
            case WM_LBUTTONUP:
            case WM_NCLBUTTONUP:
                target = WM_LBUTTONUP;
                break;
            case WM_RBUTTONUP:
            case WM_NCRBUTTONUP:
                target = WM_RBUTTONUP;
                break;
            case WM_MBUTTONUP:
            case WM_NCMBUTTONUP:
                target = WM_MBUTTONUP;
                break;
            case WM_MOUSEWHEEL:
                target = WM_MOUSEWHEEL;
                break;
            default:
                target = WM_NULL;
                break;
        }
    }

    // A press that began outside the zones (on the island or the file list,
    // without a capture) and moves or is released over them: left to the
    // window it began in, which would otherwise never see its release.
    if (target == WM_LBUTTONDOWN) {
        s->islandPressed = true;
    } else if (target == WM_LBUTTONUP ||
               (target == WM_MOUSEMOVE && leftDown)) {
        if (!s->islandPressed)
            return;
        if (target == WM_LBUTTONUP)
            s->islandPressed = false;
    }

    WPARAM keys = 0;
    if (leftDown)
        keys |= MK_LBUTTON;
    if (GetKeyState(VK_CONTROL) & 0x8000)
        keys |= MK_CONTROL;
    if (GetKeyState(VK_SHIFT) & 0x8000)
        keys |= MK_SHIFT;

    msg->message = WM_NULL;
    if (target == WM_NULL)
        return;
    if (target == WM_MOUSEWHEEL) {
        SendMessageW(s->overlay, WM_MOUSEWHEEL,
                     MAKEWPARAM(keys, GET_WHEEL_DELTA_WPARAM(msg->wParam)),
                     MAKELPARAM(screen.x, screen.y));
        return;
    }
    s->islandHover = true;
    t_forwardingInput = true;
    SendMessageW(s->overlay, target, keys, MAKELPARAM(client.x, client.y));
    t_forwardingInput = false;
}

namespace TouchpadSwipe {
void OnExplorerMouseInput();
}

// The mouse over the folder's name.
//
// File Explorer's window gets no mouse input over the folder's name: the
// system hands it to something before it reaches the window's thread, so
// neither the sidebar window nor the thread's message hook sees it. While the
// mouse is near the name, it's read from the system with a low-level mouse
// hook and given to the sidebar window. The hook is only there while the
// mouse is near the name, so the rest of the time no mouse movement waits on
// File Explorer.
thread_local HHOOK t_titleMouseHook;
thread_local WindowState* t_titleMouseState;
// Set while the sidebar window handles such input.
thread_local bool t_rawTitleInput;

// Near the folder's name, in client pixels: where the hook stays.
bool NearFinderTitle(WindowState* s, POINT pt) {
    if (!s->singleTabHidden || IsRectEmpty(&s->finderTitleRect))
        return false;
    RECT zone = s->finderTitleRect;
    zone.left -= 32;
    zone.right += 32;
    zone.top = std::min<LONG>(zone.top, 0) - 32;
    zone.bottom += 16;
    return PtInRect(&zone, pt);
}

LRESULT CALLBACK TitleMouseHookProc(int code, WPARAM wParam, LPARAM lParam) {
    // Kept short: every mouse movement of the system waits on it.
    WindowState* s = t_titleMouseState;
    if (code == HC_ACTION && s && !g_unloading && s->overlay) {
        switch (wParam) {
            case WM_MOUSEMOVE:
            case WM_LBUTTONDOWN:
            case WM_LBUTTONUP:
            case WM_RBUTTONUP: {
                auto const* info =
                    reinterpret_cast<MSLLHOOKSTRUCT const*>(lParam);
                PostMessageW(s->overlay, kMsgTitleMouse, wParam,
                             MAKELPARAM(info->pt.x, info->pt.y));
                break;
            }
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void RemoveTitleMouseHook() {
    if (t_titleMouseHook)
        UnhookWindowsHookEx(t_titleMouseHook);
    t_titleMouseHook = nullptr;
    t_titleMouseState = nullptr;
}

// The hook is set when the mouse comes near the folder's name of a window of
// this thread (OnTick, and the thread's mouse input).
void UpdateTitleMouseHook(WindowState* s) {
    if (g_unloading || !s->overlay || !s->singleTabHidden)
        return;
    if (t_titleMouseHook && t_titleMouseState == s)
        return;
    POINT cursor;
    if (!GetCursorPos(&cursor))
        return;
    POINT pt = cursor;
    ScreenToClient(s->hWnd, &pt);
    if (!NearFinderTitle(s, pt) ||
        GetAncestor(WindowFromPointReal(cursor), GA_ROOT) != s->hWnd) {
        return;
    }
    if (!t_titleMouseHook) {
        t_titleMouseHook = SetWindowsHookExW(WH_MOUSE_LL, TitleMouseHookProc,
                                             GetCurrentModuleHandle(), 0);
    }
    t_titleMouseState = t_titleMouseHook ? s : nullptr;
}

// The hook's input (kMsgTitleMouse), given to the sidebar window as its own
// mouse input. File Explorer may get the same input too, as it does where the
// thread's message hook hands it over (RedirectIslandInput): that copy is
// ignored for a moment (IgnoreTitleInput).
void HandleTitleMouse(WindowState* s, UINT message, POINT screen) {
    if (t_titleMouseState != s || !s->overlay)
        return;
    POINT client = screen;
    ScreenToClient(s->overlay, &client);
    RECT name = FinderNameRect(s);
    bool inTitle = s->singleTabHidden && PtInRect(&name, client);
    bool titlePressed = s->pressed >= 0 && s->pressed < (int)s->hits.size() &&
                        (s->hits[s->pressed].kind == kHitFinderTitle ||
                         s->hits[s->pressed].kind == kHitFinderProxy);
    // A press needs this window to be the one under the mouse, not another
    // window over it.
    if (inTitle && message != WM_MOUSEMOVE && message != WM_LBUTTONUP &&
        GetAncestor(WindowFromPointReal(screen), GA_ROOT) != s->hWnd) {
        inTitle = false;
    }
    bool forward = inTitle || (titlePressed && (message == WM_MOUSEMOVE ||
                                                message == WM_LBUTTONUP));
    if (forward) {
        if (message == WM_LBUTTONDOWN)
            s->titleRawDown = true;
        else if (message == WM_LBUTTONUP)
            s->titleRawDown = false;
        s->titleRawUntil = GetTickCount64() + 500;
        s->titleRawHover = inTitle;
        WPARAM keys = 0;
        if (s->titleRawDown)
            keys |= MK_LBUTTON;
        if (GetKeyState(VK_CONTROL) < 0)
            keys |= MK_CONTROL;
        if (GetKeyState(VK_SHIFT) < 0)
            keys |= MK_SHIFT;
        // Restored after: the window may run a loop meanwhile (a window
        // move), which handles other input.
        bool wasRaw = t_rawTitleInput, wasForwarding = t_forwardingInput;
        t_rawTitleInput = true;
        t_forwardingInput = true;
        SendMessageW(s->overlay, message, keys,
                     MAKELPARAM(client.x, client.y));
        t_forwardingInput = wasForwarding;
        t_rawTitleInput = wasRaw;
    } else {
        if (message == WM_LBUTTONUP)
            s->titleRawDown = false;
        if (s->titleRawHover) {
            s->titleRawHover = false;
            bool wasRaw = t_rawTitleInput;
            t_rawTitleInput = true;
            SendMessageW(s->overlay, WM_MOUSELEAVE, 0, 0);
            t_rawTitleInput = wasRaw;
        }
    }
    // Away from the name, with no press of the name going on: the hook goes.
    if (t_titleMouseState == s && !s->titleRawDown && !titlePressed) {
        POINT pt = screen;
        ScreenToClient(s->hWnd, &pt);
        if (!NearFinderTitle(s, pt))
            RemoveTitleMouseHook();
    }
}

// File Explorer's copy of input that the hook has given to the sidebar window
// over the folder's name.
bool IgnoreTitleInput(WindowState* s, LPARAM lParam) {
    if (t_rawTitleInput || !s->titleRawUntil ||
        GetTickCount64() > s->titleRawUntil) {
        return false;
    }
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    RECT name = FinderNameRect(s);
    return s->singleTabHidden && PtInRect(&name, pt);
}

// A click or key that may open a folder: the window's state follows it
// quickly (kTimerQuick).
void StartQuickRefresh(MSG const* msg) {
    switch (msg->message) {
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_XBUTTONUP:
        case WM_POINTERUP:
            break;
        case WM_KEYUP:
            // Typing a name (rename, search, Go to Folder) or letting go of a
            // modifier opens nothing: only Enter does there.
            switch (msg->wParam) {
                case VK_SHIFT:
                case VK_CONTROL:
                case VK_MENU:
                case VK_LWIN:
                case VK_RWIN:
                    return;
                case VK_RETURN:
                    break;
                default: {
                    WCHAR className[16];
                    HWND focus = GetFocus();
                    if (focus &&
                        GetClassNameW(focus, className, ARRAYSIZE(className)) &&
                        _wcsicmp(className, L"Edit") == 0) {
                        return;
                    }
                    break;
                }
            }
            break;
        default:
            return;
    }
    HWND root = msg->hwnd ? GetAncestor(msg->hwnd, GA_ROOT) : nullptr;
    WindowState* s = root ? FindWindowState(root) : nullptr;
    if (!s || !s->overlay)
        return;
    s->quickUntil = GetTickCount64() + 800;
    if (!s->quickTimer)
        s->quickTimer = SetTimer(s->overlay, kTimerQuick, 40, nullptr) != 0;
}

LRESULT CALLBACK GetMessageHookProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE && !g_unloading) {
        auto* msg = reinterpret_cast<MSG*>(lParam);
        HandleCaptionMouse(msg);
        StartQuickRefresh(msg);
        if ((msg->message >= WM_MOUSEFIRST && msg->message <= WM_MOUSELAST) ||
            msg->message == WM_NCMOUSEMOVE ||
            (msg->message >= WM_POINTERUPDATE &&
             msg->message <= WM_POINTERLEAVE)) {
            TouchpadSwipe::OnExplorerMouseInput();
        }
        if (msg->message != WM_MOUSELEAVE)
            RedirectIslandInput(msg);
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Attach and detach

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam);
LRESULT CALLBACK CabinetSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     UINT_PTR uIdSubclass,
                                     DWORD_PTR dwRefData);

// File Explorer asks for its header's height when it lays out the window.
void RefreshHeaderHeight(HWND hWnd) {
    RECT client;
    if (!GetClientRect(hWnd, &client) || IsIconic(hWnd))
        return;
    SendMessageW(hWnd, WM_SIZE, SIZE_RESTORED,
                 MAKELPARAM(client.right, client.bottom));
}

// The header's height comes from XAML's desired size, which is only updated
// when XAML lays the header out again, after a row was hidden or shown (or the
// mod's changes were restored). So the height is asked again a few times
// after that; until then, the rows would be squeezed into the old height.
void ScheduleHeaderHeight(WindowState* s) {
    if (!s->overlay)
        return;
    s->headerHeightRefreshes = 3;
    SetTimer(s->overlay, kTimerHeaderHeight, 120, nullptr);
}

void Attach(HWND hWnd, bool fresh = false) {
    if (g_unloading || !IsWindow(hWnd) ||
        GetWindowThreadProcessId(hWnd, nullptr) != GetCurrentThreadId()) {
        return;
    }
    if (FindWindowState(hWnd))
        return;

    auto* s = new WindowState;
    s->hWnd = hWnd;
    s->dpi = GetDpiForWindow(hWnd);
    if (!s->dpi)
        s->dpi = 96;
    s->attachTime = GetTickCount64();
    s->fresh = fresh;
    s->collapsed = Wh_GetIntValue(L"sidebarCollapsed", 0) != 0;

    s->overlay = CreateWindowExW(
        WS_EX_NOPARENTNOTIFY, kOverlayClassName, L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, 0, 0, 0, 0, hWnd, nullptr,
        GetCurrentModuleHandle(), s);
    if (!s->overlay) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        delete s;
        return;
    }

    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_windows[hWnd] = s;
    }
    if (t_attachedWindows++ == 0) {
        if (!t_keyboardHook) {
            t_keyboardHook = SetWindowsHookExW(WH_KEYBOARD, KeyboardHookProc,
                                               nullptr, GetCurrentThreadId());
        }
        if (!t_messageHook) {
            t_messageHook = SetWindowsHookExW(WH_GETMESSAGE, GetMessageHookProc,
                                              nullptr, GetCurrentThreadId());
        }
    }
    BufferedPaintInit();

    if (!SetWindowSubclass(hWnd, CabinetSubclassProc, 0, (DWORD_PTR)s)) {
        // Without the subclass, the window's end wouldn't detach it (and
        // the thread's hooks would outlive the mod): not attached at all.
        Wh_Log(L"SetWindowSubclass failed: %u", GetLastError());
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            g_windows.erase(hWnd);
        }
        DestroyWindow(s->overlay);
        BufferedPaintUnInit();
        if (--t_attachedWindows == 0) {
            if (t_keyboardHook) {
                UnhookWindowsHookEx(t_keyboardHook);
                t_keyboardHook = nullptr;
            }
            if (t_messageHook) {
                UnhookWindowsHookEx(t_messageHook);
                t_messageHook = nullptr;
            }
        }
        delete s;
        return;
    }

    s->dropTarget = new SidebarDropTarget(s);
    if (FAILED(RegisterDragDrop(s->overlay, s->dropTarget))) {
        s->dropTarget->s = nullptr;
        s->dropTarget->Release();
        s->dropTarget = nullptr;
    }
    CreateTooltip(s);

    ApplyBackdrop(s);
    Relayout(s);
    TryApplyHeader(s);
    RequestLoad(s, true);
    SetTimer(s->overlay, kTimerTick, 300, nullptr);
    StartCaptionTimer(s);
    {
        // Drives added or removed, media inserted, and free space changed by
        // the shell's own file operations.
        SHChangeNotifyEntry entry{};
        entry.fRecursive = FALSE;  // pidl nullptr: the whole namespace.
        s->drivesNotify = SHChangeNotifyRegister(
            s->overlay, SHCNRF_ShellLevel | SHCNRF_InterruptLevel |
                            SHCNRF_NewDelivery,
            SHCNE_DRIVEADD | SHCNE_DRIVEREMOVED | SHCNE_MEDIAINSERTED |
                SHCNE_MEDIAREMOVED | SHCNE_FREESPACE,
            kMsgDrivesChanged, 1, &entry);
    }
    RefreshHeaderHeight(hWnd);
    RedrawWindow(hWnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);

    Wh_Log(L"Attached to window %08X", (DWORD)(ULONG_PTR)hWnd);
}

void FreeThreadGlassBuffer();

void Detach(WindowState* s, bool destroying) {
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        g_windows.erase(s->hWnd);
    }

    if (s->overlay && IsWindow(s->overlay)) {
        Unnudge(s);
        // WM_DESTROY revokes the drop target and stops the timers. The tooltip
        // is owned by the overlay and goes with it.
        DestroyWindow(s->overlay);
    }
    s->overlay = nullptr;
    s->tooltip = nullptr;

    ClearTabRegions(s);
    for (auto const& [tab, rect] : s->intended) {
        if (!IsWindow(tab))
            continue;
        RemoveWindowSubclass(tab, TabSubclassProc, 0);
        if (!destroying) {
            t_ownTabMove = true;
            SetWindowPos(tab, nullptr, rect.left, rect.top,
                         rect.right - rect.left, rect.bottom - rect.top,
                         SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
            t_ownTabMove = false;
        }
    }
    s->intended.clear();

    RestoreHeader(s);

    if (s->searchWindow && IsWindow(s->searchWindow))
        DestroyWindow(s->searchWindow);
    s->searchWindow = nullptr;
    if (s->goToWindow && IsWindow(s->goToWindow))
        DestroyWindow(s->goToWindow);
    s->goToWindow = nullptr;
    QuickLook::CloseFor(s->hWnd);
    FinderPathMenu::CloseFor(s->hWnd);
    FinderShareUi::Forget(s->hWnd);
    if (s->searchScope)
        ILFree(s->searchScope);
    s->searchScope = nullptr;

    if (s->sysMenuRemoved && !destroying) {
        LONG_PTR style = GetWindowLongPtrW(s->hWnd, GWL_STYLE);
        if (!(style & WS_SYSMENU))
            SetWindowLongPtrW(s->hWnd, GWL_STYLE, style | WS_SYSMENU);
        SetWindowPos(s->hWnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                         SWP_FRAMECHANGED);
    }
    s->sysMenuRemoved = false;

    if (!destroying) {
        // Let File Explorer set its own frame and backdrop again.
        if (s->haveExplorerMargins)
            DwmExtendFrameIntoClientArea(s->hWnd, &s->explorerMargins);
        COLORREF caption = kDwmColorDefault;
        DwmSetWindowAttribute_Original(s->hWnd, kDwmwaCaptionColor, &caption,
                                       sizeof(caption));
        DwmSetWindowAttribute_Original(s->hWnd, 34 /* DWMWA_BORDER_COLOR */,
                                       &caption, sizeof(caption));
        if (EffectiveBackdrop() != kBackdropDefault) {
            int backdrop = s->explorerBackdrop >= 0 ? s->explorerBackdrop
                                                    : kBackdropMicaAlt;
            DwmSetWindowAttribute(s->hWnd, kDwmwaSystemBackdropType, &backdrop,
                                  sizeof(backdrop));
        }
        SendMessageW(s->hWnd, WM_DWMCOMPOSITIONCHANGED, 0, 0);
        RefreshHeaderHeight(s->hWnd);
        RedrawWindow(s->hWnd, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }

    RemoveWindowSubclass(s->hWnd, CabinetSubclassProc, 0);

    FreeItems(s->favorites);
    FreeItems(s->drives);
    s->bitmaps.clear();
    s->brush = nullptr;
    s->rt = nullptr;

    BufferedPaintUnInit();
    if (--t_attachedWindows == 0) {
        if (t_keyboardHook) {
            UnhookWindowsHookEx(t_keyboardHook);
            t_keyboardHook = nullptr;
        }
        if (t_messageHook) {
            UnhookWindowsHookEx(t_messageHook);
            t_messageHook = nullptr;
        }
        FreeThreadGlassBuffer();
    }
    Wh_Log(L"Detached from window %08X", (DWORD)(ULONG_PTR)s->hWnd);
    delete s;
}

// Re-applies everything after a settings or theme change.
void Refresh(WindowState* s) {
    RestoreHeader(s);
    memset(s->regionKey, 0, sizeof(s->regionKey));
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        s->appliedMargins = {-2, -2, -2, -2};
    }
    s->viewKey = 0;
    s->xamlKey.clear();
    s->bitmaps.clear();
    s->brush = nullptr;
    s->rt = nullptr;
    if (s->tooltip)
        SetWindowTheme(s->tooltip, g_darkMode ? L"DarkMode_Explorer" : nullptr,
                       nullptr);
    ApplyBackdrop(s);
    Relayout(s);
    TryApplyHeader(s);
    Relayout(s);
    RequestLoad(s, true);
    InvalidateRect(s->overlay, nullptr, FALSE);
    RefreshHeaderHeight(s->hWnd);
    ScheduleHeaderHeight(s);
    // The file list only repaints what changes, so everything it drew with
    // the previous darkness or colors is repainted.
    RedrawWindow(s->hWnd, nullptr, nullptr,
                 RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_FRAME);
}

////////////////////////////////////////////////////////////////////////////
// Single window: folders opened in new tabs of this window


winrt::com_ptr<IShellBrowser> GetTabShellBrowser(HWND tab) {
    winrt::com_ptr<IShellBrowser> result;
    if (!tab)
        return result;
    result.copy_from(reinterpret_cast<IShellBrowser*>(
        SendMessageW(tab, kMsgGetShellBrowser, 0, 0)));
    return result;
}

std::set<HWND> GetTabs(HWND hWnd) {
    std::set<HWND> tabs;
    for (HWND child =
             FindWindowExW(hWnd, nullptr, L"ShellTabWindowClass", nullptr);
         child;
         child = FindWindowExW(hWnd, child, L"ShellTabWindowClass", nullptr)) {
        tabs.insert(child);
    }
    return tabs;
}

void InvalidateHit(WindowState* s, int hit);

// The item under the mouse, drawn hovered and with its tooltip.
void SetHover(WindowState* s, int hit) {
    if (hit == s->hover)
        return;
    // Only the two items repainted, not the whole window: the hover is drawn
    // inside each item's own rectangle.
    InvalidateHit(s, s->hover);
    s->hover = hit;
    InvalidateHit(s, hit);
    UpdateTooltipRect(s);
}

// The mouse's last move over an item can be missed (it left quickly, or a
// click came right after it from another item): the item would stay drawn as
// hovered. Checked now and then with the mouse's real place.
void CheckHover(WindowState* s) {
    POINT cursor;
    if (s->hover < 0 || !s->overlay || GetCapture() == s->overlay ||
        !GetCursorPos(&cursor)) {
        return;
    }
    int hit = -1;
    if (GetAncestor(WindowFromPointReal(cursor), GA_ROOT) == s->hWnd) {
        ScreenToClient(s->overlay, &cursor);
        hit = HitTest(s, MAKELPARAM(cursor.x, cursor.y));
    }
    SetHover(s, hit);
}

void OnTick(WindowState* s) {
    if (g_unloading || !IsWindowVisible(s->hWnd) || IsIconic(s->hWnd))
        return;
    CheckHover(s);
    ULONGLONG tickNow = GetTickCount64();
    if (tickNow - s->lastXamlPrune >= 20000) {
        s->lastXamlPrune = tickNow;
        PruneDeadXamlRefs(s);
    }
    // The mouse over the folder's name: the hook comes when the mouse is
    // near it and goes once it's away.
    UpdateTitleMouseHook(s);
    // A press of the name whose release was never seen (the hook missed
    // it) doesn't keep the hook forever.
    if (s->titleRawDown && !(GetAsyncKeyState(VK_LBUTTON) & 0x8000))
        s->titleRawDown = false;
    if (t_titleMouseState == s && !s->titleRawDown) {
        POINT cursor;
        if (GetCursorPos(&cursor)) {
            ScreenToClient(s->hWnd, &cursor);
            if (!NearFinderTitle(s, cursor))
                RemoveTitleMouseHook();
        }
    }

    TryStyleCommandBar(s);
    // File Explorer's own status bar is moved below the panel by its height,
    // measured with the tab's layout. It can show up later (its buttons then
    // appear over the bottom of the file list): its height alone is measured
    // again here, the rest of the layout stays as the layout measured it.
    if (HWND activeTab = GetActiveTab(s->hWnd); activeTab) {
        RECT tabRect, viewRect;
        HWND defView = FindVisibleDescendant(activeTab, L"SHELLDLL_DefView");
        bool opaque = !defView || !FindWindowExW(defView, nullptr,
                                                 L"DirectUIHWND", nullptr);
        if (opaque != s->contentOpaque) {
            s->contentOpaque = opaque;
            if (int corner = ContentCornerPx(s); corner > 0) {
                RECT r{s->asideW, s->tabTop, s->asideW + corner,
                       s->tabTop + corner};
                InvalidateRect(s->overlay, &r, FALSE);
            }
        }
        if (defView && GetWindowRect(activeTab, &tabRect) &&
            GetWindowRect(GetParent(defView), &viewRect) &&
            viewRect.bottom > viewRect.top && tabRect.bottom > tabRect.top) {
            int statusH = std::clamp<int>(tabRect.bottom - viewRect.bottom, 0,
                                          Scale(s, 80));
            if (statusH != s->statusH) {
                s->statusH = statusH;
                Relayout(s);
            }
        }
    }
    if (g_settings.headerInPanel && !s->headerApplied) {
        TryApplyHeader(s);
        if (!s->headerApplied && !s->nudged && g_xamlHooked &&
            GetTickCount64() - s->attachTime > 600) {
            NudgeIsland(s);
        }
    }

    if (s->translucent && GetTickCount64() - s->lastKeyCheck > 1000) {
        s->lastKeyCheck = GetTickCount64();
        COLORREF key;
        HWND activeTab = GetActiveTab(s->hWnd);
        if (activeTab && DetectViewKey(s, activeTab, &key) &&
            key != s->viewKey) {
            Wh_Log(L"File list background: %06X", (UINT)key);
            s->viewKey = key;
            g_viewKey = key;
        }
    }

    Relayout(s);
    UpdateViewInfo(s);
    UpdateNavEnabled(s);
    UpdateRoundedTabs(s);
    // The sidebar's drives come with the shell's notifications
    // (kMsgDrivesChanged) and its favorites are read again when the window
    // is activated: there's no reload every minute (it was for the drive
    // usage bars, which the Finder doesn't have).
}

// Whether the current view scrolls sideways (Columns, File Explorer's List
// view): two fingers moving sideways there scroll, they don't go back.
bool ViewScrollsSideways(WindowState* s) {
    auto browser = GetShellBrowser(s);
    winrt::com_ptr<IShellView> view;
    if (!browser || FAILED(browser->QueryActiveShellView(view.put())) || !view)
        return false;
    auto folderView = view.try_as<IFolderView2>();
    FOLDERVIEWMODE mode = FVM_AUTO;
    int iconSize = 0;
    return folderView &&
           SUCCEEDED(folderView->GetViewModeAndIconSize(&mode, &iconSize)) &&
           mode == FVM_LIST;
}

LRESULT CALLBACK CabinetSubclassProc(HWND hWnd,
                                     UINT uMsg,
                                     WPARAM wParam,
                                     LPARAM lParam,
                                     UINT_PTR uIdSubclass,
                                     DWORD_PTR dwRefData) {
    auto* s = reinterpret_cast<WindowState*>(dwRefData);
    if (uMsg && uMsg == SwipeMessage()) {
        if (!g_unloading && !ViewScrollsSideways(s)) {
            PostMessageW(hWnd, WM_APPCOMMAND, reinterpret_cast<WPARAM>(hWnd),
                         MAKELPARAM(0, wParam ? APPCOMMAND_BROWSER_BACKWARD
                                              : APPCOMMAND_BROWSER_FORWARD));
        }
        return 0;
    }
    switch (uMsg) {
        case WM_NCDESTROY: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            Detach(s, true);
            return result;
        }

        case WM_SYSCOMMAND:
            // Alt+Space that the keyboard hook didn't see (the key went to
            // the XAML content): Windows would do nothing for a window
            // without WS_SYSMENU.
            if ((wParam & 0xFFF0) == SC_KEYMENU && lParam == L' ' &&
                !g_unloading && s->overlay && s->sysMenuRemoved) {
                PostMessageW(s->overlay, kMsgFinderCommand,
                             kCmdFinderWindowMenu, 0);
                return 0;
            }
            break;

        case WM_SIZE:
        case WM_WINDOWPOSCHANGED: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            Relayout(s);
            // The caption buttons may have moved.
            StartCaptionTimer(s);
            if (uMsg == WM_SIZE ||
                !(reinterpret_cast<WINDOWPOS*>(lParam)->flags & SWP_NOMOVE)) {
                FollowFinderPopups(s);
            }
            return result;
        }

        case WM_DPICHANGED: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            StartCaptionTimer(s);
            s->bitmaps.clear();
            memset(s->regionKey, 0, sizeof(s->regionKey));
            Relayout(s);
            InvalidateRect(s->overlay, nullptr, FALSE);
            return result;
        }

        case WM_ACTIVATE: {
            LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
            if (LOWORD(wParam) != WA_INACTIVE)
                RequestLoad(s, false);
            StartCaptionTimer(s);
            return result;
        }

        case WM_PARENTNOTIFY:
            if (LOWORD(wParam) == WM_CREATE && s->overlay)
                PostMessageW(s->overlay, kMsgRelayout, 0, 0);
            break;

        case WM_SETTINGCHANGE:
            if (lParam && wcscmp(reinterpret_cast<PCWSTR>(lParam),
                                 L"ImmersiveColorSet") == 0) {
                LoadThemeColors();
                NinePatch::UpdateColors();
                if (s->overlay)
                    PostMessageW(s->overlay, kMsgRelayout, 1, 0);
            }
            break;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// Repaints one item of the overlay (hits from the last paint).
void InvalidateHit(WindowState* s, int hit) {
    if (hit < 0 || hit >= (int)s->hits.size())
        return;
    Hit const& h = s->hits[hit];
    InvalidateDipRect(s, h.rect);
    // A Finder tab is drawn as hovered (its fill and its clearer close
    // button) while the mouse is over the tab or over its close button: the
    // whole tab is repainted for either.
    if (h.kind == kHitFinderTab || h.kind == kHitFinderTabClose) {
        for (Hit const& other : s->hits) {
            if (other.index == h.index && &other != &h &&
                (other.kind == kHitFinderTab ||
                 other.kind == kHitFinderTabClose)) {
                InvalidateDipRect(s, other.rect);
            }
        }
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hWnd,
                                UINT uMsg,
                                WPARAM wParam,
                                LPARAM lParam) {
    if (uMsg == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA,
                          (LONG_PTR)create->lpCreateParams);
    }
    auto* s = reinterpret_cast<WindowState*>(
        GetWindowLongPtrW(hWnd, GWLP_USERDATA));

    // Shell context menu owner-drawn items and submenus.
    if (s && (s->menu3 || s->menu2) &&
        (uMsg == WM_INITMENUPOPUP || uMsg == WM_DRAWITEM ||
         uMsg == WM_MEASUREITEM || uMsg == WM_MENUCHAR)) {
        LRESULT result = 0;
        if (s->menu3 &&
            SUCCEEDED(s->menu3->HandleMenuMsg2(uMsg, wParam, lParam,
                                               &result))) {
            return result;
        }
        if (s->menu2 &&
            SUCCEEDED(s->menu2->HandleMenuMsg(uMsg, wParam, lParam))) {
            return 0;
        }
    }

    if (!s)
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);

    switch (uMsg) {
        case WM_ERASEBKGND:
            return 1;

        case WM_NCHITTEST: {
            // The row of the folder's name, except the name and its icon:
            // File Explorer's title bar below, which moves, snaps and zooms
            // the window, as without the mod.
            if (s->singleTabHidden) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hWnd, &pt);
                RECT name = FinderNameRect(s);
                if (PtInRect(&s->finderTitleRect, pt) &&
                    !PtInRect(&name, pt)) {
                    return HTTRANSPARENT;
                }
            }
            // The translucent panel is drawn here, but the input goes to File
            // Explorer's windows below.
            if (s->translucent) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ScreenToClient(hWnd, &pt);
                // Except the Finder status bar under the file list, which is
                // the mod's own (its icon size slider), as in light mode.
                RECT panel = PanelRect(s);
                // And what the mod draws over File Explorer's header (the
                // folder's name, the Finder toolbar and tab bar): its own.
                bool own = InIslandZone(s, pt);
                if (PtInRect(&panel, pt) && !own &&
                    !(s->contentBottom < s->panelBottom &&
                      pt.y >= s->contentBottom)) {
                    return HTTRANSPARENT;
                }
            }
            break;
        }

        case WM_DESTROY:
            // Also reached when File Explorer's window is closed, before its
            // own WM_NCDESTROY.
            FreePendingOverlayPayloads(hWnd);
            Accessibility::Disconnect(s, hWnd);
            if (s->drivesNotify) {
                SHChangeNotifyDeregister(s->drivesNotify);
                s->drivesNotify = 0;
            }
            KillTimer(hWnd, kTimerTick);
            KillTimer(hWnd, kTimerTitleClick);
            if (t_titleMouseState == s)
                RemoveTitleMouseHook();
            KillTimer(hWnd, kTimerCaption);
            s->captionTimer = false;
            KillTimer(hWnd, kTimerUnnudge);
            KillTimer(hWnd, kTimerHeaderHeight);
            KillTimer(hWnd, kTimerSettle);
            KillTimer(hWnd, kTimerReloadFavorites);
            if (s->dropTarget) {
                RevokeDragDrop(hWnd);
                s->dropTarget->s = nullptr;
                s->dropTarget->Release();
                s->dropTarget = nullptr;
            }
            s->tooltip = nullptr;
            return 0;

        case WM_NCDESTROY:
            FreePendingOverlayPayloads(hWnd);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            s->overlay = nullptr;
            return 0;

        case WM_GETOBJECT: {
            LRESULT result = 0;
            if (Accessibility::HandleGetObject(s, hWnd, wParam, lParam,
                                               &result)) {
                return result;
            }
            break;
        }

        case kMsgAccessibleInvoke:
            if (!g_unloading)
                Accessibility::Invoked(s, wParam, lParam);
            return 0;

        case kMsgRefreshViews:
            for (HWND tab : GetTabs(s->hWnd)) {
                auto browser = GetTabShellBrowser(tab);
                winrt::com_ptr<IShellView> view;
                if (browser &&
                    SUCCEEDED(browser->QueryActiveShellView(view.put())) &&
                    view) {
                    view->Refresh();
                }
            }
            return 0;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            if (hdc)
                Paint(s, hdc, ps.rcPaint);
            EndPaint(hWnd, &ps);
            return 0;
        }

        case WM_NOTIFY: {
            auto* header = reinterpret_cast<NMHDR*>(lParam);
            if (header->hwndFrom == s->tooltip &&
                header->code == TTN_GETDISPINFOW) {
                auto* info = reinterpret_cast<NMTTDISPINFOW*>(lParam);
                static thread_local WCHAR text[512];
                text[0] = 0;
                if (s->hover >= 0 && s->hover < (int)s->hits.size()) {
                    wcsncpy_s(text, ARRAYSIZE(text),
                              TooltipText(s, s->hits[s->hover]).c_str(),
                              _TRUNCATE);
                }
                info->lpszText = text;
                return 0;
            }
            break;
        }

        case WM_TIMER:
            if (wParam == kTimerTick)
                OnTick(s);
            else if (wParam == kTimerTitleClick) {
                KillTimer(hWnd, kTimerTitleClick);
                s->titleClickTime = 0;
                if (!g_unloading)
                    ShowFinderPathMenu(s);
            }
            else if (wParam == kTimerCaption)
                OnCaptionTimer(s);
            else if (wParam == kTimerUnnudge)
                Unnudge(s);
            else if (wParam == kTimerHeaderHeight) {
                if (--s->headerHeightRefreshes <= 0 || g_unloading)
                    KillTimer(hWnd, kTimerHeaderHeight);
                if (!g_unloading)
                    RefreshHeaderHeight(s->hWnd);
            }
            else if (wParam == kTimerEditNewItem)
                OnEditNewItemTimer(s);
            else if (wParam == kTimerSettle) {
                if (GetTickCount64() > s->settleUntil || g_unloading) {
                    KillTimer(hWnd, kTimerSettle);
                    // A new tab's file list can paint before its layout
                    // settles, with the wrong background and scroll bars,
                    // until it's scrolled.
                    HWND settledTab =
                        g_unloading ? nullptr : GetActiveTab(s->hWnd);
                    if (settledTab && s->translucent) {
                        RedrawWindow(settledTab, nullptr, nullptr,
                                     RDW_INVALIDATE | RDW_ERASE | RDW_FRAME |
                                         RDW_ALLCHILDREN);
                    }
                }
                if (!g_unloading) {
                    TryStyleCommandBar(s);
                    UpdateHeaderMargins(s);
                    // The new tab's navigation pane and file list laid out:
                    // move the tabs right away rather than at the next tick.
                    HWND activeTab = GetActiveTab(s->hWnd);
                    if (activeTab && !IsIconic(s->hWnd) &&
                        MeasureActiveTab(s, activeTab)) {
                        Relayout(s);
                    }
                }
            }
            else if (wParam == kTimerQuick) {
                if (GetTickCount64() > s->quickUntil || g_unloading) {
                    KillTimer(hWnd, kTimerQuick);
                    s->quickTimer = false;
                }
                if (!g_unloading && IsWindowVisible(s->hWnd) &&
                    !IsIconic(s->hWnd)) {
                    UpdateViewInfo(s);
                    UpdateNavEnabled(s);
                }
            }
            else if (wParam == kTimerReloadFavorites) {
                KillTimer(hWnd, kTimerReloadFavorites);
                RequestLoad(s, true);
            }
            return 0;

        case kMsgRelayout:
            if (wParam == 1) {
                Refresh(s);
                StartCaptionTimer(s);
            } else {
                Relayout(s);
            }
            return 0;

        case kMsgTryHeader:
            if (!s->headerApplied && g_settings.headerInPanel) {
                TryApplyHeader(s);
                if (s->headerApplied)
                    Relayout(s);
            } else {
                TryStyleCommandBar(s);
            }
            return 0;

        case kMsgHeaderHeight:
            RefreshHeaderHeight(s->hWnd);
            ScheduleHeaderHeight(s);
            return 0;

        case kMsgHeaderLayout: {
            s->layoutPosted = false;
            if (!s->headerApplied)
                return 0;
            if (auto object = s->navBar.get()) {
                ApplyNavButtons(s, object.as<mux::FrameworkElement>());
            }
            AlignHeaderInsets(s);
            MeasureHiddenCommandBarHeader(s);
            MeasureRowLayout(s);
            RECT navRect;
            if (MeasureHeaderTop(s, &navRect) &&
                navRect.top != s->headerTopPx) {
                Relayout(s);
            }
            UpdateRoundedTabs(s);
            return 0;
        }

        case kMsgSideData:
            OnSideData(s, reinterpret_cast<SideData*>(lParam));
            return 0;

        case kMsgFolderSize:
            if ((wParam & ~(kFolderSizeDone | kFolderSizeTooBig)) ==
                    s->folderSize.job &&
                !s->folderSize.done) {
                s->folderSize.size = static_cast<ULONGLONG>(lParam);
                if (wParam & kFolderSizeDone) {
                    s->folderSize.done = true;
                    s->folderSize.tooBig = (wParam & kFolderSizeTooBig) != 0;
                    s->folderSize.cancel = nullptr;
                }
                // The status text is made again with the new size.
                s->statusKey.time = 0;
                UpdateViewInfo(s);
            }
            return 0;

        case kMsgFreeSpace: {
            auto& space = s->freeSpaceCache;
            if (!space.job)
                return 0;
            {
                std::lock_guard<std::mutex> lock(space.job->mutex);
                if (!space.job->done)
                    return 0;
                space.text = space.job->text;
            }
            space.job = nullptr;
            s->statusKey.time = 0;
            UpdateViewInfo(s);
            return 0;
        }

        case kMsgFavoritesChanged:
            // The shell may finish pinning a little later, so load the
            // favorites again once it surely has.
            RequestLoad(s, true);
            SetTimer(hWnd, kTimerReloadFavorites, 1500, nullptr);
            return 0;

        case kMsgDrivesChanged: {
            PIDLIST_ABSOLUTE* pidls = nullptr;
            LONG event = 0;
            HANDLE lock = SHChangeNotification_Lock(
                reinterpret_cast<HANDLE>(wParam), static_cast<DWORD>(lParam),
                &pidls, &event);
            if (lock)
                SHChangeNotification_Unlock(lock);
            // A drive was added, removed or formatted, or a file operation
            // changed the free space: the status bar asks again on the next
            // tick instead of waiting for its caches to expire.
            s->freeSpaceCache.path.clear();
            s->folderNames.time = 0;
            s->statusKey.time = 0;
            // A drive's new label, in the path bar.
            s->pathSegments.clear();
            // Often several at once (and free space after each file
            // operation): loaded once they stop.
            if (!g_unloading)
                SetTimer(hWnd, kTimerReloadFavorites, 1500, nullptr);
            return 0;
        }

        case kMsgFavoritesReordered:
            if (!s->favDragging) {
                ApplyFavoriteOrder(s->favorites);
                s->hover = -1;
                s->pressed = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case kMsgFinderCommand:
            HandleFinderCommand(s, static_cast<int>(wParam));
            return 0;

        case kMsgFinderRelayout:
            if (!g_unloading) {
                Relayout(s);
                UpdateRegion(s);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case kMsgFinderSearch: {
            auto* query = reinterpret_cast<std::wstring*>(lParam);
            if (query) {
                if (!g_unloading)
                    RunFinderSearch(s, *query);
                delete query;
            }
            return 0;
        }

        case kMsgSpringLoad:
            if (!g_unloading && wParam < s->favorites.size() &&
                s->favorites[wParam].pidl) {
                Navigate(s, s->favorites[wParam].pidl, false);
            }
            return 0;

        case kMsgFinderGoTo: {
            auto* path = reinterpret_cast<std::wstring*>(lParam);
            if (path) {
                if (!g_unloading)
                    GoToTypedPath(s, std::move(*path));
                delete path;
            }
            return 0;
        }

        case kMsgSettingsChanged:
            if (!g_unloading) {
                if (!g_quickLookEnabled)
                    QuickLook::CloseFor(s->hWnd);
                s->hover = -1;
                // The Finder toolbar's width, then everything drawn.
                Relayout(s);
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case kMsgFinderNameMoved:
            if (!g_unloading) {
                SetTitlePassthrough(
                    s, s->singleTabHidden ? FinderNameRect(s) : RECT{});
                SetTitleCaption(s, TitleCaptionRect(s));
                UpdateRegion(s);
            }
            return 0;

        case kMsgTitleMouse:
            HandleTitleMouse(s, (UINT)wParam,
                             {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)});
            return 0;

        case WM_MOUSEMOVE: {
            if (IgnoreTitleInput(s, lParam))
                return 0;
            if (s->favDragging) {
                UpdateFavoriteDrop(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                       PxToDip(s, GET_Y_LPARAM(lParam))});
                InvalidateSidebar(s);
                return 0;
            }
            // Forwarded input arrives while the mouse is over the island, where
            // tracking would report a leave at once.
            if (!s->trackingMouse && !t_forwardingInput) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hWnd, 0};
                s->trackingMouse = TrackMouseEvent(&track);
            }
            SetHover(s, HitTest(s, lParam));
            // Dragging the Finder status bar's icon size slider.
            if ((wParam & MK_LBUTTON) && s->pressed >= 0 &&
                s->pressed < (int)s->hits.size() &&
                s->hits[s->pressed].kind == kHitIconSlider) {
                ApplyIconSlider(s, PxToDip(s, GET_X_LPARAM(lParam)));
                return 0;
            }
            if ((wParam & MK_LBUTTON) && s->pressed >= 0 &&
                s->pressed < (int)s->hits.size() &&
                s->hits[s->pressed].kind == kHitFavorite) {
                int dx = std::abs(GET_X_LPARAM(lParam) - s->pressPoint.x);
                int dy = std::abs(GET_Y_LPARAM(lParam) - s->pressPoint.y);
                int index = s->hits[s->pressed].index;
                if ((dx > GetSystemMetrics(SM_CXDRAG) ||
                     dy > GetSystemMetrics(SM_CYDRAG)) &&
                    index >= 0 && index < (int)s->favorites.size() &&
                    s->favorites.size() > 1) {
                    D2D1_RECT_F tile = s->hits[s->pressed].rect;
                    s->favGrabOffset = {PxToDip(s, s->pressPoint.x) - tile.left,
                                        PxToDip(s, s->pressPoint.y) - tile.top};
                    s->favDragSize = {tile.right - tile.left,
                                      tile.bottom - tile.top};
                    s->favDragging = true;
                    s->favDragIndex = index;
                    s->pressed = -1;
                    s->hover = -1;
                    UpdateTooltipRect(s);
                    if (GetCapture() != hWnd)
                        SetCapture(hWnd);
                    UpdateFavoriteDrop(s, {PxToDip(s, GET_X_LPARAM(lParam)),
                                           PxToDip(s, GET_Y_LPARAM(lParam))});
                    InvalidateSidebar(s);
                    return 0;
                }
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            s->trackingMouse = false;
            SetHover(s, -1);
            return 0;

        case WM_LBUTTONDOWN:
        case WM_LBUTTONDBLCLK: {
            if (IgnoreTitleInput(s, lParam))
                return 0;
            int hit = HitTest(s, lParam);
            // A second click on the folder's name zooms the window, like a
            // double-click on the Finder's title.
            if (hit >= 0 && s->hits[hit].kind == kHitFinderTitle &&
                s->titleClickTime) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hWnd, &pt);
                bool nearby =
                    std::abs(pt.x - s->titleClickPoint.x) <=
                        GetSystemMetrics(SM_CXDOUBLECLK) &&
                    std::abs(pt.y - s->titleClickPoint.y) <=
                        GetSystemMetrics(SM_CYDOUBLECLK);
                if (nearby && GetTickCount64() - s->titleClickTime <=
                                GetDoubleClickTime()) {
                    KillTimer(hWnd, kTimerTitleClick);
                    s->titleClickTime = 0;
                    s->pressed = -1;
                    PostMessageW(s->hWnd, WM_SYSCOMMAND,
                                 IsZoomed(s->hWnd) ? SC_RESTORE : SC_MAXIMIZE,
                                 0);
                    return 0;
                }
            }
            s->pressed = hit;
            s->pressPoint = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            // Not with input read from the system over the folder's name
            // (HandleTitleMouse), which follows the press by itself.
            if (hit >= 0 && !t_rawTitleInput)
                SetCapture(hWnd);
            if (hit >= 0 && s->hits[hit].kind == kHitIconSlider)
                ApplyIconSlider(s, PxToDip(s, GET_X_LPARAM(lParam)));
            InvalidateHit(s, hit);
            return 0;
        }

        case WM_LBUTTONUP: {
            if (IgnoreTitleInput(s, lParam))
                return 0;
            if (s->favDragging) {
                s->favDragging = false;
                int from = s->favDragIndex;
                int anchor = s->favDropAnchor;
                bool after = s->favDropAfter;
                s->favDragIndex = -1;
                s->favDropAnchor = -1;
                if (GetCapture() == hWnd)
                    ReleaseCapture();
                if (anchor >= 0)
                    MoveFavorite(s, from, anchor, after);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            }
            int hit = HitTest(s, lParam);
            int pressed = s->pressed;
            s->pressed = -1;
            if (GetCapture() == hWnd)
                ReleaseCapture();
            if (hit >= 0 && hit == pressed) {
                Hit target = s->hits[hit];
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hWnd, &pt);
                Activate(s, target, false, pt);
            }
            if (IsWindow(hWnd))
                InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_CAPTURECHANGED:
            // Its pressed look goes too (the capture can be taken away
            // without a button up, by a menu or a window move).
            InvalidateHit(s, s->pressed);
            s->pressed = -1;
            if (s->favDragging) {
                s->favDragging = false;
                s->favDragIndex = -1;
                s->favDropAnchor = -1;
                InvalidateRect(hWnd, nullptr, FALSE);
            }
            return 0;

        case WM_MBUTTONUP: {
            int hit = HitTest(s, lParam);
            // The middle button closes a tab of the Finder tab bar.
            if (hit >= 0 && (s->hits[hit].kind == kHitFinderTab ||
                             s->hits[hit].kind == kHitFinderTabClose)) {
                SelectFinderTab(s, s->hits[hit].index);
                PostMessageW(hWnd, kMsgFinderCommand, kCmdFinderCloseTab, 0);
                return 0;
            }
            if (hit >= 0) {
                Hit target = s->hits[hit];
                if (target.kind == kHitFavorite || target.kind == kHitDrive ||
                    target.kind == kHitPathSegment || target.kind == kHitTag) {
                    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                    ClientToScreen(hWnd, &pt);
                    Activate(s, target, true, pt);
                }
            }
            return 0;
        }

        case WM_RBUTTONUP: {
            if (IgnoreTitleInput(s, lParam))
                return 0;
            int hit = HitTest(s, lParam);
            // A tab of the Finder tab bar: its menu.
            if (hit >= 0 && (s->hits[hit].kind == kHitFinderTab ||
                             s->hits[hit].kind == kHitFinderTabClose ||
                             s->hits[hit].kind == kHitFinderTabNew)) {
                POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
                ClientToScreen(hWnd, &pt);
                int index = s->hits[hit].kind == kHitFinderTabNew
                                ? -1
                                : s->hits[hit].index;
                ShowFinderTabMenu(s, index, pt);
                return 0;
            }
            if (hit < 0)
                return 0;
            Hit target = s->hits[hit];
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ClientToScreen(hWnd, &pt);
            // The folder's name or icon: its path menu, as in the Finder.
            if (target.kind == kHitFinderTitle ||
                target.kind == kHitFinderProxy) {
                PostMessageW(hWnd, kMsgFinderCommand, kCmdFinderPathMenu, 0);
                return 0;
            }
            if (target.kind == kHitFavorite &&
                target.index < (int)s->favorites.size()) {
                ShowShellContextMenu(s, s->favorites[target.index].pidl, pt,
                                     s->favorites[target.index].parsing);
            } else if (target.kind == kHitDrive &&
                       target.index < (int)s->drives.size()) {
                ShowShellContextMenu(s, s->drives[target.index].pidl, pt);
            } else if (target.kind == kHitPathSegment &&
                       target.index < (int)s->pathSegments.size()) {
                // A copy: the menu's commands can change the folder.
                std::vector<BYTE> pidl = s->pathSegments[target.index].pidl;
                ShowShellContextMenu(
                    s, reinterpret_cast<PCIDLIST_ABSOLUTE>(pidl.data()), pt);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hWnd, &pt);
            float delta = GET_WHEEL_DELTA_WPARAM(wParam) / 120.0f * 48.0f;
            if (s->maxScroll > 0 && pt.x < s->asideW) {
                float scroll =
                    std::clamp(s->scrollY - delta, 0.0f, s->maxScroll);
                if (scroll != s->scrollY) {
                    s->scrollY = scroll;
                    InvalidateSidebar(s);
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

////////////////////////////////////////////////////////////////////////////////
// Dark panel style

// The opacity of black under the panel, for the Dark panel style.
BYTE PanelDarkAlpha() {
    if (!g_darkMode)
        return 0;
    if (g_settings.panelTranslucent)
        return 0;
    return static_cast<BYTE>(MulDiv(g_settings.panelDarkness, 255, 100));
}

// The color of the file list's background as shown in the panel: File
// Explorer's own (no theme tint).
COLORREF GlassPanelColor(COLORREF key) {
    return key;
}


// Whether a window is a file list (or another DirectUI part of a File
// Explorer tab) of a window with the glass panel.
bool IsGlassPanelWindow(HWND hWnd) {
    if (!hWnd || (!IsWindowClass(hWnd, L"DirectUIHWND") &&
                  !IsWindowClass(hWnd, L"ScrollBar"))) {
        return false;
    }
    WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
    return s && s->translucent;
}

// The file list and the rest of a tab are drawn with GDI into a buffer and
// copied to the window, all with an alpha of zero, which glass adds to the
// backdrop. For the Dark style, the copy goes through a 32-bit buffer of the
// mod (File Explorer's is a device bitmap without accessible bits), where
// those pixels get an alpha, so the backdrop is darkened under them; their
// colors keep being added.
struct GlassBuffer {
    DWORD threadId;
    HDC dc;
    HBITMAP bitmap;
    HGDIOBJ oldBitmap;
    DWORD* bits;
    int width;
    int height;
    // The biggest copy since windowStart: every 30 s, a buffer much bigger
    // than that is made smaller again (it only grew before: a window
    // maximized once on a 4K monitor kept 30 MB or more for good).
    int recentWidth = 0;
    int recentHeight = 0;
    ULONGLONG windowStart = 0;
};
// Held by pointer, so a buffer stays put while another thread adds its own.
std::mutex g_glassBuffersMutex;
std::vector<std::unique_ptr<GlassBuffer>> g_glassBuffers;

using BitBlt_t = decltype(&BitBlt);
BitBlt_t BitBlt_Original;

GlassBuffer* GetGlassBuffer(int width, int height) {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(g_glassBuffersMutex);
    GlassBuffer* buffer = nullptr;
    for (auto& candidate : g_glassBuffers) {
        if (candidate->threadId == threadId) {
            buffer = candidate.get();
            break;
        }
    }
    bool shrink = false;
    if (buffer) {
        ULONGLONG now = GetTickCount64();
        buffer->recentWidth = std::max(buffer->recentWidth, width);
        buffer->recentHeight = std::max(buffer->recentHeight, height);
        if (now - buffer->windowStart >= 30000) {
            ULONGLONG needed = (ULONGLONG)(buffer->recentWidth + 256) *
                               (buffer->recentHeight + 256);
            shrink = (ULONGLONG)buffer->width * buffer->height > 4 * needed;
            if (shrink) {
                width = buffer->recentWidth;
                height = buffer->recentHeight;
            }
            buffer->windowStart = now;
            buffer->recentWidth = 0;
            buffer->recentHeight = 0;
        }
        if (!shrink && buffer->width >= width && buffer->height >= height)
            return buffer;
    }

    // Grown with some room, so that resizing doesn't reallocate each time.
    int newWidth = shrink ? width + 256
                          : std::max(width + 256, buffer ? buffer->width : 0);
    int newHeight = shrink
                        ? height + 256
                        : std::max(height + 256, buffer ? buffer->height : 0);
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = newWidth;
    bmi.bmiHeader.biHeight = -newHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        return nullptr;
    }
    if (!buffer) {
        HDC dc = CreateCompatibleDC(nullptr);
        if (!dc) {
            DeleteObject(bitmap);
            return nullptr;
        }
        g_glassBuffers.push_back(std::make_unique<GlassBuffer>(GlassBuffer{
            threadId, dc, bitmap, SelectObject(dc, bitmap),
            static_cast<DWORD*>(bits), newWidth, newHeight}));
        return g_glassBuffers.back().get();
    }
    SelectObject(buffer->dc, bitmap);
    DeleteObject(buffer->bitmap);
    buffer->bitmap = bitmap;
    buffer->bits = static_cast<DWORD*>(bits);
    buffer->width = newWidth;
    buffer->height = newHeight;
    return buffer;
}

bool FillGlassRect(HDC hdc, RECT rect, COLORREF color, BYTE alpha) {
    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;
    if (width <= 0 || height <= 0)
        return true;
    if (width > 8192 || height > 8192)
        return false;
    GlassBuffer* buffer = GetGlassBuffer(width, height);
    if (!buffer)
        return false;
    DWORD pixel = (static_cast<DWORD>(alpha) << 24) |
                  (GetRValue(color) << 16) | (GetGValue(color) << 8) |
                  GetBValue(color);
    for (int row = 0; row < height; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        std::fill_n(line, width, pixel);
    }
    return BitBlt_Original(hdc, rect.left, rect.top, width, height,
                           buffer->dc, 0, 0, SRCCOPY);
}

bool DrawGlassThumb(HDC hdc,
                    RECT rect,
                    const RECT* clip,
                    bool vertical,
                    int stateId,
                    COLORREF background,
                    BYTE backgroundAlpha) {
    if (stateId == SCRBS_DISABLED)
        stateId = SCRBS_NORMAL;
    RECT painted = rect;
    if (clip && !IntersectRect(&painted, &painted, clip))
        return true;

    // To device coordinates, where the buffer is copied.
    POINT corners[4] = {{rect.left, rect.top},
                        {rect.right, rect.bottom},
                        {painted.left, painted.top},
                        {painted.right, painted.bottom}};
    LPtoDP(hdc, corners, 4);
    RECT full{corners[0].x, corners[0].y, corners[1].x, corners[1].y};
    RECT area{corners[2].x, corners[2].y, corners[3].x, corners[3].y};
    int width = area.right - area.left;
    int height = area.bottom - area.top;
    if (width <= 0 || height <= 0)
        return true;
    if (width > 8192 || height > 8192)
        return false;

    bool wide = stateId != SCRBS_NORMAL;
    float thickness = static_cast<float>(MulDiv(wide ? 6 : 2, t_dpi, 96));
    COLORREF color = stateId == SCRBS_PRESSED ? RGB(0xC8, 0xC8, 0xC8)
                     : wide                   ? RGB(0xA8, 0xA8, 0xA8)
                                              : RGB(0x8C, 0x8C, 0x8C);
    float radius = thickness / 2;
    float pad = static_cast<float>(MulDiv(2, t_dpi, 96));
    // The line's axis, as a segment whose ends are the caps' centers.
    float ax, ay, bx, by;
    if (vertical) {
        ax = bx = (full.left + full.right) / 2.0f;
        ay = full.top + pad + radius;
        by = std::max(ay, full.bottom - pad - radius);
    } else {
        ay = by = (full.top + full.bottom) / 2.0f;
        ax = full.left + pad + radius;
        bx = std::max(ax, full.right - pad - radius);
    }

    GlassBuffer* buffer = GetGlassBuffer(width, height);
    if (!buffer)
        return false;
    // As FillGlassRect stores it: glass adds the color to the backdrop dimmed
    // by the alpha, so the color isn't scaled by the alpha.
    float bgA = backgroundAlpha / 255.0f;
    float bgR = GetRValue(background), bgG = GetGValue(background),
          bgB = GetBValue(background);
    for (int row = 0; row < height; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        float py = area.top + row + 0.5f;
        for (int column = 0; column < width; column++) {
            float px = area.left + column + 0.5f;
            float cx = std::clamp(px, std::min(ax, bx), std::max(ax, bx));
            float cy = std::clamp(py, std::min(ay, by), std::max(ay, by));
            float d = std::hypot(px - cx, py - cy);
            float t = std::clamp(radius + 0.5f - d, 0.0f, 1.0f);
            auto mix = [t](float bg, float fg) {
                return static_cast<DWORD>(bg * (1 - t) + fg * t + 0.5f);
            };
            line[column] = (mix(bgA * 255, 255) << 24) |
                           (mix(bgR, GetRValue(color)) << 16) |
                           (mix(bgG, GetGValue(color)) << 8) |
                           mix(bgB, GetBValue(color));
        }
    }
    int saved = SaveDC(hdc);
    SetViewportOrgEx(hdc, 0, 0, nullptr);
    SetWindowOrgEx(hdc, 0, 0, nullptr);
    BOOL done = BitBlt_Original(hdc, area.left, area.top, width, height,
                                buffer->dc, 0, 0, SRCCOPY);
    RestoreDC(hdc, saved);
    return done;
}

void DeleteGlassBuffer(GlassBuffer const& buffer) {
    SelectObject(buffer.dc, buffer.oldBitmap);
    DeleteObject(buffer.bitmap);
    DeleteDC(buffer.dc);
}

// Called on a window thread when its last window detaches: only that thread
// draws through its buffer.
void FreeThreadGlassBuffer() {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> lock(g_glassBuffersMutex);
    for (auto it = g_glassBuffers.begin(); it != g_glassBuffers.end(); ++it) {
        if ((*it)->threadId == threadId) {
            DeleteGlassBuffer(**it);
            g_glassBuffers.erase(it);
            return;
        }
    }
}

void FreeGlassBuffers() {
    std::lock_guard<std::mutex> lock(g_glassBuffersMutex);
    for (auto& buffer : g_glassBuffers)
        DeleteGlassBuffer(*buffer);
    g_glassBuffers.clear();
}

// Returns false if the copy wasn't made.
bool DarkenedBlit(HDC hdc,
                  int x,
                  int y,
                  int cx,
                  int cy,
                  HDC hdcSrc,
                  int x1,
                  int y1,
                  BYTE alpha) {
    if (cx <= 0 || cy <= 0 || cx > 8192 || cy > 8192)
        return false;
    GlassBuffer* buffer = GetGlassBuffer(cx, cy);
    if (!buffer)
        return false;
    if (!BitBlt_Original(buffer->dc, 0, 0, cx, cy, hdcSrc, x1, y1, SRCCOPY))
        return false;
    GdiFlush();
    DWORD alphaBits = static_cast<DWORD>(alpha) << 24;
    // Translucent pixels, like the rounded hover and selection (AlphaBlend
    // over the list's background), are drawn over the darkened panel, not
    // over the bare backdrop, which would show the wallpaper's hue through
    // them: their alpha a becomes 255 - (255 - a) * (255 - alpha) / 255.
    // Integer math, from a table built once per copy, rather than floating
    // point for every pixel.
    BYTE translucent[256];
    for (int a = 0; a < 256; a++) {
        translucent[a] = static_cast<BYTE>(
            255 - ((255 - a) * (255 - alpha) + 127) / 255);
    }
    for (int row = 0; row < cy; row++) {
        DWORD* line = buffer->bits + static_cast<size_t>(row) * buffer->width;
        for (int column = 0; column < cx; column++) {
            DWORD pixel = line[column];
            DWORD pixelAlpha = pixel >> 24;
            // Opaque pixels, and ones already made like the panel
            // (FillGlassRect), are kept.
            if (pixelAlpha == 255 || pixelAlpha == alpha)
                continue;
            if (pixelAlpha) {
                line[column] = (static_cast<DWORD>(translucent[pixelAlpha])
                                << 24) |
                               (pixel & 0x00FFFFFF);
                continue;
            }
            line[column] = pixel | alphaBits;
        }
    }
    return BitBlt_Original(hdc, x, y, cx, cy, buffer->dc, 0, 0, SRCCOPY);
}

BOOL WINAPI BitBlt_Hook(HDC hdc,
                        int x,
                        int y,
                        int cx,
                        int cy,
                        HDC hdcSrc,
                        int x1,
                        int y1,
                        DWORD rop) {
    // In light mode (no dark panel) every copy goes straight through.
    BYTE alpha;
    if (t_attachedWindows > 0 && !g_unloading && hdcSrc && rop == SRCCOPY &&
        (alpha = PanelDarkAlpha()) != 0) {
        HWND hWnd = WindowFromDC(hdc);
        if (hWnd && IsGlassPanelWindow(hWnd) &&
            DarkenedBlit(hdc, x, y, cx, cy, hdcSrc, x1, y1, alpha)) {
            return TRUE;
        }
    }
    return BitBlt_Original(hdc, x, y, cx, cy, hdcSrc, x1, y1, rop);
}

bool IsTabPartWindow(HWND hWnd) {
    for (PCWSTR className : {L"SHELLDLL_DefView", L"DirectUIHWND",
                             L"DUIViewWndClassName", L"ShellTabWindowClass",
                             L"CtrlNotifySink"}) {
        if (IsWindowClass(hWnd, className))
            return true;
    }
    return false;
}

// A color File Explorer fills its dark background with (its window color
// and near shades): dark and without a hue.
bool IsBackgroundLike(COLORREF color) {
    int r = GetRValue(color), g = GetGValue(color), b = GetBValue(color);
    int high = std::max({r, g, b});
    int low = std::min({r, g, b});
    return high - low <= 12 && high <= 0x40;
}

COLORREF GetBrushColor(HBRUSH brush, bool* ok) {
    *ok = false;
    UINT_PTR value = reinterpret_cast<UINT_PTR>(brush);
    if (value > 0 && value <= COLOR_MENUBAR + 1) {
        *ok = true;
        return GetSysColor(static_cast<int>(value - 1));
    }
    LOGBRUSH logBrush{};
    if (GetObjectW(brush, sizeof(logBrush), &logBrush) == sizeof(logBrush) &&
        logBrush.lbStyle == BS_SOLID) {
        *ok = true;
        return logBrush.lbColor;
    }
    return 0;
}

using FillRect_t = decltype(&FillRect);
FillRect_t FillRect_Original;
int WINAPI FillRect_Hook(HDC hdc, const RECT* rect, HBRUSH brush) {
    if (t_attachedWindows > 0 && !g_unloading && hdc && rect && brush) {
        BYTE alpha = PanelDarkAlpha();
        HWND hWnd = alpha ? WindowFromDC(hdc) : nullptr;
        if (hWnd && IsTabPartWindow(hWnd)) {
            WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
            bool ok;
            COLORREF requested = GetBrushColor(brush, &ok);
            // Erased like the file list's background, which the rest of the
            // panel matches. Only what is filled with a background color: a
            // colored mark or swatch drawn with FillRect keeps its color.
            COLORREF color = GlassPanelColor(g_viewKey);
            if (s && s->translucent && ok && IsBackgroundLike(requested)) {
                RECT r = *rect;
                POINT corners[2] = {{r.left, r.top}, {r.right, r.bottom}};
                LPtoDP(hdc, corners, 2);
                int saved = SaveDC(hdc);
                SetViewportOrgEx(hdc, 0, 0, nullptr);
                SetWindowOrgEx(hdc, 0, 0, nullptr);
                bool done = FillGlassRect(
                    hdc, {corners[0].x, corners[0].y, corners[1].x,
                          corners[1].y},
                    color, alpha);
                RestoreDC(hdc, saved);
                if (done)
                    return 1;
            }
        }
    }
    return FillRect_Original(hdc, rect, brush);
}

////////////////////////////////////////////////////////////////////////////////
// WindowFromPoint

// Over the file list's part of the sidebar window (where it draws the
// panel), the window under the mouse is the sidebar window. The file list
// checks which window is under the mouse for hot tracking, and OLE looks
// up drop targets the same way, so they're given the file list's window.
using WindowFromPoint_t = decltype(&WindowFromPoint);
WindowFromPoint_t WindowFromPoint_Original;

HWND WindowFromPointReal(POINT pt) {
    return WindowFromPoint_Original ? WindowFromPoint_Original(pt)
                                    : WindowFromPoint(pt);
}
HWND WINAPI WindowFromPoint_Hook(POINT point) {
    HWND hWnd = WindowFromPoint_Original(point);
    // Hot path (hot tracking, drag and drop): only the sidebar window's own
    // class is looked at further.
    if (!hWnd || g_unloading || t_attachedWindows <= 0 ||
        GetClassLongPtrW(hWnd, GCW_ATOM) != g_overlayAtom)
        return hWnd;
    WindowState* s = FindWindowState(GetAncestor(hWnd, GA_ROOT));
    if (!s || !s->translucent || hWnd != s->overlay) {
        return hWnd;
    }
    POINT client = point;
    ScreenToClient(s->hWnd, &client);
    RECT content{s->asideW, s->tabTop, s->panelRight, s->contentBottom};
    if (!PtInRect(&content, client))
        return hWnd;
    HWND target = FindViewTarget(s, point);
    return target ? target : hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Window creation

// The rename box of the file list: an Edit in a CtrlNotifySink over the
// DirectUIHWND. It gets the theme's colors (background, text, and the accent
// for its border and the selected text), rounded corners (a window region),
// and is painted through a 32-bit buffer made opaque, since GDI pixels on the
// glass panel have an alpha of zero and would be added to the backdrop.
namespace RenameBox {

// Set while a rename box handles a message: GetSysColor_Hook then gives the
// theme's selection colors.
thread_local int t_depth;

std::mutex g_mutex;
std::set<HWND> g_edits;
// The rename boxes' parents (a CtrlNotifySink or the file list), subclassed
// too, and tracked on their own: a parent can outlive its edit.
std::set<HWND> g_parents;
// The window each rename box's rounded region was given to (ApplyRegion),
// and the size and radius it was made for.
struct RegionState {
    HWND target;
    int width, height, radius;
};
std::map<HWND, RegionState> g_regions;
HBRUSH g_brush;
COLORREF g_brushColor = CLR_INVALID;

COLORREF Accent() {
    return SelectionColor();
}

// The panel's color with a touch of the accent, a bit lighter in dark mode.
COLORREF Background() {
    if (!g_darkMode)
        return MixColor(RGB(0xFF, 0xFF, 0xFF), Accent(), 0.05f);
    return MixColor(MixColor(PanelColor(), RGB(0xFF, 0xFF, 0xFF), 0.06f),
                    Accent(), 0.14f);
}

COLORREF TextColor() {
    return g_darkMode ? RGB(0xFF, 0xFF, 0xFF) : RGB(0x1A, 0x1A, 0x1A);
}

COLORREF BorderColor() {
    return Accent();
}

double Luminance(COLORREF color) {
    auto channel = [](BYTE value) {
        double c = value / 255.0;
        return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    return 0.2126 * channel(GetRValue(color)) +
           0.7152 * channel(GetGValue(color)) +
           0.0722 * channel(GetBValue(color));
}

// The selected text's background: the accent, darkened as needed for white
// text to have a contrast of at least 4.5:1 (many theme accents, like Arke
// Orange, are too light for it). The selected text is always white: the edit
// doesn't reliably take its color from GetSysColor.
COLORREF SelectionBackground() {
    // Asked at each paint of the rename box (GetSysColor): worked out again
    // only when the accent changes.
    static std::atomic<COLORREF> cachedAccent{CLR_INVALID};
    static std::atomic<COLORREF> cachedResult{RGB(0, 0, 0)};
    COLORREF accent = Accent();
    if (cachedAccent == accent)
        return cachedResult;
    COLORREF result = RGB(0, 0, 0);
    for (int step = 0; step <= 20; step++) {
        COLORREF color = MixColor(accent, RGB(0, 0, 0), step * 0.05f);
        if (1.05 / (Luminance(color) + 0.05) >= 4.5) {
            result = color;
            break;
        }
    }
    cachedResult = result;
    cachedAccent = accent;
    return result;
}

COLORREF AccentText() {
    return RGB(0xFF, 0xFF, 0xFF);
}

HBRUSH BackgroundBrush() {
    COLORREF color = Background();
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_brush || g_brushColor != color) {
        if (g_brush)
            DeleteObject(g_brush);
        g_brush = CreateSolidBrush(color);
        g_brushColor = color;
    }
    return g_brush;
}

bool IsRenameBox(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_edits.count(hWnd) != 0;
}

// The box DirectUI draws around the edit window (the Edit element's border
// and background), drawn instead as a rounded box in the theme's colors.
void PaintFrame(HDC hdc, RECT const& bounds) {
    int width = bounds.right - bounds.left;
    int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0 || width > 4096 || height > 1024)
        return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC memDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap =
        memDc ? CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr,
                                 0)
              : nullptr;
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        if (memDc)
            DeleteDC(memDc);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);

    COLORREF fill = Background();
    COLORREF line = BorderColor();
    float radius = static_cast<float>(MulDiv(4, t_dpi, 96));
    float border = 1.0f;
    float w = static_cast<float>(width);
    float h = static_cast<float>(height);
    auto* pixels = static_cast<DWORD*>(bits);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            float px = x + 0.5f;
            float py = y + 0.5f;
            float inside;
            if (radius > 0 && (px < radius || px > w - radius) &&
                (py < radius || py > h - radius)) {
                float cx = std::clamp(px, radius, w - radius);
                float cy = std::clamp(py, radius, h - radius);
                inside = radius - std::hypot(px - cx, py - cy);
            } else {
                inside = std::min(std::min(px, w - px), std::min(py, h - py));
            }
            float coverage = std::clamp(inside + 0.5f, 0.0f, 1.0f);
            float t = std::clamp(border - inside + 0.5f, 0.0f, 1.0f);
            COLORREF color = MixColor(fill, line, t);
            auto premul = [coverage](BYTE c) {
                return static_cast<DWORD>(std::lround(c * coverage));
            };
            pixels[y * width + x] =
                (static_cast<DWORD>(std::lround(coverage * 255)) << 24) |
                (premul(GetRValue(color)) << 16) |
                (premul(GetGValue(color)) << 8) | premul(GetBValue(color));
        }
    }

    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    AlphaBlend(hdc, bounds.left, bounds.top, width, height, memDc, 0, 0, width,
               height, blend);

    SelectObject(memDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDc);
}

// The rounded box DirectUI draws around the rename box (PaintFrame) was
// covered at its corners: the edit sits in a CtrlNotifySink as big as the
// inside of that box, both square and opaque. The sink, which also clips the
// edit, is cut to the box's inner rounded shape (inside its 1-pixel border).
void ApplyRegion(HWND hWnd) {
    HWND parent = GetParent(hWnd);
    HWND target = parent && IsWindowClass(parent, L"CtrlNotifySink") ? parent
                                                                     : hWnd;
    RECT rect{};
    if (!GetWindowRect(target, &rect) || IsRectEmpty(&rect))
        return;
    UINT dpi = GetDpiForWindow(hWnd);
    RegionState state{target, rect.right - rect.left, rect.bottom - rect.top,
                      std::max(MulDiv(4, dpi ? dpi : 96, 96) - 1, 1)};
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_regions.find(hWnd);
        if (it != g_regions.end() && it->second.target == state.target &&
            it->second.width == state.width &&
            it->second.height == state.height &&
            it->second.radius == state.radius) {
            return;
        }
        g_regions[hWnd] = state;
    }
    HRGN region =
        CreateRoundRectRgn(0, 0, state.width + 1, state.height + 1,
                           state.radius * 2, state.radius * 2);
    if (region && !SetWindowRgn(target, region, TRUE))
        DeleteObject(region);
}

// The region given for a rename box is taken off again (the sink may be
// used again for something else).
void RemoveRegion(HWND hWnd) {
    HWND target = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        auto it = g_regions.find(hWnd);
        if (it == g_regions.end())
            return;
        target = it->second.target;
        g_regions.erase(it);
    }
    if (target && IsWindow(target))
        SetWindowRgn(target, nullptr, TRUE);
}

// Paints the edit window through an opaque buffer: GDI pixels on the glass
// panel have an alpha of zero and would be added to the backdrop.
void Render(HWND hWnd) {
    ApplyRegion(hWnd);
    RECT client{};
    GetClientRect(hWnd, &client);
    int width = client.right;
    int height = client.bottom;
    if (width <= 0 || height <= 0 || width > 8192 || height > 8192)
        return;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HDC memDc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap =
        memDc ? CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr,
                                 0)
              : nullptr;
    if (!bitmap || !bits) {
        if (bitmap)
            DeleteObject(bitmap);
        if (memDc)
            DeleteDC(memDc);
        return;
    }
    HGDIOBJ oldBitmap = SelectObject(memDc, bitmap);

    HBRUSH brush = CreateSolidBrush(Background());
    FillRect_Original(memDc, &client, brush);
    DeleteObject(brush);
    DefSubclassProc(hWnd, WM_PRINTCLIENT, reinterpret_cast<WPARAM>(memDc),
                    PRF_CLIENT);
    GdiFlush();

    auto* pixels = static_cast<DWORD*>(bits);
    for (int i = 0; i < width * height; i++)
        pixels[i] |= 0xFF000000;

    HideCaret(hWnd);
    if (HDC hdc = GetDC(hWnd)) {
        BitBlt_Original(hdc, 0, 0, width, height, memDc, 0, 0, SRCCOPY);
        ReleaseDC(hWnd, hdc);
    }
    ShowCaret(hWnd);

    SelectObject(memDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDc);
}

// Messages after which the edit may have drawn by itself (typing, selecting
// with the mouse or keyboard): it's painted again through the buffer, once
// the message is done.
bool MayHaveDrawn(HWND hWnd, UINT uMsg) {
    switch (uMsg) {
        case WM_CHAR:
        case WM_KEYDOWN:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_LBUTTONDBLCLK:
        case WM_SETFOCUS:
        case WM_SETTEXT:
        case WM_PASTE:
        case WM_CUT:
        case WM_CLEAR:
        case WM_UNDO:
        case WM_IME_COMPOSITION:
        case WM_IME_ENDCOMPOSITION:
        case EM_SETSEL:
        case EM_REPLACESEL:
        case EM_UNDO:
            return true;
        case WM_MOUSEMOVE:
        case WM_TIMER:
            return GetCapture() == hWnd;
    }
    return false;
}

LRESULT CALLBACK ParentSubclassProc(HWND hWnd,
                                    UINT uMsg,
                                    WPARAM wParam,
                                    LPARAM lParam,
                                    UINT_PTR uIdSubclass,
                                    DWORD_PTR dwRefData) {
    if (uMsg == WM_CTLCOLOREDIT && !g_unloading &&
        IsRenameBox(reinterpret_cast<HWND>(lParam))) {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        SetTextColor(hdc, TextColor());
        SetBkColor(hdc, Background());
        return reinterpret_cast<LRESULT>(BackgroundBrush());
    }
    if (uMsg == WM_NCDESTROY) {
        RemoveWindowSubclass(hWnd, ParentSubclassProc, uIdSubclass);
        std::lock_guard<std::mutex> lock(g_mutex);
        g_parents.erase(hWnd);
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

void Forget(HWND hWnd) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_edits.erase(hWnd);
}

// On the parent's thread: its subclass goes when no rename box is left
// under it.
void ReleaseParent(HWND parent) {
    if (!parent || !IsWindow(parent))
        return;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (!g_parents.count(parent))
            return;
        for (HWND edit : g_edits) {
            if (IsWindow(edit) && GetParent(edit) == parent)
                return;
        }
        g_parents.erase(parent);
    }
    RemoveWindowSubclass(parent, ParentSubclassProc, 0);
}

LRESULT CALLBACK EditSubclassProc(HWND hWnd,
                                  UINT uMsg,
                                  WPARAM wParam,
                                  LPARAM lParam,
                                  UINT_PTR uIdSubclass,
                                  DWORD_PTR dwRefData) {
    if (uMsg == WM_NCDESTROY || g_unloading) {
        RemoveRegion(hWnd);
        Forget(hWnd);
        RemoveWindowSubclass(hWnd, EditSubclassProc, uIdSubclass);
        // The parent (the sink or the file list) only needed its subclass
        // for this rename: it goes too, unless another rename box is under
        // it. Left there, it would sit on the stack of every menu, drag and
        // dialog of the file list, and an unload meanwhile would return
        // into the freed module.
        if (uMsg == WM_NCDESTROY)
            ReleaseParent(reinterpret_cast<HWND>(dwRefData));
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    t_depth++;
    LRESULT result;
    if (uMsg == WM_PAINT) {
        PAINTSTRUCT ps;
        if (BeginPaint(hWnd, &ps))
            EndPaint(hWnd, &ps);
        Render(hWnd);
        result = 0;
    } else {
        result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        if (MayHaveDrawn(hWnd, uMsg) && IsWindow(hWnd))
            InvalidateRect(hWnd, nullptr, FALSE);
    }
    t_depth--;
    return result;
}

void TryAttach(HWND hWnd, HWND parent) {
    // Every window made in the process comes here: the cheap test first.
    if (t_attachedWindows <= 0 || !IsWindowClass(hWnd, L"Edit"))
        return;
    // The sink isn't always under the file list yet when the edit is made,
    // so its own parent isn't checked; only threads with a handled File
    // Explorer window get here.
    if (t_attachedWindows <= 0 ||
        (!IsWindowClass(parent, L"CtrlNotifySink") &&
         !IsWindowClass(parent, L"DirectUIHWND"))) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_edits.insert(hWnd);
    }
    if (SetWindowSubclass(parent, ParentSubclassProc, 0, 0)) {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_parents.insert(parent);
    }
    // The parent goes with the edit (ReleaseParent).
    if (!SetWindowSubclass(hWnd, EditSubclassProc, 0,
                           reinterpret_cast<DWORD_PTR>(parent))) {
        Forget(hWnd);
        ReleaseParent(parent);
    }
}

// Rename boxes still open when the mod unloads: plain again. Every parent
// that was subclassed loses the subclass, whether or not its edit is still
// there.
void Uninitialize() {
    std::vector<HWND> edits, parents;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        edits.assign(g_edits.begin(), g_edits.end());
        parents.assign(g_parents.begin(), g_parents.end());
    }
    for (HWND hWnd : edits) {
        RunFromWindowThread(
            hWnd,
            [](PVOID param) {
                HWND hWnd = static_cast<HWND>(param);
                RemoveWindowSubclass(hWnd, EditSubclassProc, 0);
                RemoveRegion(hWnd);
                Forget(hWnd);
                InvalidateRect(hWnd, nullptr, TRUE);
            },
            hWnd);
    }
    for (HWND parent : parents) {
        RunFromWindowThread(
            parent,
            [](PVOID param) {
                HWND parent = static_cast<HWND>(param);
                RemoveWindowSubclass(parent, ParentSubclassProc, 0);
                std::lock_guard<std::mutex> lock(g_mutex);
                g_parents.erase(parent);
            },
            parent);
    }
    std::lock_guard<std::mutex> lock(g_mutex);
    g_edits.clear();
    g_parents.clear();
    g_regions.clear();
    if (g_brush) {
        DeleteObject(g_brush);
        g_brush = nullptr;
    }
}

}  // namespace RenameBox

// DirectUI's HWNDHost (the Edit element around the rename box): its border
// and background are drawn by the mod.
using HWNDHost_GetHWND_t = HWND(WINAPI*)(void* host);
HWNDHost_GetHWND_t HWNDHost_GetHWND;
Element_Paint_t HWNDHost_Paint_Original;
void WINAPI HWNDHost_Paint_Hook(void* element,
                                HDC hdc,
                                const RECT* bounds,
                                const RECT* invalid,
                                RECT* skipBorder,
                                RECT* skipContent) {
    if (HWNDHost_GetHWND && element && hdc && bounds &&
        t_attachedWindows > 0 && !g_unloading) {
        HWND control = HWNDHost_GetHWND(element);
        if (control && RenameBox::IsRenameBox(control)) {
            if (skipBorder)
                SetRectEmpty(skipBorder);
            if (skipContent)
                SetRectEmpty(skipContent);
            RenameBox::PaintFrame(hdc, *bounds);
            return;
        }
    }
    HWNDHost_Paint_Original(element, hdc, bounds, invalid, skipBorder,
                            skipContent);
}

using GetSysColor_t = decltype(&GetSysColor);
GetSysColor_t GetSysColor_Original;
DWORD WINAPI GetSysColor_Hook(int index) {
    if (RenameBox::t_depth > 0 && !g_unloading) {
        if (index == COLOR_HIGHLIGHT)
            return RenameBox::SelectionBackground();
        if (index == COLOR_HIGHLIGHTTEXT)
            return RenameBox::AccentText();
    }
    return GetSysColor_Original(index);
}

using CreateWindowExW_t = decltype(&CreateWindowExW);
CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD dwExStyle,
                                 LPCWSTR lpClassName,
                                 LPCWSTR lpWindowName,
                                 DWORD dwStyle,
                                 int X,
                                 int Y,
                                 int nWidth,
                                 int nHeight,
                                 HWND hWndParent,
                                 HMENU hMenu,
                                 HINSTANCE hInstance,
                                 LPVOID lpParam) {
    HWND hWnd = CreateWindowExW_Original(dwExStyle, lpClassName, lpWindowName,
                                         dwStyle, X, Y, nWidth, nHeight,
                                         hWndParent, hMenu, hInstance, lpParam);
    if (hWnd && !hWndParent && !g_unloading &&
        IsWindowClass(hWnd, L"CabinetWClass")) {
        Attach(hWnd, true);
    }
    if (hWnd && hWndParent && !g_unloading)
        RenameBox::TryAttach(hWnd, hWndParent);
    if (hWnd)
        OnWindowCreatedForDrag(hWnd);
    return hWnd;
}

////////////////////////////////////////////////////////////////////////////////
// Symbol hooks

// The gap between the tabs and the panel (glass panel), in DIPs. File
// Explorer's header (the XAML island) is made taller by it, and the address bar
// moved down by it, so the address bar keeps its padding inside the panel.
std::atomic<bool> g_headerGapHooked;

bool HeaderGapActive() {
    return g_headerGapHooked && g_settings.headerInPanel &&
           (g_settings.showAddressBar || g_settings.showCommandBar);
}

int TabRowDip();
int NavSharePct();

using XamlIslandViewAdapter_GetDesiredSize_t = HRESULT(WINAPI*)(void* pThis,
                                                                 SIZE* size);
XamlIslandViewAdapter_GetDesiredSize_t
    XamlIslandViewAdapter_GetDesiredSize_Original;
HRESULT WINAPI XamlIslandViewAdapter_GetDesiredSize_Hook(void* pThis,
                                                         SIZE* size) {
    HRESULT hr = XamlIslandViewAdapter_GetDesiredSize_Original(pThis, size);
    // With the row layout, the rows have fixed heights. File Explorer's height
    // (`size`) is its own, for its layout (star rows, no gap): it doesn't
    // follow XAML, it's what XAML is given. So the header gets the difference
    // between the rows shown and File Explorer's rows (measured with the gap
    // when the gap is on).
    bool exact = RowLayoutActive() || HiddenRowLayoutActive();
    double exactDelta = 0;
    if (exact) {
        RowLayoutValues layout = GetRowLayout();
        double shown =
            (g_settings.showAddressBar ? layout.nav : 0) +
            (g_settings.showCommandBar ? layout.commandBar : 0) -
            (RowLayoutActive() ? layout.trim : 0) +
            CommandBarFirstMarginDip();
        exactDelta = shown - (layout.nav + layout.commandBar) +
                     (RowLayoutGap() ? kHeaderGap : 0);
    }
    bool gap = HeaderGapActive() && !exact;
    // Otherwise, with a row hidden: the share of the room below the tabs that
    // the shown rows keep.
    int share = 0;
    bool rowsHidden = (!g_settings.showCommandBar || !g_settings.showAddressBar) &&
                      !exact && TabRowDip() && NavSharePct();
    if (rowsHidden) {
        share = (g_settings.showAddressBar ? NavSharePct() : 0) +
                (g_settings.showCommandBar ? 100 - NavSharePct() : 0);
    }
    // Finder look: the taller tab row (FinderTabRow).
    bool finderRow = g_settings.finderToolbar && g_settings.headerInPanel;
    if (SUCCEEDED(hr) && size && !g_unloading &&
        (gap || rowsHidden || exact || finderRow)) {
        // Also before the mod handles the window, so that the header doesn't
        // change its height after the window is shown. The DPI is the one of
        // the thread's File Explorer window.
        struct Find {
            HWND hWnd;
        } find{nullptr};
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM lParam) -> BOOL {
                if (IsWindowClass(hWnd, L"CabinetWClass")) {
                    reinterpret_cast<Find*>(lParam)->hWnd = hWnd;
                    return FALSE;
                }
                return TRUE;
            },
            (LPARAM)&find);
        if (find.hWnd) {
            UINT dpi = GetDpiForWindow(find.hWnd);
            if (!dpi)
                dpi = 96;
            int cy = size->cy;
            if (gap)
                cy += MulDiv(kHeaderGap, dpi, 96);
            if (exact)
                cy += static_cast<int>(std::lround(exactDelta * dpi / 96));
            if (rowsHidden) {
                // The tabs, and the shown rows' share of the rest.
                int tabs = MulDiv(TabRowDip(), dpi, 96);
                if (cy > tabs)
                    cy = tabs + MulDiv(cy - tabs, share, 100);
            }
            if (finderRow)
                cy += MulDiv(kFinderTabRowExtraDip, dpi, 96);
            size->cy = cy;
        }
    }
    return hr;
}

bool HookFileExplorerFrameSymbols() {
    HMODULE module = LoadLibraryExW(L"Windows.UI.FileExplorer.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return false;
    // clang-format off
    // Windows.UI.FileExplorer.dll
    WindhawkUtils::SYMBOL_HOOK fileExplorerUiHooks[] = {
        {
            {
                LR"(public: virtual long __cdecl XamlIslandViewAdapter::get_DesiredSizeInPhysicalPixels(struct tagSIZE *))",
            },
            &XamlIslandViewAdapter_GetDesiredSize_Original,
            XamlIslandViewAdapter_GetDesiredSize_Hook,
            true,
        },
    };
    // clang-format on
    if (!WindhawkUtils::HookSymbols(module, fileExplorerUiHooks,
                                    ARRAYSIZE(fileExplorerUiHooks))) {
        Wh_Log(L"HookSymbols failed for Windows.UI.FileExplorer.dll");
        return false;
    }
    g_headerGapHooked = XamlIslandViewAdapter_GetDesiredSize_Original != nullptr;
    return true;
}

bool HookExplorerFrameSymbols() {
    HMODULE module = LoadLibraryExW(L"ExplorerFrame.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Couldn't load ExplorerFrame.dll");
        return false;
    }

    // clang-format off
    WindhawkUtils::SYMBOL_HOOK explorerFrameDllHooks[] = {
        {
            {
                LR"(public: virtual struct tagSIZE __cdecl ItemRowLayout::_SelfLayoutUpdateDesiredSize(int,int,class DirectUI::Surface *))",
            },
            &ItemRowLayout_SelfLayoutUpdateDesiredSize_Original,
            ItemRowLayout_SelfLayoutUpdateDesiredSize_Hook,
            true,
        },
        {
            {
                LR"(public: virtual void __cdecl ItemRowLayout::_SelfLayoutDoLayout(int,int))",
            },
            &ItemRowLayout_SelfLayoutDoLayout_Original,
            ItemRowLayout_SelfLayoutDoLayout_Hook,
            true,
        },
        {
            {
                LR"(public: enum VIRTUALDIRECTION __cdecl ItemLayout::GetVirtualDirection(void))",
            },
            &ItemLayout_GetVirtualDirection,
            nullptr,
            true,
        },
        {
            {
                LR"(const UIMarqueeSelector::`vftable'{for `DirectUI::Element'})",
            },
            &g_marqueeVtable,
            nullptr,
            true,
        },
    };
    // clang-format on

    if (!WindhawkUtils::HookSymbols(module, explorerFrameDllHooks,
                                    ARRAYSIZE(explorerFrameDllHooks))) {
        Wh_Log(L"HookSymbols failed for ExplorerFrame.dll");
        return false;
    }
    Wh_Log(L"Row layout hooks: %d %d %d, marquee vtable: %p",
           ItemRowLayout_SelfLayoutUpdateDesiredSize_Original != nullptr,
           ItemRowLayout_SelfLayoutDoLayout_Original != nullptr,
           ItemLayout_GetVirtualDirection != nullptr,
           g_marqueeVtable);
    return true;
}

std::atomic<bool> g_fileExplorerExtensionsHooked;

bool HookFileExplorerExtensionsIfLoaded(bool applyHooks) {
    if (g_fileExplorerExtensionsHooked)
        return true;
    HMODULE module = GetModuleHandleW(L"FileExplorerExtensions.dll");
    if (!module)
        return true;
    if (g_fileExplorerExtensionsHooked.exchange(true))
        return true;

    // clang-format off
    WindhawkUtils::SYMBOL_HOOK fileExplorerExtensionsDllHooks[] = {
        {
            {
                LR"(public: void __cdecl winrt::FileExplorerExtensions::implementation::CommandBarManager::CommandBar(struct winrt::Microsoft::UI::Xaml::Controls::CommandBar const &))",
            },
            &CommandBarManager_CommandBar_Original,
            CommandBarManager_CommandBar_Hook,
            true,
        },
        {
            {
                LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::FileExplorerExtensions::implementation::NavigationBarControl,struct winrt::Microsoft::UI::Xaml::IFrameworkElementOverrides>::OnApplyTemplate(void))",
            },
            &NavigationBarControl_OnApplyTemplate_Original,
            NavigationBarControl_OnApplyTemplate_Hook,
            true,
        },
        {
            {
                LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))",
            },
            &CommandBarControl_OnDpiChanged_Original,
            CommandBarControl_OnDpiChanged_Hook,
            true,
        },
        {
            {
                LR"(public: struct winrt::fire_and_forget __cdecl winrt::FileExplorerExtensions::implementation::CommandBarControl_Wave1::OnDpiChanged(struct winrt::Microsoft::UI::Xaml::XamlRoot,struct winrt::Microsoft::UI::Xaml::XamlRootChangedEventArgs))",
            },
            &CommandBarControl_Wave1_OnDpiChanged_Original,
            CommandBarControl_Wave1_OnDpiChanged_Hook,
            true,
        },
    };
    // clang-format on

    Wh_Log(L"Hooking FileExplorerExtensions.dll");
    if (!WindhawkUtils::HookSymbols(module, fileExplorerExtensionsDllHooks,
                                    ARRAYSIZE(fileExplorerExtensionsDllHooks))) {
        // Tried once: the flag stays set, so later loads of the DLL don't
        // resolve its symbols again.
        Wh_Log(L"HookSymbols failed for FileExplorerExtensions.dll");
        return false;
    }

    g_xamlHooked = CommandBarManager_CommandBar_Original ||
                   NavigationBarControl_OnApplyTemplate_Original ||
                   CommandBarControl_OnDpiChanged_Original ||
                   CommandBarControl_Wave1_OnDpiChanged_Original;
    if (applyHooks && !g_unloading)
        Wh_ApplyHookOperations();
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module || g_unloading || !lpLibFileName ||
        g_fileExplorerExtensionsHooked) {
        return module;
    }
    PCWSTR fileName = lpLibFileName;
    for (PCWSTR p = lpLibFileName; *p; p++) {
        if (*p == L'\\' || *p == L'/')
            fileName = p + 1;
    }
    if (_wcsicmp(fileName, L"FileExplorerExtensions.dll") == 0 ||
        _wcsicmp(fileName, L"FileExplorerExtensions") == 0) {
        HookFileExplorerExtensionsIfLoaded(true);
    }
    return module;
}

bool HookDirectUI() {
    HMODULE dui = LoadLibraryExW(L"dui70.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!dui)
        return false;

    Element_GetChildren = reinterpret_cast<Element_GetChildren_t>(GetProcAddress(
        dui,
        "?GetChildren@Element@DirectUI@@QEAAPEAV?$DynamicArray@PEAVElement@"
        "DirectUI@@$0A@@2@PEAPEAVValue@2@@Z"));
    Element_GetPadding = reinterpret_cast<Element_GetPadding_t>(GetProcAddress(
        dui, "?GetPadding@Element@DirectUI@@QEAAPEBUtagRECT@@PEAPEAVValue@2@@Z"));
    Element_SetPadding = reinterpret_cast<Element_SetPadding_t>(
        GetProcAddress(dui, "?SetPadding@Element@DirectUI@@QEAAJHHHH@Z"));
    Value_Release = reinterpret_cast<Value_Release_t>(
        GetProcAddress(dui, "?Release@Value@DirectUI@@QEAAXXZ"));

    if (void* updateLayoutRect = reinterpret_cast<void*>(GetProcAddress(
            dui, "?UpdateLayoutRect@Layout@DirectUI@@SAXPEAVElement@2@HH0HHHH@Z"))) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Layout_UpdateLayoutRect_t>(updateLayoutRect),
            Layout_UpdateLayoutRect_Hook, &Layout_UpdateLayoutRect_Original);
    }

    HWNDHost_GetHWND = reinterpret_cast<HWNDHost_GetHWND_t>(GetProcAddress(
        dui, "?GetHWND@HWNDHost@DirectUI@@UEAAPEAUHWND__@@XZ"));
    if (void* hostPaint = reinterpret_cast<void*>(GetProcAddress(
            dui,
            "?Paint@HWNDHost@DirectUI@@UEAAXPEAUHDC__@@PEBUtagRECT@@1PEAU4@2@Z"));
        hostPaint && HWNDHost_GetHWND) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Element_Paint_t>(hostPaint), HWNDHost_Paint_Hook,
            &HWNDHost_Paint_Original);
    }

    void* paint = reinterpret_cast<void*>(GetProcAddress(
        dui,
        "?Paint@Element@DirectUI@@UEAAXPEAUHDC__@@PEBUtagRECT@@1PEAU4@2@Z"));
    if (paint) {
        WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Element_Paint_t>(paint), Element_Paint_Hook,
            &Element_Paint_Original);
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// Mod entry points

bool g_overlayClassRegistered;

////////////////////////////////////////////////////////////////////////////////
// Touchpad swipe navigation
//
// Adapted from Explorer Touchpad Swipe Navigation (by Megz, which adapted the
// touchpad reading of "Three Finger Drag" by rodrigothomazi). The precision
// touchpad is read as raw HID input by a hidden window on a thread of the
// mod's own. A sideways two-finger swipe over one of this process's File
// Explorer windows sends it the browser Back / Forward command, the same one
// the mouse's side buttons send (fingers moving right: back). Raw input is
// registered per process, so the mod doesn't take the touchpad over when
// something else in File Explorer already reads it.

namespace TouchpadSwipe {

constexpr int kFingers = 2;
// How far the fingers travel sideways, as a fraction of the touchpad's width.
constexpr double kDistance = 0.15;
// The distance has to be covered within this time.
constexpr ULONGLONG kMaxSwipeMs = 350;
constexpr int kMaxFingers = 4;

constexpr USAGE kPageGeneric = 0x01;
constexpr USAGE kUsageX = 0x30;
constexpr USAGE kUsageY = 0x31;
constexpr USAGE kPageDigitizer = 0x0D;
constexpr USAGE kUsageTouchPad = 0x05;
constexpr USAGE kUsageTipSwitch = 0x42;
constexpr USAGE kUsageConfidence = 0x47;
constexpr USAGE kUsageContactId = 0x51;
constexpr USAGE kUsageContactCount = 0x54;

constexpr WCHAR kClassName[] = L"MacOSFinderExplorerSwipe_" WH_MOD_ID;

// Guards starting and stopping, which can happen on several threads.
std::mutex g_mutex;
HANDLE g_thread;
DWORD g_threadId;
HANDLE g_readyEvent;

// The touchpad is registered for raw input only while the pointer is over a
// File Explorer window (GetMessageHookProc sees mouse input there), so other
// mods in explorer.exe that read the touchpad keep it the rest of the time.
constexpr UINT kMsgHover = WM_APP + 1;
constexpr UINT_PTR kTimerLeave = 1;
std::atomic<HWND> g_window;
std::atomic<bool> g_registered;
std::atomic<bool> g_hoverPending;

struct Device {
    bool valid = false;
    std::vector<BYTE> preparsed;
    std::vector<USHORT> fingerCollections;
    bool hasContactCount = false;
    USHORT contactCountCollection = 0;
    bool hasConfidence = false;
    double rangeX = 0;
    double rangeY = 0;
    double physX = 0;
    double physY = 0;
};

struct Contact {
    ULONG id;
    LONG x;
    LONG y;
    bool tip;
};

// Used by the swipe thread only.
std::map<HANDLE, Device> g_devices;
std::vector<Contact> g_frame;
ULONG g_frameExpected;

// The File Explorer window of this process under the pointer, or null.
HWND ExplorerWindowAtPointer() {
    POINT pt;
    if (!GetCursorPos(&pt))
        return nullptr;
    HWND hWnd = WindowFromPoint(pt);
    HWND root = hWnd ? GetAncestor(hWnd, GA_ROOT) : nullptr;
    DWORD processId = 0;
    if (!root || !IsWindowClass(root, L"CabinetWClass") ||
        !GetWindowThreadProcessId(root, &processId) ||
        processId != GetCurrentProcessId()) {
        return nullptr;
    }
    return root;
}

void TriggerSwipe(bool fingersMovedRight) {
    if (g_unloading || !g_settings.touchpadSwipe)
        return;
    HWND root = ExplorerWindowAtPointer();
    if (!root)
        return;
    bool back = fingersMovedRight;
    Wh_Log(L"Swipe: %s", back ? L"back" : L"forward");
    // Decided on the window's thread (CabinetSubclassProc): not in a view
    // that scrolls sideways. A registered message, which File Explorer
    // ignores if the window was detached meanwhile.
    PostMessageW(root, SwipeMessage(), back ? 1 : 0, 0);
}

// Positions are fractions of the touchpad's width on both axes.
void OnFrame(int count, DWORD idsKey, double u, double v) {
    static bool tracking;
    static bool fired;
    static DWORD key;
    static double startU;
    static double startV;
    static ULONGLONG startTime;

    if (count != kFingers) {
        tracking = false;
        fired = false;
        return;
    }
    if (!tracking || idsKey != key) {
        tracking = true;
        fired = false;
        key = idsKey;
        startU = u;
        startV = v;
        startTime = GetTickCount64();
        return;
    }
    if (fired)
        return;
    // A swipe is quick; two fingers moving slower are scrolling (sideways in
    // Columns or a wide Details view), which must not change the folder.
    if (GetTickCount64() - startTime > kMaxSwipeMs) {
        fired = true;
        return;
    }
    double dx = u - startU;
    double dy = v - startV;
    if (std::fabs(dx) >= kDistance && std::fabs(dx) > 2 * std::fabs(dy)) {
        fired = true;
        TriggerSwipe(dx > 0);
    }
}

void ProcessFrame(Device const& dev) {
    int count = 0;
    ULONG ids[kMaxFingers]{};
    double x = 0;
    double y = 0;
    for (Contact const& contact : g_frame) {
        if (!contact.tip)
            continue;
        if (count < kMaxFingers)
            ids[count] = contact.id;
        x += contact.x;
        y += contact.y;
        count++;
    }

    double u = 0;
    double v = 0;
    if (count) {
        bool physical = dev.physX > 0 && dev.physY > 0;
        double unitX = physical ? dev.physX / dev.rangeX : 1.0;
        double unitY = physical ? dev.physY / dev.rangeY : 1.0;
        double width = physical ? dev.physX : dev.rangeX;
        u = x / count * unitX / width;
        v = y / count * unitY / width;
    }

    int keyed = std::min(count, kMaxFingers);
    std::sort(ids, ids + keyed);
    DWORD idsKey = 0;
    for (int i = 0; i < keyed; i++)
        idsKey = (idsKey << 6) | (ids[i] & 0x3F);
    OnFrame(count, idsKey, u, v);
}

double LogicalRange(HIDP_VALUE_CAPS const& caps) {
    LONGLONG min = caps.LogicalMin;
    LONGLONG max = caps.LogicalMax;
    if (max <= min && caps.BitSize > 0 && caps.BitSize <= 32) {
        min = 0;
        max = (1LL << caps.BitSize) - 1;
    }
    return static_cast<double>(max - min);
}

double PhysicalRange(HIDP_VALUE_CAPS const& caps) {
    LONGLONG range = static_cast<LONGLONG>(caps.PhysicalMax) - caps.PhysicalMin;
    return range > 0 ? static_cast<double>(range) : 0;
}

Device const* GetDevice(HANDLE hDevice) {
    auto it = g_devices.find(hDevice);
    if (it != g_devices.end())
        return it->second.valid ? &it->second : nullptr;

    Device& dev = g_devices[hDevice];
    UINT size = 0;
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA, nullptr, &size) !=
            0 ||
        !size) {
        return nullptr;
    }
    dev.preparsed.resize(size);
    if (GetRawInputDeviceInfoW(hDevice, RIDI_PREPARSEDDATA,
                               dev.preparsed.data(), &size) == (UINT)-1) {
        return nullptr;
    }

    auto preparsed = reinterpret_cast<PHIDP_PREPARSED_DATA>(dev.preparsed.data());
    HIDP_CAPS caps;
    if (HidP_GetCaps(preparsed, &caps) != HIDP_STATUS_SUCCESS)
        return nullptr;

    USHORT valueCapsCount = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsCount);
    if (!valueCapsCount ||
        HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsCount,
                          preparsed) != HIDP_STATUS_SUCCESS) {
        return nullptr;
    }
    for (USHORT i = 0; i < valueCapsCount; i++) {
        HIDP_VALUE_CAPS const& vc = valueCaps[i];
        USAGE usage = vc.IsRange ? vc.Range.UsageMin : vc.NotRange.Usage;
        if (vc.UsagePage == kPageDigitizer && usage == kUsageContactCount) {
            dev.hasContactCount = true;
            dev.contactCountCollection = vc.LinkCollection;
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageX) {
            if (std::find(dev.fingerCollections.begin(),
                          dev.fingerCollections.end(),
                          vc.LinkCollection) == dev.fingerCollections.end()) {
                dev.fingerCollections.push_back(vc.LinkCollection);
            }
            if (!dev.rangeX) {
                dev.rangeX = LogicalRange(vc);
                dev.physX = PhysicalRange(vc);
            }
        } else if (vc.UsagePage == kPageGeneric && usage == kUsageY) {
            if (!dev.rangeY) {
                dev.rangeY = LogicalRange(vc);
                dev.physY = PhysicalRange(vc);
            }
        }
    }

    // Confidence (palm rejection) is a one-bit usage: in the button caps.
    // Only used when the device reports it.
    USHORT buttonCapsCount = caps.NumberInputButtonCaps;
    std::vector<HIDP_BUTTON_CAPS> buttonCaps(buttonCapsCount);
    if (buttonCapsCount &&
        HidP_GetButtonCaps(HidP_Input, buttonCaps.data(), &buttonCapsCount,
                           preparsed) == HIDP_STATUS_SUCCESS) {
        for (USHORT i = 0; i < buttonCapsCount; i++) {
            HIDP_BUTTON_CAPS const& bc = buttonCaps[i];
            USAGE lo = bc.IsRange ? bc.Range.UsageMin : bc.NotRange.Usage;
            USAGE hi = bc.IsRange ? bc.Range.UsageMax : bc.NotRange.Usage;
            if (bc.UsagePage == kPageDigitizer && kUsageConfidence >= lo &&
                kUsageConfidence <= hi) {
                dev.hasConfidence = true;
            }
        }
    }

    dev.valid =
        !dev.fingerCollections.empty() && dev.rangeX > 0 && dev.rangeY > 0;
    Wh_Log(L"Touchpad %p: valid=%d, slots=%u", hDevice, dev.valid,
           static_cast<UINT>(dev.fingerCollections.size()));
    return dev.valid ? &dev : nullptr;
}

void OnReport(Device const& dev, PCHAR report, ULONG length) {
    auto preparsed =
        reinterpret_cast<PHIDP_PREPARSED_DATA>(const_cast<BYTE*>(dev.preparsed.data()));

    if (dev.hasContactCount) {
        ULONG count = 0;
        if (HidP_GetUsageValue(HidP_Input, kPageDigitizer,
                               dev.contactCountCollection, kUsageContactCount,
                               &count, preparsed, report,
                               length) == HIDP_STATUS_SUCCESS &&
            count > 0) {
            g_frame.clear();
            g_frameExpected = count;
        }
        if (!g_frameExpected)
            return;
    }

    for (USHORT collection : dev.fingerCollections) {
        ULONG x;
        ULONG y;
        if (HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageX,
                               &x, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS ||
            HidP_GetUsageValue(HidP_Input, kPageGeneric, collection, kUsageY,
                               &y, preparsed, report,
                               length) != HIDP_STATUS_SUCCESS) {
            continue;
        }
        ULONG id = collection;
        HidP_GetUsageValue(HidP_Input, kPageDigitizer, collection,
                           kUsageContactId, &id, preparsed, report, length);

        bool tip = false;
        USAGE usages[16];
        ULONG usageCount = ARRAYSIZE(usages);
        if (HidP_GetUsages(HidP_Input, kPageDigitizer, collection, usages,
                           &usageCount, preparsed, report,
                           length) == HIDP_STATUS_SUCCESS) {
            USAGE* end = usages + usageCount;
            tip = std::find(usages, end, kUsageTipSwitch) != end;
            // Palms have Tip Switch set but Confidence cleared.
            if (tip && dev.hasConfidence)
                tip = std::find(usages, end, kUsageConfidence) != end;
        }
        g_frame.push_back({id, static_cast<LONG>(x), static_cast<LONG>(y), tip});
    }

    if (!dev.hasContactCount || g_frame.size() >= g_frameExpected) {
        ProcessFrame(dev);
        g_frame.clear();
        g_frameExpected = 0;
    }
}

void OnRawInput(HRAWINPUT hRawInput) {
    UINT size = 0;
    if (GetRawInputData(hRawInput, RID_INPUT, nullptr, &size,
                        sizeof(RAWINPUTHEADER)) != 0 ||
        !size) {
        return;
    }
    static std::vector<BYTE> buffer;
    buffer.resize(size);
    if (GetRawInputData(hRawInput, RID_INPUT, buffer.data(), &size,
                        sizeof(RAWINPUTHEADER)) == (UINT)-1) {
        return;
    }
    auto const* raw = reinterpret_cast<RAWINPUT const*>(buffer.data());
    if (raw->header.dwType != RIM_TYPEHID)
        return;
    Device const* dev = GetDevice(raw->header.hDevice);
    if (!dev)
        return;
    RAWHID const& hid = raw->data.hid;
    for (DWORD i = 0; i < hid.dwCount; i++) {
        OnReport(*dev,
                 reinterpret_cast<PCHAR>(const_cast<BYTE*>(hid.bRawData)) +
                     i * hid.dwSizeHid,
                 hid.dwSizeHid);
    }
}

// The window the process's touchpad raw input goes to: null when nothing
// reads it, INVALID_HANDLE_VALUE (as an HWND) if it can't be read.
HWND TouchpadTarget(bool* registered) {
    *registered = false;
    UINT count = 0;
    if (GetRegisteredRawInputDevices(nullptr, &count,
                                     sizeof(RAWINPUTDEVICE)) == (UINT)-1 &&
        GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
        return nullptr;
    }
    if (!count)
        return nullptr;
    std::vector<RAWINPUTDEVICE> devices(count);
    if (GetRegisteredRawInputDevices(devices.data(), &count,
                                     sizeof(RAWINPUTDEVICE)) == (UINT)-1) {
        return nullptr;
    }
    for (UINT i = 0; i < count; i++) {
        if (devices[i].usUsagePage == kPageDigitizer &&
            devices[i].usUsage == kUsageTouchPad) {
            *registered = true;
            return devices[i].hwndTarget;
        }
    }
    return nullptr;
}

void ResetFrame() {
    g_frame.clear();
    g_frameExpected = 0;
}

// Registers the touchpad for hWnd, unless something else in this process
// already reads it (registering again would take it away).
void Register(HWND hWnd) {
    if (g_registered)
        return;
    bool registered;
    TouchpadTarget(&registered);
    if (registered) {
        static bool logged;
        if (!logged) {
            logged = true;
            Wh_Log(L"The touchpad is already read in this process");
        }
        return;
    }
    RAWINPUTDEVICE rid{kPageDigitizer, kUsageTouchPad,
                       RIDEV_INPUTSINK | RIDEV_DEVNOTIFY, hWnd};
    if (!RegisterRawInputDevices(&rid, 1, sizeof(rid))) {
        Wh_Log(L"RegisterRawInputDevices failed: %u", GetLastError());
        return;
    }
    g_registered = true;
    ResetFrame();
    SetTimer(hWnd, kTimerLeave, 250, nullptr);
}

// Removes the registration only while it is still this window's: another
// mod may have registered the touchpad since.
void Unregister(HWND hWnd) {
    KillTimer(hWnd, kTimerLeave);
    if (!g_registered)
        return;
    g_registered = false;
    ResetFrame();
    bool registered;
    if (TouchpadTarget(&registered) != hWnd || !registered)
        return;
    RAWINPUTDEVICE rid{kPageDigitizer, kUsageTouchPad, RIDEV_REMOVE, nullptr};
    RegisterRawInputDevices(&rid, 1, sizeof(rid));
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_INPUT:
            OnRawInput(reinterpret_cast<HRAWINPUT>(lParam));
            break;
        case WM_INPUT_DEVICE_CHANGE:
            g_devices.erase(reinterpret_cast<HANDLE>(lParam));
            ResetFrame();
            return 0;
        case kMsgHover:
            g_hoverPending = false;
            if (!g_unloading && g_settings.touchpadSwipe &&
                ExplorerWindowAtPointer()) {
                Register(hWnd);
            }
            return 0;
        case WM_TIMER:
            if (wParam == kTimerLeave) {
                // A swipe that already started finishes first.
                if (!ExplorerWindowAtPointer() && g_frame.empty())
                    Unregister(hWnd);
                return 0;
            }
            break;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

// Called from GetMessageHookProc for mouse input on a File Explorer window's
// thread.
void OnExplorerMouseInput() {
    if (g_registered)
        return;
    HWND hWnd = g_window;
    // Not posted (the window is going): asked again with the next input.
    if (hWnd && !g_hoverPending.exchange(true) &&
        !PostMessageW(hWnd, kMsgHover, 0, 0)) {
        g_hoverPending = false;
    }
}

DWORD WINAPI Thread(LPVOID) {
    HINSTANCE instance = GetCurrentModuleHandle();
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kClassName;
    if (!RegisterClassW(&wc)) {
        Wh_Log(L"RegisterClass failed: %u", GetLastError());
        SetEvent(g_readyEvent);
        return 1;
    }
    // A hidden top-level window: raw input in the background isn't reliably
    // delivered to a message-only one. Its creation also gives the thread its
    // message queue, which Stop posts WM_QUIT to.
    HWND hWnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                kClassName, nullptr, WS_POPUP, 0, 0, 0, 0,
                                nullptr, nullptr, instance, nullptr);
    SetEvent(g_readyEvent);
    if (!hWnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        UnregisterClassW(kClassName, instance);
        return 1;
    }

    g_hoverPending = false;
    g_window = hWnd;
    // The pointer may already be over a window.
    PostMessageW(hWnd, kMsgHover, 0, 0);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    g_window = nullptr;
    Unregister(hWnd);

    DestroyWindow(hWnd);
    UnregisterClassW(kClassName, instance);
    g_devices.clear();
    ResetFrame();
    return 0;
}

void StopLocked() {
    if (g_thread) {
        PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
        g_threadId = 0;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

void StartLocked() {
    if (g_thread)
        return;
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent)
        return;
    g_thread = CreateThread(nullptr, 0, Thread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return;
    }
    // The thread's message queue exists once its window does (Stop posts
    // WM_QUIT to it). The thread sets the event on every path.
    WaitForSingleObject(g_readyEvent, INFINITE);
}

void Stop() {
    std::lock_guard<std::mutex> lock(g_mutex);
    StopLocked();
}

// Started or stopped to follow the setting.
void Update() {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_settings.touchpadSwipe && !g_unloading)
        StartLocked();
    else
        StopLocked();
}

}  // namespace TouchpadSwipe

// The search field's and Go to Folder's windows.
void RegisterSearchClasses() {
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = SearchWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_IBEAM);
    wc.lpszClassName = kSearchClassName;
    g_searchClassRegistered = RegisterClassExW(&wc) != 0;
    if (!g_searchClassRegistered)
        Wh_Log(L"RegisterClassEx failed for search: %u", GetLastError());
    wc.style = CS_DROPSHADOW;
    wc.lpfnWndProc = GoToWndProc;
    wc.lpszClassName = kGoToClassName;
    g_goToClassRegistered = RegisterClassExW(&wc) != 0;
    if (!g_goToClassRegistered)
        Wh_Log(L"RegisterClassEx failed for Go to Folder: %u", GetLastError());
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    InitLanguage();
    LoadSettings();
    g_darkMode = EffectiveDarkMode();
    LoadThemeColors();
    NinePatch::UpdateColors();
    LoadFavoriteOrder();

    if (!InitRendering()) {
        Wh_Log(L"Couldn't initialize Direct2D");
        return FALSE;
    }

    WNDCLASSEXW wc{sizeof(wc)};
    // Everything moves when the window is resized, so it's always redrawn as a
    // whole.
    wc.style = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = GetCurrentModuleHandle();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kOverlayClassName;
    g_overlayAtom = RegisterClassExW(&wc);
    if (!g_overlayAtom) {
        Wh_Log(L"RegisterClassEx failed: %u", GetLastError());
        // Not loaded: what InitRendering made goes now.
        UninitRendering();
        return FALSE;
    }
    g_overlayClassRegistered = true;
    // Every class once, here: one left registered by an earlier load (with
    // its window procedure in that unloaded module) isn't reused.
    RegisterMenuOwnerClass();
    RegisterDragImageClass();
    RegisterSearchClasses();
    FinderPathMenu::RegisterWindowClass();
    QuickLook::RegisterWindowClass();

    HMODULE uxtheme = GetModuleHandleW(L"uxtheme.dll");
    if (!uxtheme)
        uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (uxtheme) {
        // Private export: GetThemeClass.
        g_getThemeClass = reinterpret_cast<GetThemeClass_t>(
            GetProcAddress(uxtheme, MAKEINTRESOURCEA(74)));
    }

    WindhawkUtils::SetFunctionHook(DrawThemeBackground,
                                   DrawThemeBackground_Hook,
                                   &DrawThemeBackground_Original);
    WindhawkUtils::SetFunctionHook(DrawThemeBackgroundEx,
                                   DrawThemeBackgroundEx_Hook,
                                   &DrawThemeBackgroundEx_Original);
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea,
                                   DwmExtendFrameIntoClientArea_Hook,
                                   &DwmExtendFrameIntoClientArea_Original);
    WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                   DwmSetWindowAttribute_Hook,
                                   &DwmSetWindowAttribute_Original);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook,
                                   &CreateWindowExW_Original);
    WindhawkUtils::SetFunctionHook(WindowFromPoint, WindowFromPoint_Hook,
                                   &WindowFromPoint_Original);
    WindhawkUtils::SetFunctionHook(BitBlt, BitBlt_Hook, &BitBlt_Original);
    WindhawkUtils::SetFunctionHook(FillRect, FillRect_Hook, &FillRect_Original);
    WindhawkUtils::SetFunctionHook(GetSysColor, GetSysColor_Hook,
                                   &GetSysColor_Original);
    WindhawkUtils::SetFunctionHook(DoDragDrop, DoDragDrop_Hook,
                                   &DoDragDrop_Original);
    Tags::Hook();
    FolderIcons::Hook();

    HookDirectUI();
    HookExplorerFrameSymbols();
    HookFileExplorerFrameSymbols();

    if (GetModuleHandleW(L"FileExplorerExtensions.dll")) {
        HookFileExplorerExtensionsIfLoaded(false);
    } else {
        HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        auto loadLibraryExW = reinterpret_cast<LoadLibraryExW_t>(
            GetProcAddress(kernelBase, "LoadLibraryExW"));
        if (loadLibraryExW) {
            WindhawkUtils::SetFunctionHook(loadLibraryExW, LoadLibraryExW_Hook,
                                           &LoadLibraryExW_Original);
        }
    }

    return TRUE;
}

// Windows whose thread didn't answer when the mod loaded: tried again until it
// does, on a worker thread.
DWORD WINAPI AttachLaterThread(LPVOID param) {
    std::unique_ptr<std::vector<HWND>> windows(
        static_cast<std::vector<HWND>*>(param));
    while (!windows->empty() && !g_unloading) {
        for (int i = 0; i < 20 && !g_unloading; i++)
            Sleep(100);
        std::erase_if(*windows, [](HWND hWnd) {
            return g_unloading || !IsWindow(hWnd) ||
                   RunFromWindowThread(
                       hWnd,
                       [](PVOID param) { Attach(static_cast<HWND>(param)); },
                       hWnd, 1000);
        });
    }
    return 0;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    FolderIcons::RefreshIconCache();
    HookFileExplorerExtensionsIfLoaded(true);
    TouchpadSwipe::Update();
    // The tag folders are read in the background now, so the first Tags menu
    // already has its check marks (menus never read them themselves).
    if (g_tagsEnabled)
        Tags::RequestRefresh();
    // A window whose thread doesn't answer isn't waited for here.
    auto later = std::make_unique<std::vector<HWND>>();
    for (HWND hWnd : GetExplorerWindows()) {
        if (!RunFromWindowThread(
                hWnd, [](PVOID param) { Attach(static_cast<HWND>(param)); },
                hWnd, 5000) &&
            IsWindow(hWnd)) {
            later->push_back(hWnd);
        }
    }
    if (!later->empty() && StartWorkerThread(AttachLaterThread, later.get()))
        later.release();
}

void RelayoutRows(WindowState* s);

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");
    // Another language: the mod is loaded again. Its text is already in the
    // open windows' buttons, tooltips and sidebar, and g_language is read on
    // every thread.
    if (CurrentLanguage() != g_language) {
        *bReload = TRUE;
        return TRUE;
    }
    bool hadTags = g_tagsEnabled;
    LoadSettings();
    if (g_tagsEnabled && !hadTags)
        Tags::RequestRefresh();
    PostToAllOverlays(kMsgSettingsChanged);
    return TRUE;
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    ModalCalls::Cancel();
    // The rows the mod padded get their own padding back while the hooks are
    // still there: each file list is refreshed and repainted, which measures
    // its rows again (RowPadding::g_restore). Rows created later have their
    // own padding anyway.
    bool padded;
    AcquireSRWLockShared(&RowPadding::g_lock);
    padded = !RowPadding::g_baseForPadded.empty();
    ReleaseSRWLockShared(&RowPadding::g_lock);
    if (padded) {
        RowPadding::g_restore = true;
        std::vector<HWND> windows;
        {
            std::lock_guard<std::mutex> lock(g_windowsMutex);
            for (auto const& [hWnd, s] : g_windows)
                windows.push_back(hWnd);
        }
        for (HWND hWnd : windows) {
            RunFromWindowThread(
                hWnd,
                [](PVOID param) {
                    auto hWnd = static_cast<HWND>(param);
                    if (WindowState* s = FindWindowState(hWnd)) {
                        RelayoutRows(s);
                        RedrawWindow(hWnd, nullptr, nullptr,
                                     RDW_UPDATENOW | RDW_ALLCHILDREN);
                    }
                },
                hWnd);
        }
    }
    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");
    g_unloading = true;

    // One that started before (attaching a window) ends first: detaching the
    // same window can't run inside it.
    WaitForWindowThreadCalls();

    TouchpadSwipe::Stop();
    RenameBox::Uninitialize();

    std::vector<HWND> windows;
    {
        std::lock_guard<std::mutex> lock(g_windowsMutex);
        for (auto const& [hWnd, s] : g_windows)
            windows.push_back(hWnd);
    }
    for (HWND hWnd : windows) {
        RunFromWindowThread(
            hWnd,
            [](PVOID param) {
                if (WindowState* s = FindWindowState(static_cast<HWND>(param)))
                    Detach(s, false);
            },
            hWnd);
    }

    // Worker threads run code of this module: all of them have exited before
    // anything is freed. Their blocking work stops early once g_unloading is
    // set.
    WaitForWorkerThreads();
    // Menus, drags, window moves and shell dialogs still running with the
    // mod's code on their stack.
    ModalCalls::WaitForAll();
    // The code after such a call, up to the thread's own message loop: a
    // thread only answers once it's there.
    for (HWND hWnd : windows)
        RunFromWindowThread(hWnd, [](PVOID) {}, nullptr);
    WaitForWindowThreadCalls();
    // UI Automation elements of the sidebar windows, disconnected as the
    // windows went.
    Accessibility::WaitForProviders();

    {
        std::lock_guard<std::mutex> lock(g_xamlSourcesMutex);
        g_xamlSources.clear();
    }

    if (g_menuOwnerClassRegistered)
        UnregisterClassW(kMenuOwnerClassName, GetCurrentModuleHandle());
    if (g_overlayClassRegistered) {
        UnregisterClassW(kOverlayClassName, GetCurrentModuleHandle());
    }
    if (g_dragImageClassRegistered)
        UnregisterClassW(kDragImageClassName, GetCurrentModuleHandle());
    if (g_searchClassRegistered)
        UnregisterClassW(kSearchClassName, GetCurrentModuleHandle());
    if (g_goToClassRegistered)
        UnregisterClassW(kGoToClassName, GetCurrentModuleHandle());
    // Every window is detached by now, so Forget has emptied the map.
    {
        std::lock_guard<std::mutex> lock(FinderShareUi::g_entriesMutex);
        FinderShareUi::g_entries.reset();
    }
    FinderPathMenu::Uninitialize();
    QuickLook::Uninitialize();

    NinePatch::Uninitialize();
    FreeGlassBuffers();
    UninitRendering();
    // Folders with a picture of their contents again.
    FolderIcons::RefreshIconCache();
}

// Rows only get their padding when they're measured, which a settings change
// alone doesn't cause: each tab's file list is refreshed (like F5), which
// lays its rows out again.
void RelayoutRows(WindowState* s) {
    for (HWND tab : GetTabs(s->hWnd)) {
        auto browser = GetTabShellBrowser(tab);
        winrt::com_ptr<IShellView> view;
        if (browser && SUCCEEDED(browser->QueryActiveShellView(view.put())) &&
            view) {
            view->Refresh();
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Translations of the mod's text (see Tr): the English text, then one per
// language of Language, in its order.

// clang-format off
// ==TranslationsBegin==
const Translation kTranslations[] = {
    {L"Calculating size\u2026",
     {L"Calculando tamanho\u2026",
      L"Calculando tamaño\u2026",
      L"Calcul de la taille\u2026",
      L"Größe wird berechnet\u2026",
      L"Calcolo dimensioni\u2026",
      L"Вычисление размера\u2026",
      L"Boyut hesaplanıyor\u2026",
      L"Obliczanie rozmiaru\u2026",
      L"サイズを計算中\u2026",
      L"크기 계산 중\u2026",
      L"正在计算大小\u2026",
      L"正在計算大小\u2026"}},
    {L"Go to folder",
     {L"Ir para a pasta",
      L"Ir a la carpeta",
      L"Aller au dossier",
      L"Gehe zum Ordner",
      L"Vai alla cartella",
      L"Переход к папке",
      L"Klasöre git",
      L"Przejdź do folderu",
      L"フォルダへ移動",
      L"폴더로 이동",
      L"前往文件夹",
      L"前往檔案夾"}},
    {L"Go to folder\u2026\tCtrl+Shift+G",
     {L"Ir para a pasta\u2026\tCtrl+Shift+G",
      L"Ir a la carpeta\u2026\tCtrl+Shift+G",
      L"Aller au dossier\u2026\tCtrl+Shift+G",
      L"Gehe zum Ordner\u2026\tCtrl+Shift+G",
      L"Vai alla cartella\u2026\tCtrl+Shift+G",
      L"Переход к папке\u2026\tCtrl+Shift+G",
      L"Klasöre git\u2026\tCtrl+Shift+G",
      L"Przejdź do folderu\u2026\tCtrl+Shift+G",
      L"フォルダへ移動\u2026\tCtrl+Shift+G",
      L"폴더로 이동\u2026\tCtrl+Shift+G",
      L"前往文件夹\u2026\tCtrl+Shift+G",
      L"前往檔案夾\u2026\tCtrl+Shift+G"}},
    {L"Expand sidebar (Ctrl+B)",
     {L"Expandir barra lateral (Ctrl+B)",
      L"Mostrar barra lateral (Ctrl+B)",
      L"Afficher la barre latérale (Ctrl+B)",
      L"Seitenleiste einblenden (Ctrl+B)",
      L"Mostra barra laterale (Ctrl+B)",
      L"Показать боковое меню (Ctrl+B)",
      L"Kenar çubuğunu göster (Ctrl+B)",
      L"Pokaż pasek boczny (Ctrl+B)",
      L"サイドバーを表示 (Ctrl+B)",
      L"사이드바 보기 (Ctrl+B)",
      L"显示边栏 (Ctrl+B)",
      L"顯示側邊欄 (Ctrl+B)"}},
    {L"Collapse sidebar (Ctrl+B)",
     {L"Recolher barra lateral (Ctrl+B)",
      L"Ocultar barra lateral (Ctrl+B)",
      L"Masquer la barre latérale (Ctrl+B)",
      L"Seitenleiste ausblenden (Ctrl+B)",
      L"Nascondi barra laterale (Ctrl+B)",
      L"Скрыть боковое меню (Ctrl+B)",
      L"Kenar çubuğunu gizle (Ctrl+B)",
      L"Ukryj pasek boczny (Ctrl+B)",
      L"サイドバーを非表示 (Ctrl+B)",
      L"사이드바 가리기 (Ctrl+B)",
      L"隐藏边栏 (Ctrl+B)",
      L"隱藏側邊欄 (Ctrl+B)"}},
    {L"{0} item|{0} items",
     {L"{0} item|{0} itens",
      L"{0} elemento|{0} elementos",
      L"{0} élément|{0} éléments",
      L"{0} Objekt|{0} Objekte",
      L"{0} elemento|{0} elementi",
      L"{0} объект|{0} объекта|{0} объектов",
      L"{0} öğe",
      L"{0} element|{0} elementy|{0} elementów",
      L"{0} 個の項目",
      L"{0}개 항목",
      L"{0} 个项目",
      L"{0} 個項目"}},
    {L"{0} selected|{0} selected",
     {L"{0} selecionado|{0} selecionados",
      L"{0} seleccionado|{0} seleccionados",
      L"{0} sélectionné|{0} sélectionnés",
      L"{0} ausgewählt|{0} ausgewählt",
      L"{0} selezionato|{0} selezionati",
      L"{0} выбран|{0} выбрано|{0} выбрано",
      L"{0} seçili",
      L"{0} zaznaczony|{0} zaznaczone|{0} zaznaczonych",
      L"{0} 個を選択",
      L"{0}개 선택됨",
      L"已选择 {0} 个",
      L"已選取 {0} 個"}},
    {L"Favorites",
     {L"Favoritos",
      L"Favoritos",
      L"Favoris",
      L"Favoriten",
      L"Preferiti",
      L"Избранное",
      L"Favoriler",
      L"Ulubione",
      L"よく使う項目",
      L"즐겨찾기",
      L"个人收藏",
      L"喜好項目"}},
    {L"This PC",
     {L"Este Computador",
      L"Este equipo",
      L"Ce PC",
      L"Dieser PC",
      L"Questo PC",
      L"Этот компьютер",
      L"Bu bilgisayar",
      L"Ten komputer",
      L"PC",
      L"내 PC",
      L"此电脑",
      L"本機"}},
    {L"Delete",
     {L"Excluir",
      L"Eliminar",
      L"Supprimer",
      L"Löschen",
      L"Elimina",
      L"Удалить",
      L"Sil",
      L"Usuń",
      L"削除",
      L"삭제",
      L"删除",
      L"刪除"}},
    {L"Name",
     {L"Nome",
      L"Nombre",
      L"Nom",
      L"Name",
      L"Nome",
      L"Имя",
      L"Ad",
      L"Nazwa",
      L"名前",
      L"이름",
      L"名称",
      L"名稱"}},
    {L"None",
     {L"Nenhum",
      L"Ninguno",
      L"Aucun",
      L"Keine",
      L"Nessuno",
      L"Нет",
      L"Yok",
      L"Brak",
      L"なし",
      L"없음",
      L"无",
      L"無"}},
    {L"Unpin from &Quick access",
     {L"Desafixar do &Acesso rápido",
      L"Desanclar de &Acceso rápido",
      L"Désépingler de l’&Accès rapide",
      L"Vom &Schnellzugriff lösen",
      L"Rimuovi da &Accesso rapido",
      L"Открепить от панели &быстрого доступа",
      L"&Hızlı erişimden kaldır",
      L"Odepnij od &Szybkiego dostępu",
      L"クイック アクセスからピン留めを外す(&Q)",
      L"빠른 액세스에서 제거(&Q)",
      L"从“快速访问”取消固定(&Q)",
      L"從 [快速存取] 取消釘選(&Q)"}},
    {L"Open This PC",
     {L"Abrir Este Computador",
      L"Abrir Este equipo",
      L"Ouvrir Ce PC",
      L"Dieser PC öffnen",
      L"Apri Questo PC",
      L"Открыть «Этот компьютер»",
      L"Bu bilgisayarı aç",
      L"Otwórz Ten komputer",
      L"PC を開く",
      L"내 PC 열기",
      L"打开此电脑",
      L"開啟本機"}},
    {L"Refresh",
     {L"Atualizar",
      L"Actualizar",
      L"Actualiser",
      L"Aktualisieren",
      L"Aggiorna",
      L"Обновить",
      L"Yenile",
      L"Odśwież",
      L"最新の情報に更新",
      L"새로 고침",
      L"刷新",
      L"重新整理"}},
    {L"New folder",
     {L"Nova pasta",
      L"Nueva carpeta",
      L"Nouveau dossier",
      L"Neuer Ordner",
      L"Nuova cartella",
      L"Новая папка",
      L"Yeni klasör",
      L"Nowy folder",
      L"新しいフォルダー",
      L"새 폴더",
      L"新建文件夹",
      L"新增資料夾"}},
    {L"New Text Document",
     {L"Novo Documento de Texto",
      L"Nuevo documento de texto",
      L"Nouveau document texte",
      L"Neues Textdokument",
      L"Nuovo documento di testo",
      L"Новый текстовый документ",
      L"Yeni Metin Belgesi",
      L"Nowy dokument tekstowy",
      L"新しいテキスト ドキュメント",
      L"새 텍스트 문서",
      L"新建文本文档",
      L"新文字文件"}},
    {L"Close",
     {L"Fechar",
      L"Cerrar",
      L"Fermer",
      L"Schließen",
      L"Chiudi",
      L"Закрыть",
      L"Kapat",
      L"Zamknij",
      L"閉じる",
      L"닫기",
      L"关闭",
      L"關閉"}},
    {L"Copy",
     {L"Copiar",
      L"Copiar",
      L"Copier",
      L"Kopieren",
      L"Copia",
      L"Копировать",
      L"Kopyala",
      L"Kopiuj",
      L"コピー",
      L"복사",
      L"复制",
      L"複製"}},
    {L"Copy path",
     {L"Copiar caminho",
      L"Copiar ruta",
      L"Copier le chemin d’accès",
      L"Pfad kopieren",
      L"Copia percorso",
      L"Копировать путь",
      L"Yolu kopyala",
      L"Kopiuj ścieżkę",
      L"パスのコピー",
      L"경로 복사",
      L"复制路径",
      L"複製路徑"}},
    {L"New text document",
     {L"Novo documento de texto",
      L"Nuevo documento de texto",
      L"Nouveau document texte",
      L"Neues Textdokument",
      L"Nuovo documento di testo",
      L"Новый текстовый документ",
      L"Yeni metin belgesi",
      L"Nowy dokument tekstowy",
      L"新しいテキスト ドキュメント",
      L"새 텍스트 문서",
      L"新建文本文档",
      L"新文字文件"}},
    {L"Eject",
     {L"Ejetar",
      L"Expulsar",
      L"Éjecter",
      L"Auswerfen",
      L"Espelli",
      L"Извлечь",
      L"Çıkar",
      L"Wysuń",
      L"取り出し",
      L"꺼내기",
      L"弹出",
      L"退出"}},
    {L"Properties\tCtrl+I",
     {L"Propriedades\tCtrl+I",
      L"Propiedades\tCtrl+I",
      L"Propriétés\tCtrl+I",
      L"Eigenschaften\tCtrl+I",
      L"Proprietà\tCtrl+I",
      L"Свойства\tCtrl+I",
      L"Özellikler\tCtrl+I",
      L"Właściwości\tCtrl+I",
      L"プロパティ\tCtrl+I",
      L"속성\tCtrl+I",
      L"属性\tCtrl+I",
      L"內容\tCtrl+I"}},
    {L"Back (Alt+Left)",
     {L"Voltar (Alt+Left)",
      L"Atrás (Alt+Left)",
      L"Précédent (Alt+Left)",
      L"Zurück (Alt+Left)",
      L"Indietro (Alt+Left)",
      L"Назад (Alt+Left)",
      L"Geri (Alt+Left)",
      L"Wstecz (Alt+Left)",
      L"戻る (Alt+Left)",
      L"뒤로 (Alt+Left)",
      L"后退 (Alt+Left)",
      L"上一頁 (Alt+Left)"}},
    {L"Forward (Alt+Right)",
     {L"Avançar (Alt+Right)",
      L"Adelante (Alt+Right)",
      L"Suivant (Alt+Right)",
      L"Vorwärts (Alt+Right)",
      L"Avanti (Alt+Right)",
      L"Вперед (Alt+Right)",
      L"İleri (Alt+Right)",
      L"Dalej (Alt+Right)",
      L"進む (Alt+Right)",
      L"앞으로 (Alt+Right)",
      L"前进 (Alt+Right)",
      L"下一頁 (Alt+Right)"}},
    {L"Up (Alt+Up)",
     {L"Acima (Alt+Up)",
      L"Subir (Alt+Up)",
      L"Dossier parent (Alt+Up)",
      L"Nach oben (Alt+Up)",
      L"Su (Alt+Up)",
      L"Вверх (Alt+Up)",
      L"Yukarı (Alt+Up)",
      L"W górę (Alt+Up)",
      L"上へ (Alt+Up)",
      L"위로 (Alt+Up)",
      L"向上 (Alt+Up)",
      L"向上 (Alt+Up)"}},
    {L"Refresh (F5)",
     {L"Atualizar (F5)",
      L"Actualizar (F5)",
      L"Actualiser (F5)",
      L"Aktualisieren (F5)",
      L"Aggiorna (F5)",
      L"Обновить (F5)",
      L"Yenile (F5)",
      L"Odśwież (F5)",
      L"最新の情報に更新 (F5)",
      L"새로 고침 (F5)",
      L"刷新 (F5)",
      L"重新整理 (F5)"}},
    {L"{0} available",
     {L"{0} disponíveis",
      L"{0} disponibles",
      L"{0} disponibles",
      L"{0} verfügbar",
      L"{0} disponibili",
      L"Доступно: {0}",
      L"{0} kullanılabilir",
      L"Dostępne: {0}",
      L"空き {0}",
      L"{0} 사용 가능",
      L"可用 {0}",
      L"可用 {0}"}},
    {L"Find",
     {L"Buscar",
      L"Buscar",
      L"Rechercher",
      L"Suchen",
      L"Trova",
      L"Найти",
      L"Bul",
      L"Znajdź",
      L"検索",
      L"찾기",
      L"查找",
      L"尋找"}},
    {L"Recents",
     {L"Recentes",
      L"Recientes",
      L"Récents",
      L"Zuletzt benutzt",
      L"Recenti",
      L"Недавние",
      L"Son Kullanılanlar",
      L"Ostatnie",
      L"最近の項目",
      L"최근 항목",
      L"最近使用",
      L"最近項目"}},
    {L"Applications",
     {L"Aplicativos",
      L"Aplicaciones",
      L"Applications",
      L"Programme",
      L"Applicazioni",
      L"Программы",
      L"Uygulamalar",
      L"Aplikacje",
      L"アプリケーション",
      L"응용 프로그램",
      L"应用程序",
      L"應用程式"}},
    {L"Cloud Storage",
     {L"Armazenamento na Nuvem",
      L"Almacenamiento en la nube",
      L"Stockage dans le cloud",
      L"Cloud-Speicher",
      L"Archiviazione cloud",
      L"Облачное хранилище",
      L"Bulut Depolama",
      L"Magazyn w chmurze",
      L"クラウドストレージ",
      L"클라우드 저장 공간",
      L"云存储",
      L"雲端儲存空間"}},
    {L"Locations",
     {L"Locais",
      L"Ubicaciones",
      L"Emplacements",
      L"Orte",
      L"Posizioni",
      L"Места",
      L"Konumlar",
      L"Miejsca",
      L"場所",
      L"위치",
      L"位置",
      L"位置"}},
    {L"as Icons",
     {L"Ícones",
      L"Iconos",
      L"Icônes",
      L"Symbole",
      L"Icone",
      L"Значки",
      L"Simgeler",
      L"Ikony",
      L"アイコン",
      L"아이콘",
      L"图标",
      L"圖像"}},
    {L"as List",
     {L"Lista",
      L"Lista",
      L"Liste",
      L"Liste",
      L"Elenco",
      L"Список",
      L"Liste",
      L"Lista",
      L"リスト",
      L"목록",
      L"列表",
      L"列表"}},
    {L"as Columns",
     {L"Colunas",
      L"Columnas",
      L"Colonnes",
      L"Spalten",
      L"Colonne",
      L"Колонки",
      L"Sütunlar",
      L"Kolumny",
      L"カラム",
      L"계층",
      L"分栏",
      L"直欄"}},
    {L"as Gallery",
     {L"Galeria",
      L"Galería",
      L"Galerie",
      L"Galerie",
      L"Galleria",
      L"Галерея",
      L"Galeri",
      L"Galeria",
      L"ギャラリー",
      L"갤러리",
      L"画廊",
      L"圖庫"}},
    {L"Group and sort",
     {L"Agrupar e ordenar",
      L"Agrupar y ordenar",
      L"Grouper et trier",
      L"Gruppieren und sortieren",
      L"Raggruppa e ordina",
      L"Группировка и сортировка",
      L"Grupla ve sırala",
      L"Grupuj i sortuj",
      L"グループ分けと並べ替え",
      L"그룹 및 정렬",
      L"分组和排序",
      L"分組與排序"}},
    {L"Share",
     {L"Compartilhar",
      L"Compartir",
      L"Partager",
      L"Teilen",
      L"Condividi",
      L"Поделиться",
      L"Paylaş",
      L"Udostępnij",
      L"共有",
      L"공유",
      L"共享",
      L"分享"}},
    {L"More",
     {L"Mais",
      L"Más",
      L"Plus",
      L"Mehr",
      L"Altro",
      L"Еще",
      L"Diğer",
      L"Więcej",
      L"その他",
      L"더 보기",
      L"更多",
      L"更多"}},
    {L"Search",
     {L"Buscar",
      L"Buscar",
      L"Rechercher",
      L"Suchen",
      L"Cerca",
      L"Поиск",
      L"Ara",
      L"Szukaj",
      L"検索",
      L"검색",
      L"搜索",
      L"搜尋"}},
    {L"Minimize",
     {L"Minimizar",
      L"Minimizar",
      L"Réduire",
      L"Minimieren",
      L"Riduci a icona",
      L"Свернуть",
      L"Simge durumuna küçült",
      L"Minimalizuj",
      L"最小化",
      L"최소화",
      L"最小化",
      L"最小化"}},
    {L"Maximize",
     {L"Maximizar",
      L"Maximizar",
      L"Agrandir",
      L"Maximieren",
      L"Ingrandisci",
      L"Развернуть",
      L"Ekranı kapla",
      L"Maksymalizuj",
      L"最大化",
      L"최대화",
      L"最大化",
      L"最大化"}},
    {L"Kind",
     {L"Tipo",
      L"Tipo",
      L"Type",
      L"Art",
      L"Tipo",
      L"Тип",
      L"Tür",
      L"Rodzaj",
      L"種類",
      L"종류",
      L"种类",
      L"種類"}},
    {L"Date Modified",
     {L"Data de modificação",
      L"Fecha de modificación",
      L"Date de modification",
      L"Änderungsdatum",
      L"Data modifica",
      L"Дата изменения",
      L"Değiştirilme Tarihi",
      L"Data modyfikacji",
      L"変更日",
      L"수정일",
      L"修改日期",
      L"修改日期"}},
    {L"Size",
     {L"Tamanho",
      L"Tamaño",
      L"Taille",
      L"Größe",
      L"Dimensione",
      L"Размер",
      L"Boyut",
      L"Rozmiar",
      L"サイズ",
      L"크기",
      L"大小",
      L"大小"}},
    {L"Ascending",
     {L"Crescente",
      L"Ascendente",
      L"Croissant",
      L"Aufsteigend",
      L"Crescente",
      L"По возрастанию",
      L"Artan",
      L"Rosnąco",
      L"昇順",
      L"오름차순",
      L"升序",
      L"遞增"}},
    {L"Descending",
     {L"Decrescente",
      L"Descendente",
      L"Décroissant",
      L"Absteigend",
      L"Decrescente",
      L"По убыванию",
      L"Azalan",
      L"Malejąco",
      L"降順",
      L"내림차순",
      L"降序",
      L"遞減"}},
    {L"Group By",
     {L"Agrupar por",
      L"Agrupar por",
      L"Grouper par",
      L"Gruppieren nach",
      L"Raggruppa per",
      L"Группировать по",
      L"Gruplama ölçütü",
      L"Grupuj według",
      L"グループ分け",
      L"그룹화 기준",
      L"分组依据",
      L"分組方式"}},
    {L"Sort By",
     {L"Ordenar por",
      L"Ordenar por",
      L"Trier par",
      L"Sortieren nach",
      L"Ordina per",
      L"Сортировать по",
      L"Sıralama ölçütü",
      L"Sortuj według",
      L"並べ替え",
      L"정렬 기준",
      L"排序方式",
      L"排序方式"}},
    {L"Cut",
     {L"Recortar",
      L"Cortar",
      L"Couper",
      L"Ausschneiden",
      L"Taglia",
      L"Вырезать",
      L"Kes",
      L"Wytnij",
      L"切り取り",
      L"잘라내기",
      L"剪切",
      L"剪下"}},
    {L"Paste",
     {L"Colar",
      L"Pegar",
      L"Coller",
      L"Einfügen",
      L"Incolla",
      L"Вставить",
      L"Yapıştır",
      L"Wklej",
      L"貼り付け",
      L"붙여넣기",
      L"粘贴",
      L"貼上"}},
    {L"Rename",
     {L"Renomear",
      L"Cambiar nombre",
      L"Renommer",
      L"Umbenennen",
      L"Rinomina",
      L"Переименовать",
      L"Yeniden adlandır",
      L"Zmień nazwę",
      L"名前の変更",
      L"이름 바꾸기",
      L"重命名",
      L"重新命名"}},
    {L"Hidden items",
     {L"Itens ocultos",
      L"Elementos ocultos",
      L"Éléments masqués",
      L"Ausgeblendete Elemente",
      L"Elementi nascosti",
      L"Скрытые элементы",
      L"Gizli öğeler",
      L"Ukryte elementy",
      L"隠しファイル",
      L"숨긴 항목",
      L"隐藏的项目",
      L"隱藏的項目"}},
    {L"File name extensions",
     {L"Extensões de nomes de arquivos",
      L"Extensiones de nombre de archivo",
      L"Extensions de noms de fichiers",
      L"Dateinamenerweiterungen",
      L"Estensioni nomi file",
      L"Расширения имен файлов",
      L"Dosya adı uzantıları",
      L"Rozszerzenia nazw plików",
      L"ファイル名拡張子",
      L"파일 확장명",
      L"文件扩展名",
      L"副檔名"}},
    {L"Icon size",
     {L"Tamanho dos ícones",
      L"Tamaño de iconos",
      L"Taille des icônes",
      L"Symbolgröße",
      L"Dimensione icone",
      L"Размер значков",
      L"Simge boyutu",
      L"Rozmiar ikon",
      L"アイコンのサイズ",
      L"아이콘 크기",
      L"图标大小",
      L"圖示大小"}},
    {L"Quick access",
     {L"Acesso rápido",
      L"Acceso rápido",
      L"Accès rapide",
      L"Schnellzugriff",
      L"Accesso rapido",
      L"Быстрый доступ",
      L"Hızlı erişim",
      L"Szybki dostęp",
      L"クイック アクセス",
      L"빠른 액세스",
      L"快速访问",
      L"快速存取"}},
    {L"Copy \u201C{0}\u201D as Pathname",
     {L"Copiar \u201C{0}\u201D como Nome de Caminho",
      L"Copiar \u201C{0}\u201D como ruta",
      L"Copier \u00AB {0} \u00BB comme chemin d\u2019accès",
      L"\u201E{0}\u201C als Pfadname kopieren",
      L"Copia \u201C{0}\u201D come percorso",
      L"Копировать путь к \u00AB{0}\u00BB",
      L"\u201C{0}\u201D yol adı olarak kopyala",
      L"Kopiuj \u201E{0}\u201D jako ścieżkę",
      L"\u201C{0}\u201D のパス名をコピー",
      L"\u2018{0}\u2019 경로 이름 복사",
      L"将\u201C{0}\u201D拷贝为路径名称",
      L"將\u300C{0}\u300D拷貝為路徑名稱"}},
    {L"Open",
     {L"Abrir",
      L"Abrir",
      L"Ouvrir",
      L"Öffnen",
      L"Apri",
      L"Открыть",
      L"Aç",
      L"Otwórz",
      L"開く",
      L"열기",
      L"打开",
      L"打開"}},
    {L"Tags",
     {L"Etiquetas",
      L"Etiquetas",
      L"Tags",
      L"Tags",
      L"Tag",
      L"Теги",
      L"Etiketler",
      L"Tagi",
      L"タグ",
      L"태그",
      L"标签",
      L"標籤"}},
    {L"Red",
     {L"Vermelho",
      L"Rojo",
      L"Rouge",
      L"Rot",
      L"Rosso",
      L"Красный",
      L"Kırmızı",
      L"Czerwony",
      L"レッド",
      L"빨간색",
      L"红色",
      L"紅色"}},
    {L"Orange",
     {L"Laranja",
      L"Naranja",
      L"Orange",
      L"Orange",
      L"Arancione",
      L"Оранжевый",
      L"Turuncu",
      L"Pomarańczowy",
      L"オレンジ",
      L"주황색",
      L"橙色",
      L"橙色"}},
    {L"Yellow",
     {L"Amarelo",
      L"Amarillo",
      L"Jaune",
      L"Gelb",
      L"Giallo",
      L"Желтый",
      L"Sarı",
      L"Żółty",
      L"イエロー",
      L"노란색",
      L"黄色",
      L"黃色"}},
    {L"Green",
     {L"Verde",
      L"Verde",
      L"Vert",
      L"Grün",
      L"Verde",
      L"Зеленый",
      L"Yeşil",
      L"Zielony",
      L"グリーン",
      L"초록색",
      L"绿色",
      L"綠色"}},
    {L"Blue",
     {L"Azul",
      L"Azul",
      L"Bleu",
      L"Blau",
      L"Blu",
      L"Синий",
      L"Mavi",
      L"Niebieski",
      L"ブルー",
      L"파란색",
      L"蓝色",
      L"藍色"}},
    {L"Purple",
     {L"Roxo",
      L"Morado",
      L"Violet",
      L"Lila",
      L"Viola",
      L"Фиолетовый",
      L"Mor",
      L"Fioletowy",
      L"パープル",
      L"보라색",
      L"紫色",
      L"紫色"}},
    {L"Gray",
     {L"Cinza",
      L"Gris",
      L"Gris",
      L"Grau",
      L"Grigio",
      L"Серый",
      L"Gri",
      L"Szary",
      L"グレイ",
      L"회색",
      L"灰色",
      L"灰色"}},
    {L"Remove All Tags",
     {L"Remover Todas as Etiquetas",
      L"Eliminar todas las etiquetas",
      L"Supprimer tous les tags",
      L"Alle Tags entfernen",
      L"Rimuovi tutti i tag",
      L"Удалить все теги",
      L"Tüm Etiketleri Kaldır",
      L"Usuń wszystkie tagi",
      L"すべてのタグを削除",
      L"모든 태그 제거",
      L"移除所有标签",
      L"移除所有標籤"}},
    {L"Open with {0}",
     {L"Abrir com {0}",
      L"Abrir con {0}",
      L"Ouvrir avec {0}",
      L"Öffnen mit {0}",
      L"Apri con {0}",
      L"Открыть в {0}",
      L"{0} ile aç",
      L"Otwórz w {0}",
      L"{0} で開く",
      L"{0}(으)로 열기",
      L"用 {0} 打开",
      L"以 {0} 打開"}},
    {L"Modified {0}",
     {L"Modificado em {0}",
      L"Modificado: {0}",
      L"Modifié : {0}",
      L"Geändert: {0}",
      L"Modificato: {0}",
      L"Изменен: {0}",
      L"Değiştirilme: {0}",
      L"Zmodyfikowano: {0}",
      L"変更日: {0}",
      L"수정일: {0}",
      L"修改日期：{0}",
      L"修改日期：{0}"}},
    {L"Add to Favorites",
     {L"Adicionar aos Favoritos",
      L"Añadir a Favoritos",
      L"Ajouter aux Favoris",
      L"Zu Favoriten hinzufügen",
      L"Aggiungi ai Preferiti",
      L"Добавить в избранное",
      L"Favorilere Ekle",
      L"Dodaj do Ulubionych",
      L"よく使う項目に追加",
      L"즐겨찾기에 추가",
      L"添加到个人收藏",
      L"加入喜好項目"}},
    {L"Remove from Favorites",
     {L"Remover dos Favoritos",
      L"Quitar de Favoritos",
      L"Supprimer des Favoris",
      L"Aus Favoriten entfernen",
      L"Rimuovi dai Preferiti",
      L"Удалить из избранного",
      L"Favorilerden Kaldır",
      L"Usuń z Ulubionych",
      L"よく使う項目から削除",
      L"즐겨찾기에서 제거",
      L"从个人收藏中移除",
      L"從喜好項目中移除"}},
    {L"Search Results in {0}",
     {L"Resultados da Busca em {0}",
      L"Resultados de búsqueda en {0}",
      L"Résultats de recherche dans {0}",
      L"Suchergebnisse in {0}",
      L"Risultati della ricerca in {0}",
      L"Результаты поиска в {0}",
      L"{0} içinde arama sonuçları",
      L"Wyniki wyszukiwania w {0}",
      L"{0} の検索結果",
      L"{0}의 검색 결과",
      L"“{0}”中的搜索结果",
      L"「{0}」中的搜尋結果"}},
    {L"Preview pane\tAlt+P",
     {L"Painel de visualização\tAlt+P",
      L"Panel de vista previa\tAlt+P",
      L"Volet de visualisation\tAlt+P",
      L"Vorschaufenster\tAlt+P",
      L"Riquadro di anteprima\tAlt+P",
      L"Область просмотра\tAlt+P",
      L"Önizleme bölmesi\tAlt+P",
      L"Okienko podglądu\tAlt+P",
      L"プレビュー ウィンドウ\tAlt+P",
      L"미리 보기 창\tAlt+P",
      L"预览窗格\tAlt+P",
      L"預覽窗格\tAlt+P"}},
    {L"Details pane\tAlt+Shift+P",
     {L"Painel de detalhes\tAlt+Shift+P",
      L"Panel de detalles\tAlt+Shift+P",
      L"Volet des détails\tAlt+Shift+P",
      L"Detailbereich\tAlt+Shift+P",
      L"Riquadro dei dettagli\tAlt+Shift+P",
      L"Область сведений\tAlt+Shift+P",
      L"Ayrıntılar bölmesi\tAlt+Shift+P",
      L"Okienko szczegółów\tAlt+Shift+P",
      L"詳細ウィンドウ\tAlt+Shift+P",
      L"세부 정보 창\tAlt+Shift+P",
      L"详细信息窗格\tAlt+Shift+P",
      L"詳細資料窗格\tAlt+Shift+P"}},
    {L"Close tab (Ctrl+W)",
     {L"Fechar aba (Ctrl+W)",
      L"Cerrar pestaña (Ctrl+W)",
      L"Fermer l’onglet (Ctrl+W)",
      L"Tab schließen (Ctrl+W)",
      L"Chiudi scheda (Ctrl+W)",
      L"Закрыть вкладку (Ctrl+W)",
      L"Sekmeyi kapat (Ctrl+W)",
      L"Zamknij kartę (Ctrl+W)",
      L"タブを閉じる (Ctrl+W)",
      L"탭 닫기 (Ctrl+W)",
      L"关闭标签页 (Ctrl+W)",
      L"關閉索引標籤 (Ctrl+W)"}},
    {L"New tab (Ctrl+T)",
     {L"Nova aba (Ctrl+T)",
      L"Nueva pestaña (Ctrl+T)",
      L"Nouvel onglet (Ctrl+T)",
      L"Neuer Tab (Ctrl+T)",
      L"Nuova scheda (Ctrl+T)",
      L"Новая вкладка (Ctrl+T)",
      L"Yeni sekme (Ctrl+T)",
      L"Nowa karta (Ctrl+T)",
      L"新しいタブ (Ctrl+T)",
      L"새 탭 (Ctrl+T)",
      L"新建标签页 (Ctrl+T)",
      L"新增索引標籤 (Ctrl+T)"}},
    {L"Close tab\tCtrl+W",
     {L"Fechar aba\tCtrl+W",
      L"Cerrar pestaña\tCtrl+W",
      L"Fermer l’onglet\tCtrl+W",
      L"Tab schließen\tCtrl+W",
      L"Chiudi scheda\tCtrl+W",
      L"Закрыть вкладку\tCtrl+W",
      L"Sekmeyi kapat\tCtrl+W",
      L"Zamknij kartę\tCtrl+W",
      L"タブを閉じる\tCtrl+W",
      L"탭 닫기\tCtrl+W",
      L"关闭标签页\tCtrl+W",
      L"關閉索引標籤\tCtrl+W"}},
    {L"New tab\tCtrl+T",
     {L"Nova aba\tCtrl+T",
      L"Nueva pestaña\tCtrl+T",
      L"Nouvel onglet\tCtrl+T",
      L"Neuer Tab\tCtrl+T",
      L"Nuova scheda\tCtrl+T",
      L"Новая вкладка\tCtrl+T",
      L"Yeni sekme\tCtrl+T",
      L"Nowa karta\tCtrl+T",
      L"新しいタブ\tCtrl+T",
      L"새 탭\tCtrl+T",
      L"新建标签页\tCtrl+T",
      L"新增索引標籤\tCtrl+T"}},
};
// ==TranslationsEnd==
// clang-format on

const size_t kTranslationCount = ARRAYSIZE(kTranslations);

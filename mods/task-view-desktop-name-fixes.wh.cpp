// ==WindhawkMod==
// @id              task-view-desktop-name-fixes
// @name            Better Virtual Desktop Names
// @name:pt-BR      Melhores nomes de áreas de trabalho virtuais
// @description     See more of your virtual desktop names in Task View (Win+Tab), with adaptive text fitting and longer names enabled by default.
// @description:pt-BR Veja mais dos nomes das áreas de trabalho no Win+Tab, com ajuste automático do texto e nomes mais longos por padrão.
// @version         3.0.11
// @author          Gabriel Eger
// @github          https://github.com/GabriielEger
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    amd64
// @compilerOptions -lruntimeobject -lole32 -loleaut32
// ==/WindhawkMod==
// SPDX-License-Identifier: GPL-3.0-only

// ==WindhawkModReadme==
/*
# Better Virtual Desktop Names

![Task View with adaptive desktop names](https://raw.githubusercontent.com/GabriielEger/better-virtual-desktop-names/main/Better%20Virtual%20Desktop%20Names%20Comparison%20%28official%20image%29.png)

*Illustrative comparison based on screenshots, with AI-assisted visual styling. / Comparação ilustrativa baseada em capturas de tela, com tratamento visual assistido por IA.*


**Give every virtual desktop a meaningful name — and see more of it in Task View (Win+Tab).**

Organize work, study and personal projects without squeezing their names into tiny labels. This mod
makes better use of the space Windows already provides and lets you enter longer desktop names by
default.

## What you get

- **Longer names from the start:** the rename field allows up to 256 character positions by default
  (adjustable up to 4,096, or unlimited input). Windows still decides which names can be saved.
- **More readable names:** automatically use available width, reduce the font gently or wrap text
  when needed. Short names keep their normal font size.
- **Full name on hover:** hover over a shortened name to see the full text when supported.
- **Easier renaming:** a wider editing field gives you more room to type and review your name.
- **Your choice of style:** six profiles, with an adaptive default that works without manual tuning.
- **Familiar Task View:** keeps the native Windows layout and leaves Alt+Tab window titles alone.

## Get started

1. Enable the mod in Windhawk on Windows 11 (x64).
2. Open Task View with **Win+Tab**. If it was already open or the mod is still starting, close and
   reopen it once initialization finishes.
3. Click a desktop name to rename it. Try names like `Project planning and research` or `Study —
   languages and notes`.

That's it. The adaptive profile and extended rename input are enabled by default for new installations.

## Make it yours

| Profile | What it does |
| --- | --- |
| Adaptive (default) | Uses available width, then gentle single-line reduction, wrapping at normal size, and finally wrapping with limited reduction. |
| Readability first | Favors wrapping at normal size. |
| Single line | Fits names on one line without wrapping. |
| Wrap at normal size | Wraps without reducing the font. |
| Width only | Uses more width without changing native typography. |
| Custom | Lets you choose the fitting behavior yourself. |

Open **Settings** to change the profile, text sizing, spacing, tooltip and rename options. You can
turn off longer names at any time or choose a finite input limit. A limit of 0 removes the rename
field’s input cap, not Windows' own validation. A native limit already greater than the configured
value is never reduced. Most characters use one position; some, such as emoji, use more (UTF-16
counting).

## Good to know

- Designed for native Windows 11 Task View on x64; unsupported builds may leave it inactive. No
  separate Taskbar Styler installation is needed. Avoid competing styling rules on the same
  desktop-name controls. CoverTabby's custom desktop gallery is not modified.
- Long names may still be rejected or shortened by Windows when saved. If a name cannot fit legibly,
  it may still show an ellipsis. The full-name tooltip is conditional on the available control and
  settings.
- Updating from an older local version? Existing saved settings can keep longer names switched off.
  Enable **Allow longer desktop names** in Settings if desired.
- Finish or cancel a long rename before reducing the limit or disabling the mod. Disable to return
  to the native appearance; if it does not fully return, save your work and restart Explorer.

No built-in telemetry or direct changes to stored desktop names.

---

## Português (Brasil)

**Dê nomes mais descritivos às suas áreas de trabalho e veja mais do texto na Visão de Tarefas (Win+Tab).**

Organize trabalho, estudos e projetos pessoais sem depender de nomes curtos demais. O mod aproveita
melhor o espaço disponível no Windows e permite digitar nomes mais longos desde a instalação.

### O que você ganha

- **Nomes mais longos por padrão:** digite até 256 caracteres comuns no campo de renomeação
  (ajustável até 4.096 ou entrada sem limite). O Windows continua decidindo quais nomes podem ser
  salvos.
- **Nomes mais legíveis:** aproveita a largura disponível e, quando necessário, reduz suavemente a
  fonte ou quebra o texto em linhas. Nomes curtos mantêm o tamanho normal da fonte.
- **Nome completo ao passar o mouse:** passe o mouse sobre um nome abreviado para ver o texto
  completo, quando suportado.
- **Renomeação mais confortável:** um campo mais largo facilita digitar e revisar o nome.
- **Seis estilos:** escolha a apresentação que preferir ou mantenha o modo adaptativo, sem precisar
  configurar nada.
- **A experiência familiar do Windows:** preserva o layout nativo e não altera títulos de janelas no Alt+Tab.

### Como usar

1. Ative o mod no Windhawk, no Windows 11 (x64).
2. Abra a Visão de Tarefas com **Win+Tab**. Se já estiver aberta ou o mod ainda estiver
   inicializando, feche e abra novamente após a inicialização.
3. Clique no nome de uma área de trabalho para renomeá-la. Experimente `Planejamento de projetos e
   pesquisa` ou `Estudos — idiomas e anotações`.

O perfil Adaptativo e a ampliação do limite de entrada já vêm ativos em novas instalações.

### Personalize do seu jeito

| Perfil | Resultado |
| --- | --- |
| Adaptativo (padrão) | Aproveita a largura, tenta redução suave em uma linha, quebra com fonte normal e depois quebra com redução limitada. |
| Legibilidade máxima | Prioriza a quebra com fonte normal. |
| Linha única | Ajusta o nome em uma linha, sem quebra. |
| Quebra com fonte normal | Divide o texto em linhas sem reduzir a fonte. |
| Somente largura | Amplia o espaço sem alterar a tipografia nativa. |
| Personalizado | Permite escolher individualmente os ajustes. |

Abra **Configurações** para alterar perfil, fonte, espaçamento, dica de nome completo e renomeação.
É possível desativar os nomes longos ou definir um limite finito. O valor 0 remove o limite do
campo, não a validação do Windows. Um limite nativo que já seja maior que o configurado nunca é
reduzido. A maioria dos caracteres ocupa uma posição; alguns, como emojis, ocupam mais de uma
(contagem UTF-16).

### Informações úteis

- Feito para a Visão de Tarefas nativa do Windows 11 x64; builds incompatíveis podem manter o mod
  inativo. Não depende do Taskbar Styler. Evite regras concorrentes nos mesmos nomes. A galeria
  personalizada do CoverTabby não é modificada.
- O Windows ainda pode rejeitar ou encurtar um nome ao salvar. Quando não houver espaço suficiente,
  as reticências podem permanecer. A dica de nome completo depende do controle e das configurações.
- Ao atualizar uma versão local anterior, as preferências salvas podem manter os nomes longos
  desativados. Se desejar, ative **Permitir nomes mais longos** nas configurações.
- Conclua ou cancele uma renomeação longa antes de reduzir o limite ou desativar o mod. Desative
  para voltar à aparência nativa; caso não retorne completamente, salve o trabalho e reinicie o
  Explorer.

Sem telemetria própria ou alterações diretas nos nomes armazenados.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tv3Profile: adaptive
  $name: Fitting profile
  $name:pt-BR: Perfil de dimensionamento
  $description: Presets use the full safe width. Custom enables individual width and stage switches.
  $description:pt-BR: Perfis prontos usam toda a largura segura. Personalizado libera largura e etapas individuais.
  $options:
    - adaptive: Adaptive (default)
    - readability: Readability first
    - single: Single line
    - wrap: Wrap at normal size
    - width: Width only (preserve native typography)
    - custom: Custom
  $options:pt-BR:
    - adaptive: Adaptativo (padrão)
    - readability: Legibilidade máxima
    - single: Linha única
    - wrap: Quebra com fonte normal
    - width: Somente largura (preserva tipografia nativa)
    - custom: Personalizado
- tv3CustomLimits: false
  $name: Override preset shrink limits
  $name:pt-BR: Personalizar limites de redução dos perfis
  $description: Use the reduction percentages and minimum font below instead of preset limits. Custom always uses these values.
  $description:pt-BR: Usa os percentuais e a fonte mínima abaixo em vez dos limites dos perfis. Personalizado sempre usa esses valores.
  #! $hideIf: {tv3Profile: custom}
- tv3General:
  - ExpandWidth: true
    $name: Expand display name width (Custom profile)
    $name:pt-BR: Expandir largura do nome (perfil Personalizado)
    #! $showIf: {tv3Profile: custom}
  - WidthPercent: 100
    $name: Safe width (%; Custom profile)
    $name:pt-BR: Largura útil (%; perfil Personalizado)
    #! $min: 25
    #! $max: 100
    #! $showIf: {tv3Profile: custom}
  - PreserveNativeLeft: true
    $name: Preserve native left margin
    $name:pt-BR: Preservar margem esquerda original
    $description: Keeps the Windows alignment for all profiles and the rename field. Disable only to use the custom left margin below.
    $description:pt-BR: Mantém o alinhamento do Windows em todos os perfis e no campo de edição. Desative apenas para usar a margem personalizada abaixo.
  - LeftMargin: 4
    $name: Custom left margin (DIP)
    $name:pt-BR: Margem esquerda personalizada (DIP)
    #! $min: 0
    #! $max: 24
    #! $showIf: {PreserveNativeLeft: false}
  - RightGap: 2
    $name: Gap before close button (DIP)
    $name:pt-BR: Folga antes do botão fechar (DIP)
    #! $min: 0
    #! $max: 16
  - CloseReserve: 32
    $name: Minimum close-button reserve (DIP)
    $name:pt-BR: Reserva mínima para fechar (DIP)
    #! $min: 16
    #! $max: 80
  - AutoReserve: true
    $name: Measure close button when available
    $name:pt-BR: Medir botão fechar quando disponível
  - ExplicitWidth: false
    $name: Force explicit width instead of stretch
    $name:pt-BR: Forçar largura explícita em vez de esticar
  $name: Layout
  $name:pt-BR: Layout
- tv3Text:
  - NormalFont: "0"
    $name: Normal font (DIP; 0 = original)
    $name:pt-BR: Fonte normal (DIP; 0 = original)
    $description: 0 uses the native size. An explicit size is ignored when it does not fit the native row.
    $description:pt-BR: 0 usa a fonte original. Um tamanho explícito é ignorado quando não cabe na linha nativa.
    #! $float: true
    #! $min: 0
    #! $max: 32
    #! $hideIf: {tv3Profile: width}
  - SingleShrink: true
    $name: Fit on one line (Custom)
    $name:pt-BR: Ajustar em uma linha (Personalizado)
    #! $showIf: {tv3Profile: custom}
  - SingleReduction: "10"
    $name: Single-line reduction (%)
    $name:pt-BR: Redução em linha única (%)
    $description: Applies to Custom and to presets when preset limits are overridden.
    $description:pt-BR: Aplica-se a Personalizado e aos perfis prontos quando os limites forem personalizados.
    #! $float: true
    #! $min: 0
    #! $max: 40
  - Wrap: true
    $name: Wrap at normal font size (Custom)
    $name:pt-BR: Quebrar com fonte original (Personalizado)
    #! $showIf: {tv3Profile: custom}
  - WrapShrink: true
    $name: Wrap and gently reduce text (Custom)
    $name:pt-BR: Quebrar e reduzir texto (Personalizado)
    $description: Allows wrapping and only reduces the font if necessary, even when stage 3 is disabled.
    $description:pt-BR: Permite quebra e só reduz a fonte se necessário, mesmo quando a etapa 3 está desativada.
    #! $showIf: {tv3Profile: custom}
  - WrapReduction: "15"
    $name: Wrapped reduction (%)
    $name:pt-BR: Redução com quebra (%)
    $description: Applies to Custom and to presets when preset limits are overridden.
    $description:pt-BR: Aplica-se a Personalizado e aos perfis prontos quando os limites forem personalizados.
    #! $float: true
    #! $min: 0
    #! $max: 40
  - MinFont: "11"
    $name: Minimum font (DIP)
    $name:pt-BR: Fonte mínima (DIP)
    $description: Applies to Custom and to presets when preset limits are overridden. Never enlarges a smaller native font.
    $description:pt-BR: Aplica-se a Personalizado e aos perfis prontos quando os limites forem personalizados. Nunca aumenta uma fonte nativa menor.
    #! $float: true
    #! $min: 6
    #! $max: 32
  - Step: "0.25"
    $name: Font decrement (DIP)
    $name:pt-BR: Passo de redução (DIP)
    #! $float: true
    #! $min: 0.25
    #! $max: 2
  - MaxLines: 2
    $name: Maximum lines (1 to 3; subject to native row height)
    $name:pt-BR: Máximo de linhas (1 a 3; limitado pela altura nativa)
    #! $min: 1
    #! $max: 3
    #! $hideIf: {tv3Profile: width}
  - LineHeightPercent: 115
    $name: Line height (% of font size)
    $name:pt-BR: Altura de linha (% da fonte)
    #! $min: 100
    #! $max: 160
  - HeightCap: 28
    $name: Maximum title height (DIP; 0 = native row)
    $name:pt-BR: Altura máxima do título (DIP; 0 = linha nativa)
    #! $min: 0
    #! $max: 96
  - Tooltip: true
    $name: Show full name when text cannot fit
    $name:pt-BR: Mostrar nome completo quando não couber
    #! $hideIf: {tv3Profile: width}
  $name: Text appearance
  $name:pt-BR: Aparência do texto
- tv3Editor:
  - ExtendLimit: true
    $name: Allow longer desktop names
    $name:pt-BR: Permitir nomes mais longos
    $description: Enabled by default for new installations. Gives you more room to type a name; Windows may still reject or shorten it when saving.
    $description:pt-BR: Ativo por padrão em novas instalações. Dá mais espaço para digitar; o Windows ainda pode rejeitar ou encurtar o nome ao salvar.
  - NameLimit: 256
    $name: Extended input limit (0 = unlimited input; 1–4096)
    $name:pt-BR: Limite ampliado (0 = entrada sem limite; 1–4096)
    $description: Defaults to 256 UTF-16 units. Never reduces the native limit. Zero removes the input cap, not Windows validation.
    $description:pt-BR: O padrão é 256 unidades UTF-16. Nunca reduz o limite nativo. Zero remove o limite do campo, não a validação do Windows.
    #! $min: 0
    #! $max: 4096
    #! $showIf: {ExtendLimit: true}
  - Expand: true
    $name: Expand rename field
    $name:pt-BR: Expandir campo de renomeação
  - Shrink: false
    $name: Allow single-line shrink while editing
    $name:pt-BR: Permitir redução em uma linha durante edição
  - Reduction: "12.5"
    $name: Editor reduction (%)
    $name:pt-BR: Redução no editor (%)
    #! $float: true
    #! $min: 0
    #! $max: 40
    #! $showIf: {Shrink: true}
  $name: Renaming
  $name:pt-BR: Renomeação
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <objidl.h>
#include <windhawk_utils.h>
#include <winstring.h>
#include <array>
#include <atomic>
#include <cwchar>
#include <functional>
#include <iterator>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <vector>
#include <type_traits>
#include <winrt/base.h>
#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Data.h>


// Pure policy module. Inlined by build.py for Windhawk's single-file compiler.
#ifndef TV3_FIT_ENGINE_HPP
#define TV3_FIT_ENGINE_HPP
#include <algorithm>
#include <cmath>
#include <limits>
namespace tv3fit {
enum class Stage { Normal = 1, SingleShrink, WrapNormal, WrapShrink, Overflow };
struct Policy {
    bool singleShrink = true, wrap = true, wrapShrink = true;
    int maxLines = 2;
    double singlePercent = 12.5, wrapPercent = 20.0, minimum = 9.0, step = .25;
};
struct Result {
    Stage stage;
    double font;
    int lines;
    bool wrap;
    bool overflow;
};
inline double clamp(double n, double lo, double hi) {
    return std::min(hi, std::max(lo, n));
}
// Single-line fitting is a horizontal decision: native vertical geometry is
// retained. Wrapping must fit both the complete text and the row/line budget.
inline bool MeasuredFits(double measuredWidth,
                         double measuredHeight,
                         double width,
                         double height,
                         double lineLimit,
                         bool wrap) {
    return std::isfinite(measuredWidth) && std::isfinite(measuredHeight) &&
           measuredWidth <= width + .1 &&
           (!wrap || measuredHeight <= std::min(height, lineLimit) + .1);
}
// Fit is a callback: bool(font, line limit, wrap). It must measure untruncated text.
// Test every descending step (rather than assuming monotonic wrap geometry),
// including the exact configured floor. At most 512 probes per shrink stage.
template <class Fit>
Result Choose(double normal, Policy p, Fit fits) {
    if (!std::isfinite(normal) || normal <= 0)
        normal = 12;
    p.maxLines = std::clamp(p.maxLines, 1, 3);
    p.step = clamp(p.step, .25, 2);
    auto floorFor = [&](double percent) {
        return std::min(normal,
                        std::max(clamp(p.minimum, 4, 72),
                                 normal * (1 - clamp(percent, 0, 50) / 100)));
    };
    const double singleFloor = floorFor(p.singlePercent),
                 wrapFloor = floorFor(p.wrapPercent);
    if (fits(normal, 1, false))
        return {Stage::Normal, normal, 1, false, false};
    auto shrink = [&](double floor, int lines, bool wrap,
                      Stage stage) -> Result {
        double f = normal;
        for (int i = 0; i < 512 && f > floor + 1e-7; ++i) {
            f = std::max(floor, normal - (i + 1) * p.step);
            if (fits(f, lines, wrap))
                return {stage, f, lines, wrap, false};
        }
        return {Stage::Overflow, floor, lines, wrap, true};
    };
    if (p.singleShrink && singleFloor < normal) {
        auto candidate = shrink(singleFloor, 1, false, Stage::SingleShrink);
        if (!candidate.overflow)
            return candidate;
    }
    if (p.maxLines > 1 && p.wrap) {
        // Crucial: restart at normal size, never carry the single-line reduction over.
        if (fits(normal, p.maxLines, true))
            return {Stage::WrapNormal, normal, p.maxLines, true, false};
    }
    if (p.maxLines > 1 && p.wrapShrink) {
        if (!p.wrap && fits(normal, p.maxLines, true))
            return {Stage::WrapNormal, normal, p.maxLines, true, false};
        if (wrapFloor < normal) {
            auto candidate =
                shrink(wrapFloor, p.maxLines, true, Stage::WrapShrink);
            if (!candidate.overflow)
                return candidate;
        }
    }
    // A reduction is only justified when it makes the entire name fit.
    // Otherwise keep normal size and allow ellipsis/tooltip. Wrapping remains
    // available only if the profile permits a wrapping stage.
    const bool overflowWrap = p.maxLines > 1 && (p.wrap || p.wrapShrink);
    return {Stage::Overflow, normal, overflowWrap ? p.maxLines : 1,
            overflowWrap, true};
}
}  // namespace tv3fit
#endif


#ifndef TV3_PROFILES_HPP
#define TV3_PROFILES_HPP
namespace tv3fit {
enum class Profile {
    Adaptive,
    Readability,
    SingleLine,
    WrapOriginal,
    WidthOnly,
    Custom
};
inline Policy ProfilePolicy(Profile mode, Policy p, bool customLimits) {
    if (mode == Profile::Custom)
        return p;
    p.singleShrink = mode == Profile::Adaptive || mode == Profile::SingleLine;
    p.wrap = mode == Profile::Adaptive || mode == Profile::Readability ||
             mode == Profile::WrapOriginal;
    p.wrapShrink = mode == Profile::Adaptive || mode == Profile::Readability;
    if (!customLimits) {
        p.singlePercent = 10.;
        p.wrapPercent = mode == Profile::Readability ? 10. : 15.;
        p.minimum = 11.;
    }
    return p;
}
}  // namespace tv3fit
#endif


// Pure, testable native-slot budget. Never use post-application label width.
#ifndef TV3_STABLE_POLICY_HPP
#define TV3_STABLE_POLICY_HPP
#include <algorithm>
#include <cmath>
#include <optional>
namespace tv3stable {
struct Budget {
    double width, height, right;
};
inline double LeftMargin(double native,
                         double custom,
                         bool expand,
                         bool preserve) {
    return expand && !preserve ? custom : native;
}
// Extend only into contiguous columns proved vacant in the title row.
inline int ExtendSpan(int start,
                      int span,
                      int count,
                      unsigned long long blocked) {
    if (start < 0 || start >= count || count > 64 || span < 1)
        return span;
    if (span > count - start)
        return span;
    while (start + span < count && !(blocked & (1ULL << (start + span))))
        ++span;
    return span;
}
inline std::optional<Budget> Slot(double cell,
                                  double row,
                                  double left,
                                  double right,
                                  double top,
                                  double bottom,
                                  double fraction,
                                  double cap) {
    if (!std::isfinite(cell) || !std::isfinite(row) || !std::isfinite(left) ||
        !std::isfinite(right) || !std::isfinite(top) ||
        !std::isfinite(bottom) || !std::isfinite(fraction) ||
        !std::isfinite(cap))
        return {};
    if (cell <= 0 || row <= 0 || left < 0 || right < 0 || top < 0 ||
        bottom < 0 || fraction <= 0 || fraction > 1 || cap < 0)
        return {};
    auto w = std::floor((cell - left - right) * fraction * 4) / 4;
    auto h = std::floor((cap > 0 ? std::min(row - top - bottom, cap)
                                 : row - top - bottom) *
                        4) /
             4;
    if (w < 4 || h < 4)
        return {};
    return Budget{w, h, right};
}
// Bounded requests. A completed control stays idle until a new explicit event.
struct Request {
    bool pending = true;
    unsigned long long expires = 0;
    void Start(unsigned long long now) {
        pending = true;
        expires = now + 1800;
    }
    bool Active(unsigned long long now) {
        if (pending && now >= expires)
            pending = false;
        return pending;
    }
    void Complete() { pending = false; }
};
}  // namespace tv3stable
#endif


// Pure, extension-only policy. 0 is the XAML unlimited sentinel.
namespace tv3rename {
constexpr int Extend(int native, int requested) noexcept {
    if (native <= 0 || requested < 0 || requested > 4096)
        return native;
    return requested == 0 || requested > native ? requested : native;
}
}  // namespace tv3rename


#ifndef TV3_HARDENING_POLICY_HPP
#define TV3_HARDENING_POLICY_HPP
#include <atomic>
namespace tv3hardening {
enum class BootstrapAction { Wait, RejectProcess, Resolve, Stop };
constexpr BootstrapAction DecideBootstrap(bool stopping,
                                          unsigned shellPid,
                                          unsigned ownPid,
                                          bool xaml,
                                          bool host) noexcept {
    if (stopping)
        return BootstrapAction::Stop;
    if (!shellPid)
        return BootstrapAction::Wait;
    if (shellPid != ownPid)
        return BootstrapAction::RejectProcess;
    return xaml && host ? BootstrapAction::Resolve : BootstrapAction::Wait;
}
constexpr bool CanActivate(unsigned discovery, unsigned host) noexcept {
    return discovery != 0 && host != 0;
}
enum class RestoreAction { Restore, Relinquish, Retry };
constexpr RestoreAction DecideRestore(bool contested,
                                      bool hasMatcher,
                                      bool bound,
                                      bool matches,
                                      bool readable) noexcept {
    if (contested || !hasMatcher || bound)
        return RestoreAction::Relinquish;
    if (!readable)
        return RestoreAction::Retry;
    return matches ? RestoreAction::Restore : RestoreAction::Relinquish;
}
// Close and acquire are a single atomic transaction. No work can enter after
// Close, and state cannot be destroyed while a previously acquired lease lives.
class WorkGate {
    static constexpr unsigned Closed = 1u << 31;
    std::atomic<unsigned> state{0};

   public:
    bool Enter() noexcept {
        auto current = state.load();
        while (!(current & Closed) && current < Closed - 1) {
            if (state.compare_exchange_weak(current, current + 1))
                return true;
        }
        return false;
    }
    void Leave() noexcept { state.fetch_sub(1); }
    void Close() noexcept { state.fetch_or(Closed); }
    bool Idle() const noexcept { return (state.load() & ~Closed) == 0; }
};
}  // namespace tv3hardening
#endif


#ifndef TV3_REFINEMENT_POLICY_HPP
#define TV3_REFINEMENT_POLICY_HPP
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
namespace tv3refine {
constexpr size_t maxText = 4096;
constexpr size_t cacheUnits = 65536;
constexpr size_t cacheEntries = 256;
inline double Decimal(const wchar_t* raw,
                      double fallback,
                      double low,
                      double high) noexcept {
    if (!raw)
        return fallback;
    double value = 0., scale = 1.;
    bool sep = false, digit = false;
    auto p = raw;
    size_t count = 0;
    while (*p == L' ' || *p == L'\t') {
        if (++count > 128)
            return fallback;
        ++p;
    }
    for (; *p; ++p) {
        if (++count > 128)
            return fallback;
        if (*p >= L'0' && *p <= L'9') {
            digit = true;
            if (sep) {
                scale *= .1;
                value += (*p - L'0') * scale;
            } else
                value = value * 10 + (*p - L'0');
            if (!std::isfinite(value))
                return fallback;
        } else if ((*p == L'.' || *p == L',') && !sep)
            sep = true;
        else if (*p == L' ' || *p == L'\t') {
            while (*p == L' ' || *p == L'\t') {
                if (++count > 128)
                    return fallback;
                ++p;
            }
            if (*p)
                return fallback;
            break;
        } else
            return fallback;
    }
    return digit ? std::clamp(value, low, high) : fallback;
}
struct Environment {
    const void* root{};
    const void* grid{};
    const void* card{};
    double width{}, height{}, dpi{};
    bool Valid() const noexcept {
        return root && grid && card && std::isfinite(width) &&
               std::isfinite(height) && std::isfinite(dpi) && width > 0 &&
               height > 0 && dpi > 0;
    }
    bool Same(Environment const& o) const noexcept {
        return root == o.root && grid == o.grid && card == o.card &&
               std::abs(width - o.width) < 1. &&
               std::abs(height - o.height) < 1. && std::abs(dpi - o.dpi) < .001;
    }
};
// Observe only during a bounded request. Never use fitted label dimensions.
struct EnvironmentChange {
    std::optional<Environment> pending;
    unsigned long long since{};
    bool Confirm(Environment const& original,
                 Environment const& current,
                 unsigned long long now) noexcept {
        if (!current.Valid() || original.Same(current)) {
            pending.reset();
            return false;
        }
        if (!pending || !pending->Same(current)) {
            pending = current;
            since = now;
            return false;
        }
        return now - since >= 100;
    }
};
struct DiscoveryRetry {
    unsigned epoch{}, attempts{};
    unsigned long long last{};
    bool Allow(unsigned current, unsigned long long now) noexcept {
        if (epoch != current) {
            epoch = current;
            attempts = 0;
            last = 0;
        }
        if (attempts >= 3 || (attempts && now - last < 250))
            return false;
        ++attempts;
        last = now;
        return true;
    }
};
constexpr bool SafeRestoreLimit(int original,
                                size_t units,
                                bool focused) noexcept {
    return !focused || original <= 0 || units <= static_cast<size_t>(original);
}
constexpr bool VerifyCurrent(unsigned applied,
                             unsigned current,
                             bool textEqual) noexcept {
    return applied == current && textEqual;
}
// Two positive readbacks at separate ticks avoid reacting to one transient
// layout pass. A failed shrink is not worth keeping; fallback is terminal.
struct TrimConfirmation {
    unsigned revision{};
    bool pending{};
    bool Confirm(unsigned current, bool trimmed, bool shrunk) noexcept {
        if (!trimmed || !shrunk) {
            pending = false;
            return false;
        }
        if (!pending || revision != current) {
            revision = current;
            pending = true;
            return false;
        }
        pending = false;
        return true;
    }
};
constexpr bool CanCache(size_t units) noexcept {
    return units <= maxText;
}
}  // namespace tv3refine
#endif


// Layout controller: all XAML objects are accessed on their owning UI thread.
namespace tv3 {
namespace x = winrt::Windows::UI::Xaml;
namespace c = x::Controls;
namespace m = x::Media;
namespace f = winrt::Windows::Foundation;
using tv3fit::Policy;
using tv3fit::Result;


struct Config {
    bool expand, autoReserve, explicitWidth, editorExpand, editorShrink,
        tooltip, nativeLeft, widthOnly;
    bool extendRenameLimit;
    int renameLimit;
    double percent, left, gap, reserve, normal, lineFactor, heightCap,
        editorPercent;
    Policy policy;
};
static int Read(PCWSTR key, int low, int high) {
    return std::clamp(Wh_GetIntSetting(key), low, high);
}
// Decimal settings accept both Portuguese comma and English dot, without
// depending on the Explorer process locale. Invalid input uses its default.
static double Decimal(PCWSTR key, double fallback, double low, double high) {
    PCWSTR raw = Wh_GetStringSetting(key);
    if (!raw)
        return fallback;
    auto value = tv3refine::Decimal(raw, fallback, low, high);
    Wh_FreeStringSetting(raw);
    return value;
}
static Config ReadConfig() {
    Config a{};
    a.expand = Wh_GetIntSetting(L"tv3General.ExpandWidth") != 0;
    a.autoReserve = Wh_GetIntSetting(L"tv3General.AutoReserve") != 0;
    a.explicitWidth = Wh_GetIntSetting(L"tv3General.ExplicitWidth") != 0;
    a.percent = Read(L"tv3General.WidthPercent", 25, 100) / 100.;
    a.nativeLeft = Wh_GetIntSetting(L"tv3General.PreserveNativeLeft") != 0;
    a.left = Read(L"tv3General.LeftMargin", 0, 24);
    a.gap = Read(L"tv3General.RightGap", 0, 16);
    a.reserve = Read(L"tv3General.CloseReserve", 16, 80);
    a.normal = Decimal(L"tv3Text.NormalFont", 0, 0, 32);
    if (a.normal > 0)
        a.normal = std::max(8., a.normal);
    a.policy.singleShrink = Wh_GetIntSetting(L"tv3Text.SingleShrink") != 0;
    a.policy.wrap = Wh_GetIntSetting(L"tv3Text.Wrap") != 0;
    a.policy.wrapShrink = Wh_GetIntSetting(L"tv3Text.WrapShrink") != 0;
    a.policy.singlePercent = Decimal(L"tv3Text.SingleReduction", 10, 0, 40);
    a.policy.wrapPercent = Decimal(L"tv3Text.WrapReduction", 15, 0, 40);
    a.policy.minimum = Decimal(L"tv3Text.MinFont", 11, 6, 32);
    a.policy.step = Decimal(L"tv3Text.Step", .25, .25, 2);
    a.policy.maxLines = Read(L"tv3Text.MaxLines", 1, 3);
    a.lineFactor = Read(L"tv3Text.LineHeightPercent", 100, 160) / 100.;
    a.heightCap = Read(L"tv3Text.HeightCap", 0, 96);
    a.tooltip = Wh_GetIntSetting(L"tv3Text.Tooltip") != 0;
    a.editorExpand = Wh_GetIntSetting(L"tv3Editor.Expand") != 0;
    a.editorShrink = Wh_GetIntSetting(L"tv3Editor.Shrink") != 0;
    a.extendRenameLimit = Wh_GetIntSetting(L"tv3Editor.ExtendLimit") != 0;
    a.renameLimit = Read(L"tv3Editor.NameLimit", 0, 4096);
    a.editorPercent = Decimal(L"tv3Editor.Reduction", 12.5, 0, 40);
    auto mode = tv3fit::Profile::Adaptive;
    auto profile = Wh_GetStringSetting(L"tv3Profile");
    if (profile) {
        if (wcscmp(profile, L"readability") == 0)
            mode = tv3fit::Profile::Readability;
        else if (wcscmp(profile, L"single") == 0)
            mode = tv3fit::Profile::SingleLine;
        else if (wcscmp(profile, L"wrap") == 0)
            mode = tv3fit::Profile::WrapOriginal;
        else if (wcscmp(profile, L"width") == 0)
            mode = tv3fit::Profile::WidthOnly;
        else if (wcscmp(profile, L"custom") == 0)
            mode = tv3fit::Profile::Custom;
        Wh_FreeStringSetting(profile);
    }
    a.widthOnly = mode == tv3fit::Profile::WidthOnly;
    if (a.widthOnly)
        a.normal = 0.;
    a.policy = tv3fit::ProfilePolicy(mode, a.policy,
                                     Wh_GetIntSetting(L"tv3CustomLimits") != 0);
    if (mode != tv3fit::Profile::Custom) {
        a.expand = true;
        a.percent = 1.;
    }
    return a;
}


static constexpr double eps = .25;
static bool Near(double a, double b) {
    return (std::isnan(a) && std::isnan(b)) || a == b ||
           (std::isfinite(a) && std::isfinite(b) && std::abs(a - b) < eps);
}
static double Q(double a) {
    return std::floor(a * 4.) / 4.;
}
static c::Grid FindGrid(x::FrameworkElement const& element) {
    auto grid = m::VisualTreeHelper::GetParent(element).try_as<c::Grid>();
    if (!grid || grid.Name() != L"MainGrid")
        return nullptr;
    auto card = m::VisualTreeHelper::GetParent(grid);
    if (!card || winrt::get_class_name(card) !=
                     L"WindowsInternal.ComposableShell.Experiences.Switcher."
                     L"VirtualDesktopElementThemed")
        return nullptr;
    return grid;
}
struct Geometry {
    double width, height, singleHeight, reserve, left, right, cell, row;
    int span, originalSpan;
    bool explicitSafe;
    bool Same(Geometry const& o) const {
        return Near(width, o.width) && Near(height, o.height) &&
               Near(singleHeight, o.singleHeight) && Near(left, o.left) &&
               Near(right, o.right) && Near(cell, o.cell) && Near(row, o.row) &&
               span == o.span && originalSpan == o.originalSpan &&
               explicitSafe == o.explicitSafe;
    }
};
// Only called before any writes to this control. Cell/row geometry must be
// sampled from the native layout, not from the fitted text's ActualWidth.
static std::optional<Geometry> GetGeometry(c::Grid const& grid,
                                           x::FrameworkElement const& e,
                                           Config const& cfg,
                                           x::Thickness const& margin,
                                           bool expand) {
    double gw = grid.ActualWidth();
    if (!std::isfinite(gw) || gw < 4)
        return {};
    auto card =
        m::VisualTreeHelper::GetParent(grid).try_as<x::FrameworkElement>();
    if (!card || !std::isfinite(card.ActualWidth()) || card.ActualWidth() < 4)
        return {};
    gw = std::min(gw, card.ActualWidth());
    auto cols = grid.ColumnDefinitions();
    int count = static_cast<int>(cols.Size());
    int col = c::Grid::GetColumn(e),
        span = std::max(1, c::Grid::GetColumnSpan(e));
    if (col < 0 || count > 64 || (count && col >= count))
        return {};
    const int originalSpan = span;
    if (expand && (margin.Left < 0 || margin.Right < 0 || margin.Top < 0 ||
                   margin.Bottom < 0 ||
                   e.FlowDirection() != x::FlowDirection::LeftToRight))
        return {};  // unsupported coordinate system: leave native layout untouched
    bool explicitSafe = count > 0;
    for (int i = col; i < count && i - col < span; ++i)
        if (cols.GetAt(i).Width().GridUnitType == x::GridUnitType::Auto)
            explicitSafe = false;  // fall back to stretch in Auto cells

    int row = c::Grid::GetRow(e);
    // Do not cross a sibling in the title row, including a hidden close button.
    // An Auto column is not a fixed budget and must not be added to the span.
    if (expand && count > 1 && span <= count - col &&
        c::Grid::GetRowSpan(e) == 1) {
        unsigned long long blocked = 0;
        bool originalAuto = false;
        for (int i = 0; i < count; ++i)
            if (cols.GetAt(i).Width().GridUnitType == x::GridUnitType::Auto) {
                blocked |= 1ULL << i;
                if (i >= col && i - col < span)
                    originalAuto = true;
            }
        for (int i = 0, n = m::VisualTreeHelper::GetChildrenCount(grid);
             i < n && i < 64; ++i) {
            auto child = m::VisualTreeHelper::GetChild(grid, i)
                             .try_as<x::FrameworkElement>();
            if (!child || child == e)
                continue;
            auto name = child.Name();
            if (name == L"VirtualDesktopNameBlock" ||
                name == L"VirtualDesktopCustomNameBlock")
                continue;
            int cr = c::Grid::GetRow(child),
                rs = std::max(1, c::Grid::GetRowSpan(child));
            if (row < cr || row - cr >= rs)
                continue;
            int cc = c::Grid::GetColumn(child),
                cs = std::max(1, c::Grid::GetColumnSpan(child));
            for (int j = 0; j < count; ++j)
                if (j >= cc && j - cc < cs)
                    blocked |= 1ULL << j;
        }
        if (!originalAuto && m::VisualTreeHelper::GetChildrenCount(grid) <= 64)
            span = tv3stable::ExtendSpan(col, span, count, blocked);
    }
    double cell = gw, cellStart = 0;
    if (count) {
        cell = 0;
        for (int i = 0; i < count; ++i) {
            double w = cols.GetAt(i).ActualWidth();
            if (!std::isfinite(w) || w < 0)
                return {};
            if (i < col)
                cellStart += w;
            else if (i - col < span)
                cell += w;
        }
        cell = std::min(cell, gw - cellStart);
    }
    // The thumbnail is an independent sibling; cap the full-row budget by
    // its allocated width plus native margins when available. Never edit it.
    double reserve = cfg.reserve;
    bool separateClose = false;
    std::optional<double> closeLeft;
    for (int i = 0, n = m::VisualTreeHelper::GetChildrenCount(grid);
         i < n && i < 64; ++i) {
        auto child = m::VisualTreeHelper::GetChild(grid, i)
                         .try_as<x::FrameworkElement>();
        if (!child)
            continue;
        auto name = child.Name();
        auto cm = child.Margin();
        if (name == L"ThumbnailButtonElement" &&
            c::Grid::GetColumn(child) == 0 &&
            (!count || c::Grid::GetColumnSpan(child) >= count)) {
            double tw = child.ActualWidth() + std::max(0., cm.Left) +
                        std::max(0., cm.Right);
            if (std::isfinite(tw) && tw > 4 && tw < gw)
                cell = std::min(cell, tw - cellStart);
        }
        if (name == L"VirtualDesktopElementCloseButton") {
            int cc = c::Grid::GetColumn(child),
                cs = std::max(1, c::Grid::GetColumnSpan(child));
            separateClose = count > 1 && (cc >= col + span || cc + cs <= col);
            if (cfg.autoReserve) {
                // Bounds can cross column edges with a template/transform. Use
                // only a finite, visible, right-side rectangle; retain native
                // reserve when this measurement is unavailable (e.g. hover).
                try {
                    if (child.Visibility() == x::Visibility::Visible &&
                        child.ActualWidth() > 0 && child.ActualHeight() > 0) {
                        auto bounds =
                            child.TransformToVisual(grid).TransformBounds(
                                f::Rect{
                                    0, 0,
                                    static_cast<float>(child.ActualWidth()),
                                    static_cast<float>(child.ActualHeight())});
                        if (std::isfinite(bounds.X) &&
                            std::isfinite(bounds.Width) && bounds.Width > 0 &&
                            bounds.X > cellStart + 4 && bounds.X < gw)
                            closeLeft = bounds.X;
                    }
                } catch (...) { /* column reservation remains the fallback */
                }
                double bw = std::max(child.ActualWidth(), child.MinWidth());
                if (std::isfinite(child.Width()))
                    bw = std::max(bw, child.Width());
                bw += std::max(0., cm.Left) + std::max(0., cm.Right);
                if (std::isfinite(bw) && bw > 0 && bw < gw / 2)
                    reserve = std::max(reserve, bw);
            }
        }
    }
    if (!separateClose && expand && closeLeft)
        reserve = std::max(reserve, cellStart + cell - *closeLeft);
    if (separateClose) {
        if (expand && closeLeft)
            cell = std::min(cell, *closeLeft - cellStart);
        // Separate columns already reserve their allocated width. If the close
        // column collapsed while not hovered, keep the remaining reserve.
        reserve = std::max(0., reserve - std::max(0., gw - cellStart - cell));
    }
    auto rows = grid.RowDefinitions();
    double h = grid.ActualHeight();
    if (row < 0 || row >= static_cast<int>(rows.Size()))
        return {};  // refuse unknown title row
    h = rows.GetAt(row).ActualHeight();
    double left =
        tv3stable::LeftMargin(margin.Left, cfg.left, expand, cfg.nativeLeft);
    double right = expand ? reserve + cfg.gap : std::max(0., margin.Right);
    auto b = tv3stable::Slot(
        cell, h, std::max(0., left), right, std::max(0., margin.Top),
        std::max(0., margin.Bottom), expand ? cfg.percent : 1., cfg.heightCap);
    if (!b)
        return {};
    double width = b->width;
    if (!expand) {
        if (std::isfinite(e.MaxWidth()))
            width = std::min(width, e.MaxWidth());
        if (std::isfinite(e.Width()))
            width = std::min(width, e.Width());
    }
    double singleHeight = b->height;
    // Wrapping may use the native row's vertical padding, without growing the row.
    double height = cfg.heightCap > 0 ? std::min(h, cfg.heightCap) : h;
    if (std::isfinite(e.MaxHeight())) {
        height = std::min(height, e.MaxHeight());
        singleHeight = std::min(singleHeight, e.MaxHeight());
    }
    if (std::isfinite(e.Height())) {
        height = std::min(height, e.Height());
        singleHeight = std::min(singleHeight, e.Height());
    }
    if (width < 4 || singleHeight < 4 || height < 4)
        return {};
    return Geometry{Q(width), Q(height),    Q(singleHeight), Q(reserve),
                    left,     right,        Q(cell),         Q(h),
                    span,     originalSpan, explicitSafe};
}


// Detached native XAML TextBlock, one per calculation, never added to visual tree.
// Unlimited MaxLines and height allow measurement of the whole string, not ellipsis.
struct NativeMeasure {
    c::TextBlock probe;
    double width, height, singleHeight, factor, nativeLine = 0;
    x::LineStackingStrategy nativeStack = x::LineStackingStrategy::MaxHeight;
    NativeMeasure(c::TextBlock const& from,
                  double w,
                  double h,
                  double sh,
                  double line)
        : width(w), height(h), singleHeight(sh), factor(line) {
        nativeLine = from.LineHeight();
        nativeStack = from.LineStackingStrategy();
        probe.FontFamily(from.FontFamily());
        probe.FontWeight(from.FontWeight());
        probe.FontStyle(from.FontStyle());
        probe.FontStretch(from.FontStretch());
        probe.CharacterSpacing(from.CharacterSpacing());
        probe.Language(from.Language());
        probe.FlowDirection(from.FlowDirection());
        probe.IsTextScaleFactorEnabled(from.IsTextScaleFactorEnabled());
        probe.Padding(from.Padding());
        probe.TextLineBounds(from.TextLineBounds());
        Init(from.Text());
    }
    NativeMeasure(c::TextBox const& from,
                  double w,
                  double h,
                  double sh,
                  double line)
        : width(w), height(h), singleHeight(sh), factor(line) {
        probe.FontFamily(from.FontFamily());
        probe.FontWeight(from.FontWeight());
        probe.FontStyle(from.FontStyle());
        probe.FontStretch(from.FontStretch());
        probe.CharacterSpacing(from.CharacterSpacing());
        probe.Language(from.Language());
        probe.FlowDirection(from.FlowDirection());
        probe.IsTextScaleFactorEnabled(from.IsTextScaleFactorEnabled());
        auto padding = from.Padding();
        padding.Right +=
            2.;  // caret allowance; template viewport still requires Windows validation
        probe.Padding(padding);
        Init(from.Text());
    }
    void Init(winrt::hstring const& text) {
        probe.Text(text);
        probe.TextTrimming(x::TextTrimming::None);
        probe.MaxLines(0);
        probe.LineStackingStrategy(x::LineStackingStrategy::BlockLineHeight);
    }
    bool enforceSingleHeight = false;
    bool Fits(double font, int lines, bool wrap) {
        const double lh = font * factor;
        probe.FontSize(font);
        probe.LineHeight(wrap ? lh : nativeLine);
        probe.LineStackingStrategy(
            wrap ? x::LineStackingStrategy::BlockLineHeight : nativeStack);
        probe.TextWrapping(wrap ? x::TextWrapping::Wrap
                                : x::TextWrapping::NoWrap);
        const float inf = std::numeric_limits<float>::infinity();
        probe.Measure(f::Size{wrap ? static_cast<float>(width) : inf, inf});
        auto d = probe.DesiredSize();
        auto padding = probe.Padding();
        // Full natural height, plus line-count budget, independently of the visible MaxLines.
        const double lineLimit = lh * lines + padding.Top + padding.Bottom;
        const bool fits = tv3fit::MeasuredFits(d.Width, d.Height, width, height,
                                               lineLimit, wrap);
        return fits &&
               (wrap || !enforceSingleHeight || d.Height <= singleHeight + .1);
    }
    bool SingleHeightFits(double font) {
        probe.FontSize(font);
        probe.LineHeight(nativeLine);
        probe.LineStackingStrategy(nativeStack);
        probe.TextWrapping(x::TextWrapping::NoWrap);
        const float inf = std::numeric_limits<float>::infinity();
        probe.Measure(f::Size{inf, inf});
        const auto d = probe.DesiredSize();
        return std::isfinite(d.Height) && d.Height <= singleHeight + .1;
    }
};


// Conditional property ownership. Never overwrite a binding or restore over
// an external writer. A property contested by another mod is left alone.
// Probe on the owning apartment, not during cross-thread disposal. An
// agile interface can be released from another apartment without using its
// UI methods. Unknown or non-agile references are never released off-thread.
static bool AgileAbi(void* abi) noexcept {
    if (!abi)
        return true;
    ::IAgileObject* agile = nullptr;
    auto hr = static_cast<::IUnknown*>(abi)->QueryInterface(
        __uuidof(::IAgileObject), reinterpret_cast<void**>(&agile));
    if (agile)
        agile->Release();
    return SUCCEEDED(hr);
}
// Property getters are called on the owner apartment; retained state contains
// typed scalar/enum/Thickness/HSTRING values, never XAML DependencyProperty or
// boxed COM references. This reduces apartment-bound retention during teardown.
using PropertyGetter = x::DependencyProperty (*)();
using Matcher = std::function<bool(f::IInspectable const&)>;
using Restorer = std::function<void(x::FrameworkElement const&,
                                    x::DependencyProperty const&)>;
struct Saved {
    PropertyGetter property{};
    Matcher matches;
    Restorer restore;
    bool contested = false;
};
template <class T>
bool Equal(T const& a, T const& b) {
    return a == b;
}
inline bool Equal(double a, double b) {
    return (std::isnan(a) && std::isnan(b)) || a == b ||
           (std::isfinite(a) && std::isfinite(b) && std::abs(a - b) < .001);
}
inline bool Equal(x::Thickness const& a, x::Thickness const& b) {
    return Equal(a.Left, b.Left) && Equal(a.Top, b.Top) &&
           Equal(a.Right, b.Right) && Equal(a.Bottom, b.Bottom);
}
template <class T>
bool BoxMatches(f::IInspectable const& value, T const& expected) noexcept {
    try {
        return value && Equal(winrt::unbox_value<T>(value), expected);
    } catch (...) {
        return false;
    }
}
struct Ownership {
    std::vector<Saved> saved;
    template <class T>
    bool Put(x::FrameworkElement const& e,
             PropertyGetter property,
             T const& value) {
        static_assert(std::is_arithmetic_v<T> || std::is_enum_v<T> ||
                          std::is_same_v<T, x::Thickness> ||
                          std::is_same_v<T, winrt::hstring>,
                      "Only value-type ownership is allowed");
        auto p = property();
        auto it = std::find_if(
            saved.begin(), saved.end(),
            [&](auto const& record) { return record.property == property; });
        const bool fresh = it == saved.end();
        if (e.GetBindingExpression(p)) {
            if (!fresh) {
                it->contested = true;
                return false;
            }
            return BoxMatches(e.GetValue(p), value);
        }
        auto current = e.ReadLocalValue(p);
        if (!fresh) {
            if (it->contested || !it->matches || !it->matches(current)) {
                it->contested = true;
                return false;
            }
            if (BoxMatches(current, value))
                return true;
        } else {
            if (BoxMatches(e.GetValue(p), value))
                return true;
            // Refuse unknown/bound local values. No boxed property is retained.
            Saved record;
            record.property = property;
            if (current == x::DependencyProperty::UnsetValue()) {
                record.matches = [](auto const& v) {
                    return v == x::DependencyProperty::UnsetValue();
                };
                record.restore = [](auto const& target, auto const& dp) {
                    target.ClearValue(dp);
                };
            } else if (!current) {
                if (property != &c::ToolTipService::ToolTipProperty)
                    return false;
                record.matches = [](auto const& v) { return !v; };
                record.restore = [](auto const& target, auto const& dp) {
                    target.SetValue(dp, f::IInspectable{nullptr});
                };
            } else {
                try {
                    T original = winrt::unbox_value<T>(current);
                    record.matches = [original](auto const& v) {
                        return BoxMatches(v, original);
                    };
                    record.restore = [original](auto const& target,
                                                auto const& dp) {
                        target.SetValue(dp, winrt::box_value(original));
                    };
                } catch (...) {
                    return false;
                }
            }
            saved.push_back(std::move(record));
            it = std::prev(saved.end());
        }
        // Prepare the new matcher and boxed value before writing. If the setter
        // throws after committing, keep the new matcher for conditional rollback.
        Matcher next = [value](auto const& v) { return BoxMatches(v, value); };
        auto boxed = winrt::box_value(value);
        auto previous = std::move(it->matches);
        it->matches = std::move(next);
        try {
            e.SetValue(p, boxed);
        } catch (...) {
            try {
                auto after = e.ReadLocalValue(p);
                if (!it->matches(after)) {
                    if (previous && previous(after)) {
                        if (fresh)
                            saved.erase(it);
                        else
                            it->matches = std::move(previous);
                    } else
                        it->contested = true;
                }
            } catch (
                ...) { /* retain attempted value for safe conditional restore */
            }
            throw;
        }
        return true;
    }
    bool StillOwns(x::FrameworkElement const& e) {
        for (auto& record : saved) {
            auto property = record.property();
            if (record.contested || !record.matches ||
                e.GetBindingExpression(property) ||
                !record.matches(e.ReadLocalValue(property))) {
                record.contested = true;
                return false;
            }
        }
        return true;
    }
    bool RestoreOne(x::FrameworkElement const& e,
                    PropertyGetter property) noexcept {
        auto it = std::find_if(saved.begin(), saved.end(), [&](auto const& r) {
            return r.property == property;
        });
        if (it == saved.end())
            return true;
        try {
            auto p = property();
            bool bound = static_cast<bool>(e.GetBindingExpression(p));
            bool matches = !it->contested && it->matches && !bound &&
                           it->matches(e.ReadLocalValue(p));
            auto action = tv3hardening::DecideRestore(
                it->contested, static_cast<bool>(it->matches), bound, matches,
                true);
            if (action == tv3hardening::RestoreAction::Restore)
                it->restore(e, p);
            saved.erase(it);
            return true;
        } catch (...) {
            Wh_Log(L"TVPRO restore property failed; retained for retry");
            return false;
        }
    }
    bool Restore(x::FrameworkElement const& e) noexcept {
        bool complete = true;
        for (size_t i = saved.size(); i > 0; --i)
            if (!RestoreOne(e, saved[i - 1].property))
                complete = false;
        return complete;
    }
};


// A tracked element must have a releasable weak reference. Never retain a
// strong UI object or abandon an allocation on unload. Resolve on the owner only.
struct WeakTarget {
    using Ref = winrt::impl::IWeakReference;
    winrt::com_ptr<Ref> direct;
    winrt::agile_ref<Ref> marshaled;
    explicit WeakTarget(x::FrameworkElement const& e) {
        auto source = e.try_as<winrt::impl::IWeakReferenceSource>();
        if (!source)
            throw winrt::hresult_no_interface();
        winrt::check_hresult(source->GetWeakReference(direct.put()));
        if (!direct)
            throw winrt::hresult_no_interface();
        if (!AgileAbi(direct.get())) {
            // Marshaling can fail for an apartment-bound implementation. In
            // that case construction fails on the owner before any UI writes.
            marshaled = winrt::agile_ref<Ref>{direct};
            if (!marshaled)
                throw winrt::hresult_no_interface();
            direct = nullptr;
        }
    }
    x::FrameworkElement get() const {
        auto ref = direct ? direct : marshaled.get();
        // A disconnected marshal is not evidence of an expired UI object.
        if (!ref)
            throw winrt::hresult_no_interface();
        void* value = nullptr;
        auto hr = ref->Resolve(winrt::guid_of<x::FrameworkElement>(), &value);
        x::FrameworkElement result{value, winrt::take_ownership_from_abi};
        winrt::check_hresult(hr);
        return result;
    }
};


// Own the input cap separately from layout. No new hooks, callbacks or text writes.
struct RenameLimit {
    Ownership own;
    bool attempted = false;
    int original = 0;
    unsigned attempts = 0;
    void Apply(c::TextBox const& ed, Config const& cfg) noexcept {
        if (!cfg.extendRenameLimit || attempted || attempts >= 2)
            return;
        ++attempts;
        attempted = true;
        try {
            const int native = ed.MaxLength();
            original = native;
            const int requested = tv3rename::Extend(native, cfg.renameLimit);
            bool ok = true;
            if (requested != native)
                ok = own.Put(ed, &c::TextBox::MaxLengthProperty, requested);
            const int effective = ed.MaxLength();
            Wh_Log(
                L"TVPRO RENAME_LIMIT native=%d requested=%d effective=%d "
                L"status=%ls",
                native, requested, effective,
                !ok || effective != requested ? L"blocked"
                : requested == native         ? L"unchanged"
                                              : L"applied");
        } catch (...) {
            if (own.Restore(ed))
                attempted = false;
            Wh_Log(L"TVPRO RENAME_LIMIT unavailable");
        }
    }
    bool Restore(x::FrameworkElement const& e) noexcept {
        try {
            if (!own.saved.empty() && own.StillOwns(e)) {
                auto ed = e.try_as<c::TextBox>();
                if (ed && !tv3refine::SafeRestoreLimit(
                              original, ed.Text().size(),
                              ed.IsLoaded() && ed.FocusState() !=
                                                   x::FocusState::Unfocused)) {
                    Wh_Log(
                        L"TVPRO RENAME_LIMIT restore deferred: active long "
                        L"input");
                    return false;
                }
            }
        } catch (...) {
            return false;
        }
        if (!own.Restore(e))
            return false;
        attempted = false;
        attempts = 0;
        return true;
    }
};


struct Key {
    winrt::hstring text, family, language;
    double width{}, height{}, singleHeight{}, normal{}, reserve{}, dpi{},
        nativeLine{}, nativeFont{};
    int weight{}, style{}, stretch{}, spacing{}, flow{}, bounds{},
        nativeStack{};
    bool scale{}, editor{};
    size_t textLength{};
    x::Thickness padding{};
    bool Same(Key const& a) const {
        return textLength == a.textLength && text == a.text &&
               family == a.family && language == a.language &&
               width == a.width && height == a.height &&
               singleHeight == a.singleHeight &&
               Equal(nativeLine, a.nativeLine) &&
               nativeStack == a.nativeStack && Equal(normal, a.normal) &&
               Equal(nativeFont, a.nativeFont) && reserve == a.reserve &&
               Equal(dpi, a.dpi) && weight == a.weight && style == a.style &&
               stretch == a.stretch && spacing == a.spacing && flow == a.flow &&
               bounds == a.bounds && scale == a.scale && editor == a.editor &&
               Equal(padding, a.padding);
    }
};
struct FitCache {
    std::vector<std::pair<Key, Result>> items;
    std::optional<Result> Find(Key const& k) const {
        if (!tv3refine::CanCache(k.textLength))
            return {};
        for (auto const& item : items)
            if (item.first.Same(k))
                return item.second;
        return {};
    }
    void Put(Key const& k, Result const& r) {
        if (!tv3refine::CanCache(k.textLength))
            return;
        auto units = [](Key const& key) {
            return key.text.size() + key.family.size() + key.language.size();
        };
        size_t total = units(k);
        if (total > tv3refine::cacheUnits)
            return;
        for (auto const& item : items)
            total += units(item.first);
        while (!items.empty() && (items.size() >= tv3refine::cacheEntries ||
                                  total > tv3refine::cacheUnits)) {
            total -= units(items.front().first);
            items.erase(items.begin());
        }
        items.emplace_back(k, r);
    }
};
struct Entry {
    WeakTarget weak;
    bool editor{}, have{}, failed{}, pendingLimitRestore{};
    ULONGLONG lastLimitRetry{};
    double originalFont{}, initialDpi{}, originalLine{};
    x::LineStackingStrategy originalStack = x::LineStackingStrategy::MaxHeight;
    x::Thickness originalMargin{};
    Ownership own, tooltipOwn;
    RenameLimit renameLimit;
    std::optional<Key> key;
    std::optional<Result> result;
    std::optional<Geometry> native, sample;
    ULONGLONG sampleAt{}, verifyAt{};
    tv3stable::Request request;
    unsigned lastSession{}, appliedRevision{}, verifyRevision{},
        environmentRevision{};
    std::optional<unsigned> recapturedRevision;
    tv3refine::DiscoveryRetry discoveryRetry;
    tv3refine::TrimConfirmation trimConfirmation;
    std::optional<tv3refine::Environment> environment;
    tv3refine::EnvironmentChange envChange;
    bool MatchText(winrt::hstring const& text) const {
        return key && key->textLength == text.size() &&
               (!tv3refine::CanCache(text.size()) || key->text == text);
    }
    void SyncTooltip(c::TextBlock const& tb, Config const& cfg, bool trimmed) {
        auto prop = &c::ToolTipService::ToolTipProperty;
        auto text = tb.Text();
        if (cfg.tooltip && trimmed && tv3refine::CanCache(text.size())) {
            bool already = std::any_of(
                tooltipOwn.saved.begin(), tooltipOwn.saved.end(),
                [&](auto const& record) { return record.property == prop; });
            if (already || !c::ToolTipService::GetToolTip(tb))
                tooltipOwn.Put(tb, prop, text);
        } else
            tooltipOwn.RestoreOne(tb, prop);
    }
    explicit Entry(x::FrameworkElement const& e, bool ed)
        : weak(e), editor(ed) {
        request.Start(GetTickCount64());
    }
    bool Restore(x::FrameworkElement const& e) noexcept {
        bool renameOk = renameLimit.Restore(e);
        pendingLimitRestore = !renameOk;
        bool layoutOk = RestoreLayout(e);
        return renameOk && layoutOk;
    }
    // Settings must not freeze all display names because one editor has long
    // active input. Its cap alone can remain deferred until safe to restore.
    bool RestoreForSettings(x::FrameworkElement const& e, bool resetRename) noexcept {
        if (editor && resetRename) {
            pendingLimitRestore = !renameLimit.Restore(e);
            lastLimitRetry = GetTickCount64();
        }
        return RestoreLayout(e);
    }
    void ApplyRenameLimit(c::TextBox const& ed, Config const& cfg) noexcept {
        if (pendingLimitRestore) {
            try {
                if (!tv3refine::SafeRestoreLimit(renameLimit.original, ed.Text().size(),
                        ed.IsLoaded() && ed.FocusState() != x::FocusState::Unfocused))
                    return;
                const auto now = GetTickCount64();
                if (now - lastLimitRetry < 250)
                    return;
                lastLimitRetry = now;
                if (!renameLimit.Restore(ed))
                    return;
                pendingLimitRestore = false;
            } catch (...) { return; }
        }
        try {
            if (ed.IsLoaded() && ed.Visibility() == x::Visibility::Visible)
                renameLimit.Apply(ed, cfg);
        } catch (...) { /* safe no-op on disconnected editor */ }
    }
    bool RestoreLayout(x::FrameworkElement const& e) noexcept {
        const bool tooltipOk = tooltipOwn.Restore(e);
        const bool layoutOk = own.Restore(e);
        if (!tooltipOk || !layoutOk)
            return false;
        have = false;
        key.reset();
        result.reset();
        native.reset();
        sample.reset();
        sampleAt = 0;
        environment.reset();
        envChange.pending.reset();
        verifyAt = 0;
        ++appliedRevision;
        return true;
    }
    template <class T>
    Key MakeKey(T const& t, Geometry const& g, double normal) {
        Key k{};
        auto text = t.Text();
        k.textLength = text.size();
        if (tv3refine::CanCache(k.textLength))
            k.text = text;
        k.family = t.FontFamily().Source();
        k.language = t.Language();
        k.width = g.width;
        k.height = g.height;
        k.singleHeight = g.singleHeight;
        k.nativeLine = originalLine;
        k.nativeStack = static_cast<int>(originalStack);
        k.normal = normal;
        k.nativeFont = originalFont;
        k.reserve = g.reserve;
        k.editor = editor;
        auto root = t.XamlRoot();
        k.dpi = root ? root.RasterizationScale() : 1.;
        k.weight = t.FontWeight().Weight;
        k.style = static_cast<int>(t.FontStyle());
        k.stretch = static_cast<int>(t.FontStretch());
        k.spacing = t.CharacterSpacing();
        k.flow = static_cast<int>(t.FlowDirection());
        k.scale = t.IsTextScaleFactorEnabled();
        k.padding = t.Padding();
        return k;
    }
    bool ApplyWidth(x::FrameworkElement const& e,
                    Geometry const& g,
                    Config const& cfg,
                    bool wrap) {
        auto margin = originalMargin;
        if (wrap && g.height > g.singleHeight) {
            margin.Top = margin.Bottom = 0.;
        }
        if (editor ? !cfg.editorExpand : !cfg.expand) {
            if (!editor)
                return own.Put(e, &x::FrameworkElement::MarginProperty, margin);
            return true;
        }
        if (g.span != g.originalSpan &&
            !own.Put(e, &c::Grid::ColumnSpanProperty, g.span))
            return false;
        // Hard cap first. Width + margins never exceeds the original cell.
        if (e.MinWidth() > g.width &&
            !own.Put(e, &x::FrameworkElement::MinWidthProperty, 0.))
            return false;
        if (!own.Put(e, &x::FrameworkElement::MaxWidthProperty, g.width))
            return false;
        return own.Put(e, &x::FrameworkElement::WidthProperty,
                       cfg.explicitWidth && g.explicitSafe
                           ? g.width
                           : std::numeric_limits<double>::quiet_NaN()) &&
               own.Put(
                   e, &x::FrameworkElement::MarginProperty,
                   x::Thickness{g.left, margin.Top, g.right, margin.Bottom}) &&
               own.Put(e, &x::FrameworkElement::HorizontalAlignmentProperty,
                       x::HorizontalAlignment::Stretch);
    }
    bool ApplyDisplay(c::TextBlock const& tb,
                      Geometry const& g,
                      Result const& r,
                      Config const& cfg) {
        // Do not set Height/VerticalAlignment or expand the native row/card.
        if (r.wrap) {
            if (tb.MinHeight() > g.height &&
                !own.Put(tb, &x::FrameworkElement::MinHeightProperty, 0.))
                return false;
            if (!own.Put(tb, &x::FrameworkElement::MaxHeightProperty, g.height))
                return false;
        } else {
            if (!own.RestoreOne(tb, &x::FrameworkElement::MinHeightProperty) ||
                !own.RestoreOne(tb, &x::FrameworkElement::MaxHeightProperty))
                return false;
        }
        // Restore the actual native property instead of pinning an unnecessary local value.
        if (Equal(r.font, originalFont)) {
            if (!own.RestoreOne(tb, &c::TextBlock::FontSizeProperty))
                return false;
            if (!Equal(tb.FontSize(), r.font))
                return false;  // native/external change: do not overwrite it
        } else if (!own.Put(tb, &c::TextBlock::FontSizeProperty, r.font))
            return false;
        if (!own.Put(
                tb, &c::TextBlock::TextWrappingProperty,
                r.wrap ? x::TextWrapping::Wrap : x::TextWrapping::NoWrap) ||
            !own.Put(tb, &c::TextBlock::MaxLinesProperty, r.lines) ||
            !own.Put(tb, &c::TextBlock::TextTrimmingProperty,
                     x::TextTrimming::CharacterEllipsis))
            return false;
        if (r.wrap)
            return own.Put(tb, &c::TextBlock::LineHeightProperty,
                           r.font * cfg.lineFactor) &&
                   own.Put(tb, &c::TextBlock::LineStackingStrategyProperty,
                           x::LineStackingStrategy::BlockLineHeight);
        return own.RestoreOne(tb, &c::TextBlock::LineHeightProperty) &&
               own.RestoreOne(tb, &c::TextBlock::LineStackingStrategyProperty);
    }
    void Update(x::FrameworkElement const& e,
                Config const& cfg,
                FitCache& cache,
                ULONGLONG now) {
        if (!request.Active(now))
            return;
        if (e.IsLoaded() &&
            (e.Name() != (editor ? L"VirtualDesktopCustomNameBlock"
                                 : L"VirtualDesktopNameBlock") ||
             !FindGrid(e))) {
            // A recycled control may leave the target template. Restore owned
            // state on its original apartment and do not touch the new host.
            if (!Restore(e))
                failed = true;
            request.Complete();
            return;
        }
        if (verifyAt) {
            if (now < verifyAt || !e.IsLoaded() ||
                e.Visibility() != x::Visibility::Visible)
                return;
            verifyAt = 0;
            try {
                if (key && result && native && e.IsLoaded() &&
                    e.Visibility() == x::Visibility::Visible) {
                    auto label = e.try_as<c::TextBlock>();
                    auto current =
                        label ? label.Text() : e.try_as<c::TextBox>().Text();
                    if (tv3refine::VerifyCurrent(verifyRevision,
                                                 appliedRevision,
                                                 MatchText(current))) {
                        if (!own.StillOwns(e)) {
                            RestoreLayout(e);
                            failed = true;
                            request.Complete();
                            Wh_Log(
                                L"TVPRO VERIFY property contested; stopped "
                                L"adjusting target");
                            return;
                        }
                        if (label && !cfg.widthOnly) {
                            const bool trimmed = label.IsTextTrimmed();
                            SyncTooltip(label, cfg, trimmed);
                            const bool shrunk = !result->overflow &&
                                (result->stage == tv3fit::Stage::SingleShrink ||
                                 result->stage == tv3fit::Stage::WrapShrink);
                            if (trimmed && !result->overflow) {
                                Wh_Log(L"TVPRO VERIFY mismatch: predicted fit was trimmed");
                                if (shrunk) {
                                    if (!trimConfirmation.Confirm(appliedRevision, true, true)) {
                                        verifyAt = now + 100;
                                        return;
                                    }
                                    // One terminal fallback for this exact key. No
                                    // measured/rendered width feedback or retry loop.
                                    Result fallback{tv3fit::Stage::Overflow, key->normal, 1, false, true};
                                    const auto& g = *native;
                                    const double usable = g.height - key->padding.Top - key->padding.Bottom;
                                    if ((cfg.policy.wrap || cfg.policy.wrapShrink) &&
                                        cfg.policy.maxLines > 1 &&
                                        usable + .1 >= 2 * fallback.font * cfg.lineFactor) {
                                        fallback.wrap = true;
                                        fallback.lines = 2;
                                        if (cfg.policy.maxLines > 2 &&
                                            usable + .1 >= 3 * fallback.font * cfg.lineFactor)
                                            fallback.lines = 3;
                                    }
                                    bool applied = false;
                                    try {
                                        applied = ApplyWidth(e, g, cfg, fallback.wrap) &&
                                                  ApplyDisplay(label, g, fallback, cfg);
                                    } catch (...) { /* rollback below */ }
                                    if (!applied) {
                                        RestoreLayout(e);
                                        failed = true;
                                        request.Complete();
                                        return;
                                    }
                                    result = fallback;
                                    ++appliedRevision;
                                    verifyRevision = appliedRevision;
                                    verifyAt = now + 100;
                                    Wh_Log(L"TVPRO VERIFY terminal legibility fallback");
                                    return;
                                }
                            } else {
                                trimConfirmation.Confirm(appliedRevision, false, false);
                            }
                        }
                        auto grid = FindGrid(e);
                        Wh_Log(
                            L"TVPRO VERIFY kind=%ls stage=%d font=%.2f "
                            L"actualW=%.2f expectedW=%.2f actualH=%.2f "
                            L"expectedH=%.2f gridW=%.2f left=%.2f "
                            L"nativeLeft=%.2f "
                            L"trimmed=%d span=%d",
                            editor ? L"editor" : L"label",
                            static_cast<int>(result->stage),
                            label ? label.FontSize()
                                  : e.try_as<c::TextBox>().FontSize(),
                            e.ActualWidth(), native->width, e.ActualHeight(),
                            result->wrap ? native->height
                                         : native->singleHeight,
                            grid ? grid.ActualWidth() : 0., e.Margin().Left,
                            originalMargin.Left,
                            label ? static_cast<int>(label.IsTextTrimmed())
                                  : -1,
                            c::Grid::GetColumnSpan(e));
                    }
                }
            } catch (...) {
                Wh_Log(L"TVPRO VERIFY unavailable");
            }
            // Readback can update tooltip or revert an ineffective shrink once.
            // Never feed label ActualWidth into layout.
        }
        if (failed) {
            request.Complete();
            return;
        }
        if (!e.IsLoaded() || e.Visibility() != x::Visibility::Visible)
            return;  // keep previous fit during hide/show
        auto grid = FindGrid(e);
        if (!grid)
            return;
        auto tb = e.try_as<c::TextBlock>();
        auto ed = e.try_as<c::TextBox>();
        if ((editor && !ed) || (!editor && !tb)) {
            request.Complete();
            return;
        }
        // Exact native card was checked by FindGrid; independent of layout/geometry.
        if (editor)
            ApplyRenameLimit(ed, cfg);
        if (editor && !cfg.editorExpand && !cfg.editorShrink) {
            request.Complete();
            return;
        }
        auto root = e.XamlRoot();
        double dpi = root ? root.RasterizationScale() : 1.;
        tv3refine::Environment current{};
        if (root) {
            auto size = root.Size();
            auto card = m::VisualTreeHelper::GetParent(grid);
            current = {winrt::get_abi(root), winrt::get_abi(grid),
                       winrt::get_abi(card), size.Width,
                       size.Height,          dpi};
        }
        if (have && environment && current.Valid() &&
            !environment->Same(current)) {
            if (recapturedRevision &&
                *recapturedRevision == environmentRevision) {
                request.Complete();
                return;
            }
            if (!envChange.Confirm(*environment, current, now))
                return;
            recapturedRevision = environmentRevision;
            if (!RestoreLayout(e)) {
                failed = true;
                request.Complete();
            }
            return;
        }
        envChange.pending.reset();
        if (have && !Equal(dpi, initialDpi)) {
            if (!RestoreLayout(e)) {
                failed = true;
                request.Complete();
            }
            return;
        }
        if (!native) {
            originalFont = editor ? ed.FontSize() : tb.FontSize();
            originalMargin = e.Margin();
            if (!editor) {
                originalLine = tb.LineHeight();
                originalStack = tb.LineStackingStrategy();
            }
            auto g = GetGeometry(grid, e, cfg, originalMargin,
                                 editor ? cfg.editorExpand : cfg.expand);
            if (!g)
                return;
            if (!sample || !sample->Same(*g)) {
                sample = g;
                sampleAt = now;
                return;
            }
            if (now - sampleAt < 40)
                return;
            native = g;
            have = true;
            initialDpi = dpi;
            if (current.Valid())
                environment = current;
        }
        auto const& g = *native;
        double normal = !editor && cfg.normal > 0 ? cfg.normal : originalFont;
        if (!std::isfinite(normal) || normal <= 0)
            normal = 12;
        normal = std::min(normal, 72.);
        const bool oversized =
            (editor ? ed.Text().size() : tb.Text().size()) > tv3refine::maxText;
        if (oversized || (!editor && cfg.widthOnly))
            normal = originalFont;
        // Explicit oversized fonts must not clip the native title row. No extra
        // height test for original font (preserves the accepted visual baseline).
        if (!editor && cfg.normal > 0 && !Equal(normal, originalFont) &&
            !oversized) {
            NativeMeasure measure(tb, g.width, g.height, g.singleHeight,
                                  cfg.lineFactor);
            measure.nativeLine = originalLine;
            measure.nativeStack = originalStack;
            if (!measure.SingleHeightFits(normal))
                normal = originalFont;
        }
        auto next = editor ? MakeKey(ed, g, normal) : MakeKey(tb, g, normal);
        if (!editor)
            next.bounds = static_cast<int>(tb.TextLineBounds());
        if (key && key->Same(next)) {
            if (!own.StillOwns(e)) {
                RestoreLayout(e);
                failed = true;
            }
            request.Complete();
            return;
        }  // no layout writes or adaptive fit for unchanged names
        auto p = cfg.policy;
        if (editor) {
            p.wrap = p.wrapShrink = false;
            p.maxLines = 1;
            p.singleShrink = cfg.editorShrink;
            p.singlePercent = cfg.editorPercent;
        }
        auto cached = cache.Find(next);
        bool hit = static_cast<bool>(cached);
        if (!editor && cfg.widthOnly)
            result =
                Result{tv3fit::Stage::Normal, originalFont, 1, false, false};
        else if (oversized)
            result =
                Result{tv3fit::Stage::Overflow, originalFont, 1, false, true};
        else if (cached)
            result = *cached;
        else if (editor && !cfg.editorShrink)
            result =
                Result{tv3fit::Stage::Normal, originalFont, 1, false, false};
        else if (editor) {
            NativeMeasure probe(ed, g.width, g.height, g.singleHeight,
                                cfg.lineFactor);
            result = tv3fit::Choose(normal, p, [&](double z, int n, bool w) {
                return probe.Fits(z, n, w);
            });
        } else {
            NativeMeasure probe(tb, g.width, g.height, g.singleHeight,
                                cfg.lineFactor);
            probe.nativeLine = originalLine;
            probe.nativeStack = originalStack;
            probe.enforceSingleHeight =
                cfg.normal > 0 && !Equal(normal, originalFont);
            result = tv3fit::Choose(normal, p, [&](double z, int n, bool w) {
                return probe.Fits(z, n, w);
            });
        }
        if (!result) {
            request.Complete();
            return;
        }
        // Do not force a clipped second line for a normal-size overflow.
        // The native row stays fixed even if the name is arbitrarily long.
        if (!hit && result->overflow && result->wrap) {
            const double usable =
                g.height - next.padding.Top - next.padding.Bottom;
            if (usable + .1 < 2 * result->font * cfg.lineFactor) {
                result->wrap = false;
                result->lines = 1;
            } else if (result->lines > 2 && usable + .1 < result->lines *
                                                              result->font *
                                                              cfg.lineFactor)
                result->lines = 2;
        }
        if (!hit)
            cache.Put(next, *result);
        // All required writes must succeed. Do not fight a binding or external writer.
        bool ok = ApplyWidth(e, g, cfg, result->wrap);
        if (ok && editor && cfg.editorShrink) {
            if (Equal(result->font, originalFont)) {
                ok = own.RestoreOne(ed, &c::Control::FontSizeProperty) &&
                     Equal(ed.FontSize(), result->font);
            } else
                ok = own.Put(ed, &c::Control::FontSizeProperty, result->font);
        }
        if (ok && !editor && !cfg.widthOnly)
            ok = ApplyDisplay(tb, g, *result, cfg);
        if (!ok) {
            RestoreLayout(e);
            failed = true;
            request.Complete();
            Wh_Log(L"TVPRO FIT skipped: owned property conflict");
            return;
        }
        key = std::move(next);
        ++appliedRevision;
        if (!editor && !cfg.widthOnly)
            SyncTooltip(tb, cfg, result->overflow);
        {
            Wh_Log(
                L"TVPRO FIT %ls stage=%d normal=%.2f font=%.2f chars=%u "
                L"lines=%d width=%.2f cell=%.2f row=%.2f singleH=%.2f "
                L"wrapH=%.2f span=%d/%d left=%.2f nativeLeft=%.2f right=%.2f "
                L"overflow=%d cache=%d",
                editor ? L"editor" : L"label", static_cast<int>(result->stage),
                normal, result->font, static_cast<unsigned>(key->textLength),
                result->lines, g.width, g.cell, g.row, g.singleHeight, g.height,
                g.originalSpan, g.span, g.left, originalMargin.Left, g.right,
                result->overflow, hit);
            verifyRevision = appliedRevision;
            verifyAt = now + 100;
            request.Start(now);
        }
    }
};


// No XAML Diagnostics, no delegates registered with XAML, no asynchronous DLL callbacks.
struct ThreadState {
    DWORD tid = GetCurrentThreadId();
    std::atomic<bool> cleaned{false};
    HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, tid);
    bool Alive() const noexcept {
        return !thread || WaitForSingleObject(thread, 0) != WAIT_OBJECT_0;
    }
    void CloseThreadHandle() noexcept {
        if (thread) {
            CloseHandle(thread);
            thread = nullptr;
        }
    }
    ~ThreadState() { CloseThreadHandle(); }
    unsigned generation{}, sessionSeen{};
    Config cfg{};
    ULONGLONG lastTick{}, lastCleanupTry{};
    void* cursor{};
    bool work = false, imeComposing = false;
    unsigned restoreFailures = 0, restoreGeneration = 0, restoreEpoch = 0;
    FitCache cache;
    std::map<void*, std::unique_ptr<Entry>> entries;
};
struct Registry {
    std::mutex mutex;
    std::vector<ThreadState*> threads;
    Config config{};
};
static Registry* registry = nullptr;
static thread_local ThreadState* local = nullptr;
// Entries own only value records and agile weak-reference handles. Never
// resolve a UI object while disposing on another thread.
static void DisposeThread(ThreadState* state) noexcept {
    delete state;
}
static std::atomic<bool> stopping{false};
static std::atomic<bool> nativeReady{false};
static std::atomic<unsigned> generation{1}, discovered{0}, appliedErrors{0},
    rootHits{0};
static std::atomic<ULONGLONG> sessionUntil{0};
static std::atomic<unsigned> sessionEpoch{0};
static std::atomic<ULONGLONG> lastBegin{0};
static thread_local bool inside = false;
static tv3hardening::WorkGate workGate;
struct Guard {
    bool acquired = false;
    Guard() noexcept : acquired(!inside && workGate.Enter()) {
        if (acquired)
            inside = true;
    }
    ~Guard() {
        if (acquired) {
            inside = false;
            workGate.Leave();
        }
    }
    explicit operator bool() const noexcept { return acquired; }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};
static bool IsTarget(PCWSTR n) {
    return n && (wcscmp(n, L"VirtualDesktopNameBlock") == 0 ||
                 wcscmp(n, L"VirtualDesktopCustomNameBlock") == 0);
}
static bool IsTarget(winrt::hstring const& n) {
    return IsTarget(n.c_str());
}
static void Arm() noexcept {
    sessionUntil.store(GetTickCount64() + 8000);
}
static void BeginSession() noexcept {
    auto now = GetTickCount64();
    auto previous = lastBegin.load();
    if ((!previous || now - previous >= 300) &&
        lastBegin.compare_exchange_strong(previous, now))
        ++sessionEpoch;
    Arm();
}
static bool Session() noexcept {
    return GetTickCount64() < sessionUntil.load();
}
static void Track(x::FrameworkElement const& e, HSTRING changedText = nullptr,
                  bool textEvent = false) {
    if (stopping.load() || !nativeReady.load() || !registry || !e)
        return;
    auto n = e.Name();
    if (!IsTarget(n))
        return;
    bool ed = n == L"VirtualDesktopCustomNameBlock";
    if (ed ? !e.try_as<c::TextBox>() : !e.try_as<c::TextBlock>())
        return;
    // Early discoveries may not yet have a parent. Verify exact card in Update.
    if (!local) {
        auto state = std::make_unique<ThreadState>();
        std::array<std::unique_ptr<ThreadState>, 32> retired;
        {
            std::lock_guard lock(registry->mutex);
            if (stopping.load())
                return;
            size_t n = 0;
            for (auto it = registry->threads.begin();
                 it != registry->threads.end();) {
                if (!(*it)->Alive()) {
                    retired[n++].reset(*it);
                    it = registry->threads.erase(it);
                } else
                    ++it;
            }
            if (registry->threads.size() >= 32 || !state->thread)
                return;
            state->cfg = registry->config;
            state->generation = generation.load();
            registry->threads.push_back(state.get());
            local = state.release();
        }  // retired references are released outside the registry lock
    }
    if (local->cleaned.load())
        return;
    auto id = winrt::get_abi(e.as<winrt::Windows::Foundation::IUnknown>());
    auto it = local->entries.find(id);
    if (it != local->entries.end()) {
        x::FrameworkElement old{nullptr};
        try { old = it->second->weak.get(); }
        catch (...) { return; }  // unavailable is not proof of destruction
        if (old && old == e) {
            auto& entry = *it->second;
            auto epoch = sessionEpoch.load();
            UINT32 length = 0;
            auto raw = textEvent ? WindowsGetStringRawBuffer(changedText, &length)
                                 : nullptr;
            bool textChanged = textEvent &&
                (!entry.key || entry.key->textLength != length ||
                 (tv3refine::CanCache(length) &&
                  (entry.key->text.size() != length ||
                   (length && std::wmemcmp(entry.key->text.c_str(), raw, length) != 0)))) &&
                (!entry.editor || local->cfg.editorShrink || !entry.have);
            if (entry.editor && local->generation == generation.load() &&
                e.IsLoaded() && e.Visibility() == x::Visibility::Visible &&
                FindGrid(e)) {
                entry.ApplyRenameLimit(e.as<c::TextBox>(), local->cfg);
            }
            const auto now = GetTickCount64();
            const bool late = !entry.have && !entry.request.Active(now) &&
                              e.IsLoaded() &&
                              e.Visibility() == x::Visibility::Visible &&
                              entry.discoveryRetry.Allow(epoch, now);
            if (!entry.failed &&
                (textChanged || late ||
                 (!entry.have && entry.lastSession != epoch))) {
                entry.lastSession = epoch;
                entry.request.Start(GetTickCount64());
                local->work = true;
            }
            return;
        }
        local->entries.erase(it);
    }
    for (auto pos = local->entries.begin(); pos != local->entries.end();) {
        try {
            if (!pos->second->weak.get()) {
                pos = local->entries.erase(pos);
                continue;
            }
        } catch (...) { /* unavailable is not expired */ }
        ++pos;
    }
    if (local->entries.size() >= 256)
        return;
    std::unique_ptr<Entry> entry;
    try {
        entry = std::make_unique<Entry>(e, ed);
    } catch (...) {
        if (appliedErrors.fetch_add(1) < 12)
            Wh_Log(L"TVPRO TARGET skipped: weak reference unavailable");
        return;
    }
    entry->lastSession = sessionEpoch.load();
    auto inserted = local->entries.emplace(id, std::move(entry));
    if (ed && local->generation == generation.load() && e.IsLoaded() &&
        e.Visibility() == x::Visibility::Visible && FindGrid(e))
        inserted.first->second->ApplyRenameLimit(e.as<c::TextBox>(),
                                                  local->cfg);
    local->work = true;
    if (discovered.fetch_add(1) < 64)
        Wh_Log(L"TVPRO TARGET attached kind=%ls thread=%lu",
               ed ? L"editor" : L"label", GetCurrentThreadId());
}
static bool RestoreThread(ThreadState& s, bool settings = false,
                          bool resetRename = true) noexcept {
    bool complete = true;
    for (auto& item : s.entries) {
        try {
            if (auto e = item.second->weak.get())
                if (!(settings ? item.second->RestoreForSettings(e, resetRename)
                               : item.second->Restore(e)))
                    complete = false;
        } catch (...) {
            complete = false;
        }
    }
    return complete;
}
static void Tick() noexcept {
    if (inside || !local)
        return;
    Guard guard;
    if (!guard || local->cleaned.load())
        return;
    auto& s = *local;
    if (stopping.load()) {
        const auto now = GetTickCount64();
        if (s.lastCleanupTry && now - s.lastCleanupTry < 100)
            return;
        s.lastCleanupTry = now;
        if (RestoreThread(s)) {
            s.entries.clear();
            s.cache.items.clear();
            s.cleaned.store(true);
        }
        return;
    }
    auto gen = generation.load();
    auto epoch = sessionEpoch.load();
    // Idle UI message traffic (including Alt+Tab) performs no XAML work.
    if (!s.work && s.generation == gen && s.sessionSeen == epoch)
        return;
    if (s.restoreGeneration == gen && s.restoreEpoch == epoch &&
        s.restoreFailures >= 3)
        return;
    auto now = GetTickCount64();
    if (now - s.lastTick < 40)
        return;
    s.lastTick = now;
    try {
        if (s.generation != gen) {
            if (s.imeComposing)
                return;
            if (s.restoreGeneration != gen || s.restoreEpoch != epoch) {
                s.restoreGeneration = gen;
                s.restoreEpoch = epoch;
                s.restoreFailures = 0;
            }
            if (s.restoreFailures >= 3)
                return;
            Config nextConfig;
            unsigned nextGeneration;
            {
                std::lock_guard lock(registry->mutex);
                nextConfig = registry->config;
                nextGeneration = generation.load();
            }
            const bool resetRename = s.cfg.extendRenameLimit != nextConfig.extendRenameLimit ||
                                     s.cfg.renameLimit != nextConfig.renameLimit;
            if (!RestoreThread(s, true, resetRename)) {
                ++s.restoreFailures;
                s.work = true;
                return;
            }
            s.cfg = nextConfig;
            s.generation = nextGeneration;
            s.cache.items.clear();
            for (auto& item : s.entries) {
                item.second->failed = false;
                item.second->request.Start(now);
            }
            s.work = true;
        }
        if (s.sessionSeen != epoch) {
            s.sessionSeen = epoch;
            for (auto& item : s.entries)
                if (!item.second->failed) {
                    item.second->lastSession = epoch;
                    ++item.second->environmentRevision;
                    if (!item.second->key || !item.second->editor ||
                        s.cfg.editorExpand || s.cfg.editorShrink)
                        item.second->request.Start(now);
                }
            s.work = true;
        }
        auto it = s.entries.upper_bound(s.cursor);
        if (it == s.entries.end())
            it = s.entries.begin();
        const auto started = GetTickCount64();
        const size_t limit = s.entries.size();
        unsigned updates = 0;
        for (size_t i = 0; i < limit && !s.entries.empty() &&
                           GetTickCount64() - started < 12 && updates < 16;
             ++i) {
            if (it == s.entries.end())
                it = s.entries.begin();
            s.cursor = it->first;
            if (!it->second->request.Active(now)) {
                ++it;
                continue;
            }
            x::FrameworkElement e{nullptr};
            try {
                e = it->second->weak.get();
            } catch (...) {
                if (appliedErrors.fetch_add(1) < 12)
                    Wh_Log(L"TVPRO weak target resolve failed; retained");
                ++it;
                continue;
            }
            if (!e) {
                it = s.entries.erase(it);
                continue;
            }
            if (it->second->editor && s.imeComposing && s.cfg.editorShrink) {
                ++it;
                continue;
            }
            ++updates;
            try {
                it->second->Update(e, s.cfg, s.cache, now);
            } catch (...) {
                const bool restored = it->second->Restore(e);
                it->second->failed = true;
                it->second->request.Complete();
                if (appliedErrors.fetch_add(1) < 12)
                    Wh_Log(L"TVPRO target update failed; restored=%d",
                           restored);
            }
            ++it;
        }
        s.work = false;
        for (auto& item : s.entries)
            if (item.second->request.Active(now)) {
                s.work = true;
                break;
            }
    } catch (...) {
        if (appliedErrors.fetch_add(1) < 12)
            Wh_Log(L"TVPRO thread update failed");
    }
}
// Targeted input fallback for native editing paths that bypass put_Text.
// No keyboard capture, text logging, mutation of text, timers or retained delegates.
static void ObserveInput(bool before,
                         bool geometryEvent,
                         int composition = 0) noexcept {
    if (!local || stopping.load() || !nativeReady.load() || inside)
        return;
    Guard guard;
    if (!guard || local->cleaned.load())
        return;
    try {
        auto& s = *local;
        if (composition)
            s.imeComposing = composition > 0;
        auto now = GetTickCount64();
        bool focusedEditor = false;
        for (auto& item : s.entries) {
            auto& entry = *item.second;
            if (geometryEvent) {
                if (!entry.failed) {
                    ++entry.environmentRevision;
                    entry.request.Start(now);
                    s.work = true;
                }
                continue;
            }
            if (!entry.editor)
                continue;
            auto e = entry.weak.get();
            if (!e)
                continue;
            auto ed = e.try_as<c::TextBox>();
            if (!ed || !FindGrid(e))
                continue;
            if (!before && entry.pendingLimitRestore &&
                s.generation == generation.load())
                entry.ApplyRenameLimit(ed, s.cfg);
            if (!e.IsLoaded() || e.Visibility() != x::Visibility::Visible ||
                ed.FocusState() == x::FocusState::Unfocused)
                continue;
            focusedEditor = true;
            if (before && s.generation == generation.load())
                entry.ApplyRenameLimit(ed, s.cfg);
            if (!before && !s.imeComposing && !entry.failed &&
                (s.cfg.editorShrink || !entry.have) &&
                (!entry.MatchText(ed.Text()) || !entry.have)) {
                if (entry.have || entry.request.Active(now) ||
                    entry.discoveryRetry.Allow(sessionEpoch.load(), now)) {
                    entry.request.Start(now);
                    s.work = true;
                }
            }
        }
        // WM_KILLFOCUS may be delivered synchronously, outside DispatchMessage.
        // Observing that no tracked editor owns focus also ends stale IME state.
        if (!before && !geometryEvent && !focusedEditor)
            s.imeComposing = false;
    } catch (...) {
        if (appliedErrors.fetch_add(1) < 12)
            Wh_Log(L"TVPRO input observation failed");
    }
}
// A root returned by the native ABI is a real IUIElement reference. No
// implementation-object offset, no guessed vtable index is used.
struct RootStamp {
    void* id{};
    ULONGLONG last{};
    unsigned epoch{}, count{};
};
static thread_local std::array<RootStamp, 64> roots{};
static thread_local unsigned rootEpoch = 0, rootScans = 0, forcedRootScans = 0;
static bool AllowRoot(void* id, bool force) noexcept {
    auto now = GetTickCount64();
    RootStamp* slot = nullptr;
    RootStamp* oldest = &roots[0];
    for (auto& r : roots) {
        if (r.id == id) {
            slot = &r;
            break;
        }
        if (!r.id && !slot)
            slot = &r;
        if (r.last < oldest->last)
            oldest = &r;
    }
    if (!slot)
        slot = oldest;
    auto epoch = sessionEpoch.load();
    if (rootEpoch != epoch) {
        rootEpoch = epoch;
        rootScans = 0;
        forcedRootScans = 0;
    }
    if (force ? forcedRootScans >= 4 : rootScans >= 12)
        return false;
    if (slot->id == id && slot->epoch == epoch) {
        if (slot->count >= 3 || now - slot->last < (force ? 500u : 1000u))
            return false;
        slot->last = now;
        ++slot->count;
    } else
        *slot = {id, now, epoch, 1};
    if (force)
        ++forcedRootScans;
    else
        ++rootScans;
    return true;
}
struct WalkBudget {
    unsigned count{}, targets{};
    ULONGLONG start = GetTickCount64();
};
static void Walk(x::DependencyObject const& node,
                 unsigned depth,
                 WalkBudget& b) {
    if (!node || depth > 60 || b.count >= 4000 ||
        GetTickCount64() - b.start >= 35 || stopping.load())
        return;
    ++b.count;
    if (auto fe = node.try_as<x::FrameworkElement>()) {
        if (IsTarget(fe.Name())) {
            Track(fe);
            ++b.targets;
        }
    }
    int n = m::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n && b.count < 4000 && GetTickCount64() - b.start < 35;
         ++i)
        Walk(m::VisualTreeHelper::GetChild(node, i), depth + 1, b);
}


// Native discovery. Exact symbol signatures from observed Windows build.
// Direct setters/getters are optional: their `this` is accepted only after
// a controlled call proves that it equals the corresponding public ABI interface.
constexpr size_t slots = 12;
enum class Kind {
    RootGet,
    RootPut,
    NameGet,
    NamePut,
    LabelPut,
    EditorPut,
    LabelGet
};
using RootGetFn = HRESULT(WINAPI*)(void*, void**);
using RootPutFn = HRESULT(WINAPI*)(void*, void*);
using NameGetFn = HRESULT(WINAPI*)(void*, HSTRING*);
using StringPutFn = HRESULT(WINAPI*)(void*, HSTRING);
static std::array<RootGetFn, slots> rootGet{};
static std::array<RootPutFn, slots> rootPut{};
static std::array<NameGetFn, slots> nameGet{};
static std::array<StringPutFn, slots> stringPut{};
static std::array<Kind, slots> putKind{}, getKind{};
static std::array<PCWSTR, slots> putLabel{};
static std::array<std::atomic<bool>, slots> getVerified{}, putVerified{};
static std::array<std::atomic<void*>, slots> getVtLabel{}, getVtEditor{},
    putVtLabel{}, putVtEditor{};
static thread_local bool xamlThreadSeen = false;
static std::atomic<unsigned> discoveryErrors{0};
static void DiscoveryError(PCWSTR source) noexcept {
    if (discoveryErrors.fetch_add(1) < 12)
        Wh_Log(L"TVPRO DISCOVERY_ERROR %ls", source);
}
static void* Vtable(void* p) noexcept {
    return p ? *static_cast<void**>(p) : nullptr;
}
static bool MatchesVtable(void* self,
                          std::atomic<void*>& a,
                          std::atomic<void*>& b) noexcept {
    if (!self)
        return false;
    auto vt = Vtable(self);
    return vt && (vt == a.load() || vt == b.load());
}
static thread_local void* expectedFE = nullptr;
static thread_local void* expectedText = nullptr;
static thread_local Kind expectedKind = Kind::NamePut;
static thread_local bool calibrating = false, labelCalibrated = false,
                         editorCalibrated = false;
static thread_local unsigned calibrationAttempts = 0;
static thread_local ULONGLONG lastCalibration = 0;
static void Calibrate() noexcept {
    if (calibrating || (labelCalibrated && editorCalibrated) || stopping.load())
        return;
    const auto now = GetTickCount64();
    if (calibrationAttempts >= 3 ||
        (calibrationAttempts && now - lastCalibration < 1000))
        return;
    ++calibrationAttempts;
    lastCalibration = now;
    calibrating = true;
    if (!labelCalibrated)
        try {
            c::TextBlock tb;
            auto fe = tb.as<x::IFrameworkElement>();
            auto text = tb.as<c::ITextBlock>();
            expectedFE = winrt::get_abi(fe);
            expectedText = winrt::get_abi(text);
            expectedKind = Kind::LabelPut;
            tb.Name(L"TVPRODetachedCalibration");
            (void)tb.Name();
            tb.Text(L"TVPRODetachedCalibration");
            (void)tb.Text();
            expectedFE = expectedText = nullptr;
            labelCalibrated = true;
        } catch (...) {
            expectedFE = expectedText = nullptr;
        }
    if (!editorCalibrated)
        try {
            c::TextBox ed;
            auto fe = ed.as<x::IFrameworkElement>();
            auto text = ed.as<c::ITextBox>();
            expectedFE = winrt::get_abi(fe);
            expectedText = winrt::get_abi(text);
            expectedKind = Kind::EditorPut;
            ed.Name(L"TVPRODetachedCalibration");
            (void)ed.Name();
            ed.Text(L"TVPRODetachedCalibration");
            editorCalibrated = true;
        } catch (...) {
        }
    expectedFE = expectedText = nullptr;
    calibrating = false;
}
static void InspectRoot(void* abi, bool force) noexcept {
    if (!abi || inside || stopping.load() || !nativeReady.load())
        return;
    // Discovery is bounded to a native desktop-view session. Content setters
    // and getters alone never start or extend a session.
    if (!Session())
        return;
    Guard guard;
    if (!guard)
        return;
    try {
        x::UIElement root{nullptr};
        winrt::copy_from_abi(root, abi);
        auto dep = root.try_as<x::DependencyObject>();
        if (!dep)
            return;
        auto fe = root.try_as<x::FrameworkElement>();
        if (fe && !fe.Dispatcher().HasThreadAccess())
            return;
        xamlThreadSeen = true;
        Calibrate();
        if (!Session())
            return;
        auto identity = winrt::get_abi(root.as<f::IUnknown>());
        if (!AllowRoot(identity, force))
            return;
        WalkBudget b;
        Walk(dep, 0, b);
        if (b.targets && rootHits.fetch_add(1) < 24)
            Wh_Log(L"TVPRO ROOT targets=%u nodes=%u thread=%lu", b.targets,
                   b.count, GetCurrentThreadId());
    } catch (winrt::hresult_error const& error) {
        if (discoveryErrors.fetch_add(1) < 12)
            Wh_Log(L"TVPRO DISCOVERY_ERROR root hr=0x%08X",
                   static_cast<unsigned>(error.code().value));
    } catch (...) {
        DiscoveryError(L"root");
    }
}
// Additional fallback: Window.Current may be null for XAML Islands; do not
// initialize a new XAML host or infer a root from an unrelated HWND.
static thread_local ULONGLONG lastWindowTry = 0;
static void TryCurrentWindow() noexcept {
    if (inside || stopping.load() || !nativeReady.load() || !Session())
        return;
    auto now = GetTickCount64();
    if (now - lastWindowTry < 1500)
        return;
    lastWindowTry = now;
    Guard guard;
    if (!guard)
        return;
    try {
        auto w = x::Window::Current();
        if (!w)
            return;
        auto root = w.Content();
        if (!root)
            return;
        auto fe = root.try_as<x::FrameworkElement>();
        if (!fe || !fe.Dispatcher().HasThreadAccess())
            return;
        Calibrate();
        auto dep = root.try_as<x::DependencyObject>();
        if (dep) {
            WalkBudget b;
            Walk(dep, 0, b);
        }
    } catch (...) {
        DiscoveryError(L"window");
    }
}
static void CaptureDirect(void* self,
                          Kind kind,
                          HSTRING changedText = nullptr,
                          bool textEvent = false) noexcept {
    if (!self || inside || stopping.load() || !nativeReady.load())
        return;
    Guard guard;
    if (!guard)
        return;
    try {
        x::FrameworkElement e{nullptr};
        if (kind == Kind::NameGet || kind == Kind::NamePut) {
            x::IFrameworkElement a{nullptr};
            winrt::copy_from_abi(a, self);
            e = a.try_as<x::FrameworkElement>();
        } else if (kind == Kind::LabelPut || kind == Kind::LabelGet) {
            c::ITextBlock a{nullptr};
            winrt::copy_from_abi(a, self);
            e = a.try_as<x::FrameworkElement>();
        } else if (kind == Kind::EditorPut) {
            c::ITextBox a{nullptr};
            winrt::copy_from_abi(a, self);
            e = a.try_as<x::FrameworkElement>();
        }
        if (e && e.Dispatcher().HasThreadAccess()) {
            xamlThreadSeen = true;
            Track(e, changedText, textEvent);
        }
    } catch (winrt::hresult_error const& error) {
        if (discoveryErrors.fetch_add(1) < 12)
            Wh_Log(L"TVPRO DISCOVERY_ERROR direct hr=0x%08X",
                   static_cast<unsigned>(error.code().value));
    } catch (...) {
        DiscoveryError(L"direct");
    }
}
template <size_t I>
HRESULT WINAPI RootGetHook(void* self, void** out) {
    auto hr = rootGet[I](self, out);
    if (SUCCEEDED(hr) && out && *out)
        InspectRoot(*out, false);
    return hr;
}
template <size_t I>
HRESULT WINAPI RootPutHook(void* self, void* value) {
    auto hr = rootPut[I](self, value);
    if (SUCCEEDED(hr) && value)
        InspectRoot(value, true);
    return hr;
}
template <size_t I>
HRESULT WINAPI NameGetHook(void* self, HSTRING* out) {
    auto hr = nameGet[I](self, out);
    if (SUCCEEDED(hr) && out) {
        auto kind = getKind[I];
        if (calibrating) {
            bool ok = kind == Kind::NameGet
                          ? (expectedFE && self == expectedFE)
                          : (expectedKind == Kind::LabelPut && expectedText &&
                             self == expectedText);
            if (ok) {
                (expectedKind == Kind::LabelPut ? getVtLabel[I]
                                                : getVtEditor[I])
                    .store(Vtable(self));
                if (!getVerified[I].exchange(true))
                    Wh_Log(L"TVPRO ABI verified getter slot=%u",
                           static_cast<unsigned>(I));
            }
        } else if (!inside && !stopping.load() && nativeReady.load()) {
            if (kind == Kind::NameGet) {
                if (*out &&
                    IsTarget(WindowsGetStringRawBuffer(*out, nullptr))) {
                    if (!getVerified[I].load()) {
                        Guard g;
                        if (g)
                            Calibrate();
                    }
                    if (getVerified[I].load() &&
                        MatchesVtable(self, getVtLabel[I], getVtEditor[I]))
                        CaptureDirect(self, kind);
                }
            } else if (Session() && getVerified[I].load() &&
                       MatchesVtable(self, getVtLabel[I], getVtEditor[I]))
                CaptureDirect(self, kind);
        }
    }
    return hr;
}
template <size_t I>
HRESULT WINAPI StringPutHook(void* self, HSTRING value) {
    auto hr = stringPut[I](self, value);
    if (FAILED(hr))
        return hr;
    auto kind = putKind[I];
    if (calibrating) {
        bool ok = kind == Kind::NamePut
                      ? (expectedFE && self == expectedFE)
                      : (expectedText && expectedKind == kind &&
                         self == expectedText);
        if (ok)
            (expectedKind == Kind::LabelPut ? putVtLabel[I] : putVtEditor[I])
                .store(Vtable(self));
        if (ok && !putVerified[I].exchange(true))
            Wh_Log(L"TVPRO ABI verified %ls slot=%u", putLabel[I],
                   static_cast<unsigned>(I));
        return hr;
    }
    if (inside || stopping.load() || !nativeReady.load())
        return hr;
    if (kind == Kind::NamePut) {
        if (!value || !IsTarget(WindowsGetStringRawBuffer(value, nullptr)))
            return hr;
        if (!putVerified[I].load()) {
            Guard g;
            if (g)
                Calibrate();
        }
    } else if (!Session() && !local)
        return hr;
    if (Session() && kind == Kind::EditorPut && !editorCalibrated &&
        !putVerified[I].load()) {
        Guard g;
        if (g)
            Calibrate();
    }
    if (putVerified[I].load() &&
        MatchesVtable(self, putVtLabel[I], putVtEditor[I]))
        CaptureDirect(self, kind, kind == Kind::NamePut ? nullptr : value,
                      kind != Kind::NamePut);
    return hr;
}
#define TVHOOKS(F) \
    {F<0>, F<1>, F<2>, F<3>, F<4>, F<5>, F<6>, F<7>, F<8>, F<9>, F<10>, F<11>}
constexpr std::array<RootGetFn, slots> rootGetHooks = TVHOOKS(RootGetHook);
constexpr std::array<RootPutFn, slots> rootPutHooks = TVHOOKS(RootPutHook);
constexpr std::array<NameGetFn, slots> nameGetHooks = TVHOOKS(NameGetHook);
constexpr std::array<StringPutFn, slots> stringPutHooks =
    TVHOOKS(StringPutHook);
#undef TVHOOKS
static bool ExecutableInModule(HMODULE mod, void* addr) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!addr || !VirtualQuery(addr, &mbi, sizeof(mbi)) ||
        mbi.AllocationBase != mod || mbi.State != MEM_COMMIT ||
        (mbi.Protect & PAGE_GUARD))
        return false;
    auto p = mbi.Protect & 0xff;
    return p == PAGE_EXECUTE || p == PAGE_EXECUTE_READ ||
           p == PAGE_EXECUTE_READWRITE || p == PAGE_EXECUTE_WRITECOPY;
}
struct XamlCandidate {
    void* address{};
    Kind kind;
    PCWSTR label;
    bool conflict = false;
};
static unsigned InstallXaml(HMODULE mod) {
    XamlCandidate candidates[] = {
        {nullptr, Kind::RootGet, L"Source.get_Content"},
        {nullptr, Kind::RootGet, L"Source.forward.get_Content"},
        {nullptr, Kind::RootPut, L"Source.forward.put_Content"},
        {nullptr, Kind::RootGet, L"Root.get_Content"},
        {nullptr, Kind::RootGet, L"Root.forward.get_Content"},
        {nullptr, Kind::NamePut, L"FrameworkElement.put_Name"},
        {nullptr, Kind::NameGet, L"FrameworkElement.get_Name"},
        {nullptr, Kind::LabelGet, L"TextBlock.get_Text"},
        {nullptr, Kind::LabelPut, L"TextBlock.put_Text"},
        {nullptr, Kind::EditorPut, L"TextBox.put_Text"},
    };
    // Windows.UI.Xaml.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"public: long __cdecl "
          L"DirectUI::DesktopWindowXamlSourceGenerated::get_Content(struct "
          L"Windows::UI::Xaml::IUIElement * *)"},
         &candidates[0].address,
         nullptr,
         true},
        {{L"private: virtual long __cdecl ctl::interface_forwarder<struct "
          L"Windows::UI::Xaml::Hosting::IDesktopWindowXamlSource,class "
          L"DirectUI::DesktopWindowXamlSourceGenerated>::get_Content(struct "
          L"Windows::UI::Xaml::IUIElement * *)"},
         &candidates[1].address,
         nullptr,
         true},
        {{L"private: virtual long __cdecl ctl::interface_forwarder<struct "
          L"Windows::UI::Xaml::Hosting::IDesktopWindowXamlSource,class "
          L"DirectUI::DesktopWindowXamlSourceGenerated>::put_Content(struct "
          L"Windows::UI::Xaml::IUIElement *)"},
         &candidates[2].address,
         nullptr,
         true},
        {{L"public: long __cdecl "
          L"DirectUI::XamlRootGenerated::get_Content(struct "
          L"Windows::UI::Xaml::IUIElement * *)"},
         &candidates[3].address,
         nullptr,
         true},
        {{L"private: virtual long __cdecl ctl::interface_forwarder<struct "
          L"Windows::UI::Xaml::IXamlRoot,class "
          L"DirectUI::XamlRootGenerated>::get_Content(struct "
          L"Windows::UI::Xaml::IUIElement * *)"},
         &candidates[4].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"DirectUI::FrameworkElementGenerated::put_Name(struct HSTRING__ *)"},
         &candidates[5].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"DirectUI::FrameworkElementGenerated::get_Name(struct HSTRING__ * "
          L"*)"},
         &candidates[6].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"DirectUI::TextBlockGenerated::get_Text(struct HSTRING__ * *)"},
         &candidates[7].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"DirectUI::TextBlockGenerated::put_Text(struct HSTRING__ *)"},
         &candidates[8].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"DirectUI::TextBoxGenerated::put_Text(struct HSTRING__ *)"},
         &candidates[9].address,
         nullptr,
         true},
    };
    if (!WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks)))
        return 0;
    if (stopping.load())
        return 0;
    // The official resolver selects one match per literal. Reject aliases across
    // incompatible ABI categories and never hook the same address twice.
    std::vector<XamlCandidate> found;
    for (auto a : candidates) {
        if (!ExecutableInModule(mod, a.address))
            continue;
        auto it = std::find_if(found.begin(), found.end(), [&](auto const& q) {
            return q.address == a.address;
        });
        if (it != found.end()) {
            if (it->kind != a.kind)
                it->conflict = true;
            continue;
        }
        found.push_back(a);
    }
    size_t g = 0, p = 0, n = 0, s = 0;
    unsigned installed = 0, rootsOk = 0, namesOk = 0, textOk = 0;
    for (auto const& a : found) {
        if (a.conflict)
            continue;
        BOOL ok = FALSE;
        if (a.kind == Kind::RootGet && g < slots) {
            ok = Wh_SetFunctionHook(a.address,
                                    reinterpret_cast<void*>(rootGetHooks[g]),
                                    reinterpret_cast<void**>(&rootGet[g]));
            ++g;
        } else if (a.kind == Kind::RootPut && p < slots) {
            ok = Wh_SetFunctionHook(a.address,
                                    reinterpret_cast<void*>(rootPutHooks[p]),
                                    reinterpret_cast<void**>(&rootPut[p]));
            ++p;
        } else if ((a.kind == Kind::NameGet || a.kind == Kind::LabelGet) &&
                   n < slots) {
            getKind[n] = a.kind;
            ok = Wh_SetFunctionHook(a.address,
                                    reinterpret_cast<void*>(nameGetHooks[n]),
                                    reinterpret_cast<void**>(&nameGet[n]));
            ++n;
        } else if (a.kind != Kind::RootGet && a.kind != Kind::RootPut &&
                   a.kind != Kind::NameGet && a.kind != Kind::LabelGet &&
                   s < slots) {
            putKind[s] = a.kind;
            putLabel[s] = a.label;
            ok = Wh_SetFunctionHook(a.address,
                                    reinterpret_cast<void*>(stringPutHooks[s]),
                                    reinterpret_cast<void**>(&stringPut[s]));
            ++s;
        }
        if (ok) {
            ++installed;
            if (a.kind == Kind::RootGet || a.kind == Kind::RootPut)
                ++rootsOk;
            else if (a.kind == Kind::NameGet || a.kind == Kind::NamePut)
                ++namesOk;
            else
                ++textOk;
        }
        Wh_Log(L"TVPRO HOOK %ls %ls", a.label, ok ? L"registered" : L"skipped");
    }
    Wh_Log(
        L"TVPRO CAPABILITY root=%u name=%u text=%u (direct ABI still requires "
        L"calibration)",
        rootsOk, namesOk, textOk);
    // No visual work is enabled unless a discovery path exists.
    return (rootsOk || namesOk) ? installed : 0;
}


// Native Show calls are only session triggers; their opaque this/parameters
// are never interpreted as objects. The ABI is x64 and signatures are exact.
using ShowTaskFn = HRESULT(WINAPI*)(void*, void*, void*, int);
using ShowSwitcherFn = HRESULT(WINAPI*)(void*, void*, int);
static ShowTaskFn showTask{}, showGaming{};
static ShowSwitcherFn showSwitcher{};
static HRESULT WINAPI ShowTaskHook(void* self,
                                   void* manager,
                                   void* monitor,
                                   int flags) {
    if (!stopping.load() && nativeReady.load())
        BeginSession();
    auto hr = showTask(self, manager, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        TryCurrentWindow();
        Tick();
        Wh_Log(L"TVPRO SESSION TaskViewHost::Show hr=0x%08X",
               static_cast<unsigned>(hr));
    }
    return hr;
}
static HRESULT WINAPI ShowGamingHook(void* self,
                                     void* manager,
                                     void* monitor,
                                     int flags) {
    if (!stopping.load() && nativeReady.load())
        BeginSession();
    auto hr = showGaming(self, manager, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        TryCurrentWindow();
        Tick();
    }
    return hr;
}
static HRESULT WINAPI ShowSwitcherHook(void* self, void* monitor, int flags) {
    if (!stopping.load() && nativeReady.load())
        BeginSession();
    auto hr = showSwitcher(self, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        TryCurrentWindow();
        Tick();
    }
    return hr;
}
static unsigned InstallHost(HMODULE mod) {
    if (!mod)
        return 0;
    struct H {
        void* address{};
        void* hook;
        void** original;
    };
    H h[] = {{nullptr, reinterpret_cast<void*>(ShowTaskHook),
              reinterpret_cast<void**>(&showTask)},
             {nullptr, reinterpret_cast<void*>(ShowGamingHook),
              reinterpret_cast<void**>(&showGaming)},
             {nullptr, reinterpret_cast<void*>(ShowSwitcherHook),
              reinterpret_cast<void**>(&showSwitcher)}};
    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"public: virtual long __cdecl TaskViewHost::Show(struct "
          L"IImmersiveMonitorManager *,struct IImmersiveMonitor *,enum "
          L"ALL_UP_VIEW_FLAGS)"},
         &h[0].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl XamlGamingTaskViewHost::Show(struct "
          L"IImmersiveMonitorManager *,struct IImmersiveMonitor *,enum "
          L"ALL_UP_VIEW_FLAGS)"},
         &h[1].address,
         nullptr,
         true},
        {{L"public: virtual long __cdecl "
          L"VirtualDesktopSwitcherHost::Show(struct IImmersiveMonitor *,enum "
          L"VIRTUAL_DESKTOP_SWITCHER_INVOKE_DETAILS)"},
         &h[2].address,
         nullptr,
         true}};
    if (!WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks)) ||
        stopping.load())
        return 0;
    unsigned count = 0;
    for (size_t i = 0; i < ARRAYSIZE(h); ++i) {
        if (!ExecutableInModule(mod, h[i].address))
            continue;
        bool duplicate = false;
        for (size_t j = 0; j < ARRAYSIZE(h); ++j)
            if (i != j && h[i].address == h[j].address)
                duplicate = true;
        if (!duplicate &&
            Wh_SetFunctionHook(h[i].address, h[i].hook, h[i].original))
            ++count;
    }
    return count;
}
// No callback registered with a XAML event or timer can survive mod unload.
// The existing UI message pump supplies bounded, thread-affine work.
static decltype(&DispatchMessageW) dispatchOriginal{};
static decltype(&PeekMessageW) peekOriginal{};
static decltype(&LoadLibraryExW) loadOriginal{};
static HANDLE bootstrapEvent = nullptr, bootstrapStop = nullptr,
              bootstrapThread = nullptr;
static HMODULE xamlReference = nullptr, hostReference = nullptr;
static std::atomic<bool> shellConfirmed{false}, bootstrapDone{false};
static std::atomic<ULONGLONG> shellCheckAt{0};
static DWORD ShellPid() noexcept {
    DWORD pid = 0;
    if (auto hwnd = GetShellWindow())
        GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}
static void SignalBootstrap() noexcept {
    if (!stopping.load() && !bootstrapDone.load() && bootstrapEvent)
        SetEvent(bootstrapEvent);
}
static void CheckShellOnMessage() noexcept {
    if (bootstrapDone.load() || stopping.load())
        return;
    auto now = GetTickCount64();
    auto prev = shellCheckAt.load();
    if (now - prev < 250 || !shellCheckAt.compare_exchange_strong(prev, now))
        return;
    if (ShellPid() &&
        (!shellConfirmed.load() ||
         (GetModuleHandleW(L"Windows.UI.Xaml.dll") &&
          GetModuleHandleW(L"twinui.pcshell.dll"))))
        SignalBootstrap();
}
static void Pump() noexcept {
    if (stopping.load()) {
        if (local)
            Tick();
        return;
    }
    if (!nativeReady.load()) {
        CheckShellOnMessage();
        return;
    }
    if (local)
        Tick();
    else if (xamlThreadSeen && Session())
        TryCurrentWindow();
}
static LRESULT WINAPI DispatchHook(const MSG* msg) {
    const UINT message = msg ? msg->message : 0;
    const bool input = (message >= WM_KEYFIRST && message <= WM_KEYLAST) ||
                       message == WM_PASTE || message == WM_CUT ||
                       message == WM_IME_STARTCOMPOSITION ||
                       message == WM_IME_COMPOSITION ||
                       message == WM_IME_ENDCOMPOSITION ||
                       message == WM_LBUTTONUP || message == WM_KILLFOCUS;
    const bool geometryEvent =
        message == WM_DISPLAYCHANGE || message == WM_DPICHANGED;
    if (local && input) {
        auto error = GetLastError();
        ObserveInput(true, false, message == WM_IME_STARTCOMPOSITION ? 1 : 0);
        SetLastError(error);
    }
    auto r = dispatchOriginal(msg);
    auto error = GetLastError();
    if (local && (input || geometryEvent))
        ObserveInput(false, geometryEvent,
                     message == WM_IME_ENDCOMPOSITION || message == WM_KILLFOCUS
                         ? -1
                         : 0);
    Pump();
    SetLastError(error);
    return r;
}
static BOOL WINAPI
PeekHook(LPMSG msg, HWND hwnd, UINT min, UINT max, UINT remove) {
    auto r = peekOriginal(msg, hwnd, min, max, remove);
    auto error = GetLastError();
    if (local && (stopping.load() || r))
        Tick();
    else if (r && !nativeReady.load())
        CheckShellOnMessage();
    SetLastError(error);
    return r;
}
static HMODULE WINAPI LoadHook(LPCWSTR path, HANDLE file, DWORD flags) {
    auto module = loadOriginal(path, file, flags);
    auto error = GetLastError();
    // A successful load can bring target modules as dependencies too. Signal
    // only while bootstrap is pending. No symbol resolution in the loader hook.
    if (module)
        SignalBootstrap();
    SetLastError(error);
    return module;
}
static bool InstallInfrastructure() {
    auto user = GetModuleHandleW(L"user32.dll");
    auto base = GetModuleHandleW(L"kernelbase.dll");
    if (!user || !base)
        return false;
    auto dispatch = GetProcAddress(user, "DispatchMessageW");
    auto peek = GetProcAddress(user, "PeekMessageW");
    auto load = GetProcAddress(base, "LoadLibraryExW");
    bool d = dispatch &&
             Wh_SetFunctionHook(reinterpret_cast<void*>(dispatch),
                                reinterpret_cast<void*>(DispatchHook),
                                reinterpret_cast<void**>(&dispatchOriginal));
    bool p =
        peek && Wh_SetFunctionHook(reinterpret_cast<void*>(peek),
                                   reinterpret_cast<void*>(PeekHook),
                                   reinterpret_cast<void**>(&peekOriginal));
    bool l =
        load && Wh_SetFunctionHook(reinterpret_cast<void*>(load),
                                   reinterpret_cast<void*>(LoadHook),
                                   reinterpret_cast<void**>(&loadOriginal));
    Wh_Log(L"TVPRO INFRASTRUCTURE dispatch=%d peek=%d loader=%d", d, p, l);
    return (d || p) && l;
}
// Worker owns symbol resolution. Waits on events, not on a repeating timer.
// No WinRT objects are accessed here. Module references keep hook targets valid
// until Windhawk has removed the hooks; they are not references to this mod.
static DWORD WINAPI Bootstrap(void*) noexcept {
    try {
        HANDLE waits[] = {bootstrapStop, bootstrapEvent};
        while (!stopping.load()) {
            auto wait = WaitForMultipleObjects(ARRAYSIZE(waits), waits, FALSE,
                                               INFINITE);
            if (wait != WAIT_OBJECT_0 + 1 || stopping.load())
                break;
            auto pid = ShellPid();
            auto decision = tv3hardening::DecideBootstrap(
                stopping.load(), pid, GetCurrentProcessId(),
                GetModuleHandleW(L"Windows.UI.Xaml.dll") != nullptr,
                GetModuleHandleW(L"twinui.pcshell.dll") != nullptr);
            if (decision == tv3hardening::BootstrapAction::RejectProcess) {
                Wh_Log(L"TVPRO inactive: non-shell Explorer");
                break;
            }
            if (decision == tv3hardening::BootstrapAction::Stop)
                break;
            if (pid == GetCurrentProcessId())
                shellConfirmed.store(true);
            if (decision == tv3hardening::BootstrapAction::Wait)
                continue;
            if (!GetModuleHandleExW(0, L"Windows.UI.Xaml.dll",
                                    &xamlReference) ||
                !GetModuleHandleExW(0, L"twinui.pcshell.dll", &hostReference))
                break;
            auto start = GetTickCount64();
            auto xamlCount = InstallXaml(xamlReference);
            auto hostCount = stopping.load() ? 0 : InstallHost(hostReference);
            if (!stopping.load() &&
                tv3hardening::CanActivate(xamlCount, hostCount)) {
                BeginSession();
                if (Wh_ApplyHookOperations()) {
                    nativeReady.store(true);
                    Wh_Log(L"TVPRO READY 3.0.11 xaml=%u host=%u resolve_ms=%llu",
                           xamlCount, hostCount, GetTickCount64() - start);
                } else
                    Wh_Log(L"TVPRO INACTIVE apply hooks failed");
            } else
                Wh_Log(
                    L"TVPRO INACTIVE unsupported or incomplete symbols xaml=%u "
                    L"host=%u",
                    xamlCount, hostCount);
            break;
        }
    } catch (...) {
        Wh_Log(L"TVPRO INACTIVE bootstrap exception");
    }
    bootstrapDone.store(true);
    return 0;
}
static BOOL CALLBACK WakeWindow(HWND hwnd, LPARAM) {
    PostMessageW(hwnd, WM_NULL, 0, 0);
    return TRUE;
}
static void WakeThreads() {
    if (!registry)
        return;
    std::lock_guard lock(registry->mutex);
    for (auto* state : registry->threads)
        if (!state->cleaned.load() && state->Alive()) {
            PostThreadMessageW(state->tid, WM_NULL, 0, 0);
            EnumThreadWindows(state->tid, WakeWindow, 0);
        }
}
static bool AllClean() {
    if (!registry)
        return true;
    std::lock_guard lock(registry->mutex);
    for (auto* state : registry->threads)
        if (!state->cleaned.load() && state->Alive())
            return false;
    return true;
}
static void ReleaseBootstrap() noexcept {
    if (bootstrapThread) {
        CloseHandle(bootstrapThread);
        bootstrapThread = nullptr;
    }
    if (bootstrapEvent) {
        CloseHandle(bootstrapEvent);
        bootstrapEvent = nullptr;
    }
    if (bootstrapStop) {
        CloseHandle(bootstrapStop);
        bootstrapStop = nullptr;
    }
    if (hostReference) {
        FreeLibrary(hostReference);
        hostReference = nullptr;
    }
    if (xamlReference) {
        FreeLibrary(xamlReference);
        xamlReference = nullptr;
    }
}
}  // namespace tv3
BOOL Wh_ModInit() {
    using namespace tv3;
    auto pid = ShellPid();
    if (pid && pid != GetCurrentProcessId())
        return FALSE;
    try {
        registry = new Registry;
        registry->config = ReadConfig();
        stopping.store(false);
        bootstrapEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        bootstrapStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!bootstrapEvent || !bootstrapStop || !InstallInfrastructure()) {
            stopping.store(true);
            ReleaseBootstrap();
            delete registry;
            registry = nullptr;
            return FALSE;
        }
        return TRUE;
    } catch (...) {
        stopping.store(true);
        ReleaseBootstrap();
        delete registry;
        registry = nullptr;
        return FALSE;
    }
}
void Wh_ModAfterInit() {
    using namespace tv3;
    bootstrapThread = CreateThread(nullptr, 0, Bootstrap, nullptr, 0, nullptr);
    if (!bootstrapThread) {
        bootstrapDone.store(true);
        Wh_Log(L"TVPRO INACTIVE worker creation failed");
        return;
    }
    SignalBootstrap();
    Wh_Log(L"TVPRO WAITING for shell/native modules");
}
void Wh_ModSettingsChanged() {
    using namespace tv3;
    Guard guard;
    if (!guard || stopping.load() || !registry)
        return;
    try {
        auto config = ReadConfig();
        {
            std::lock_guard lock(registry->mutex);
            registry->config = config;
            ++generation;
        }
        BeginSession();
        WakeThreads();
    } catch (...) {
        Wh_Log(L"TVPRO SETTINGS update rejected");
    }
}
void Wh_ModBeforeUninit() {
    using namespace tv3;
    stopping.store(true);
    nativeReady.store(false);
    if (bootstrapStop)
        SetEvent(bootstrapStop);
    // HookSymbols is synchronous and not cancellable. Never unload executable
    // code while the worker still runs, even if symbol downloading is slow.
    if (bootstrapThread) {
        if (WaitForSingleObject(bootstrapThread, 2000) != WAIT_OBJECT_0) {
            Wh_Log(L"TVPRO CLEANUP waiting for in-flight symbol resolution");
            WaitForSingleObject(bootstrapThread, INFINITE);
        }
    }
    WakeThreads();
    if (local)
        Tick();
    auto until = GetTickCount64() + 2000;
    while (!AllClean() && GetTickCount64() < until) {
        Sleep(40);
        WakeThreads();
    }
    if (!AllClean())
        Wh_Log(
            L"TVPRO CLEANUP incomplete: UI thread did not restore; restart "
            L"Explorer if necessary");
    workGate.Close();
}
void Wh_ModUninit() {
    using namespace tv3;
    // New visual work is closed before hook removal. Do not destroy state
    // while a previously entered UI operation is still using it.
    while (!workGate.Idle())
        Sleep(10);
    unsigned uncleaned = 0;
    unsigned disposed = 0;
    // The engine has removed hooks. Do not release apartment-bound XAML state
    // from a foreign thread. An unresponsive/dead apartment remains a release gate.
    if (registry) {
        for (auto* state : registry->threads) {
            if (!state->cleaned.load())
                ++uncleaned;
            DisposeThread(state);
            ++disposed;
        }
        delete registry;
        registry = nullptr;
    }
    ReleaseBootstrap();
    Wh_Log(
        L"TVPRO END discovered=%u updateErrors=%u uncleanedThreadStates=%u "
        L"disposedThreadStates=%u",
        discovered.load(), appliedErrors.load(), uncleaned, disposed);
}


// Windhawk does not call Wh_ModUninit when Explorer itself exits. Every object
// with static or thread storage must therefore have a destructor that is safe
// under the loader lock after the other threads and XAML apartments are gone.
// Resource-owning Registry/ThreadState instances are heap-owned behind raw
// pointers and are explicitly destroyed during normal mod unload. At process
// exit the OS reclaims their memory without running their destructors.
// These assertions prevent future edits from silently adding a non-trivial
// global/thread-local destructor to the mod.
#define TV3_ASSERT_TRIVIAL_STORAGE(name)                                      \
    static_assert(std::is_trivially_destructible_v<decltype(tv3::name)>,      \
                  #name " must remain trivially destructible at process exit")

// Heap owners must remain pointers, never direct global instances.
TV3_ASSERT_TRIVIAL_STORAGE(registry);
TV3_ASSERT_TRIVIAL_STORAGE(local);
TV3_ASSERT_TRIVIAL_STORAGE(workGate);

// Native-hook tables and calibration state.
TV3_ASSERT_TRIVIAL_STORAGE(rootGet);
TV3_ASSERT_TRIVIAL_STORAGE(rootPut);
TV3_ASSERT_TRIVIAL_STORAGE(nameGet);
TV3_ASSERT_TRIVIAL_STORAGE(stringPut);
TV3_ASSERT_TRIVIAL_STORAGE(putKind);
TV3_ASSERT_TRIVIAL_STORAGE(getKind);
TV3_ASSERT_TRIVIAL_STORAGE(putLabel);
TV3_ASSERT_TRIVIAL_STORAGE(getVerified);
TV3_ASSERT_TRIVIAL_STORAGE(putVerified);
TV3_ASSERT_TRIVIAL_STORAGE(getVtLabel);
TV3_ASSERT_TRIVIAL_STORAGE(getVtEditor);
TV3_ASSERT_TRIVIAL_STORAGE(putVtLabel);
TV3_ASSERT_TRIVIAL_STORAGE(putVtEditor);
TV3_ASSERT_TRIVIAL_STORAGE(rootGetHooks);
TV3_ASSERT_TRIVIAL_STORAGE(rootPutHooks);
TV3_ASSERT_TRIVIAL_STORAGE(nameGetHooks);
TV3_ASSERT_TRIVIAL_STORAGE(stringPutHooks);
TV3_ASSERT_TRIVIAL_STORAGE(xamlThreadSeen);
TV3_ASSERT_TRIVIAL_STORAGE(discoveryErrors);
TV3_ASSERT_TRIVIAL_STORAGE(expectedFE);
TV3_ASSERT_TRIVIAL_STORAGE(expectedText);
TV3_ASSERT_TRIVIAL_STORAGE(expectedKind);
TV3_ASSERT_TRIVIAL_STORAGE(calibrating);
TV3_ASSERT_TRIVIAL_STORAGE(labelCalibrated);
TV3_ASSERT_TRIVIAL_STORAGE(editorCalibrated);
TV3_ASSERT_TRIVIAL_STORAGE(calibrationAttempts);
TV3_ASSERT_TRIVIAL_STORAGE(lastCalibration);
TV3_ASSERT_TRIVIAL_STORAGE(lastWindowTry);

// Session, work and discovery state.
TV3_ASSERT_TRIVIAL_STORAGE(stopping);
TV3_ASSERT_TRIVIAL_STORAGE(nativeReady);
TV3_ASSERT_TRIVIAL_STORAGE(generation);
TV3_ASSERT_TRIVIAL_STORAGE(discovered);
TV3_ASSERT_TRIVIAL_STORAGE(appliedErrors);
TV3_ASSERT_TRIVIAL_STORAGE(rootHits);
TV3_ASSERT_TRIVIAL_STORAGE(sessionUntil);
TV3_ASSERT_TRIVIAL_STORAGE(sessionEpoch);
TV3_ASSERT_TRIVIAL_STORAGE(lastBegin);
TV3_ASSERT_TRIVIAL_STORAGE(inside);
TV3_ASSERT_TRIVIAL_STORAGE(roots);
TV3_ASSERT_TRIVIAL_STORAGE(rootEpoch);
TV3_ASSERT_TRIVIAL_STORAGE(rootScans);
TV3_ASSERT_TRIVIAL_STORAGE(forcedRootScans);
TV3_ASSERT_TRIVIAL_STORAGE(eps);

// Hook trampolines, bootstrap handles and host function pointers.
TV3_ASSERT_TRIVIAL_STORAGE(showTask);
TV3_ASSERT_TRIVIAL_STORAGE(showGaming);
TV3_ASSERT_TRIVIAL_STORAGE(showSwitcher);
TV3_ASSERT_TRIVIAL_STORAGE(dispatchOriginal);
TV3_ASSERT_TRIVIAL_STORAGE(peekOriginal);
TV3_ASSERT_TRIVIAL_STORAGE(loadOriginal);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapEvent);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapStop);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapThread);
TV3_ASSERT_TRIVIAL_STORAGE(xamlReference);
TV3_ASSERT_TRIVIAL_STORAGE(hostReference);
TV3_ASSERT_TRIVIAL_STORAGE(shellConfirmed);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapDone);
TV3_ASSERT_TRIVIAL_STORAGE(shellCheckAt);

#undef TV3_ASSERT_TRIVIAL_STORAGE


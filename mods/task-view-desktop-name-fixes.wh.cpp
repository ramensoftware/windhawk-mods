// ==WindhawkMod==
// @id              task-view-desktop-name-fixes
// @name            Better Virtual Desktop Names
// @name:pt-BR      Melhores nomes de áreas de trabalho virtuais
// @description     See more of your virtual desktop names in Task View (Win+Tab), with adaptive text fitting, longer names, and smooth desktop-row scrolling from anywhere.
// @description:pt-BR Veja mais dos nomes das áreas de trabalho no Win+Tab, com ajuste automático do texto, nomes mais longos e rolagem suave da faixa de desktops em qualquer ponto.
// @version         3.0.11
// @author          Gabriel Eger
// @github          https://github.com/GabriielEger
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject -lole32 -loleaut32
// ==/WindhawkMod==
// SPDX-License-Identifier: GPL-3.0-only

// ==WindhawkModReadme==
/*
# Better Virtual Desktop Names

**Make Windows 11 Task View (Win+Tab) effortless to read and navigate.**

Give every virtual desktop a clear, descriptive name—without squeezing it into tiny labels—and scroll
smoothly through your desktop bar from anywhere in Task View, even while dragging a window to
another desktop. Everything works out of the box while keeping the native Windows 11 look and feel.

![Before and after / Antes e depois — illustrative comparison](https://raw.githubusercontent.com/GabriielEger/better-virtual-desktop-names/main/Better%20Virtual%20Desktop%20Names%20Comparison%20%28official%20image%29.png)

Illustrative comparison based on screenshots, with AI-assisted visual presentation; not an unmodified screenshot.

Comparação ilustrativa baseada em capturas de tela, com apresentação visual assistida por IA; não é uma captura sem tratamento.

## What you get

- **More readable desktop names:** automatically uses available width, reduces font size gently, or
  wraps text onto multiple lines only when needed—short names keep their normal native size.
- **Longer names out of the box:** the rename field allows up to 256 character positions by default
  (adjustable up to 4,096, or unlimited input). Windows still decides which names can be saved.
- **Scroll desktops from anywhere:** use the mouse wheel anywhere in Task View—over window previews,
  empty space, or even while holding and dragging a window—to smoothly scroll the virtual desktop
  row at Windows' native wheel pace.
- **Full name on hover:** hover over a shortened name to see the full text when supported.
- **Easier renaming:** a wider editing field gives you more room to type and review your name.
- **Six ready-to-use profiles:** works great on the adaptive default, with full customization when
  you want it.
- **Native Windows feel:** preserves the Task View layout, leaves Alt+Tab window titles untouched,
  and uses zero global mouse hooks.

## Get started

1. Enable the mod in Windhawk on Windows 11 (x64; ARM64 untested).
2. Open Task View with **Win+Tab**. If it was already open or the mod is still starting, close and
   reopen it once initialization finishes.
3. Click any desktop name to rename it (try `Project planning and research` or `Study — languages
   and notes`), or spin the mouse wheel anywhere in Task View—including while dragging a window—to
   glide through your desktops.

That's it. The adaptive profile, extended rename input, and smooth anywhere scrolling are enabled by
default for new installations.

## Make it yours

| Profile | What it does |
| --- | --- |
| Adaptive (default) | Uses available width, then gentle single-line reduction, wrapping at normal size, and finally wrapping with limited reduction. |
| Readability first | Favors wrapping at normal size. |
| Single line | Fits names on one line without wrapping. |
| Wrap at normal size | Wraps without reducing the font. |
| Width only | Uses more width without changing native typography. |
| Custom | Lets you choose the fitting behavior yourself. |

Open **Settings** to change the profile, text sizing, spacing, tooltip, rename, and navigation
options. Under **Navigation**, **Scroll virtual desktops from anywhere in Task View** is enabled by
default and can be toggled off at any time. You can also turn off longer names or choose a finite
input limit. A limit of 0 removes the rename field's input cap, not Windows' own validation. A
native limit already greater than the configured value is never reduced. Most characters use one
position; some, such as emoji, use more (UTF-16 counting).

## Good to know

- Designed for native Windows 11 Task View on x64; unsupported builds may leave it inactive.
- **Related mods:** Task View Customizer changes the broader desktop-list appearance and behavior
  (including scroll animation speed on the same desktop list); this mod focuses on per-name adaptive
  fitting, rename input, and XAML-local anywhere desktop-row scrolling. Taskbar Styler can apply
  fixed styles to the same controls, but cannot express the complete adaptive fitting strategy.
  CoverTabby provides a different switcher experience; its custom desktop gallery is not modified.
  Avoid competing rules or overlapping scroll settings on the same controls; running both together
  may alter scroll animation timing and compatibility is not guaranteed.
- Long names may still be rejected or shortened by Windows when saved. If a name cannot fit legibly,
  it may still show an ellipsis. The full-name tooltip is conditional on the available control and
  settings.
- Long names accepted and saved by Windows may remain after disabling the mod. Other Windows
  surfaces may display them truncated.
- Finish or cancel a long rename before reducing the limit or disabling the mod. Disable to return
  to the native appearance; if it does not fully return, save your work and restart Explorer.

No built-in telemetry or direct changes to stored desktop names.

---

## Português (Brasil)

**Deixe a Visão de Tarefas (Win+Tab) do Windows 11 muito mais fácil de ler e navegar.**

Dê nomes claros e descritivos a cada área de trabalho — sem espremer o texto em rótulos minúsculos
— e role suavemente a faixa de áreas de trabalho de qualquer ponto da Visão de Tarefas, inclusive
enquanto segura e arrasta uma janela para outro desktop. Tudo já vem pronto para usar, preservando
o visual nativo do Windows 11.

### O que você ganha

- **Nomes muito mais legíveis:** aproveita automaticamente a largura disponível e, apenas quando
  necessário, reduz suavemente a fonte ou quebra o texto em linhas — nomes curtos mantêm o tamanho
  nativo normal.
- **Nomes mais longos por padrão:** digite até 256 caracteres comuns no campo de renomeação
  (ajustável até 4.096 ou entrada sem limite). O Windows continua decidindo quais nomes podem ser
  salvos.
- **Role as áreas de trabalho de qualquer lugar:** use a roda do mouse em qualquer parte da Visão de
  Tarefas — sobre prévias de janelas, espaços vazios ou enquanto segura e arrasta uma janela — para
  rolar suavemente a faixa de desktops na cadência nativa do Windows.
- **Nome completo ao passar o mouse:** passe o mouse sobre um nome abreviado para ver o texto
  completo, quando suportado.
- **Renomeação mais confortável:** um campo mais largo facilita digitar e revisar o nome.
- **Seis estilos prontos:** funciona perfeitamente no modo adaptativo padrão, com personalização
  completa quando quiser.
- **Experiência nativa do Windows:** preserva o layout da Visão de Tarefas, não altera títulos de
  janelas no Alt+Tab e não usa ganchos globais de mouse.

### Como usar

1. Ative o mod no Windhawk, no Windows 11 (x64; ARM64 não homologado).
2. Abra a Visão de Tarefas com **Win+Tab**. Se já estiver aberta ou o mod ainda estiver
   inicializando, feche e abra novamente após a inicialização.
3. Clique no nome de uma área de trabalho para renomeá-la (experimente `Planejamento de projetos e
   pesquisa` ou `Estudos — idiomas e anotações`), ou gire a roda do mouse em qualquer ponto da Visão
   de Tarefas — inclusive arrastando uma janela — para navegar suavemente entre seus desktops.

O perfil Adaptativo, a ampliação do limite de entrada e a rolagem suave em qualquer ponto já vêm
ativos em novas instalações.

### Personalize do seu jeito

| Perfil | Resultado |
| --- | --- |
| Adaptativo (padrão) | Aproveita a largura, tenta redução suave em uma linha, quebra com fonte normal e depois quebra com redução limitada. |
| Legibilidade máxima | Prioriza a quebra com fonte normal. |
| Linha única | Ajusta o nome em uma linha, sem quebra. |
| Quebra com fonte normal | Divide o texto em linhas sem reduzir a fonte. |
| Somente largura | Amplia o espaço sem alterar a tipografia nativa. |
| Personalizado | Permite escolher individualmente os ajustes. |

Abra **Configurações** para alterar perfil, fonte, espaçamento, dica de nome completo, renomeação e
navegação. Em **Navegação**, **Rolar áreas de trabalho em qualquer parte da Visão de Tarefas** já
vem ativado por padrão e pode ser desativado a qualquer momento. Também é possível desativar os
nomes longos ou definir um limite finito. O valor 0 remove o limite do campo, não a validação do
Windows. Um limite nativo que já seja maior que o configurado nunca é reduzido. A maioria dos
caracteres ocupa uma posição; alguns, como emojis, ocupam mais de uma (contagem UTF-16).

### Informações úteis

- Feito para a Visão de Tarefas nativa do Windows 11 x64; builds incompatíveis podem manter o mod
  inativo.
- **Mods relacionados:** Task View Customizer personaliza a aparência e o comportamento geral da
  lista de áreas de trabalho (incluindo a velocidade da animação de rolagem na mesma lista); este
  mod se concentra no ajuste adaptativo de cada nome, na entrada de renomeação e na rolagem local
  do XAML em qualquer ponto da Visão de Tarefas. Taskbar Styler permite estilos fixos nos mesmos
  controles, mas não expressa toda a estratégia de ajuste adaptativo. CoverTabby oferece outra
  experiência de alternância; sua galeria personalizada não é modificada. Evite regras concorrentes
  ou ajustes de rolagem sobrepostos nos mesmos controles; usar ambos juntos pode alterar o tempo da
  animação de rolagem e a compatibilidade não é garantida.
- O Windows ainda pode rejeitar ou encurtar um nome ao salvar. Quando não houver espaço suficiente,
  as reticências podem permanecer. A dica de nome completo depende do controle e das configurações.
- Nomes longos aceitos e salvos pelo Windows podem permanecer após desativar o mod. Outras
  interfaces do Windows podem exibi-los truncados.
- Conclua ou cancele uma renomeação longa antes de reduzir o limite ou desativar o mod. Desative
  para voltar à aparência nativa; caso não retorne completamente, salve o trabalho e reinicie o
  Explorer.

Sem telemetria própria ou alterações diretas nos nomes armazenados.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- profile: adaptive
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
- customLimits: false
  $name: Override preset shrink limits
  $name:pt-BR: Personalizar limites de redução dos perfis
  $description: Use the reduction percentages and minimum font below instead of preset limits. Custom always uses these values.
  $description:pt-BR: Usa os percentuais e a fonte mínima abaixo em vez dos limites dos perfis. Personalizado sempre usa esses valores.
  #! $hideIf: {profile: custom}
- general:
  - ExpandWidth: true
    $name: Expand display name width (Custom profile)
    $name:pt-BR: Expandir largura do nome (perfil Personalizado)
    #! $showIf: {profile: custom}
  - WidthPercent: 100
    $name: Safe width (%; Custom profile)
    $name:pt-BR: Largura útil (%; perfil Personalizado)
    #! $min: 25
    #! $max: 100
    #! $showIf: {profile: custom}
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
- text:
  - NormalFont: "0"
    $name: Normal font (DIP; 0 = original)
    $name:pt-BR: Fonte normal (DIP; 0 = original)
    $description: 0 uses the native size. An explicit size is ignored when it does not fit the native row.
    $description:pt-BR: 0 usa a fonte original. Um tamanho explícito é ignorado quando não cabe na linha nativa.
    #! $float: true
    #! $min: 0
    #! $max: 32
    #! $hideIf: {profile: width}
  - SingleShrink: true
    $name: Fit on one line (Custom)
    $name:pt-BR: Ajustar em uma linha (Personalizado)
    #! $showIf: {profile: custom}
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
    #! $showIf: {profile: custom}
  - WrapShrink: true
    $name: Wrap and gently reduce text (Custom)
    $name:pt-BR: Quebrar e reduzir texto (Personalizado)
    $description: Allows wrapping and only reduces the font if necessary, even when stage 3 is disabled.
    $description:pt-BR: Permite quebra e só reduz a fonte se necessário, mesmo quando a etapa 3 está desativada.
    #! $showIf: {profile: custom}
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
    #! $hideIf: {profile: width}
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
    #! $hideIf: {profile: width}
  $name: Text appearance
  $name:pt-BR: Aparência do texto
- editor:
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
- navigation:
  - ScrollAnywhere: true
    $name: Scroll virtual desktops from anywhere in Task View
    $name:pt-BR: Rolar áreas de trabalho em qualquer parte da Visão de Tarefas
    $description: Enabled by default. Use the mouse wheel anywhere in Task View—including over window previews, empty space, or while dragging a window to another desktop—to smoothly scroll the virtual desktop row.
    $description:pt-BR: Ativo por padrão. Use a roda do mouse em qualquer parte da Visão de Tarefas — sobre prévias de janelas, espaços vazios ou enquanto arrasta uma janela para outra área de trabalho — para rolar suavemente a faixa de áreas de trabalho virtuais.
  $name: Navigation
  $name:pt-BR: Navegação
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
#include <cstdint>
#include <cstring>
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
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <utility>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <limits>
#include <cstddef>


// Owner-thread event token ledger.

namespace tv3events {
// The backend must use a live owner-thread identity (not a recycled TID alone)
// and keep the event source alive until every subscription is revoked. A failed
// Register must mean no registration occurred; if native success is ambiguous,
// the backend must fail closed before the adapter can be enabled.
enum class Event : unsigned { Loaded, SizeChanged, Text, Unloaded, Count };
enum class Phase { Idle, Attaching, Active, Detaching, Detached };
enum class Result { Complete, WrongThread, Stopping, Busy, Failed, Outstanding };
using Owner = std::uint64_t;
using Token = std::int64_t;

// All operations except RequestStop are serialized on the verified owner
// thread. Do not expose the object's lifetime to foreign-thread callers.
// Backend: Token Register(Event); bool Revoke(Event, Token); exceptions allowed.
// A false/throwing Revoke retains the token. No inference from weak failure.
class ElementEvents {
    static constexpr auto count = static_cast<unsigned>(Event::Count);
    const Owner owner_;
    std::array<std::optional<Token>, count> tokens_{};
    std::atomic<bool> stop_{false};
    Phase phase_ = Phase::Idle;
    unsigned active_ = 0;

    template<class Backend>
    Result RevokeAll(Backend& backend) noexcept {
        phase_ = Phase::Detaching;
        revoking_ = true;
        for (unsigned i = count; i > 0; --i) {
            auto& token = tokens_[i - 1];
            if (!token) continue;
            try {
                if (backend.Revoke(static_cast<Event>(i - 1), *token))
                    token.reset();
            } catch (...) { /* keep token for retry */ }
        }
        revoking_ = false;
        if (Outstanding()) return Result::Outstanding;
        phase_ = Phase::Detached;
        return Result::Complete;
    }
public:
    explicit ElementEvents(Owner owner) noexcept : owner_(owner) {}
    ElementEvents(const ElementEvents&) = delete;
    ElementEvents& operator=(const ElementEvents&) = delete;
    // The owner must enforce CanRelease before destruction.
    void RequestStop() noexcept { stop_.store(true); }
    unsigned Outstanding() const noexcept {
        unsigned n = 0;
        for (auto const& token : tokens_) n += token.has_value();
        return n;
    }
    bool CanRelease(Owner current) const noexcept {
        return owner_ && current == owner_ && active_ == 0 && Outstanding() == 0 &&
               (phase_ == Phase::Idle || phase_ == Phase::Detached);
    }
    template<class Backend>
    Result Attach(Owner current, Backend& backend) noexcept {
        if (!owner_ || current != owner_) return Result::WrongThread;
        if (stop_.load()) return Result::Stopping;
        if (phase_ != Phase::Idle || active_) return Result::Busy;
        phase_ = Phase::Attaching;
        for (unsigned i = 0; i < count; ++i) {
            if (stop_.load()) {
                auto r = RevokeAll(backend);
                return r == Result::Complete ? Result::Stopping : r;
            }
            try {
                tokens_[i] = backend.Register(static_cast<Event>(i));
            } catch (...) {
                auto r = RevokeAll(backend);
                return r == Result::Complete ? Result::Failed : r;
            }
        }
        if (stop_.load()) {
            auto r = RevokeAll(backend);
            return r == Result::Complete ? Result::Stopping : r;
        }
        phase_ = Phase::Active;
        return Result::Complete;
    }
    // Callback invokes only invalidation; not arbitrary XAML property writes.
    // No mutation during registration/revocation or nested callback execution.
    // A stop arriving after entry requires the caller's owner-thread drain.
    template<class Invalidate>
    bool Dispatch(Owner current, Invalidate&& invalidate) noexcept {
        if (current != owner_ || phase_ != Phase::Active || stop_.load() || active_)
            return false;
        ++active_;
        struct Exit { unsigned& n; ~Exit() { --n; } } exit{active_};
        try { std::forward<Invalidate>(invalidate)(); return true; }
        catch (...) { return false; }
    }
    template<class Backend>
    Result Detach(Owner current, Backend& backend) noexcept {
        if (!owner_ || current != owner_) return Result::WrongThread;
        RequestStop();
        // Includes reentrant detach from inside Register/Revoke or callback.
        if (active_ || phase_ == Phase::Attaching || revoking_) return Result::Busy;
        return RevokeAll(backend);
    }
private:
    bool revoking_ = false;
};
} // namespace tv3events



namespace tv3events {
// Owner-thread-only invalidation coalescer. The transport must enqueue, never
// call Drain synchronously. Failed posts preserve the reason mask for retry.
// No timer, delegate, HWND, worker, or foreign-thread callback is owned here.
class DeferredEvents {
public:
    using Mask = std::uint32_t;
private:
    Mask pending_ = 0;
    bool posted_ = false, draining_ = false, stopped_ = false;
public:
    DeferredEvents() = default;
    DeferredEvents(const DeferredEvents&) = delete;
    DeferredEvents& operator=(const DeferredEvents&) = delete;
    template<class Post>
    bool Retry(Post&& post) noexcept {
        if (stopped_ || !pending_) return false;
        if (posted_ || draining_) return true;
        // Set first to avoid duplicate posts during reentrancy. A transport
        // that dispatches inline violates the contract; Drain rejects while
        // the call to Post is in progress.
        posted_ = true;
        posting_ = true;
        try { if (!std::forward<Post>(post)()) posted_ = false; }
        catch (...) { posted_ = false; }
        posting_ = false;
        return posted_;
    }
    template<class Post>
    bool Invalidate(Mask reasons, Post&& post) noexcept {
        if (stopped_ || !reasons) return false;
        pending_ |= reasons;
        return Retry(std::forward<Post>(post));
    }
    // The owner consumes a delivered message, not an arbitrary call to Drain.
    // Events raised during Update remain pending for one more deferred pass.
    // If Update throws, retain the original reasons for an explicit retry.
    template<class Update, class Post>
    bool Drain(Update&& update, Post&& post) noexcept {
        if (stopped_ || draining_ || posting_ || !posted_) return false;
        posted_ = false;
        auto reasons = std::exchange(pending_, 0);
        if (!reasons) return false;
        draining_ = true;
        bool ok = true;
        try { std::forward<Update>(update)(reasons); }
        catch (...) { ok = false; if (!stopped_) pending_ |= reasons; }
        draining_ = false;
        if (ok && pending_) Retry(std::forward<Post>(post));
        return ok;
    }
    // Stop deliberately does not pretend the OS removed a posted message.
    // Host must separately drain/destroy its transport before DLL unload.
    void Stop() noexcept { stopped_ = true; pending_ = 0; posted_ = false; }
    Mask Pending() const noexcept { return pending_; }
    bool Posted() const noexcept { return posted_; }
    bool Busy() const noexcept { return posting_ || draining_; }
    bool Stopped() const noexcept { return stopped_; }
private:
    bool posting_ = false;
};
} // namespace tv3events



namespace tv3events {
// Each delegate captures its own shared witness. The ledger holds weak
// witnesses only. Even when an API reports successful revocation, a delegate
// still retained by its source is observable and prevents local release.
// This is a necessary condition, NOT proof of global/native quiescence.
template<unsigned Count>
class CallbackWitness {
    struct Lifetime {};
    std::array<std::weak_ptr<Lifetime>, Count> refs_{};
public:
    auto New(unsigned slot) {
        if (slot >= Count || !refs_[slot].expired())
            throw std::logic_error("delegate slot still alive or invalid");
        auto life = std::make_shared<Lifetime>();
        refs_[slot] = life;
        return life;
    }
    unsigned Live() const noexcept {
        unsigned n = 0;
        for (const auto& ref : refs_) n += !ref.expired();
        return n;
    }
};
} // namespace tv3events


// Native element-event adapter. Optional owner-only early notification; deferred fallback always retained.
// Win32 defines GetCurrentTime; XAML animation projections use that name.

namespace tv3events::native {
namespace x = winrt::Windows::UI::Xaml;
namespace c = x::Controls;
namespace f = winrt::Windows::Foundation;
constexpr unsigned count = static_cast<unsigned>(Event::Count);
constexpr auto Bit(Event e) noexcept { return 1u << static_cast<unsigned>(e); }

// A live handle prevents a recycled thread ID from masquerading as our owner.
// This type is constructed on the owner thread, not inferred from an HWND.
class OwnerThread {
    const DWORD tid_ = GetCurrentThreadId();
    winrt::handle thread_ {OpenThread(SYNCHRONIZE | THREAD_QUERY_LIMITED_INFORMATION,
                                    FALSE, tid_)};
public:
    OwnerThread() {
        if (!thread_) winrt::throw_last_error();
        if (!Current()) throw std::runtime_error("invalid owner thread");
    }
    Owner Id() const noexcept { return tid_; }
    bool Current() const noexcept {
        return thread_ && GetCurrentThreadId() == tid_ &&
            GetThreadId(thread_.get()) == tid_ &&
            GetProcessIdOfThread(thread_.get()) == GetCurrentProcessId() &&
            WaitForSingleObject(thread_.get(), 0) == WAIT_TIMEOUT;
    }
    bool Owns(HWND hwnd) const noexcept {
        DWORD pid = 0;
        return Current() && hwnd && GetWindowThreadProcessId(hwnd, &pid) == tid_ &&
            pid == GetCurrentProcessId();
    }
};

// Private owner HWND transport. Posts carry no pointers.
using EarlyNotify = void (*)(HWND, Event, void*) noexcept;
struct State {
    const OwnerThread owner;
    const HWND endpoint;
    const UINT message;
    const EarlyNotify early;
    void* const cookie;
    const std::atomic<bool>* const deliveryStopped;
    ElementEvents ledger{owner.Id()};
    DeferredEvents queue;
    explicit State(HWND hwnd, UINT msg, EarlyNotify notify = nullptr, void* context = nullptr,
                   const std::atomic<bool>* stopped = nullptr)
        : endpoint(hwnd), message(msg), early(notify), cookie(context), deliveryStopped(stopped) {
        if (!owner.Owns(hwnd) || msg < WM_APP || msg > 0xBFFF)
            throw std::invalid_argument("private owner HWND/message required");
    }
    bool DeliveryStopped() const noexcept { return deliveryStopped && deliveryStopped->load(); }
    bool Post() noexcept {
        if (DeliveryStopped()) return false;
        const bool ok = owner.Owns(endpoint) &&
                        PostMessageW(endpoint, message, 0, 0) != FALSE;
        return ok;
    }
    void Notify(Event event) noexcept {
        if (DeliveryStopped()) return;
        if (!owner.Current()) {
            return;
        }
        ledger.Dispatch(owner.Id(), [&] {
            queue.Invalidate(Bit(event), [&] { return Post(); });
            // Never bypass the deferred fallback or the owner/ledger gate.
            // Host may run only a bounded, target-specific early operation.
            if (early && event != Event::Unloaded) early(endpoint, event, cookie);
        });
    }
};

// Query the SDK-defined interface, not a private implementation pointer or
// guessed slot. C++/WinRT projected event removals can be noexcept/void; the
// generated ABI returns HRESULT. Resolve the source only on its owner; do
// not prolong the lifetime of a control through event subscriptions.
template<class Interface>
auto Abi(Interface const& value) noexcept {
    using AbiType = typename winrt::impl::abi<Interface>::type;
    return reinterpret_cast<AbiType*>(winrt::get_abi(value));
}

class NativeElementEvents {
    std::shared_ptr<State> state_;
    winrt::weak_ref<x::FrameworkElement> element_;
    bool editor_ = false;
    CallbackWitness<count> witnesses_;
public:
    NativeElementEvents(x::FrameworkElement const& element, HWND endpoint, UINT msg,
                        EarlyNotify early = nullptr, void* cookie = nullptr,
                        const std::atomic<bool>* deliveryStopped = nullptr)
        : state_(std::make_shared<State>(endpoint, msg, early, cookie, deliveryStopped)),
          element_(winrt::make_weak(element)) {
        if (!element || !element.Dispatcher().HasThreadAccess())
            throw std::invalid_argument("element must belong to the owner apartment");
        editor_ = static_cast<bool>(element.try_as<c::TextBox>());
        if (!editor_ && !element.try_as<c::TextBlock>())
            throw std::invalid_argument("only TextBlock/TextBox supported");
    }
    NativeElementEvents(NativeElementEvents const&) = delete;
    NativeElementEvents& operator=(NativeElementEvents const&) = delete;

private:
    friend class tv3events::ElementEvents;
    // Backend for ElementEvents. Each handler retains shared callback state,
    // never a raw pointer to this adapter. A weak lifetime witness exposes
    // retained delegates even after reported successful token revocation.
    Token Register(Event e) {
        if (!state_->owner.Current()) throw std::logic_error("wrong thread");
        auto element = element_.get();
        if (!element) throw std::logic_error("event source expired");
        auto life = witnesses_.New(static_cast<unsigned>(e));
        auto state = state_;
        switch (e) {
        case Event::Loaded:
            return element.Loaded(x::RoutedEventHandler{
                [state, life](f::IInspectable const&, x::RoutedEventArgs const&) noexcept {
                    (void)life; state->Notify(Event::Loaded);
                }}).value;
        case Event::SizeChanged:
            return element.SizeChanged(x::SizeChangedEventHandler{
                [state, life](f::IInspectable const&, x::SizeChangedEventArgs const&) noexcept {
                    (void)life; state->Notify(Event::SizeChanged);
                }}).value;
        case Event::Text:
            if (editor_) {
                auto box = element.as<c::TextBox>();
                return box.TextChanged(c::TextChangedEventHandler{
                    [state, life](f::IInspectable const&, c::TextChangedEventArgs const&) noexcept {
                        (void)life; state->Notify(Event::Text);
                    }}).value;
            }
            return element.RegisterPropertyChangedCallback(c::TextBlock::TextProperty(),
                x::DependencyPropertyChangedCallback{
                    [state, life](x::DependencyObject const&, x::DependencyProperty const&) noexcept {
                        (void)life; state->Notify(Event::Text);
                    }});
        case Event::Unloaded:
            return element.Unloaded(x::RoutedEventHandler{
                [state, life](f::IInspectable const&, x::RoutedEventArgs const&) noexcept {
                    (void)life; state->Notify(Event::Unloaded);
                }}).value;
        default: throw std::invalid_argument("event");
        }
    }
    bool Revoke(Event e, Token value) noexcept {
        if (!state_->owner.Current()) return false;
        try {
            auto element = element_.get();
            if (!element) return !witnesses_.Live();
            auto framework = element.as<x::IFrameworkElement>();
            const winrt::event_token token{value};
            HRESULT hr = E_INVALIDARG;
            switch (e) {
            case Event::Loaded: hr = Abi(framework)->remove_Loaded(token); break;
            case Event::SizeChanged: hr = Abi(framework)->remove_SizeChanged(token); break;
            case Event::Unloaded: hr = Abi(framework)->remove_Unloaded(token); break;
            case Event::Text:
                if (editor_) {
                    auto editor = element.as<c::ITextBox>();
                    hr = Abi(editor)->remove_TextChanged(token);
                } else {
                    auto dependency = element.as<x::IDependencyObject2>();
                    auto property = c::TextBlock::TextProperty();
                    hr = Abi(dependency)->UnregisterPropertyChangedCallback(winrt::get_abi(property), value);
                }
                break;
            default: return false;
            }
            return SUCCEEDED(hr);
        } catch (...) { return false; }
    }
public:
    Result Attach() noexcept {
        if (!state_->owner.Current()) return Result::WrongThread;
        const auto result = state_->ledger.Attach(state_->owner.Id(), *this);
        if (result == Result::Complete && witnesses_.Live() != count) {
            const auto rollback = Detach();
            return rollback == Result::Complete ? Result::Failed : rollback;
        }
        if (result != Result::Complete && result != Result::Busy && witnesses_.Live())
            return Result::Outstanding;
        return result;
    }
    Result Detach() noexcept {
        if (!state_->owner.Current()) return Result::WrongThread;
        state_->ledger.RequestStop();
        state_->queue.Stop();
        if (state_->queue.Busy()) return Result::Busy;
        const auto result = state_->ledger.Detach(state_->owner.Id(), *this);
        if (result != Result::Complete) return result;
        return witnesses_.Live() ? Result::Outstanding : Result::Complete;
    }
    template<class Update>
    bool Drain(Update&& update) noexcept {
        if (!state_->owner.Current()) return false;
        return state_->queue.Drain(std::forward<Update>(update), [&] { return state_->Post(); });
    }
    bool RetryPost() noexcept {
        return state_->owner.Current() && state_->queue.Retry([&] { return state_->Post(); });
    }
    bool CanRelease() const noexcept {
        return state_->owner.Current() && !state_->queue.Busy() &&
               !state_->queue.Posted() && !state_->queue.Pending() &&
               state_->ledger.CanRelease(state_->owner.Id()) && !witnesses_.Live();
    }
    unsigned LiveDelegates() const noexcept { return witnesses_.Live(); }
};
} // namespace tv3events::native


namespace tv3events::native {
// The event is documented only for these two virtualization panels. Unknown
// templates must keep the root discovery fallback instead of silently losing it.
inline bool SupportsContainerEvents(c::ListView const& list) {
    if (!list || !list.IsLoaded()) return false;
    auto panel = list.ItemsPanelRoot();
    return panel && (panel.try_as<c::ItemsStackPanel>() || panel.try_as<c::ItemsWrapGrid>());
}
class NativeListEvents {
    OwnerThread owner_;
    winrt::weak_ref<c::ListView> source_;
    CallbackWitness<2> witnesses_;
    std::optional<winrt::event_token> content_, unloaded_;
    bool attached_ = false;
public:
    unsigned LiveDelegates() const noexcept { return witnesses_.Live(); }
    bool Matches(c::ListView const& list) const {
        return attached_ && owner_.Current() && source_.get() == list && SupportsContainerEvents(list);
    }
    template<class Notify>
    bool Attach(c::ListView const& list, Notify notify) noexcept {
        try {
            if (!owner_.Current() || content_ || unloaded_ || witnesses_.Live() || !SupportsContainerEvents(list)) return false;
            source_ = winrt::make_weak(list);
            auto a = witnesses_.New(0);
            content_ = list.ContainerContentChanging(
                [notify, a](c::ListViewBase const&, c::ContainerContentChangingEventArgs const&) noexcept {
                    (void)a; notify(false);
                });
            auto b = witnesses_.New(1);
            unloaded_ = list.Unloaded(x::RoutedEventHandler{
                [notify, b](auto const&, auto const&) noexcept { (void)b; notify(true); }});
            attached_ = true;
            return true;
        } catch (...) { return false; }
    }
    bool Detach() noexcept {
        if (!owner_.Current()) return false;
        attached_ = false;
        try {
            if (auto list = source_.get()) {
                if (content_) list.ContainerContentChanging(*content_);
                if (unloaded_) list.Unloaded(*unloaded_);
            }
            if (witnesses_.Live()) return false;
            content_.reset(); unloaded_.reset(); source_ = {};
            return true;
        } catch (...) { return false; }
    }
};
} // namespace tv3events::native


// Pure policy module.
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


// Pure, testable native-slot budget. Never use post-application label width.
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


// Pure, extension-only policy. 0 is the XAML unlimited sentinel.
namespace tv3rename {
constexpr int Extend(int native, int requested) noexcept {
    if (native <= 0 || requested < 0 || requested > 4096)
        return native;
    return requested == 0 || requested > native ? requested : native;
}
}  // namespace tv3rename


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
// Capped exponential backoff for the cancellable bootstrap worker only.
constexpr unsigned NextBootstrapDelay(unsigned current) noexcept {
    return current >= 500 ? 1000 : current * 2;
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
// Inspect owner-local ledgers only after the real thread handle is signaled.
// Empty ledgers contain no apartment-bound objects or delegate witnesses;
// preserve a previous restoration failure even if the records are now empty.
template<class State>
bool ReapableEmptyDeadOwner(State const& state) noexcept {
    return state.Dead() && state.entries.empty() && state.pendingRoots.empty() &&
           state.restored && !state.abandoned;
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
// Cooperative limits for deferred root discovery. Pure scheduling state;
// XAML identity and thread ownership are verified separately by the adapter.
struct RootBudget {
    unsigned epoch{}, admitted{}, searches{};
    void Sync(unsigned current) noexcept {
        if (epoch != current) { epoch = current; admitted = searches = 0; }
    }
    bool Admit(unsigned current, bool showThread) noexcept {
        Sync(current);
        if (admitted >= (showThread ? 8u : 4u)) return false;
        ++admitted;
        return true;
    }
    bool Search(unsigned current, bool showThread) noexcept {
        Sync(current);
        if (searches >= (showThread ? 12u : 6u)) return false;
        ++searches;
        return true;
    }
};
// Distinguish a new mismatch from the same failed observation, without
// retaining oversized names. Exact equality is used for measurable names.
template <class Text>
struct TextObservation {
    std::optional<Text> last;
    size_t length{};
    bool mismatch = false;
    void Reset() noexcept { last.reset(); mismatch = false; }
    bool Changed(Text const& text, bool matchesApplied) {
        if (matchesApplied) { Reset(); return false; }
        const auto size = text.size();
        if (mismatch && length == size &&
            (size > maxText || (last && *last == text))) return false;
        if (size <= maxText) last = text;
        else last.reset();
        length = size;
        mismatch = true;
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


namespace tv3eventpolicy {
// A posted message that was dispatched is no longer outstanding, even
// if a nested loop made the handler unable to perform the requested work.
constexpr bool ConsumeWake(bool update, bool blocked, bool& posted, bool& rerun) noexcept {
    if (update) posted = false;
    if (blocked) rerun = true;
    return !blocked;
}
// A proved non-Auto native cell can be fitted on its first valid sample.
// Ambiguous Auto geometry requires a second matching sample, separated by
// one scheduling interval rather than a blanket delay for every control.
constexpr bool FirstGeometryReady(bool explicitSafe, bool sameSample,
                                  std::uint64_t elapsed) noexcept {
    return explicitSafe || (sameSample && elapsed >= 16);
}
// Fast bounded initial discovery. Six attempts, no permanent polling.
constexpr unsigned maxRootAttempts = 6;
constexpr std::uint64_t RootRetry(unsigned attempts) noexcept {
    return attempts == 5 ? 512 :
           attempts >= 1 && attempts < 5 ? (16ull << (attempts - 1)) : 0;
}
// Broaden only a finite in-session search on the actual XAML owner; never
// use an unbounded scan of other Explorer roots.
constexpr unsigned CrossThreadNodes(unsigned attempt) noexcept {
    return attempt <= 1 ? 128 : attempt <= 3 ? 256 : 512;
}
constexpr bool RetryMaterialization(unsigned targets, bool session, unsigned attempts) noexcept {
    return !targets && session && attempts < 5;
}
// Only explicit target events may request an inline pass. Editor text work
// that changes font metrics stays deferred to preserve the IME ordering.
constexpr bool EarlyTargetAllowed(bool loadedEvent, bool sizeEvent, bool textEvent,
                                  bool editor, bool editorShrink, bool haveGeometry) noexcept {
    return loadedEvent || (sizeEvent && !haveGeometry) ||
           (textEvent && (!editor || !editorShrink));
}
// A container event may precede application of the native item template.
// Reopen the existing layout fallback only during this short materialization window.
constexpr std::uint64_t ContainerMaterializationUntil(std::uint64_t now) noexcept { return now + 250; }
constexpr bool AllowRootLayout(bool listActive, std::uint64_t now, std::uint64_t materializeUntil) noexcept {
    return !listActive || now < materializeUntil;
}
// Keep an independently scheduled list subscription alive through early walks
// and the cooldown. Only a deferred owner pass may attempt the binding.
enum class ListProbeAction { Cancel, Wait, Bind };
constexpr ListProbeAction PlanListProbe(bool eligible, bool inlinePass,
                                       std::uint64_t now, std::uint64_t due) noexcept {
    if (!eligible) return ListProbeAction::Cancel;
    return inlinePass || now < due ? ListProbeAction::Wait : ListProbeAction::Bind;
}
// A synchronous return through a private window is the normal unload barrier.
// An exited owner with no callback witnesses can be abandoned without releasing
// apartment-bound records. Never treat a live delegate as safe to unmap.
enum class EndpointEnd { Active, Closing, Detached, Lost };
enum class CleanupAction { Done, Send, Recover, DisposeEmptyDead, AbandonDead, Wait };
constexpr CleanupAction OwnerCleanup(bool cleaned, bool dead, bool alive,
                                      EndpointEnd end, bool empty, bool endpointOwned,
                                      bool recoveryOwned, unsigned witnesses) noexcept {
    if (dead) {
        if (witnesses) return CleanupAction::Wait;
        return empty ? CleanupAction::DisposeEmptyDead : CleanupAction::AbandonDead;
    }
    if (cleaned && end == EndpointEnd::Active && !endpointOwned && !recoveryOwned)
        return CleanupAction::Done;
    if (!alive || end == EndpointEnd::Closing) return CleanupAction::Wait;
    return endpointOwned || recoveryOwned ? CleanupAction::Send : CleanupAction::Recover;
}
} // namespace tv3eventpolicy


namespace tv3scroll {
constexpr double kDefaultPixelsPerNotch = 160.0;
constexpr double kMinOffsetChange = 0.01;
constexpr double kWheelUnit = 120.0;
constexpr unsigned kMaxAncestorHops = 64;
constexpr unsigned kMaxScrollDiscoveryAttempts = 6;
constexpr uint64_t kBurstWindowMs = 450;
constexpr unsigned kDefaultWheelScrollLines = 3;
constexpr unsigned kWheelPageScroll = 0xFFFFFFFFu;
constexpr double kMinPixelsPerLine = 48.0;
constexpr double kViewportFractionPerLine = 0.05;
constexpr double kMaxViewportFractionPerNotch = 0.85;

// Match Windows XAML ScrollViewer native wheel distance: ~15% of ViewportWidth
// at the default 3-line setting (5% per line), honoring SPI_GETWHEELSCROLLLINES
// (including WHEEL_PAGESCROLL) with safe lower/upper bounds.
inline double ComputePixelsPerNotch(
    double viewportWidth,
    unsigned wheelScrollLines = kDefaultWheelScrollLines) noexcept {
    if (!std::isfinite(viewportWidth) || viewportWidth <= 0.0)
        return kDefaultPixelsPerNotch;
    if (wheelScrollLines == 0)
        return 0.0;
    const double pageStep =
        std::max(kDefaultPixelsPerNotch, viewportWidth * kMaxViewportFractionPerNotch);
    if (wheelScrollLines == kWheelPageScroll)
        return pageStep;
    const double lines = static_cast<double>(std::min(wheelScrollLines, 100u));
    const double byViewport = viewportWidth * kViewportFractionPerLine * lines;
    const double byFloor = kMinPixelsPerLine * lines;
    return std::min(std::max(byViewport, byFloor), pageStep);
}

struct TargetResult {
    bool move = false;
    double target = 0.0;
};

// Pure deterministic LTR horizontal scroll calculation using the native
// ScrollableWidth span. Positive vertical wheel delta scrolls toward earlier
// desktops (smaller offset); negative scrolls toward later desktops.
inline TargetResult ComputeTarget(double currentOffset,
                                  double scrollableWidth,
                                  double wheelDelta,
                                  double pixelsPerNotch = kDefaultPixelsPerNotch,
                                  bool isRtl = false) noexcept {
    if (isRtl)
        return {false, currentOffset};
    if (!std::isfinite(currentOffset) || !std::isfinite(scrollableWidth) ||
        !std::isfinite(wheelDelta) || !std::isfinite(pixelsPerNotch))
        return {false, currentOffset};
    if (scrollableWidth <= 0.0 || pixelsPerNotch <= 0.0 || wheelDelta == 0.0)
        return {false, currentOffset};
    // Reject transient incoherent samples instead of forcing a repair jump.
    if (currentOffset < -kMinOffsetChange ||
        currentOffset > scrollableWidth + kMinOffsetChange)
        return {false, currentOffset};
    const double base = std::clamp(currentOffset, 0.0, scrollableWidth);
    const double notches = wheelDelta / kWheelUnit;
    const double requested = base - notches * pixelsPerNotch;
    if (!std::isfinite(requested))
        return {false, base};
    const double target = std::clamp(requested, 0.0, scrollableWidth);
    if (std::fabs(target - base) < kMinOffsetChange)
        return {false, base};
    return {true, target};
}

// Compatibility overload for extent/viewport inputs (pure tests and prototype).
inline TargetResult ComputeTargetFromExtent(
    double currentOffset,
    double extentWidth,
    double viewportWidth,
    double wheelDelta,
    double pixelsPerNotch = kDefaultPixelsPerNotch,
    bool isRtl = false) noexcept {
    if (!std::isfinite(extentWidth) || !std::isfinite(viewportWidth) ||
        extentWidth < 0.0 || viewportWidth < 0.0)
        return {false, currentOffset};
    const double span = std::max(0.0, extentWidth - viewportWidth);
    return ComputeTarget(currentOffset, span, wheelDelta, pixelsPerNotch, isRtl);
}

// Minimal bounded per-binding offset reconciliation for rapid wheel bursts
// where native HorizontalOffset readback may lag an accepted ChangeView by
// a frame. Automatically resets on native movement, expiry, or viewer change.
struct BurstState {
    bool hasPending = false;
    double lastObserved = 0.0;
    double lastRequested = 0.0;
    uint64_t lastRequestMs = 0;
};

inline void ResetBurst(BurstState& state) noexcept {
    state = {};
}

inline double EffectiveOffset(BurstState& state,
                              double observedOffset,
                              double scrollableWidth,
                              uint64_t nowMs,
                              double wheelDelta = 0.0,
                              uint64_t windowMs = kBurstWindowMs) noexcept {
    if (!std::isfinite(observedOffset) || !std::isfinite(scrollableWidth) ||
        scrollableWidth <= 0.0) {
        ResetBurst(state);
        return observedOffset;
    }
    if (state.hasPending) {
        const bool expired =
            nowMs < state.lastRequestMs || (nowMs - state.lastRequestMs) > windowMs;
        if (expired || !std::isfinite(state.lastObserved) ||
            !std::isfinite(state.lastRequested)) {
            ResetBurst(state);
            return observedOffset;
        }
        const double lo =
            std::min(state.lastObserved, state.lastRequested) - kMinOffsetChange;
        const double hi =
            std::max(state.lastObserved, state.lastRequested) + kMinOffsetChange;
        // Outside our in-flight animation envelope -> external/native scroll moved it.
        if (observedOffset < lo || observedOffset > hi) {
            ResetBurst(state);
            return observedOffset;
        }
        // Animation already settled at the requested target.
        if (std::fabs(observedOffset - state.lastRequested) < kMinOffsetChange) {
            ResetBurst(state);
            return observedOffset;
        }
        // Reversal mid-animation: once the strip has visibly started moving,
        // reverse from the current visual position instead of continuing forward.
        const double pendingDir = state.lastRequested - state.lastObserved;
        const bool isOpposite =
            std::isfinite(wheelDelta) && wheelDelta != 0.0 &&
            ((pendingDir > 0.0 && wheelDelta > 0.0) ||
             (pendingDir < 0.0 && wheelDelta < 0.0));
        const bool visiblyMoved =
            std::fabs(observedOffset - state.lastObserved) >= kMinOffsetChange;
        if (isOpposite && visiblyMoved) {
            ResetBurst(state);
            return observedOffset;
        }
        return std::clamp(state.lastRequested, 0.0, scrollableWidth);
    }
    return observedOffset;
}

inline void RecordAccepted(BurstState& state,
                           double observedOffset,
                           double acceptedTarget,
                           uint64_t nowMs) noexcept {
    if (!std::isfinite(observedOffset) || !std::isfinite(acceptedTarget)) {
        ResetBurst(state);
        return;
    }
    state.hasPending = true;
    state.lastObserved = observedOffset;
    state.lastRequested = acceptedTarget;
    state.lastRequestMs = nowMs;
}

enum class RouteReject : unsigned {
    None = 0,
    Disabled,
    NotReady,
    Stopping,
    DeliveryStopped,
    StaleGeneration,
    WrongThread,
    InvalidBinding,
    SurfaceInactive,
    InvalidViewer,
    HorizontalDisabled,
    UnsupportedRtl,
    AlreadyHandled,
    OriginNotEligible,
    InDesktopStrip,
    InProtectedControl,
    EditingOrIme,
    DragOrButton,
    ModifierPressed,
    NonMouseDevice,
    HorizontalWheel,
    NoMovement,
};

struct RouteContext {
    bool featureEnabled = false;
    bool modReady = false;
    bool stopping = false;
    bool deliveryStopped = false;
    bool generationCurrent = false;
    bool onOwnerThread = false;
    bool bindingValid = false;
    bool surfaceActive = false;
    bool viewerValid = false;
    bool viewerHorizontalEnabled = false;
    bool isRtl = false;
    bool alreadyHandled = false;
    bool originEligible = false;
    bool inDesktopStrip = false;
    bool inProtectedControl = false;
    bool editingOrIme = false;
    bool buttonOrDragOrCapture = false;
    bool modifierPressed = false;
    bool isMouseDevice = false;
    bool isHorizontalWheel = false;
    double wheelDelta = 0.0;
    double currentOffset = 0.0;
    double scrollableWidth = 0.0;
    double pixelsPerNotch = kDefaultPixelsPerNotch;
};

struct RouteDecision {
    RouteReject reject = RouteReject::None;
    bool shouldRequest = false;
    double target = 0.0;
};

// Normative decision order matching BVDN-SCROLL-SRS-001 §4.2.
inline RouteDecision EvaluateRoute(RouteContext const& ctx) noexcept {
    if (!ctx.featureEnabled) return {RouteReject::Disabled, false, 0.0};
    if (!ctx.modReady) return {RouteReject::NotReady, false, 0.0};
    if (ctx.stopping) return {RouteReject::Stopping, false, 0.0};
    if (ctx.deliveryStopped) return {RouteReject::DeliveryStopped, false, 0.0};
    if (!ctx.generationCurrent) return {RouteReject::StaleGeneration, false, 0.0};
    if (!ctx.onOwnerThread) return {RouteReject::WrongThread, false, 0.0};
    if (!ctx.bindingValid) return {RouteReject::InvalidBinding, false, 0.0};
    if (!ctx.surfaceActive) return {RouteReject::SurfaceInactive, false, 0.0};
    if (!ctx.viewerValid) return {RouteReject::InvalidViewer, false, 0.0};
    if (!ctx.viewerHorizontalEnabled) return {RouteReject::HorizontalDisabled, false, 0.0};
    if (ctx.isRtl) return {RouteReject::UnsupportedRtl, false, 0.0};
    if (ctx.alreadyHandled) return {RouteReject::AlreadyHandled, false, 0.0};
    if (ctx.inDesktopStrip) return {RouteReject::InDesktopStrip, false, 0.0};
    if (ctx.inProtectedControl) return {RouteReject::InProtectedControl, false, 0.0};
    if (!ctx.originEligible) return {RouteReject::OriginNotEligible, false, 0.0};
    if (ctx.editingOrIme) return {RouteReject::EditingOrIme, false, 0.0};
    if (ctx.buttonOrDragOrCapture) return {RouteReject::DragOrButton, false, 0.0};
    if (ctx.modifierPressed) return {RouteReject::ModifierPressed, false, 0.0};
    if (!ctx.isMouseDevice) return {RouteReject::NonMouseDevice, false, 0.0};
    if (ctx.isHorizontalWheel) return {RouteReject::HorizontalWheel, false, 0.0};
    const auto calc = ComputeTarget(ctx.currentOffset, ctx.scrollableWidth,
                                    ctx.wheelDelta, ctx.pixelsPerNotch, ctx.isRtl);
    if (!calc.move) return {RouteReject::NoMovement, false, calc.target};
    return {RouteReject::None, true, calc.target};
}

// Mark PointerRoutedEventArgs::Handled only when our synchronous ChangeView
// request both executed without throwing and was accepted by the ScrollViewer.
inline bool ShouldMarkHandled(bool changeViewSucceeded,
                              bool changeViewAccepted) noexcept {
    return changeViewSucceeded && changeViewAccepted;
}

inline bool AllowScrollDiscovery(bool featureEnabled,
                                 bool generationCurrent,
                                 bool surfaceLoaded,
                                 bool alreadyBound,
                                 unsigned attempts) noexcept {
    return featureEnabled && generationCurrent && surfaceLoaded &&
           !alreadyBound && attempts < kMaxScrollDiscoveryAttempts;
}
}  // namespace tv3scroll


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
    bool scrollAnywhere;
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
    auto raw = WindhawkUtils::StringSetting::make(key);
    return tv3refine::Decimal(raw.get(), fallback, low, high);
}
static Config ReadConfig() {
    Config a{};
    a.expand = Wh_GetIntSetting(L"general.ExpandWidth") != 0;
    a.autoReserve = Wh_GetIntSetting(L"general.AutoReserve") != 0;
    a.explicitWidth = Wh_GetIntSetting(L"general.ExplicitWidth") != 0;
    a.percent = Read(L"general.WidthPercent", 25, 100) / 100.;
    a.nativeLeft = Wh_GetIntSetting(L"general.PreserveNativeLeft") != 0;
    a.left = Read(L"general.LeftMargin", 0, 24);
    a.gap = Read(L"general.RightGap", 0, 16);
    a.reserve = Read(L"general.CloseReserve", 16, 80);
    a.normal = Decimal(L"text.NormalFont", 0, 0, 32);
    if (a.normal > 0)
        a.normal = std::max(8., a.normal);
    a.policy.singleShrink = Wh_GetIntSetting(L"text.SingleShrink") != 0;
    a.policy.wrap = Wh_GetIntSetting(L"text.Wrap") != 0;
    a.policy.wrapShrink = Wh_GetIntSetting(L"text.WrapShrink") != 0;
    a.policy.singlePercent = Decimal(L"text.SingleReduction", 10, 0, 40);
    a.policy.wrapPercent = Decimal(L"text.WrapReduction", 15, 0, 40);
    a.policy.minimum = Decimal(L"text.MinFont", 11, 6, 32);
    a.policy.step = Decimal(L"text.Step", .25, .25, 2);
    a.policy.maxLines = Read(L"text.MaxLines", 1, 3);
    a.lineFactor = Read(L"text.LineHeightPercent", 100, 160) / 100.;
    a.heightCap = Read(L"text.HeightCap", 0, 96);
    a.tooltip = Wh_GetIntSetting(L"text.Tooltip") != 0;
    a.editorExpand = Wh_GetIntSetting(L"editor.Expand") != 0;
    a.editorShrink = Wh_GetIntSetting(L"editor.Shrink") != 0;
    a.extendRenameLimit = Wh_GetIntSetting(L"editor.ExtendLimit") != 0;
    a.renameLimit = Read(L"editor.NameLimit", 0, 4096);
    a.editorPercent = Decimal(L"editor.Reduction", 12.5, 0, 40);
    a.scrollAnywhere = Wh_GetIntSetting(L"navigation.ScrollAnywhere") != 0;
    auto mode = tv3fit::Profile::Adaptive;
    auto profile = WindhawkUtils::StringSetting::make(L"profile");
    {
        if (wcscmp(profile.get(), L"readability") == 0)
            mode = tv3fit::Profile::Readability;
        else if (wcscmp(profile.get(), L"single") == 0)
            mode = tv3fit::Profile::SingleLine;
        else if (wcscmp(profile.get(), L"wrap") == 0)
            mode = tv3fit::Profile::WrapOriginal;
        else if (wcscmp(profile.get(), L"width") == 0)
            mode = tv3fit::Profile::WidthOnly;
        else if (wcscmp(profile.get(), L"custom") == 0)
            mode = tv3fit::Profile::Custom;
    }
    a.widthOnly = mode == tv3fit::Profile::WidthOnly;
    if (a.widthOnly)
        a.normal = 0.;
    a.policy = tv3fit::ProfilePolicy(mode, a.policy,
                                     Wh_GetIntSetting(L"customLimits") != 0);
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
            Wh_Log(L"restore property failed; retained for retry");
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
// strong UI object. Resolve on the owner only; dead apartment records are
// deliberately not destroyed off-thread.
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
                L"RENAME_LIMIT native=%d requested=%d effective=%d "
                L"status=%ls",
                native, requested, effective,
                !ok || effective != requested ? L"blocked"
                : requested == native         ? L"unchanged"
                                              : L"applied");
        } catch (...) {
            if (own.Restore(ed))
                attempted = false;
            Wh_Log(L"RENAME_LIMIT unavailable");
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
                        L"RENAME_LIMIT restore deferred: active long "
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
    ULONGLONG sampleAt{}, verifyAt{}, firstFitStart = GetTickCount64();
    bool geometryUnavailableLogged{}, geometryConfirmLogged{};
    tv3stable::Request request;
    unsigned appliedRevision{}, verifyRevision{},
        environmentRevision{};
    std::optional<unsigned> recapturedRevision;
    // Observation deduplication is independent of the fit key. If a request
    // expires without a successful fit, unchanged text must not restart it
    // forever. Text beyond the measurement limit is tracked by length only.
    tv3refine::TextObservation<winrt::hstring> observedText;
    std::optional<tv3refine::Environment> observedEnvironment;
    bool NewTextMismatch(winrt::hstring const& text) {
        return observedText.Changed(text, MatchText(text));
    }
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
            // Caller has verified the exact native card; increasing the cap
            // does not require visible geometry or a loaded editor.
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
        sample.reset(); sampleAt = 0;
        geometryUnavailableLogged = geometryConfirmLogged = false;
        environment.reset();
        envChange.pending.reset();
        observedText.Reset();
        observedEnvironment.reset();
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
                e.Visibility() != x::Visibility::Visible) {
                // A changed name must not wait for the previous readback.
                auto current = editor ? e.try_as<c::TextBox>().Text()
                                      : e.try_as<c::TextBlock>().Text();
                if (MatchText(current)) return;
                verifyAt = 0;
            }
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
                                L"VERIFY property contested; stopped "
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
                                Wh_Log(L"VERIFY mismatch: predicted fit was trimmed");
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
                                    Wh_Log(L"VERIFY terminal legibility fallback");
                                    return;
                                }
                            } else {
                                trimConfirmation.Confirm(appliedRevision, false, false);
                            }
                        }
                        auto grid = FindGrid(e);
                        Wh_Log(
                            L"VERIFY kind=%ls stage=%d font=%.2f "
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
                Wh_Log(L"VERIFY unavailable");
            }
            // Readback can update tooltip or revert an ineffective shrink once.
            // Never feed label ActualWidth into layout.
        }
        if (failed) {
            request.Complete();
            return;
        }
        if (!e.IsLoaded())
            return;  // unloaded controls are rediscovered on their owner
        // Keep valid cached geometry while hidden. A newly created/hidden control
        // with no usable native grid budget will simply wait for layout.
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
            if (!g) {
                if (!geometryUnavailableLogged) {
                    geometryUnavailableLogged = true;
                    try {
                    auto card = m::VisualTreeHelper::GetParent(grid).try_as<x::FrameworkElement>();
                    auto rows = grid.RowDefinitions();
                    const int row = c::Grid::GetRow(e);
                    const double rowHeight = row >= 0 && row < static_cast<int>(rows.Size()) ? rows.GetAt(row).ActualHeight() : -1.;
                    Wh_Log(L"GEOMETRY_WAIT kind=%ls reason=native-unavailable gridW=%.2f gridH=%.2f cardW=%.2f row=%d rowH=%.2f cols=%u visible=%d", editor ? L"editor" : L"label",
                           grid.ActualWidth(), grid.ActualHeight(), card ? card.ActualWidth() : -1., row, rowHeight,
                           static_cast<unsigned>(grid.ColumnDefinitions().Size()), e.Visibility() == x::Visibility::Visible);
                    } catch (...) {
                        Wh_Log(L"GEOMETRY_WAIT reason=native-unavailable; diagnostic unavailable");
                    }
                }
                return;
            }
            // Start immediately on a validated non-Auto cell. For ambiguous
            // Auto layout, retain a second matching sample across a layout turn.
            const bool same = sample && sample->Same(*g);
            if (!tv3eventpolicy::FirstGeometryReady(g->explicitSafe, same, now - sampleAt)) {
                if (!same) { sample = g; sampleAt = now; }
                if (!geometryConfirmLogged) {
                    geometryConfirmLogged = true;
                    Wh_Log(L"GEOMETRY_WAIT kind=%ls reason=auto-confirm", editor ? L"editor" : L"label");
                }
                return;
            }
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
                Wh_Log(L"REUSE property contested; native/external change; stopped adjusting target");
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
            Wh_Log(L"FIT skipped: owned property conflict");
            return;
        }
        const bool firstFit = !key;
        key = std::move(next);
        ++appliedRevision;
        if (firstFit) Wh_Log(L"FIRST_FIT kind=%ls elapsed_ms=%llu", editor ? L"editor" : L"label", GetTickCount64() - firstFitStart);
        if (!editor && !cfg.widthOnly)
            SyncTooltip(tb, cfg, result->overflow);
        {
            Wh_Log(
                L"FIT %ls stage=%d normal=%.2f font=%.2f chars=%u "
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


// Event-driven integration. Private message-only endpoint per participating UI
// thread. Native callbacks invalidate and may fit one proven target early; no global hooks.
using tv3events::Event;
using NativeEvents = tv3events::native::NativeElementEvents;
constexpr UINT kUpdate = WM_APP + 0x391;
constexpr UINT kCleanup = WM_APP + 0x392;
constexpr UINT kShow = WM_APP + 0x393;
constexpr UINT_PTR kRetry = 1;
static constexpr wchar_t endpointClass[] = L"Windhawk_BetterVirtualDesktopNames_3011";
static HINSTANCE endpointInstance = nullptr;
static ATOM endpointAtom = 0;
static std::atomic<bool> stopping{false};
static std::atomic<bool> nativeReady{false};
static std::atomic<bool> scrollEnabled{false};
static std::atomic<unsigned> generation{1}, discovered{0}, appliedErrors{0}, rootHits{0}, rootTraces{0}, wakeTraces{0}, scrollTraces{0}, scrollMoveTraces{0};
static std::atomic<ULONGLONG> sessionUntil{0};
static std::atomic<unsigned> sessionEpoch{0};
static std::atomic<ULONGLONG> lastBegin{0};
static thread_local bool inside = false;
static tv3hardening::WorkGate workGate;
struct Guard {
    bool acquired = false;
    Guard() noexcept : acquired(!inside && workGate.Enter()) {
        if (acquired) inside = true;
    }
    ~Guard() { if (acquired) { inside = false; workGate.Leave(); } }
    explicit operator bool() const noexcept { return acquired; }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
};
// Root layout notifications are scoped to a proven Task View root. LayoutUpdated
// can be raised for the whole XAML tree; coalesce and inspect only that root.
static void TryEarlyOwnerPass(HWND hwnd, void* rootId) noexcept;
struct RootSignal {
    tv3events::native::OwnerThread owner;
    HWND window;
    void* const rootId;
    const std::atomic<bool>& deliveryStopped;
    ULONGLONG lastEarly = 0, materializeUntil = 0;
    bool pending = false, urgent = false, stopped = false, unloaded = false, listActive = false;
    RootSignal(HWND hwnd, void* id, const std::atomic<bool>& stopped)
        : window(hwnd), rootId(id), deliveryStopped(stopped) {}
    void Notify(int lifecycle = 0) noexcept {
        if (deliveryStopped.load() || !owner.Owns(window) || stopped || stopping.load()) return;
        const auto now = GetTickCount64();
        if (!lifecycle && !tv3eventpolicy::AllowRootLayout(listActive, now, materializeUntil)) return;
        if (lifecycle == 2) materializeUntil = tv3eventpolicy::ContainerMaterializationUntil(now);
        if (lifecycle == 3) listActive = false;
        if (lifecycle == 1 || lifecycle == -1) {
            unloaded = lifecycle < 0;
            if (unloaded) listActive = false;
            if (rootTraces.fetch_add(1) < 96)
                Wh_Log(L"ROOT_LIFECYCLE owner=%lu event=%ls", GetCurrentThreadId(), unloaded ? L"unloaded" : L"loaded");
        }
        const bool fresh = !pending;
        if (fresh) pending = PostMessageW(window, kUpdate, 0, 0) != FALSE;
        if (lifecycle > 0) urgent = true; // never mark an undelivered post as pending
        // A proven root's Loaded or coalesced LayoutUpdated is an early
        // discovery opportunity for newly materialized cards. No global walk
        // or teardown inside the callback; the private endpoint is fallback.
        if (!unloaded && lifecycle != 3 && (lifecycle == 1 || (fresh && now - lastEarly >= 16))) {
            lastEarly = now; TryEarlyOwnerPass(window, rootId);
        }
    }
};
struct RootWatch {
    WeakTarget source;
    bool attached = false;
    std::shared_ptr<RootSignal> signal;
    tv3events::CallbackWitness<3> witness;
    std::array<std::optional<winrt::event_token>, 3> tokens{};
    tv3events::native::NativeListEvents listEvents;
    RootWatch(x::FrameworkElement const& root, HWND hwnd, const std::atomic<bool>& stopped)
        : source(root),
          signal(std::make_shared<RootSignal>(hwnd, winrt::get_abi(root.as<f::IUnknown>()), stopped)) {}
    bool Attach() noexcept {
        try {
            auto root = source.get();
            if (!root) return false;
            auto state = signal;
            auto a = witness.New(0);
            tokens[0] = root.LayoutUpdated(f::EventHandler<f::IInspectable>{
                [state, a](auto const&, auto const&) noexcept { (void)a; state->Notify(); }});
            auto b = witness.New(1);
            tokens[1] = root.Loaded(x::RoutedEventHandler{
                [state, b](auto const&, auto const&) noexcept { (void)b; state->Notify(1); }});
            auto c = witness.New(2);
            tokens[2] = root.Unloaded(x::RoutedEventHandler{
                [state, c](auto const&, auto const&) noexcept { (void)c; state->Notify(-1); }});
            attached = true;
            return true;
        } catch (...) { return false; }
    }
    bool BindList(c::ListView const& list) noexcept {
        try {
            if (listEvents.Matches(list)) {
                signal->listActive = true;
                signal->materializeUntil = tv3eventpolicy::ContainerMaterializationUntil(GetTickCount64());
                return true;
            }
            signal->listActive = false;
            if (!listEvents.Detach()) return false;
            auto state = signal;
            if (!listEvents.Attach(list, [state](bool unloaded) noexcept { state->Notify(unloaded ? 3 : 2); })) return false;
            signal->listActive = true;
            signal->materializeUntil = tv3eventpolicy::ContainerMaterializationUntil(GetTickCount64());
            Wh_Log(L"ROOT_LIST container events registered owner=%lu", GetCurrentThreadId());
            return true;
        } catch (...) { signal->listActive = false; return false; }
    }
    bool Consume() noexcept { return std::exchange(signal->pending, false) || signal->urgent; }
    bool Detach() noexcept {
        if (!signal->owner.Current()) return false;
        signal->stopped = true;
        if (!listEvents.Detach()) return false;
        // Keep Loaded registered on hidden roots, without extending their
        // lifetime. Resolve the source only on its owner for revocation.
        try {
            auto root = source.get();
            if (!root) {
                if (witness.Live()) return false;
                for (auto& token : tokens) token.reset();
                attached = false;
                return true;
            }
            auto iface = root.as<x::IFrameworkElement>();
            auto abi = tv3events::native::Abi(iface);
            if (tokens[2] && SUCCEEDED(abi->remove_Unloaded(*tokens[2]))) tokens[2].reset();
            if (tokens[1] && SUCCEEDED(abi->remove_Loaded(*tokens[1]))) tokens[1].reset();
            if (tokens[0] && SUCCEEDED(abi->remove_LayoutUpdated(*tokens[0]))) tokens[0].reset();
            attached = false;
            return !tokens[0] && !tokens[1] && !tokens[2] && !witness.Live();
        } catch (...) { return false; }
    }
    ~RootWatch() { if (witness.Live() || listEvents.LiveDelegates()) Wh_Log(L"Unexpected root delegate lifetime"); }
};
// Text composition is observed on the editor itself. These additional events
// use lifetime witnesses; the four base events use the qualified ABI adapter.
struct EditorSignal {
    tv3events::native::OwnerThread owner;
    HWND window;
    bool composing = false, changed = false, stopped = false;
    const std::atomic<bool>& deliveryStopped;
    EditorSignal(HWND hwnd, const std::atomic<bool>& stopped) : window(hwnd), deliveryStopped(stopped) {}
    void Set(bool active) noexcept {
        if (deliveryStopped.load() || !owner.Owns(window) || stopped || stopping.load()) return;
        composing = active; changed = true;
        PostMessageW(window, kUpdate, 0, 0);
    }
};
struct EditorWatch {
    winrt::weak_ref<c::TextBox> source;
    std::shared_ptr<EditorSignal> signal;
    tv3events::CallbackWitness<3> witness;
    std::array<std::optional<winrt::event_token>, 3> tokens{};
    EditorWatch(c::TextBox const& box, HWND hwnd, const std::atomic<bool>& stopped)
        : source(winrt::make_weak(box)), signal(std::make_shared<EditorSignal>(hwnd, stopped)) {}
    bool Attach() noexcept {
        try {
            auto box = source.get();
            if (!box) return false;
            auto state = signal;
            auto a = witness.New(0);
            tokens[0] = box.TextCompositionStarted(f::TypedEventHandler<c::TextBox, c::TextCompositionStartedEventArgs>{
                [state, a](auto const&, auto const&) noexcept { (void)a; state->Set(true); }});
            auto b = witness.New(1);
            tokens[1] = box.TextCompositionEnded(f::TypedEventHandler<c::TextBox, c::TextCompositionEndedEventArgs>{
                [state, b](auto const&, auto const&) noexcept { (void)b; state->Set(false); }});
            auto c = witness.New(2);
            tokens[2] = box.LostFocus(x::RoutedEventHandler{
                [state, c](auto const&, auto const&) noexcept { (void)c; state->Set(false); }});
            return true;
        } catch (...) { return false; }
    }
    bool Detach() noexcept {
        if (!signal->owner.Current()) return false;
        signal->stopped = true;
        // Projection removals return void. Do not release until all witnesses
        // actually expire; repeated removals are harmless if already revoked.
        try {
            if (auto box = source.get()) {
                if (tokens[2]) box.LostFocus(*tokens[2]);
                if (tokens[1]) box.TextCompositionEnded(*tokens[1]);
                if (tokens[0]) box.TextCompositionStarted(*tokens[0]);
            }
        } catch (...) { return false; }
        if (witness.Live()) return false;
        for (auto& token : tokens) token.reset();
        return true;
    }
    ~EditorWatch() { if (witness.Live()) Wh_Log(L"Unexpected editor delegate lifetime"); }
};
struct Tracked {
    Entry entry;
    std::unique_ptr<NativeEvents> events;
    std::unique_ptr<EditorWatch> ime;
    bool attached = false;
    bool retire = false, suspend = false, imeUnavailable = false;
    explicit Tracked(x::FrameworkElement const& e, bool ed) : entry(e, ed) {}
    bool Detach() noexcept {
        bool ok = true;
        if (ime) { if (ime->Detach()) ime.reset(); else ok = false; }
        if (events) {
            if (events->Detach() == tv3events::Result::Complete && events->CanRelease()) events.reset();
            else ok = false;
        }
        if (ok) attached = false;
        return ok;
    }
};
struct ScrollWatch;
static void DeleteScrollWatch(ScrollWatch* p) noexcept;
static bool DetachScrollWatch(ScrollWatch& w) noexcept;
static unsigned LiveScrollWitnesses(ScrollWatch const& w) noexcept;
struct ScrollWatchDeleter {
    void operator()(ScrollWatch* p) const noexcept { DeleteScrollWatch(p); }
};
struct PendingRoot {
    WeakTarget root;
    std::optional<WeakTarget> anchor;
    std::unique_ptr<RootWatch> watch;
    std::unique_ptr<ScrollWatch, ScrollWatchDeleter> scrollWatch;
    unsigned epoch{};
    unsigned attempts{}, materializationAttempts{}, scrollAttempts{};
    ULONGLONG next{}, listProbeAt{};
    bool dirty = true, preseed = false, listProbePending = false;
    explicit PendingRoot(x::FrameworkElement const& element, unsigned current)
        : root(element), epoch(current) {}
    bool DetachScroll() noexcept {
        if (!scrollWatch) return true;
        if (!DetachScrollWatch(*scrollWatch)) return false;
        scrollWatch.reset();
        return true;
    }
    bool Detach() noexcept {
        bool ok = DetachScroll();
        if (watch) {
            if (watch->Detach()) watch.reset();
            else ok = false;
        }
        return ok;
    }
};
struct ThreadState {
    DWORD tid = GetCurrentThreadId();
    HANDLE thread = OpenThread(SYNCHRONIZE, FALSE, tid);
    std::atomic<HWND> endpoint{nullptr}, recovery{nullptr};
    std::atomic<bool> cleaned{false}, cleanupJoined{false};
    std::atomic<bool> deliveryStopped{false};
    std::atomic<tv3eventpolicy::EndpointEnd> endpointEnd{tv3eventpolicy::EndpointEnd::Active};
    bool abandoned = false; // engine thread only, never deleted off-apartment
    bool Dead() const noexcept { return thread && WaitForSingleObject(thread, 0) == WAIT_OBJECT_0; }
    bool Alive() const noexcept { return thread && WaitForSingleObject(thread, 0) == WAIT_TIMEOUT; }
    ~ThreadState() { if (thread) CloseHandle(thread); }
    unsigned generation{};
    Config cfg{};
    bool work = false, posted = false, timer = false, inEndpoint = false, rerun = false, cleaning = false, showPending = false;
    bool restored = true;
    unsigned restoreFailures{}, restoreGeneration{};
    void* cursor{};
    tv3refine::RootBudget rootBudget;
    FitCache cache;
    std::map<void*, std::unique_ptr<Tracked>> entries;
    std::map<void*, PendingRoot> pendingRoots;
};
struct Registry {
    std::mutex mutex;
    std::vector<ThreadState*> threads;
    Config config{};
};
static Registry* registry = nullptr;
static thread_local ThreadState* local = nullptr;
static UINT recoveryMessage = 0;
static std::atomic<ThreadState*> recoveryRequest{nullptr};
static std::atomic<HWND> recoveryTarget{nullptr};
static thread_local unsigned recoveryDepth = 0, endpointDepth = 0;
static LRESULT CALLBACK EndpointProc(HWND, UINT, WPARAM, LPARAM);
static void DisposeThread(ThreadState* state) noexcept { delete state; }
static bool IsTarget(PCWSTR n) {
    return n && (wcscmp(n, L"VirtualDesktopNameBlock") == 0 ||
                 wcscmp(n, L"VirtualDesktopCustomNameBlock") == 0);
}
static bool IsTarget(winrt::hstring const& n) { return IsTarget(n.c_str()); }
static void Arm() noexcept { sessionUntil.store(GetTickCount64() + 8000); }
static void BeginSession() noexcept {
    auto now = GetTickCount64();
    auto previous = lastBegin.load();
    if ((!previous || now - previous >= 300) && lastBegin.compare_exchange_strong(previous, now)) ++sessionEpoch;
    Arm();
}
static bool Session() noexcept { return GetTickCount64() < sessionUntil.load(); }
static bool EnsureThread() {
    if (stopping.load() || !nativeReady.load() || !registry) return false;
    if (local) return !local->cleaned.load() && !local->deliveryStopped.load() && local->endpoint.load();
    auto state = std::make_unique<ThreadState>();
    if (!state->thread) return false;
    {
        std::lock_guard lock(registry->mutex);
        if (stopping.load()) return false;
        // Dead speculative owners can exhaust the bounded registry across
        // a long session. Reap only signaled, empty, fully restored records;
        // no foreign XAML release, no loss of a prior restoration failure.
        for (auto it = registry->threads.begin(); it != registry->threads.end();) {
            if (tv3hardening::ReapableEmptyDeadOwner(**it)) {
                Wh_Log(L"OWNER_REAP_EMPTY_DEAD owner=%lu", (*it)->tid);
                DisposeThread(*it); it = registry->threads.erase(it);
            } else ++it;
        }
        if (registry->threads.size() >= 32) return false;
        state->cfg = registry->config;
        state->generation = generation.load();
        registry->threads.push_back(state.get());
        local = state.release();
    }
    // No foreign sends before endpoint publication. No lock across CreateWindow.
    HWND hwnd = CreateWindowExW(0, endpointClass, L"", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, endpointInstance, local);
    if (!hwnd) {
        local->cleaned.store(true);
        local->cleanupJoined.store(true);
        local = nullptr;
        Wh_Log(L"ENDPOINT creation failed");
        return false;
    }
    local->endpoint.store(hwnd);
    // Independent private transport for synchronous cleanup if the work
    // endpoint is destroyed by the apartment. No foreign-window hook.
    auto backup = CreateWindowExW(0, endpointClass, L"", 0, 0, 0, 0, 0,
                                  HWND_MESSAGE, nullptr, endpointInstance, local);
    if (!backup) Wh_Log(L"Recovery endpoint creation failed; repair available at unload");
    local->recovery.store(backup);
    Wh_Log(L"ENDPOINT owner=%lu", GetCurrentThreadId());
    return true;
}
static void RequestWork(ThreadState& s) noexcept {
    if (stopping.load() || s.cleaned.load() || s.deliveryStopped.load() || s.posted || !s.endpoint.load()) return;
    s.posted = PostMessageW(s.endpoint.load(), kUpdate, 0, 0) != FALSE;
    if (!s.posted) Wh_Log(L"ENDPOINT post failed");
}
static bool Retire(Tracked& t) noexcept {
    // Revoke first; no fitting writes can feed a stopped subscription.
    if (!t.Detach()) { t.retire = true; return false; }
    try { if (auto e = t.entry.weak.get()) return t.entry.Restore(e); }
    catch (...) { return false; }
    return true;
}
static void Invalidate(Tracked& t, unsigned reasons, ULONGLONG now);
static void EarlyTarget(HWND hwnd, Event event, void* id) noexcept;
static bool AttachTarget(Tracked& item, x::FrameworkElement const& e, ThreadState& s) {
    if (s.deliveryStopped.load()) return false;
    try {
        item.imeUnavailable = false;
        auto id = winrt::get_abi(e.as<f::IUnknown>());
        item.events = std::make_unique<NativeEvents>(e, s.endpoint.load(), kUpdate, EarlyTarget, id, &s.deliveryStopped);
        item.attached = item.events->Attach() == tv3events::Result::Complete;
        if (item.entry.editor && item.attached) {
            item.ime = std::make_unique<EditorWatch>(e.as<c::TextBox>(), s.endpoint.load(), s.deliveryStopped);
            if (!item.ime->Attach()) {
                if (!item.ime->Detach()) { item.attached = false; return false; }
                item.ime.reset(); item.imeUnavailable = true;
                Wh_Log(L"EVENTS IME unavailable; editor font shrink suppressed");
            }
        }
    } catch (...) { item.attached = false; }
    if (!item.attached) return false;
    item.suspend = false;
    if (item.entry.editor) item.entry.ApplyRenameLimit(e.as<c::TextBox>(), s.cfg);
    item.entry.request.Start(GetTickCount64()); s.work = true;
    if (discovered.fetch_add(1) < 64)
        Wh_Log(L"TARGET events attached kind=%ls thread=%lu", item.entry.editor ? L"editor" : L"label", s.tid);
    return true;
}
// Already on a guarded, bounded owner walk. Fit a freshly attached control
// on that turn rather than waiting for a second dispatch. No detachment here.
static void FitDiscovered(Tracked& t, x::FrameworkElement const& e, ThreadState& s) noexcept {
    auto& entry = t.entry;
    if (s.deliveryStopped.load() || s.generation != generation.load() || t.retire || t.suspend || !t.attached ||
        entry.failed || (t.ime && t.ime->signal->composing)) return;
    try {
        const auto now = GetTickCount64();
        if (!e.IsLoaded() || !entry.request.Active(now)) return;
        // Existing readback/verification belongs to the deferred endpoint.
        if (entry.verifyAt) return;
        auto cfg = s.cfg; if (t.imeUnavailable) cfg.editorShrink = false;
        const auto revision = entry.appliedRevision;
        entry.Update(e, cfg, s.cache, now);
        if (entry.appliedRevision != revision && entry.key && !entry.failed)
            Wh_Log(L"EARLY_FIT route=discovery kind=%ls elapsed_ms=%llu", entry.editor ? L"editor" : L"label", GetTickCount64() - now);
    } catch (...) {
        // Mark for transactional rollback on the endpoint; no revoke inside
        // a root event and no use of partially applied properties as geometry.
        t.retire = true;
        if (appliedErrors.fetch_add(1) < 12) Wh_Log(L"EARLY discovery update failed; rollback pending");
    }
}
static void Track(x::FrameworkElement const& e, bool earlyWalk) {
    if (!e || !IsTarget(e.Name()) || !FindGrid(e) || !EnsureThread()) return;
    bool ed = e.Name() == L"VirtualDesktopCustomNameBlock";
    if (ed ? !e.try_as<c::TextBox>() : !e.try_as<c::TextBlock>()) return;
    auto& s = *local;
    auto id = winrt::get_abi(e.as<f::IUnknown>());
    auto it = s.entries.find(id);
    if (it != s.entries.end()) {
        auto& t = *it->second;
        auto old = t.entry.weak.get();
        if (old && old == e && !t.retire && t.entry.editor == ed) {
            if (t.attached && !t.suspend) { Invalidate(t, 0, GetTickCount64()); FitDiscovered(t, e, s); return; }
            if (t.events || t.ime) {
                if (earlyWalk) { RequestWork(s); return; }
                if (!t.Detach()) return;
            }
            if (!e.IsLoaded() && !Session()) return; // only preattach in a bounded Show session
            if (AttachTarget(t, e, s)) { FitDiscovered(t, e, s); return; }
            t.retire = true;
        }
        if (earlyWalk) { t.retire = true; RequestWork(s); return; }
        if (!Retire(t)) { t.retire = true; return; }
        s.entries.erase(it);
    }
    if (s.entries.size() >= 256) return;
    // Registry owns the target before any delegate registration, including
    // failed or partial registration. Never destroy outstanding tokens.
    auto t = std::make_unique<Tracked>(e, ed);
    auto& item = *s.entries.emplace(id, std::move(t)).first->second;
    if (!AttachTarget(item, e, s)) {
        item.retire = true;
        Wh_Log(L"EVENTS attach failed; rollback pending");
        if (!earlyWalk && Retire(item)) s.entries.erase(id);
        else RequestWork(s);
    } else FitDiscovered(item, e, s);
}
static bool RestoreThread(ThreadState& s, bool settings = false, bool resetRename = true) noexcept {
    bool complete = true;
    for (auto& item : s.entries) {
        try {
            if (auto e = item.second->entry.weak.get())
                if (!(settings ? item.second->entry.RestoreForSettings(e, resetRename)
                               : item.second->entry.Restore(e))) complete = false;
        } catch (...) { complete = false; }
    }
    return complete;
}
static void Invalidate(Tracked& t, unsigned reasons, ULONGLONG now) {
    auto& entry = t.entry;
    auto e = entry.weak.get();
    if (!e) { t.retire = true; return; }
    if (!e.IsLoaded()) {
        // Drop strong event references on unload; retain only the weak fitting
        // record and applied values for a cached native card. Reattach on the
        // next proven root walk, without reverting it to Windows defaults.
        if (reasons & tv3events::native::Bit(Event::Unloaded)) t.suspend = true;
        return;
    }
    if (!FindGrid(e) || e.Name() != (entry.editor ? L"VirtualDesktopCustomNameBlock" : L"VirtualDesktopNameBlock")) {
        t.retire = true; return;
    }
    if (entry.failed) return;
    const bool needsLayout = !entry.have && (!entry.editor || local->cfg.editorExpand || local->cfg.editorShrink);
    bool dirty = needsLayout || (reasons & tv3events::native::Bit(Event::Loaded));
    if (entry.editor) {
        auto editor = e.as<c::TextBox>();
        dirty = dirty || (entry.pendingLimitRestore &&
            tv3refine::SafeRestoreLimit(entry.renameLimit.original, editor.Text().size(),
                                      editor.FocusState() != x::FocusState::Unfocused) && now - entry.lastLimitRetry >= 250) ||
            (local->cfg.extendRenameLimit && !entry.renameLimit.attempted && entry.renameLimit.attempts < 2);
        if (local->cfg.editorExpand || local->cfg.editorShrink)
            dirty = dirty || entry.NewTextMismatch(editor.Text());
    } else {
        auto label = e.as<c::TextBlock>();
        dirty = dirty || entry.NewTextMismatch(label.Text());
    }
    if (entry.environment) {
        auto root = e.XamlRoot(); auto grid = FindGrid(e);
        if (root && grid) {
            auto size = root.Size(); auto card = m::VisualTreeHelper::GetParent(grid);
            tv3refine::Environment observed{winrt::get_abi(root), winrt::get_abi(grid),
                winrt::get_abi(card), size.Width, size.Height, root.RasterizationScale()};
            if (observed.Valid() && !entry.environment->Same(observed)) {
                if (!entry.observedEnvironment || !entry.observedEnvironment->Same(observed)) {
                    entry.observedEnvironment = observed; ++entry.environmentRevision; dirty = true;
                }
            } else entry.observedEnvironment.reset();
        }
    }
    if (dirty && (!entry.request.Active(now) || (reasons & tv3events::native::Bit(Event::Text)))) {
        entry.request.Start(now); local->work = true;
    }
}
// Early route never drains the ledger, detaches a delegate, scans a root or
// fits unrelated controls from inside an event. All those operations remain
// on the private endpoint. A guard rejects recursive layout/text events.
static void EarlyTarget(HWND hwnd, Event event, void* id) noexcept {
    if (stopping.load() || !local || local->endpoint.load() != hwnd ||
        local->cleaned.load() || local->deliveryStopped.load() || local->inEndpoint || inside ||
        local->generation != generation.load()) return;
    Guard guard;
    if (!guard) return;
    auto& s = *local;
    auto it = s.entries.find(id);
    if (it == s.entries.end()) return;
    auto& t = *it->second;
    auto& entry = t.entry;
    if (!t.attached || t.suspend || t.retire || entry.failed ||
        !tv3eventpolicy::EarlyTargetAllowed(event == Event::Loaded, event == Event::SizeChanged,
            event == Event::Text, entry.editor, s.cfg.editorShrink, entry.have) ||
        (t.ime && t.ime->signal->composing)) return;
    try {
        auto e = entry.weak.get();
        if (!e || !e.IsLoaded() || !FindGrid(e)) return;
        auto now = GetTickCount64();
        if (entry.verifyAt) {
            if (event != Event::Text) return;
            auto current = entry.editor ? e.as<c::TextBox>().Text() : e.as<c::TextBlock>().Text();
            if (entry.MatchText(current)) return;
        }
        Invalidate(t, tv3events::native::Bit(event), now);
        if (t.retire || t.suspend || !entry.request.Active(now)) return;
        auto cfg = s.cfg; if (t.imeUnavailable) cfg.editorShrink = false;
        const auto revision = entry.appliedRevision;
        entry.Update(e, cfg, s.cache, now);
        if (entry.appliedRevision != revision && entry.key && !entry.failed)
            Wh_Log(L"EARLY_FIT route=event kind=%ls event=%u elapsed_ms=%llu", entry.editor ? L"editor" : L"label", static_cast<unsigned>(event), GetTickCount64() - now);
        // Never claim first-frame presentation; report actual route only.
        if (entry.request.Active(now)) RequestWork(s);
    } catch (...) {
        // Leave transactional recovery/restore to the deferred owner pass.
        // Do not fit again using partially applied layout as native geometry.
        t.retire = true;
        if (appliedErrors.fetch_add(1) < 12) Wh_Log(L"EARLY event update failed; deferred fallback");
    }
}
static void Tick() noexcept {
    if (inside || !local || stopping.load()) return;
    Guard guard;
    if (!guard || local->cleaned.load() || local->deliveryStopped.load()) return;
    auto& s = *local;
    auto now = GetTickCount64(); auto gen = generation.load();
    s.work = false;
    try {
        // Drain subscriptions before settings/fitting; an Unloaded or IME event
        // cannot be delayed behind an old pending request.
        for (auto it = s.entries.begin(); it != s.entries.end();) {
            auto& t = *it->second; auto& entry = t.entry;
            if (t.retire) {
                if (Retire(t)) { it = s.entries.erase(it); continue; }
                ++it; continue;
            }
            if (t.events && !t.suspend) {
                t.events->Drain([&](unsigned reasons) { Invalidate(t, reasons, now); });
                t.events->RetryPost();
            }
            if (t.ime && std::exchange(t.ime->signal->changed, false) && !t.ime->signal->composing)
                entry.request.Start(now);
            if (t.retire) {
                if (Retire(t)) { it = s.entries.erase(it); continue; }
            } else if (t.suspend) {
                if (t.Detach()) entry.request.Complete();
            } else if (!t.attached) {
                // An unloaded control is weakly retained only while it exists.
                try { if (!entry.weak.get()) { it = s.entries.erase(it); continue; } }
                catch (...) {}
            }
            ++it;
        }
        if (s.generation != gen) {
            if (s.restoreGeneration != gen) { s.restoreGeneration = gen; s.restoreFailures = 0; }
            bool composing = false;
            for (auto& item : s.entries) if (item.second->ime && item.second->ime->signal->composing) composing = true;
            if (composing || s.restoreFailures >= 3) return;
            Config nextConfig; unsigned nextGeneration;
            { std::lock_guard lock(registry->mutex);
              nextConfig = registry->config; nextGeneration = generation.load(); }
            const bool resetRename = s.cfg.extendRenameLimit != nextConfig.extendRenameLimit || s.cfg.renameLimit != nextConfig.renameLimit;
            if (!RestoreThread(s, true, resetRename)) {
                s.work = ++s.restoreFailures < 3; return;
            }
            s.restoreFailures = 0;
            s.cfg = nextConfig; s.generation = nextGeneration; s.cache.items.clear();
            for (auto& item : s.entries) { item.second->entry.failed = false; item.second->entry.request.Start(now); }
            for (auto& item : s.pendingRoots) { item.second.dirty = true; item.second.next = 0; item.second.scrollAttempts = 0; }
            RequestWork(s);
        }
        // Do not reset valid fits just because Win+Tab opens. All remaining
        // passes are driven by a real invalidation or a finite pending request.
        auto it = s.entries.upper_bound(s.cursor);
        const size_t count = s.entries.size(); unsigned updates = 0;
        const auto started = GetTickCount64();
        for (size_t i = 0; i < count; ++i) {
            if (it == s.entries.end()) it = s.entries.begin();
            auto current = it++; auto& t = *current->second; auto& entry = t.entry;
            if (t.retire || t.suspend || !t.attached || !entry.request.Active(now)) continue;
            if (t.ime && t.ime->signal->composing && s.cfg.editorShrink) continue;
            if (updates >= 16 || GetTickCount64() - started >= 12) { s.work = true; break; }
            s.cursor = current->first;
            try {
                auto e = entry.weak.get();
                if (!e) { t.retire = true; continue; }
                auto cfg = s.cfg; if (t.imeUnavailable) cfg.editorShrink = false;
                ++updates; entry.Update(e, cfg, s.cache, now);
            } catch (...) {
                try { if (auto e = entry.weak.get()) entry.Restore(e); } catch (...) {}
                entry.failed = true; entry.request.Complete();
                if (appliedErrors.fetch_add(1) < 12) Wh_Log(L"target update failed");
            }
            if (entry.request.Active(now)) s.work = true;
        }
        // Reclaim weak records for destroyed suspended controls without
        // touching any UI object from another thread.
        for (auto pos = s.entries.begin(); pos != s.entries.end();) {
            if (pos->second->suspend && !pos->second->events && !pos->second->ime) {
                try {
                    auto e = pos->second->entry.weak.get();
                    if (!e) { pos = s.entries.erase(pos); continue; }
                    if (!FindGrid(e) || !IsTarget(e.Name())) {
                        if (Retire(*pos->second)) { pos = s.entries.erase(pos); continue; }
                    }
                } catch (...) {}
            }
            ++pos;
        }
    } catch (...) { if (appliedErrors.fetch_add(1) < 12) Wh_Log(L"event update failed"); }
}
// Read only after the real thread handle is signaled, never on a live
// apartment. Witness expiry does not permit foreign-thread COM destruction.
static unsigned DeadOwnerWitnesses(ThreadState const& s) noexcept {
    unsigned live = 0;
    for (auto const& item : s.entries) {
        if (item.second->events) live += item.second->events->LiveDelegates();
        if (item.second->ime) live += item.second->ime->witness.Live();
    }
    for (auto const& item : s.pendingRoots) {
        if (item.second.watch) live += item.second.watch->witness.Live() + item.second.watch->listEvents.LiveDelegates();
        if (item.second.scrollWatch) live += LiveScrollWitnesses(*item.second.scrollWatch);
    }
    return live;
}
struct WalkBudget {
    unsigned count{}, targets{};
    bool earlyWalk = false;
    unsigned maxNodes = 2000;
    ULONGLONG maxMs = 12;
    ULONGLONG start = GetTickCount64();
    bool Available(unsigned depth) const noexcept {
        return depth <= 60 && count < maxNodes &&
               GetTickCount64() - start < maxMs && !stopping.load();
    }
};
static void Walk(x::DependencyObject const& node, unsigned depth, WalkBudget& b) {
    if (!node || !b.Available(depth)) return;
    ++b.count;
    if (auto fe = node.try_as<x::FrameworkElement>()) {
        if (IsTarget(fe.Name()) && FindGrid(fe)) {
            Track(fe, b.earlyWalk);
            ++b.targets;
        }
    }
    int n = m::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n && b.Available(depth + 1); ++i)
        Walk(m::VisualTreeHelper::GetChild(node, i), depth + 1, b);
}


// Native content hooks are discovery notifications only. They never apply
// XAML properties; the private owner endpoint handles bounded deferred work.
constexpr size_t slots = 5;
enum class Kind { RootGet, RootPut };
using RootGetFn = HRESULT(WINAPI*)(void*, void**);
using RootPutFn = HRESULT(WINAPI*)(void*, void*);
static std::array<RootGetFn, slots> rootGet{};
static std::array<RootPutFn, slots> rootPut{};
static HMODULE switcherCallerModule{};
static bool ExecutableInModule(HMODULE mod, void* addr);
static thread_local unsigned showThreadEpoch = 0;
static thread_local unsigned sourceTraceEpoch = 0, sourceTraceCount = 0;
static void TraceContent(PCWSTR route) noexcept {
    if (!nativeReady.load() || stopping.load() || inside || !Session()) return;
    const auto epoch = sessionEpoch.load();
    if (sourceTraceEpoch != epoch) { sourceTraceEpoch = epoch; sourceTraceCount = 0; }
    if (sourceTraceCount < 12) {
        ++sourceTraceCount;
        Wh_Log(L"CONTENT_SOURCE route=%ls owner=%lu epoch=%u", route, GetCurrentThreadId(), epoch);
    }
}
static std::atomic<unsigned> discoveryErrors{0};
static void DiscoveryError(PCWSTR source) noexcept {
    if (discoveryErrors.fetch_add(1) < 12) Wh_Log(L"DISCOVERY_ERROR %ls", source);
}
static void MarkShowThread() noexcept { showThreadEpoch = sessionEpoch.load(); }
static bool ShowThread() noexcept { return showThreadEpoch && showThreadEpoch == sessionEpoch.load(); }
// Exact desktop-list/card anchors, never an arbitrary XAML element.
static bool DesktopBar(x::FrameworkElement const& e) {
    return e.Name() == L"VirtualDesktopBar" || winrt::get_class_name(e) ==
        L"WindowsInternal.ComposableShell.Experiences.Switcher.VirtualDesktopBarElement";
}
static bool TimelineRoot(x::FrameworkElement const& e) {
    return winrt::get_class_name(e) ==
        L"WindowsInternal.ComposableShell.Experiences.Switcher.TaskViewTimeline";
}
// Full Task View's RootGridElement has VirtualDesktopBar as a direct child.
// Prefer that path to walking hundreds of window-preview descendants.
static x::FrameworkElement TimelineBar(x::FrameworkElement const& timeline) {
    int children = m::VisualTreeHelper::GetChildrenCount(timeline);
    for (int i = 0; i < children && i < 64; ++i) {
        auto grid = m::VisualTreeHelper::GetChild(timeline, i).try_as<c::Grid>();
        if (!grid || grid.Name() != L"RootGridElement") continue;
        for (int j = 0, n = m::VisualTreeHelper::GetChildrenCount(grid); j < n && j < 64; ++j) {
            auto child = m::VisualTreeHelper::GetChild(grid, j).try_as<x::FrameworkElement>();
            if (child && DesktopBar(child)) return child;
        }
    }
    return nullptr;
}
static c::ListView FindDesktopList(x::DependencyObject const& node, WalkBudget& budget, unsigned depth = 0) {
    if (!node || !budget.Available(depth)) return nullptr;
    ++budget.count;
    if (auto list = node.try_as<c::ListView>(); list && list.Name() == L"DesktopsList") return list;
    int n = m::VisualTreeHelper::GetChildrenCount(node);
    for (int i = 0; i < n && budget.Available(depth + 1); ++i)
        if (auto list = FindDesktopList(m::VisualTreeHelper::GetChild(node, i), budget, depth + 1)) return list;
    return nullptr;
}
static bool TaskViewAnchor(x::FrameworkElement const& e) {
    return TimelineRoot(e) || DesktopBar(e) ||
           winrt::get_class_name(e) ==
               L"WindowsInternal.ComposableShell.Experiences.Switcher."
               L"VirtualDesktopElementThemed";
}
static x::FrameworkElement FindAnchor(x::DependencyObject const& root,
                                      WalkBudget& budget) {
    if (!root) return nullptr;
    // Breadth-first: the desktop strip is often a sibling of the window
    // overview. Do not consume the cross-thread budget descending into one
    // large unrelated subtree before checking the shallower siblings.
    std::vector<std::pair<x::DependencyObject, unsigned>> queue;
    queue.emplace_back(root, 0);
    x::FrameworkElement card{nullptr};
    for (size_t i = 0; i < queue.size(); ++i) {
        auto [node, depth] = queue[i];
        if (!budget.Available(depth)) break;
        ++budget.count;
        if (!node) continue;
        if (auto e = node.try_as<x::FrameworkElement>()) {
            if (TimelineRoot(e)) { if (auto bar = TimelineBar(e)) return bar; return e; }
            if (DesktopBar(e)) return e;
            if (!card && TaskViewAnchor(e)) card = e;
        }
        int count = m::VisualTreeHelper::GetChildrenCount(node);
        for (int j = 0; j < count && queue.size() < budget.maxNodes &&
                            budget.Available(depth + 1); ++j)
            queue.emplace_back(m::VisualTreeHelper::GetChild(node, j), depth + 1);
    }
    return card; // evidence for the bounded, in-session root fallback
}
// Registration/assignment can be observed before Loaded is delivered. Subscribe only on an exact proved root; never walk or fit here.
// This breaks the dependency on the private HWND receiving its first wake.
static void PrimeProvedWatch(PendingRoot& candidate, x::FrameworkElement const& root, ThreadState& s) {
    if (candidate.watch || !TaskViewAnchor(root) || stopping.load() || s.deliveryStopped.load()) return;
    candidate.watch = std::make_unique<RootWatch>(root, s.endpoint.load(), s.deliveryStopped);
    const bool attached = candidate.watch->Attach();
    Wh_Log(L"ROOT_WATCH_PRIMED owner=%lu attached=%d loaded=%d class=%ls", s.tid,
           attached, root.IsLoaded(), winrt::get_class_name(root).c_str());
    // Partial registration stays in the ledger for owner-thread rollback.
    // Do not destroy it or change the visual tree from this hook.
}
static void QueueRoot(x::FrameworkElement const& root, bool force, bool nativeAssignment = false, PCWSTR route = L"content") {
    if (!root || !root.Dispatcher().HasThreadAccess()) return;
    auto id = winrt::get_abi(root.as<f::IUnknown>());
    auto epoch = sessionEpoch.load();
    // Known roots can be invalidated even when the Show session is over.
    if (local && local->deliveryStopped.load()) return;
    if (local) {
        auto it = local->pendingRoots.find(id);
        if (it != local->pendingRoots.end()) {
            auto previous = it->second.root.get();
            if (previous && previous == root) {
                auto& candidate = it->second;
                const bool neededWatch = !candidate.watch && TaskViewAnchor(root);
                PrimeProvedWatch(candidate, root, *local);
                if (neededWatch || candidate.epoch != epoch || force) {
                    if (candidate.epoch != epoch || (force && !candidate.watch)) candidate.attempts = 0;
                    candidate.epoch = epoch; candidate.dirty = true; candidate.next = 0;
                    candidate.preseed = candidate.preseed || nativeAssignment;
                    candidate.materializationAttempts = 0;
                    RequestWork(*local);
                }
                return;
            }
            if (!it->second.Detach()) return;
            local->pendingRoots.erase(it);
        }
    }
    // A content assignment can precede Show. Admit outside the session
    // only exact native roots or assignments directly from the switcher.
    const bool proved = TaskViewAnchor(root);
    if ((!Session() && !proved && !nativeAssignment) || !EnsureThread()) return;
    auto& candidates = local->pendingRoots;
    for (auto it = candidates.begin(); it != candidates.end();) {
        try {
            if ((!it->second.root.get() || (!it->second.anchor && !it->second.preseed && it->second.epoch != epoch)) &&
                it->second.Detach()) { it = candidates.erase(it); continue; }
        } catch (...) { /* unavailable is not expired */ }
        ++it;
    }
    const size_t limit = ShowThread() ? 8 : 4;
    if (proved && candidates.size() >= limit) {
        // A proved root must not be starved by speculative candidates.
        auto unused = std::find_if(candidates.begin(), candidates.end(), [](auto const& item) {
            return !item.second.anchor && !item.second.watch && !item.second.scrollWatch;
        });
        if (unused != candidates.end() && unused->second.Detach()) candidates.erase(unused);
    }
    // Reserve two bounded slots for full roots/bars if earlier per-card
    // registrations filled the normal allowance. Never evict live delegates.
    const bool canonical = proved && (TimelineRoot(root) || DesktopBar(root));
    if (candidates.size() >= limit + (canonical ? 2u : 0u) ||
        (!proved && !local->rootBudget.Admit(epoch, ShowThread()))) return;
    auto& candidate = candidates.try_emplace(id, root, epoch).first->second;
    if (proved) candidate.anchor.emplace(root);
    candidate.preseed = nativeAssignment && !proved;
    PrimeProvedWatch(candidate, root, *local);
    if (rootTraces.fetch_add(1) < 96)
        Wh_Log(L"ROOT_CAPTURE route=%ls owner=%lu epoch=%u force=%d proved=%d class=%ls", route, local->tid, epoch, force, proved, winrt::get_class_name(root).c_str());
    RequestWork(*local);
}
static void InspectRoot(void* abi, bool force, bool nativeAssignment = false) noexcept {
    if (!abi || inside || stopping.load() || !nativeReady.load() || (!Session() && !local && !force && !nativeAssignment)) return;
    Guard guard;
    if (!guard) return;
    try {
        x::UIElement root{nullptr};
        winrt::copy_from_abi(root, abi);
        QueueRoot(root.try_as<x::FrameworkElement>(), force, nativeAssignment, force ? L"put" : L"get");
    } catch (...) { DiscoveryError(L"queue root"); }
}
static void TryCurrentWindow() noexcept {
    if (inside || stopping.load() || !nativeReady.load() || !ShowThread()) return;
    Guard guard;
    if (!guard) return;
    try {
        // Window::Current is not a reliable XAML Island root provider.
        // Keep it only as a supplementary route, never as proof of discovery.
        if (auto w = x::Window::Current()) QueueRoot(w.Content().try_as<x::FrameworkElement>(), true, false, L"window");
        else if (rootTraces.fetch_add(1) < 96) Wh_Log(L"WINDOW_CURRENT unavailable owner=%lu", GetCurrentThreadId());
    } catch (...) { DiscoveryError(L"window"); }
}
// Walk only on the private endpoint or after the native Show has returned.
// No 100/500 ms initial gate. Retries are scheduled only for pending work.
static bool ScanRoots(bool knownOnly = false, void* onlyRoot = nullptr) noexcept {
    if (!local || inside || stopping.load() || !nativeReady.load()) return false;
    Guard guard;
    if (!guard || local->cleaned.load() || local->deliveryStopped.load()) return false;
    auto& s = *local;
    auto now = GetTickCount64(); auto epoch = sessionEpoch.load();
    bool more = false, walked = false;
    for (auto it = s.pendingRoots.begin(); it != s.pendingRoots.end();) {
        auto& candidate = it->second;
        if ((onlyRoot && it->first != onlyRoot) ||
            (knownOnly && !candidate.anchor && !candidate.watch)) {
            more = more || candidate.dirty; ++it; continue;
        }
        try {
            auto root = candidate.root.get();
            if (!root || (!candidate.anchor && !candidate.watch && ((!Session() && !candidate.preseed) || (candidate.epoch != epoch && !candidate.preseed)))) {
                if (!onlyRoot && candidate.Detach()) { it = s.pendingRoots.erase(it); continue; }
                ++it; continue;
            }
            if (candidate.watch && candidate.watch->Consume()) {
                candidate.dirty = true;
                if (std::exchange(candidate.watch->signal->urgent, false)) candidate.next = 0;
                // New layout is a real notification, not a fixed polling loop.
                // Keep the minimum spacing between repeated layout walks.
                // Initial Show/Content work still bypasses that spacing.
            }
            if (Session() && candidate.epoch != epoch) {
                candidate.epoch = epoch; candidate.attempts = 0; candidate.materializationAttempts = 0;
                candidate.dirty = true; candidate.next = 0;
            }
            // An inline Loaded/layout pass may consume the only notification.
            // Retain an independent, deferred list-binding request so early
            // fitting cannot permanently starve the narrower event route.
            if (candidate.listProbePending) {
                if (!onlyRoot && now >= candidate.listProbeAt) {
                    candidate.dirty = true; candidate.next = 0;
                } else {
                    // The request may be the only remaining work. Keep the
                    // owner timer alive until the deferred pass is due.
                    more = true;
                }
            }
            if (!candidate.dirty) { ++it; continue; }
            if (walked || now < candidate.next) { more = true; ++it; continue; }
            auto anchor = candidate.anchor ? candidate.anchor->get() : x::FrameworkElement{nullptr};
            if (candidate.watch && candidate.watch->signal->unloaded && !root.IsLoaded()) {
                // Do not revoke the only notification that can tell us when
                // the same native root reloads. RootWatch holds no strong UI ref.
                candidate.dirty = false;
                candidate.listProbePending = false;
                ++it; continue;
            }
            if (anchor && (!TaskViewAnchor(anchor) ||
                (anchor.XamlRoot() && root.XamlRoot() && anchor.XamlRoot() != root.XamlRoot()))) {
                anchor = nullptr; candidate.anchor.reset();
            }
            if (!anchor) {
                // For already proven roots, a layout event permits rediscovery
                // even after the Show session ended. Unrelated roots get a
                // small finite search budget and never receive subscriptions.
                if (!candidate.watch && ((!Session() && !candidate.preseed) || candidate.attempts >= tv3eventpolicy::maxRootAttempts ||
                    !s.rootBudget.Search(epoch, ShowThread()))) {
                    candidate.dirty = false;
                    candidate.listProbePending = false;
                    if (!candidate.watch && !candidate.anchor && candidate.Detach()) { it = s.pendingRoots.erase(it); continue; }
                    ++it; continue;
                }
                ++candidate.attempts;
                WalkBudget budget;
                if (!ShowThread() && !candidate.watch) {
                    budget.maxNodes = tv3eventpolicy::CrossThreadNodes(candidate.attempts);
                    budget.maxMs = 4;
                }
                anchor = FindAnchor(root, budget);
                walked = true;
                if (!anchor) {
                    if (rootTraces.fetch_add(1) < 96)
                        Wh_Log(L"ROOT_MISS owner=%lu attempt=%u nodes=%u epoch=%u", s.tid, candidate.attempts, budget.count, epoch);
                    candidate.listProbePending = false;
                    candidate.dirty = !candidate.watch && candidate.attempts < tv3eventpolicy::maxRootAttempts && (Session() || candidate.preseed);
                    // First attempt is immediate. Later bounded attempts retain
                    // coverage for templates materialized after the animation.
                    candidate.next = now + tv3eventpolicy::RootRetry(candidate.attempts);
                    more = more || candidate.dirty;
                    if (!candidate.dirty && !candidate.watch && candidate.Detach()) { it = s.pendingRoots.erase(it); continue; }
                    ++it; continue;
                }
                candidate.anchor.emplace(anchor);
                candidate.preseed = false;
            }
            // Subscribe only after proof of the native desktop subtree, also
            // when a known weak anchor is rediscovered before its next Loaded.
            if (candidate.watch && !candidate.watch->attached) {
                if (onlyRoot || !candidate.Detach()) { ++it; continue; }
            }
            if (!candidate.watch) {
                candidate.watch = std::make_unique<RootWatch>(root, s.endpoint.load(), s.deliveryStopped);
                if (!candidate.watch->Attach()) {
                    Wh_Log(L"ROOT layout event registration failed");
                    if (candidate.Detach()) candidate.watch.reset();
                }
            }
            candidate.dirty = false;
            candidate.next = now + 16;
            // A realized template can be watched before Loaded; no geometry is
            // fabricated. Hidden roots outside a Show session are not reattached.
            if (!anchor.IsLoaded() && !Session()) { candidate.listProbePending = false; ++it; continue; }
            WalkBudget budget;
            budget.earlyWalk = onlyRoot != nullptr;
            if (TimelineRoot(anchor)) {
                // Root may be alive before the native template is applied.
                // Loaded/layout plus bounded retry will locate the bar.
                if (auto bar = TimelineBar(anchor)) Walk(bar, 0, budget);
                else Walk(anchor, 0, budget); // bounded fallback for other templates
            } else if (DesktopBar(anchor)) Walk(anchor, 0, budget);
            else if (onlyRoot) {
                // A card proves the subtree, not its siblings. Keep this
                // callback local; the endpoint scans the proved full root.
                Walk(anchor, 0, budget);
                candidate.dirty = true;
                candidate.next = now;
                more = true;
            } else Walk(root, 0, budget); // root already proved by exact card class
            using ListAction = tv3eventpolicy::ListProbeAction;
            const auto listAction = tv3eventpolicy::PlanListProbe(
                budget.targets && candidate.watch && candidate.watch->attached &&
                    !candidate.watch->signal->listActive,
                onlyRoot != nullptr, now, candidate.listProbeAt);
            if (listAction == ListAction::Wait) {
                candidate.listProbePending = true;
                more = true;
            } else {
                candidate.listProbePending = false;
                if (listAction == ListAction::Bind) {
                    candidate.listProbeAt = now + 250;
                    auto bar = TimelineRoot(anchor) ? TimelineBar(anchor) : (DesktopBar(anchor) ? anchor : x::FrameworkElement{nullptr});
                    if (bar) {
                        WalkBudget listBudget;
                        listBudget.maxNodes = 512; listBudget.maxMs = 4;
                        if (auto list = FindDesktopList(bar, listBudget)) candidate.watch->BindList(list);
                    }
                }
            }
            walked = true;
            if (budget.targets && rootHits.fetch_add(1) < 24)
                Wh_Log(L"ROOT targets=%u nodes=%u thread=%lu", budget.targets, budget.count, s.tid);
            // A recognized bar may precede its generated cards. A finite
            // materialization retry is independent of pointer/layout input.
            if (tv3eventpolicy::RetryMaterialization(budget.targets, Session(), candidate.materializationAttempts)) {
                ++candidate.materializationAttempts;
                candidate.dirty = true;
                candidate.next = now + tv3eventpolicy::RootRetry(candidate.materializationAttempts);
                more = true;
            }
            if (rootTraces.fetch_add(1) < 96)
                Wh_Log(L"ROOT_SCAN owner=%lu targets=%u nodes=%u retry=%d epoch=%u", s.tid, budget.targets, budget.count, candidate.dirty, epoch);
            ++it;
        } catch (...) { candidate.dirty = false; candidate.listProbePending = false; DiscoveryError(L"scan root"); ++it; }
    }
    return more;
}
template <size_t I>
HRESULT WINAPI RootGetHook(void* self, void** out) {
    auto hr = rootGet[I](self, out);
    if (SUCCEEDED(hr) && out && *out) { TraceContent(L"get"); InspectRoot(*out, false); }
    return hr;
}
template <size_t I>
HRESULT WINAPI RootPutHook(void* self, void* value) {
    auto hr = rootPut[I](self, value);
    if (SUCCEEDED(hr) && value && nativeReady.load()) {
        TraceContent(L"put");
        InspectRoot(value, true, ExecutableInModule(switcherCallerModule, __builtin_return_address(0)));
    }
    return hr;
}
#define TVHOOKS(F) {F<0>, F<1>, F<2>, F<3>, F<4>}
constexpr std::array<RootGetFn, slots> rootGetHooks = TVHOOKS(RootGetHook);
constexpr std::array<RootPutFn, slots> rootPutHooks = TVHOOKS(RootPutHook);
#undef TVHOOKS
static bool ExecutableInModule(HMODULE mod, void* addr) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (!mod || !addr || !VirtualQuery(addr, &mbi, sizeof(mbi)) ||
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
    switcherCallerModule = GetModuleHandleW(L"twinui.pcshell.dll");
    XamlCandidate candidates[] = {
        {nullptr, Kind::RootGet, L"Source.get_Content"},
        {nullptr, Kind::RootGet, L"Source.forward.get_Content"},
        {nullptr, Kind::RootPut, L"Source.forward.put_Content"},
        {nullptr, Kind::RootGet, L"Root.get_Content"},
        {nullptr, Kind::RootGet, L"Root.forward.get_Content"},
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
    };
    if (!WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks)))
        return 0;
    if (stopping.load())
        return 0;
    // The official resolver selects one match per literal. Reject aliases across
    // incompatible ABI categories and never hook the same address twice.
    std::vector<XamlCandidate> found;
    for (auto a : candidates) {
        if (!ExecutableInModule(mod, a.address)) {
            Wh_Log(L"SYMBOL %ls unavailable", a.label);
            continue;
        }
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
    size_t g = 0, p = 0;
    unsigned installed = 0;
    for (auto const& a : found) {
        if (a.conflict)
            continue;
        BOOL ok = FALSE;
        if (a.kind == Kind::RootGet && g < slots) {
            ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<RootGetFn>(a.address), rootGetHooks[g], &rootGet[g]);
            ++g;
        } else if (a.kind == Kind::RootPut && p < slots) {
            ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<RootPutFn>(a.address), rootPutHooks[p], &rootPut[p]);
            ++p;
        }
        if (ok) ++installed;
        Wh_Log(L"HOOK %ls %ls", a.label, ok ? L"registered" : L"skipped");
    }
    Wh_Log(L"CAPABILITY root=%u", installed);
    return installed;
}


// Experimental Task View anywhere wheel scrolling (SCROLL-01).
// Scoped strictly to a positively proved native TaskViewTimeline surface and
// its DesktopsList ScrollViewer on the owning UI thread. No global input hooks.
struct ScrollSignal {
    tv3events::native::OwnerThread owner;
    HWND window;
    void* const rootId;
    const std::atomic<bool>& deliveryStopped;
    bool stopped = false;
    tv3scroll::BurstState burst{};
    WeakTarget surface, bar, list, viewer;
    ScrollSignal(HWND hwnd, void* id, const std::atomic<bool>& stoppedFlag,
                 x::FrameworkElement const& surf,
                 x::FrameworkElement const& barEl,
                 c::ListView const& listEl,
                 c::ScrollViewer const& viewerEl)
        : window(hwnd),
          rootId(id),
          deliveryStopped(stoppedFlag),
          surface(surf),
          bar(barEl),
          list(listEl),
          viewer(viewerEl) {}
};

struct ScrollWatch {
    std::shared_ptr<ScrollSignal> signal;
    tv3events::CallbackWitness<1> witness;
    std::optional<winrt::event_token> wheelToken;
    bool attached = false;

    ScrollWatch(HWND hwnd, void* rootId, const std::atomic<bool>& stoppedFlag,
                x::FrameworkElement const& surf,
                x::FrameworkElement const& barEl,
                c::ListView const& listEl,
                c::ScrollViewer const& viewerEl)
        : signal(std::make_shared<ScrollSignal>(
              hwnd, rootId, stoppedFlag, surf, barEl, listEl, viewerEl)) {}

    bool Attach() noexcept;
    bool Detach() noexcept {
        if (!signal->owner.Current()) return false;
        signal->stopped = true;
        tv3scroll::ResetBurst(signal->burst);
        try {
            auto surf = signal->surface.get();
            if (!surf) {
                if (witness.Live()) return false;
                wheelToken.reset();
                attached = false;
                return true;
            }
            if (wheelToken) {
                auto iface = surf.as<x::IUIElement>();
                auto abi = tv3events::native::Abi(iface);
                if (SUCCEEDED(abi->remove_PointerWheelChanged(*wheelToken)))
                    wheelToken.reset();
            }
            attached = false;
            return !wheelToken && !witness.Live();
        } catch (...) {
            return false;
        }
    }
    ~ScrollWatch() {
        if (witness.Live())
            Wh_Log(L"Unexpected scroll delegate lifetime");
    }
};

static void DeleteScrollWatch(ScrollWatch* p) noexcept { delete p; }
static bool DetachScrollWatch(ScrollWatch& w) noexcept { return w.Detach(); }
static unsigned LiveScrollWitnesses(ScrollWatch const& w) noexcept {
    return w.witness.Live();
}

static bool IsDesktopCardOrItem(x::DependencyObject const& node) noexcept {
    try {
        if (node.try_as<c::ListViewItem>() || node.try_as<c::TextBox>())
            return true;
        if (auto fe = node.try_as<x::FrameworkElement>()) {
            if (IsTarget(fe.Name())) return true;
            if (winrt::get_class_name(fe) ==
                L"WindowsInternal.ComposableShell.Experiences.Switcher."
                L"VirtualDesktopElementThemed")
                return true;
        }
    } catch (...) {}
    return false;
}

static bool IsDescendantOf(x::DependencyObject const& child,
                           x::DependencyObject const& ancestor,
                           unsigned maxHops = tv3scroll::kMaxAncestorHops) noexcept {
    try {
        auto cur = child;
        for (unsigned hop = 0; cur && hop <= maxHops; ++hop) {
            if (cur == ancestor) return true;
            cur = m::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {}
    return false;
}

// Locate the single canonical ScrollViewer belonging to DesktopsList's own
// template (or an enclosing ScrollViewer strictly inside VirtualDesktopBar if
// the list template delegates horizontal scrolling to its bar container).
// Never descend into desktop cards/items/TextBoxes and reject ambiguous
// multiple candidates or unsupported RTL / non-horizontal viewers.
static c::ScrollViewer FindDesktopListScrollViewer(
    x::FrameworkElement const& bar,
    c::ListView const& list,
    x::XamlRoot const& expectedRoot,
    PCWSTR& reason) noexcept {
    reason = L"ok";
    if (!list || !expectedRoot || !list.IsLoaded()) {
        reason = L"list_unloaded";
        return nullptr;
    }
    try {
        if (list.XamlRoot() != expectedRoot) {
            reason = L"root_mismatch";
            return nullptr;
        }
        WalkBudget budget;
        budget.maxNodes = 128;
        budget.maxMs = 4;
        std::vector<std::pair<x::DependencyObject, unsigned>> queue;
        queue.emplace_back(list, 0);
        c::ScrollViewer found{nullptr};
        unsigned matches = 0;
        for (size_t i = 0; i < queue.size(); ++i) {
            auto [node, depth] = queue[i];
            if (!budget.Available(depth)) break;
            ++budget.count;
            if (!node) continue;
            if (depth > 0 && IsDesktopCardOrItem(node)) continue;
            if (auto sv = node.try_as<c::ScrollViewer>()) {
                if (sv.IsLoaded() && sv.XamlRoot() == expectedRoot) {
                    ++matches;
                    if (matches > 1) {
                        reason = L"ambiguous_viewer";
                        return nullptr; // reject ambiguity
                    }
                    found = sv;
                }
                continue; // do not look for nested ScrollViewers inside it
            }
            int count = m::VisualTreeHelper::GetChildrenCount(node);
            for (int j = 0; j < count && queue.size() < budget.maxNodes &&
                            budget.Available(depth + 1); ++j)
                queue.emplace_back(m::VisualTreeHelper::GetChild(node, j), depth + 1);
        }
        bool innerHorizDisabled = false;
        if (found && matches == 1) {
            if (found.HorizontalScrollMode() == c::ScrollMode::Disabled) {
                innerHorizDisabled = true;
                found = nullptr;
            } else if (found.FlowDirection() != x::FlowDirection::LeftToRight) {
                reason = L"rtl";
                return nullptr;
            } else if (auto panel = list.ItemsPanelRoot();
                       panel && !IsDescendantOf(panel, found, 32)) {
                reason = L"panel_mismatch";
                return nullptr;
            } else {
                return found;
            }
        }
        // Fallback strictly within VirtualDesktopBar: check whether DesktopsList
        // is wrapped by a single canonical horizontal ScrollViewer inside bar.
        if (bar) {
            c::ScrollViewer ancestorFound{nullptr};
            unsigned ancestorMatches = 0;
            auto cur = m::VisualTreeHelper::GetParent(list);
            for (unsigned hop = 0; cur && hop < 16; ++hop) {
                if (auto sv = cur.try_as<c::ScrollViewer>()) {
                    if (sv.IsLoaded() && sv.XamlRoot() == expectedRoot &&
                        sv.HorizontalScrollMode() != c::ScrollMode::Disabled) {
                        ++ancestorMatches;
                        if (ancestorMatches > 1) {
                            reason = L"ambiguous_ancestor_viewer";
                            return nullptr;
                        }
                        ancestorFound = sv;
                    }
                }
                if (cur == bar) break;
                cur = m::VisualTreeHelper::GetParent(cur);
            }
            if (ancestorFound && ancestorMatches == 1) {
                if (ancestorFound.FlowDirection() != x::FlowDirection::LeftToRight) {
                    reason = L"rtl";
                    return nullptr;
                }
                return ancestorFound;
            }
        }
        reason = innerHorizDisabled ? L"horiz_disabled" : L"no_viewer";
        return nullptr;
    } catch (...) {
        reason = L"exception";
        return nullptr;
    }
}

static bool HasActiveTextEditOrIme(ThreadState& s,
                                   x::XamlRoot const& xr) noexcept {
    for (auto const& item : s.entries) {
        auto const& t = *item.second;
        if (t.ime && t.ime->signal && t.ime->signal->composing) return true;
        if (t.entry.editor) {
            try {
                if (auto e = t.entry.weak.get()) {
                    if (auto box = e.try_as<c::TextBox>();
                        box && box.FocusState() != x::FocusState::Unfocused)
                        return true;
                }
            } catch (...) {
                return true; // fail safe on ambiguous editor state
            }
        }
    }
    try {
        if (auto focused = x::Input::FocusManager::GetFocusedElement(xr)) {
            if (focused.try_as<c::TextBox>() ||
                focused.try_as<c::RichEditBox>() ||
                focused.try_as<c::PasswordBox>())
                return true;
        }
    } catch (...) {}
    return false;
}

struct WheelOriginResult {
    bool eligible = false;
    bool inStrip = false;
    bool inProtected = false;
};

static WheelOriginResult ClassifyWheelOrigin(
    x::DependencyObject const& orig,
    x::FrameworkElement const& surface,
    x::FrameworkElement const& bar,
    c::ListView const& list,
    c::ScrollViewer const& viewer) noexcept {
    WheelOriginResult res{};
    if (!orig || !surface) return res;
    try {
        auto cur = orig;
        for (unsigned hop = 0; cur && hop <= tv3scroll::kMaxAncestorHops; ++hop) {
            if (cur.try_as<c::TextBox>() || cur.try_as<c::RichEditBox>() ||
                cur.try_as<c::PasswordBox>() || cur.try_as<c::Slider>() ||
                cur.try_as<c::ComboBox>() ||
                cur.try_as<c::MenuFlyoutPresenter>() ||
                cur.try_as<c::Primitives::Popup>() ||
                cur.try_as<c::Primitives::ScrollBar>()) {
                res.inProtected = true;
                return res;
            }
            if (auto sv = cur.try_as<c::ScrollViewer>(); sv && sv != viewer) {
                if (sv.VerticalScrollMode() != c::ScrollMode::Disabled &&
                    sv.ScrollableHeight() > tv3scroll::kMinOffsetChange) {
                    res.inProtected = true;
                    return res;
                }
            }
            if (cur == surface) {
                res.eligible = true;
                return res;
            }
            if (cur == bar || cur == list || cur == viewer) {
                res.inStrip = true;
            } else if (auto fe = cur.try_as<x::FrameworkElement>()) {
                if (DesktopBar(fe) || fe.Name() == L"DesktopsList" ||
                    IsTarget(fe.Name()) ||
                    winrt::get_class_name(fe) ==
                        L"WindowsInternal.ComposableShell.Experiences.Switcher."
                        L"VirtualDesktopElementThemed") {
                    res.inStrip = true;
                }
            }
            cur = m::VisualTreeHelper::GetParent(cur);
        }
    } catch (...) {
        return {};
    }
    return res;
}

static bool AnyScrollModifierPressed() noexcept {
    return (GetKeyState(VK_CONTROL) < 0) || (GetKeyState(VK_SHIFT) < 0) ||
           (GetKeyState(VK_MENU) < 0) || (GetKeyState(VK_LWIN) < 0) ||
           (GetKeyState(VK_RWIN) < 0);
}

static void HandleScrollWheel(
    std::shared_ptr<ScrollSignal> const& state,
    x::Input::PointerRoutedEventArgs const& args) noexcept {
    if (!state || !args) return;
    if (!scrollEnabled.load() || !nativeReady.load() || stopping.load() ||
        state->deliveryStopped.load() || state->stopped ||
        !state->owner.Owns(state->window))
        return;
    if (!local || local->endpoint.load() != state->window ||
        local->cleaned.load() || local->deliveryStopped.load() ||
        local->generation != generation.load() || !local->cfg.scrollAnywhere)
        return;
    Guard guard;
    if (!guard) return;
    try {
        auto surf = state->surface.get();
        auto bar = state->bar.get();
        auto listObj = state->list.get();
        auto viewerObj = state->viewer.get();
        auto list = listObj ? listObj.try_as<c::ListView>() : c::ListView{nullptr};
        auto viewer = viewerObj ? viewerObj.try_as<c::ScrollViewer>() : c::ScrollViewer{nullptr};
        if (!surf || !bar || !list || !viewer) return;
        const bool surfLoaded =
            surf.IsLoaded() && surf.Visibility() == x::Visibility::Visible;
        auto xr = surf.XamlRoot();
        const bool sameRoot = xr && bar.XamlRoot() == xr &&
                              list.XamlRoot() == xr && viewer.XamlRoot() == xr;
        const bool viewerLive =
            sameRoot && list.IsLoaded() && viewer.IsLoaded() &&
            viewer.Visibility() == x::Visibility::Visible;

        tv3scroll::RouteContext ctx{};
        ctx.featureEnabled = scrollEnabled.load() && local->cfg.scrollAnywhere;
        ctx.modReady = nativeReady.load();
        ctx.stopping = stopping.load();
        ctx.deliveryStopped = state->deliveryStopped.load() || state->stopped;
        ctx.generationCurrent = local->generation == generation.load();
        ctx.onOwnerThread = state->owner.Current();
        ctx.bindingValid = !state->stopped;
        ctx.surfaceActive = surfLoaded && sameRoot;
        ctx.viewerValid = viewerLive;
        if (!ctx.surfaceActive || !ctx.viewerValid) return;

        ctx.viewerHorizontalEnabled =
            viewer.HorizontalScrollMode() != c::ScrollMode::Disabled;
        ctx.isRtl = viewer.FlowDirection() != x::FlowDirection::LeftToRight;
        ctx.alreadyHandled = args.Handled();
        if (ctx.alreadyHandled) return;

        auto point = args.GetCurrentPoint(nullptr);
        if (!point) return;
        ctx.isMouseDevice =
            point.PointerDevice().PointerDeviceType() ==
            winrt::Windows::Devices::Input::PointerDeviceType::Mouse;
        auto props = point.Properties();
        const bool leftDrag = props.IsLeftButtonPressed();
        // Allow left-button press so users can smoothly scroll the desktop bar
        // while dragging a window thumbnail to another virtual desktop, both
        // outside and over the desktop tiles strip (where native ScrollViewer
        // leaves PointerWheelChanged unhandled during drag). Text selection,
        // scrollbar drag, popups and non-drag strip hover remain excluded.
        ctx.buttonOrDragOrCapture =
            props.IsRightButtonPressed() || props.IsMiddleButtonPressed() ||
            props.IsXButton1Pressed() || props.IsXButton2Pressed();
        ctx.isHorizontalWheel = props.IsHorizontalMouseWheel();
        ctx.wheelDelta = static_cast<double>(props.MouseWheelDelta());

        auto orig = args.OriginalSource().try_as<x::DependencyObject>();
        auto origin = ClassifyWheelOrigin(orig, surf, bar, list, viewer);
        ctx.originEligible = origin.eligible;
        ctx.inDesktopStrip = origin.inStrip && !leftDrag;
        ctx.inProtectedControl = origin.inProtected;

        ctx.editingOrIme = HasActiveTextEditOrIme(*local, xr);
        ctx.modifierPressed = AnyScrollModifierPressed();

        const auto now = GetTickCount64();
        const double observed = viewer.HorizontalOffset();
        const double limit = viewer.ScrollableWidth();
        const double viewport = viewer.ViewportWidth();
        UINT wheelLines = tv3scroll::kDefaultWheelScrollLines;
        if (!SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &wheelLines, 0))
            wheelLines = tv3scroll::kDefaultWheelScrollLines;
        ctx.scrollableWidth = limit;
        ctx.pixelsPerNotch = tv3scroll::ComputePixelsPerNotch(viewport, wheelLines);
        ctx.currentOffset = tv3scroll::EffectiveOffset(
            state->burst, observed, limit, now, ctx.wheelDelta);

        const auto decision = tv3scroll::EvaluateRoute(ctx);
        if (!decision.shouldRequest) {
            auto& budget = decision.reject == tv3scroll::RouteReject::NoMovement
                               ? scrollMoveTraces
                               : scrollTraces;
            const unsigned cap =
                decision.reject == tv3scroll::RouteReject::NoMovement ? 16u : 32u;
            if (budget.fetch_add(1) < cap)
                Wh_Log(L"SCROLL reject owner=%lu code=%d scrollable=%.1f offset=%.1f delta=%.0f",
                       local->tid, static_cast<int>(decision.reject),
                       limit, observed, ctx.wheelDelta);
            return;
        }

        bool accepted = false;
        bool callOk = false;
        try {
            accepted = viewer.ChangeView(
                winrt::box_value(decision.target)
                    .as<f::IReference<double>>(),
                nullptr, nullptr, false);
            callOk = true;
        } catch (...) {
            tv3scroll::ResetBurst(state->burst);
            return;
        }
        if (tv3scroll::ShouldMarkHandled(callOk, accepted)) {
            tv3scroll::RecordAccepted(state->burst, observed, decision.target, now);
            if (scrollMoveTraces.fetch_add(1) < 16)
                Wh_Log(L"SCROLL move owner=%lu offset=%.1f->%.1f scrollable=%.1f",
                       local->tid, observed, decision.target, limit);
            try {
                args.Handled(true);
            } catch (...) {
                // View change already accepted; do not reissue or roll back.
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL handled write failed after accepted ChangeView owner=%lu",
                           local->tid);
            }
        } else {
            tv3scroll::ResetBurst(state->burst);
            if (scrollTraces.fetch_add(1) < 32)
                Wh_Log(L"SCROLL changeview_rejected owner=%lu target=%.1f scrollable=%.1f",
                       local->tid, decision.target, limit);
        }
    } catch (...) {
        tv3scroll::ResetBurst(state->burst);
    }
}

bool ScrollWatch::Attach() noexcept {
    try {
        if (!signal->owner.Current() || wheelToken || witness.Live())
            return false;
        auto surf = signal->surface.get();
        if (!surf) return false;
        auto state = signal;
        auto w = witness.New(0);
        wheelToken = surf.PointerWheelChanged(x::Input::PointerEventHandler{
            [state, w](auto const&, x::Input::PointerRoutedEventArgs const& args) noexcept {
                (void)w;
                HandleScrollWheel(state, args);
            }});
        attached = true;
        return true;
    } catch (...) {
        return false;
    }
}

static bool ScrollBindingStillValid(ScrollWatch const& watch,
                                    x::FrameworkElement const& surface) noexcept {
    if (!watch.attached || !watch.signal || watch.signal->stopped) return false;
    try {
        auto surf = watch.signal->surface.get();
        auto bar = watch.signal->bar.get();
        auto listObj = watch.signal->list.get();
        auto viewerObj = watch.signal->viewer.get();
        auto list = listObj ? listObj.try_as<c::ListView>() : c::ListView{nullptr};
        auto viewer = viewerObj ? viewerObj.try_as<c::ScrollViewer>() : c::ScrollViewer{nullptr};
        if (!surf || surf != surface || !bar || !list || !viewer) return false;
        if (!surf.IsLoaded() || !list.IsLoaded() || !viewer.IsLoaded()) return false;
        auto xr = surf.XamlRoot();
        if (!xr || bar.XamlRoot() != xr || list.XamlRoot() != xr ||
            viewer.XamlRoot() != xr)
            return false;
        return viewer.HorizontalScrollMode() != c::ScrollMode::Disabled &&
               viewer.FlowDirection() == x::FlowDirection::LeftToRight;
    } catch (...) {
        return false;
    }
}

static bool HasScrollBindingForXamlRoot(ThreadState const& s,
                                        void* excludeKey,
                                        x::XamlRoot const& xr) noexcept {
    if (!xr) return false;
    for (auto const& item : s.pendingRoots) {
        if (item.first == excludeKey || !item.second.scrollWatch ||
            !item.second.scrollWatch->attached)
            continue;
        try {
            if (auto surf = item.second.scrollWatch->signal->surface.get();
                surf && surf.XamlRoot() == xr)
                return true;
        } catch (...) {}
    }
    return false;
}

// Reconcile experimental scroll subscriptions on the owning UI thread.
// Always runs on owner work so OFF fences and detaches even if fitting
// settings restoration is deferred by active IME composition.
static void ReconcileScroll(ThreadState& s) noexcept {
    if (stopping.load() || s.cleaned.load() || s.deliveryStopped.load()) return;
    const bool enabled = scrollEnabled.load();
    if (!enabled) {
        for (auto& item : s.pendingRoots) {
            item.second.scrollAttempts = 0;
            if (item.second.scrollWatch && item.second.DetachScroll()) {
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL detached reason=disabled owner=%lu", s.tid);
            }
        }
        return;
    }
    const bool genCurrent = s.generation == generation.load();
    if (!genCurrent || !s.cfg.scrollAnywhere) return;

    for (auto& item : s.pendingRoots) {
        auto& candidate = item.second;
        try {
            auto root = candidate.root.get();
            const bool isTimeline = root && TimelineRoot(root);
            const bool loaded = isTimeline && root.IsLoaded();
            if (!loaded) {
                if (candidate.scrollWatch && candidate.DetachScroll()) {
                    if (scrollTraces.fetch_add(1) < 32)
                        Wh_Log(L"SCROLL detached reason=unloaded owner=%lu", s.tid);
                }
                if (isTimeline) candidate.scrollAttempts = 0;
                continue;
            }
            if (candidate.scrollWatch) {
                if (ScrollBindingStillValid(*candidate.scrollWatch, root))
                    continue;
                if (!candidate.DetachScroll()) continue;
                candidate.scrollAttempts = 0;
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL detached reason=stale owner=%lu", s.tid);
            }
            if (!tv3scroll::AllowScrollDiscovery(
                    enabled, genCurrent, loaded, candidate.scrollWatch != nullptr,
                    candidate.scrollAttempts))
                continue;
            auto xr = root.XamlRoot();
            if (!xr) {
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL skip owner=%lu reason=no_xamlroot", s.tid);
                continue;
            }
            if (HasScrollBindingForXamlRoot(s, item.first, xr))
                continue;
            ++candidate.scrollAttempts;
            auto bar = TimelineBar(root);
            if (!bar) {
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL skip owner=%lu attempt=%u reason=no_bar",
                           s.tid, candidate.scrollAttempts);
                continue;
            }
            WalkBudget listBudget;
            listBudget.maxNodes = 512;
            listBudget.maxMs = 4;
            auto list = FindDesktopList(bar, listBudget);
            if (!list) {
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL skip owner=%lu attempt=%u reason=no_list",
                           s.tid, candidate.scrollAttempts);
                continue;
            }
            PCWSTR viewerReason = L"ok";
            auto viewer = FindDesktopListScrollViewer(bar, list, xr, viewerReason);
            if (!viewer) {
                if (scrollTraces.fetch_add(1) < 32)
                    Wh_Log(L"SCROLL skip owner=%lu attempt=%u reason=%ls",
                           s.tid, candidate.scrollAttempts, viewerReason);
                continue;
            }

            candidate.scrollWatch.reset(new ScrollWatch(
                s.endpoint.load(), item.first, s.deliveryStopped,
                root, bar, list, viewer));
            if (!candidate.scrollWatch->Attach()) {
                Wh_Log(L"SCROLL attach failed owner=%lu", s.tid);
                candidate.DetachScroll();
            } else if (scrollTraces.fetch_add(1) < 32) {
                Wh_Log(L"SCROLL bound owner=%lu scrollable=%.1f", s.tid,
                       viewer.ScrollableWidth());
            }
        } catch (...) {
            DiscoveryError(L"reconcile scroll");
        }
    }
}


// A message-only window is a private owner-thread transport, not a subclass
// or hook on Explorer's dispatch functions. All timers are callback-less and
// only exist while a finite fit/discovery request is pending.
static void PrepareKnownRoots(ThreadState& s) noexcept {
    for (auto& item : s.pendingRoots) {
        auto& candidate = item.second;
        if (!candidate.anchor && !candidate.watch) continue;
        candidate.dirty = true; candidate.next = 0;
        candidate.materializationAttempts = 0;
        candidate.scrollAttempts = 0;
        candidate.listProbeAt = 0;
        if (candidate.watch) candidate.watch->signal->listActive = false;
    }
    for (auto& item : s.entries) {
        auto& target = *item.second;
        if (target.attached && !target.suspend && !target.retire && !target.entry.failed)
            target.entry.request.Start(GetTickCount64());
    }
}
static void RunOwnerWork(ThreadState& s, bool knownOnly = false) noexcept {
    if (stopping.load() || !nativeReady.load() || s.cleaned.load() || s.deliveryStopped.load() || !s.endpoint.load() || s.inEndpoint) return;
    s.inEndpoint = true;
    if (std::exchange(s.showPending, false)) PrepareKnownRoots(s);
    s.posted = false;
    if (s.timer) { KillTimer(s.endpoint.load(), kRetry); s.timer = false; }
    const bool rootsPending = ScanRoots(knownOnly);
    if (!s.deliveryStopped.load()) {
        Tick();
        ReconcileScroll(s);
    }
    s.inEndpoint = false;
    if (!stopping.load() && !s.deliveryStopped.load() && s.endpoint.load() && (rootsPending || s.work)) {
        s.timer = SetTimer(s.endpoint.load(), kRetry, 16, nullptr) != 0;
        if (!s.timer) Wh_Log(L"ENDPOINT retry timer unavailable");
    }
    if (std::exchange(s.rerun, false)) RequestWork(s);
}
static void TryEarlyOwnerPass(HWND hwnd, void* rootId) noexcept {
    if (local && local->endpoint.load() == hwnd && !inside && !local->inEndpoint &&
        local->generation == generation.load()) {
        // Only the notifying proven root; no Tick, teardown or unrelated tree.
        ScanRoots(true, rootId);
        RequestWork(*local);
    }
}
static bool DetachOwner(ThreadState& s) noexcept {
    if (GetCurrentThreadId() != s.tid || s.inEndpoint) return false;
    bool detached = true;
    for (auto& root : s.pendingRoots) if (!root.second.Detach()) detached = false;
    for (auto& target : s.entries) if (!target.second->Detach()) detached = false;
    if (!detached) return false;
    // Property restoration is separate from executable callback lifetime.
    // Do not block safe unload on an active long rename's deferred cap.
    s.restored = RestoreThread(s) && s.restored;
    s.entries.clear(); s.pendingRoots.clear(); s.cache.items.clear();
    s.deliveryStopped.store(true);
    return true;
}
static void RetryBlockedWake(ThreadState& state) noexcept {
    // A nested pump can consume the only posted update outside RunOwnerWork.
    // Keep a callback-less owner timer armed until the guard has exited.
    if (!stopping.load() && !state.deliveryStopped.load() && state.endpoint.load() && !state.timer) {
        state.timer = SetTimer(state.endpoint.load(), kRetry, 32, nullptr) != 0;
        if (!state.timer) Wh_Log(L"WAKE retry timer unavailable owner=%lu", state.tid);
        else if (wakeTraces.fetch_add(1) < 32) Wh_Log(L"WAKE blocked; retry armed owner=%lu", state.tid);
    }
}
static bool OwnsEndpoint(ThreadState const& s, HWND hwnd) noexcept;
struct EndpointFrame {
    EndpointFrame() noexcept { ++endpointDepth; }
    ~EndpointFrame() { --endpointDepth; }
};
static LRESULT CALLBACK EndpointProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    EndpointFrame frame;
    if (message == WM_NCCREATE) {
        auto* create = reinterpret_cast<CREATESTRUCTW*>(lp);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        return TRUE;
    }
    auto* state = reinterpret_cast<ThreadState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (!state || state != local) return DefWindowProcW(hwnd, message, wp, lp);
    if (message == kShow && hwnd == state->endpoint.load() && !stopping.load()) {
        // Unlike an ordinary wake, this invalidates known roots even when
        // rapid/nested Show calls share the same session epoch.
        state->showPending = true;
        if (!tv3eventpolicy::ConsumeWake(false, state->inEndpoint || inside, state->posted, state->rerun)) {
            RetryBlockedWake(*state); return 0;
        }
        RunOwnerWork(*state); return 0;
    }
    if (hwnd == state->endpoint.load() && (message == kUpdate || (message == WM_TIMER && wp == kRetry))) {
        const bool blocked = state->inEndpoint || inside;
        if (!tv3eventpolicy::ConsumeWake(message == kUpdate, blocked, state->posted, state->rerun)) {
            RetryBlockedWake(*state); return 0;
        }
        RunOwnerWork(*state); return 0;
    }
    if (message == kCleanup) {
        if (!stopping.load() || state->inEndpoint || inside || state->cleaning || recoveryDepth || endpointDepth != 1) return 0;
        state->cleaning = true;
        if (!DetachOwner(*state)) { state->cleaning = false; return 0; }
        if (state->timer) { if (auto primary = state->endpoint.load()) KillTimer(primary, kRetry); state->timer = false; }
        // Destroy both private transports on their owner. Destroy the window
        // receiving this synchronous message last, so the sender joins return.
        auto destroy = [state](HWND window) noexcept {
            if (!window) return true;
            if (!OwnsEndpoint(*state, window)) {
                // Never destroy a recycled handle; discard only the stale slot.
                if (state->endpoint.load() == window) state->endpoint.store(nullptr);
                if (state->recovery.load() == window) state->recovery.store(nullptr);
                return true;
            }
            MSG msg{};
            // Never consume WM_QUIT or any other window's queued work.
            while (PeekMessageW(&msg, window, 0, 0, PM_NOREMOVE) && msg.hwnd == window && msg.message != WM_QUIT) {
                if (!PeekMessageW(&msg, window, msg.message, msg.message, PM_REMOVE)) break;
                if (msg.message == WM_QUIT) { PostQuitMessage(static_cast<int>(msg.wParam)); break; }
            }
            return DestroyWindow(window) != FALSE;
        };
        auto other = hwnd == state->endpoint.load() ? state->recovery.load() : state->endpoint.load();
        if (!destroy(other) || !destroy(hwnd)) { state->cleaning = false; return 0; }
        state->cleaning = false;
        state->endpointEnd.store(tv3eventpolicy::EndpointEnd::Active);
        state->cleaned.store(true);
        local = nullptr;
        Wh_Log(L"CLEANUP owner=%lu callbacks=revoked restored=%d", state->tid, state->restored);
        return 1;
    }
    if (message == WM_NCDESTROY) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        // A failed CreateWindow or independently destroyed backup has no work
        // transport to invalidate. The main window remains usable.
        if (hwnd == state->recovery.load()) {
            state->recovery.store(nullptr);
            return DefWindowProcW(hwnd, message, wp, lp);
        }
        if (hwnd != state->endpoint.load()) return DefWindowProcW(hwnd, message, wp, lp);
        state->deliveryStopped.store(true);
        if (state->timer) { KillTimer(hwnd, kRetry); state->timer = false; }
        if (state->cleaning) {
            state->endpoint.store(nullptr);
            return DefWindowProcW(hwnd, message, wp, lp);
        }
        using End = tv3eventpolicy::EndpointEnd;
        state->endpointEnd.store(End::Closing);
        const bool detached = !state->inEndpoint && !inside && DetachOwner(*state);
        const auto result = DefWindowProcW(hwnd, message, wp, lp);
        state->endpoint.store(nullptr);
        // No cleaned acknowledgement until a separate synchronous private
        // window call joins this WndProc return (or the thread exits).
        state->endpointEnd.store(detached ? End::Detached : End::Lost);
        return result;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}
static bool RegisterEndpoint() noexcept {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<PCWSTR>(&EndpointProc), &module)) return false;
    endpointInstance = module;
    recoveryMessage = RegisterWindowMessageW(L"Windhawk_BetterVirtualDesktopNames_Recovery_3011");
    if (!recoveryMessage) return false;
    WNDCLASSW cls{}; cls.lpfnWndProc = EndpointProc;
    cls.hInstance = endpointInstance; cls.lpszClassName = endpointClass;
    endpointAtom = RegisterClassW(&cls);
    return endpointAtom != 0;
}
static void UnregisterEndpoint() noexcept {
    if (!endpointAtom) return;
    // No callback-bearing class may survive mod unload. Only our private
    // class is registered, with no windows remaining on the normal path.
    while (!UnregisterClassW(endpointClass, endpointInstance)) {
        if (GetLastError() == ERROR_CLASS_DOES_NOT_EXIST) break;
        Wh_Log(L"ENDPOINT class unregister blocked; retrying");
        Sleep(50);
    }
    endpointAtom = 0;
}
static void WakeOwners(bool show = false) noexcept;
static void BeforeShow() noexcept {
    // Existing roots can be fitted before native Show presents them. Never
    // inspect unrelated roots from this path; first creation uses Loaded.
    if (stopping.load()) return;
    // Show may be on a different thread than XAML. Wake known owner
    // endpoints before the native call without a cross-thread blocking send.
    Wh_Log(L"SHOW_REQUEST owner=%lu epoch=%u", GetCurrentThreadId(), sessionEpoch.load());
    WakeOwners(true);
    TryCurrentWindow();
    if (!local || inside || local->inEndpoint) return;
    local->showPending = true;
    RunOwnerWork(*local, true);
}
static void AfterShow() noexcept {
    TryCurrentWindow();
    // Earliest explicit safe owner-thread opportunity after native Show.
    // A newly allocated control may still require its first actual layout.
    if (local && !inside && !local->inEndpoint) RunOwnerWork(*local);
    WakeOwners();
}
static bool OwnsEndpoint(ThreadState const& s, HWND hwnd) noexcept {
    DWORD pid = 0;
    return hwnd && GetWindowThreadProcessId(hwnd, &pid) == s.tid &&
           pid == GetCurrentProcessId() &&
           GetWindowLongPtrW(hwnd, GWLP_USERDATA) == reinterpret_cast<LONG_PTR>(&s);
}
static void WakeOwners(bool show) noexcept {
    if (!registry) return;
    std::lock_guard lock(registry->mutex);
    for (auto* s : registry->threads)
        if (!s->cleaned.load() && !s->deliveryStopped.load())
            if (auto hwnd = s->endpoint.load(); OwnsEndpoint(*s, hwnd))
                PostMessageW(hwnd, show ? kShow : kUpdate, 0, 0);
}



// Last-resort transport repair, only during stopped runtime cleanup. Inspired
// by the thread-scoped RunFromWindowThread pattern in Taskbar Labels (GPLv3).
// Never dispatch XAML work from the hook; create a private endpoint and join
// its synchronous cleanup after the temporary hook has been removed.
struct RecoverySearch { DWORD tid; HWND found{}; };
static BOOL CALLBACK FindRecoveryWindow(HWND hwnd, LPARAM param) {
    auto& search = *reinterpret_cast<RecoverySearch*>(param);
    DWORD pid = 0;
    if (GetWindowThreadProcessId(hwnd, &pid) == search.tid && pid == GetCurrentProcessId()) {
        search.found = hwnd; return FALSE;
    }
    return TRUE;
}
static LRESULT CALLBACK RecoveryHook(int code, WPARAM wp, LPARAM lp) {
    ++recoveryDepth;
    auto result = CallNextHookEx(nullptr, code, wp, lp);
    if (code == HC_ACTION && lp && recoveryDepth == 1 && stopping.load()) {
        const auto& msg = *reinterpret_cast<CWPSTRUCT const*>(lp);
        auto* state = recoveryRequest.load();
        if (state && msg.message == recoveryMessage && msg.hwnd == recoveryTarget.load() &&
            state->tid == GetCurrentThreadId() && state->Alive() && !OwnsEndpoint(*state, state->recovery.load()) &&
            !state->inEndpoint && !inside && !endpointDepth && state->endpointEnd.load() != tv3eventpolicy::EndpointEnd::Closing &&
            (!local || local == state)) {
            local = state;
            auto hwnd = CreateWindowExW(0, endpointClass, L"", 0, 0, 0, 0, 0,
                                       HWND_MESSAGE, nullptr, endpointInstance, state);
            if (hwnd) state->recovery.store(hwnd);
        }
    }
    --recoveryDepth;
    return result;
}
static bool RecoverEndpoint(ThreadState& s) noexcept {
    if (!stopping.load() || !s.Alive() || !recoveryMessage) return false;
    RecoverySearch search{s.tid};
    EnumThreadWindows(s.tid, FindRecoveryWindow, reinterpret_cast<LPARAM>(&search));
    if (!search.found) {
        // Message-only native windows are not returned by EnumThreadWindows.
        for (HWND hwnd = nullptr; (hwnd = FindWindowExW(HWND_MESSAGE, hwnd, nullptr, nullptr)); )
            if (!FindRecoveryWindow(hwnd, reinterpret_cast<LPARAM>(&search))) break;
    }
    if (!search.found || !s.Alive()) return false;
    DWORD pid = 0;
    if (GetWindowThreadProcessId(search.found, &pid) != s.tid || pid != GetCurrentProcessId()) return false;
    recoveryTarget.store(search.found); recoveryRequest.store(&s);
    auto hook = SetWindowsHookExW(WH_CALLWNDPROC, RecoveryHook, nullptr, s.tid);
    if (!hook) { recoveryRequest.store(nullptr); recoveryTarget.store(nullptr); return false; }
    SendMessageW(search.found, recoveryMessage, 0, 0);
    // No timeout-as-success. If the target dies, its hook cannot execute again.
    while (!UnhookWindowsHookEx(hook) && !s.Dead()) {
        if (GetLastError() == ERROR_INVALID_HOOK_HANDLE) break;
        Wh_Log(L"CLEANUP temporary recovery hook removal blocked"); Sleep(50);
    }
    recoveryRequest.store(nullptr); recoveryTarget.store(nullptr);
    // The next private synchronous call also rejects a nested hook frame.
    // If creation failed, the caller retries; never report success prematurely.
    return OwnsEndpoint(s, s.recovery.load());
}


// Synchronous cleanup joins a live owner through either private transport.
// Only a signaled thread handle permits foreign inspection of witness records.
static void CleanupOwners() noexcept {
    if (!registry) return;
    using Action = tv3eventpolicy::CleanupAction;
    constexpr ULONGLONG deadWitnessGraceMs = 1000;
    for (auto* s : registry->threads) {
        std::optional<ULONGLONG> deadWitnessSince;
        unsigned attempts = 0;
        for (;;) {
            auto hwnd = s->endpoint.load();
            auto backup = s->recovery.load();
            const bool dead = s->Dead();
            const bool alive = !dead && s->Alive();
            const bool cleaned = s->cleaned.load();
            const auto end = s->endpointEnd.load();
            const bool owned = alive && OwnsEndpoint(*s, hwnd);
            const bool recoveryOwned = alive && OwnsEndpoint(*s, backup);
            const bool empty = dead && s->entries.empty() && s->pendingRoots.empty();
            const unsigned witnesses = dead ? DeadOwnerWitnesses(*s) : 0;
            auto action = tv3eventpolicy::OwnerCleanup(s->cleanupJoined.load(), dead, alive, end, empty, owned, recoveryOwned, witnesses);
            if (action == Action::Done) break;
            // The signaled owner cannot execute revocation. Allow a short
            // grace period for a delayed external release, then abandon the
            // records rather than block Windhawk's engine indefinitely.
            // This is a bounded-risk fallback, NOT proof of delegate quiescence:
            // a later invocation or Release may still enter the unloaded DLL.
            bool deadWitnessTimeout = false;
            if (dead && witnesses && action == Action::Wait) {
                s->deliveryStopped.store(true);
                const auto now = GetTickCount64();
                if (!deadWitnessSince) deadWitnessSince = now;
                if (now - *deadWitnessSince < deadWitnessGraceMs) {
                    Sleep(50);
                    continue;
                }
                deadWitnessTimeout = true;
                action = Action::AbandonDead;
            }
            if (action == Action::DisposeEmptyDead || action == Action::AbandonDead) {
                s->deliveryStopped.store(true);
                // An empty, signaled owner has no remaining restoration
                // obligation. Retain a recorded restoration failure, and do
                // not extend this classification to a nonempty ledger.
                if (action == Action::AbandonDead && !cleaned)
                    s->restored = end == tv3eventpolicy::EndpointEnd::Detached && s->restored;
                s->cleaned.store(true);
                if (action == Action::DisposeEmptyDead && s->restored) {
                    Wh_Log(L"CLEANUP EMPTY_DEAD owner=%lu witnesses=0 abandoned=0 restored=1", s->tid);
                    break;
                }
                if (action == Action::AbandonDead) {
                    s->abandoned = true;
                    if (s->thread) { CloseHandle(s->thread); s->thread = nullptr; }
                }
                if (deadWitnessTimeout)
                    Wh_Log(L"CLEANUP DEAD_TIMEOUT owner=%lu witnesses=%u abandoned=1 restored=%d; delegate quiescence not proven",
                           s->tid, witnesses, s->restored);
                else
                    Wh_Log(L"CLEANUP DEAD owner=%lu witnesses=0 abandoned=%d restored=%d", s->tid, s->abandoned, s->restored);
                break;
            }
            if (dead) s->deliveryStopped.store(true);
            if (action == Action::Send) {
                if (!attempts) Wh_Log(L"CLEANUP begin owner=%lu", s->tid);
                // SendMessageW is synchronous; an acknowledged cleanup has
                // destroyed both windows and returned from its callback.
                if (SendMessageW(owned ? hwnd : backup, kCleanup, 0, 0) == 1 && s->cleaned.load()) {
                    s->cleanupJoined.store(true);
                    break;
                }
            } else if (action == Action::Recover) {
                if (RecoverEndpoint(*s)) { Wh_Log(L"CLEANUP recovery transport recreated owner=%lu", s->tid); continue; }
            }
            if (++attempts == 1 || attempts % 100 == 0)
                Wh_Log(L"CLEANUP BLOCKED owner=%lu alive=%d dead=%d witnesses=%u; safe unload not proven", s->tid, alive, dead, witnesses);
            Sleep(50);
        }
    }
}


// Native Show calls are only session triggers; their opaque this/parameters
// are never interpreted as objects. The resolved signatures are exact.
using ShowTaskFn = HRESULT(WINAPI*)(void*, void*, void*, int);
using ShowSwitcherFn = HRESULT(WINAPI*)(void*, void*, int);
static ShowTaskFn showTask{}, showGaming{};
static ShowSwitcherFn showSwitcher{};
static HRESULT WINAPI ShowTaskHook(void* self,
                                   void* manager,
                                   void* monitor,
                                   int flags) {
    if (!stopping.load() && nativeReady.load()) {
        BeginSession();
        MarkShowThread();
        BeforeShow();
    }
    auto hr = showTask(self, manager, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        AfterShow();
        Wh_Log(L"SESSION TaskViewHost::Show hr=0x%08X",
               static_cast<unsigned>(hr));
    }
    return hr;
}
static HRESULT WINAPI ShowGamingHook(void* self,
                                     void* manager,
                                     void* monitor,
                                     int flags) {
    if (!stopping.load() && nativeReady.load()) {
        BeginSession();
        MarkShowThread();
        BeforeShow();
    }
    auto hr = showGaming(self, manager, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        AfterShow();
    }
    return hr;
}
static HRESULT WINAPI ShowSwitcherHook(void* self, void* monitor, int flags) {
    if (!stopping.load() && nativeReady.load()) {
        BeginSession();
        MarkShowThread();
        BeforeShow();
    }
    auto hr = showSwitcher(self, monitor, flags);
    if (!stopping.load() && nativeReady.load()) {
        Arm();
        AfterShow();
    }
    return hr;
}
static unsigned InstallHost(HMODULE mod) {
    if (!mod)
        return 0;
    struct H { void* address{}; };
    H h[3]{};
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
    static constexpr PCWSTR labels[] = {L"TaskViewHost::Show", L"XamlGamingTaskViewHost::Show", L"VirtualDesktopSwitcherHost::Show"};
    for (size_t i = 0; i < ARRAYSIZE(h); ++i) {
        if (!ExecutableInModule(mod, h[i].address)) {
            Wh_Log(L"HOST_SYMBOL %ls unavailable", labels[i]);
            continue;
        }
        bool duplicate = false;
        for (size_t j = 0; j < ARRAYSIZE(h); ++j)
            if (i != j && h[i].address == h[j].address)
                duplicate = true;
        bool ok = false;
        if (!duplicate) {
            if (i == 0) ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowTaskFn>(h[i].address), ShowTaskHook, &showTask);
            if (i == 1) ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowTaskFn>(h[i].address), ShowGamingHook, &showGaming);
            if (i == 2) ok = WindhawkUtils::SetFunctionHook(reinterpret_cast<ShowSwitcherFn>(h[i].address), ShowSwitcherHook, &showSwitcher);
        }
        if (ok) ++count;
        Wh_Log(L"HOST_SYMBOL %ls %ls", labels[i], ok ? L"registered" : L"skipped");
    }
    return count;
}
static HANDLE bootstrapStop = nullptr, bootstrapThread = nullptr;
static HMODULE xamlReference = nullptr, hostReference = nullptr;
static std::atomic<bool> bootstrapDone{false};
static DWORD ShellPid() noexcept {
    DWORD pid = 0;
    if (auto hwnd = GetShellWindow()) GetWindowThreadProcessId(hwnd, &pid);
    return pid;
}
// Only the bootstrap worker calls these helpers. On a transient module
// disappearance, release the partial acquisition before waiting again.
static bool AcquireBootstrapModules() noexcept {
    HMODULE xaml = nullptr, host = nullptr;
    if (!GetModuleHandleExW(0, L"Windows.UI.Xaml.dll", &xaml))
        return false;
    if (!GetModuleHandleExW(0, L"twinui.pcshell.dll", &host)) {
        FreeLibrary(xaml);
        return false;
    }
    xamlReference = xaml;
    hostReference = host;
    return true;
}
static bool WaitBootstrapRetry(unsigned& delay) noexcept {
    const auto wait = WaitForSingleObject(bootstrapStop, delay);
    if (wait != WAIT_TIMEOUT) {
        if (wait != WAIT_OBJECT_0)
            Wh_Log(L"INACTIVE bootstrap wait failed");
        return false;
    }
    delay = tv3hardening::NextBootstrapDelay(delay);
    return !stopping.load();
}
// Bootstrap is independent of Explorer message and loader traffic. It checks
// only module presence and shell identity on its own worker. The stop event
// interrupts the bounded backoff; no UI object or loader hook is involved.
// Module references remain held until Windhawk removes the native hooks.
static DWORD WINAPI Bootstrap(void*) noexcept {
    try {
        unsigned delay = 125;
        while (!stopping.load()) {
            auto pid = ShellPid();
            auto decision = tv3hardening::DecideBootstrap(
                stopping.load(), pid, GetCurrentProcessId(),
                GetModuleHandleW(L"Windows.UI.Xaml.dll") != nullptr,
                GetModuleHandleW(L"twinui.pcshell.dll") != nullptr);
            if (decision == tv3hardening::BootstrapAction::RejectProcess) {
                Wh_Log(L"inactive: non-shell Explorer");
                break;
            }
            if (decision == tv3hardening::BootstrapAction::Stop)
                break;
            if (decision == tv3hardening::BootstrapAction::Wait ||
                !AcquireBootstrapModules()) {
                if (!WaitBootstrapRetry(delay))
                    break;
                continue;
            }
            if (stopping.load())
                break;
            auto start = GetTickCount64();
            auto xamlCount = InstallXaml(xamlReference);
            auto hostCount = stopping.load() ? 0 : InstallHost(hostReference);
            if (!stopping.load() &&
                tv3hardening::CanActivate(xamlCount, hostCount)) {
                BeginSession();
                if (!Wh_ApplyHookOperations()) {
                    Wh_Log(L"INACTIVE apply hooks failed");
                } else if (!stopping.load()) {
                    nativeReady.store(true);
                    Wh_Log(L"READY 3.0.11 xaml=%u host=%u resolve_ms=%llu",
                           xamlCount, hostCount, GetTickCount64() - start);
                    Wh_Log(L"SCROLL config enabled=%u",
                           scrollEnabled.load() ? 1u : 0u);
                }
            } else
                Wh_Log(
                    L"INACTIVE unsupported symbols xaml=%u "
                    L"host=%u",
                    xamlCount, hostCount);
            break;
        }
    } catch (...) {
        Wh_Log(L"INACTIVE bootstrap exception");
    }
    bootstrapDone.store(true);
    return 0;
}
static void ReleaseBootstrap() noexcept {
    if (bootstrapThread) {
        CloseHandle(bootstrapThread);
        bootstrapThread = nullptr;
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
        scrollEnabled.store(registry->config.scrollAnywhere);
        stopping.store(false);
        bootstrapStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!bootstrapStop || !RegisterEndpoint()) {
            stopping.store(true);
            UnregisterEndpoint();
            ReleaseBootstrap();
            delete registry;
            registry = nullptr;
            return FALSE;
        }
        return TRUE;
    } catch (...) {
        stopping.store(true);
        UnregisterEndpoint();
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
        Wh_Log(L"INACTIVE worker creation failed");
        return;
    }
    Wh_Log(L"WAITING for shell/native modules");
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
            scrollEnabled.store(config.scrollAnywhere);
        }
        Wh_Log(L"SCROLL config enabled=%u", config.scrollAnywhere ? 1u : 0u);
        WakeOwners();
    } catch (...) {
        Wh_Log(L"SETTINGS update rejected");
    }
}
void Wh_ModBeforeUninit() {
    using namespace tv3;
    stopping.store(true);
    nativeReady.store(false);
    scrollEnabled.store(false);
    if (bootstrapStop)
        SetEvent(bootstrapStop);
    // HookSymbols is synchronous and not cancellable. Never unload executable
    // code while the worker still runs, even if symbol downloading is slow.
    if (bootstrapThread) {
        if (WaitForSingleObject(bootstrapThread, 2000) != WAIT_OBJECT_0) {
            Wh_Log(L"CLEANUP waiting for in-flight symbol resolution");
            WaitForSingleObject(bootstrapThread, INFINITE);
        }
    }
    // A concurrent hook apply may have published READY before the worker
    // observed stopping. Reassert inactivity after the worker is joined.
    nativeReady.store(false);
    workGate.Close();
    while (!workGate.Idle()) Sleep(10);
    CleanupOwners();
    UnregisterEndpoint();
}
void Wh_ModUninit() {
    using namespace tv3;
    // New visual work is closed before hook removal. Do not destroy state
    // while a previously entered UI operation is still using it.
    while (!workGate.Idle())
        Sleep(10);
    unsigned uncleaned = 0;
    unsigned disposed = 0, abandoned = 0;
    // The engine has removed hooks. Do not release apartment-bound XAML state
    // from a foreign thread. A live unresponsive apartment remains a release gate.
    // Dead-owner witness timeouts are explicitly abandoned and reported, not clean.
    if (registry) {
        for (auto* state : registry->threads) {
            if (!state->cleaned.load() || !state->restored)
                ++uncleaned;
            if (state->abandoned) { ++abandoned; continue; }
            DisposeThread(state);
            ++disposed;
        }
        delete registry;
        registry = nullptr;
    }
    ReleaseBootstrap();
    Wh_Log(
        L"END discovered=%u updateErrors=%u uncleanedThreadStates=%u "
        L"disposedThreadStates=%u abandonedThreadStates=%u",
        discovered.load(), appliedErrors.load(), uncleaned, disposed, abandoned);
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

// Root hook tables and deferred discovery state.
TV3_ASSERT_TRIVIAL_STORAGE(rootGet);
TV3_ASSERT_TRIVIAL_STORAGE(rootPut);
TV3_ASSERT_TRIVIAL_STORAGE(switcherCallerModule);
TV3_ASSERT_TRIVIAL_STORAGE(rootGetHooks);
TV3_ASSERT_TRIVIAL_STORAGE(rootPutHooks);
TV3_ASSERT_TRIVIAL_STORAGE(discoveryErrors);
TV3_ASSERT_TRIVIAL_STORAGE(showThreadEpoch);
TV3_ASSERT_TRIVIAL_STORAGE(sourceTraceEpoch);
TV3_ASSERT_TRIVIAL_STORAGE(sourceTraceCount);

// Session, work and discovery state.
TV3_ASSERT_TRIVIAL_STORAGE(stopping);
TV3_ASSERT_TRIVIAL_STORAGE(nativeReady);
TV3_ASSERT_TRIVIAL_STORAGE(scrollEnabled);
TV3_ASSERT_TRIVIAL_STORAGE(generation);
TV3_ASSERT_TRIVIAL_STORAGE(discovered);
TV3_ASSERT_TRIVIAL_STORAGE(appliedErrors);
TV3_ASSERT_TRIVIAL_STORAGE(rootHits);
TV3_ASSERT_TRIVIAL_STORAGE(rootTraces);
TV3_ASSERT_TRIVIAL_STORAGE(wakeTraces);
TV3_ASSERT_TRIVIAL_STORAGE(scrollTraces);
TV3_ASSERT_TRIVIAL_STORAGE(scrollMoveTraces);
TV3_ASSERT_TRIVIAL_STORAGE(sessionUntil);
TV3_ASSERT_TRIVIAL_STORAGE(sessionEpoch);
TV3_ASSERT_TRIVIAL_STORAGE(lastBegin);
TV3_ASSERT_TRIVIAL_STORAGE(inside);
TV3_ASSERT_TRIVIAL_STORAGE(eps);

// Hook trampolines, bootstrap handles and host function pointers.
TV3_ASSERT_TRIVIAL_STORAGE(showTask);
TV3_ASSERT_TRIVIAL_STORAGE(showGaming);
TV3_ASSERT_TRIVIAL_STORAGE(showSwitcher);
TV3_ASSERT_TRIVIAL_STORAGE(endpointInstance);
TV3_ASSERT_TRIVIAL_STORAGE(recoveryMessage);
TV3_ASSERT_TRIVIAL_STORAGE(recoveryRequest);
TV3_ASSERT_TRIVIAL_STORAGE(recoveryTarget);
TV3_ASSERT_TRIVIAL_STORAGE(recoveryDepth);
TV3_ASSERT_TRIVIAL_STORAGE(endpointDepth);
TV3_ASSERT_TRIVIAL_STORAGE(endpointAtom);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapStop);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapThread);
TV3_ASSERT_TRIVIAL_STORAGE(xamlReference);
TV3_ASSERT_TRIVIAL_STORAGE(hostReference);
TV3_ASSERT_TRIVIAL_STORAGE(bootstrapDone);

#undef TV3_ASSERT_TRIVIAL_STORAGE


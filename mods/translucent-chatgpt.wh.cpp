// ==WindhawkMod==
// @id              translucent-chatgpt
// @name            Translucent ChatGPT
// @description     Adjustable glass transparency throughout the ChatGPT app
// @version         1.1.1
// @author          stephenrblake
// @github          https://github.com/stephenrblake
// @include         ChatGPT.exe
// @include         Skydive.exe
// @compilerOptions -lruntimeobject -lole32 -loleaut32
// @architecture    amd64
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Translucent ChatGPT

Adjustable glass transparency throughout the ChatGPT app for Windows. Works best with [DWMBlurGlass](https://github.com/Maplespe/DWMBlurGlass).

![Translucent ChatGPT in dark mode with a sunset visible through the sidebar and chat](https://raw.githubusercontent.com/stephenrblake/translucent-chatgpt/main/chatgpt7.png)

![Translucent ChatGPT in light mode with a sunlit forest visible through the sidebar and chat](https://raw.githubusercontent.com/stephenrblake/translucent-chatgpt/main/chatgpt8.png)

## Getting started

1. In Windows Settings, turn on **Transparency effects**.
2. In ChatGPT Settings, search for **Translucent sidebar** and turn it on.
3. Under **Appearance → Visual Style**, choose how the glass looks.
   - **Color mode** switches between light and dark.
   - **Background** sets the color that tints the glass.
4. In Windhawk, choose a transparency preset and save. New installations start with **Balanced**. Choose **Custom** to adjust the sidebar and top bar separately from the chat panes.

**Live settings (experimental).** Saving in Windhawk updates open ChatGPT windows. A suspended window may catch up when you return to it.

**Custom settings.** Leave opacity at **-1** to use the saved transparency shown below it, including any value from 1.0. Set opacity from **0** (no tint) to **100** (fully opaque) to override it. Returning to **-1** restores the saved value. For example, 80% transparency gives 20% opacity.

Older Windhawk versions always show all four fields. Each saved transparency applies only in **Custom** mode when its matching opacity is **-1**.

## Options

On a new installation, **-1** in **Custom** mode gives the sidebar and top bar 10% opacity and the chat panes 50% opacity.

- **Disable tooltips** (off) hides hover hints, including native title text. You can still hover over chats and projects in the sidebar to see their previews.
- **Use OpenAI Sans for interface text** (off) sets the initial interface font. The **UI font** button in the ChatGPT Settings header switches fonts for the current window only.
- **Auto-hide scrollbars** (on) shows the thumb while scrolling or hovering over the scrollbar.
- **Increase scrollbar size** (on) adds 4 pixels to the scrollbar width or height. Turn off both scrollbar options for the original scrollbars.
- **Increase interface text size** (off) enlarges the wordmark, conversation titles and menu labels, and emphasizes headings. Message text keeps its original size.
- **Use opaque context menus** (off) gives right-click menus, three-dot menus, toolbar menus and their submenus a solid background. It also makes sidebar previews and the model picker opaque.
- **Use translucent notification popups** (on) blurs the content behind brief notifications and removes their borders. Turn it off to restore ChatGPT’s original styling and dismissal animations.
- **Use iMessage-style Dot chat** (off) centers Dot’s avatar and name in a taller header above the conversation, even when the right panel is open.
- **Enable performance tweaks** (on) reduces layout work while the sidebar moves. It also remembers the heights of completed Mermaid diagrams in this window, and rewrites a few ChatGPT style rules that can make long chats scroll slowly.

## Skydive (experimental)

Skydive is ChatGPT’s floating bar and task bubbles. The mod runs in the separate `Skydive.exe` process only when you opt in.

- **Enable translucency in Skydive** (off) adds glass to the bar, task bubbles and taskbar animation. It also makes the flower blue and gives tooltips a solid background.
- **Keep Skydive blurred when minimizing** (on) adds blur to the caption as the bar shrinks toward the taskbar.

Quit and reopen Skydive after enabling the feature. Turning it off stops styling new surfaces. Restart Skydive to refresh existing ones.

## Other interface changes

Side chats use the same message styling and opacity as the main chat. The three-dot menu blurs the content behind it in either pane unless you turn on **Use opaque context menus**.

Chat and project previews in the sidebar use a lighter tint than action menus. By default, both blur the content behind them while keeping the popup text sharp.

The mod also adjusts the splash screen and the way the app fades in at startup.

## Compatibility

If a window still looks unchanged after saving settings or updating the mod, choose **File → New Window** in ChatGPT. If the new window is also unchanged, fully quit and reopen ChatGPT.

Designed for the x64 Microsoft Store version of ChatGPT (OpenAI.Codex) on Intel and AMD processors. Native ARM64 builds are unsupported. Tested on Windows 11 25H2 and 26H2.

This unofficial mod depends on ChatGPT’s interface. App updates may affect the appearance of some controls. The mod uses app-provided markers where available. The mod still checks English labels for usage-limit notices, some image controls, and certain sharing and notification dialogs. The added font switch is in English.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Transparency: balanced
  $name: Transparency
  $description: Save to update open ChatGPT windows.
  $options:
  - full: More transparent
  - balanced: Balanced
  - low: More opaque
  - custom: Custom
- ChromeOpacity: -1
  $name: Sidebar and top bar opacity (%)
  $description: In Custom, -1 uses the transparency below. Set 0 for no tint or 100 for opaque.
  #! $min: -1
  #! $max: 100
  #! $format: slider
  #! $showIf: {Transparency: custom}
- ChromeTransparency: 90
  $name: Saved sidebar and top bar transparency (%)
  $description: Used in Custom only at -1 opacity. Keeps your 1.0 value. 0 is opaque and 100 adds no tint.
  #! $min: 0
  #! $max: 100
  #! $format: slider
  #! $showIf: {Transparency: custom, ChromeOpacity: -1}
- ChatOpacity: -1
  $name: Chat pane opacity (%)
  $description: In Custom, -1 uses the transparency below. Set 0 for no tint or 100 for opaque.
  #! $min: -1
  #! $max: 100
  #! $format: slider
  #! $showIf: {Transparency: custom}
- ChatTransparency: 50
  $name: Saved chat pane transparency (%)
  $description: Used in Custom only at -1 opacity. Keeps your 1.0 value. 0 is opaque and 100 adds no tint.
  #! $min: 0
  #! $max: 100
  #! $format: slider
  #! $showIf: {Transparency: custom, ChatOpacity: -1}
- DisableTooltips: false
  $name: Disable tooltips
  $description: Hide tooltips in ChatGPT.
- UseOpenAISans: false
  $name: Use OpenAI Sans for interface text
  $description: Sets the initial font. The font button in ChatGPT Settings changes only the current window.
- AutoHideScrollbars: true
  $name: Auto-hide scrollbars
  $description: Show the thumb while scrolling or hovering over the scrollbar.
- LargerScrollbars: true
  $name: Increase scrollbar size
  $description: Add 4 pixels to the width or height. Turn both scrollbar options off to use the app’s scrollbars.
- LargerInterfaceText: false
  $name: Increase interface text size
  $description: Enlarge the wordmark, titles and menu labels, and emphasize headings. Message text keeps its original size.
- OpaqueContextMenus: false
  $name: Use opaque context menus
  $description: Use solid backgrounds for right-click, three-dot and toolbar menus, submenus, sidebar previews and model selection.
- TranslucentNotificationPopups: true
  $name: Use translucent notification popups
  $description: Blur the content behind brief notifications, tint their backgrounds and hide their borders. Turn off to restore the app’s appearance and dismissal animations.
- IMessageStyleDot: false
  $name: Use iMessage-style Dot chat
  $description: Place Dot’s avatar and name in a taller header, instead of having them float over the conversation.
- EnablePerformanceTweaks: true
  $name: Enable performance tweaks
  $description: Reduce layout work while the sidebar moves, remember diagram heights and rewrite a few ChatGPT style rules to improve scrolling.
- EnableSkydive: false
  $name: Enable translucency in Skydive (experimental)
  $description: Add glass to the floating bar, task bubbles and taskbar animation, with a blue flower and solid tooltips. Quit and reopen Skydive to refresh existing surfaces.
- SkydiveMinimizeBlur: true
  $name: Keep Skydive blurred when minimizing (experimental)
  $description: Apply acrylic behind the caption when Skydive creates a minimize animation. Restart Skydive to refresh existing surfaces.
  #! $showIf: {EnableSkydive: true}
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <algorithm>
#include <atomic>
#include <random>
#include <string>
#include <string_view>
#include <utility>
#include <roapi.h>
#include <winstring.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Composition.SystemBackdrops.h>

// The exported V8 entry points use the MS x64 ABI. Local handles are one
// pointer wide. MaybeLocal return values use the caller's result buffer.
using Handle = void*;
using RunScript = Handle* (*)(void*, Handle*, Handle);
using RunScriptWithOptions = Handle* (*)(void*, Handle*, Handle, Handle);
using GetIsolate = void* (*)();
using NewString = Handle* (*)(Handle*, void*, const char*, int, int);
using CompileScript = Handle* (*)(Handle*, Handle, Handle, void*);

using ValuePredicate = bool (*)(Handle);
using CallFunction = Handle* (*)(void*, Handle*, void*, Handle, Handle, int, Handle*);
ValuePredicate g_isTrue = nullptr;
ValuePredicate g_terminating = nullptr;
CallFunction g_call = nullptr;
RunScript g_run = nullptr;
RunScriptWithOptions g_runWithOptions = nullptr;
GetIsolate g_getIsolate = nullptr;
NewString g_newString = nullptr;
CompileScript g_compileScript = nullptr;
std::atomic<bool> g_stopping = false;

// Keep the renderer readable in this single-file mod. It has no native callback
// pointers.
constexpr char kApplyStyle[] = R"JS(
// Only install in the main document of a ChatGPT desktop window.
if (
  typeof window === 'undefined' ||
  typeof document === 'undefined' ||
  typeof window.MutationObserver !== 'function' ||
  window.top !== window ||
  location.origin !== 'app://-' ||
  location.pathname !== '/index.html' ||
  typeof CSSStyleSheet !== 'function'
)
  return;
if (document.documentElement?.getAttribute('data-aero-window-settings') === windowSignature)
  return;
function installPerformance() {
  const root = document.documentElement;
  const diagram = '[data-code-block-preview-pane="mermaid"]';
  const waiting = '[role="status"].aspect-video.min-h-60';
  const ready = '[data-mermaid-render-status="ready"]';
  const reserved = 'data-wh-reserved-height';
  const sheet = new CSSStyleSheet();
  let disposed = false;
  let listening = false;
  let stopDiagrams, restoreRules;
  const supportsReservation = CSS.supports('height', 'attr(data-wh-reserved-height px,0px)');
  const rules = [`
    /* The shell animates these inherited widths every frame. Only the shell
       needs them. Let the transcript reflow with its viewport without
       invalidating the style of every message as the sidebar moves. */
    ${transcriptInView} {
      --app-shell-animated-left-panel-width: initial;
      --app-shell-left-panel-width: initial;
    }`];
  // Do not toggle an attribute or class on the transcript while it scrolls.
  // It invalidates every message, which gets slower as the app loads more CSS.
  if (supportsReservation)
    rules.push(`
      ${diagram}[${reserved}]:has(${waiting}):not(:has([data-mermaid-streaming],[data-mermaid-render-status])) {
        height: attr(${reserved} px) !important;
      }`);
  sheet.replaceSync(rules.join('\n'));

  function rememberDiagrams() {
    // A bounded, document-local cache of dimensions. Passive size observations
    // avoid forcing layout on every streamed fragment. Skip ambiguous messages.
    const cache = new Map(),
      watched = new Set(),
      rearm = new Set();
    let frame = 0;
    // Change the placeholder before paint, but don't notify the same observer
    // about its own layout change in this rendering cycle.
    function reserve(pane, height) {
      size.unobserve(pane);
      if (height) pane.setAttribute(reserved, height);
      else pane.removeAttribute(reserved);
      rearm.add(pane);
      if (!frame)
        frame = requestAnimationFrame(() => {
          frame = 0;
          for (const p of rearm) if (watched.has(p)) watch(p);
          rearm.clear();
        });
    }
    const size = new ResizeObserver((entries) => {
      for (const entry of entries) {
        const pane = entry.target;
        if (!watched.has(pane) || !pane.isConnected) continue;
        const message = pane.closest('[data-message-id]');
        const id = message?.getAttribute('data-message-id');
        const box = entry.borderBoxSize?.[0];
        const w = box?.inlineSize,
          h = box?.blockSize;
        let use = null;
        if (
          id &&
          w > 0 &&
          h > 0 &&
          pane.closest('.thread-scroll-container') &&
          !pane.closest('[contenteditable="true"],[data-is-streaming="true"]') &&
          !pane.querySelector('[data-mermaid-streaming],[data-mermaid-render-status="error"]') &&
          message.querySelectorAll(diagram).length === 1
        ) {
          const key = JSON.stringify([
            id,
            message.getAttribute('data-message-revision'),
            w,
            window.devicePixelRatio,
            pane.currentCSSZoom || 1,
          ]);
          if (pane.querySelector(ready) && !pane.querySelector(waiting)) {
            cache.delete(key);
            if (h < 16384) cache.set(key, h);
            if (cache.size > 64) cache.delete(cache.keys().next().value);
          } else if (pane.querySelector(waiting)) use = cache.get(key);
        }
        if (
          use &&
          pane.getAttribute(reserved) !== String(use) &&
          (Math.abs(use - h) > 0.5 || pane.hasAttribute(reserved))
        )
          reserve(pane, use);
        else if (!use && pane.hasAttribute(reserved)) reserve(pane, null);
      }
    });
    function watch(pane) {
      if (!pane.isConnected) return;
      if (watched.has(pane)) size.unobserve(pane);
      watched.add(pane);
      size.observe(pane, { box: 'border-box' });
    }
    const changes = new MutationObserver((records) => {
      const pending = new Set();
      let detached = false;
      for (const record of records) {
        const target = record.target;
        if (record.removedNodes.length && watched.size) detached = true;
        if (record.type === 'attributes' && record.attributeName !== 'data-mermaid-render-status')
          for (const pane of target.querySelectorAll(diagram)) pending.add(pane);
        // New status and skeleton elements can replace each other at the same size.
        for (const node of record.addedNodes) {
          if (!(node instanceof HTMLElement)) continue;
          if (node.matches(diagram)) pending.add(node);
          else if (node.childElementCount)
            for (const pane of node.querySelectorAll(diagram)) pending.add(pane);
        }
        if (watched.size && target instanceof HTMLElement) {
          const pane = target.closest(diagram);
          if (pane) pending.add(pane);
        }
      }
      let removed = false;
      if (detached)
        for (const pane of watched)
          if (!pane.isConnected) {
            size.unobserve(pane);
            watched.delete(pane);
            rearm.delete(pane);
            removed = true;
            pane.removeAttribute(reserved);
          }
      // A second diagram can arrive or disappear without resizing the first.
      if (removed) for (const p of watched) pending.add(p);
      else
        for (const p of pending)
          if (!watched.has(p)) {
            const msg = p.closest('[data-message-id]');
            if (msg) for (const sibling of msg.querySelectorAll(diagram)) pending.add(sibling);
          }
      for (const pane of pending) watch(pane);
    });
    changes.observe(document.body, {
      childList: true,
      subtree: true,
      attributes: true,
      attributeFilter: ['data-message-id', 'data-message-revision', 'data-mermaid-render-status'],
    });
    for (const pane of document.querySelectorAll(diagram)) watch(pane);
    return () => {
      changes.disconnect();
      cancelAnimationFrame(frame);
      rearm.clear();
      size.disconnect();
      for (const pane of watched) pane.removeAttribute(reserved);
      watched.clear();
      cache.clear();
    };
  }

  // Chromium can keep the root or body marked as affected by :has() until the
  // page reloads. From then on, one loaded app rule such as
  //   body:has(> .print) > :not(.print)
  // makes small changes restyle the whole page, because its last part names no
  // class or tag. Ask each child about its siblings instead. This matches the
  // same elements with the same specificity.
  function narrowRules() {
    const shape =
      /^((?:[^,()]|\([^()]*\))*[^\s>+~,]):has\(> (\.[\w-]+)\) > ((?::[\w-]+(?:\((?:[^()]|\([^()]*\))*\))?)+)$/;
    const changed = new Map();
    const seen = new WeakSet();
    const stop = new AbortController();
    function walk(list) {
      for (const rule of list) {
        const before = rule.selectorText;
        const match = before?.includes(':has(> ') && shape.exec(before);
        if (match) {
          const [, parent, child, last] = match;
          rule.selectorText = `${parent} > ${last}:is(:has(~ ${child}), ${child} ~ *, ${child})`;
          if (rule.selectorText !== before) changed.set(rule, [before, rule.selectorText]);
        }
        if (rule.cssRules?.length) walk(rule.cssRules);
      }
    }
    function read(sheet) {
      if (!sheet || seen.has(sheet)) return;
      try {
        walk(sheet.cssRules);
        seen.add(sheet);
      } catch {
        // The sheet is still loading or cannot be read.
      }
    }
    // The app adds style sheets as features are first used.
    document.addEventListener('load', ({ target }) => {
      if (target instanceof HTMLLinkElement) read(target.sheet);
    }, { capture: true, signal: stop.signal });
    const added = new MutationObserver((records) => {
      for (const record of records)
        for (const node of record.addedNodes) if (node instanceof HTMLStyleElement) read(node.sheet);
    });
    added.observe(document.head, { childList: true });
    for (const sheet of document.styleSheets) read(sheet);
    return () => {
      stop.abort();
      added.disconnect();
      for (const [rule, [before, after]] of changed)
        if (rule.selectorText === after) rule.selectorText = before;
      changed.clear();
    };
  }

  function pagehide(e) {
    if (!e.persisted) dispose();
  }
  const events = new AbortController();
  const startup = new MutationObserver(start);
  function dispose() {
    if (disposed) return;
    disposed = true;
    startup.disconnect();
    events.abort();
    stopDiagrams?.();
    restoreRules?.();
    if (listening) document.adoptedStyleSheets = document.adoptedStyleSheets.filter((s) => s !== sheet);
  }
  function start() {
    if (
      disposed ||
      listening ||
      !document.body ||
      root.dataset.codexOs !== 'win32' ||
      root.dataset.codexWindowType !== 'electron'
    )
      return;
    listening = true;
    startup.disconnect();
    try {
      document.adoptedStyleSheets = [...document.adoptedStyleSheets, sheet];
      restoreRules = narrowRules();
      if (supportsReservation && typeof ResizeObserver === 'function')
        stopDiagrams = rememberDiagrams();
    } catch (error) {
      dispose();
      console.error('Translucent ChatGPT performance tweaks could not start', error);
    }
  }
  window.addEventListener('pagehide', pagehide, { signal: events.signal });
  startup.observe(root, {
    childList: true,
    attributes: true,
    attributeFilter: ['data-codex-os', 'data-codex-window-type'],
  });
  start();
  return dispose;
}

// The renderer can run this entry in more than one V8 context.
// One document owns the styles, observers and temporary layout changes.
function installAero(settings) {
  const root = document.documentElement;
  if (!root) {
    // Preload scripts can run before the parser creates <html>. Replace
    // any earlier pending observer even when the scripts use different worlds.
    const release = 'windhawk-untinted-aero-release';
    document.dispatchEvent(new Event(release));
    function cancel() {
      pending.disconnect();
      document.removeEventListener(release, cancel);
      window.removeEventListener('pagehide', cancel);
    }
    const pending = new window.MutationObserver(() => {
      if (!document.documentElement) return;
      cancel();
      try {
        installAero(settings);
      } catch (error) {
        console.error('Translucent ChatGPT could not initialize', error);
      }
    });
    document.addEventListener(release, cancel);
    window.addEventListener('pagehide', cancel);
    try {
      pending.observe(document, { childList: true });
    } catch (error) {
      cancel();
      throw error;
    }
    return;
  }
  const owner = 'data-aero-window-settings';
  const marker = 'data-windhawk-untinted-aero';
  const replace = 'windhawk-untinted-aero-release';
  if (root.getAttribute(owner) === windowSignature) return;
  if (root.hasAttribute(owner)) document.dispatchEvent(new Event(replace));
  // An older installer may still own the document after the release event.
  if (root.hasAttribute(owner) || root.hasAttribute(marker)) return;
  let stopPerformance;
  const active = [],
    styles = [],
    adopted = [];
  let installed = false,
    disposed = false;
  function clear() {
    while (active.length) {
      try {
        active.pop().stop();
      } catch (error) {
        console.error('Aero cleanup failed', error);
      }
    }
    for (const style of styles) style.remove();
    styles.length = 0;
    if (adopted.length) {
      document.adoptedStyleSheets = document.adoptedStyleSheets.filter(
        (sheet) => !adopted.includes(sheet),
      );
      adopted.length = 0;
    }
    root.removeAttribute(marker);
    installed = false;
  }
  function dispose() {
    if (disposed) return;
    disposed = true;
    lifecycle.disconnect();
    window.removeEventListener('pagehide', onHide);
    document.removeEventListener(replace, dispose);
    stopPerformance?.();
    clear();
    if (root.getAttribute(owner) === windowSignature) root.removeAttribute(owner);
  }
  function onHide(event) {
    if (!event.persisted) dispose();
  }
  function refresh() {
    if (disposed) return;
    const win = root.dataset.codexOs === 'win32' && root.dataset.codexWindowType === 'electron';
    if (!win || root.classList.contains('electron-opaque')) {
      if (installed) clear();
      return;
    }
    if (installed || !document.head || !document.body) return;
    installed = true;
    try {
      // Keep the source sections separate for review. Mount fixed styles as
      // one sheet in source order. View-specific sheets toggle independently.
      const options = {
        surfaces: new Map(),
        disableTooltips: settings[3] === true,
        openAISans: settings[4] === true,
        autoHide: settings[5] !== false,
        largerBars: settings[6] !== false,
        largerText: settings[7] !== false,
        opaqueMenus: settings[8] === true,
        dotHeader: settings[9] !== false,
        translucentToasts: settings[11] !== false,
      };
      const { disableTooltips: hideTips, autoHide, largerBars, largerText, opaqueMenus } = options;
      // Chromium invalidates unrelated descendants on sidebar changes for
      // some :has() rules, even if their views are absent. Keep those sheets
      // inactive until their owning surfaces mount.
      const conditional = new Map([
        ['aero-settings-pages', '[data-settings-panel]'],
        ['aero-dot-controls', '[data-orbit-profile-trigger],[data-control-group][aria-label="Dot controls"]'],
        ['aero-active-preview-backing', '.pdfPreviewPage,section.bg-background-artifact-preview,section.bg-surface .max-w-sm h2[aria-label]'],
        ['aero-guide-callout-glass', coachmark],
      ]);
      const sections = new Map();
      const rules = [];
      let viewer, startup;
      for (const [name, text] of styleSections()) {
        if (name === 'aero-startup-handoff') {
          startup = text;
          continue;
        }
        if (name === 'aero-tool-tips-disabled' && !hideTips) continue;
        if (name === 'aero-scrollbars' && !autoHide && !largerBars) continue;
        if (name === 'aero-opaque-menus' && !opaqueMenus) continue;
        if (name === 'aero-notification-popups' && !options.translucentToasts) continue;
        if (!largerText && (name.endsWith('-heading-font') || name === 'aero-interface-size'))
          continue;
        const group = ['aero-settings-headers-mini-writing', 'aero-plan-limits-glass',
          'aero-settings-usage-resets-toggles', 'aero-full-reset-clear'].includes(name)
          ? 'aero-settings-pages' : name;
        if (conditional.has(group)) {
          sections.set(group, (sections.get(group) ?? '') + text);
          continue;
        }
        if (name.startsWith('adopted-')) {
          const sheet = new CSSStyleSheet();
          sheet.replaceSync(text);
          adopted.push(sheet);
        } else if (name === 'aero-image-lightbox') {
          viewer = text;
        } else rules.push(text);
      }
      for (const [name, text] of [['base', rules.join('\n')], ...sections, ['aero-image-lightbox', viewer]]) {
        const style = document.createElement('style');
        style.setAttribute('data-codex-aero-section', name);
        if (name === 'aero-image-lightbox' || conditional.has(name)) style.media = 'not all';
        if (conditional.has(name)) options.surfaces.set(style, conditional.get(name));
        style.textContent = text;
        document.head.append(style);
        styles.push(style);
      }
      document.adoptedStyleSheets = [...document.adoptedStyleSheets, ...adopted];
      root.setAttribute(marker, '');
      startControllers(root, active, settings, options, startup);
    } catch (error) {
      dispose();
      console.error('Aero could not initialize', error);
    }
  }
  const lifecycle = new window.MutationObserver(refresh);
  try {
    lifecycle.observe(root, {
      childList: true,
      attributes: true,
      attributeFilter: ['data-codex-os', 'data-codex-window-type', 'class'],
    });
    window.addEventListener('pagehide', onHide);
    document.addEventListener(replace, dispose);
    root.setAttribute(owner, windowSignature);
    // Performance is independent of the app's translucent sidebar preference.
    if (settings[10] === true) {
      try {
        stopPerformance = installPerformance();
      } catch (error) {
        console.error("Translucent ChatGPT performance tweaks could not initialize", error);
      }
    }
    refresh();
  } catch (error) {
    dispose();
    throw error;
  }
}

const miniAdd =
  '[data-pip-obstacle="quick-chat"] [data-composer-navigation-target="add-context"]' +
  '[data-state="open"]';
const fileTrigger = 'button[class*="controlSurface-"], header[data-testid="viewer-header"] button';
const query = (doc, selector) => [...doc.querySelectorAll(selector)];
// Only the mod's UI observers use this class. Message text changes cannot add
// controls. Layout changes still reach ResizeObserver, and mixed batches pass.
const jumpControl =
  'button[class~="group/scroll-to-bottom"],button[aria-label="Scroll to bottom"]';
// Both Chat and Work expose this navigation target. Retain the older layout
// as a fallback, scoped to the same scroll container and child boundaries.
const transcriptContent =
  ':is([data-thread-user-message-navigation-content],[class*="transcriptContent-"])';
const transcriptLayer = ':has(> ' + transcriptContent + ')';
const transcriptInView = '.thread-scroll-container ' + transcriptContent;
// The shell keeps several pages in one frame and can retain older chats
// inside a single pane. Pair each surface with the visible page's paint.
const inactivePage = '[data-app-shell-active-page="false"],[hidden]';
function visibleSurface(root, selector, requireHeight = true) {
  // A sidebar toggle needs the panel before the next layout. Stop at
  // the first match unless that surface belongs to a cached page.
  const first = root.querySelector(selector);
  if (!first || (!first.closest(inactivePage) && (!requireHeight || first.clientHeight))) return first;
  for (const el of root.querySelectorAll(selector))
    if (el !== first && !el.closest(inactivePage) && (!requireHeight || el.clientHeight)) return el;
  return null;
}
function localPaintOnly(record) {
  // The mod owns these detached paint definitions. Reconfiguring one
  // must not make every document observer re-scan the entire interface.
  if (
    record.target.namespaceURI === 'http://www.w3.org/2000/svg' &&
    record.target.closest?.('svg[data-aero-filter-defs]')
  )
    return true;
  if (record.type === 'attributes') {
    return (
      (record.attributeName === 'aria-hidden' || record.attributeName === 'class') &&
      record.target.matches?.(jumpControl)
    );
  }
  const el = record.type === 'characterData' ? record.target.parentElement : record.target;
  // The live activity row swaps decorative icons and outgoing labels while
  // a turn runs. Its button and any embedded controls remain observable.
  if (record.type === 'childList') {
    if (el.matches?.('[data-activity-text-slot]') && labelTextOnly(record)) return true;
    if (el.matches?.('[data-activity-icon-slot]')) {
      const unsafe = ':not(span,svg,g,path,circle,rect,line,polyline,polygon,ellipse,use),' +
        '[role],[tabindex],[contenteditable],[popover],[data-menu-overlay-surface]';
      return [...record.addedNodes, ...record.removedNodes].every(node =>
        node.nodeType === Node.ELEMENT_NODE && !node.matches(unsafe) && !node.querySelector(unsafe));
    }
  }
  if (
    !el?.closest?.(transcriptInView) ||
    el.closest('button,[role="menu"],[role="dialog"],[contenteditable],aside,[role="alert"]')
  )
    return false;
  if (record.type === 'characterData') return true;
  // A reply can replace a text node with a plain inline formatting element.
  // Keep attributes, nested elements and UI outside message Markdown observable.
  const plain = (node) =>
    node.nodeType === Node.TEXT_NODE ||
    (node.nodeType === Node.ELEMENT_NODE &&
      node.attributes.length === 0 && !node.childElementCount &&
      node.matches('span,em,strong,b,i,s,del,mark,br') &&
      el.closest('[data-live-response-surface],:is([data-message-id],[data-turn-transcript],' +
        '[data-turn-key]) :is(.markdown,[data-markdown-content],[data-markdown-text-style])'));
  return Array.from(record.addedNodes).every(plain) && Array.from(record.removedNodes).every(plain);
}
// Rewrapping the chat and the sidebar swaps text spans in these labels.
// They cannot introduce a blur surface or scroll host. Keep font and other
// observers active, and handle nested content and interactive nodes normally.
function labelTextOnly(record) {
  return record.type === 'childList' &&
    record.target.matches?.('[data-activity-text-slot],[data-marquee-text]') &&
    [...record.addedNodes, ...record.removedNodes].every(node =>
      node.nodeType === Node.TEXT_NODE ||
      (node.localName === 'span' && !node.childElementCount &&
        !node.matches('[role],[tabindex],[contenteditable],[data-menu-overlay-surface]')));
}
function toolbarOnly(record) {
  const target = record.target;
  if (
    target.nodeType === 1 &&
    (target.id?.startsWith('application-menu-trigger-') ||
      target.closest('.bg-codex-application-menu'))
  )
    return true;
  if (record.type !== 'childList' || target !== document.body) return false;
  const nodes = [...record.addedNodes, ...record.removedNodes];
  return (
    nodes.length > 0 &&
    nodes.every(
      (n) =>
        n.nodeType === 1 &&
        (n.matches('.bg-codex-application-menu') ||
          (n.hasAttribute('data-radix-popper-content-wrapper') &&
            n.querySelector('.bg-codex-application-menu'))),
    )
  );
}
class SurfaceObserver extends window.MutationObserver {
  constructor(callback, watchToolbar = false) {
    super((records, observer) => {
      if (records.every(localPaintOnly)) return;
      if (!watchToolbar && records.every(toolbarOnly)) return;
      callback(records, observer);
    });
  }
}

function hasQueuedAncestor(element, roots) {
  for (let parent = element.parentElement; parent; parent = parent.parentElement)
    if (roots.has(parent)) return true;
  return false;
}

// A recycled turn can arrive inside a scroll handler, before Chromium lays
// it out. The initial resize notification runs after layout, before paint.
function afterRowLayout(callback) {
  const observer = new ResizeObserver(() => {
    observer.disconnect();
    callback();
  });
  return observer;
}

function installMarkers(doc) {
  const root = doc.documentElement;
  const byId = (id) => (id ? doc.getElementById(id) : null);
  let observer;
  // Keep only the current scope. Detached menus must not accumulate in a history set.
  let scopedElements = new Map();
  const names = new Set();
  function refresh() {
    const mark = (element, name, state) => {
      names.add(name);
      element.toggleAttribute(name, Boolean(state));
    };
    const nextScopes = new Map();
    const scope = (name, element) => {
      if (!element) return;
      if (!nextScopes.has(name)) nextScopes.set(name, new Set());
      nextScopes.get(name).add(element);
    };
    // A settings panel can mount after its header. Ignore inactive workspaces
    // and settings dialogs nested in an unrelated page.
    const settingsShells = [];
    for (const header of query(doc, 'main > header')) {
      const shell = header.parentElement;
      const inactive = '[hidden],[data-app-shell-active-page="false"],[role="dialog"]';
      if (header.closest(inactive)) continue;
      const panel = query(shell, '[data-settings-panel],[data-settings-nav-scroll-container]')
        .some((node) => node.closest('main') === shell && !node.closest(inactive));
      if (!panel && !(doc.title === 'Settings' && header.querySelector('[aria-label="Back to ChatGPT"]'))) continue;
      settingsShells.push(shell);
      scope('data-aero-settings-shell', shell);
    }
    mark(root, 'data-aero-settings-view', settingsShells.length);

    const miniTrigger = doc.querySelector(miniAdd);
    const settingsIds = new Set(
      [
        ...query(doc, '[data-settings-panel] [aria-controls]'),
        ...settingsShells.flatMap((shell) => query(shell, '[aria-controls]')),
      ]
        .map((element) => element.getAttribute('aria-controls'))
        .filter(Boolean),
    );
    for (const menu of query(doc, '[role="menu"], [data-aero-mini-add-menu]')) {
      const label = menu.getAttribute('aria-labelledby');
      const trigger = byId(label);
      if (label || menu.hasAttribute('data-aero-mini-add-menu')) {
        mark(menu, 'data-aero-mini-add-menu', miniTrigger?.id && label === miniTrigger.id);
      }
      if (menu.matches('[role="menu"]')) {
        mark(menu, 'data-aero-file-control-menu', trigger?.matches(fileTrigger));
        mark(
          menu,
          'data-aero-settings-popup',
          trigger?.closest('[data-settings-panel]') ||
            settingsShells.some((shell) => shell.contains(trigger)) ||
            settingsIds.has(menu.id),
        );
      }
    }

    // The live feed can replace its loading view and add an unread
    // count to the translated trigger. Older windows only expose titles.
    const notificationIds = new Set(
      query(doc, 'button[aria-label="Notifications"][aria-controls]')
        .map((element) => element.getAttribute('aria-controls')).filter(Boolean),
    );
    for (const dialog of query(doc, '[role="dialog"][aria-labelledby], ' +
      '[data-slot="popover-content"],[data-aero-space-notifications]')) {
      const feed = dialog.matches('[data-slot="popover-content"]') &&
        dialog.querySelector('[data-activity-inline-preview]');
      const legacy = notificationIds.has(dialog.id) &&
        byId(dialog.getAttribute('aria-labelledby'))?.textContent.trim() === 'Notifications';
      mark(dialog, 'data-aero-space-notifications', feed || legacy);
    }
    for (const [name, elements] of scopedElements) {
      for (const element of elements) {
        if (!nextScopes.get(name)?.has(element)) mark(element, name, false);
      }
    }
    for (const [name, elements] of nextScopes) {
      for (const element of elements) mark(element, name, true);
    }
    scopedElements = nextScopes;
    for (const banner of query(doc, 'aside[class*="banner-"]')) {
      const title = banner.querySelector('h3')?.textContent.trim() ?? '';
      mark(
        banner,
        'data-aero-floating-work-limit',
        /reached your 5[ -]hour work usage limit/i.test(title),
      );
    }
  }

  function stop() {
    observer?.disconnect();
    for (const name of names) {
      root.removeAttribute(name);
      for (const element of doc.querySelectorAll('[' + name + ']')) element.removeAttribute(name);
    }
    scopedElements.clear();
  }
  try {
    refresh();
    observer = new SurfaceObserver(refresh);
    observer.observe(doc.body, {
      subtree: true,
      childList: true,
      characterData: true,
      attributes: true,
      attributeFilter: [
        'aria-controls', 'aria-labelledby', 'data-state', 'id', 'hidden', 'data-activity-inline-preview',
        'data-app-shell-active-page', 'data-settings-panel', 'data-settings-nav-scroll-container',
      ],
    });
    const title = doc.querySelector('title');
    if (title) observer.observe(title, { childList: true, characterData: true, subtree: true });
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

// Own the SVG overlap filters and transcript masks for one renderer.
function installOverlapBlur(onPopupMove, opaqueMenus = false, performanceTweaks = false,
                            translucentToasts = true) {
  const solidMenu = opaqueMenus && opaqueMenuSelector();
  const jumpSelector = jumpControl;
  const emptyMenu =
    '#application-menu-content.bg-codex-application-menu:not(:has([role^="menuitem"]))';
  const tracked = new Set();
  const masks = new Map();
  const scrollMasks = new Map(),
    viewLayers = new Map();
  // Keep the original scroll host and editor. In nested layouts the transcript
  // wrapper is the viewport. Its children follow the browser's scroll timeline.
  const pinned = new Map(),
    fixedHosts = new Set(),
    frosted = new Set();
  const glassStyle = document.createElement('style');
  glassStyle.textContent = viewportStyles();
  document.head.append(glassStyle);
  const canPin =
    typeof ScrollTimeline === 'function' && CSS.supports('height', 'attr(data-aero-range px,0px)');
  const pixelRange = 'rangeEnd' in Animation.prototype && CSS.supports('animation-range-end', '1px');
  function unpin(scroll) {
    const state = pinned.get(scroll);
    if (!state) return;
    endExpansion(state);
    const top = scroll.scrollTop;
    pinned.delete(scroll);
    state.extent.remove();
    for (const anim of state.effects.values()) anim.cancel();
    state.layer.removeAttribute('data-aero-glass-layer');
    scroll.removeAttribute('data-aero-range');
    if (scroll.isConnected && state.layer.isConnected) scroll.scrollTop = top;
  }
  // The requested sidebar state changes first. The page state follows when
  // the animated panel reaches its destination.
  function expanding(scroll) {
    return scroll.closest('[data-app-shell-frame][data-app-shell-sidebar-open="true"]' +
      '[data-app-shell-page-sidebar="false"]');
  }
  // Sticky glass prevents native scroll anchoring. Sample one visible
  // message at rest, relative to its content so timeline motion cancels.
  function messageOffset(content, message, scroll) {
    return (message.getBoundingClientRect().top - content.getBoundingClientRect().top) /
      (scroll.currentCSSZoom || 1);
  }
  function rememberReadingPosition({ target: scroll }) {
    const state = pinned.get(scroll);
    if (!state) return;
    state.anchor = null;
    const top = scroll.scrollTop;
    if (state.motion || top <= 0 || Math.round(top) >= state.limit) return;
    const box = scroll.getBoundingClientRect();
    const message = document.elementFromPoint(box.left + box.width / 2, box.top + box.height / 3)
      ?.closest('[data-message-id],[data-turn-key],[data-turn-transcript]');
    const content = message?.closest(transcriptContent);
    if (content?.parentElement !== state.layer) return;
    state.anchor = {
      message, content, top, width: scroll.clientWidth,
      offset: messageOffset(content, message, scroll),
    };
  }
  function resizePin(scroll, state) {
    const { layer, timeline, effects } = state;
    if (!scroll.clientHeight || !layer.isConnected) return;
    const children = Array.from(layer.children),
      box = getComputedStyle(layer);
    // Measure untransformed flow boxes, including the app's footer clearance.
    // Transformed scrollHeight would cause the range to shrink as we scroll.
    const gap = parseFloat(box.rowGap) || 0;
    let height = (parseFloat(box.paddingTop) || 0) + (parseFloat(box.paddingBottom) || 0),
      count = 0;
    const flow = new Set();
    for (const child of children) {
      const style = getComputedStyle(child);
      if (style.display === 'none' || /^(absolute|fixed)$/.test(style.position)) continue;
      if (count++) height += gap;
      height +=
        child.offsetHeight +
        (parseFloat(style.marginTop) || 0) +
        (parseFloat(style.marginBottom) || 0);
      flow.add(child);
    }
    for (const [child, anim] of effects)
      if (!flow.has(child)) {
        anim.cancel();
        effects.delete(child);
      }
    const span = Math.max(0, Math.round(height - layer.clientHeight));
    const oldTop = scroll.scrollTop;
    // On expansion the app can subtract the height gained by wrapping text
    // before the pinned scroll range has grown. Recognize that exact offset
    // only if the previous layout was at the end and the viewport narrowed.
    const compensated = state.atEnd && span > state.span && expanding(scroll) &&
      Math.abs(state.limit - oldTop - (span - state.span)) <= 1;
    // scrollTop may be fractional at zoom. A full pixel up is already
    // reading history, so a growing reply must not pull it back down.
    const atEnd = state.limit > 0 && (Math.round(oldTop) >= state.limit || compensated);
    const anchor = state.anchor;
    let shift = 0;
    if (anchor) {
      // Respect user input, app scroll corrections and sidebar reflow.
      if (atEnd || state.motion || oldTop !== anchor.top || scroll.clientWidth !== anchor.width ||
          anchor.content.parentElement !== layer || !anchor.content.contains(anchor.message)) {
        state.anchor = null;
      } else if (span !== state.span) {
        shift = messageOffset(anchor.content, anchor.message, scroll) - anchor.offset;
        if (shift) state.anchor = null;
      }
    }
    if (scroll.getAttribute('data-aero-range') !== String(span))
      scroll.setAttribute('data-aero-range', span);
    const fullHeight = String(layer.clientHeight + span);
    if (state.extent.getAttribute('data-aero-flow-height') !== fullHeight)
      state.extent.setAttribute('data-aero-flow-height', fullHeight);
    if (scroll.firstElementChild !== state.extent) scroll.prepend(state.extent);
    const limit = Math.max(0, scroll.scrollHeight - scroll.clientHeight);
    const previous = state.limit;
    state.limit = limit;
    state.span = span;
    state.atEnd = limit > 0 && (atEnd || Math.round(oldTop) >= limit);
    if (state.motion) {
      if (atEnd && limit !== previous) scroll.scrollTop = limit;
      positionExpansion(scroll, state);
      return;
    }
    // Match each pixel of scroll with one pixel of translation. An absolute
    // timeline range can extend past the current end, so wrapping text need
    // not rebuild every animation on every frame of a sidebar resize.
    const range = pixelRange
      ? (state.range >= limit ? state.range : Math.max(layer.clientHeight, limit * 2))
      : limit;
    const changed = state.range !== range;
    state.range = range;
    let frames;
    for (const child of flow) {
      const anim = effects.get(child);
      if (!limit) {
        if (anim) {
          anim.cancel();
          effects.delete(child);
        }
        continue;
      }
      const starting = !anim || anim.playState === 'idle';
      if (!starting && !changed) continue;
      frames ??= [
        { transform: 'translate3d(0,0px,0)' },
        { transform: 'translate3d(0,' + -range + 'px,0)' },
      ];
      if (starting) {
        // Blink rejects additive transform keyframes on the compositor. On a
        // plain transcript, let the scroll timeline own transform. The app's
        // independent translate still applies. Keep additive behavior for a
        // child with its own transform or a running transform animation.
        const occupied =
          getComputedStyle(child).transform !== 'none' ||
          child
            .getAnimations()
            .some(
              (other) =>
                other !== anim &&
                other.effect?.getKeyframes?.().some((frame) => 'transform' in frame),
            );
        effects.set(
          child,
          child.animate(frames, {
            timeline,
            rangeEnd: pixelRange ? range + 'px' : 'normal',
            composite: occupied ? 'add' : 'replace',
            fill: 'both',
          }),
        );
      } else {
        if (pixelRange) anim.rangeEnd = range + 'px';
        anim.effect.setKeyframes(frames);
      }
    }
    if (atEnd && limit !== previous) scroll.scrollTop = limit;
    else if (shift) scroll.scrollTop = oldTop + shift;
  }
  function pin(scroll, layer, visible) {
    if (!canPin || !layer || !scroll.clientHeight || !layer.children.length) return false;
    if (pinned.has(scroll) && pinned.get(scroll).layer !== layer) unpin(scroll);
    const original = scroll.scrollTop;
    try {
      let state = pinned.get(scroll);
      const starting = !state;
      if (!state) {
        // Do not move any React-managed children or override DOM measurement APIs.
        const extent = document.createElement('div');
        extent.setAttribute('aria-hidden', 'true');
        state = {
          layer,
          extent,
          timeline: new ScrollTimeline({ source: scroll, axis: 'block' }),
          effects: new Map(),
          limit: null,
        };
        pinned.set(scroll, state);
        layer.setAttribute('data-aero-glass-layer', '');
      }
      visible.add(layer);
      for (const child of layer.children) visible.add(child);
      resizePin(scroll, state);
      if (starting) scroll.scrollTop = original;
      return true;
    } catch {
      unpin(scroll);
      scroll.scrollTop = original;
      return false;
    }
  }
  function syncGlass(active, old, attribute) {
    for (const el of old)
      if (!active.has(el)) {
        el.removeAttribute(attribute);
        old.delete(el);
      }
    for (const el of active)
      if (!old.has(el)) {
        el.setAttribute(attribute, '');
        old.add(el);
      }
  }
  const surfaceSelector = '[data-composer-surface-variant]';
  const dotComposer =
    '.messaging-root [data-role="composer"]:not(:has([data-composer-body],' +
    '[data-composer-surface-variant]))';
  const editorSelector =
    shieldedEditor +
    ',' +
    dotComposer +
    (',[data-composer-body],[data-composer-surface-variant]:not(:has([data-composer-body]' +
      ')),[data-codex-composer-root]:not(:has([data-composer-body],' +
      '[data-composer-surface-variant])),') +
    quickSurface +
    (',' + pendingComposer + ':not(:has([data-composer-body])),' +
      panelComposer + ':not(:has([data-composer-body]))');
  function sameConversation(scroll, editor) {
    // The floating plate is behind its own transcript. Pair it with the
    // page underneath, even while the chat is expanded and scrolling.
    const floating = scroll.closest(floatingContent);
    if (floating && !floating.contains(editor)) return false;
    const a = scroll.closest('.messaging-root'),
      b = editor.closest('.messaging-root');
    if (!a && !b) return true;
    if (!a || !b) return false;
    const left = scroll.closest('main.thread-pane'),
      right = editor.closest('main.thread-pane');
    if (left && right) return left === right;
    if (a === b) return true;
    // Embedded Dot can put the message list inside another messaging-root.
    // Its footer stays with the outer workspace.
    return (
      (a.contains(b) || b.contains(a)) &&
      scroll.closest('.workspace') === editor.closest('.workspace') &&
      !!editor.closest('.conversation-footer,[data-role="composer"]')
    );
  }
  function surfaceFor(body) {
    if (body.matches(shieldedEditor)) return body;
    const home = body.closest('[data-codex-composer-root][data-composer-placement="home"]');
    if (home?.querySelector('[data-composer-utility-rail]')) return home;
    return body.closest(quickSurface) ?? body.closest(surfaceSelector) ?? body;
  }
  function addToolbarLabels(menu, box, visible, addRegion) {
    const parts =
      '.conversation-header-control,.text-conversation-title,[data-app-shell-page-header]';
    const candidates = document.querySelectorAll(parts);
    const covered = [];
    for (const el of candidates) {
      if (
        !el.clientHeight ||
        el.contains(menu) ||
        menu.contains(el) ||
        covered.some((parent) => parent.contains(el))
      )
        continue;
      if (
        el.closest(
          '[role="menu"],[role="menubar"],[role="dialog"],.thread-scroll-container,.messages-scroll',
        )
      )
        continue;
      if (!overlaps(el.getBoundingClientRect(), box)) continue;
      addRegion(el, menu);
      visible.add(el);
      covered.push(el);
    }
  }
  function overlaps(a, b) {
    return (
      a.width > 0 &&
      a.height > 0 &&
      b.width > 0 &&
      b.height > 0 &&
      a.right > b.left &&
      a.left < b.right &&
      a.bottom > b.top &&
      a.top < b.bottom
    );
  }
  function usable(el) {
    return (
      el.clientHeight &&
      el.clientWidth &&
      !el.closest('[hidden],[inert]') &&
      getComputedStyle(el).visibility !== 'hidden'
    );
  }
  function otherSurfaces(panel, include) {
    // Home suggestions, detached quick chat and file viewers can have an
    // independent scrollable surface behind the editor. Only inspect siblings
    // along its own branch, never the document or the editor's ancestors.
    const stop =
      panel.closest(
        '[data-app-shell-main-surface],[data-app-shell-frame],[role="dialog"],.messaging-root',
      ) ?? document.body;
    const box = panel.getBoundingClientRect();
    if (panel === stop) return;
    for (
      let branch = panel;
      branch !== stop && branch.parentElement;
      branch = branch.parentElement
    ) {
      for (const candidate of branch.parentElement.children) {
        if (
          candidate === branch ||
          !candidate.clientHeight ||
          candidate.matches(
            'header,nav,aside,[data-aero-conversation-header],[data-app-shell-surface-backing],' +
              '.thread-scroll-container,.messages-scroll',
          )
        )
          continue;
        if (!overlaps(candidate.getBoundingClientRect(), box)) continue;
        if (
          candidate.querySelector('.thread-scroll-container,.messages-scroll,[data-composer-body]')
        )
          continue;
        const view =
          candidate.matches(
            '[data-page-preview-content],[data-document-preview-frame],iframe,webview,canvas,video,img',
          ) || /^(auto|scroll)$/.test(getComputedStyle(candidate).overflowY);
        if (view || candidate.matches('[data-home-suggestions],[data-testid*="suggestion"]')) {
          if (sameConversation(candidate, panel)) include(candidate, panel);
        } else {
          for (const v of candidate.querySelectorAll(
            '[data-page-preview-content],[data-document-preview-frame],[data-scroll-container],' +
              '.overflow-y-auto,.overflow-auto',
          )) {
            if (
              usable(v) &&
              sameConversation(v, panel) &&
              overlaps(v.getBoundingClientRect(), box)
            ) {
              include(v, panel);
              break;
            }
          }
        }
      }
    }
  }

  // Toolbar menus normally use the shared frame blur. Retain the clip-path
  // fallback for layouts where the frame cannot take a filter.
  const cutout = 'data-aero-toolbar-cutout';
  const clippedMenus = new Set(),
    cuts = new Map(),
    barTargets = new Set();
  let barFrame = 0,
    usingFallback = false;
  const canCut =
    typeof CSS !== 'undefined' && CSS.supports('clip-path', 'path(evenodd, "M0 0H2V2H0Z")');
  function releaseCut(el) {
    const prev = cuts.get(el);
    if (!prev) return;
    if (
      el.style.getPropertyValue('clip-path') === prev.applied &&
      el.style.getPropertyPriority('clip-path') === 'important'
    ) {
      if (prev.value) el.style.setProperty('clip-path', prev.value, prev.priority);
      else el.style.removeProperty('clip-path');
    }
    cuts.delete(el);
  }
  function retractMenus() {
    for (const el of cuts.keys()) releaseCut(el);
    for (const menu of clippedMenus) menu.removeAttribute(cutout);
    clippedMenus.clear();
  }
  function menuPath(host, rect, boxes) {
    const scale = host.currentCSSZoom || Number(getComputedStyle(host).zoom) || 1;
    const px = (n) => Math.round(n * 100) / 100;
    const w = px(rect.width / scale + 64),
      h = px(rect.height / scale + 64);
    let path = 'M-64 -64H' + w + 'V' + h + 'H-64Z';
    for (const { box: b, radius } of boxes) {
      if (!overlaps(rect, b)) continue;
      const x = px((b.left - rect.left) / scale),
        y = px((b.top - rect.top) / scale);
      const r = px((b.right - rect.left) / scale),
        d = px((b.bottom - rect.top) / scale);
      const a = px(Math.min(radius / scale, (r - x) / 2, (d - y) / 2));
      path +=
        'M' +
        px(x + a) +
        ' ' +
        y +
        'H' +
        px(r - a) +
        'Q' +
        r +
        ' ' +
        y +
        ' ' +
        r +
        ' ' +
        px(y + a) +
        'V' +
        px(d - a) +
        'Q' +
        r +
        ' ' +
        d +
        ' ' +
        px(r - a) +
        ' ' +
        d +
        'H' +
        px(x + a) +
        'Q' +
        x +
        ' ' +
        d +
        ' ' +
        x +
        ' ' +
        px(d - a) +
        'V' +
        px(y + a) +
        'Q' +
        x +
        ' ' +
        y +
        ' ' +
        px(x + a) +
        ' ' +
        y +
        'Z';
    }
    return 'path(evenodd, "' + path + '")';
  }
  // ChatGPT retargets the top-level Radix menu when the active label
  // changes. Its new contents and the popper's new transform can arrive
  // in different frames. After the first switch, put the wrapper at the
  // current button before measuring the matching aperture.
  const anchorMark = 'data-aero-menu-anchor';
  const anchorPos = '--aero-menu-anchor-position';
  let buttonId = '',
    aligned = null,
    following = false;
  function releaseAnchor() {
    if (!aligned) return;
    const el = aligned.el;
    el.removeAttribute(anchorMark);
    el.style.removeProperty(anchorPos);
    aligned = null;
  }
  function switchedMenu() {
    if (!buttonId) return false;
    const menu = document.getElementById('application-menu-content');
    const id = menu?.getAttribute('aria-labelledby');
    return !!id && id !== buttonId && id.startsWith('application-menu-trigger-');
  }
  function alignBar(list) {
    const menu = list.find((m) => m.id === 'application-menu-content');
    const id = menu?.getAttribute('aria-labelledby');
    if (!id?.startsWith('application-menu-trigger-')) {
      releaseAnchor();
      buttonId = '';
      following = false;
      return;
    }
    if (buttonId && id !== buttonId) following = true;
    buttonId = id;
    if (!following) return;
    const trigger = document.getElementById(id);
    const el = menu.closest('[data-radix-popper-content-wrapper]');
    if (!el || !trigger?.isConnected || !el.isConnected) {
      releaseAnchor();
      return;
    }
    const style = getComputedStyle(el);
    if (style.position !== 'fixed' || style.visibility === 'hidden') {
      releaseAnchor();
      return;
    }
    const box = menu.getBoundingClientRect(),
      label = trigger.getBoundingClientRect();
    if (!box.width || !box.height || !label.width || !label.height) {
      releaseAnchor();
      return;
    }
    const zoom = el.currentCSSZoom || Number(style.zoom) || 1;
    const dpr = window.devicePixelRatio || 1;
    const at = (v, size, limit, offset) => {
      const px = Math.max(6, Math.min(v, limit - size - 6));
      return (Math.round(px * dpr) / dpr / zoom - (parseFloat(offset) || 0)).toFixed(3) + 'px';
    };
    const left = style.direction === 'rtl' ? label.right - box.width : label.left;
    const xy =
      'translate(' +
      at(left, box.width, window.innerWidth, style.left) +
      ', ' +
      at(label.bottom, box.height, window.innerHeight, style.top) +
      ')';
    if (aligned?.el !== el) {
      releaseAnchor();
      aligned = { el, xy: null };
    }
    if (aligned.xy === xy) return;
    aligned.xy = xy;
    el.style.setProperty(anchorPos, xy);
    if (!el.hasAttribute(anchorMark)) el.setAttribute(anchorMark, '');
    barPositions.takeRecords?.();
  }
  function syncBarTargets(menus) {
    if (menus.length === barTargets.size && menus.every((m) => barTargets.has(m))) return;
    barPositions.disconnect();
    barSizes.disconnect();
    barTargets.clear();
    for (const menu of menus) {
      barTargets.add(menu);
      barSizes.observe(menu);
      const wrapper = menu.closest('[data-radix-popper-content-wrapper]');
      for (const el of [menu, wrapper])
        if (el)
          barPositions.observe(el, {
            attributes: true,
            attributeFilter: ['style', 'data-side', 'data-align', 'aria-labelledby'],
          });
    }
  }
  function paintBar() {
    const list = Array.from(document.getElementsByClassName('bg-codex-application-menu')).filter(
      (m) =>
        m.getAttribute('data-state') !== 'closed' &&
        !m.matches(emptyMenu) &&
        m.getAttribute('role') === 'menu',
    );
    syncBarTargets(list);
    alignBar(list);
    const fallback = () => {
      retractMenus();
      return false;
    };
    // Even solid menus need the shared anchor when moving between labels.
    if (solidMenu || modalOpen || !list.length) {
      if (frameBlur?.toolbar.length) syncFrameBlur([]);
      retractMenus();
      return true;
    }
    const panels = list.filter((m) => m.clientWidth && m.clientHeight &&
      getComputedStyle(m).visibility === 'visible');
    if (syncFrameBlur(panels) && panels.length) {
      for (const el of cuts.keys()) releaseCut(el);
      return markBarMenus(list);
    }
    if (!canCut) return fallback();
    const boxes = [];
    for (const menu of list) {
      const box = menu.getBoundingClientRect(),
        style = getComputedStyle(menu);
      if (!box.width || !box.height || style.visibility === 'hidden') continue;
      // An even-odd path must never reveal the intersection of two menus.
      if (boxes.some((other) => overlaps(other.box, box))) return fallback();
      boxes.push({
        box,
        radius:
          (parseFloat(style.borderTopLeftRadius) || 0) *
          (menu.currentCSSZoom || Number(style.zoom) || 1),
      });
    }
    if (!boxes.length) {
      retractMenus();
      return true;
    }
    const id = document
      .getElementById('application-menu-content')
      ?.getAttribute('aria-labelledby');
    const trigger = id && document.getElementById(id);
    const frame =
      trigger?.closest('[data-app-shell-frame]') ??
      document.querySelector('[data-app-shell-frame]');
    if (!frame) return fallback();
    const safe = (el) =>
      !list.some((menu) => el.contains(menu) || menu.contains(el)) &&
      (cuts.has(el) || getComputedStyle(el).clipPath === 'none');
    const plan = new Map();
    function add(el) {
      if (!el || plan.has(el) || [...plan.keys()].some((parent) => parent.contains(el))) return;
      const rect = el.getBoundingClientRect();
      if (!rect.width || !rect.height || !boxes.some((b) => overlaps(rect, b.box)) || !safe(el))
        return;
      plan.set(el, menuPath(el, rect, boxes));
    }
    add(frame);
    if (!plan.has(frame)) {
      for (const el of frame.querySelectorAll(
        '[data-app-shell-workspace-row],.app-shell-left-panel,' +
          '[data-app-shell-surface-backing],[data-app-shell-main-surface]',
      ))
        add(el);
      if (!plan.size) return fallback();
    }
    // A separate titlebar portal may be outside the main frame.
    for (const el of document.querySelectorAll(
      'header[data-app-shell-titlebar],[data-app-shell-main-titlebar],' +
        '[data-app-shell-page-header],[data-app-shell-tab-row],.text-conversation-title',
    )) {
      if (el.closest('[role="menu"],[role="dialog"]')) continue;
      add(el);
    }
    for (const el of cuts.keys()) if (!plan.has(el)) releaseCut(el);
    for (const [el, path] of plan) {
      let current = cuts.get(el);
      if (!current) {
        current = {
          value: el.style.getPropertyValue('clip-path'),
          priority: el.style.getPropertyPriority('clip-path'),
        };
        cuts.set(el, current);
      }
      if (current.applied && el.style.getPropertyValue('clip-path') !== current.applied)
        return fallback();
      if (current.path === path) continue;
      el.style.setProperty('clip-path', path, 'important');
      current.applied = el.style.getPropertyValue('clip-path');
      current.path = path;
      if (!current.applied?.startsWith('path(')) return fallback();
    }
    return markBarMenus(list);
  }
  function markBarMenus(list) {
    for (const menu of clippedMenus)
      if (!list.includes(menu)) {
        menu.removeAttribute(cutout);
        clippedMenus.delete(menu);
      }
    for (const menu of list)
      if (!clippedMenus.has(menu)) {
        menu.setAttribute(cutout, '');
        clippedMenus.add(menu);
      }
    return true;
  }
  function refreshBar() {
    if (barFrame) {
      cancelAnimationFrame(barFrame);
      barFrame = 0;
    }
    usingFallback = !paintBar();
  }
  function barTick() {
    const previous = usingFallback;
    refreshBar();
    if (previous || usingFallback) schedule();
  }
  function queueBar() {
    if (switchedMenu()) {
      barTick();
      return;
    }
    if (!barFrame && !queued) barFrame = requestAnimationFrame(barTick);
  }
  // Position changes from Radix and resize notifications can arrive after
  // animation callbacks but before paint. Commit the cutout in this frame.
  function barLayout() {
    if (!barTargets.size) return;
    if (following || switchedMenu()) barTick();
    else queueBar();
  }
  function resizeBar() {
    if (barTargets.size) queueBar();
  }
  const barPositions = new window.MutationObserver(barLayout);
  const barSizes = new window.ResizeObserver(barLayout);
  window.addEventListener('resize', resizeBar);
  function disposeBar() {
    if (barFrame) cancelAnimationFrame(barFrame);
    window.removeEventListener('resize', resizeBar);
    barSizes.disconnect();
    barPositions.disconnect();
    barTargets.clear();
    releaseAnchor();
    buttonId = '';
    retractMenus();
  }
  const filtered = new Map();
  const pageLayers = new Map();
  let nextId = 0;
  const styledMenus = new Set();
  const modalFrames = new Set();
  let shareOverlay = null;
  const shareUnderlay = new Set();
  const svgNS = 'http://www.w3.org/2000/svg';
  const svg = document.createElementNS(svgNS, 'svg');
  svg.setAttribute('data-aero-filter-defs', '');
  svg.setAttribute('width', '0');
  svg.setAttribute('height', '0');
  svg.style.position = 'absolute';
  document.body.append(svg);
  function v(tag, attrs, parent) {
    const node = document.createElementNS(svgNS, tag);
    for (const [k, value] of Object.entries(attrs)) node.setAttribute(k, value);
    parent.append(node);
    return node;
  }
  function ownsFilter(e, state) {
    return e.style.filter === state.applied && e.style.getPropertyPriority('filter') === 'important';
  }
  function canFilter(e) {
    // The app can replace a filter while a dropdown is still open.
    const state = filtered.get(e);
    if (state) {
      if (ownsFilter(e, state)) return true;
      removeFilter(e);
    }
    return getComputedStyle(e).filter === 'none';
  }
  function removeFilter(e) {
    const state = filtered.get(e);
    const { filter, value, priority, header } = state;
    if (ownsFilter(e, state)) e.style.setProperty('filter', value, priority);
    filter.remove();
    filtered.delete(e);
    if (header && ![...filtered.values()].some((state) => state.header === header))
      header.removeAttribute('data-aero-direct-header-blur');
  }
  // A live transform animation and an SVG filter can each make Blink paint
  // offscreen turns during reflow. While the sidebar opens, keep the scroll
  // range intact and cut out the stationary glass using the toolbar path.
  function positionExpansion(scroll, state) {
    const offset = String(-scroll.scrollTop);
    for (const child of state.motion.children)
      if (child.getAttribute('data-aero-resize-y') !== offset)
        child.setAttribute('data-aero-resize-y', offset);
  }
  function endExpansion(state) {
    if (!state.motion) return;
    const { layer, motion } = state;
    layer.removeAttribute('data-aero-resizing');
    for (const child of motion.children) child.removeAttribute('data-aero-resize-y');
    if (layer.style.clipPath === motion.path && layer.style.getPropertyPriority('clip-path') === 'important')
      layer.style.setProperty('clip-path', motion.clip, motion.priority);
    if (layer.style.filter === 'none' && layer.style.getPropertyPriority('filter') === 'important')
      layer.style.setProperty('filter', motion.filter, 'important');
    state.motion = null;
  }
  function clipExpansion(scroll, state, glass) {
    if (!performanceTweaks || !canCut || !state || !expanding(scroll) || glass.shield) return;
    const { layer, effects } = state;
    if (!state.motion && (!effects.size || glass.value || layer.style.filter !== glass.applied ||
        layer.style.getPropertyPriority('filter') !== 'important' ||
        getComputedStyle(layer).clipPath !== 'none' ||
        [...effects.values()].some(anim => anim.effect.composite !== 'replace'))) return;
    if (state.motion && (layer.style.clipPath !== state.motion.path ||
        layer.style.getPropertyPriority('clip-path') !== 'important' || layer.style.filter !== 'none'))
      return;
    const boxes = [];
    if (glass.header) boxes.push({ box: glass.header.getBoundingClientRect(), radius: 0 });
    for (const panel of glass.panels) {
      if (!panel.hasAttribute('data-aero-stationary-glass')) return;
      if (panel.matches(jumpSelector) && (panel.getAttribute('aria-hidden') === 'true' ||
          panel.classList.contains('opacity-0'))) continue;
      const box = panel.getBoundingClientRect();
      if (boxes.some(other => overlaps(box, other.box))) return;
      boxes.push({ box, radius: (parseFloat(getComputedStyle(panel).borderTopLeftRadius) || 0) *
        (panel.currentCSSZoom || 1) });
    }
    const path = menuPath(layer, layer.getBoundingClientRect(), boxes);
    if (!state.motion) {
      state.motion = { children: [...effects.keys()], filter: glass.applied,
        clip: layer.style.clipPath, priority: layer.style.getPropertyPriority('clip-path') };
      for (const anim of effects.values()) anim.cancel();
      effects.clear();
      positionExpansion(scroll, state);
      layer.setAttribute('data-aero-resizing', '');
      layer.style.setProperty('filter', 'none', 'important');
    }
    layer.style.setProperty('clip-path', path, 'important');
    state.motion.path = layer.style.clipPath;
    return state.motion.path.startsWith('path(');
  }
  function syncHeader(state, layer, header) {
    const radius = 32;
    if (state.header !== header) {
      clearShield(state);
      state.header?.removeAttribute('data-aero-direct-header-blur');
      for (const node of state.headerNodes ?? []) node?.remove();
      state.headerNodes = [];
      state.header = header;
      if (header) {
        const add = (tag, attrs) => v(tag, attrs, state.filter);
        const blur = add('feGaussianBlur', {
          in: 'aeroOverlap',
          stdDeviation: radius,
          result: 'headerBlur',
        });
        const mask = add('feFlood', { 'flood-color': 'black', result: 'headerMask' });
        // Inline pages center their contents inside a wider sticky bar.
        // Soften only the blurred output at the column edges. The sharp
        // source must still be cut out across the entire overlap.
        const fade = layer.previousElementSibling?.matches(inlinePageHeader)
          ? add('feImage', { preserveAspectRatio: 'none', result: 'headerFade' }) : null;
        // A blurred solid card is still solid. Cap only dense inline
        // backgrounds at half opacity, leaving icons and text unchanged.
        const cap = fade && add('feComponentTransfer', { in: 'headerBlur', result: 'headerGlass' });
        if (cap) v('feFuncA', { type: 'table', tableValues: '0 0.5 0.5' }, cap);
        state.headerNodes = [
          blur,
          mask,
          fade,
          cap,
          add('feComposite', {
            in: 'aeroOverlap',
            in2: 'headerMask',
            operator: 'out',
            result: 'outsideHeader',
          }),
          add('feComposite', {
            in: cap ? 'headerGlass' : 'headerBlur',
            in2: fade ? 'headerFade' : 'headerMask',
            operator: 'in',
            result: 'insideHeader',
          }),
          add('feComposite', {
            in: 'outsideHeader',
            in2: 'insideHeader',
            operator: 'arithmetic',
            k2: '1',
            k3: '1',
            result: 'withHeader',
          }),
        ];
        header.setAttribute('data-aero-direct-header-blur', '');
      }
    }
    if (!header) return;
    const view = layer.getBoundingClientRect(),
      band = header.getBoundingClientRect();
    const zoom = layer.currentCSSZoom || Number(getComputedStyle(layer).zoom) || 1;
    const top = Math.max(0, (band.top - view.top) / zoom);
    const bottom = Math.min(view.height, band.bottom - view.top) / zoom;
    const left = Math.max(0, (band.left - view.left) / zoom);
    const right = Math.min(view.width, band.right - view.left) / zoom;
    const width = Math.max(0, right - left);
    const [blur, mask, fade, cap] = state.headerNodes;
    const set = (node, values) => {
      for (const [key, value] of Object.entries(values))
        if (node.getAttribute(key) !== String(value)) node.setAttribute(key, value);
    };
    const rect = { x: left, y: top, width, height: Math.max(0, bottom - top) };
    // Cards with negative margins can extend beyond Page.Content. Remove
    // sharp pixels across the bar, while fading only the centered column.
    set(mask, fade ? { ...rect, x: (band.left - view.left) / zoom, width: band.width / zoom } : rect);
    if (fade) {
      set(cap, rect);
      if (fade.getAttribute('width') !== String(width)) {
        const edge = Math.min(0.5, radius / width);
        const image = '<svg xmlns="http://www.w3.org/2000/svg" width="' + width + '" height="1">' +
          '<linearGradient id="g"><stop stop-opacity="0"/><stop offset="' + edge + '"/>' +
          '<stop offset="' + (1 - edge) + '"/><stop offset="1" stop-opacity="0"/></linearGradient>' +
          '<rect width="100%" height="100%" fill="url(#g)"/></svg>';
        fade.setAttribute('href', 'data:image/svg+xml,' + encodeURIComponent(image));
      }
      set(fade, rect);
    }
    const paddedTop = Math.max(0, top - 100);
    const paddedLeft = Math.max(0, left - 100);
    set(blur, {
      x: paddedLeft,
      y: paddedTop,
      width: Math.max(0, Math.min(view.width / zoom, right + 100) - paddedLeft),
      height: Math.max(0, Math.min(view.height / zoom, bottom + 100) - paddedTop),
    });
  }
  function applyFilter(e, panels, header) {
    let state = filtered.get(e);
    if (!state) {
      const id = 'aero-transcript-blur-' + ++nextId;
      // A dropdown can straddle the edge of a detached plate or notice.
      // Give its blur three standard deviations on both sides of the edge.
      // Clipping the result to the layer would leave a sharp line in the menu.
      const sigma = 10;
      const padding = floatingLayers.has(e) ? 3 * sigma : 0;
      // The glass header can extend above the main pane into the rounded gutter.
      const raised = e.hasAttribute('data-aero-conversation-pane');
      const filter = v(
        'filter',
        {
          id,
          filterUnits: padding ? 'userSpaceOnUse' : 'objectBoundingBox',
          primitiveUnits: 'userSpaceOnUse',
          x: padding ? -padding : '0%',
          y: padding ? -padding : raised ? '-10%' : '0%',
          width: '100%',
          height: raised ? '110%' : '100%',
          'color-interpolation-filters': 'sRGB',
        },
        svg,
      );
      const blur = v(
        'feGaussianBlur',
        { in: 'SourceGraphic', stdDeviation: sigma, result: 'blurred' },
        filter,
      );
      const zone = v('feImage', { preserveAspectRatio: 'none', result: 'zone' }, filter);
      v(
        'feComposite',
        { in: 'SourceGraphic', in2: 'zone', operator: 'out', result: 'sharpOutside' },
        filter,
      );
      const toned = v('feComponentTransfer', { in: 'blurred', result: 'tonedBlur' }, filter);
      v('feFuncA', { type: 'gamma', amplitude: '1', exponent: '1.65', offset: '0' }, toned);
      const inside = v(
        'feComposite',
        { in: 'tonedBlur', in2: 'zone', operator: 'in', result: 'blurInside' },
        filter,
      );
      v(
        'feComposite',
        { in: 'blurInside', in2: 'sharpOutside', operator: 'over', result: 'aeroOverlap' },
        filter,
      );
      state = {
        filter,
        padding,
        blur,
        zone,
        inside,
        value: e.style.getPropertyValue('filter'),
        priority: e.style.getPropertyPriority('filter'),
        applied: 'url("#' + id + '")',
      };
      filtered.set(e, state);
      e.style.setProperty('filter', state.applied, 'important');
    }
    if (state.padding) {
      const width = e.offsetWidth + 2 * state.padding;
      const height = e.offsetHeight + 2 * state.padding;
      if (state.filter.getAttribute('width') !== String(width)) state.filter.setAttribute('width', width);
      if (state.filter.getAttribute('height') !== String(height)) state.filter.setAttribute('height', height);
    }
    state.panels = panels;
    syncHeader(state, e, header);
    // Keep hidden buttons registered for the next reveal but leave no
    // blurred spot on the conversation when their opacity returns to zero.
    panels = panels.filter((p) => !p.matches(jumpSelector) ||
      (p.getAttribute('aria-hidden') !== 'true' && !p.classList.contains('opacity-0')));
    // Cut out the transcript last. No text or blue bubbles should show
    // through menus, questions or notices above the composer.
    const shields = panels.filter(
      (p) => p.matches(shieldedEditor) || p.hasAttribute('data-aero-toolbar-shield') ||
        sidebarShields.has(p),
    );
    if (shields.length) {
      panels = panels.filter((p) => !shields.includes(p));
      syncShield(state, e, shields, panels.length > 0);
    } else clearShield(state);
    // Let the composer pick up the actual colour and alpha of the blurred
    // transcript. Ordinary popovers retain the previous gamma attenuation.
    const ordinary = panels.filter((p) => !p.hasAttribute('data-aero-stationary-glass'));
    const mixed = ordinary.length > 0 && ordinary.length < panels.length;
    if (mixed) {
      if (!state.mix) {
        const nodes = document.createDocumentFragment();
        const zone = v('feImage', { preserveAspectRatio: 'none', result: 'popupZone' }, nodes);
        const normal = v(
          'feComposite',
          { in: 'blurred', in2: 'popupZone', operator: 'out', result: 'outsidePopup' },
          nodes,
        );
        const toned = v(
          'feComposite',
          { in: 'tonedBlur', in2: 'popupZone', operator: 'in', result: 'insidePopup' },
          nodes,
        );
        const joined = v(
          'feComposite',
          {
            in: 'outsidePopup',
            in2: 'insidePopup',
            operator: 'arithmetic',
            k2: '1',
            k3: '1',
            result: 'mixedBlur',
          },
          nodes,
        );
        state.filter.insertBefore(nodes, state.inside);
        state.mix = { zone, normal, toned, joined };
      }
      positionZone(state.mix, e, ordinary);
    } else if (state.mix) {
      const { zone, normal, toned, joined } = state.mix;
      for (const n of [zone, normal, toned, joined]) n.remove();
      state.mix = null;
    }
    const sourceName = mixed ? 'mixedBlur' : ordinary.length ? 'tonedBlur' : 'blurred';
    if (state.inside.getAttribute('in') !== sourceName)
      state.inside.setAttribute('in', sourceName);
    if (!panels.length) {
      if (state.zone.getAttribute('width') !== '0') state.zone.setAttribute('width', '0');
      if (state.zone.getAttribute('height') !== '0') state.zone.setAttribute('height', '0');
      state.regions = [];
      return;
    }
    positionZone(state, e, panels);
  }
  function clearShield(state) {
    if (!state.shield) return;
    state.shield.zone.remove();
    state.shield.out.remove();
    state.shield = null;
  }
  function syncShield(state, e, panels, hasOverlap) {
    const input = state.header
      ? 'withHeader'
      : hasOverlap
        ? 'aeroOverlap'
        : 'SourceGraphic';
    if (!state.shield) {
      const zone = v('feImage', { preserveAspectRatio: 'none', result: 'shield' }, state.filter);
      const out = v('feComposite', { in: input, in2: 'shield', operator: 'out' }, state.filter);
      state.shield = { zone, out };
    }
    if (state.shield.out.getAttribute('in') !== input) state.shield.out.setAttribute('in', input);
    positionZone(state.shield, e, panels);
  }
  function toastMaskOpacity(item, style) {
    if (style.visibility === 'hidden') return 0;
    const opacity = Number(getComputedStyle(item).opacity);
    if (!opacity) return 0;
    // Keep strokes blurred on entry and while the message is legible.
    // Ease back to the sharp frame only in the tail of Sonner's exit.
    if (item.dataset.removed !== 'true' && item.dataset.swipeOut !== 'true') return 1;
    const t = Math.min(1, opacity * 3);
    return t * t * (3 - 2 * t);
  }
  function positionZone(state, e, panels) {
    const r = e.getBoundingClientRect();
    const zoom = e.currentCSSZoom || Number(getComputedStyle(e).zoom) || 1;
    const regions = panels.map((n) => {
      const b = n.getBoundingClientRect();
      const toast = toasts.get(n);
      const style = getComputedStyle(n);
      return [
        (b.left - r.left) / zoom,
        (b.top - r.top) / zoom,
        b.width / zoom,
        b.height / zoom,
        parseFloat(style.borderTopLeftRadius) || 0,
        toast ? toastMaskOpacity(toast, style) : 1,
      ];
    });
    // Measure current geometry on each update and reuse the SVG when its inputs match.
    const previous = state.regions;
    if (
      previous?.length === regions.length &&
      regions.every((region, index) =>
        region.every((value, field) => value === previous[index][field]),
      )
    ) {
      return;
    }
    // A tall fallback layer needs the transparent padding for deep-scroll SVG
    // clipping. A stationary layer can use just the actual overlap bounds.
    const bounds =
      !e.hasAttribute('data-aero-glass-layer') &&
      e.parentElement?.matches('.thread-scroll-container')
        ? e.parentElement.getBoundingClientRect()
        : null;
    const left = Math.floor(Math.min(...regions.map((r) => r[0]))),
      top = Math.floor(
        Math.min(bounds ? (bounds.top - r.top) / zoom : Infinity, ...regions.map((r) => r[1])),
      );
    const right = Math.ceil(Math.max(...regions.map((r) => r[0] + r[2]))),
      bottom = Math.ceil(Math.max(...regions.map((r) => r[1] + r[3])));
    const box = [left, top, right - left, bottom - top];
    const shapes = regions
      .map(
        ([x, y, w, h, r, alpha]) =>
          '<rect x="' +
          (x - left) +
          '" y="' +
          (y - top) +
          '" width="' +
          w +
          '" height="' +
          h +
          '" rx="' +
          Math.min(r, w / 2, h / 2) +
          '" fill="white"' + (alpha === 1 ? '' : ' opacity="' + alpha + '"') + '/>',
      )
      .join('');
    const zoneImage =
      '<svg xmlns="http://www.w3.org/2000/svg" width="' +
      box[2] +
      '" height="' +
      box[3] +
      '">' +
      shapes +
      '</svg>';
    const source = 'data:image/svg+xml,' + encodeURIComponent(zoneImage);
    if (state.zone.getAttribute('href') !== source) state.zone.setAttribute('href', source);
    for (const [i, key] of ['x', 'y', 'width', 'height'].entries()) {
      const pad = i < 2 ? -60 : 120;
      if (state.zone.getAttribute(key) !== String(box[i])) state.zone.setAttribute(key, box[i]);
      if (state.blur && state.blur.getAttribute(key) !== String(box[i] + pad))
        state.blur.setAttribute(key, box[i] + pad);
    }
    state.regions = regions;
  }
  // In transparent Electron windows backdrop-filter can leave the transcript sharp.
  // Filter the frame behind portalled menus, preserving its actual sidebar/chat tint.
  let frameBlur, modalOpen = false;
  // Sonner moves and fades the list item, but only the rounded card paints.
  // Keep removed=true items until unmount, including swipe-out animations.
  const toasts = new Map();
  const toastItem = '.codex-toast-area [data-sonner-toast]';
  let toastFrame = 0;
  function moveToasts() {
    if (toastFrame) cancelAnimationFrame(toastFrame);
    toastFrame = 0;
    if (!frameBlur || !toasts.size) return;
    if (frameBlur.toastZone)
      positionZone(frameBlur.toastZone, frameBlur.frame, frameBlur.cards);
    for (const item of toasts.values()) {
      if ([item, item.closest('[data-sonner-toaster]')].some(node =>
          node?.getAnimations().some(a => a.playState === 'running'))) {
        toastFrame = requestAnimationFrame(moveToasts);
        break;
      }
    }
  }
  function toastMotion(event) {
    if (toasts.size && event.target.matches?.('[data-sonner-toast],[data-sonner-toaster]'))
      moveToasts();
  }
  const toastChanges = translucentToasts && new MutationObserver(moveToasts);
  const toastSizes = translucentToasts && new ResizeObserver(moveToasts);
  const toastPortals = translucentToasts && new MutationObserver(findToasts);
  function watchToastPortals() {
    toastPortals.disconnect();
    for (const area of document.querySelectorAll('.codex-toast-area'))
      toastPortals.observe(area, { childList: true, subtree: true });
    findToasts();
  }
  function findToasts() {
    toastChanges.disconnect();
    toastSizes.disconnect();
    toasts.clear();
    for (const item of document.querySelectorAll(toastItem)) {
      const card = item.querySelector('.alert-root, [data-dismissible].rounded-2xl');
      if (!card) continue;
      toasts.set(card, item);
      toastChanges.observe(item, { attributes: true });
      toastSizes.observe(card);
    }
    syncFrameBlur();
    moveToasts();
  }
  function clearFrameBlur() {
    if (!frameBlur) return;
    const { frame, filter, panels, value, priority } = frameBlur;
    if (ownsFilter(frame, frameBlur)) frame.style.setProperty('filter', value, priority);
    for (const panel of panels) panel.removeAttribute('data-aero-local-blur');
    filter.remove();
    frameBlur = null;
  }
  // A menu-sized blur averages entire lines of text into a flat fill under
  // a short toast. Give each family its own mask in the same frame filter.
  function frameZone(filter, name, sigma, input) {
    const mask = name + 'Mask';
    const zone = v('feImage', { preserveAspectRatio: 'none', result: mask }, filter);
    v('feComposite', { in: input, in2: mask, operator: 'out', result: name + 'Sharp' }, filter);
    const blur = v('feGaussianBlur', {
      in: 'SourceGraphic', stdDeviation: sigma, result: name + 'Soft',
    }, filter);
    v('feComposite', {
      in: name + 'Soft', in2: mask, operator: 'in', result: name + 'Inside',
    }, filter);
    // Add complementary premultiplied edges without a seam at rounded corners.
    v('feComposite', {
      in: name + 'Inside', in2: name + 'Sharp', operator: 'arithmetic', k2: 1, k3: 1,
      result: name,
    }, filter);
    return { zone, blur };
  }
  function syncFrameBlur(toolbar = frameBlur?.toolbar ?? []) {
    const frame = !modalOpen && (toolbar.length || framePopups.size || toasts.size) &&
      document.querySelector('[data-app-shell-frame]');
    // Top-layer popovers paint outside the frame despite their DOM parent.
    // Keep inline and native surfaces on their existing paths independently.
    const eligible = (p) => {
      if (!p.isConnected || p.contains(frame) || p.closest('[data-native-menu-surface]')) return false;
      if (!frame.contains(p) || p.matches(':popover-open')) return true;
      // A popup can paint its rounded surface inside a top-layer anchor.
      const host = p.matches(movingPanel) && p.closest(':popover-open');
      return host && frame.contains(host);
    };
    const useBar = frame && toolbar.every(eligible);
    const menus = useBar ? [...toolbar] : [];
    const cards = [];
    if (frame) {
      for (const panel of framePopups)
        if (eligible(panel)) menus.push(panel);
      for (const card of toasts.keys())
        if (eligible(card)) cards.push(card);
    }
    const panels = menus.concat(cards);
    if (!panels.length) {
      clearFrameBlur();
      return false;
    }
    if (frameBlur && (frameBlur.frame !== frame || !ownsFilter(frame, frameBlur))) clearFrameBlur();
    if (!frameBlur) {
      if (getComputedStyle(frame).filter !== 'none' || document.getElementById('aero-local-menu-blur'))
        return false;
      const filter = v('filter', {
        id: 'aero-local-menu-blur', x: '0%', y: '0%', width: '100%', height: '100%',
        filterUnits: 'objectBoundingBox', primitiveUnits: 'userSpaceOnUse',
        'color-interpolation-filters': 'sRGB',
      }, svg);
      frameBlur = { frame, filter, panels: [], value: frame.style.filter,
        priority: frame.style.getPropertyPriority('filter') };
    }
    if (!!frameBlur.menuZone !== !!menus.length || !!frameBlur.toastZone !== !!cards.length) {
      const { filter } = frameBlur;
      filter.replaceChildren();
      frameBlur.toastZone = cards.length && frameZone(filter, 'toast', 4, 'SourceGraphic');
      frameBlur.menuZone = menus.length && frameZone(filter, 'menu', 12, cards.length ? 'toast' : 'SourceGraphic');
    }
    frameBlur.cards = cards;
    frameBlur.menus = menus;
    if (cards.length) positionZone(frameBlur.toastZone, frame, cards);
    if (menus.length) positionZone(frameBlur.menuZone, frame, menus);
    if (!frameBlur.applied) {
      frame.style.setProperty('filter', 'url("#aero-local-menu-blur")', 'important');
      frameBlur.applied = frame.style.filter;
    }
    for (const panel of frameBlur.panels)
      if (!panels.includes(panel)) panel.removeAttribute('data-aero-local-blur');
    for (const panel of panels)
      if (!frameBlur.panels.includes(panel)) panel.setAttribute('data-aero-local-blur', '');
    frameBlur.panels = panels;
    frameBlur.toolbar = useBar ? toolbar : [];
    return useBar;
  }
  // The selector control in the composer is separate from the open picker.
  // Use its view marker, then climb to the outer painted menu, including its
  // padding. Both compact and expanded layouts can present a role=group.
  function modelPickers() {
    const found = new Set();
    for (const view of document.querySelectorAll(
      '[data-model-picker-view],[data-model-picker-power-slider]',
    )) {
      const content = view.closest('[data-model-picker-view]') ?? view;
      const popup =
        content.closest(paintedPopover) ??
        content.closest('[role="menu"],[data-menu-overlay-surface]') ??
        content.closest('[class*="ModelPickerDropdownContent-"],[data-slot="popover-content"]') ??
        content;
      if (popup.closest('[data-state="closed"]') || !usable(content)) continue;
      found.add(popup);
    }
    return found;
  }
  // Popper can reveal or translate an open menu without resizing it.
  // Watch only its own surface and positioning wrapper, never page-wide styles.
  const contextMenu =
    '[role="menu"]:is([data-radix-menu-content],[data-radix-popper-content-wrapper] > *)' +
    ':not([data-state="closed"],[data-radix-menubar-content],.bg-codex-application-menu)';
  // Sidebar previews open independently of the row action buttons.
  const sidebarPreview = sidebarPreviewSelector();
  function previewToggle(event) {
    const host = event.target;
    if (host.matches?.(sidebarPreview) || (host.hasAttribute?.('popover') && host.querySelector(sidebarPreview)))
      schedule();
  }
  // Right-click menus have no button relationship. Associate only
  // the next new menu with that gesture.
  const projectRow = '[data-sidebar-project-mode],[data-sidebar-project-drop-zone="project-row"]';
  const sidebarTrigger = '.app-shell-left-panel,[data-thread-floating-chat-actions],' + projectRow +
    ',[aria-label="Project actions"],[aria-label^="Project actions for "]';
  let sidebarShields = new Set();
  let framePopups = new Set();
  const solidPickers = new Set();
  let pendingSidebar = 0;
  function sidebarGesture(event) {
    const target = event.type === 'contextmenu'
      ? event.target
      : event.target.closest?.('[aria-haspopup="menu"]');
    pendingSidebar = target?.closest?.(sidebarTrigger) ? performance.now() + 1000 : 0;
  }
  function identifySidebarShields(menus) {
    const next = new Set();
    for (const menu of menus) {
      if (menu.matches(movingPanel)) {
        next.add(menu);
        continue;
      }
      if (!menu.matches('[role="menu"],[data-aero-sidebar-overflow]') ||
          menu.matches('[data-radix-menubar-content],.bg-codex-application-menu')) continue;
      const label = document.getElementById(menu.getAttribute('aria-labelledby') || '');
      const fromSidebar = label?.closest(sidebarTrigger) || menu.hasAttribute('data-aero-sidebar-overflow');
      const control = !fromSidebar && menu.id
        ? document.querySelector('[aria-controls~="' + CSS.escape(menu.id) + '"]') : null;
      if (fromSidebar || control?.closest(sidebarTrigger) ||
          (!control && !label && (sidebarShields.has(menu) ||
            (!styledMenus.has(menu) && performance.now() < pendingSidebar)))) {
        next.add(menu);
        pendingSidebar = 0;
      }
    }
    for (const menu of next) {
      for (const item of menu.querySelectorAll('[role="menuitem"][aria-controls]')) {
        const child = document.getElementById(item.getAttribute('aria-controls'));
        if (menus.has(child) && child.matches('[role="menu"]')) next.add(child);
      }
    }
    sidebarShields = next;
  }
  const popupTargets = new Set(), floatingTargets = new Set(), floatingPairs = new Map();
  const floatingOverlaps = [], floatingLayers = new Set();
  let floatingFrame = 0, panes;
  function followFloating(editor, host) {
    floatingTargets.add(host);
    const frame = editor.closest('section:is([data-pip-obstacle="quick-chat"],[role="region"],[role="dialog"])');
    const portal = editor.closest('[data-quick-chat-host]') ?? frame ?? host;
    const anchor = portal.closest('.fixed');
    if (frame) floatingTargets.add(frame);
    floatingTargets.add(portal);
    if (anchor) floatingTargets.add(anchor);
  }
  function panelsUnder(editor) {
    const box = editor.getBoundingClientRect();
    const hits = panes.filter(pane => !pane.contains(editor) && !editor.contains(pane) &&
      overlaps(box, pane.getBoundingClientRect()));
    // The tab controller can wrap a dedicated content viewport. Filter once.
    return hits.filter(layer => !hits.some(child => child !== layer && layer.contains(child)));
  }
  function positionFloating() {
    floatingFrame = 0;
    if (queued) return;
    const layers = new Set();
    for (const [editor, previous] of floatingPairs) {
      const next = panelsUnder(editor);
      if (next.length !== previous.length || next.some((pane, i) => pane !== previous[i]))
        return schedule();
      for (const pane of next) layers.add(pane);
    }
    for (const [layer, menu, hit] of floatingOverlaps) {
      if (overlaps(layer.getBoundingClientRect(), menu.getBoundingClientRect()) !== hit)
        return schedule();
      if (hit) layers.add(layer);
    }
    for (const layer of layers) {
      const state = filtered.get(layer);
      if (state) applyFilter(layer, state.panels, state.header);
    }
  }
  const popupPositions = new window.MutationObserver((records) => {
    if (!popupTargets.size) return;
    // Dragging or animating a detached composer changes its transform, not
    // its size. Reposition just its pane masks without rediscovering menus.
    if (floatingTargets.size && records.every(r => floatingTargets.has(r.target))) {
      if (!queued && !floatingFrame) floatingFrame = requestAnimationFrame(positionFloating);
      return;
    }
    schedule();
    onPopupMove?.();
  });
  function followPopups(popups) {
    if (!popupTargets.size && !popups.size && !floatingTargets.size) return;
    const targets = new Set(floatingTargets);
    for (const popup of popups) {
      targets.add(popup);
      const wrapper = popup.closest('[data-radix-popper-content-wrapper]');
      if (wrapper) targets.add(wrapper);
    }
    if (targets.size === popupTargets.size && [...targets].every((e) => popupTargets.has(e)))
      return;
    popupPositions.disconnect();
    popupTargets.clear();
    for (const target of targets) {
      popupTargets.add(target);
      popupPositions.observe(target, {
        attributes: true,
        attributeFilter: ['style', 'data-side', 'data-align'],
      });
    }
  }
  function popupLayer(panel, popup, box) {
    // Filter the resolved conversation image once. Filtering each side of
    // a header or composer boundary separately leaves a sharp line.
    for (let host = panel.parentElement; host && host !== document.body; host = host.parentElement) {
      if (host.contains(popup)) break;
      if (!host.matches(
        '[data-aero-conversation-pane],main.thread-pane,.messaging-root,[data-app-shell-main-surface]',
      ))
        continue;
      if (!canFilter(host)) continue;
      const r = host.getBoundingClientRect();
      if (r.left <= box.left && r.right >= box.right && r.top <= box.top && r.bottom >= box.bottom)
        return host;
    }
    return null;
  }
  // A popover can move without scrolling the conversation or resizing its
  // contents. Keep its current layer boundaries for the opening animation.
  const movingPanel = sidebarPreview + ',' + diffPreview + ',' + summaryPopup + ',' + selectionBar;
  let summaries = new Map(),
    summaryFrame = 0,
    summaryUntil = 0;
  const summaryTargets = new Set();
  const summaryPositions = new window.MutationObserver(trackMotion);
  function trackMotion() {
    if (!summaries.size) return;
    summaryUntil = performance.now() + 550;
    if (!summaryFrame) summaryFrame = requestAnimationFrame(moveSummaries);
  }
  function followSummaries(next) {
    summaries = next;
    if (!next.size && !summaryTargets.size) return;
    const targets = new Set();
    for (const menu of next.keys()) {
      const host = menu.closest('[data-radix-popper-content-wrapper]') ??
        menu.closest('[data-slot="popover-content"]') ?? menu;
      for (let e = menu; e; e = e.parentElement) {
        targets.add(e);
        if (e === host) break;
      }
    }
    if (targets.size === summaryTargets.size && [...targets].every((e) => summaryTargets.has(e)))
      return;
    summaryPositions.disconnect();
    summaryTargets.clear();
    for (const target of targets) {
      summaryTargets.add(target);
      summaryPositions.observe(target, {
        attributes: true,
        attributeFilter: ['style', 'class', 'data-side', 'data-align'],
      });
    }
    if (next.size) trackMotion();
    else {
      cancelAnimationFrame(summaryFrame);
      summaryFrame = 0;
    }
  }
  function summaryKey(box) {
    return [box.left, box.top, box.width, box.height].map((x) => Math.round(x * 4)).join(',');
  }
  function moveSummaries() {
    summaryFrame = 0;
    if (!summaries.size) return;
    if (performance.now() < summaryUntil) summaryFrame = requestAnimationFrame(moveSummaries);
    if (queued) return; // Pending discovery will measure the current positions.
    const changed = new Set();
    for (const [menu, state] of summaries) {
      const box = menu.getBoundingClientRect();
      const visible = box.width > 0 && box.height > 0 &&
        getComputedStyle(menu).visibility === 'visible';
      if (!menu.isConnected || menu.closest('[data-state="closed"],[hidden],[inert]') ||
          visible !== !!state) {
        update();
        return;
      }
      if (!state) continue;
      const key = summaryKey(box);
      if (key === state.key) continue;
      for (const [target, hit] of state.bounds) {
        if (overlaps(box, target.getBoundingClientRect()) !== hit) {
          // Crossing into or out of a layer changes which filters we need.
          update();
          return;
        }
      }
      state.key = key;
      changed.add(menu);
    }
    refreshPanels(changed);
  }
  function refreshPanels(changed) {
    for (const state of pinned.values()) if (state.motion) return schedule();
    if (!changed.size) return;
    if (frameBlur?.menus.some((panel) => changed.has(panel)))
      positionZone(frameBlur.menuZone, frameBlur.frame, frameBlur.menus);
    for (const [layer, state] of filtered) {
      if (changed.has(layer) || state.panels.some((panel) => changed.has(panel)))
        applyFilter(layer, state.panels, state.header);
    }
  }

  const rowLayout = afterRowLayout(update);
  let queued = 0;
  function restoreMask(transcript) {
    const { value, priority, applied, content } = masks.get(transcript);
    content?.removeAttribute('data-aero-paint-rect');
    if (
      transcript.style.getPropertyValue('--aero-transcript-mask') === applied &&
      !transcript.style.getPropertyPriority('--aero-transcript-mask')
    ) {
      transcript.style.setProperty('--aero-transcript-mask', value, priority);
    }
    sizeForSidebar(null, transcript);
    transcript.removeAttribute('data-aero-fallback-mask');
    masks.delete(transcript);
  }
  function refreshMask({ scroll, transcript, content, composer }) {
    const viewport = scroll.getBoundingClientRect();
    const bounds = transcript.getBoundingClientRect();
    const origin = bounds.top;
    const zoom = transcript.currentCSSZoom || 1;
    const top = (viewport.top - origin) / zoom;
    const edge = composer?.getBoundingClientRect().top ?? viewport.bottom;
    const bottom = (Math.min(viewport.bottom, edge) - origin) / zoom;
    if (!transcript.isConnected || viewport.height / zoom < 50) {
      if (masks.has(transcript)) restoreMask(transcript);
      return false;
    }
    const header = transcript
      .closest('[data-aero-conversation-pane]')
      ?.querySelector(':scope > [data-aero-conversation-header]');
    const band = header?.getBoundingClientRect();
    const overlaps = band && origin < band.bottom && bounds.bottom > band.top;
    const fadeStart = overlaps ? (band.top - origin) / zoom : top;
    // Fade into the actual editor edge. Shorten the fade as the final line
    // comes to rest so the end of a reply remains fully readable.
    const fade = composer
      ? Math.max(0, Math.min(40, scroll.scrollHeight - scroll.clientHeight - scroll.scrollTop))
      : 40;
    const fadeEnd = Math.min(overlaps ? (band.bottom - origin) / zoom : top + 24, bottom - fade);
    const mask =
      'linear-gradient(to bottom, transparent ' +
      fadeStart +
      'px, black ' +
      fadeEnd +
      'px, black ' +
      (bottom - fade) +
      'px, rgb(0 0 0 / 88%) ' +
      (bottom - fade * 0.45) +
      'px, rgb(0 0 0 / 58%) ' +
      (bottom - fade * 0.2) +
      'px, transparent ' +
      bottom +
      'px)';
    if (!masks.has(transcript)) {
      masks.set(transcript, {
        value: transcript.style.getPropertyValue('--aero-transcript-mask'),
        priority: transcript.style.getPropertyPriority('--aero-transcript-mask'),
      });
    }
    // Clip the input to the SVG, before the blur. Otherwise a single token
    // far outside the viewport can repaint the full height of the thread.
    // Keep extra paint on either side for scrolling and the blur kernel.
    const state = masks.get(transcript);
    if (state.content !== content) {
      state.content?.removeAttribute('data-aero-paint-rect');
      state.content = content;
      state.paintHeight = 0;
      transcript.setAttribute('data-aero-fallback-mask', content ? 'native' : '');
    }
    if (content) {
      const offset = (viewport.top - content.getBoundingClientRect().top) / zoom;
      const height = viewport.height / zoom;
      // Recenter only after half a viewport of travel. Keep a full viewport
      // of paint on both sides even just before that update.
      const travel = height / 2;
      if (state.paintHeight !== height || Math.abs(offset - state.paintTop) > travel) {
        state.paintTop = offset;
        state.paintHeight = height;
        const start = Math.floor(offset - height - travel);
        const end = Math.ceil(offset + height * 2 + travel);
        content.setAttribute('data-aero-paint-rect', start + 'px 200% ' + end + 'px -100%');
      }
    }
    state.applied = mask;
    if (transcript.style.getPropertyValue('--aero-transcript-mask') !== mask)
      transcript.style.setProperty('--aero-transcript-mask', mask);
    return true;
  }
  // Both the dots and the down arrow use one button. Its fade changes only
  // the stationary mask. Never scan the document on a scroll or a fade.
  const jumpVisibility = new window.MutationObserver((records) => {
    refreshPanels(new Set(records.map((record) => record.target)));
  });
  // A border or minimum width can remain after the animated width reaches zero.
  function sidebarWidth(frame, panel) {
    if (frame.dataset.appShellSidebarOpen === 'false' &&
        frame.style.getPropertyValue('--app-shell-animated-left-panel-width') === '0px') return 0;
    return panel.getBoundingClientRect().width;
  }
  // The shell drops its page-sidebar flag while the rail is still moving.
  // Keep the existing track until the actual panel closes, so the last
  // fraction of that motion only rewraps the transcript once.
  function sizeForSidebar(frame, layer) {
    const attr = 'data-aero-sidebar-width';
    const closing = frame?.matches('[data-app-shell-sidebar-open="false"]') &&
      (frame.dataset.appShellPageSidebar === 'true' || layer.hasAttribute(attr));
    const panel = closing || frame?.matches('[data-app-shell-sidebar-open="true"]')
      ? visibleSurface(frame, '.app-shell-left-panel') : null;
    const column = panel?.firstElementChild?.firstElementChild;
    const visible = panel && sidebarWidth(frame, panel);
    const full = visible && column?.style.minWidth && column.style.minWidth === column.style.width
      ? column.getBoundingClientRect().width : 0;
    if (full && (full > visible || (closing && full === visible))) {
      const remaining = full - visible;
      const width = (layer.getBoundingClientRect().width - remaining) / (layer.currentCSSZoom || 1);
      if (width > 0) {
        if (layer.getAttribute(attr) !== String(width)) layer.setAttribute(attr, String(width));
        return { frame, panel, end: closing ? 0 : full };
      }
    }
    if (layer.hasAttribute(attr)) layer.removeAttribute(attr);
  }
  let resizeTimer = 0;
  function update() {
    clearTimeout(resizeTimer);
    for (const state of pinned.values()) endExpansion(state);
    scrollMasks.clear();
    viewLayers.clear();
    queued = 0;
    refreshBar();
    const visible = new Set();
    const activeMasks = new Set();
    const regionsByLayer = new Map();
    const headersByLayer = new Map();
    function addHeader(
      layer,
      header = layer
        .closest('[data-aero-conversation-pane]')
        ?.querySelector(':scope > [data-aero-conversation-header]'),
    ) {
      if (!header) return;
      const band = header.getBoundingClientRect(),
        bounds = layer.getBoundingClientRect();
      if (bounds.top >= band.bottom || bounds.bottom <= band.top) return;
      visible.add(header);
      headersByLayer.set(layer, header);
    }
    const viewer = 'iframe,video,[data-document-preview-frame],[data-page-preview-content]';
    const media = viewer + ',canvas,webview';
    pageLayers.clear();
    for (const header of document.querySelectorAll('[data-aero-space-sticky-header]')) {
      const scroller = header.closest('[data-aero-space-header-scroll]');
      if (!scroller) continue;
      const pane = header.closest('[data-aero-space-shared-header]');
      const results = header.nextElementSibling;
      // Page.Content may contain a canvas or embedded app. Its layout
      // utilities can change without changing the sticky header's owner.
      // Never filter a standalone viewer or a document preview.
      const column = header.matches(inlinePageHeader);
      const skipResults = results && (results.matches(media) || results.querySelector(column ? viewer : media));
      if (pane && results && !results.nextElementSibling && header.hasAttribute('data-sticky'))
        pageLayers.set(scroller, { header, layer: results, skip: !!skipResults || !canFilter(results) });
      const glass = pane?.querySelector(':scope > [data-aero-conversation-header]') ?? header;
      const band = glass.getBoundingClientRect();
      const viewport = scroller.getBoundingClientRect();
      if (band.bottom <= viewport.top || band.top >= viewport.bottom) continue;
      for (
        let branch = header;
        branch !== scroller && branch.parentElement;
        branch = branch.parentElement
      ) {
        for (let child = branch.nextElementSibling; child; child = child.nextElementSibling) {
          if (!child.clientHeight) continue;
          const bounds = child.getBoundingClientRect();
          if (
            bounds.bottom <= band.top ||
            bounds.top >= band.bottom ||
            bounds.right <= band.left ||
            bounds.left >= band.right
          )
            continue;
          if (child === results ? skipResults : child.matches(media) || child.querySelector(media)) continue;
          addHeader(child, glass);
          visible.add(child);
          if (!regionsByLayer.has(child)) regionsByLayer.set(child, []);
        }
      }
    }
    function addRegion(layer, panel) {
      const regions = regionsByLayer.get(layer) ?? [];
      if (!regions.includes(panel)) regions.push(panel);
      regionsByLayer.set(layer, regions);
    }
    const activePins = new Set(),
      activeHosts = new Set(),
      activeGlass = new Set(),
      matched = new Set();
    const editors = new Set();
    for (const body of document.querySelectorAll(editorSelector)) {
      if (
        body.closest(transcriptContent + ',.messages-scroll') &&
        !body.matches(questionSelector)
      )
        continue;
      const candidate = surfaceFor(body);
      const panel = usable(candidate) ? candidate : body;
      if (!usable(panel)) continue;
      visible.add(panel);
      editors.add(panel);
      const host = panel.closest(
        '.conversation-footer,[data-thread-scroll-footer],[data-role="composer"]',
      );
      if (host) visible.add(host);
    }
    function pair(layer, panel) {
      if (layer.contains(panel) || panel.contains(layer)) return;
      // A matching transcript still owns the footer when the app filters it.
      // Don't substitute a scrollable block inside one message.
      matched.add(panel);
      // A clipped transcript needs no blur behind its composer. Other
      // panels must keep their stock fill if the app owns the layer.
      const clipped = scrollMasks.get(layer.parentElement)?.composer === panel;
      if (!clipped && !canFilter(layer)) return;
      visible.add(layer);
      visible.add(panel);
      activeGlass.add(panel);
      if (!clipped) addRegion(layer, panel);
    }
    // A message viewport may have a sibling composer (compact, Dot, side
    // panels) or contain its own footer (Chat and Work). Never filter the editor.
    for (const scroll of document.querySelectorAll(messageViewports)) {
      if (!usable(scroll)) continue;
      const dot = scroll.matches(dotViewport);
      const transcript = dot
        ? null
        : scroll.querySelector(':scope > ' + transcriptLayer);
      const footer = dot
        ? null
        : [...scroll.children].find(
            (el) =>
              el !== transcript &&
              (el.matches('[data-thread-scroll-footer]') ||
                el.querySelector('[data-thread-scroll-footer],[data-composer-body]')),
          );
      const frame = scroll.closest('[data-app-shell-frame]');
      const bounds = scroll.getBoundingClientRect(),
        panels = [];
      for (const editor of editors) {
        if (frame && editor.closest('[data-app-shell-frame]') !== frame) continue;
        if (editor.contains(scroll) || !overlaps(bounds, editor.getBoundingClientRect())) continue;
        if (!sameConversation(scroll, editor)) continue;
        panels.push(editor);
      }
      const nested = !!footer || panels.some((el) => scroll.contains(el));
      if (!dot && !transcript && !panels.length) continue;
      visible.add(scroll);
      if (footer) visible.add(footer);
      let layer = scroll;
      // In Dot the viewport is stationary and the footer is a sibling.
      // Mask the viewport when possible, never a parent of an editor.
      if (dot && !nested) {
        const view = scroll.parentElement;
        if (
          view?.matches('.conversation-viewport') &&
          usable(view) &&
          !panels.some((panel) => view.contains(panel))
        )
          layer = view;
      }
      if (nested) {
        if (!transcript) continue;
        layer = transcript;
        // The app's thread host reads passage bounds immediately after
        // changing scrollTop. A scroll timeline still reports the previous
        // frame there. Keep native flow for the whole reading session.
        const nativeFlow = scroll.hasAttribute('data-mcp-app-scroll-host') &&
          layer.querySelector(':scope > [data-thread-user-message-navigation-content]');
        if (!nativeFlow && pin(scroll, layer, visible)) {
          activePins.add(scroll);
        } else {
          // Also used by renderers without scroll timelines.
          const content = performanceTweaks && nativeFlow ? nativeFlow : null;
          const composer = content && panels.find(p => footer?.contains(p) && p.matches(surfaceSelector));
          const context = { scroll, transcript, content, composer };
          // A native passage uses a separate anchor that must survive closing.
          if (content && masks.has(layer)) {
            context.sidebar = sizeForSidebar(
              scroll.hasAttribute('data-thread-native-reading-passage') ? null : frame, layer);
            if (context.sidebar) visible.add(context.sidebar.panel);
          }
          scrollMasks.set(scroll, context);
          if (!refreshMask(context)) continue;
          activeMasks.add(transcript);
        }
      } else if (!dot && transcript) activeHosts.add(scroll);
      visible.add(layer);
      viewLayers.set(scroll, layer);
      addHeader(layer);
      if (headersByLayer.has(layer) && !regionsByLayer.has(layer)) regionsByLayer.set(layer, []);
      for (const panel of panels) pair(layer, panel);
    }
    jumpVisibility.disconnect();
    for (const button of document.querySelectorAll(jumpSelector)) {
      if (!usable(button)) continue;
      const bounds = button.getBoundingClientRect();
      for (const [scroll, layer] of viewLayers) {
        if (layer.contains(button) || !sameConversation(scroll, button) ||
            scroll.closest('[data-app-shell-main-surface]') !==
              button.closest('[data-app-shell-main-surface]') ||
            !overlaps(bounds, scroll.getBoundingClientRect())) continue;
        pair(layer, button);
        jumpVisibility.observe(button, {
          attributes: true, attributeFilter: ['aria-hidden', 'class'],
        });
        break;
      }
    }
    for (const scroll of pinned.keys()) if (!activePins.has(scroll)) unpin(scroll);
    // A panel composer can be portaled to body with its own backdrop root.
    // Its ancestors no longer lead to the content underneath. Match the
    // visible stationary pane by intersection. An embedded detail panel
    // can provide its own viewport without either tab wrapper.
    floatingTargets.clear();
    floatingPairs.clear();
    floatingOverlaps.length = 0;
    panes = null;
    for (const editor of editors) {
      if (matched.has(editor)) continue;
      const host = editor.closest(floatingHost);
      if (host) {
        panes ??= [...document.querySelectorAll(
          '[data-app-shell-pane-content-viewport],[data-app-shell-tab-panel-controller],' +
            detailPanel,
        )].filter(pane => !pane.closest('[aria-hidden="true"]') && usable(pane) &&
          !pane.closest(floatingHost) && canFilter(pane));
        if (panes.length) {
          const hits = panelsUnder(editor);
          for (const layer of hits) pair(layer, editor);
          floatingPairs.set(editor, hits);
          followFloating(editor, host);
        }
      }
      if (!matched.has(editor)) otherSurfaces(editor, pair);
    }
    syncGlass(activeHosts, fixedHosts, 'data-aero-glass-viewport');
    syncGlass(activeGlass, frosted, 'data-aero-stationary-glass');
    const dialogs = new Set();
    let share, overlay;
    const nextSummaries = new Map();
    const pickers = modelPickers();
    // Some pickers expose a group instead of a menu. Mark the painted outer surface.
    if (solidMenu) syncGlass(pickers, solidPickers, 'data-aero-opaque-picker');
    const popups = solidMenu ? new Set() : new Set(pickers);
    const menus = new Set(
      [
        ...pickers,
        ...document.querySelectorAll(
          '[role="menu"], [data-menu-overlay-surface],' +
            ' .unified-search-dialog[role="dialog"] [cmdk-root][role="presentation"],' +
            movingPanel + ',' +
            ' [data-radix-popper-content-wrapper] > ' +
            '[data-interactive]:has([data-document-preview-frame]),' +
            ' ' + dialogSelector + ',' + paintedPopover,
        ),
      ].filter((menu) => {
        if (clippedMenus.has(menu) || menu.matches(emptyMenu)) return false;
        // A stock tooltip may already carry the app’s menu overlay attribute.
        if (menu.matches(tooltipSurface) || menu.matches(searchDialog)) return false;
        if (solidMenu && menu.matches(solidMenu)) return false;
        const summary = menu.matches(movingPanel);
        if (summary && menu.closest('[data-state="closed"],[hidden],[inert]')) return false;
        const r = menu.getBoundingClientRect(),
          s = getComputedStyle(menu);
        if (!r.width || !r.height || s.visibility !== 'visible' || s.display === 'none') {
          // Popper can mount hidden and reveal by changing only an inline style.
          if (summary) {
            nextSummaries.set(menu, null);
            visible.add(menu);
          }
          return false;
        }
        if (menu.dataset.state === 'closed' || menu.closest(inactivePage + ',[inert]')) return false;
        // The dialog owns the shell even before its title arrives or while
        // it contains a menu. Keep dedicated share and viewer paths separate.
        if (menu.matches(dialogSelector)) {
          if (menu.getAttribute('aria-hidden') === 'true' ||
              menu.querySelector('[data-image-viewer-canvas],[data-stripe-checkout-dialog]')) return false;
          if (menu.matches('.codex-dialog[role="dialog"]') &&
              (menu.querySelector('[data-share-dialog-suggestions-boundary]') ||
               /^shar(e|ing)\b/i.test(menu.querySelector('h1,h2,h3,[role=heading]')?.textContent.trim() ?? ''))) {
            const dim = menu.parentElement.querySelector(':scope > .codex-dialog-overlay');
            if (dim) {
              share = menu;
              overlay = dim;
              return false;
            }
          }
          dialogs.add(menu);
          return true;
        }
        if (menu.matches('[role="menu"]') && menu.parentElement?.matches(paintedPopover)) return false;
        if ((menu.getAttribute('role') !== 'menu' && !menu.matches(paintedPopover) &&
             menu.querySelector('[role="menu"]')) ||
            menu.parentElement?.closest('[data-menu-overlay-surface][role="menu"]')) return false;
        if (menu.matches(contextMenu) || menu.matches(paintedPopover)) popups.add(menu);
        return true;
      }),
    );
    // An inline !important filter would otherwise override the modal focus rule
    // while the menu that opened the dialog is still closing.
    const hasModal = dialogs.size > 0 || !!overlay;
    if (hasModal !== modalOpen) {
      modalOpen = hasModal;
      if (modalOpen) {
        clearFrameBlur();
        retractMenus();
      } else {
        schedule(); // Retry after stale dialog markers have been removed.
      }
    }
    identifySidebarShields(menus);
    for (const menu of sidebarShields) popups.add(menu);
    // Every portaled dropdown paints over the finished frame. Its trigger
    // can belong to a contextual sidebar, a composer or a new panel entirely.
    // syncFrameBlur keeps inline, native and prefiltered cases on the layer path.
    framePopups = popups;
    syncFrameBlur();
    // A floating chat can itself be a body portal. The plate, chat content
    // and overhanging notice are separate siblings outside the frame image.
    // Only blur the siblings actually covered by the popup.
    floatingLayers.clear();
    if (!hasModal && popups.size) for (const editor of editors) {
      const host = editor.closest(floatingHost);
      if (!host) continue;
      const layer = editor.closest(floatingContent) ?? editor;
      if (floatingLayers.has(layer) || !usable(layer) || !canFilter(layer)) continue;
      floatingLayers.add(layer);
      if (!floatingTargets.has(host)) followFloating(layer, host);
    }
    const coveredByFloating = (surface, menu) => floatingLayers.size &&
      regionsByLayer.get(surface.closest(floatingContent))?.includes(menu);
    followPopups(popups);
    const popupSurfaces = popups.size
      ? [...editors, ...document.querySelectorAll('[data-aero-conversation-header]')]
      : [];
    const toolbarMenuSelector =
      '[data-radix-menubar-content][aria-labelledby^="application-menu-trigger-"]';
    let plainComposerBodies;
    const layers = menus.size
      ? document.querySelectorAll(
          '.app-shell-left-panel,[data-app-shell-main-surface],' +
            '[data-app-shell-surface-backing],.sidebar-resize-handle-line,' +
            'header[data-app-shell-titlebar],[data-plugin-contextual-sidebar],[data-codex-composer-root],' +
            composerNotice,
        )
      : [];
    const composerOwners = [...layers].filter(
      (e) => e.matches('[data-codex-composer-root]') && e.clientHeight,
    );
    // ChatGPT can reuse the form without the Work/Codex wrapper. Reuse
    // visible editors already collected for overlap instead of rescanning.
    if (menus.size) for (const editor of editors) {
      const form = editor.closest('form[data-composer-placement]');
      if (form && !form.closest('[data-codex-composer-root]') && !composerOwners.includes(form))
        composerOwners.push(form);
    }
    for (const old of styledMenus)
      if (!menus.has(old)) {
        old.removeAttribute('data-aero-glass-menu');
        old.removeAttribute('data-aero-glass-dialog');
        old.removeAttribute('data-aero-composer-menu');
        old.removeAttribute('data-aero-toolbar-shield');
        styledMenus.delete(old);
      }
    for (const menu of menus) {
      if (!styledMenus.has(menu)) {
        menu.setAttribute('data-aero-glass-menu', '');
        styledMenus.add(menu);
      }
      menu.toggleAttribute('data-aero-glass-dialog', dialogs.has(menu));
      visible.add(menu);
      const box = menu.getBoundingClientRect();
      const summary = menu.matches(movingPanel) ? { key: summaryKey(box), bounds: [] } : null;
      if (summary) nextSummaries.set(menu, summary);
      const picker = pickers.has(menu);
      const labels = (menu.getAttribute('aria-labelledby') ?? '').split(/\s+/);
      const fromComposer =
        labels.some((id) => document.getElementById(id)?.closest('[data-codex-composer-root],form[data-composer-placement]')) ||
        composerOwners.some((e) =>
          [...e.querySelectorAll('[aria-controls]')].some(
            (t) => t.getAttribute('aria-controls') === menu.id && menu.id,
          ),
        );
      const overlapsComposer =
        menu.getAttribute('role') === 'menu' &&
        composerOwners.some((e) => {
          const r = e.getBoundingClientRect();
          return (
            box.right > r.left && box.left < r.right && box.bottom > r.top && box.top < r.bottom
          );
        });
      menu.toggleAttribute('data-aero-composer-menu', !!(picker || fromComposer || overlapsComposer));
      const submenuTrigger = document.getElementById(menu.getAttribute('aria-labelledby') ?? '');
      const toolbarMenu =
        menu.matches(toolbarMenuSelector) || submenuTrigger?.closest(toolbarMenuSelector);
      menu.toggleAttribute(
        'data-aero-toolbar-shield',
        !!toolbarMenu || menu.matches('.bg-codex-application-menu'),
      );
      const onFrame = frameBlur?.panels.includes(menu);
      // Resolve the outer image first. A floating chat may be inside a
      // composited pane or in a separate portal, even for the same menu.
      let composite, behind;
      if (!onFrame && popups.has(menu) && !menu.hasAttribute('data-aero-toolbar-shield')) {
        behind = [];
        for (const surface of popupSurfaces) {
          if (surface.contains(menu) || menu.contains(surface)) continue;
          if (!overlaps(surface.getBoundingClientRect(), box)) continue;
          composite = popupLayer(surface, menu, box);
          if (composite) break;
          behind.push(surface);
        }
      }
      if (popups.has(menu) && !menu.closest('[data-native-menu-surface]')) {
        const owner = onFrame ? frameBlur.frame : composite;
        for (const layer of floatingLayers) {
          if (owner && (owner.contains(layer) || layer.contains(owner))) continue;
          if (layer.contains(menu) || menu.contains(layer)) continue;
          const hit = overlaps(box, layer.getBoundingClientRect());
          floatingOverlaps.push([layer, menu, hit]);
          if (summary) summary.bounds.push([layer, hit]);
          if (hit) {
            addRegion(layer, menu);
            visible.add(layer);
          }
        }
      }
      if (onFrame) continue;
      if (menu.hasAttribute('data-aero-toolbar-shield'))
        addToolbarLabels(menu, box, visible, addRegion);
      if (toolbarMenu) {
        for (const trigger of document.querySelectorAll('[id^="application-menu-trigger-"]')) {
          if (trigger.contains(menu) || !trigger.getClientRects().length) continue;
          const label = document.createRange();
          label.selectNodeContents(trigger);
          const r = label.getBoundingClientRect();
          if (summary) summary.bounds.push([label, overlaps(box, r)]);
          if (
            r.width &&
            r.height &&
            box.right > r.left &&
            box.left < r.right &&
            box.bottom > r.top &&
            box.top < r.bottom
          ) {
            addRegion(trigger, menu);
            visible.add(trigger);
          }
        }
      }
      if (composite) {
        addRegion(composite, menu);
        visible.add(composite);
      } else if (behind) {
        for (const surface of behind) {
          if (coveredByFloating(surface, menu) || surface.closest('[data-codex-composer-root]')) continue;
          addRegion(surface, menu);
        }
      }
      // Any application menu or submenu can cross a plain ChatGPT
      // composer. Use the actual overlap, independent of the trigger ID.
      if (menu.hasAttribute('data-aero-toolbar-shield')) {
        plainComposerBodies ??= document.querySelectorAll(
          '[data-app-shell-main-surface] [data-composer-body]',
        );
        for (const body of plainComposerBodies) {
          if (body.contains(menu) || menu.contains(body) || body.closest('[data-codex-composer-root]') ||
              coveredByFloating(body, menu)) continue;
          const r = body.getBoundingClientRect();
          if (r.width && r.height && box.right > r.left && box.left < r.right &&
              box.bottom > r.top && box.top < r.bottom) {
            addRegion(body, menu);
            visible.add(body);
          }
        }
      }
      for (const base of layers) {
        // The app can draw the title, controls and divider in a separate portal.
        if (composite && (!base.matches('header[data-app-shell-titlebar]') || composite.contains(base)))
          continue;
        if (base.contains(menu) || menu.contains(base)) continue;
        if (coveredByFloating(base, menu)) continue;
        // A main surface containing any chat takes the scroller path below.
        // Its separate navigation column still needs a fallback of its own.
        if (base.matches('[data-plugin-contextual-sidebar]') &&
            regionsByLayer.get(base.closest('[data-app-shell-main-surface]'))?.includes(menu)) continue;
        // Main and side chats can share a surface. A popup may cover both.
        const scrollers = [...base.querySelectorAll('.thread-scroll-container')].filter(
          (s) => s.clientHeight,
        );
        for (const scroller of scrollers.length ? scrollers : [null]) {
          if (scroller && coveredByFloating(scroller, menu)) continue;
          const target = scroller ?? base;
          const hit = overlaps(box, target.getBoundingClientRect());
          if (summary) summary.bounds.push([target, hit]);
          if (!hit) continue;
          const layer =
            viewLayers.get(scroller) ??
            scroller?.querySelector(':scope > ' + transcriptLayer) ??
            base;
          if (layer.contains(menu) || !canFilter(layer)) continue;
          addRegion(layer, menu);
          visible.add(layer);
        }
      }
    }
    // The selection bar is a separate portal, outside the frame image blurred
    // by a sidebar preview. Cut only the preview's rounded footprint out of it.
    for (const [bar, state] of nextSummaries) {
      if (!state || !bar.matches(selectionBar) || modalOpen) continue;
      for (const [preview, peer] of nextSummaries) {
        if (!peer || !preview.matches(sidebarPreview) || bar.contains(preview)) continue;
        const hit = overlaps(bar.getBoundingClientRect(), preview.getBoundingClientRect());
        state.bounds.push([preview, hit]);
        peer.bounds.push([bar, hit]);
        if (hit) addRegion(bar, preview);
      }
    }
    followSummaries(nextSummaries);
    for (const error of document.querySelectorAll(
      '[class~="group/realtime-voice-thread"] .absolute.inset-0.z-30.bg-surface:has(> ' +
        '.text-center h2)',
    )) {
      if (!error.clientHeight || getComputedStyle(error).visibility !== 'visible') continue;
      const main = error.closest('[data-app-shell-main-surface]');
      if (!main) continue;
      visible.add(error);
      const bounds = error.getBoundingClientRect();
      for (const layer of main.querySelectorAll(
        '.thread-scroll-container > ' + transcriptLayer + ',[data-codex-composer-root]',
      )) {
        if (layer.contains(error) || error.contains(layer) || !layer.clientHeight) continue;
        const r = layer.getBoundingClientRect();
        if (
          r.left < bounds.right &&
          r.right > bounds.left &&
          r.top < bounds.bottom &&
          r.bottom > bounds.top
        ) {
          addRegion(layer, error);
          visible.add(layer);
        }
      }
    }
    // Keep dialog discovery out of root :has() rules. Otherwise even a recycled
    // chat row can invalidate unrelated descendants throughout the frame.
    const frames = hasModal && !overlay
      ? document.querySelectorAll('[data-app-shell-frame]:not(:has([data-aero-glass-dialog]))')
      : [];
    syncGlass(new Set(frames), modalFrames, 'data-aero-modal-focus');
    if (shareOverlay && shareOverlay !== overlay) {
      shareOverlay.removeAttribute('data-aero-share-overlay');
      shareOverlay = null;
    }
    const underlay = new Set();
    if (overlay) {
      shareOverlay = overlay;
      overlay.setAttribute('data-aero-share-overlay', '');
      const sources = document.querySelectorAll(
        '.app-shell-left-panel,header[data-app-shell-titlebar],' +
          '[role="menubar"],.thread-scroll-container > ' + transcriptLayer + ',' +
          '[data-codex-composer-root],' + composerNotice + ',' +
          '[data-app-shell-surface-backing],' +
          jumpSelector,
      );
      const frame = [...document.querySelectorAll('[data-app-shell-frame]')].find((e) => {
        const b = e.getBoundingClientRect();
        return (
          e.clientHeight &&
          !e.contains(share) &&
          !e.contains(overlay) &&
          Math.abs(b.top) < 1 &&
          Math.abs(b.left) < 1
        );
      });
      const candidates = frame
        ? [frame]
        : [...sources].filter((e) => e.clientHeight && !e.contains(share) && !share.contains(e));
      for (const e of candidates)
        if (!candidates.some((parent) => parent !== e && parent.contains(e))) underlay.add(e);
    }
    for (const e of shareUnderlay)
      if (!underlay.has(e)) {
        e.removeAttribute('data-aero-share-underlay');
        shareUnderlay.delete(e);
      }
    for (const e of underlay) {
      if (!shareUnderlay.has(e)) {
        e.setAttribute('data-aero-share-underlay', '');
        shareUnderlay.add(e);
      }
      regionsByLayer.delete(e);
    }
    for (const transcript of masks.keys())
      if (!activeMasks.has(transcript)) restoreMask(transcript);
    // Menus, headers and stationary controls can all contribute regions.
    // Check ownership once more before installing any layer's filter.
    for (const [layer, panels] of regionsByLayer)
      if (canFilter(layer)) applyFilter(layer, panels, headersByLayer.get(layer));
    for (const e of filtered.keys()) if (!regionsByLayer.has(e)) removeFilter(e);
    for (const old of tracked)
      if (!visible.has(old)) {
        sizes.unobserve(old);
        tracked.delete(old);
      }
    for (const e of visible)
      if (!tracked.has(e)) {
        sizes.observe(e);
        tracked.add(e);
      }
  }
  function schedule() {
    if (!queued) queued = requestAnimationFrame(update);
  }
  function onScroll(e) {
    const pinState = pinned.get(e.target);
    if (pinState?.motion) positionExpansion(e.target, pinState);
    const page = pageLayers.get(e.target);
    if (page) {
      if (page.skip) return;
      const { header, layer } = page;
      const state = filtered.get(layer);
      const overlaps = layer.getBoundingClientRect().top < header.getBoundingClientRect().bottom;
      if (overlaps !== Boolean(state?.header)) schedule();
      else if (overlaps) syncHeader(state, layer, state.header);
      return;
    }
    if (
      !(e.target instanceof Element) ||
      !e.target.matches(messageViewports + ',[data-aero-space-header-scroll]')
    )
      return;
    if (viewLayers.has(e.target) && !scrollMasks.has(e.target)) return;
    const context = scrollMasks.get(e.target);
    if (context && queued === rowLayout) return; // update() also positions the mask.
    if (context && e.isTrusted) {
      const state = filtered.get(context.transcript);
      if (state) applyFilter(context.transcript, state.panels, state.header);
      refreshMask(context);
      return;
    }
    if (context) refreshMask(context);
    schedule();
  }
  const viewportWidths = new WeakMap();
  const sizes = new ResizeObserver((entries) => {
    if (summaries.size && entries.every(({ target }) => summaries.has(target))) {
      trackMotion();
      return;
    }
    for (const [scroll, state] of pinned) resizePin(scroll, state);
    if (viewLayers.size === 1) {
      const [scroll, layer] = viewLayers.entries().next().value;
      const glass = filtered.get(layer);
      const width = scroll.clientWidth;
      const previous = viewportWidths.get(scroll);
      viewportWidths.set(scroll, width);
      const context = scrollMasks.get(scroll);
      // Neither end of the slide necessarily changes a shell attribute.
      const sidebar = context?.sidebar;
      if (sidebar && (sidebarWidth(sidebar.frame, sidebar.panel) === sidebar.end ||
          scroll.hasAttribute('data-thread-native-reading-passage'))) {
        clearTimeout(resizeTimer);
        return schedule();
      }
      const single = glass && scroll.clientHeight && filtered.size === 1 &&
        !styledMenus.size && !clippedMenus.size && !popupTargets.size;
      // Streaming can grow the pinned content without moving the glass.
      // resizePin already updated its range. Keep mixed resize batches and
      // any pending structural updates on the normal path.
      if (single && previous === width && width && pinned.get(scroll)?.layer === layer &&
          entries.every(({ target }) => target.parentElement === layer)) return;
      // Sidebar motion resizes the viewport without changing its surfaces.
      // Reposition their glass before paint, then rediscover once at rest.
      if (single && previous && width && previous !== width && !queued &&
          (pinned.has(scroll) || fixedHosts.has(scroll) || context?.content)) {
        if (context) refreshMask(context);
        const pinState = pinned.get(scroll);
        if (!clipExpansion(scroll, pinState, glass)) {
          if (pinState?.motion) {
            endExpansion(pinState);
            resizePin(scroll, pinState);
          }
          applyFilter(layer, glass.panels, glass.header);
        }
        clearTimeout(resizeTimer);
        resizeTimer = setTimeout(schedule, 80);
        return;
      }
    }
    for (const context of scrollMasks.values()) refreshMask(context);
    schedule();
  });
  const changes = new SurfaceObserver((records) => {
    if (translucentToasts && records.some(r => r.target === document.body && r.type === 'childList' &&
        [...r.addedNodes, ...r.removedNodes].some(n => n.matches?.('.codex-toast-area'))))
      watchToastPortals();
    if (records.every(r => r.attributeName === 'data-app-shell-page-sidebar' ||
        r.attributeName === 'data-app-shell-sidebar-open')) {
      if (performanceTweaks && scrollMasks.size) {
        // The first animated width can land in the same frame as the toggle.
        // Size the existing track now to avoid wrapping once at that width
        // and again on the next animation frame. Leave discovery batched.
        if (records.some(r => r.attributeName === 'data-app-shell-sidebar-open')) {
          for (const { scroll, transcript, content } of scrollMasks.values())
            if (content && masks.has(transcript) && !scroll.hasAttribute('data-thread-native-reading-passage'))
              sizeForSidebar(scroll.closest('[data-app-shell-frame]'), transcript);
        }
        schedule();
      }
      for (const [scroll, state] of pinned)
        if (state.motion && !expanding(scroll)) schedule();
      return;
    }
    if (records.every(r => r.attributeName === 'aria-hidden' &&
        !r.target.hasAttribute('data-app-shell-tab-panel-controller') && !r.target.matches(dialogSelector))) return;
    if (records.every(labelTextOnly)) return;
    if (scrollMasks.size && records.every(inMessageContent)) {
      if (!queued) {
        queued = rowLayout;
        rowLayout.observe(document.documentElement);
      }
      return;
    }
    if (records.every(toolbarOnly)) {
      queueBar();
      return;
    }
    if (switchedMenu()) barTick();
    schedule();
  }, true);
  const watchedAttributes = [
    'data-app-shell-active-page',
    'data-app-shell-page-sidebar',
    'data-app-shell-sidebar-open',
    'data-codex-composer-request-navigation',
    'data-question-for-user',
    'hidden',
    'inert',
    'data-composer-expanded',
    'aria-expanded',
    'data-state',
    'data-menu-overlay-surface',
    'aria-modal',
    'aria-hidden',
    'open',
    'role',
    'data-slot',
    'data-modal-scroll',
    'data-aero-sidebar-overflow',
    'data-aero-space-sticky-header',
    'data-model-picker-view',
    'data-has-composer-surface',
    'data-composer-surface-variant',
    'data-aero-floating-frame',
  ];
  changes.observe(document.body, {
    childList: true,
    subtree: true,
    attributes: true,
    attributeFilter: watchedAttributes,
  });
  function finishLayout(event) {
    // A CSS transition may stop at a collapsed rail instead of zero. Only
    // release the closing panel's track. A reversal can already be opening.
    if (event.propertyName === 'width' && event.target.matches?.('.app-shell-left-panel')) {
      for (const { sidebar, transcript } of scrollMasks.values()) {
        if (sidebar?.panel === event.target && sidebar.end === 0 &&
            sidebar.frame.dataset.appShellSidebarOpen === 'false')
          sizeForSidebar(null, transcript);
      }
    }
    if (framePopups.has(event.target)) return schedule();
    if (event.target.closest?.(jumpSelector)) return;
    if (
      event.target instanceof Element &&
      event.target.closest(
        '[data-model-picker-view],[data-aero-composer-menu],' + questionSelector +
          ',[data-thread-scroll-footer],[data-aero-stationary-glass],.conversation-footer,' +
          floatingHost + ',[data-codex-composer-root]',
      )
    )
      schedule();
  }
  document.addEventListener('toggle', previewToggle, true);
  document.addEventListener('contextmenu', sidebarGesture, true);
  document.addEventListener('pointerdown', sidebarGesture, true);
  document.addEventListener('transitionend', finishLayout, true);
  document.addEventListener('animationend', finishLayout, true);
  document.addEventListener('scroll', onScroll, true);
  document.addEventListener('scrollend', rememberReadingPosition, true);
  function stop() {
    if (translucentToasts) {
      document.removeEventListener('transitionrun', toastMotion, true);
      document.removeEventListener('animationstart', toastMotion, true);
      toastPortals.disconnect();
      toastChanges.disconnect();
      toastSizes.disconnect();
      cancelAnimationFrame(toastFrame);
      toasts.clear();
    }
    clearTimeout(resizeTimer);
    if (queued === rowLayout) rowLayout.disconnect();
    else cancelAnimationFrame(queued);
    disposeBar();
    clearFrameBlur();
    syncGlass(new Set(), solidPickers, 'data-aero-opaque-picker');
    followSummaries(new Map());
    popupPositions.disconnect();
    cancelAnimationFrame(floatingFrame);
    floatingTargets.clear();
    floatingPairs.clear();
    floatingOverlaps.length = 0;
    floatingLayers.clear();
    panes = null;
    jumpVisibility.disconnect();
    popupTargets.clear();
    framePopups.clear();
    pageLayers.clear();
    sizes.disconnect();
    changes.disconnect();
    document.removeEventListener('toggle', previewToggle, true);
    document.removeEventListener('contextmenu', sidebarGesture, true);
    document.removeEventListener('pointerdown', sidebarGesture, true);
    document.removeEventListener('transitionend', finishLayout, true);
    document.removeEventListener('animationend', finishLayout, true);
    document.removeEventListener('scroll', onScroll, true);
    document.removeEventListener('scrollend', rememberReadingPosition, true);
    for (const scroll of pinned.keys()) unpin(scroll);
    syncGlass(new Set(), fixedHosts, 'data-aero-glass-viewport');
    syncGlass(new Set(), frosted, 'data-aero-stationary-glass');
    glassStyle.remove();
    viewLayers.clear();
    scrollMasks.clear();
    for (const layer of filtered.keys()) removeFilter(layer);
    for (const transcript of masks.keys()) restoreMask(transcript);
    for (const menu of styledMenus) {
      menu.removeAttribute('data-aero-glass-menu');
      menu.removeAttribute('data-aero-glass-dialog');
      menu.removeAttribute('data-aero-composer-menu');
      menu.removeAttribute('data-aero-toolbar-shield');
    }
    syncGlass(new Set(), modalFrames, 'data-aero-modal-focus');
    shareOverlay?.removeAttribute('data-aero-share-overlay');
    for (const layer of shareUnderlay) layer.removeAttribute('data-aero-share-underlay');
    svg.remove();
  }
  try {
    update();
    if (translucentToasts) {
      document.addEventListener('transitionrun', toastMotion, true);
      document.addEventListener('animationstart', toastMotion, true);
      watchToastPortals();
    }
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

// Each number is opacity in percent.
// The stock frame covers the entire window. Its rounded surface sits on top.
function installTransparencyPreset(root, [preset, chrome, chat]) {
  const [edge, body] = preset === 'custom' ? [chrome, chat]
    : preset === 'low' ? [30, 92]
    : preset === 'balanced' ? [10, 50]
    : [0, 0];

  // body = edge + (100 - edge) * backing / 100. A lighter chat needs
  // a transparent frame and an outside-only fill around the stock surface.
  const exterior = edge > body;
  const backing = exterior ? body : edge === 100 ? 0 : 100 * (body - edge) / (100 - edge);
  const props = [
    ['--aero-chrome-tint', edge],
    ['--aero-chat-tint', body],
    ['--aero-backing-tint', backing],
  ];
  for (const [key, value] of props) root.style.setProperty(key, value + '%');
  if (preset !== 'full') root.setAttribute('data-aero-readability', 'semi');
  if (exterior) root.setAttribute('data-aero-exterior-tint', '');

  return {
    stop() {
      root.removeAttribute('data-aero-readability');
      root.removeAttribute('data-aero-exterior-tint');
      for (const [key] of props) root.style.removeProperty(key);
    },
  };
}

function installSurfaceMarkers(surfaces) {
  const root = document.documentElement;
  const overlay = 'data-menu-overlay-surface';
  const sidebar = '.app-shell-left-panel';
  const owned = new Map();
  const marked = new Map();
  // A [class*=...] ancestor paired with a wildcard or another class attribute
  // makes Chromium reconsider the entire subtree on unrelated class changes.
  // Track just the component roots, including class changes on recycled nodes.
  const components = new Map([
    ['data-aero-greeting', '[class*="GreetingRegion-"]'],
    ['data-aero-clearance', '[class*="clearance-"]'],
    ['data-aero-transcript-backdrop', '[class*="transcriptBackdrop-"]'],
  ]);
  const floatingChats = new Set();
  const componentSelector = [...components.values(), floatingContent].join(',');
  // Track page-wide states here, never with :has() on the root, frame or
  // workspace. Chromium keeps an element marked as affected by :has() for its
  // lifetime, even after the rule is gone. Later changes inside it can then
  // restyle the whole page until the window reloads.
  const pageStates = new Map([
    ['data-aero-search-open', '.unified-search-dialog[data-state="open"]'],
    ['data-aero-pets-open', petsTab],
    ['data-aero-dot-open', '[data-app-shell-main-surface] ' + dotSelector],
    ['data-aero-dot-portrait-open', '[data-app-shell-frame] [data-aero-dot-portrait]'],
    ['data-aero-project-picker-open',
      '[data-chatgpt-project-picker]:is([aria-expanded="true"],[data-state="open"])'],
    ['data-aero-profile-open', '[data-app-shell-workspace] [data-profile-scroll]'],
    ['data-aero-panel-composer-focus', panelComposer + ':focus-within'],
  ]);
  const branches = new Set([root]);
  const changed = new Set();
  let frame = 0;

  function syncComponents() {
    for (const branch of branches) {
      if (!branch.isConnected || hasQueuedAncestor(branch, branches)) continue;
      changed.add(branch);
      for (const node of branch.querySelectorAll(componentSelector)) changed.add(node);
    }
    branches.clear();
    for (const [name, selector] of components) {
      const next = new Set(marked.get(name));
      for (const node of next)
        if (!node.isConnected || !node.matches(selector)) next.delete(node);
      for (const node of changed) {
        if (node.isConnected && node.matches(selector)) next.add(node);
      }
      mark(name, next);
    }
    // The banner and painted plate are siblings of the floating chat.
    // The collision obstacle and tab wrappers are optional. Follow the
    // shared section from its content, including when the app reparents it.
    for (const node of floatingChats)
      if (!node.isConnected || !node.hasAttribute('data-floating-chat-surface')) floatingChats.delete(node);
    for (const node of changed)
      if (node.isConnected && node.hasAttribute('data-floating-chat-surface')) floatingChats.add(node);
    mark('data-aero-floating-frame', new Set([...floatingChats].map(node =>
      node.closest('section:is([role="region"],[role="dialog"])')).filter(Boolean)));
    changed.clear();
  }

  function register(name, elements, markExisting = false) {
    const previous = owned.get(name) ?? new Map();
    for (const [element, ownsOverlay] of previous) {
      if (elements.has(element)) continue;
      element.removeAttribute(name);
      if (ownsOverlay) element.removeAttribute(overlay);
      previous.delete(element);
    }
    for (const element of elements) {
      if (previous.has(element)) continue;
      const ownsOverlay = !element.hasAttribute(overlay);
      if (!ownsOverlay && !markExisting) continue;
      element.setAttribute(name, '');
      if (ownsOverlay) element.setAttribute(overlay, '');
      previous.set(element, ownsOverlay);
    }
    owned.set(name, previous);
  }

  function mark(name, elements) {
    for (const element of marked.get(name) ?? []) {
      if (!elements.has(element)) element.removeAttribute(name);
    }
    for (const element of elements)
      if (!element.hasAttribute(name)) element.setAttribute(name, '');
    marked.set(name, elements);
  }

  function select(selector, predicate) {
    return new Set([...document.querySelectorAll(selector)].filter(predicate));
  }

  function update() {
    frame = 0;
    syncComponents();
    const glass = !root.classList.contains('electron-opaque');
    // An inactive tab may still contain every control. These flags only
    // need the page's active state, so avoid forcing layout to read height.
    for (const [name, selector] of pageStates)
      root.toggleAttribute(name, !!visibleSurface(document, selector, false));
    for (const [sheet, selector] of surfaces) {
      const media = document.querySelector(selector) ? 'all' : 'not all';
      if (sheet.media !== media) sheet.media = media;
    }
    const openGlass = (element) => glass && element.dataset.state === 'open';
    register(
      'data-aero-space-blur-registered',
      select('[data-aero-space-notifications]', openGlass),
    );

    const recentsMenus = new Set();
    const sidebarMenus = select(
      '[role="menu"],[role="dialog"][class*="slide-from-left-"]',
      (element) => {
        let trigger = document.getElementById(element.getAttribute('aria-labelledby') ?? '');
        if (!trigger?.closest(sidebar)) {
          if (!element.id) return false;
          trigger = document.querySelector(
            sidebar + ' :is(button,[role="button"])[aria-controls~="' + CSS.escape(element.id) + '"]',
          );
        }
        if (trigger?.closest('[data-sidebar-chatgpt-conversation-key]')) recentsMenus.add(element);
        return !!trigger;
      },
    );
    // Radix mounts submenus in separate portals. Follow only links from this row.
    for (const menu of recentsMenus) {
      for (const item of menu.querySelectorAll('[role="menuitem"][aria-controls]')) {
        const child = document.getElementById(item.getAttribute('aria-controls'));
        if (child?.matches('[role="menu"][data-compact]')) recentsMenus.add(child);
      }
    }
    mark('data-aero-recents-menu', recentsMenus);
    mark('data-aero-sidebar-menu', sidebarMenus);
    register(
      'data-aero-sidebar-overflow',
      new Set(
        [...sidebarMenus].filter(
          (element) =>
            element.className.includes('slide-from-left-') && element.dataset.state === 'open',
        ),
      ),
      true, // Keep the app's overlay marker and still honor opaque menus.
    );

    register(
      'data-aero-guide-coachmark',
      select(coachmark, (element) =>
        !element.hidden && element.getAttribute('aria-hidden') !== 'true' && element.clientHeight,
      ),
    );

    const usagePattern =
      /\bout of usage\b|\bhit your usage limit\b|\breached your usage limit\b|\busage limit reached\b/i;
    const warnings = select(
      '[data-thread-scroll-footer] :is(aside,[role="alert"],[data-composer-rail-item]),' +
        '[data-app-shell-main-surface] [role="alert"]',
      (element) =>
        element.clientHeight &&
        getComputedStyle(element).visibility === 'visible' &&
        usagePattern.test(element.textContent.slice(0, 420)),
    );
    register(
      'data-aero-usage-overlay',
      new Set(
        [...warnings].map(
          (element) =>
            element.closest('aside') ?? element.closest('[data-composer-rail-item]') ?? element,
        ),
      ),
    );
  }

  // Moving focus changes no attribute, so the observer cannot see it.
  function focusMoved(event) {
    const target = event.type === 'focusin' ? event.target : event.relatedTarget;
    root.toggleAttribute('data-aero-panel-composer-focus', !!target?.closest?.(panelComposer));
  }

  const observer = new SurfaceObserver((records) => {
    for (const record of records) {
      if (record.attributeName === 'class' || record.attributeName === 'data-floating-chat-surface')
        changed.add(record.target);
      for (const node of record.addedNodes)
        if (node.nodeType === Node.ELEMENT_NODE) branches.add(node);
    }
    if (!frame) frame = requestAnimationFrame(update);
  });
  function stop() {
    observer.disconnect();
    cancelAnimationFrame(frame);
    document.removeEventListener('focusin', focusMoved);
    document.removeEventListener('focusout', focusMoved);
    for (const name of pageStates.keys()) root.removeAttribute(name);
    for (const name of owned.keys()) register(name, new Set());
    for (const name of marked.keys()) mark(name, new Set());
    floatingChats.clear();
  }
  try {
    document.addEventListener('focusin', focusMoved);
    document.addEventListener('focusout', focusMoved);
    observer.observe(root, {
      subtree: true,
      childList: true,
      characterData: true,
      attributes: true,
      attributeFilter: [
        'aria-controls',
        'aria-labelledby',
        'aria-hidden',
        'data-state',
        'hidden',
        'class',
        'data-aero-space-notifications',
        'data-app-shell-active-page',
        'data-settings-panel', 'data-orbit-profile-trigger', 'data-control-group', 'aria-label', 'role',
        'aria-current', 'aria-expanded', 'data-aero-dot-portrait', 'data-floating', 'data-floating-chat-surface',
      ],
    });
    update();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

function installNativeTooltipSuppression() {
  let owner;
  let title;

  function restore() {
    if (owner?.getAttribute('title') === '') owner.setAttribute('title', title);
    owner = undefined;
    title = undefined;
  }

  function onPointerOver(event) {
    const next = event.target instanceof Element ? event.target.closest('[title]') : null;
    if (next === owner) return;
    restore();
    if (!(next instanceof HTMLElement) || !next.title) return;
    owner = next;
    title = next.title;
    // An empty title also suppresses titles inherited from ancestors.
    owner.title = '';
  }

  function onPointerOut({ relatedTarget }) {
    if (owner && !(relatedTarget instanceof Node && owner.contains(relatedTarget))) restore();
  }

  document.addEventListener('pointerover', onPointerOver, true);
  document.addEventListener('pointerout', onPointerOut, true);
  return {
    stop() {
      document.removeEventListener('pointerover', onPointerOver, true);
      document.removeEventListener('pointerout', onPointerOut, true);
      restore();
    },
  };
}

// Track overlapping submenus independently of the top-level toolbar.
function installSubmenuOverlap() {
  const ns = 'http://www.w3.org/2000/svg';
  const svg = document.createElementNS(ns, 'svg');
  svg.style.cssText = 'position:absolute;width:0;height:0;pointer-events:none';
  document.body.append(svg);
  const states = new Map();
  let next = 0,
    queued = 0;
  function node(name, attrs, parent) {
    const e = document.createElementNS(ns, name);
    for (const [k, v] of Object.entries(attrs)) e.setAttribute(k, v);
    parent.append(e);
    return e;
  }
  function clear(parent) {
    const st = states.get(parent);
    if (parent.style.getPropertyValue('filter') === st.value) {
      if (st.original) parent.style.setProperty('filter', st.original, st.priority);
      else parent.style.removeProperty('filter');
    }
    st.f.remove();
    states.delete(parent);
  }
  function update() {
    queued = 0;
    // Scrolling can move two open menus into overlap, but cannot open one.
    // Count hidden menus too, since scrolling can bring them into view.
    const open = document.querySelectorAll('[role="menu"][data-state="open"]');
    if (open.length < 2) {
      document.removeEventListener('scroll', schedule, true);
      for (const parent of states.keys()) clear(parent);
      return;
    }
    document.addEventListener('scroll', schedule, true);
    const menus = [...open].filter(
      (m) => m.clientHeight && getComputedStyle(m).visibility === 'visible',
    );
    const byParent = new Map();
    for (const menu of menus) {
      const id = menu.getAttribute('aria-labelledby');
      const trigger =
        (id && document.getElementById(id)) ||
        [...document.querySelectorAll('[role="menuitem"][aria-controls]')].find(
          (t) => menu.id && t.getAttribute('aria-controls') === menu.id,
        );
      const parent = trigger?.closest('[role="menu"]');
      if (!parent || parent === menu || parent.contains(menu) || !menus.includes(parent)) continue;
      const box = parent.getBoundingClientRect(),
        m = menu.getBoundingClientRect();
      if (
        m.left > box.right + 20 ||
        m.right < box.left - 20 ||
        m.top > box.bottom + 20 ||
        m.bottom < box.top - 20
      )
        continue;
      const list = byParent.get(parent) ?? [];
      list.push(menu);
      byParent.set(parent, list);
    }
    for (const e of states.keys()) if (!byParent.has(e)) clear(e);
    for (const [parent, children] of byParent) {
      let st = states.get(parent);
      if (!st) {
        const id = 'aero-submenu-foreground-' + ++next,
          original = parent.style.getPropertyValue('filter'),
          priority = parent.style.getPropertyPriority('filter');
        const f = node(
          'filter',
          {
            id,
            x: '-20%',
            y: '-20%',
            width: '140%',
            height: '140%',
            primitiveUnits: 'userSpaceOnUse',
            'color-interpolation-filters': 'sRGB',
          },
          svg,
        );
        node('feGaussianBlur', { in: 'SourceGraphic', stdDeviation: '20', result: 'smooth' }, f);
        const zone = node('feImage', { result: 'zone', preserveAspectRatio: 'none' }, f);
        node(
          'feComposite',
          { in: 'SourceGraphic', in2: 'zone', operator: 'out', result: 'outside' },
          f,
        );
        node('feComposite', { in: 'smooth', in2: 'zone', operator: 'in', result: 'inside' }, f);
        node('feComposite', { in: 'inside', in2: 'outside', operator: 'over' }, f);
        st = { f, zone, value: 'url("#' + id + '")', original, priority };
        states.set(parent, st);
        parent.style.setProperty('filter', st.value, 'important');
      }
      const a = parent.getBoundingClientRect();
      const boxes = children.map((child) => {
        const r = child.getBoundingClientRect();
        return [
          r.left - a.left,
          r.top - a.top,
          r.width,
          r.height,
          parseFloat(getComputedStyle(child).borderTopLeftRadius) || 0,
        ];
      });
      const x = Math.floor(Math.min(...boxes.map((b) => b[0]))),
        y = Math.floor(Math.min(...boxes.map((b) => b[1])));
      const w = Math.ceil(Math.max(...boxes.map((b) => b[0] + b[2]))) - x,
        h = Math.ceil(Math.max(...boxes.map((b) => b[1] + b[3]))) - y;
      const shapes = boxes
        .map(
          ([l, t, width, height, r]) =>
            '<rect x="' +
            (l - x) +
            '" y="' +
            (t - y) +
            '" width="' +
            width +
            '" height="' +
            height +
            '" rx="' +
            Math.min(r, width / 2, height / 2) +
            '" fill="white"/>',
        )
        .join('');
      const mask =
        'data:image/svg+xml,' +
        encodeURIComponent(
          '<svg xmlns="http://www.w3.org/2000/svg" width="' +
            w +
            '" height="' +
            h +
            '">' +
            shapes +
            '</svg>',
        );
      for (const [k, value] of Object.entries({ x, y, width: w, height: h, href: mask }))
        if (st.zone.getAttribute(k) !== String(value)) st.zone.setAttribute(k, value);
    }
  }
  function schedule(event) {
    if (event?.target?.matches?.(messageViewports)) return;
    if (!queued) queued = requestAnimationFrame(update);
  }
  const observer = new SurfaceObserver(schedule, true);
  observer.observe(document.body, {
    subtree: true,
    childList: true,
    attributes: true,
    attributeFilter: ['role', 'data-state', 'aria-expanded', 'aria-controls', 'aria-labelledby'],
  });
  window.addEventListener('resize', schedule);
  function stop() {
    observer.disconnect();
    window.removeEventListener('resize', schedule);
    document.removeEventListener('scroll', schedule, true);
    cancelAnimationFrame(queued);
    for (const e of states.keys()) clear(e);
    svg.remove();
  }
  try {
    update();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop, schedule };
}

// Replacing turns inside the transcript cannot replace the app title.
// Measure real pane size changes via ResizeObserver as before.
function inMessageContent(record) {
  return record.type === 'childList' &&
    !!record.target.closest?.(transcriptInView +
      ',.thread-scroll-container [data-message-id],.messages-scroll .message-list [data-message-id]');
}

// Share the two 104px scroll fades. Measure every layer before changing any masks.
function installPanelFades() {
  const profile = '[data-profile-scroll]';
  const panes = profile + ',[data-settings-panel] .scrollbar-stable.overflow-y-auto';
  const toolbar = 'data-aero-profile-toolbar';
  let active = new Map(), headers = new Set(), frame = 0;

  function clear(e, kind) {
    e.removeAttribute('data-aero-' + kind + '-fade');
    e.style.removeProperty('--aero-' + kind + '-fade-start');
    e.style.removeProperty('--aero-' + kind + '-fade-end');
  }
  function belowHeader(sc, pinned) {
    if (pinned) {
      const siblings = [...pinned.parentElement.children];
      return siblings.slice(siblings.indexOf(pinned) + 1);
    }
    return [...sc.children].flatMap((e) =>
      e.querySelector(settingsHeader)
        ? [...e.children].filter((c) => !c.matches(settingsHeader) && !c.querySelector(settingsHeader))
        : [e],
    );
  }
  function update() {
    frame = 0;
    const next = new Map(), bars = new Set();
    for (const sc of document.querySelectorAll(panes)) {
      if (!sc.clientHeight) continue;
      const isProfile = sc.matches(profile);
      let header;
      if (isProfile) {
        header = [...sc.parentElement.children].find(
          (e) => e !== sc && e.querySelector('[data-app-shell-header-toolbar]'),
        );
        if (!header) continue;
        bars.add(header);
      }
      if (sc.scrollTop <= 1) continue;
      const pane = sc.getBoundingClientRect();
      if (!isProfile)
        header = [...sc.querySelectorAll(settingsHeader)].find(
          (e) => e.clientHeight && e.getBoundingClientRect().top <= pane.top + 2,
        );
      const bottom = header?.getBoundingClientRect().bottom ?? pane.top;
      const start = isProfile ? Math.max(pane.top, bottom) : bottom;
      const end = Math.min(pane.bottom, start + 104);
      if (end <= start) continue;
      for (const e of isProfile ? sc.children : belowHeader(sc, header)) {
        const rect = e.getBoundingClientRect();
        if (!rect.height || rect.top >= end || rect.bottom <= pane.top) continue;
        const scale = rect.height / e.offsetHeight || 1;
        const px = (y) => Math.round(10 * (y - rect.top) / scale) / 10 + 'px';
        next.set(e, {kind: isProfile ? 'profile' : 'settings', start: px(start), end: px(end)});
      }
    }
    for (const e of headers) if (!bars.has(e)) e.removeAttribute(toolbar);
    for (const e of bars) if (!headers.has(e)) e.setAttribute(toolbar, '');
    headers = bars;
    for (const [e, old] of active) if (next.get(e)?.kind !== old.kind) clear(e, old.kind);
    for (const [e, values] of next) {
      const old = active.get(e);
      const changed = old?.kind !== values.kind;
      if (changed) e.setAttribute('data-aero-' + values.kind + '-fade', '');
      for (const edge of ['start', 'end'])
        if (changed || old[edge] !== values[edge])
          e.style.setProperty('--aero-' + values.kind + '-fade-' + edge, values[edge]);
    }
    active = next;
  }
  function schedule() {
    if (!frame) frame = requestAnimationFrame(update);
  }
  const observer = new SurfaceObserver((records) => {
    if (!records.every(inMessageContent)) schedule();
  });
  function onScroll(e) {
    if (e.target.matches?.(panes)) schedule();
  }
  function stop() {
    cancelAnimationFrame(frame);
    observer.disconnect();
    document.removeEventListener('scroll', onScroll, true);
    window.removeEventListener('resize', schedule);
    for (const [e, {kind}] of active) clear(e, kind);
    for (const e of headers) e.removeAttribute(toolbar);
  }
  try {
    observer.observe(document.body, { subtree: true, childList: true });
    document.addEventListener('scroll', onScroll, true);
    window.addEventListener('resize', schedule);
    update();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

// Keep illustrated dialogs readable when their artwork fills the header.
function installModalArtwork() {
  const known = new RegExp(
    [
      'parental-controls-invitation-background',
      'rate-limit-modal-background',
      'referral-modal-flower-background',
      'remote-control-authorization-dialog-artwork',
      'dialog-artwork-',
    ].join('|'),
    'i',
  );
  const isIllustrated = (d) => {
    if (
      !d.clientHeight ||
      d.dataset.state === 'closed' ||
      d.querySelector('[data-controls-shared-links],[data-share-dialog-suggestions-boundary]')
    )
      return false;
    const b = d.getBoundingClientRect();
    if (b.width < 180) return false;
    return [
      ...d.querySelectorAll('img,video,svg,[aria-hidden="true"],[style*="background-image"]'),
    ].some((e) => {
      const asset = known.test(e.getAttribute('src') || e.getAttribute('style') || '');
      const hidden = !!e.closest('[aria-hidden="true"]');
      if (!asset && !hidden && !e.matches('img[alt=""].object-cover')) return false;
      if (
        !e.matches('img,video,svg') &&
        !e.querySelector('img,video,svg') &&
        getComputedStyle(e).backgroundImage === 'none'
      )
        return false;
      const parent =
        asset && e.parentElement !== d && e.parentElement.matches('[aria-hidden="true"]')
          ? e.parentElement
          : e;
      const q = parent.getBoundingClientRect();
      return (
        q.width >= b.width * 0.62 &&
        q.height >= 54 &&
        q.top >= b.top - 4 &&
        q.top <= b.top + 36 &&
        q.bottom <= b.bottom - 32
      );
    });
  };
  let frame = 0;
  const sync = () => {
    frame = 0;
    for (const e of document.querySelectorAll('[role="dialog"],[role="alertdialog"]'))
      e.toggleAttribute('data-aero-illustrated-modal', isIllustrated(e));
  };
  const schedule = () => {
    if (!frame) frame = requestAnimationFrame(sync);
  };
  const o = new SurfaceObserver(schedule);
  o.observe(document.body, {
    subtree: true,
    childList: true,
    attributes: true,
    attributeFilter: ['src', 'data-state'],
  });
  window.addEventListener('resize', schedule);
  function stop() {
    cancelAnimationFrame(frame);
    o.disconnect();
    window.removeEventListener('resize', schedule);
    for (const e of document.querySelectorAll('[data-aero-illustrated-modal]'))
      e.removeAttribute('data-aero-illustrated-modal');
  }
  try {
    sync();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

// The persistent default belongs to Windhawk. The button affects this window only.
function installInterfaceFont(useOpenAISans) {
  const root = document.documentElement;
  const previous = root.getAttribute('data-aero-ui-font');
  const buttons = new Set();
  const excluded =
    'script,style,template,svg,canvas,iframe,webview,pre,code,kbd,samp,' +
    '[contenteditable]:not([contenteditable="false"]),[data-markdown-text-style],' +
    '[data-markdown-content],[data-message-author-role],[data-message-content],' +
    '[data-thread-message-content],[data-code-block],' + transcriptContent + ',' +
    '[data-document-preview-frame],[data-page-preview-content],' +
    '[data-markdown-preview-content],[data-file-viewer-content],[data-viewer-content],' +
    '[data-page-image-surface],[data-message-image],.monaco-editor,.cm-editor,' +
    '.ProseMirror,[data-sidebar-cycle-item]:not([data-settings-panel-slug],' +
    '[data-sidebar-destination]),[data-project-name],[data-thread-title]';
  const conversation = '.thread-scroll-container';
  const chatChrome =
    'header,[data-thread-scroll-footer],[data-codex-composer-root],' +
    '[data-composer-navigation-target],[role="menu"],[role="dialog"]';
  const allowed = (e) =>
    !e.closest(excluded) && (!e.closest(conversation) || !!e.closest(chatChrome));
  const textMarker = 'data-aero-ui-font-text';
  const placeholderMarker = 'data-aero-ui-font-placeholder';
  const field = 'input[placeholder],textarea[placeholder]';
  const branches = new Set(),
    removed = new Set(),
    labels = new Set();
  let frame = 0,
    checkHeader = false;
  const headerSelector = 'main[data-aero-settings-shell] > header';
  function toggle() {
    setMode(root.dataset.aeroUiFont === 'openai' ? 'system' : 'openai');
  }
  function removeButton(button) {
    button.removeEventListener('click', toggle);
    button.remove();
    buttons.delete(button);
  }
  function renderButton() {
    for (const b of buttons)
      if (!b.isConnected || !b.parentElement?.matches(headerSelector)) removeButton(b);
    for (const header of document.querySelectorAll(headerSelector)) {
      let b = header.querySelector('[data-aero-ui-font-toggle]');
      if (!b) {
        b = document.createElement('button');
        b.type = 'button';
        b.dataset.aeroUiFontToggle = '';
        b.addEventListener('click', toggle);
        header.append(b);
        buttons.add(b);
      }
      const on = root.dataset.aeroUiFont === 'openai';
      const label = on ? 'UI font: OpenAI Sans' : 'UI font: System';
      if (b.textContent !== label) b.textContent = label;
      b.setAttribute('aria-label', 'Use OpenAI Sans for interface text');
      b.setAttribute('aria-pressed', String(on));
    }
  }
  function unmark(e) {
    e.removeAttribute(textMarker);
    e.removeAttribute(placeholderMarker);
  }
  // The attributes are the inventory. A detached menu can lose its children
  // before this frame, so never retain a separate set of its text owners.
  function clearBranch(e) {
    unmark(e);
    for (const child of e.querySelectorAll('[' + textMarker + '],[' + placeholderMarker + ']'))
      unmark(child);
  }
  function reconcile(e) {
    // The font applies only to direct text owners and eligible placeholders.
    let text = false;
    for (let n = e.firstChild; n; n = n.nextSibling)
      if (n.nodeType === Node.TEXT_NODE && n.nodeValue.trim()) {
        text = true;
        break;
      }
    const placeholder = e.matches(field);
    if ((!text && !placeholder) || !allowed(e)) {
      unmark(e);
      return;
    }
    if (text && e.firstElementChild && e.querySelector(excluded)) text = false;
    e.toggleAttribute(textMarker, text);
    e.toggleAttribute(placeholderMarker, placeholder);
  }
  function scan(branch) {
    if (branch.closest(excluded)) return;
    reconcile(branch);
    const walker = document.createTreeWalker(branch, NodeFilter.SHOW_ELEMENT, {
      acceptNode(e) {
        return e.matches(excluded) ? NodeFilter.FILTER_REJECT : NodeFilter.FILTER_ACCEPT;
      },
    });
    while (walker.nextNode()) reconcile(walker.currentNode);
  }
  function resetBatch() {
    branches.clear();
    removed.clear();
    labels.clear();
    checkHeader = false;
  }
  function update() {
    frame = 0;
    if (checkHeader) renderButton();
    if (root.dataset.aeroUiFont === 'openai') {
      // Clear old ownership before rescanning moves, even when the new
      // parent is an excluded transcript or a contenteditable region.
      for (const e of removed) if (!hasQueuedAncestor(e, removed)) clearBranch(e);
      for (const e of branches)
        if (e.isConnected && !hasQueuedAncestor(e, branches)) scan(e);
      for (const e of labels)
        if (e.isConnected && !branches.has(e) && !hasQueuedAncestor(e, branches)) reconcile(e);
    }
    resetBatch();
  }
  function setMode(mode) {
    cancelAnimationFrame(frame);
    frame = 0;
    resetBatch();
    if (mode === 'openai') root.dataset.aeroUiFont = 'openai';
    else root.removeAttribute('data-aero-ui-font');
    renderButton();
    if (mode === 'openai') scan(document.body);
    else clearBranch(root);
  }
  function queueParents(e) {
    // An excluded descendant can change whether a label may inherit the font.
    for (; e && e !== document.documentElement; e = e.parentElement)
      labels.add(e);
  }
  const observer = new SurfaceObserver((records) => {
    const enabled = root.dataset.aeroUiFont === 'openai';
    for (const record of records) {
      const target = record.type === 'characterData' ? record.target.parentElement : record.target;
      if (!target || (records.length > 1 && localPaintOnly(record))) continue;
      if (record.attributeName === 'data-aero-settings-shell') {
        checkHeader = true;
        continue;
      }
      if (record.attributeName === 'contenteditable') {
        if (enabled && !target.parentElement?.closest(excluded)) {
          removed.add(target);
          branches.add(target);
          queueParents(target.parentElement);
        }
        continue;
      }
      if (target.closest(excluded)) continue;
      if (record.type !== 'childList') {
        if (enabled) labels.add(target);
        continue;
      }
      if (target.closest('main > header')) checkHeader = true;
      for (const node of record.removedNodes) {
        if (node.nodeType !== 1) continue;
        if (enabled) removed.add(node);
        if (buttons.size && [...buttons].some((b) => node.contains(b))) checkHeader = true;
      }
      for (const node of record.addedNodes) {
        if (node.nodeType !== 1 || !node.isConnected || node.matches(excluded)) continue;
        if (enabled) branches.add(node);
        if (!checkHeader && (node.matches('main > header') ||
            (node.firstElementChild && node.querySelector('main > header'))))
          checkHeader = true;
      }
      if (enabled) queueParents(target);
    }
    if (!frame && (checkHeader || labels.size || removed.size || branches.size))
      frame = requestAnimationFrame(update);
    // A mixed update can mark menu labels. Observe toolbar-only removals too.
  }, true);
  observer.observe(document.body, {
    subtree: true,
    childList: true,
    characterData: true,
    attributes: true,
    attributeFilter: ['placeholder', 'contenteditable', 'data-aero-settings-shell'],
  });
  function stop() {
    cancelAnimationFrame(frame);
    observer.disconnect();
    resetBatch();
    clearBranch(root);
    for (const button of buttons) removeButton(button);
    if (previous === null) root.removeAttribute('data-aero-ui-font');
    else root.setAttribute('data-aero-ui-font', previous);
  }
  try {
    setMode(useOpenAISans ? 'openai' : 'system');
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

function installConversationHeader(dotHeader) {
  const frameSelector = '[data-app-shell-frame]';
  const paneSelector = '[data-app-shell-main-surface]';
  const spaceSelector = '[data-space-browse], [role="tabpanel"][data-tab-id^="spaces-"]';
  const toolbarSelector =
    ':is([data-app-shell-main-titlebar], [data-app-shell-page-header],' +
    ' header[data-app-shell-titlebar])';
  const paneProperties = [
    '--aero-header-top',
    '--aero-header-radii',
  ];
  let state;
  let spaceHeadings = [];
  let spaceScrollers = new Set();
  const spaceClips = new Set();
  let pending = 0;

  function set(element, name, value) {
    if (element.style.getPropertyValue(name) !== value) element.style.setProperty(name, value);
  }

  function clearSpaceScroller(scroller) {
    scroller.removeAttribute('data-aero-space-header-scroll');
    scroller.style.removeProperty('--aero-space-scrollbar-start');
    scroller.removeAttribute('data-aero-space-scroll-extension');
    for (const name of ['--aero-space-extension', '--aero-space-padding', '--aero-space-margin']) {
      scroller.style.removeProperty(name);
    }
  }

  function clearSpaceClip(element) {
    element.removeAttribute('data-aero-space-outer-clip');
    element.style.removeProperty('--aero-space-outer-clip-extension');
    spaceClips.delete(element);
  }

  function clear() {
    for (const element of spaceClips) clearSpaceClip(element);
    for (const heading of spaceHeadings) heading.removeAttribute('data-aero-space-sticky-header');
    for (const scroller of spaceScrollers) clearSpaceScroller(scroller);
    spaceHeadings = [];
    spaceScrollers = new Set();
    if (!state) return;
    const { pane, layer, viewport, host, portrait, transcript, backing, titlebar } = state;
    backing.removeAttribute('data-aero-page-band');
    backing.style.removeProperty('--aero-page-band');
    state = undefined;
    sizes.disconnect();
    layer.remove();
    pane.removeAttribute('data-aero-conversation-pane');
    pane.removeAttribute('data-aero-space-shared-header');
    for (const property of paneProperties) pane.style.removeProperty(property);
    viewport?.removeAttribute('data-aero-conversation-viewport');
    viewport?.style.removeProperty('--aero-header-scroll-extension');
    viewport?.style.removeProperty('--aero-scrollbar-start');
    viewport?.style.removeProperty('--aero-transcript-header-top');
    transcript?.removeAttribute('data-aero-transcript-clearance');
    transcript?.style.removeProperty('--aero-transcript-top-padding');
    host?.removeAttribute('data-aero-dot-viewport-host');
    host?.style.removeProperty('--aero-dot-inset');
    titlebar?.style.removeProperty('--aero-dot-divider-clip');
    if (!portrait || !portrait.hasAttribute('data-aero-dot-portrait')) return;
    if (portrait.isConnected && portrait.matches(':popover-open')) portrait.hidePopover();
    portrait.removeAttribute('popover');
    portrait.removeAttribute('data-aero-dot-portrait');
    for (const property of [
      '--aero-portrait-x',
      '--aero-portrait-y',
      '--aero-portrait-max-width',
    ]) {
      portrait.style.removeProperty(property);
    }
  }

  function fitsToolbar(r, bounds, chat = bounds) {
    return r.height >= 24 && r.height <= 96 && r.width >= chat.width * 0.45 &&
      Math.abs(r.top - bounds.top) < 30 && r.right > chat.left && r.left < chat.right;
  }
  function update() {
    pending = 0;
    const frame = visibleSurface(document, frameSelector);
    const pane = frame && visibleSurface(frame, paneSelector);
    if (!pane || document.documentElement.hasAttribute('data-aero-settings-view')) {
      clear();
      return;
    }
    const dot = visibleSurface(pane, dotSelector);
    // Keep the original Dot layout intact. In particular, never claim its
    // portrait popover or extend the viewport when the merged header is off.
    if (dot && !dotHeader) {
      clear();
      return;
    }
    const viewport = dot
      ? visibleSurface(dot, '.conversation-viewport > .messages-scroll')
      : visibleSurface(pane, threadViewport);
    const inline = visibleSurface(pane, inlinePageHeader);
    const space = inline?.closest(inlinePageScroller) ??
      (pane.matches(spaceSelector) ? pane : visibleSurface(pane, spaceSelector));
    const transcript = dot
      ? null
      : viewport?.querySelector(':scope > * > ' + transcriptContent);
    if (!dot && !transcript && !space) {
      clear();
      return;
    }
    const bounds = pane.getBoundingClientRect();
    // The shell can also contain a browser or side chat. The conversation
    // viewport follows the divider even when the shell width stays fixed.
    const view = dot && viewport?.parentElement?.getBoundingClientRect();
    const dotBounds = view?.width ? view : null;
    const toolbar = [...frame.querySelectorAll(toolbarSelector)].find((element) =>
      !element.closest(inactivePage) &&
      fitsToolbar(element.getBoundingClientRect(), bounds, dotBounds ?? bounds)) ?? inline;
    // The backing and chat can move independently during a sidebar transition.
    const workspace = pane.closest('[data-app-shell-workspace]') ?? frame;
    const backing = visibleSurface(workspace, '[data-app-shell-surface-backing]');
    const portrait =
      dot &&
      pane.querySelector('[class~="group/orbit-profile"]:has([data-orbit-profile-trigger])');
    // Leave an app-owned popover alone if a future layout supplies one.
    if (
      portrait &&
      portrait.hasAttribute('popover') &&
      !portrait.hasAttribute('data-aero-dot-portrait')
    ) {
      clear();
      return;
    }
    if (!toolbar || !backing || (dot && (!portrait || !viewport))) {
      clear();
      return;
    }
    const bar = toolbar.getBoundingClientRect();
    const surface = backing.getBoundingClientRect();
    const zoom = pane.currentCSSZoom || 1;
    const top = Math.max(bounds.top - 12 * zoom, Math.min(bounds.top, surface.top));
    if (
      state?.pane !== pane ||
      state.viewport !== viewport ||
      state.portrait !== portrait ||
      state.backing !== backing ||
      state.toolbar !== toolbar ||
      state.transcript !== transcript
    ) {
      clear();
      let host, inset;
      for (
        let child = dot, element = dot?.parentElement;
        element && element !== pane;
        child = element, element = element.parentElement
      ) {
        const r = element.getBoundingClientRect();
        const style = getComputedStyle(element);
        const padding = parseFloat(style.paddingTop);
        if (
          Math.abs(r.top - bounds.top) <= zoom &&
          Math.abs(padding * zoom - bar.height) <= zoom
        ) {
          // The workspace row reserves the tab strip for both panes. Extend
          // only the conversation column, even if the other pane opens later.
          if (style.display === 'flex' && style.flexDirection.startsWith('row')) {
            host = child;
            inset = padding;
          } else {
            host = element;
          }
          break;
        }
      }
      const layer = document.createElement('div');
      layer.setAttribute('data-aero-conversation-header', '');
      layer.setAttribute('aria-hidden', 'true');
      pane.setAttribute('data-aero-conversation-pane', '');
      pane.prepend(layer);
      const transcriptPadding = transcript
        ? parseFloat(getComputedStyle(transcript).paddingBlockStart) || 0
        : 0;
      const titlebar = portrait ? toolbar.closest('header[data-app-shell-titlebar]') : null;
      state = { pane, layer, viewport, host, portrait, toolbar, titlebar, backing, transcript, transcriptPadding };
      if (inset) {
        host.setAttribute('data-aero-dot-viewport-host', 'column');
        set(host, '--aero-dot-inset', inset + 'px');
      } else if (host) {
        // Flex hosts grow into the negative top margin. A fixed full-height
        // host needs that space added back to keep the footer in place.
        const fixed = getComputedStyle(host).flexGrow === '0' &&
          Math.abs(host.offsetHeight - host.parentElement.clientHeight) <= 1;
        host.setAttribute('data-aero-dot-viewport-host', fixed ? 'full' : '');
      }
      if (viewport && !host) {
        const extension = Math.min(78, Math.max(0, viewport.getBoundingClientRect().top - top) /
          (viewport.currentCSSZoom || 1));
        if (extension) {
          set(viewport, '--aero-header-scroll-extension', extension + 'px');
          viewport.setAttribute('data-aero-conversation-viewport', '');
        }
      }
      if (portrait) {
        portrait.setAttribute('data-aero-dot-portrait', '');
        portrait.setAttribute('popover', 'manual');
      }
      for (const element of [pane, toolbar, backing, viewport, portrait]) {
        if (element) sizes.observe(element);
      }
    }

    state.chat = !!transcript && !space && !dot;
    layoutHeader(bounds, bar, surface, top, dotBounds, space, zoom);
  }

  function layoutHeader(bounds, bar, surface, top, dotBounds, space, zoom) {
    const { pane, backing, viewport, portrait, transcript } = state;
    const corner = Math.abs(surface.left - bounds.left) < 4
      ? getComputedStyle(backing).borderTopLeftRadius : '0px';
    const native = getComputedStyle(pane);
    set(pane, '--aero-header-top', (top - bounds.top) / zoom + 'px');
    const bodyLeft = dotBounds ? (dotBounds.left - bounds.left) / zoom : 0;
    const bodyRight = dotBounds
      ? (bounds.right - dotBounds.right) / zoom - (parseFloat(native.borderRightWidth) || 0)
      : 0;
    // The pane gains a border when the sidebar opens. Keep its compensation
    // on the header so the transcript never inherits the changing offset.
    set(state.layer, '--aero-header-left', bodyLeft - pane.clientLeft + 'px');
    set(state.layer, '--aero-header-right', bodyRight + 'px');
    set(state.layer, '--aero-header-corner', corner);
    set(
      pane,
      '--aero-header-radii',
      [
        corner,
        native.borderTopRightRadius,
        native.borderBottomRightRadius,
        native.borderBottomLeftRadius,
      ].join(' '),
    );
    if (portrait) {
      const chat = dotBounds ?? bounds;
      if (state.titlebar) {
        const strip = state.titlebar.getBoundingClientRect();
        const left = Math.max(0, chat.left - strip.left);
        const right = Math.max(0, strip.right - chat.right);
        const scale = state.titlebar.currentCSSZoom || 1;
        const clip = right >= left ? 'inset(0 0 0 ' + (chat.right - strip.left) / scale + 'px)'
          : 'inset(0 ' + (strip.right - chat.left) / scale + 'px 0 0)';
        set(state.titlebar, '--aero-dot-divider-clip', clip);
      }
      set(portrait, '--aero-portrait-x', (chat.left + chat.width / 2) / zoom + 'px');
      set(portrait, '--aero-portrait-max-width', Math.max(80, chat.width / zoom - 160) + 'px');
      if (!portrait.matches(':popover-open')) portrait.showPopover();
    }
    const bottom = portrait
      ? bounds.top + Math.max(bar.height, (portrait.offsetHeight + 12) * zoom)
      : bar.bottom;
    if (!space) set(state.layer, '--aero-header-height', Math.max(0, bottom - top) / zoom + 'px');
    if (portrait)
      set(portrait, '--aero-portrait-y', (bounds.top + bottom) / (2 * zoom) + 'px');
    if (viewport) {
      const viewportTop = viewport.getBoundingClientRect().top;
      const viewportZoom = viewport.currentCSSZoom || 1;
      const overlap = Math.max(0, bottom - viewportTop) / viewportZoom;
      set(viewport, '--aero-scrollbar-start', overlap + 'px');
      if (transcript) {
        // Reserve space in the scroll flow. Keep it independent of recycled turns and pagination.
        const clearance = Math.min(30, Math.ceil(overlap));
        set(
          transcript,
          '--aero-transcript-top-padding',
          state.transcriptPadding + clearance + 'px',
        );
        if (transcript.hasAttribute('data-aero-transcript-clearance') !== clearance > 0) {
          transcript.toggleAttribute('data-aero-transcript-clearance', clearance > 0);
        }
      }
      set(viewport, '--aero-transcript-header-top', (top - viewportTop) / viewportZoom + 'px');
    }

    const candidates = space
      ? [
          ...space.querySelectorAll(
            '[data-sticky], [class~="sticky"], [style*="position: sticky"],' +
              ' section:has(> [data-sticky-section-content]) > :first-child',
          ),
        ].filter((element) => {
          const style = getComputedStyle(element);
          const size = element.getBoundingClientRect();
          return (
            element.clientHeight &&
            size.width >= bounds.width * 0.45 &&
            style.position === 'sticky' &&
            !element.closest('[hidden], [inert], [data-active-section="false"]') &&
            Number.isFinite(parseFloat(style.top)) &&
            parseFloat(style.top) <= bar.height + 24
          );
        })
      : [];
    const nextHeadings = candidates.filter(
      (heading) => !candidates.some((other) => other !== heading && other.contains(heading)),
    );
    for (const heading of spaceHeadings) {
      if (!nextHeadings.includes(heading)) {
        sizes.unobserve(heading);
        heading.removeAttribute('data-aero-space-sticky-header');
      }
    }
    for (const heading of nextHeadings) {
      if (!heading.hasAttribute('data-aero-space-sticky-header')) {
        sizes.observe(heading);
        heading.setAttribute('data-aero-space-sticky-header', '');
      }
    }
    spaceHeadings = nextHeadings;
    const spaceHeader =
      space && nextHeadings.find((heading) => heading.hasAttribute('data-sticky'));
    pane.toggleAttribute('data-aero-space-shared-header', Boolean(spaceHeader));
    if (spaceHeader) {
      const headerBottom = spaceHeader.getBoundingClientRect().bottom;
      // Use the full rounded surface, including the reserved scrollbar gutter.
      set(state.layer, '--aero-header-height', Math.max(0, headerBottom - top) / zoom + 'px');
      set(backing, '--aero-page-band', Math.max(0, headerBottom - surface.top) /
        (backing.currentCSSZoom || 1) + 'px');
    } else {
      backing.style.removeProperty('--aero-page-band');
    }
    backing.toggleAttribute('data-aero-page-band', Boolean(spaceHeader));
    const nextScrollers = new Map();
    for (const heading of nextHeadings) {
      for (
        let parent = heading.parentElement;
        parent && pane.contains(parent);
        parent = parent.parentElement
      ) {
        if (/^(auto|scroll)$/.test(getComputedStyle(parent).overflowY)) {
          const bounds = parent.getBoundingClientRect();
          const overlap = Math.max(
            0,
            Math.min(bounds.height, heading.getBoundingClientRect().bottom - bounds.top),
          );
          nextScrollers.set(parent, Math.max(nextScrollers.get(parent) ?? 0, overlap));
          break;
        }
      }
    }
    for (const scroller of spaceScrollers) {
      if (!nextScrollers.has(scroller)) clearSpaceScroller(scroller);
    }
    for (const [scroller, overlap] of nextScrollers) {
      if (!scroller.hasAttribute('data-aero-space-header-scroll'))
        scroller.setAttribute('data-aero-space-header-scroll', '');
      const previous = parseFloat(scroller.style.getPropertyValue('--aero-space-extension')) || 0;
      const scale = scroller.currentCSSZoom || 1;
      const gap = (scroller.getBoundingClientRect().top - top) / scale + previous;
      const extension = gap > 0 && gap <= 24 ? gap : 0;
      if (extension && !scroller.hasAttribute('data-aero-space-scroll-extension')) {
        const style = getComputedStyle(scroller);
        set(scroller, '--aero-space-padding', style.paddingBlockStart);
        set(scroller, '--aero-space-margin', style.marginBlockStart);
        scroller.setAttribute('data-aero-space-scroll-extension', '');
      }
      set(scroller, '--aero-space-extension', extension + 'px');
      set(
        scroller,
        '--aero-space-scrollbar-start',
        Math.max(0, overlap / scale + extension - previous) + 'px',
      );
    }
    spaceScrollers = new Set(nextScrollers.keys());
    // Each nested overflow clip can cut off the top of the blurred results.
    const nextClips = new Map();
    if (spaceHeader) {
      for (
        let ancestor = spaceHeader.parentElement;
        ancestor && ancestor !== pane && pane.contains(ancestor);
        ancestor = ancestor.parentElement
      ) {
        const extension = (ancestor.getBoundingClientRect().top - top) / (ancestor.currentCSSZoom || 1);
        if (extension <= 0 || extension > 24) continue;
        if (
          !spaceClips.has(ancestor) &&
          !/^(hidden|clip)$/.test(getComputedStyle(ancestor).overflowY)
        )
          continue;
        nextClips.set(ancestor, extension);
      }
    }
    for (const element of spaceClips) if (!nextClips.has(element)) clearSpaceClip(element);
    for (const [element, extension] of nextClips) {
      set(element, '--aero-space-outer-clip-extension', extension + 'px');
      if (!spaceClips.has(element)) {
        spaceClips.add(element);
        element.setAttribute('data-aero-space-outer-clip', '');
      }
    }
  }

  let discover = false;
  function schedule() {
    discover = true;
    if (!pending) pending = requestAnimationFrame(update);
  }

  function onSpaceScroll(event) {
    if (!spaceScrollers.has(event.target)) return;
    // Once pinned, the blur mask moves but the gutter and tint stay put.
    if (spaceHeadings.length === 1 && state &&
        Math.abs(spaceHeadings[0].getBoundingClientRect().bottom -
          state.layer.getBoundingClientRect().bottom) < 0.5) return;
    schedule();
  }

  // A sidebar resize moves the existing chat, toolbar and backing together.
  // Reuse their references for geometry only. Structural changes and window
  // resizes still select the visible pane and toolbar from scratch.
  const sizes = new ResizeObserver(() => {
    if (pending) return;
    if (!state?.chat) return schedule();
    discover = false;
    pending = requestAnimationFrame(() => {
      pending = 0;
      if (discover || !state?.chat) return update();
      const { pane, toolbar, backing, viewport, transcript } = state;
      const bounds = pane.getBoundingClientRect();
      const bar = toolbar.getBoundingClientRect();
      const surface = backing.getBoundingClientRect();
      if (!bounds.height || !surface.height || !viewport.clientHeight || !transcript.isConnected ||
          !fitsToolbar(bar, bounds) || document.documentElement.hasAttribute('data-aero-settings-view'))
        return update();
      const zoom = pane.currentCSSZoom || 1;
      const top = Math.max(bounds.top - 12 * zoom, Math.min(bounds.top, surface.top));
      layoutHeader(bounds, bar, surface, top, null, null, zoom);
    });
  });
  const changes = new SurfaceObserver((records) => {
    if (!records.every((record) => inMessageContent(record) || labelTextOnly(record))) schedule();
  });
  changes.observe(document.body, {
    childList: true, subtree: true, attributes: true,
    attributeFilter: ['data-app-shell-active-page', 'hidden'],
  });
  window.addEventListener('resize', schedule);
  document.addEventListener('scroll', onSpaceScroll, { capture: true, passive: true });
  function stop() {
    changes.disconnect();
    window.removeEventListener('resize', schedule);
    document.removeEventListener('scroll', onSpaceScroll, true);
    cancelAnimationFrame(pending);
    clear();
  }
  try {
    update();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

function installStartupReveal(css) {
  const body = document.body;
  const app = document.getElementById('root');
  let splash = body.querySelector('.startup-loader:not(.desktop-switch-loader)');
  if (!app || !splash) return { stop() {} };

  // Even a temporary body:has() can leave the whole page subject to style
  // invalidation. Follow the one loader while the app moves and hides it.
  const handoff = 'data-aero-startup-handoff';
  function syncHandoff() {
    body.toggleAttribute(handoff, splash.parentElement === body &&
      splash.matches('.startup-loader:not(.desktop-switch-loader)[aria-hidden="true"]'));
  }
  const style = document.createElement('style');
  style.setAttribute('data-codex-aero-section', 'startup');
  style.textContent = css;
  document.head.append(style);
  let reveal;
  const observer = new window.MutationObserver(() => {
    syncHandoff();
    if (splash.isConnected) return;
    observer.disconnect();
    style.remove();
    const animated = splash.getAttribute('aria-hidden') === 'true';
    splash = null;
    if (!animated || !app.isConnected || !body.isConnected || !body.animate) return;

    // Start before the next paint, with no timer or per-frame JS. Fade
    // one group so newly mounted content shares the same opacity curve.
    reveal = body.animate([{ opacity: 0 }, { opacity: 1 }], {
      duration: 520,
      easing: 'cubic-bezier(0.36, 0, 0.64, 1)',
    });
    reveal.onfinish = reveal.oncancel = () => {
      reveal = null;
    };
  });
  observer.observe(body, { childList: true });
  if (splash.parentNode === app) observer.observe(app, { childList: true });
  observer.observe(splash, { attributes: true, attributeFilter: ['aria-hidden', 'class'] });
  syncHandoff();
  return {
    stop() {
      observer.disconnect();
      body.removeAttribute(handoff);
      style.remove();
      splash = null;
      reveal?.cancel();
      reveal = null;
    },
  };
}

function installScrollbars(autoHide = true, larger = true) {
  if (!autoHide && !larger) return { stop() {} };
  const extra = larger ? 4 : 0;
  const marker = 'data-aero-scrollbar';
  const active = 'data-aero-scrollbar-active';
  const hover = 'data-aero-scrollbar-hover';
  const styleProperties = [
    '--aero-scrollbar-width',
    '--aero-scrollbar-height',
    '--aero-scrollbar-color',
  ];
  const thumbColor = /^(rgba?\([^)]+\)|color\([^)]+\)|#[0-9a-f]+|[a-z]+)\s+/i;
  const states = new Map();
  let hovered;

  function clear(element) {
    clearTimeout(states.get(element)?.timer);
    if (hovered === element) hovered = undefined;
    states.delete(element);
    for (const attribute of [marker, active, hover]) element.removeAttribute(attribute);
    for (const name of styleProperties) element.style.removeProperty(name);
  }

  function measure(element) {
    if (!(element instanceof HTMLElement) || states.has(element)) return;
    const cw = element.clientWidth, ch = element.clientHeight;
    if (!cw || !ch || (element.scrollHeight <= ch && element.scrollWidth <= cw)) return;
    const style = getComputedStyle(element);
    if (style.scrollbarWidth === 'none' || !/(auto|scroll)/.test(style.overflowX + ' ' + style.overflowY))
      return;
    const both = style.scrollbarGutter.includes('both-edges') ? 2 : 1;
    const w = Math.round((element.offsetWidth - cw -
      parseFloat(style.borderLeftWidth) - parseFloat(style.borderRightWidth)) / both);
    const h = Math.round(element.offsetHeight - ch -
      parseFloat(style.borderTopWidth) - parseFloat(style.borderBottomWidth));
    if (w < 1 && h < 1) return;
    return {
      element, cw, ch,
      width: Math.max(1, w || h) + extra, height: Math.max(1, h || w) + extra,
      rtl: style.direction === 'rtl',
      color: style.scrollbarColor.match(thumbColor)?.[1] ??
        'color-mix(in srgb, currentColor 34%, transparent)',
    };
  }

  // Batch gutter measurement, styling and size checks in three passes.
  function apply(batch) {
    for (const {element, width, height, color} of batch) {
      element.style.setProperty(styleProperties[0], width + 'px');
      element.style.setProperty(styleProperties[1], height + 'px');
      element.style.setProperty(styleProperties[2], color);
      element.setAttribute(marker, autoHide ? '' : 'visible');
    }
    for (const {element, width, height, rtl, cw, ch} of batch) {
      if (Math.abs(cw - element.clientWidth) > 8 || Math.abs(ch - element.clientHeight) > 8)
        clear(element);
      else states.set(element, {width, height, rtl, timer: 0, hideAt: 0});
    }
  }
  function prepare(element) {
    const item = measure(element);
    if (item) apply([item]);
  }

  // Discover likely scroll hosts. Unfamiliar layouts retain native bars until
  // the first real scroll. Pointer contact also detects known hosts on demand.
  const hosts = '.thread-scroll-container,.messages-scroll,[data-app-shell-inline-page-header]';
  const candidates = hosts + ',pre,textarea,[data-scroll-container],[data-profile-scroll],' +
    '[data-sidebar-navigation-root],[data-aero-space-header-scroll],[role="listbox"],' +
    '[class*="overflow-"],[class*="croll"],[style*="overflow"]';
  // A wheel gesture can emit a scroll event on each displayed frame. Keep
  // one deadline per scroll host without scheduling a new timer on each tick.
  function show(event) {
    const element = event.target === document ? document.scrollingElement : event.target;
    if (!states.has(element)) prepare(element);
    if (!autoHide) return;
    const state = states.get(element);
    if (!state) return;
    state.hideAt = performance.now() + 850;
    if (state.timer) return;
    element.setAttribute(active, '');
    state.timer = setTimeout(function hide() {
      if (states.get(element) !== state) return;
      const remaining = state.hideAt - performance.now();
      if (remaining > 0) {
        state.timer = setTimeout(hide, Math.ceil(remaining));
        return;
      }
      state.timer = 0;
      element.removeAttribute(active);
    }, 850);
  }

  function setHovered(element) {
    if (hovered === element) return;
    hovered?.removeAttribute(hover);
    hovered = element;
    hovered?.setAttribute(hover, '');
  }

  let pointerFrame = 0,
    pendingTarget,
    x,
    y;
  function pointerMoved(event) {
    pendingTarget = event.target;
    x = event.clientX;
    y = event.clientY;
    if (!pointerFrame) pointerFrame = requestAnimationFrame(hitTest);
  }
  function hitTest() {
    pointerFrame = 0;
    const target = pendingTarget;
    pendingTarget = undefined;
    let winner;
    for (const [element, state] of states) {
      if (!element.isConnected) continue;
      const r = element.getBoundingClientRect();
      if (x < r.left || x > r.right || y < r.top || y >= r.bottom) continue;
      const top =
        parseFloat(
          element.style.getPropertyValue('--aero-space-scrollbar-start') ||
            element.style.getPropertyValue('--aero-scrollbar-start'),
        ) || 0;
      const distance = state.rtl ? x - r.left : r.right - x;
      const vertical =
        y >= r.top + top &&
        y < r.bottom &&
        distance >= 0 &&
        distance <= state.width + 8 &&
        element.scrollHeight > element.clientHeight;
      const horizontal =
        x >= r.left &&
        x < r.right &&
        y >= r.bottom - state.height - 8 &&
        y < r.bottom &&
        element.scrollWidth > element.clientWidth;
      if ((vertical || horizontal) && (!winner || winner.contains(element))) winner = element;
    }
    if (!winner && target instanceof Element && target.isConnected)
      prepare(target.closest(candidates));
    setHovered(winner);
  }

  function pointerLeft() {
    cancelAnimationFrame(pointerFrame);
    pointerFrame = 0;
    pendingTarget = undefined;
    setHovered(undefined);
  }

  // Added subtrees often arrive in several batches during one sidebar update.
  // Defer size reads until the frame and measure every candidate before writing.
  const roots = new Set();
  const rowLayout = afterRowLayout(scan);
  let scanFrame = 0;
  function scan() {
    scanFrame = 0;
    const elements = new Set(), menus = new Set();
    for (const root of roots) {
      if (!root.isConnected) continue;
      const menu = root.closest('.bg-codex-application-menu') ??
        (root.hasAttribute('data-radix-popper-content-wrapper')
          ? root.querySelector('.bg-codex-application-menu') : null);
      if (menu) {
        menus.add(menu);
        continue;
      }
      elements.add(root);
      if (root.parentElement) elements.add(root.parentElement);
      if (hasQueuedAncestor(root, roots)) continue;
      const host = root.closest(hosts);
      if (host) elements.add(host);
      for (const e of root.querySelectorAll(candidates)) elements.add(e);
    }
    roots.clear();
    for (const menu of menus)
      if (menu.querySelector('[role^="menuitem"]')) elements.add(menu);
    const batch = [];
    for (const element of elements) {
      const item = measure(element);
      if (item) batch.push(item);
    }
    if (batch.length) apply(batch);
  }
  const observer = new SurfaceObserver((records) => {
    for (const record of records) {
      if (labelTextOnly(record)) continue;
      for (const node of record.addedNodes)
        if (node instanceof HTMLElement) roots.add(node);
    }
    if (roots.size && !scanFrame) {
      if (records.every(inMessageContent)) rowLayout.observe(document.documentElement);
      else scanFrame = requestAnimationFrame(scan);
    }
    for (const element of states.keys()) if (!element.isConnected) clear(element);
  }, true);
  observer.observe(document.body, { childList: true, subtree: true });
  document.addEventListener('scroll', show, true);
  if (autoHide) {
    document.addEventListener('pointermove', pointerMoved, true);
    document.addEventListener('pointerleave', pointerLeft);
  }
  function stop() {
    observer.disconnect();
    rowLayout.disconnect();
    cancelAnimationFrame(scanFrame);
    roots.clear();
    document.removeEventListener('scroll', show, true);
    if (autoHide) {
      document.removeEventListener('pointermove', pointerMoved, true);
      document.removeEventListener('pointerleave', pointerLeft);
      pointerLeft();
    }
    for (const element of states.keys()) clear(element);
  }
  try {
    roots.add(document.body);
    scan();
    prepare(document.scrollingElement);
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

function installImageLightbox() {
  let overlay;
  let previous;
  let hovered;

  function clearOverlay() {
    if (!overlay) return;
    for (const [key, value, priority] of previous) {
      if (value) overlay.style.setProperty(key, value, priority);
      else overlay.style.removeProperty(key);
    }
    overlay = undefined;
    previous = undefined;
  }

  function update() {
    const dialog = [...document.querySelectorAll(imageDialog)].find(
      (element) => element.clientHeight && element.getAttribute('data-state') !== 'closed',
    );
    const lightbox = document.querySelector(
      'style[data-codex-aero-section="aero-image-lightbox"]',
    );
    const media = dialog ? 'all' : 'not all';
    if (lightbox && lightbox.media !== media) lightbox.media = media;
    const surface = [...(dialog?.parentElement?.children ?? [])].find(
      (element) =>
        element.matches('.codex-dialog-overlay[class*="bg-black/90"]') && element.clientHeight,
    );
    if (hovered && !hovered.isConnected) setHovered(null);
    if (surface === overlay) return;
    clearOverlay();
    if (!surface) return;
    overlay = surface;
    previous = [];
    // The app's layered utility uses !important, so set the shared dim on this overlay directly.
    for (const [property, value] of [
      ['background-color', 'rgb(0 0 0 / 8%)'],
      ['background-image', 'none'],
    ]) {
      previous.push([
        property,
        surface.style.getPropertyValue(property),
        surface.style.getPropertyPriority(property),
      ]);
      surface.style.setProperty(property, value, 'important');
    }
  }

  function buttonFor(target) {
    const button = target instanceof Element ? target.closest(imageControls) : null;
    return button?.closest(imageDialog) && !button.matches(':disabled,[aria-disabled=true]')
      ? button
      : null;
  }

  function setHovered(button) {
    if (hovered === button) return;
    hovered?.removeAttribute('data-aero-image-control-hover');
    hovered = button;
    hovered?.setAttribute('data-aero-image-control-hover', '');
  }

  function enter(event) {
    setHovered(buttonFor(event.target));
  }
  function leave(event) {
    if (buttonFor(event.target) === hovered) setHovered(buttonFor(event.relatedTarget));
  }

  const observer = new SurfaceObserver(update);
  observer.observe(document.body, {
    childList: true,
    subtree: true,
    attributes: true,
    attributeFilter: ['data-state'],
  });
  document.addEventListener('pointerover', enter, true);
  document.addEventListener('pointerout', leave, true);
  function stop() {
    observer.disconnect();
    document.removeEventListener('pointerover', enter, true);
    document.removeEventListener('pointerout', leave, true);
    clearOverlay();
    setHovered(null);
  }
  try {
    update();
  } catch (error) {
    stop();
    throw error;
  }
  return { stop };
}

function startControllers(root, active, settings, options, startup) {
  const { disableTooltips, openAISans, autoHide, largerBars, opaqueMenus, dotHeader } = options;
  active.push(installTransparencyPreset(root, settings));
  active.push(installMarkers(document));
  active.push(installSurfaceMarkers(options.surfaces));
  active.push(installConversationHeader(dotHeader));
  active.push(installStartupReveal(startup));
  const submenus = opaqueMenus ? null : installSubmenuOverlap();
  if (submenus) active.push(submenus);
  active.push(installOverlapBlur(submenus?.schedule, opaqueMenus, settings[10] === true,
    options.translucentToasts));
  if (disableTooltips) active.push(installNativeTooltipSuppression());
  active.push(installPanelFades());
  active.push(installModalArtwork());
  active.push(installInterfaceFont(openAISans));
  active.push(installScrollbars(autoHide, largerBars));
  active.push(installImageLightbox());
}

// Styles for the scroll viewport are owned by its controller.
function viewportStyles() {
  return String.raw`
    /* ChatGPT's turn measurements use firstElementChild's bottom. The first box follows the
      real scroll offset while the glass
      stays pinned. */
    .thread-scroll-container > [data-aero-flow-height] {
      display: block !important;
      position: static !important;
      visibility: hidden !important;
      box-sizing: border-box !important;
      flex: 0 0 auto !important;
      min-height: 0 !important;
      height: attr(data-aero-flow-height px,0px) !important;
      margin: 0 0 calc(0px - attr(data-aero-flow-height px,0px)) !important;
      padding: 0 !important;
      border: 0 !important;
      pointer-events: none;
      overflow-anchor: none;
      contain: strict;
    }
    /* Keep the text legible even during the first frame
      of a question. */
    :is(${questionSelector}):not(#aero-question):not(#aero-guard) {
      background-color: light-dark(rgb(252 252 252 / 96%),rgb(28 28 28 / 96%)) !important;
      background-image: none !important;
    }

    :is(${questionSelector})[data-aero-stationary-glass]:not(#aero-question):not(#aero-guard) {
      background-color: light-dark(rgb(252 252 252 / 60%),rgb(28 28 28 / 60%)) !important;
    }

    .thread-scroll-container[data-aero-range]::after {
      content: "";
      display: block;
      flex: 0 0 auto;
      height: attr(data-aero-range px,0px);
      pointer-events: none;
    }

    .thread-scroll-container > [data-aero-glass-layer] {
      position: sticky !important;
      top: 0 !important;
      box-sizing: border-box !important;
      height: 100% !important;
      min-height: 100% !important;
      flex: 0 0 auto !important;
      overflow: clip !important;
    }

    .thread-scroll-container > [data-aero-glass-layer] > * {
      flex: 0 0 auto !important;
      will-change: transform;
    }
    /* Keep the clipped viewport on a separate layer without promoting
       the entire moving transcript. The actual opacity stays unchanged. */
    .thread-scroll-container > [data-aero-glass-layer][data-aero-resizing] {
      will-change: opacity;
    }
    .thread-scroll-container > [data-aero-glass-layer] > [data-aero-resize-y] {
      will-change: auto;
      transform: translateY(attr(data-aero-resize-y px, 0px)) !important;
    }

    /* Keep the native column in one layout. Switching between flex and grid
       at the edges of sidebar motion rebuilds the whole transcript twice. */
    .thread-scroll-container[data-mcp-app-scroll-host] > [data-aero-fallback-mask="native"] {
      display: grid;
      grid-template-columns: min(100%, attr(data-aero-sidebar-width px, 100%));
      grid-template-rows: 1fr;
      justify-content: center;
    }
    :where([data-aero-fallback-mask] > [data-aero-paint-rect]) {
      clip-path: rect(attr(data-aero-paint-rect type(<length-percentage>+)));
    }
    [data-aero-glass-layer]:not(#aero-viewport),
      .thread-scroll-container[data-aero-glass-viewport]:not(#aero-viewport) {
      mask-image: linear-gradient(to bottom,transparent var(--aero-transcript-header-top,0px), black
          min(var(--aero-scrollbar-start,0px),calc(100% - 40px)),black calc(100% - 40px),rgb(0 0 0 / 88%)
          calc(100% - 18px),rgb(0 0 0 / 58%) calc(100% - 8px),transparent 100%) !important;
    }
    .thread-scroll-container > [data-aero-glass-layer] {
      --aero-transcript-header-top: inherit;
      --aero-scrollbar-start: inherit;
    }

    [data-aero-stationary-glass]:not(#aero-native):not(#aero-double), [data-aero-stationary-glass]
      :is([data-composer-body],[data-composer-utility-rail]):not(#aero-native):not(#aero-double) {
      backdrop-filter: none !important;
    }
  `;
}

const pendingComposer =
  ':is([class~="group/pending-composer"],[class*="PendingHomeComposer-"])';
// Shared by DOM discovery and the generated styles. Do not require translated
// button labels just to recognize the image preview.
const imageDialog = '.codex-dialog:has([data-testid="image-preview-dismiss-area"])';
const imageControls =
  ':is(button,a):is([aria-label="Close image preview"],[aria-label="Download image"],' +
  '[aria-label="Zoom in image"],[aria-label="Zoom out image"])';
// Leave both the visible bubble and its arrow to ChatGPT. Radix can put
// the accessible role on a hidden child rather than on the visible bubble.
const tooltipSurface =
  '[data-slot="tooltip-content"],[role="tooltip"]:not(.sr-only),' +
  '[data-radix-popper-content-wrapper] > [data-side]:not([role="menu"],[role="dialog"],' +
  '[role="listbox"]):has([role="tooltip"])';
const questionSelector =
  '[data-codex-composer-request-navigation],' +
  '[data-question-for-user]:not(:has([data-codex-composer-request-navigation]))';
const panelComposer = '[data-right-panel-composer-overlay-content]';
const detailPanel = '[class~="@container/app-shell-detail-panel"]';
const floatingContent = '[data-floating-chat-surface]';
const quickChat = ':is([data-aero-floating-frame],[data-quick-chat-host],[data-pip-obstacle="quick-chat"])';
const floatingHost = quickChat + ',' + panelComposer;
const quickSurface = quickChat + ' [class*="floatingSurface-"].bg-surface-elevated-secondary';
// The same live aside can sit in a footer or in the banner slot of a
// floating composer outside the app frame. The leading slot permits no role.
const composerNotice =
  ':is([data-thread-scroll-footer],' + floatingHost + ') aside:is(.bg-surface,[role="status"],[role="alert"],' +
  '[data-pip-obstacle="thread-footer-leading"] aside)';
const shieldedEditor = questionSelector + ',' + composerNotice;
// Keep any explicit semantic background (e.g. a danger alert) intact.
const neutralNotice = composerNotice + ':is(.bg-surface,:not([class^="bg-"],[class*=" bg-"]))';
const dotSelector = '.messaging-root.messaging-embedded:not([data-floating])';
const petsTab =
  'button:is([data-settings-panel-slug="pets"], [aria-label="Mini & Pets"])[aria-current="page"]';
const coachmark =
  '[role="dialog"]:is([class*="accentTheme-"],' +
  '.bg-coachmark.pointer-events-auto,:has(button[aria-label="Dismiss coachmark"]))';
const settingsHeader = '.sticky.bg-surface[class*="after:from-surface"]';
const threadViewport = '.thread-scroll-container';
const dotViewport = '.messaging-root .messages-scroll';
const messageViewports = threadViewport + ',' + dotViewport;
// Page.Header owns both attributes even on pages with no search box.
// Page.Content shares its scroller, whether or not a catalog grid wraps it.
const inlinePageScroller = '[data-app-shell-main-surface] [data-app-shell-inline-page-header]';
const inlinePageHeader = inlinePageScroller + ' [data-sticky][data-expand-search]';
// Radix popovers can also have role=dialog. Require a modal owner,
// explicit modality or a native top-layer dialog. Search has its own paint.
const searchDialog = ':is(.command-menu-dialog,.unified-search-dialog)';
const dialogRole = ':is([role="dialog"],[role="alertdialog"])';
const dialogSelector = ':is(dialog:modal,.codex-dialog' + dialogRole + ',' +
  '[aria-modal="true"]' + dialogRole + ',[data-backdrop] > [data-modal-scroll] ' +
  dialogRole + ':not(' + dialogRole + ' *)):not(' + searchDialog +
  ',[data-slot="popover-content"],[aria-modal="false"],[data-stripe-checkout-dialog])';
// A popover may be an empty positioning wrapper around a separate card.
// Only claim the filled panel. Menu variants use the shared shadow or rows.
const paintedPopover = ':is([data-slot="popover-content"],[data-radix-popper-content-wrapper] > [role="listbox"])' +
  ':is(.bg-surface-elevated-secondary,[class~="bg-surface-elevated-secondary/90"])' +
  ':not([role="tooltip"],[data-native-menu-surface],:has([class~="group/summary-panel"]))';
const popoverMenu = paintedPopover + ':is([role="listbox"],[class~="shadow-(--menu-box-shadow)"],' +
  ':has(> [role="menu"]),:has([data-menu-row-content],[role^="menuitem"],[role="option"]))';
const summaryPopup = '[data-slot="popover-content"] [class~="group/summary-panel"]';
// The unstyled composer popover delegates its fill to the formatting or link row.
const selectionBar = '[data-slot="popover-content"][aria-label].select-none > ' +
  '[role="presentation"].bg-surface-elevated-secondary.flex-wrap';
const diffPreview = '[data-radix-popper-content-wrapper] > [data-side]:has([data-testid="diff-preview-scroll"])';

function sidebarPreviewSelector() {
  // Project, thread and artifact previews share a presentation wrapper.
  // The Radix dialog paints the background. Older clients use a scrollable
  // child or a native popover instead.
  return '[data-radix-popper-content-wrapper] > [role="dialog"]:is([aria-label],[aria-labelledby])' +
    ':has(> [role="presentation"][class~="max-h-[inherit]"][class~="rounded-[inherit]"]),' +
    '[class~="[--native-hover-card-width:21rem]"],' +
    '[role="dialog"][aria-label].overflow-visible:has(> .overflow-y-auto' +
    '[class~="max-h-[inherit]"][class~="rounded-[inherit]"])';
}

function opaqueMenuSelector() {
  return ':is([role="menu"],[data-aero-sidebar-overflow],.bg-codex-application-menu,' +
    '[data-aero-opaque-picker],' + popoverMenu + ',' + selectionBar + ',' + sidebarPreviewSelector() + ')' +
    ':not(' + paintedPopover + ' > [role="menu"])';
}

function actionMenuSelector() {
  const picker = '[data-model-picker-view],[data-model-picker-power-slider]';
  return ':is([role="menu"],[data-aero-sidebar-overflow],.bg-codex-application-menu,' +
    popoverMenu + ',' + selectionBar + ')' +
    ':not(' + picker + ',:has(' + picker + '))';
}

// Keep the order of the sheets. Later overrides rely on the cascade.
function styleSections() {
  const desktop = ':root[data-codex-os="win32"][data-codex-window-type="electron"]';
  // These selectors start at :root. Keep panel boundaries in the selector itself
  // so the root and active Settings tab remain visible when matching descendants.
  const glass = desktop + ':not(.electron-opaque)';
  const pageDivider = '[data-aero-space-sticky-header][data-sticky][data-expand-search].border-subtle';
  const meter = ':is(progress[max="100"],[role="progressbar"])';
  const meterCard = '.rounded-2xl.ring-inset';
  const spaceFile = '[data-app-shell-tab-panel-controller][role="tabpanel"][data-tab-id^="spaces-file-"]';
  const previewFallback = 'section.flex.h-full.min-h-0.flex-col.bg-background-artifact-preview:not([aria-label])';
  const settingsShell = ':is([data-settings-panel], main[data-aero-settings-shell])';
  const banner = 'aside.isolate.bg-surface';
  const bannerLayer = '[aria-hidden="true"].absolute.inset-0.-z-10';
  const raisedLayer = bannerLayer + ':is(.bg-surface-elevated,.bg-surface-tertiary)';
  // Appearance uses outlineSurface for dropdowns with a color or theme preview.
  // Leave the app's hover and open fills intact.
  const previewDropdown = 'button.bg-surface.border-default[aria-haspopup="menu"].justify-between';
  const sidebarToggle =
    'button:not(#aero-sidebar-toggle-specificity):is([data-app-shell-sidebar-trigger],' +
    '[aria-controls="app-shell-sidebar"], [aria-label="Hide sidebar"],' +
    '[aria-label="Show sidebar"], [aria-label="Toggle sidebar"])';
  const toggleGroup = '[data-control-group]:has(> ' + sidebarToggle + '):not(:has(button ~ button))';
  // Sidebar shortcuts can opt out of keyboard cycling. Style the outer
  // interactive row once, including New Chat and Search.
  const navRow = '[data-sidebar-cycle-item], [data-sidebar-destination]';
  const shortcut = '.sidebar-item:where(button, a[href], [role="button"], [role="link"])';
  const inactiveRow =
    ':disabled, [aria-disabled="true"], [data-disabled]:not([data-disabled="false"]),' +
    ' .cursor-grabbing, [data-sidebar-thread-drag-overlay], [data-sidebar-row-placeholder]';
  const sidebarHover =
    glass + ' .app-shell-left-panel :is(' + navRow + ', ' + shortcut + '):hover' +
    ':not(' + inactiveRow + ', :where(' + navRow + ', ' + shortcut + ', ' + inactiveRow +
    ') *, #aero-sidebar-hover-priority)';
  // The color picker owns its rounded border and focus ring. The hex text
  // beside the swatch needs to stay transparent, even inside a dialog.
  const fieldExclusions =
    ':not([role="combobox"], :where(.rounded-full > span.rounded-full[aria-hidden="true"] + ' +
    'input.bg-transparent.uppercase.tabular-nums))';
  const dialogFields =
    ':is(input:not([type]), input[type="text"], input[type="search"], input[type="url"], ' +
    'input[type="email"], input[type="tel"], input[type="password"], ' +
    'textarea)' + fieldExclusions;
  const formDialog = ':is(.codex-dialog' + dialogRole + ',[data-aero-glass-dialog]):not(' + searchDialog + ')';
  const portalField = '[data-modal-scroll] ' + formDialog + ' :is([class*="Container-"],.bg-primary-soft)';
  const settingsFields =
    ':is(textarea, input:not([type]), input:is([type="text"], [type="search"], [type="url"], ' +
    '[type="email"], [type="tel"], [type="password"], [type="number"]))' + fieldExclusions;
  const selectedControl =
    ':is([id^="application-menu-trigger-"], [data-control-group] button, ' +
    'button[class*="controlSurface-"]):is(:active, [data-state="open"], [aria-expanded="true"], ' +
    '[aria-pressed="true"], [data-viewer-selected]):not([class*="primary-"])';
  const fileAction =
    'header[data-testid="viewer-header"] [data-control-group] button:is([aria-label="Download"], ' +
    '[aria-label="Share"])[class*="controlSurface-"]';
  const borderlessControl =
    ':is(header[data-testid="viewer-header"] [data-control-group], ' +
    'header[data-testid="viewer-header"] button[class*="controlSurface-"], ' +
    '[data-aero-file-control-menu], ' + quickSurface + ', [data-pip-obstacle="quick-chat"] ' +
    'button[aria-label^="Restore floating chat"], [data-pip-obstacle="quick-chat"] ' +
    '[data-composer-navigation-target="add-context"], [data-aero-mini-add-menu])';
  const messageContent =
    '[data-app-shell-main-surface] :is([data-markdown-text-style], [data-client-defined-widget], ' +
    '[data-thread-navigation-content="attachment"], [data-shared-answer-widget-shell])';
  const excludeMedia =
    ':not(:where(' + tooltipSurface + '))' +
    ':not(img, picture, video, canvas, iframe, webview, [data-message-image], ' +
    '[data-image-presentation], [data-markdown-image-grid], ' +
    '[data-page-image-surface]):not([data-message-image] *, [data-image-presentation] *, ' +
    '[data-markdown-image-grid] *, [data-page-image-surface] *)';
  const imageAction =
    ':is( button[aria-label="Close image preview"], :is(button, a)[aria-label="Download image"], ' +
    'button[aria-label="Previous image"], button[aria-label="Next image"] )';
  const zoomButton = 'button:is([aria-label="Zoom out image"], [aria-label="Zoom in image"])';
  const dotControls =
    '[data-control-group]:is(:has([data-orbit-profile-trigger]),[aria-label="Dot controls"])';

  // Capture unmodified app tokens once. Resolve the same mix in each
  // region so that sidebar and conversation can have independent tints.
  const borderNames = [
    'accent-outline accent-outline-hover accent-soft-alt button-outline',
    'caution-outline caution-outline-hover caution-surface danger-outline',
    'danger-outline-hover danger-surface disabled discovery-outline',
    'discovery-outline-hover discovery-surface info-outline info-outline-hover',
    'info-surface overlay primary-outline primary-outline-hover',
    'primary-soft-alt primary-surface secondary-outline secondary-outline-hover',
    'secondary-soft-alt strong subtle success-outline',
    'success-outline-hover success-surface',
    'warning-outline warning-outline-hover warning-surface',
  ].join(' ').split(' ');
  const borders = ['--color-border', ...borderNames.map((name) => '--color-border-' + name)];
  const baseBorders = borders.map((name) => `--aero-base${name}: var(${name});`).join('\n        ');
  const tintedBorders = borders.map((name) => {
    const base = `var(--aero-base${name})`;
    return `${name}: color-mix(in srgb,${base},rgb(from ${base} r g b / 0.5) var(--aero-border-ramp));`;
  }).join('\n        ');

  // The profile heatmap supplies --profile-usage-level-0 through -4.
  const activityLevels = Array.from({ length: 5 }, (_, level) => `
      ${glass}
        [data-app-shell-main-surface] [data-profile-scroll]
        [class*="cell-"][class*="--profile-usage-level-${level})"] {
        --aero-activity-tone: var(--profile-usage-level-${level});
      }
      `).join('');
  return [
    ['adopted-frame', String.raw`
      /* Use the app's frame as the one continuous tint behind the toolbar,
         sidebar, gutter and rounded chat surface. No extra strip or overlay. */
      ${glass} [data-app-shell-frame] {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass} [data-app-shell-frame][data-app-shell-page-surface="true"] {
        background-color: var(--aero-chrome-fill) !important;
      }

      /* The shared backing can paint its solid fill on ::before. Keep the
         tint on the backing itself and leave the ::after outline intact. */
      ${glass} [data-app-shell-frame]
        :is(.app-shell-left-panel, [data-app-shell-main-surface],
            [data-app-shell-surface-backing]),
      ${glass} [data-app-shell-frame] [data-app-shell-surface-backing]::before {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass} [data-app-shell-frame][data-app-shell-page-surface="true"]
        [data-app-shell-surface-backing] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas)
            var(--aero-backing-tint), transparent) !important;
      }

      /* Chat and Code Review already share the shell backing. The tab
         stack adds a solid fill. Inactive tabs stay mounted when switching
         to a browser or file, so only match the active panel. */
      ${glass} [data-app-shell-frame][data-app-shell-page-surface="true"]
        [data-app-shell-main-surface] [data-app-shell-tabs] >
        :has(> [data-app-shell-tab-panel-controller]:is([data-tab-id^="sidechat"],
          [data-tab-id^="code-review:"]):not([hidden], [inert], [aria-hidden="true"])) {
        background-color: transparent !important;
      }

      /* Ease the background to the edge during the first half of the
         300 ms sidebar collapse. Opening and dragging still follow the
         live panel width without a second transition. */
      @media (prefers-reduced-motion: no-preference) {
        ${glass} [data-app-shell-frame][data-app-shell-page-surface="true"][data-app-shell-sidebar-open="false"]
          [data-app-shell-workspace] > [data-app-shell-surface-backing] {
          transition: inset-inline-start 150ms cubic-bezier(0.34, 0, 0.16, 1);
        }
      }

      /* If the chat is clearer than the chrome, a continuous base would
         darken it. Fill outside the real rounded surface in the workspace
         row. Clip the top and bottom so the title bar receives tint once. */
      ${glass}[data-aero-exterior-tint] [data-app-shell-frame][data-app-shell-page-surface="true"] {
        background-color: transparent !important;
      }

      ${glass}[data-aero-exterior-tint] [data-app-shell-frame][data-app-shell-page-surface="true"]
        [data-app-shell-surface-backing]::before {
        content: "";
        position: absolute;
        inset: 0;
        border-radius: inherit;
        box-shadow: 0 0 0 100vmax var(--aero-chrome-fill);
        clip-path: inset(0 -100vmax);
        pointer-events: none;
      }

      ${glass}[data-aero-exterior-tint] [data-app-shell-frame] > :has(> [role="menubar"]),
        ${glass} [data-app-shell-frame]:not([data-app-shell-page-surface="true"])
        > :has(> [role="menubar"]),
        ${glass} [data-app-shell-frame]:not([data-app-shell-page-surface="true"])
        .app-shell-left-panel {
        background-color: var(--aero-chrome-fill) !important;
        background-image: none !important;
      }

      ${glass}[data-aero-readability="semi"]
        main[data-aero-settings-shell]:not([data-app-shell-page-surface="true"] *) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas)
            var(--aero-chat-tint), transparent) !important;
      }
    `],

    ['aero-standard-modal-focus', String.raw`
      ${glass} [data-app-shell-frame][data-aero-modal-focus] {
        filter: blur(4px) !important;
      }

      ${glass} .codex-dialog-overlay:has(~ [data-aero-glass-dialog]),
      ${glass} [data-backdrop] > :has(+ [data-modal-scroll] [data-aero-glass-dialog]),
      ${glass} dialog:modal[data-aero-glass-dialog]::backdrop {
        background-color: rgba(0, 0, 0, 0.08) !important;
        background-image: none !important;
        backdrop-filter: none !important;
      }
    `],

    ['aero-modal-text-fields', String.raw`
      ${desktop} ${formDialog} ${dialogFields},
        ${desktop} ${formDialog}
        :is([data-slot="input-wrapper"], [data-input-wrapper], div.border):has(> ${dialogFields}) {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${desktop} ${formDialog} ${dialogFields} {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 25%, transparent)
            !important;
      }

      ${desktop} ${formDialog} ${dialogFields}:focus-visible {
        outline: light-dark(rgba(90, 95, 104, 0.24), rgba(190, 194, 202, 0.24)) solid 1px !important;
        outline-offset: -1px !important;
        box-shadow: none !important;
      }
    `],

    ['aero-code-header', String.raw`
      ${glass}
        [data-app-shell-main-surface] [data-code-block] >
        [data-markdown-copy]:has([data-code-block-controls]),
        ${glass}
        [data-app-shell-main-surface] [data-code-block] > [class*="ActionBar-"] {
        background-color: transparent !important;
        background-image: none !important;
      }
    `],

    ['aero-composer-focus-fill', String.raw`
      ${glass}
        [data-codex-composer-root][data-composer-placement="home"]:has([data-composer-utility-rail]):focus-within {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 35%, transparent)
            !important;
      }
    `],

    ['aero-search-scrollbar', String.raw`
      :root[data-aero-search-open] [data-app-shell-main-surface]
        .thread-scroll-container {
        scrollbar-color: transparent transparent !important;
      }

      :root[data-aero-search-open] [data-app-shell-main-surface]
        .thread-scroll-container::-webkit-scrollbar-thumb {
        background: transparent !important;
      }
    `],

    ['aero-summary-no-slide', String.raw`
      [data-slot="popover-content"] > div:has(> :is([data-pip-obstacle="thread-summary-panel-popover"],
        [class*="--thread-summary-panel-available-height"])) {
        transform: none !important;
      }
    `],

    // Side chat omits the optional picture-in-picture obstacle marker.
    // Paint the card and sticky rows before the first blur measurement.
    ['aero-summary-stable-fill', String.raw`
      ${glass}
        ${summaryPopup} {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        background-image: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        ${summaryPopup} .sticky,
        ${glass}
        ${summaryPopup} .sticky::before {
        background-color: transparent !important;
        background-image: none !important;
      }
    `],

    ['aero-share-dialog-fill', String.raw`
      ${glass}
        [data-aero-share-overlay] ~ .codex-dialog[role="dialog"] {
        background-color: color-mix(in srgb, var(--color-surface-elevated-secondary,
            var(--color-surface, Canvas)) 80%, transparent) !important;
      }
    `],

    ['aero-share-preview-opacity', String.raw`
      ${glass}
        [data-aero-share-overlay] ~ .codex-dialog[role="dialog"]
        [role="img"][aria-label^="Preview of the"] {
        opacity: 0.8 !important;
      }
    `],

    ['aero-section-headers', String.raw`
      ${glass}
        [data-app-shell-main-surface] [data-sticky][data-expand-search],
        ${glass}
        [data-app-shell-main-surface] [data-sticky][data-expand-search]:not([data-aero-space-sticky-header])::before {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass} ${inlinePageHeader}:not([data-aero-space-sticky-header])::before {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) var(--aero-header-tint),
            transparent) !important;
      }

      /* Chromium clips the sticky border at the actual scrollbar, even
         with a transparent track. Keep its space and paint it once on
         the full-width header layer, outside the scroller's clip. */
      @media (forced-colors: none) {
        ${glass} [data-aero-space-shared-header] ${pageDivider} {
          border-bottom-color: transparent !important;
        }
        ${glass} [data-aero-space-shared-header] > [data-aero-conversation-header]:has(
          ~ * ${pageDivider})::after {
          content: "";
          position: absolute;
          visibility: visible;
          inset: auto 0 0;
          border-bottom: 1px solid var(--color-border-subtle);
        }
      }

      ${glass} [data-app-shell-frame] [data-app-shell-surface-backing][data-aero-page-band] {
        --aero-band-color: color-mix(in srgb, var(--color-surface, Canvas) var(--aero-header-tint), transparent);
        background-image: linear-gradient(var(--aero-band-color), var(--aero-band-color)) !important;
        background-position: left top !important;
        background-size: 100% var(--aero-page-band) !important;
        background-repeat: no-repeat !important;
      }
    `],

    ['aero-space-results', String.raw`
      /* Page.Content owns the full-height backing in list, grid and
         empty states. Leave preview tiles and row feedback intact. */
      ${glass} ${inlinePageScroller} .bg-surface.min-h-full.w-full.flex-1.flex-col:not(
        [data-document-preview-frame] *, [data-page-preview-content] *, [role="dialog"] *) {
        background-color: transparent !important;
      }

      /* Secondary actions in the header and carousel use the same
         circular surface. Leave active, pressed and primary buttons alone. */
      ${glass} ${inlinePageScroller} button[aria-label].rounded-full.border-default.bg-surface:not(
        :hover, :active, [aria-pressed="true"], [aria-expanded="true"], [data-state="open"]) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 35%, transparent) !important;
      }
    `],

    ['aero-file-viewer-mini-composer', String.raw`
      ${glass}
        header[data-testid="viewer-header"] [data-control-group] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
      }

      ${glass}
        header[data-testid="viewer-header"] [data-control-group]::before {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass} ${quickSurface} {
        --aero-mini-composer-fill: 25%;
        background-color: color-mix(in srgb, var(--color-surface, Canvas)
            var(--aero-mini-composer-fill), transparent) !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass} ${quickChat}:focus-within :is(${quickSurface}),
      ${glass}[data-aero-panel-composer-focus] ${quickSurface} {
        --aero-mini-composer-fill: 35%;
      }

      /* A detached overlay can form a separate backdrop root. Without a
         matched pane, its own CSS blur cannot guarantee readable controls.
         Back only the painted notice and editor, never the spacing wrapper. */
      ${glass} [data-aero-floating-frame]
        :is(${neutralNotice}, ${quickSurface}):not([data-aero-stationary-glass]),
      ${glass} [data-aero-floating-frame] [data-floating-chat-surface]
        [data-composer-body]:not([data-aero-stationary-glass], [data-aero-stationary-glass] *,
        [data-thread-scroll-footer] *) {
        background-color: var(--color-surface,Canvas) !important;
      }
    `],

    ['aero-file-control-states', String.raw`
      ${glass}
        button[class*="controlSurface-"]:not([class*="primary-"]),
        ${glass}
        [data-aero-file-control-menu] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        background-image: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass} ${selectedControl} {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        background-image: none !important;
      }

      ${glass} ${selectedControl}::before,
        ${glass} ${selectedControl}::after,
        ${glass}
        [data-aero-file-control-menu]::before,
        ${glass}
        [data-aero-file-control-menu]::after {
        background-color: transparent !important;
        background-image: none !important;
      }
    `],

    ['aero-file-actions-single-layer', String.raw`
      ${glass} ${fileAction},
        ${glass} ${fileAction}:is(:active, [data-state="open"],
        [aria-expanded="true"], [aria-pressed="true"], [data-viewer-selected]) {
        background: transparent !important;
        backdrop-filter: none !important;
      }

      ${glass} ${fileAction}:is(:hover, :active, [data-state="open"],
        [aria-expanded="true"], [aria-pressed="true"]):enabled:not([aria-disabled="true"])::after {
        background-color: color-mix(in srgb, currentcolor 8%, transparent 92%) !important;
      }
    `],

    ['aero-notification-popups', String.raw`
      /* Sonner unmounts after 200ms, before the app's relaxed 300ms
         transition finishes. Swipe dismissal has its own animation. */
      @media (prefers-reduced-motion: no-preference) {
        ${glass} .codex-toast-area
          [data-sonner-toast][data-removed="true"]:not([data-swipe-out="true"]):has([data-aero-local-blur]) {
          transition-duration: min(var(--transition-duration-moderate, .2s), .2s) !important;
        }
      }
      /* Paint each toast once. Sonner's extra backing would stack a white
         surface under the status tint and hide the blurred frame. */
      ${glass} .codex-toast-area [data-sonner-toast]
        :has(> .alert-root[data-aero-local-blur]) {
        background: none !important;
      }
      ${glass} .codex-toast-area [data-sonner-toast] [data-aero-local-blur] {
        border-color: transparent !important;
        --aero-toast-base: var(--color-surface-elevated-secondary, var(--color-surface, Canvas));
        background: rgb(from var(--aero-toast-base) r g b / 50%) !important;
      }
      ${glass} .codex-toast-area .alert-root[data-aero-local-blur] {
        &.bg-neutral-solid {
          background-color: rgb(from var(--color-background-neutral-solid) r g b / 60%) !important;
        }
        &:is(.bg-success-solid, .bg-success-surface) {
          --aero-toast-hue: var(--color-background-success-solid);
        }
        &:is(.bg-warning-solid, .bg-warning-surface) {
          --aero-toast-hue: var(--color-background-warning-solid);
        }
        &:is(.bg-danger-solid, .bg-danger-surface) {
          --aero-toast-hue: var(--color-background-danger-solid);
        }
        &:is(.bg-success-solid, .bg-success-surface, .bg-warning-solid,
            .bg-warning-surface, .bg-danger-solid, .bg-danger-surface) {
          --aero-toast-opacity: calc(46% + var(--aero-chat-tint) * .16);
          background-color: light-dark(
            hsl(from var(--aero-toast-hue) h 100% clamp(42, l, 50) / var(--aero-toast-opacity)),
            hsl(from var(--aero-toast-hue) h 100% clamp(26, calc(l * .75), 40) / var(--aero-toast-opacity))
          ) !important;
          color: light-dark(black, white) !important;
        }
      }
    `],
    ['aero-borderless-controls-settings', String.raw`
      ${glass} ${borderlessControl},
        ${glass} ${borderlessControl}::before,
        ${glass} ${borderlessControl}::after {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass} ${borderlessControl}:focus-visible {
        outline-offset: 2px;
        outline: color-mix(in srgb, currentcolor 22%, transparent 78%) solid 1px !important;
      }

      ${glass}[data-aero-settings-view]
        main[data-aero-settings-shell],
        ${glass}[data-aero-settings-view]
        main[data-aero-settings-shell] :is(.electron\:bg-surface, .absolute.inset-0.bg-surface) {
        background-color: transparent !important;
        background-image: none !important;
      }
    `],

    ['aero-space-notifications', String.raw`
      ${glass}
        [data-aero-space-notifications] {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 45%,transparent) !important;
        background-image: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-aero-space-notifications][data-aero-glass-menu] {
        backdrop-filter: none !important;
      }

      ${glass}
        [data-aero-space-notifications][data-aero-glass-menu][role="dialog"][data-state="open"] {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 45%,transparent) !important;
        backdrop-filter: none !important;
      }
    `],

    ['aero-portal-modal-fields', String.raw`
      /* The portal variant paints its text and multi-value fields on
         a surrounding container. Give the group one fill and focus ring. */
      ${glass} ${portalField}:has(${dialogFields}) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 25%, transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass} ${portalField} ${dialogFields} {
        background-color: transparent !important;
        outline: none !important;
      }

      ${glass} ${portalField}:has(${dialogFields}:focus-visible) {
        outline-offset: -1px;
        outline: light-dark(rgba(90, 95, 104, 0.48), rgba(190, 194, 202, 0.48)) solid 1px !important;
      }
    `],

    ['aero-readability-preview', String.raw`
      ${glass}
        .unified-search-dialog[role="dialog"] [cmdk-root][role="presentation"][data-aero-glass-menu] {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 50%,transparent) !important;
      }

      ${glass}
        .codex-dialog-overlay:has(~ .unified-search-dialog[data-state="open"]) {
        background-color: rgba(0, 0, 0, 0.04) !important;
        background-image: none !important;
        backdrop-filter: none !important;
      }

      ${glass}[data-aero-readability="semi"]
        [data-app-shell-main-surface] [data-code-block] {
        background-color: color-mix(in srgb,var(--color-surface-elevated-secondary,
            var(--color-surface,Canvas)) 85%,transparent) !important;
      }

      ${glass}[data-aero-readability="semi"]
        [data-app-shell-main-surface] [data-code-block] :is(header, [data-code-block-header]) {
        background-color: transparent !important;
      }

      ${glass}[data-aero-readability="semi"]
        :is([data-document-preview-frame], [data-page-preview-content], [data-markdown-preview-content]) {
        background-color: var(--color-surface,Canvas) !important;
      }
    `],

    ['aero-shared-border-ramp', String.raw`
      :root[data-windhawk-untinted-aero] {
        /* Menus live outside the frame. Resolve the sidebar color once for both trees.
           The custom slider overrides the preset percentage on the root element. */
        --aero-chrome-fill: color-mix(in srgb, var(--color-surface, Canvas)
            var(--aero-chrome-tint), transparent);
        --aero-border-ramp: clamp(0%,calc((var(--aero-chat-tint, 0%) - 70%) / 0.3),100%);
        ${baseBorders}
      }

      :root[data-windhawk-untinted-aero] body {
        ${tintedBorders}
      }

      :root[data-windhawk-untinted-aero] .app-shell-left-panel {
        --aero-border-ramp: clamp(0%,calc((var(--aero-chrome-tint) - 70%) / 0.3),100%);
        ${tintedBorders}
      }

      :root[data-windhawk-untinted-aero] [data-composer-body]:not(#aero-composer-edge),
        :root[data-windhawk-untinted-aero]
        ${pendingComposer}:not(:has([data-composer-body])):not(#aero-composer-edge) {
        box-shadow: inset 0 0 0 1px rgb(from color-mix(in srgb,currentColor 42%,var(--color-surface,
            Canvas)) r g b / calc(var(--aero-border-ramp) * 0.5)) !important;
      }

      @media (min-width:40rem) {
        :root[data-windhawk-untinted-aero]
          [data-composer-surface-variant]:has([data-responsive-home-utility-bar]
          [data-chatgpt-project-picker]):not(#aero-composer-edge) {
          box-shadow: inset 0 0 0 1px rgb(from color-mix(in srgb,currentColor 42%,
              var(--color-surface,Canvas)) r g b / calc(var(--aero-border-ramp) * 0.5)) !important;
        }

        :root[data-windhawk-untinted-aero]
          [data-composer-surface-variant]:has([data-responsive-home-utility-bar]
          [data-chatgpt-project-picker]):not(#aero-composer-edge) [data-composer-body] {
          box-shadow: none !important;
        }
      }
    `],

    ['aero-plugin-install-cards', String.raw`
      ${glass}
        [data-app-shell-main-surface] .rounded-xl.bg-surface:has(> [data-plugin-impression-id]) {
        --aero-plugin-card-fill: 50%;
        background-color: color-mix(in srgb,var(--color-surface,Canvas) var(--aero-plugin-card-fill),
            transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}[data-aero-readability="semi"]
        [data-app-shell-main-surface] .rounded-xl.bg-surface:has(> [data-plugin-impression-id]) {
        --aero-plugin-card-fill: 85%;
      }
    `],

    ['aero-sidebar-toggle-fill', String.raw`
      ${glass} ${toggleGroup},
        ${glass} ${toggleGroup}::before,
        ${glass} ${toggleGroup}::after,
        ${glass} ${sidebarToggle},
        ${glass} ${sidebarToggle}::before,
        ${glass} ${sidebarToggle}::after {
        background-color: transparent !important;
        background-image: none !important;
        box-shadow: none !important;
      }

      ${glass}
        ${sidebarToggle}:enabled:hover:not([aria-disabled="true"]) {
        background-color: color-mix(in srgb, currentcolor 8%, transparent 92%) !important;
      }

      ${glass}
        ${sidebarToggle}:enabled:active:not([aria-disabled="true"]) {
        background-color: color-mix(in srgb, currentcolor 14%, transparent 86%) !important;
      }

      ${glass} ${sidebarToggle}:focus-visible {
        outline-offset: 1px;
        outline: color-mix(in srgb, currentcolor 35%, transparent 65%) solid 1px !important;
      }
    `],

    ['aero-chat-notice-borderless', String.raw`
      ${glass} ${neutralNotice}[data-aero-stationary-glass] {
        border-color: transparent !important;
        box-shadow: none !important;
      }
    `],

    ['aero-chat-card-composer-outlines', String.raw`
      ${glass}
        [data-app-shell-main-surface] :is(.group.isolate.rounded-2xl.ring-border:has(> .grid >
        button.row-start-1), [data-codex-composer-root], [data-composer-body],
        [data-composer-surface-variant], [class*="ComposerModeSurface-"]),
        ${glass}
        [data-app-shell-main-surface] :is(.group.isolate.rounded-2xl.ring-border:has(> .grid >
        button.row-start-1), [data-codex-composer-root], [data-composer-body],
        [data-composer-surface-variant], [class*="ComposerModeSurface-"])::before,
        ${glass}
        [data-app-shell-main-surface] :is(.group.isolate.rounded-2xl.ring-border:has(> .grid >
        button.row-start-1), [data-codex-composer-root], [data-composer-body],
        [data-composer-surface-variant], [class*="ComposerModeSurface-"])::after {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}
        .group.isolate.rounded-2xl.ring-border:has(> .grid > .row-start-1),
        ${glass}
        .group.isolate.rounded-2xl.ring-border:has(> .grid > .row-start-1)::before,
        ${glass}
        .group.isolate.rounded-2xl.ring-border:has(> .grid > .row-start-1)::after {
        box-shadow: none !important;
        border-color: transparent !important;
      }
    `],

    ['aero-sidebar-overflow', String.raw`
      /* The three-dot menu has its own actions and keyboard handling. Match
         the right-click rows without synthesizing a contextmenu event. */
      ${glass} [data-aero-recents-menu][role="menu"][data-compact] {
        --menu-item-padding: var(--app-menu-item-padding, calc(var(--spacing, 4px) * 1.5));
        --menu-row-height: var(--app-menu-item-height, 0px);
      }

      ${glass}
        .app-shell-left-panel :is(button, a, [role="button"]):is(:active, [data-state="open"],
        [aria-expanded="true"], :focus:not(:focus-visible)),
        ${glass}
        .app-shell-left-panel :is(button, a, [role="button"]):is(:active, [data-state="open"],
        [aria-expanded="true"], :focus:not(:focus-visible))::before,
        ${glass}
        .app-shell-left-panel :is(button, a, [role="button"]):is(:active, [data-state="open"],
        [aria-expanded="true"], :focus:not(:focus-visible))::after,
        ${glass}
        [data-aero-sidebar-menu] {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}
        .app-shell-left-panel :is(button, a, [role="button"]):is(:active, [data-state="open"],
        [aria-expanded="true"], :focus:not(:focus-visible)):not(:focus-visible) {
        outline: none !important;
      }
    `],

    ['aero-borderless-popovers', String.raw`
      ${glass}
        :is([data-aero-glass-menu]:not([data-aero-glass-dialog], .codex-dialog, [cmdk-root]),
        [data-aero-file-control-menu], [data-aero-mini-add-menu], [data-aero-sidebar-menu]),
        ${glass}
        :is([data-aero-glass-menu]:not([data-aero-glass-dialog], .codex-dialog, [cmdk-root]),
        [data-aero-file-control-menu], [data-aero-mini-add-menu], [data-aero-sidebar-menu])::before,
        ${glass}
        :is([data-aero-glass-menu]:not([data-aero-glass-dialog], .codex-dialog, [cmdk-root]),
        [data-aero-file-control-menu], [data-aero-mini-add-menu], [data-aero-sidebar-menu])::after {
        border-color: transparent !important;
        box-shadow: none !important;
      }
    `],

    ['aero-announcements', String.raw`
      /* Neutral announcements paint both the aside and an inset layer.
         Leave status colors, actions and unrelated review cards intact. */
      @media (forced-colors: none) and (prefers-contrast: no-preference) {
        ${glass} [data-app-shell-main-surface]
          ${banner}:has(> ${raisedLayer}, > ${bannerLayer}.bg-transparent) {
          background-color: color-mix(in srgb,var(--color-surface,Canvas)
              var(--aero-banner-opacity,20%),transparent) !important;
          border-color: transparent !important;
          box-shadow: none !important;
          backdrop-filter: blur(10px) !important;
        }
        ${glass} [data-app-shell-main-surface] ${banner}:has(> ${raisedLayer}) {
          --aero-banner-opacity: 35%;
        }
        ${glass} [data-app-shell-main-surface] ${banner} > ${raisedLayer} {
          background-color: transparent !important;
        }
      }
    `],

    ['aero-shared-settings-shell', String.raw`
      ${glass} main[data-aero-settings-shell],
      ${glass} ${settingsShell} :is([class~="electron:bg-surface"], .absolute.inset-0.bg-surface),
      /* Fixed footer after the scrolling settings page, including Skydive. */
      ${glass} ${settingsShell} .scrollbar-stable.overflow-y-auto + .bg-surface.px-panel {
        background-color: transparent !important;
        background-image: none !important;
      }

    `],

    ['aero-search-apps-glass', String.raw`
      ${glass}
        .bg-page-search:has(> input:not([type="hidden"])) {
        background: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }
    `],

    ['aero-settings-glass-controls', String.raw`
      ${glass} ${settingsShell} ${previewDropdown}:not([data-state="open"], :enabled:not([aria-disabled="true"]):hover),
      ${glass} ${settingsShell}
        :is(aside.bg-surface.border, [role="alert"].bg-surface.border, [role="status"].bg-surface.border,
        button.bg-background-neutral-soft-alpha[aria-haspopup],
        [role="combobox"].bg-background-neutral-soft-alpha, select, [role="tablist"][class*="bg-surface"]
        [role="tab"][aria-selected="true"]) {
        background-color: color-mix(in srgb,var(--aero-settings-glass-tone,var(--color-surface,
            Canvas)) var(--aero-settings-info-opacity,35%),transparent) !important;
        background-image: none !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass} ${settingsShell}
        aside.bg-surface.border:has(> [class~="bg-background-caution-solid/15"]) {
        --aero-settings-glass-tone: var(--color-background-caution-solid,#d89026);
      }

      ${glass} ${settingsShell} aside.bg-surface.border >
        [class~="bg-background-caution-solid/15"] {
        background-color: transparent !important;
      }

      ${glass} ${settingsShell}
        [role="tablist"][class*="bg-surface"] [role="tab"][aria-selected="true"] {
        --aero-settings-glass-tone: currentColor;
      }

      ${glass} ${settingsShell} ${previewDropdown}:focus-visible,
      ${glass} ${settingsShell}
        :is(aside.bg-surface.border, [role="alert"].bg-surface.border, [role="status"].bg-surface.border,
        button.bg-background-neutral-soft-alpha[aria-haspopup],
        [role="combobox"].bg-background-neutral-soft-alpha, select, [role="tablist"][class*="bg-surface"]
        [role="tab"][aria-selected="true"]):focus-visible {
        outline-offset: 1px;
        outline: color-mix(in srgb, currentcolor 32%, transparent 68%) solid 1px !important;
      }
    `],

    ['aero-settings-text-fields', String.raw`
      ${glass} ${settingsShell} ${settingsFields},
        ${glass} ${settingsShell}
        :is([data-slot="input-wrapper"], [data-input-wrapper], [class*="Container-"].border,
        .bg-page-search):has(> ${settingsFields}) {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 35%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        outline: none !important;
      }

      ${glass} ${settingsShell} ${settingsFields}:focus,
        ${glass} ${settingsShell}
        :is([data-slot="input-wrapper"], [data-input-wrapper], [class*="Container-"].border,
        .bg-page-search):has(> ${settingsFields}):focus-within {
        outline-offset: -1px;
        outline: light-dark(rgba(90, 95, 104, 0.48), rgba(190, 194, 202, 0.48)) solid 1px !important;
      }

      ${glass} ${settingsShell}
        :is([data-slot="input-wrapper"], [data-input-wrapper], [class*="Container-"].border,
        .bg-page-search):has(> ${settingsFields}) > ${settingsFields} {
        background-color: transparent !important;
        outline: none !important;
      }
    `],

    ['aero-settings-glass-fill', String.raw`
      ${glass} ${settingsShell} .bg-page-search:has(>
        input), ${glass}
        [data-aero-settings-popup][data-aero-glass-menu][role="menu"][data-state="open"] {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 35%,transparent) !important;
      }
    `],

    ['aero-settings-info-fill', String.raw`
      @property --aero-settings-info-opacity {
        syntax: "<percentage>";
        inherits: false;
        initial-value: 35%;
      }

      ${glass} ${settingsShell}
        :is(aside.bg-surface.border, [role="alert"].bg-surface.border, [role="status"].bg-surface.border) {
        --aero-settings-info-opacity: 50%;
      }
    `],

    ['aero-settings-headers-mini-writing', String.raw`
      ${glass}
        [data-settings-panel] ${settingsHeader},
        ${glass}
        [data-settings-panel] ${settingsHeader}::before,
        ${glass}
        [data-settings-panel] ${settingsHeader}::after {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-settings-panel] ${settingsHeader} :is(button,
        .border-primary-outline:has(> input)),
        ${glass}[data-aero-pets-open]
        [data-settings-panel] :is(button:not([role="switch"], :has(> .rounded-2xl.bg-surface.border)),
        .rounded-2xl.bg-surface.border, [data-avatar-overlay-material]) {
        background: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-settings-panel] ${settingsHeader} button.bg-primary-solid {
        color: var(--color-text,CanvasText) !important;
      }

      ${glass}
        [data-settings-panel] ${settingsHeader}
        .border-primary-outline:has(> input) > input {
        background: transparent !important;
        outline: none !important;
        box-shadow: none !important;
      }

      ${glass}
        [data-settings-panel] ${settingsHeader}
        .border-primary-outline:has(> input:focus) {
        outline-offset: -1px;
        outline: light-dark(rgba(90, 95, 104, 0.48), rgba(190, 194, 202, 0.48)) solid 1px !important;
      }

      ${glass}[data-aero-pets-open]
        [data-settings-panel] .rounded-2xl.bg-surface.border-strong {
        background-color: color-mix(in srgb,var(--color-accent,Canvas) 20%,transparent) !important;
      }

      ${glass}
        [data-settings-panel] ${settingsHeader} button:enabled:hover,
        ${glass}[data-aero-pets-open]
        [data-settings-panel] button:enabled:hover:not([role="switch"], :has(>
        .rounded-2xl.bg-surface.border)) {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 28%,transparent) !important;
      }

      ${glass}
        [data-settings-panel] :is([data-settings-search-entry="git-commit-instructions"],
        [data-settings-search-entry="git-pull-request-instructions"]) > section > :first-child {
        border-bottom-color: transparent !important;
      }

      ${glass}
        [data-settings-panel] fieldset > section >
        :first-child:has([data-settings-search-entry="pets-create-mini"]) {
        border-bottom-color: transparent !important;
      }
    `],

    ['aero-plan-limits-glass', String.raw`
      ${glass}
        [data-settings-panel] section:has(${meterCard} ${meter}) > :first-child {
        border-bottom-color: transparent !important;
      }
    `],

    ['aero-settings-usage-resets-toggles', String.raw`
      /* The progress meter belongs to its card. Its position can
         change when the section adds a notice or another wrapper. */
      ${glass} [data-settings-panel] section ${meterCard}:has(${meter}),
      ${glass} [data-settings-panel] .rounded-2xl.ring-inset.ring-border-subtle {
        background: color-mix(in srgb,var(--color-surface,Canvas) 50%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-settings-panel] [role="tablist"].flex.min-w-0.items-center > :has(> [role="tab"]) >
        [role="tab"],
        ${glass}
        [data-settings-panel] section:has(> [data-settings-search-entry="usage-limit-resets"])
        [role="tabpanel"] button.bg-text\/5 {
        background: color-mix(in srgb,var(--aero-settings-track-tone,var(--color-surface,Canvas))
            35%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-settings-panel] [role="tablist"].flex.min-w-0.items-center
        [role="tab"][aria-selected="true"] {
        --aero-settings-track-tone: var(--color-accent,currentColor);
      }
    `],

    ['aero-settings-switches', String.raw`
      ${glass}
        [data-settings-panel] [role="switch"] > span:first-child {
        background: color-mix(in srgb,var(--aero-settings-track-tone,var(--color-surface,Canvas))
            35%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
        --aero-settings-track-tone: var(--color-text,CanvasText);
      }

      ${glass}
        [data-settings-panel] [role="switch"] > span:first-child > span {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}
        [data-settings-panel] [role="switch"][aria-checked] > span:first-child {
        background-color: color(from currentcolor srgb r g b / 0.55) !important;
        background-image: none !important;
        border-color: transparent !important;
      }

      ${glass}
        [data-settings-panel] [role="switch"][aria-checked="true"] > span:first-child {
        --aero-settings-track-tone: var(--color-accent,#3a83f7);
        background-color: color-mix(in srgb,var(--color-accent,#3a83f7) 55%,transparent) !important;
      }
    `],

    // Available and History share the same container. Keep both panels clear.
    ['aero-full-reset-clear', String.raw`
      ${glass}
        [data-settings-panel] section:has(> [data-settings-search-entry="usage-limit-resets"])
        [role="tabpanel"] {
        border-color: transparent !important;
        box-shadow: none !important;
        background: transparent !important;
        backdrop-filter: none !important;
      }

      /* Nested reset rows retain the card inset even when Settings removes row padding. */
      ${glass}
        [data-settings-panel] section:has(> [data-settings-search-entry="usage-limit-resets"])
        [role="tabpanel"] > :not(:last-child)::after {
        inset-inline: 0 !important;
      }
    `],

    ['aero-settings-clear-tablists', String.raw`
      ${glass} ${settingsShell} [role="tablist"] {
        background: transparent !important;
        backdrop-filter: none !important;
        box-shadow: none !important;
        border-color: transparent !important;
      }
    `],

    ['aero-settings-content-fade', String.raw`
      ${glass}
        [data-settings-panel] [data-aero-settings-fade] {
        mask-image: linear-gradient(to bottom, transparent var(--aero-settings-fade-start), black
            var(--aero-settings-fade-end)) !important;
        mask-repeat: no-repeat !important;
      }
    `],

    ['aero-illustrated-modal-fill', String.raw`
      ${glass}
        [data-aero-illustrated-modal]:not(#aero-illustrated-modal-style-anchor) {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 80%,transparent) !important;
      }
    `],

    ['aero-ui-font-preview', String.raw`
      ${desktop}[data-aero-ui-font="openai"]
        [data-aero-ui-font-text],
        ${desktop}[data-aero-ui-font="openai"]
        [data-aero-ui-font-toggle],
        ${desktop}[data-aero-ui-font="openai"]
        [data-aero-ui-font-placeholder]::placeholder {
        font-family: var(--font-openai-sans,"OpenAI Sans","Segoe UI",sans-serif) !important;
      }

      [data-aero-ui-font-toggle] {
        app-region: no-drag;
        margin-inline-start: auto;
        padding: 3px 9px;
        border-radius: 6px;
        background: color-mix(in srgb, currentcolor 8%, transparent 92%);
        white-space: nowrap;
      }

      [data-aero-ui-font-toggle]:focus-visible {
        outline: currentcolor solid 1px;
      }
    `],

    ['aero-semi-dialog-fill', String.raw`
      ${glass}[data-aero-readability="semi"]
        [data-aero-glass-dialog]:not(#aero-semi-dialog-priority) {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 80%,transparent) !important;
      }
    `],

    ['aero-large-heading-font', String.raw`
      ${desktop} :is(h1.font-openai-sans,
        [data-settings-panel] h1, [data-app-shell-main-surface] h1, [data-app-shell-main-surface] :is(h2,
        [role="heading"]):is(.heading-lg, .heading-xl, .text-heading-lg, .text-heading-xl),
        [data-aero-greeting] :is(h1, h2, [role="heading"]), [role="dialog"] :is(.heading-dialog,
        h1.heading-lg, h2.heading-lg)):not(:is([data-markdown-text-style], [data-markdown-content],
        [data-message-author-role], ${transcriptContent}, [data-document-preview-frame],
        [data-page-preview-content], [data-file-viewer-content], [data-code-block], [contenteditable])
        :where(h1, h2, [role="heading"], .heading-dialog)) {
        font-weight: 700 !important;
      }
    `],

    ['aero-sidebar-heading-font', String.raw`
      ${desktop} .app-shell-left-panel [data-app-action-sidebar-section-toggle] > span {
        font-weight: 700 !important;
      }
    `],

    ['aero-dark-semi-dialog-fill', String.raw`
      ${desktop}[data-theme="dark"]:not(.electron-opaque)[data-aero-readability="semi"]
        [data-aero-glass-dialog]:not([data-aero-illustrated-modal], #aero-semi-dialog-priority) {
        background-color: color-mix(in srgb,var(--color-surface,Canvas) 40%,transparent) !important;
      }
    `],

    ['aero-composer-rounded-focus', String.raw`
      ${glass}
        [data-app-shell-main-surface] [data-codex-composer-root] [data-composer-body] {
        border-radius: max(var(--composer-surface-border-radius,0px),var(--composer-radius,22px))
            !important;
        background-clip: padding-box !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-codex-composer-root][data-composer-placement="home"]
        [data-composer-surface-variant] > [data-composer-body] {
        border-radius: var(--composer-border-radius,22px) !important;
        background-clip: padding-box !important;
      }
    `],

    ['aero-floating-work-limit', String.raw`
      ${glass}
        [data-aero-floating-work-limit]:not(#aero-floating-work-limit-priority) {
        background: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-aero-floating-work-limit]:not(#aero-floating-work-limit-priority)::before,
        ${glass}
        [data-aero-floating-work-limit]:not(#aero-floating-work-limit-priority)::after {
        background: none !important;
        border-color: transparent !important;
        box-shadow: none !important;
      }
    `],

    ['aero-profile-page-backing', String.raw`
      ${glass}
        [data-app-shell-main-surface] .bg-surface:has(> [data-profile-scroll]) {
        background-color: transparent !important;
        background-image: none !important;
      }

      /* Profile can retain the previous Settings inset after the sidebar
         closes. Use the shell's own zero-gutter state for the backing only. */
      ${glass}[data-aero-profile-open] [data-app-shell-frame][data-app-shell-compact-page-gutter="false"]
        [data-app-shell-workspace] > [data-app-shell-surface-backing] {
        inset-inline-start: 0 !important;
      }
    `],

    ['aero-showcase-glass', String.raw`
      ${glass}
        [data-app-shell-main-surface] .group\/showcase [class*="showcaseEmptyState-"],
        ${glass}
        [data-app-shell-main-surface] [data-aero-profile-toolbar] {
        background: transparent !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-aero-profile-toolbar] {
        border-bottom-color: transparent !important;
        backdrop-filter: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-profile-scroll] [data-aero-profile-fade] {
        mask-image: linear-gradient(to bottom,transparent var(--aero-profile-fade-start),black
            min(var(--aero-profile-fade-end),calc(var(--aero-profile-fade-start) + 48px))) !important;
        mask-repeat: no-repeat !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-profile-scroll]
        [class*="grid-flow-col"]:has([class*="cell-"][class*="--profile-usage-level-"]) {
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-profile-scroll]
        [class*="cell-"][class*="--profile-usage-level-"]:not(#aero-profile-activity-priority) {
        background-color: color(from var(--aero-activity-tone,var(--color-surface,Canvas)) srgb r g b
            / .6) !important;
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${activityLevels}
    `],

    ['aero-guide-callout-glass', String.raw`
      ${glass} ${coachmark}:not(#aero-guide-callout-priority) {
        --aero-coachmark-glass: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent);
        background: var(--aero-coachmark-glass) !important;
        color: var(--color-text,CanvasText) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass} ${coachmark}:not(#aero-guide-callout-priority)[data-aero-glass-menu] {
        backdrop-filter: none !important;
      }

      ${glass}
        :is(${coachmark},
        div.pointer-events-none:has(> [role="dialog"]:is([class*="accentTheme-"],
        .bg-coachmark.pointer-events-auto))) svg:is([fill="var(--color-background-coachmark)"],
        [fill="var(--color-surface-elevated-secondary)"]) {
        fill: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
      }
    `],

    ['aero-sidebar-row-hover-glass', String.raw`
      ${sidebarHover} {
        background: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${sidebarHover}::before,
      ${sidebarHover}::after {
        background: none !important;
        box-shadow: none !important;
      }
    `],

    ['aero-code-review', String.raw`
      /* Docked contextual navigation and the embedded PR detail panel
         paint separately. The floating drawer and other details keep
         their own surface. Both PR tab panels can remain mounted. */
      ${glass} aside[data-plugin-contextual-sidebar].bg-surface,
      ${glass} [data-app-shell-main-surface]
        ${detailPanel}.bg-surface:has(
          > .flex > :is([class~="@container-size/pr-page"], [data-pull-request-changes])),
      ${glass} [data-pull-request-changes] [class~="electron:bg-surface"].h-full.flex-1 {
        background-color: transparent !important;
      }

      /* Keep a stronger neutral background under small code. Resolve the
         theme color outside the shadow host. Leave syntax, line highlights,
         selection, and addition/deletion palette variables under app control. */
      @media (forced-colors: none) and (prefers-contrast: no-preference) {
        ${glass} [data-pull-request-changes] {
          --aero-review-surface: color-mix(in srgb, var(--color-surface, Canvas) 60%, transparent);
        }
        ${glass} [data-pull-request-changes] diffs-container:not([data-search-panel-overlay]) {
          --color-surface: var(--aero-review-surface);
        }
      }
    `],

    ['aero-diff-preview', String.raw`
      /* The preview and full review share a shadow-DOM diff renderer.
         Tint only the hover popover and let its line colors composite over it. */
      ${glass} ${diffPreview}[data-aero-glass-menu][data-state="open"] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 45%, transparent) !important;
      }

      ${glass} ${diffPreview} .bg-surface-elevated-secondary:has(+ [data-testid="diff-preview-scroll"]) {
        background-color: transparent !important;
      }

      ${glass} ${diffPreview} [data-testid="diff-preview-scroll"] diffs-container {
        background-color: transparent !important;
        --diffs-bg: transparent !important;
        --color-surface: transparent;
      }
    `],

    ['aero-sidebar-preview-glass', String.raw`
      ${glass}
        [data-anchor-positioning][data-placement][class*="surface-"][class*="card-"]:not(#aero-anchor-card-glass-priority) {
        background: color-mix(in srgb,var(--color-surface,Canvas) 20%,transparent) !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }
    `],

    ['aero-recents-status-badges', String.raw`
      ${glass} .app-shell-left-panel
        .rounded-full[class~="bg-chart-green/20"].text-chart-green {
        background-color: color(from color-mix(in srgb,color(from var(--color-surface,Canvas) srgb r
            g b / 1) 80%,color(from var(--color-chart-green,currentColor) srgb r g b / 1) 20%) srgb r g b
            / .8) !important;
        color: var(--color-text,CanvasText) !important;
      }
    `],

    ['aero-home-heading-font', String.raw`
      ${desktop} [data-app-shell-main-surface]
        [data-aero-greeting] :is(h1, h2, [role="heading"],
        [class*="heading-"]):not([data-markdown-text-style] *) {
        font-weight: 700 !important;
      }
    `],

    ['adopted-1', String.raw`
      ${glass}
        [data-app-shell-main-surface] {
        --app-shell-content-fade: none !important;
        --thread-header-fade: none !important;
      }

      /* Only clear decorative backdrops. Live notices and their actions
         also have surface classes. Pinned forms can lack a thread footer. */
      ${glass} [data-app-shell-main-surface]
        [aria-hidden="true"].pointer-events-none.absolute.from-surface.via-surface,
      ${glass}
        [data-app-shell-main-surface] :is([data-thread-footer-background], [data-thread-scroll-footer])
        [aria-hidden="true"].pointer-events-none.absolute:is(.from-surface, .bg-surface),
      ${glass}
        [data-app-shell-main-surface] [data-aero-clearance] > [class*="fade-"] {
        background-color: transparent !important;
        background-image: none !important;
      }

      /* Native scrolling moves the mask every frame. Messages never use it. */
      @property --aero-transcript-mask {
        syntax: "*";
        inherits: false;
        initial-value: none;
      }

      ${glass}
        .thread-scroll-container > [data-aero-fallback-mask] {
        mask-image: var(--aero-transcript-mask, none) !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-composer-body] {
        background-color: color-mix(in srgb, var(--composer-layout-surface-background,
            var(--color-background-composer-primary, Canvas)) 25%, transparent) !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-user-message-bubble] {
        background-color: rgba(51, 140, 250, 0.2) !important;
      }

      ${glass}
        [data-app-shell-main-surface]
        [class*="footer-"][class*="shiftWithTranscript-"]:has([data-composer-body]) {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface]
        [class*="footer-"][class*="shiftWithTranscript-"]:has([data-composer-body])::before,
        ${glass}
        [data-app-shell-main-surface]
        [class*="footer-"][class*="shiftWithTranscript-"]:has([data-composer-body])::after {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-composer-surface-variant]:has([data-composer-body]) {
        background-color: transparent !important;
      }

      ${glass}
        [data-sidebar-navigation-root] section[class~="bg-surface/80"] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        backdrop-filter: blur(10px) !important;
      }

      /* Keep the stock fill until the transcript underneath is shielded. */
      ${glass} ${neutralNotice}[data-aero-stationary-glass] {
        background-color: color-mix(in srgb, var(--color-surface-elevated,
            var(--color-surface, Canvas)) 60%, transparent) !important;
      }

      ${glass}
        [data-aero-glass-menu]:not([cmdk-root], [data-aero-glass-dialog]) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        background-image: none !important;
        backdrop-filter: blur(10px) !important;
      }

      /* Action menus need more contrast than informational hover cards. */
      ${glass} [data-aero-glass-menu]:where(${actionMenuSelector()}):not(
        [data-aero-settings-popup], [data-aero-toolbar-shield], .bg-codex-application-menu) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 30%, transparent) !important;
      }

      /* The padded popover already paints the menu surface. Keep its
         direct list clear in either mode, including between menu items. */
      ${glass} ${paintedPopover} > [role="menu"] {
        background: transparent !important;
        box-shadow: none !important;
        backdrop-filter: none !important;
      }

      /* The sidebar's destination flyout opens over the main content. */
      ${glass} [data-aero-sidebar-menu][role="menu"]:has([data-sidebar-destination]) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 50%, transparent) !important;
      }

      ${glass}
        [data-codex-composer-root][data-composer-placement="home"]:has([data-composer-utility-rail]) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 25%, transparent);
        border-radius: 22px;
      }

      ${glass}
        [data-codex-composer-root][data-composer-placement="home"]:has([data-composer-utility-rail])
        :is([data-composer-body], [data-composer-utility-rail]) {
        background-color: transparent !important;
        background-image: none !important;
        box-shadow: none !important;
      }

      ${glass}
        .unified-search-dialog [cmdk-root][role="presentation"][data-aero-glass-menu] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 28%, transparent)
            !important;
      }

      ${glass}
        [class~="group/realtime-voice-thread"] .absolute.inset-0.z-30.bg-surface:has(> .text-center h2) {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] :is([data-composer-surface-variant], [data-composer-body],
        [data-composer-rail], [data-user-message-bubble],
        :is(article, aside, section, div, pre):is(.rounded-xl, .rounded-2xl, .rounded-3xl):is(.border,
        .ring-border, [class*="ring-border"])):not(:where(${tooltipSurface})) {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}
        [data-codex-composer-root][data-composer-placement="home"]:has([data-composer-utility-rail]),
        ${glass}
        [data-app-shell-main-surface] [data-composer-rail]::after {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      /* Home forms put the layout and native radius on the
         body itself. Only inherit when the wrapper owns the shape. */
      ${glass} [data-app-shell-main-surface]
        [data-composer-surface-variant] > [data-composer-body]:not([data-composer-layout]) {
        border-radius: inherit !important;
      }

      /* Wide composers paint a second solid pill behind the trailing
         controls. Clear just that layer, preserving the buttons' states. */
      ${glass} [data-app-shell-main-surface] [data-composer-body] [data-composer-trailing-controls] {
        background-color: transparent !important;
      }

      ${glass}
        [data-aero-composer-menu] {
        border-color: transparent !important;
        box-shadow: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] :is(${jumpControl}) > .rounded-full.bg-surface {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        border: 0px !important;
        background-clip: border-box !important;
        box-shadow: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-code-block]${excludeMedia} {
        background-color: color(from var(--color-surface, var(--color-surface, Canvas)) srgb r g b /
            0.5) !important;
      }

      ${glass} ${messageContent}
        :is(.bg-surface, pre.bg-surface)${excludeMedia} {
        background-color: color(from var(--color-surface, var(--color-surface, Canvas)) srgb r g b /
            0.5) !important;
      }

      ${glass} ${messageContent}
        :is(.bg-surface-secondary, [class~="bg-token-bg-secondary"])${excludeMedia} {
        background-color: color(from var(--color-surface-secondary, var(--color-surface, Canvas))
            srgb r g b / 0.5) !important;
      }

      ${glass} ${messageContent}
        :is(.bg-surface-tertiary, [class~="bg-token-bg-tertiary"])${excludeMedia} {
        background-color: color(from var(--color-surface-tertiary, var(--color-surface, Canvas)) srgb
            r g b / 0.5) !important;
      }

      ${glass} ${messageContent}
        :is(.bg-surface-elevated, .bg-surface-elevated-secondary)${excludeMedia} {
        background-color: color(from var(--color-surface-elevated-secondary, var(--color-surface,
            Canvas)) srgb r g b / 0.5) !important;
      }

      ${glass} [data-app-shell-main-surface]
        button.bg-surface-card[aria-labelledby]:has(.text-suggestion-description):not(:hover,:active,[data-state="open"]),
      ${glass} ${messageContent}
        .bg-surface-card${excludeMedia} {
        background-color: color(from var(--color-surface-card, var(--color-surface, Canvas)) srgb r g
            b / 0.5) !important;
      }

      /* Inline apps can inherit a solid background from the shell. Only
         change the host, leaving the guest document and previews alone. */
      ${glass} ${inlinePageScroller} [data-mcp-app-frame] > webview:not([data-document-preview-frame] *) {
        background-color: transparent !important;
      }

      ${desktop} [data-document-preview-frame]
        :is(iframe, webview) {
        background-color: var(--color-surface, Canvas) !important;
      }

      ${glass}
        [data-aero-glass-dialog] {
        --aero-dialog-fill: color-mix(in srgb, var(--color-surface, Canvas) 60%, transparent);
        background-color: var(--aero-dialog-fill) !important;
        background-clip: padding-box !important;
        backdrop-filter: blur(10px) !important;
        /* Embedded apps may feed their viewport height back into the
           dialog. Painting the edge must not subtract from that viewport. */
        border-color: var(--aero-dialog-fill) !important;
        box-shadow: inset 0 0 0 1px var(--aero-dialog-fill) !important;
      }

      ${glass}
        [data-aero-share-overlay] {
        background-color: rgba(0, 0, 0, 0.12) !important;
        background-image: none !important;
        backdrop-filter: none !important;
      }

      ${glass}
        [data-aero-share-underlay] {
        filter: blur(4px) !important;
      }
    `],

    ['aero-interface-size', String.raw`
      :root {
        --aero-window-title-size: 18px;
      }

      [data-sidebar-navigation-root] [class~="@container/navigation-header"] > :is(h1, h2,
        [role="heading"]), [data-sidebar-navigation-root] [class~="@container/navigation-header"] >
        :is(h1, h2, [role="heading"]) > .text-heading-sm {
        font-size: calc(var(--aero-window-title-size) + 2px) !important;
        font-weight: 700 !important;
      }
      /* Scale only the wordmark. The adjacent mode chevron uses
        its own SVG. */
      [data-sidebar-navigation-root] .text-heading-sm > .h-lh.font-sans >
        svg[data-no-autosize]:is([class~="h-3.5"], [class~="h-[1em]"]) {
        height: 18px;
      }

      [data-sidebar-navigation-root] :is(nav, [role="navigation"]) :is(h2, h3, [role="heading"]) {
        font-weight: 700 !important;
      }

      /* Conversation titles share the same treatment
        across modes. */
      .conversation-header-control.text-conversation-title,
        .text-conversation-title.px-conversation-title-inline, :is([data-app-shell-tab-row],
        [data-app-shell-main-titlebar],[data-app-shell-page-header],header[data-app-shell-titlebar])
        .text-conversation-title {
        font-size: var(--aero-window-title-size, 18px) !important;
        font-weight: 700 !important;
      }

      /* The label uses the stock 12 px row's line box at the
        larger font size. */
      [data-radix-menubar-content].bg-codex-application-menu [role="menuitem"] > .truncate,
        [data-radix-menubar-content].bg-codex-application-menu [role="menuitem"] > .flex > .truncate {
        font-size: var(--text-base, 14px);
        line-height: calc(var(--text-xs, 12px) * var(--leading-normal, 1.5));
      }
    `],

    ['aero-page-backing', String.raw`
      /* Keep the project picker's paint below its top edge where it meets
        the composer. */
      ${glass}[data-aero-project-picker-open]
        [data-radix-popper-content-wrapper]:has(input[placeholder="Search projects"]) {
        clip-path: inset(0 -24px -24px);
      }
      /* In a full-width Work composer, place the utility controls alongside the
        input actions. */
      @media (min-width: 56rem) {
        ${glass}
          [data-app-shell-main-surface] [data-composer-surface-variant]:has(
          [data-responsive-home-utility-bar] [data-composer-utility-rail][data-composer-rail-item]
          [data-chatgpt-project-picker] ) [data-responsive-home-utility-bar]:not([inert]) {
          position: absolute !important;
          inset-block: auto 0 !important;
          inset-inline: 42px auto !important;
          inline-size: min(22rem, max(0px, calc(100% - 16rem)));
          max-inline-size: max(0px, calc(100% - 16rem));
          z-index: 20;
        }
      }
      /* Paint the Work composer and the attached controls as a single
        glass surface. */
      @media (min-width: 40rem) {
        ${glass}
          [data-app-shell-main-surface] [data-composer-surface-variant]:has(
          [data-responsive-home-utility-bar] [data-composer-utility-rail][data-composer-rail-item]
          [data-chatgpt-project-picker] ) {
          --aero-work-combined-tint: 25%;
          background: color-mix(in srgb, var(--composer-layout-surface-background,
              var(--color-background-composer-primary, Canvas)) var(--aero-work-combined-tint),
              transparent) !important;
          border-radius: var(--composer-border-radius, 22px) !important;
          border-color: transparent !important;
          box-shadow: none !important;
          backdrop-filter: blur(10px) !important;
          &:is(:focus-within, :has([data-chatgpt-project-picker]:is([aria-expanded="true"],
            [data-state="open"]))) {
            --aero-work-combined-tint: 35%;
          }

          & [data-responsive-home-utility-bar] {
            position: static !important;
            order: 1;
          }

          & [data-responsive-home-utility-bar] [data-composer-rail] {
            margin: 0 !important;
            padding: 0 !important;
          }

          & [data-composer-body], & [data-responsive-home-utility-bar] :is([data-composer-rail],
            [data-composer-rail-item]) {
            background: transparent !important;
            border-color: transparent !important;
            box-shadow: none !important;
            backdrop-filter: none !important;
          }

          & [data-responsive-home-utility-bar] [data-composer-rail-item]::after {
            border-color: transparent !important;
            box-shadow: none !important;
          }
        }
      }
      /* Work Home's project, files, and plugins rail sits below
        the composer. */
      ${glass}
        [data-app-shell-main-surface] [data-responsive-home-utility-bar]
        [data-composer-utility-rail][data-composer-rail-item]:has([data-chatgpt-project-picker]) {
        --aero-work-rail-tint: 25%;
        background: color-mix(in srgb, var(--composer-layout-surface-background,
            var(--color-background-composer-primary, Canvas)) var(--aero-work-rail-tint), transparent)
            !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px);
      }

      ${glass}
        [data-app-shell-main-surface] [data-composer-placement="home"]:focus-within
        [data-responsive-home-utility-bar]
        [data-composer-utility-rail][data-composer-rail-item]:has([data-chatgpt-project-picker]) {
        --aero-work-rail-tint: 35%;
      }
      /* Give the loading composer the same glass and editor typography before the
        editor mounts. */
      ${glass}
        [data-app-shell-main-surface] ${pendingComposer}:has([data-composer-body]) {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] ${pendingComposer}:not(:has([data-composer-body])),
        ${glass}
        [data-app-shell-main-surface] ${pendingComposer} [data-composer-body] {
        --aero-pending-composer-tint: 25%;
        background-color: color-mix(in srgb, var(--composer-layout-surface-background,
            var(--color-background-composer-primary, Canvas)) var(--aero-pending-composer-tint),
            transparent) !important;
        background-image: none !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-app-shell-main-surface]
        ${pendingComposer}:not(:has([data-composer-body])):focus-within,
        ${glass}
        [data-app-shell-main-surface] ${pendingComposer}:focus-within [data-composer-body] {
        --aero-pending-composer-tint: 35%;
      }

      ${glass}
        [data-app-shell-main-surface] ${pendingComposer}
        :is(.composer-placeholder[aria-busy="true"], textarea) {
        font-family: var(--composer-font-family, inherit);
        font-size: var(--text-sm, 14px);
        line-height: var(--composer-editor-line-height, normal);
      }
      /* Keep the controls and the footer layout, but clear the paint below
        the transcript. */
      ${glass}
        [data-app-shell-main-surface] :is( [data-thread-footer-background],
        [data-thread-footer-background] > *, .conversation-footer, .conversation-footer .composer-wrap,
        .conversation-footer [data-aero-transcript-backdrop], .conversation-footer
        [data-aero-transcript-backdrop] > * ) {
        background-color: transparent !important;
        background-image: none !important;
        border-bottom-color: transparent !important;
      }
      /* These inputs float over content outside the chat transcript.
         Sample the backdrop inside the rounded input, not the whole panel. */
      ${glass} [data-app-shell-main-surface] :is(
        ${dotSelector} .conversation-footer, .thread-composer-gutters,
        form[data-composer-placement="panel"]:not([data-codex-composer-root] *, [data-thread-scroll-footer] *)
      ) [data-composer-body] {
        backdrop-filter: blur(10px) !important;
      }
      /* The fullscreen image modal uses the shared frame blur and
        viewer controls. */
      ${glass}
        .codex-dialog.fixed.inset-0[data-aero-glass-dialog]:has(img[class*="ZoomableImage-"]):not(#aero-semi-dialog-priority) {
        background-color: transparent !important;
        background-image: none !important;
        backdrop-filter: none !important;
      }
      /* Let embedded Dot conversations inherit the same backing as
        other chats. */
      ${glass}
        [data-app-shell-main-surface] :is( ${dotSelector},
        .messaging-root.messaging-embedded > .thread-pane, .messaging-root.messaging-embedded >
        .workspace > .thread-pane ) {
        background-color: transparent !important;
      }
      /* Dot can portal its anchored decoration into the main pane. It
         defines a new fade there, overriding the inherited shell value.
         Keep the actual fade on the message mask, including in split view. */
      ${glass}[data-aero-dot-open] [data-app-shell-main-surface]
        [aria-hidden="true"][class~="w-[anchor-size(width)]"][class*="bg-[image:var(--app-shell-content-fade"] {
        --app-shell-content-fade: none !important;
      }
      /* Fade the transcript behind the header and at the
        bottom edge. */
      ${glass}
        [data-app-shell-main-surface] ${dotSelector}
        .conversation-viewport > .messages-scroll {
        mask-image: linear-gradient(to bottom, transparent var(--aero-transcript-header-top, 0px),
            black min(var(--aero-scrollbar-start, var(--messaging-header-inset, 0px)),
            calc(100% - 40px)), black calc(100% - 40px),
            rgb(0 0 0 / 88%) calc(100% - 18px),rgb(0 0 0 / 58%) calc(100% - 8px),transparent 100%)
            !important;
      }
      /* Remove the native footer paint while preserving its
        border spacing. */
      ${glass}
        [data-app-shell-main-surface] [data-activity-open]
        ${dotSelector} .conversation-footer .composer-wrap {
        border-bottom-color: transparent !important;
      }
      /* Setup suggestions use the same glass as other
        conversation notices. */
      ${glass} ${dotSelector} :is(.message-surface, [role="status"],
        [role="alert"]):has([data-orbit-setup-row]) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        background-image: none !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-activity-open]
        ${dotSelector} [data-aero-transcript-backdrop] >
        [class*="combined-"][class*="background-"] {
        background-image: none !important;
      }
      /* Only the body paints tint, except for the combined Home composer and its
        utility rail. */
      ${glass}
        [data-app-shell-main-surface] :is( [data-composer-surface-variant]:has([data-composer-body]),
        [data-codex-composer-root]:not([data-composer-placement="home"]:has([data-composer-utility-rail]))
        ) {
        background-color: transparent !important;
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] [data-composer-body] {
        background-image: none !important;
      }

      ${glass}
        [data-app-shell-main-surface] :is( [data-composer-body]:focus-within,
        [data-codex-composer-root]:focus-within [data-composer-body]
        ):not([data-composer-placement="home"]:has([data-composer-utility-rail])
        :where([data-composer-body])) {
        background-color: color-mix(in srgb, var(--composer-layout-surface-background,
            var(--color-background-composer-primary, Canvas)) 35%, transparent) !important;
      }
      /* Let the existing preset backing show through Projects and
        Set up remote. Match its artwork structure, not inline style. The
        shell changes its style on every frame of sidebar motion. */
      ${glass}
        [data-app-shell-frame] .contents > .flex.h-full.min-h-0.bg-surface:is(
        .flex-col.text-default:has([data-projects-header]), .w-full.overflow-hidden:has(> div >
        .bg-cover > img.object-contain) ) {
        background-color: transparent !important;
      }
      /* Clear the Space file preview's initial spinner shell before the file type
        is available. */
      ${glass} ${spaceFile}
        section.relative.flex.h-full.min-h-0.flex-col.bg-surface:not([aria-label]):has(
        [role="status"].overflow-hidden.p-6 > [data-loading-indicator] ),
        ${glass} ${spaceFile} >
        div.relative.flex.h-full.min-h-0.flex-col.bg-surface:has(
        section.relative.flex.h-full.min-h-0.flex-col.bg-surface:not([aria-label])
        [role="status"].overflow-hidden.p-6 > [data-loading-indicator] ) {
        background-color: transparent !important;
      }
      /* The PDF error state drops the positioned wrapper. Keep the surround
         clear through loading and retry without changing the page canvas. */
      ${glass} ${spaceFile} ${previewFallback},
      ${glass} ${spaceFile} ${previewFallback}
        div.h-full.min-h-0.bg-background-artifact-preview:has(> [role="status"]),
      ${glass} ${spaceFile} > div.relative.flex.h-full.min-h-0.flex-col.bg-surface:has(${previewFallback}) {
        background-color: transparent !important;
      }
      /* Sticky column headings in management dialogs cover scrolling rows. */
      ${glass} [data-aero-glass-dialog] table > thead.sticky.top-0.bg-surface {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 80%, transparent) !important;
        backdrop-filter: blur(10px) !important;
      }
      /* Keep Settings section headings and action footers on the
        panel backdrop. */
      ${glass}
        [data-settings-panel] section.flex.flex-col:has(> ul) > :is(h3,
        div:has(h3)).sticky.top-0.bg-surface {
        background-color: transparent !important;
        backdrop-filter: blur(10px) !important;
      }

      ${glass}
        [data-settings-panel] > .flex.h-full.min-h-0.flex-col >
        .flex.flex-wrap.justify-end.border-t.border-primary-outline.bg-surface:has(> button) {
        background-color: transparent !important;
      }
      /* Keep the shared Copy and Expand pill readable over
        table cells. */
      ${glass}
        [data-markdown-table] > [data-block-actions].bg-surface:not(#aero-table-backing-priority),
        ${glass}
        [data-markdown-table] > [data-block-actions] > .bg-surface:not(#aero-table-backing-priority) {
        background-color: var(--color-surface, Canvas) !important;
      }
      /* Native fallback for buttons without a separate transcript layer. */
      :is(${jumpControl}) {
        backdrop-filter: blur(10px) !important;
      }
      /* Other footer variants can paint a second gradient from the halfway point of the editor.
        Keep the fade on the
        transcript alone. */
      [data-app-shell-main-surface] :is([data-thread-scroll-footer],
        [class*="footer-"]):has([data-thread-composer-backdrop] [data-composer-body])::before,
        [data-app-shell-main-surface] :is([data-thread-scroll-footer],
        [class*="footer-"]):has([data-thread-composer-backdrop] [data-composer-body])::after {
        background: transparent !important;
      }
    `],

    ['aero-active-preview-backing', String.raw`
      /* Let the shell provide the preview backdrop around
        the document. */
      ${glass}
        [data-app-shell-tab-panel-controller] :is(
        div.relative.flex.h-full.min-h-0.flex-col.bg-surface:has( section.bg-background-artifact-preview
        .pdfPreviewPage, section.relative.flex.h-full.min-h-0.flex-col.bg-surface .max-w-sm
        h2[aria-label] ), section.bg-background-artifact-preview:has(.pdfPreviewPage),
        div.overflow-auto.bg-background-artifact-preview:has(.pdfPreviewPage),
        section.relative.flex.h-full.min-h-0.flex-col.bg-surface:has(.max-w-sm h2[aria-label]) ) {
        background-color: transparent !important;
      }
      /* Clear the PDF shell from its first frame, including the
        loading surface. */
      ${glass}
        [data-app-shell-tab-panel-controller]:has(
        section.relative.flex.h-full.min-h-0.flex-col.bg-background-artifact-preview.outline-none[aria-label]
        ) :is( div.relative.flex.h-full.min-h-0.flex-col.bg-surface:has(
        section.relative.flex.h-full.min-h-0.flex-col.bg-background-artifact-preview.outline-none[aria-label]
        ),
        section.relative.flex.h-full.min-h-0.flex-col.bg-background-artifact-preview.outline-none[aria-label],
        div.h-full.min-h-0.bg-background-artifact-preview,
        div[data-testid="artifact-pdf-preview-panel"].bg-background-artifact-preview ) {
        background-color: transparent !important;
      }
      /* Match the existing file toolbar glass on the unsupported preview's
        standalone action. */
      ${glass}
        [data-app-shell-tab-panel-controller]
        section.relative.flex.h-full.min-h-0.flex-col.bg-surface .max-w-sm:has(h2[aria-label])
        button:only-of-type {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
            !important;
        backdrop-filter: blur(10px) !important;
      }
    `],

    ['aero-tool-tips-disabled', String.raw`
      :is(${tooltipSurface}) {
        display: none !important;
      }
    `],

    ['aero-conversation-header', String.raw`
      /* Keep the transcript's negative top margin inside the
        conversation layout. */
      [class~="group/thread-scroll-layout"]:not(.flex):has(>
        .thread-scroll-container[data-aero-conversation-viewport]) {
        display: flow-root;
      }
    `],

    ['aero-dot-controls', String.raw`
      /* Dot uses viewer controls inside the title bar. In the compact layout
        the call button sits beside the group. Keep the native hover layer. */
      ${glass} :is([data-app-shell-titlebar], [data-app-shell-main-titlebar],
        [data-app-shell-page-header], [data-app-shell-header-toolbar])
        :is(${dotControls}, [data-viewer-density="compact"]:has(> [data-control-group][aria-label="Dot controls"]),
        [data-viewer-density="compact"]:has(> [data-control-group] [data-orbit-profile-trigger])) {
        &, &::before, & button, & button::before, & button::after {
          border-color: transparent !important;
          box-shadow: none !important;
        }

        &::before, & button[class*="controlSurface-"] {
          background: transparent !important;
          backdrop-filter: none !important;
        }

        & button:is([data-state="open"], [aria-pressed="true"], [aria-expanded="true"],
          [data-viewer-selected]):enabled:not([aria-disabled="true"]) {
          background-color: var(--color-background-secondary-ghost-hover) !important;
        }

        & button:enabled:active:not([aria-disabled="true"]) {
          background-color: var(--color-background-secondary-ghost-active) !important;
        }

        & button:focus-visible {
          outline: 1px solid var(--color-border-focus, currentColor) !important;
          outline-offset: 2px;
        }
      }

    `],

    ['aero-conversation-glass', String.raw`
      /* The header paint is independent of the window controls and
        the portrait. */
      :root {
        --aero-header-tint: calc(var(--aero-chat-tint, 0%) *
            0.4);
      }

      /* Keep header geometry out of the message tree. Only the pinned layer
         and the scrollbar track need to inherit viewport offsets. */
      @property --aero-scrollbar-start { syntax: "*"; inherits: false; }
      @property --aero-transcript-header-top { syntax: "*"; inherits: false; }
      @property --aero-transcript-top-padding { syntax: "*"; inherits: false; }
      @property --aero-header-radii {
        syntax: "*";
        inherits: false;
      }

      [data-aero-conversation-pane] {
        overflow: visible !important;
        clip-path: inset(var(--aero-header-top) 0 0 0 round var(--aero-header-radii)) !important;
      }

      [data-aero-conversation-header] {
        position: absolute;
        inset: var(--aero-header-top) var(--aero-header-right, 0px) auto var(--aero-header-left);
        height: var(--aero-header-height);
        z-index: 2;
        pointer-events: none;
        background: color-mix(in srgb, var(--color-surface, Canvas) var(--aero-header-tint),
            transparent);
        border-top-left-radius: var(--aero-header-corner);
      }

      [data-aero-conversation-header]:not([data-aero-direct-header-blur]) {
        backdrop-filter: blur(32px);
      }

      [data-aero-space-sticky-header] {
        background-color: color-mix(in srgb, var(--color-surface, Canvas) var(--aero-header-tint),
            transparent) !important;
      }

      /* Keep the overlay's bounds for the blur mask without tinting controls. */
      [data-aero-space-shared-header] [data-aero-space-sticky-header][data-sticky]::before {
        background-color: transparent !important;
      }
      [data-aero-space-shared-header] > [data-aero-conversation-header] {
        visibility: hidden;
      }

      [data-aero-space-sticky-header]:not([data-aero-direct-header-blur]) {
        backdrop-filter: blur(32px) !important;
      }

      [data-aero-space-shared-header] [data-aero-space-sticky-header][data-sticky] {
        background-color: transparent !important;
      }

      [data-aero-space-shared-header]:has(> [data-aero-direct-header-blur])
        [data-aero-space-sticky-header][data-sticky] {
        backdrop-filter: none !important;
      }

      [data-aero-space-scroll-extension] {
        margin-block-start: calc(var(--aero-space-margin) - var(--aero-space-extension)) !important;
        padding-block-start: calc(var(--aero-space-padding) + var(--aero-space-extension))
            !important;
      }

      [data-aero-space-outer-clip] {
        overflow: visible !important;
        clip-path: inset(calc(-1 * var(--aero-space-outer-clip-extension)) 0 0 0) !important;
      }

      [data-aero-transcript-clearance] {
        padding-block-start: var(--aero-transcript-top-padding) !important;
      }

      [data-aero-conversation-viewport] {
        margin-top: calc(-1 * var(--aero-header-scroll-extension)) !important;
      }

      /* Moving a full-height transcript under the header also lifts its
         bottom edge. Add the same distance back to its height. Flex
         layouts already account for the negative margin. */
      [class~="group/thread-scroll-layout"]:not(.flex) >
        .thread-scroll-container.h-full[data-aero-conversation-viewport] {
        height: calc(100% + var(--aero-header-scroll-extension, 0px)) !important;
      }

      /* In split view the toolbar's own bottom border and the workspace
         divider can coincide halfway down the taller Dot portrait. */
      :root[data-aero-dot-portrait-open] [data-app-shell-frame]
        header[data-app-shell-titlebar]::after,
      :root[data-aero-dot-portrait-open] [data-app-shell-frame]
        header[data-app-shell-titlebar] > :is(
          [data-app-shell-header-divider]:not([data-app-shell-header-divider="content"]),
          [aria-hidden="true"].border-b-hairline.border-strong) {
        clip-path: var(--aero-dot-divider-clip, inset(100%)) !important;
      }

      :root[data-aero-dot-portrait-open] [data-app-shell-frame]
        [data-app-shell-main-titlebar][class~="after:border-b"]::after {
        border-block-color: transparent !important;
      }

      [data-aero-dot-viewport-host]:not([data-aero-dot-viewport-host="column"]) {
        padding-top: 0 !important;
        margin-top: var(--aero-header-top) !important;
      }

      [data-aero-dot-viewport-host="column"] {
        margin-top: calc(var(--aero-header-top) - var(--aero-dot-inset)) !important;
      }

      [data-aero-dot-viewport-host="full"] {
        min-height: calc(100% - var(--aero-header-top, 0px)) !important;
      }

      [data-aero-dot-portrait]:popover-open {
        position: fixed !important;
        inset: auto !important;
        left: var(--aero-portrait-x) !important;
        top: var(--aero-portrait-y) !important;
        width: max-content !important;
        height: auto !important;
        max-width: var(--aero-portrait-max-width) !important;
        max-height: none !important;
        margin: 0 !important;
        padding: 0 !important;
        border: 0 !important;
        background: transparent !important;
        overflow: visible !important;
        translate: -50% -50% !important;
      }

      [data-aero-dot-portrait] :is([data-dot-chat-portrait], [class~="before:mask-content-safe-area"]),
        [data-aero-dot-portrait] :is([data-dot-chat-portrait],
        [class~="before:mask-content-safe-area"])::before, [data-aero-dot-portrait]
        :is([data-dot-chat-portrait], [class~="before:mask-content-safe-area"])::after {
        background: transparent !important;
        box-shadow: none !important;
      }

      [data-aero-dot-portrait] div.relative.isolate:has(span.truncate.font-medium) >
        span[aria-hidden="true"].pointer-events-none {
        opacity: 0.2 !important;
      }

      [data-aero-dot-portrait] span.truncate.text-center {
        white-space: normal !important;
        overflow: visible !important;
        text-overflow: clip !important;
      }

      ${glass} [data-app-shell-main-surface] ${dotSelector}
        .conversation-footer .composer-wrap {
        pointer-events: none !important;
      }

      ${glass} [data-app-shell-main-surface] ${dotSelector}
        .conversation-footer .composer-wrap :is([data-composer-body], [data-composer-utility-rail],
        button, input, textarea) {
        pointer-events: auto;
      }

      ${glass}[data-aero-dot-open]
        .codex-dialog[data-orbit-profile]:not(#aero-dot-profile-priority) {
        background: transparent !important;
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: none !important;
      }

      ${glass}[data-aero-dot-open]
        [class~="group/summary-panel"].rounded-2xl:has([data-orbit-profile]):not(#aero-dot-profile-priority) {
        background: color(from var(--color-surface-elevated-secondary, Canvas) srgb r g b / 1)
            !important;
      }
    `],

    ['aero-startup-handoff', String.raw`
      /* The logo fades for 300ms. ChatGPT removes its loader at 360ms, leaving a brief clear
        interval. Keep the original
        shimmer running. */
      @keyframes aero-startup-dissolve {
        from {
          opacity: 1;
        }

        to {
          opacity: 0;
        }
      }

      body > .startup-loader:not(.desktop-switch-loader)[aria-hidden="true"] >
        :is(.startup-loader__logo, .startup-loader__status) {
        animation: aero-startup-dissolve 300ms ease-in-out both;
      }
      /* Only during the app's animated startup. Hide the stock root animation and any portals
        until the loader is removed. The app still owns dismissal and the
        reduced-motion path. */
      body[data-aero-startup-handoff] > :not(.startup-loader) {
        opacity: 0 !important;
        pointer-events: none !important;
      }
    `],

    ['aero-toolbar-menu', String.raw`
      :root[data-aero-ui-font="openai"] [data-radix-menubar-content].bg-codex-application-menu
        [role="menuitem"] > .truncate, :root[data-aero-ui-font="openai"]
        [data-radix-menubar-content].bg-codex-application-menu [role="menuitem"] > .flex > .truncate {
        font-family: var(--font-openai-sans, "OpenAI Sans", "Segoe UI", sans-serif);
      }

      #application-menu-content.bg-codex-application-menu:not(:has([role^="menuitem"])) {
        opacity: 0 !important;
        pointer-events: none !important;
      }
      /* Only the dropdowns and their submenus get an extra ten points of tint.
         Use the same fill during opening, clipping and fallback blur. */
      ${glass} :is(.bg-codex-application-menu, [data-aero-toolbar-shield]):not(#aero-menu-cut) {
        background-color: color-mix(in srgb, var(--color-surface, Canvas)
            min(100%, var(--aero-chrome-tint) + 10%), transparent) !important;
        background-image: none !important;
      }
      ${glass} [data-aero-local-blur]:not(#aero-menu-cut) {
        backdrop-filter: none !important;
      }
      /* The cutout already exposes the desktop. Keep the fallback's blur otherwise. */
      ${glass} [data-aero-toolbar-cutout]:not(#aero-menu-cut) {
        border-color: transparent !important;
        box-shadow: none !important;
        backdrop-filter: none !important;
      }
      /* Only a top-level menu that has switched labels uses this rule. Radix still owns the
        initial position and
        all submenus. */
      [data-radix-popper-content-wrapper][data-aero-menu-anchor] {
        transform: var(--aero-menu-anchor-position) !important;
        transition: none !important;
      }

      [data-aero-menu-anchor] > #application-menu-content.bg-codex-application-menu {
        translate: none !important;
      }
    `],

    ['aero-opaque-menus', String.raw`
      ${glass} [data-aero-recents-menu][role="menu"][data-compact] {
        box-shadow: 0 0 0 0.5px var(--color-border, transparent),
            var(--shadow-lg, 0 0 transparent) !important;
      }

      ${glass} ${opaqueMenuSelector()}:not(#aero-menu-cut) {
        background: Canvas !important;
        background: color(from var(--color-surface, Canvas) srgb r g b / 1) !important;
        backdrop-filter: none !important;
      }
    `],

    ['aero-scrollbars', String.raw`
      @property --aero-scrollbar-opacity {
        syntax: "<number>";
        inherits: true;
        initial-value: 0;
      }

      [data-aero-scrollbar] {
        scrollbar-width: auto !important;
        scrollbar-color: auto !important;
        --aero-scrollbar-opacity: 0;
        transition: --aero-scrollbar-opacity 180ms ease-in-out;
      }
      /* The thumb inherits the fade from its own scroll host. Stop the animation at the first
        real child so it cannot propagate through the message tree. Nested scroll hosts already
        define their own
        independent opacity. */
      [data-aero-scrollbar] > :where(:not([data-aero-scrollbar])) {
        --aero-scrollbar-opacity: 0;
      }

      [data-aero-scrollbar="visible"] {
        --aero-scrollbar-opacity: 1;
        transition: none;
      }
      [data-aero-scrollbar]:is([data-aero-scrollbar-active], [data-aero-scrollbar-hover]) {
        --aero-scrollbar-opacity: 1;
      }

      @media (prefers-reduced-motion: reduce) {
        [data-aero-scrollbar] {
          transition: none;
        }
      }

      [data-aero-scrollbar]::-webkit-scrollbar {
        width: var(--aero-scrollbar-width);
        height: var(--aero-scrollbar-height);
        background: transparent;
      }

      [data-aero-scrollbar]::-webkit-scrollbar-track,
        [data-aero-scrollbar]::-webkit-scrollbar-track-piece,
        [data-aero-scrollbar]::-webkit-scrollbar-corner {
        background: transparent !important;
        box-shadow: none !important;
      }

      [data-aero-scrollbar]::-webkit-scrollbar-track:vertical {
        --aero-scrollbar-start: inherit;
        margin-top: var(--aero-space-scrollbar-start, var(--aero-scrollbar-start, 0px));
      }

      [data-aero-scrollbar]::-webkit-scrollbar-button {
        display: none !important;
        width: 0 !important;
        height: 0 !important;
      }

      [data-aero-scrollbar]::-webkit-scrollbar-thumb {
        background-color: color-mix(in srgb, var(--aero-scrollbar-color) calc(100% *
            var(--aero-scrollbar-opacity)), transparent) !important;
        background-clip: padding-box !important;
        border: 1px solid transparent !important;
        border-radius: 999px !important;
      }
      /* Show the native thumb immediately at the first tick. Only the idle fade-out animates an
        inherited property on
        the transcript. */
      :is(.thread-scroll-container,.messages-scroll)[data-aero-scrollbar][data-aero-scrollbar-active] {
        transition-duration: 0s;
      }
    `],

    ['aero-image-lightbox', String.raw`
      @scope (${imageDialog}) {
        [class*="WindowActions-"], ${imageControls} {
          -webkit-app-region: no-drag !important;
          transition-property: transform !important;
        }

        :scope:not(#aero-semi-dialog-priority):not(#aero-tool-image-dialog-priority) {
          background-color: transparent !important;
          background-image: none !important;
          backdrop-filter: none !important;
          border-color: transparent !important;
          box-shadow: none !important;
        }

        ${imageAction}:not(#aero-tool-image-controls-priority), div:has(> button[aria-label="Zoom out image"]):has(>
          button[aria-label="Zoom in image"]):not(#aero-tool-image-controls-priority) {
          background-color: color-mix(in srgb, var(--color-surface, Canvas) 20%, transparent)
              !important;
          border-color: transparent !important;
          box-shadow: none !important;
        }

        ${zoomButton} {
          background-color: color-mix(in srgb, currentColor 10%, transparent) !important;
          border-color: transparent !important;
          box-shadow: 0 1px 2px rgb(0 0 0 / 12%) !important;
        }

        ${imageAction}:is(:hover,
          [data-aero-image-control-hover]):not(#aero-tool-image-controls-priority) {
          background-color: color-mix(in srgb, var(--color-surface, Canvas) 34%, transparent)
              !important;
        }

        ${zoomButton}:is(:hover,
          [data-aero-image-control-hover]):not(:disabled) {
          background-color: color-mix(in srgb, currentColor 19%, transparent) !important;
          box-shadow: 0 1px 3px rgb(0 0 0 / 16%) !important;
        }
      }
      /* The viewer controller scopes this sheet to the open
        image dialog. */
      ${glass}
        [data-app-shell-frame]:not(:has(.codex-dialog [data-testid="image-preview-dismiss-area"])) {
        filter: blur(4px) !important;
      }
    `],
  ];
}

installAero(aeroSettings);
return !document.documentElement ||
  document.documentElement.getAttribute('data-aero-window-settings') === windowSignature;
)JS";

// Run once in Owl's browser process. The socket only carries settings, never
// executable text. Its close event outlives the DLL and owns all JS teardown.
constexpr char kLive[] = R"LIVE(
function connect(electron, socket, session, install) {
  const { app, webContents } = electron;
  const windows = new Map();
  let latest, closed = false, input = '';

  // This function is serialized into each top-level app document. Keep the
  // installer there so subsequent saves only send a small settings array.
  function update(owner, settings, installer) {
    if (window.top !== window || location.origin !== 'app://-' ||
        location.pathname !== '/index.html') return false;
    const key = Symbol.for('windhawk.translucent-chatgpt');
    const old = window[key];
    if (!settings) {
      if (old?.owner === owner) {
        delete window[key];
        document.dispatchEvent(new Event('windhawk-untinted-aero-release'));
      }
      return true;
    }
    if (old?.owner !== owner) {
      if (!installer) return false;
      document.dispatchEvent(new Event('windhawk-untinted-aero-release'));
      window[key] = { owner, installer };
    }
    const signature = settings.join('/');
    window[key].installer(settings.slice(1), signature);
    return document.documentElement?.getAttribute('data-aero-window-settings') === signature;
  }

  const prefix = '(' + update + ')(' + JSON.stringify(session) + ',';
  const eligible = c => !c.isDestroyed() && c.getType() === 'window' &&
    c.getURL().split(/[?#]/, 1)[0] === 'app://-/index.html';

  // A suspended window must never stall its siblings. Keep only the newest
  // pending save while that window's current execution is in flight.
  async function drain(c, state) {
    if (state.busy) return;
    state.busy = true;
    try {
      while (state.pending && !closed && eligible(c)) {
        const next = state.pending;
        state.pending = null;
        const code = prefix + JSON.stringify(next);
        try {
          if (state.installed && await c.executeJavaScript(code + ')')) continue;
          if (!closed && eligible(c))
            state.installed = await c.executeJavaScript(code + ',' + install + ')');
        } catch {
          // Navigation can destroy a context between discovery and delivery.
          state.installed = false;
        }
      }
    } finally {
      state.busy = false;
    }
  }
  function schedule(c, state) {
    if (!closed && latest && eligible(c)) {
      state.pending = latest;
      void drain(c, state);
    }
  }
  function track(_, c) {
    if (closed || c.isDestroyed() || c.getType() !== 'window' || windows.has(c)) return;
    const state = {
      loaded() {
        state.installed = false;
        schedule(c, state);
      },
      destroyed() { windows.delete(c); },
    };
    windows.set(c, state);
    c.on('did-finish-load', state.loaded);
    c.once('destroyed', state.destroyed);
    schedule(c, state);
  }
  function stop() {
    if (closed) return;
    closed = true;
    app.off('web-contents-created', track);
    for (const [c, state] of windows) {
      c.off('did-finish-load', state.loaded);
      c.off('destroyed', state.destroyed);
      if (eligible(c)) c.executeJavaScript(prefix + 'null)').catch(() => {});
    }
    windows.clear();
    socket.destroy();
  }
  socket.on('error', stop);
  socket.on('close', stop);
  socket.on('data', chunk => {
    input += chunk;
    const lines = input.split('\n');
    input = lines.pop();
    if (input.length > 512) return stop();
    if (!lines.length) return;
    const line = lines.at(-1);
    if (!/^[\w.+-]+\/(balanced|low|full|custom)\/\d{1,3}\/\d{1,3}(\/(true|false)){9}$/.test(line))
      return stop();
    if (latest?.join('/') === line) return;
    const [version, preset, chrome, chat, ...flags] = line.split('/');
    latest = [version, preset, +chrome, +chat, ...flags.map(x => x === 'true')];
    for (const [c, state] of windows) schedule(c, state);
  });
  socket.unref();
  app.on('web-contents-created', track);
  app.whenReady().then(() => {
    if (!closed) for (const c of webContents.getAllWebContents()) track(null, c);
  }).catch(stop);
}
)LIVE";


// Windhawk supplies the metadata version as a wide string. Only version
// characters can be embedded directly in a quoted JavaScript string.
std::string VersionPrefix() {
    constexpr std::wstring_view version = WH_MOD_VERSION;
    static_assert(version.find_first_not_of(
        L"0123456789.-+ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") ==
        std::wstring_view::npos);
    return std::string(version.begin(), version.end()) + "/";
}

// Windhawk adds defaults for new keys on upgrade. Reserve -1 for inheritance
// so every explicit opacity, including zero, wins over the old transparency.
int ReadOpacity(PCWSTR opacityKey, PCWSTR transparencyKey) {
    const int opacity = Wh_GetIntSetting(opacityKey);
    if (opacity == -1)
        return 100 - std::clamp(Wh_GetIntSetting(transparencyKey), 0, 100);
    return std::clamp(opacity, 0, 100);
}

std::string ReadSettings() {
    auto setting = WindhawkUtils::StringSetting::make(L"Transparency");
    if (!*setting.get()) return {};
    const std::wstring_view mode = setting.get();
    const char* preset = mode == L"custom"     ? "custom"
                         : mode == L"balanced" ? "balanced"
                         : mode == L"low"      ? "low"
                                               : "full";

    const int chrome = mode == L"custom" ? ReadOpacity(L"ChromeOpacity", L"ChromeTransparency") : 0;
    const int chat = mode == L"custom" ? ReadOpacity(L"ChatOpacity", L"ChatTransparency") : 0;
    // Build the document signature and renderer payload from the same flags.
    const bool flags[] = {
        Wh_GetIntSetting(L"DisableTooltips") != 0,
        Wh_GetIntSetting(L"UseOpenAISans") != 0,
        Wh_GetIntSetting(L"AutoHideScrollbars") != 0,
        Wh_GetIntSetting(L"LargerScrollbars") != 0,
        Wh_GetIntSetting(L"LargerInterfaceText") != 0,
        Wh_GetIntSetting(L"OpaqueContextMenus") != 0,
        Wh_GetIntSetting(L"IMessageStyleDot") != 0,
        Wh_GetIntSetting(L"EnablePerformanceTweaks") != 0,
        Wh_GetIntSetting(L"TranslucentNotificationPopups") != 0,
    };
    std::string signature = VersionPrefix() + preset + "/" +
                            std::to_string(chrome) + "/" + std::to_string(chat);
    for (bool enabled : flags)
        signature += enabled ? "/true" : "/false";
    return signature + "\n";
}

bool RunInContext(void* isolate, Handle context, std::string_view text) {
    if (!isolate || !context || g_terminating(isolate))
        return false;
    Handle source = nullptr;
    g_newString(&source, isolate, text.data(), 0, static_cast<int>(text.size()));
    if (!source)
        return false;
    Handle script = nullptr;
    g_compileScript(&script, context, source, nullptr);
    if (!script)
        return false;
    Handle result = nullptr;
    if (g_run)
        g_run(script, &result, context);
    else
        g_runWithOptions(script, &result, context, nullptr);
    return result && g_isTrue(result);
}

// The browser process is the only Windhawk client. Keep Node and V8 handles
// on their own thread. A local, single-instance pipe lets Node wait on its
// existing event loop and receive EOF on unload, even while JS is suspended.
HANDLE g_pipe = INVALID_HANDLE_VALUE;
HANDLE g_stop = nullptr, g_changed = nullptr, g_worker = nullptr;
std::string g_bootstrap;
std::atomic_flag g_bootstrapping{};
SRWLOCK g_installLock = SRWLOCK_INIT;
void* g_callTarget = nullptr;

bool FinishIo(OVERLAPPED& op) {
    if (GetLastError() != ERROR_IO_PENDING)
        return false;
    HANDLE events[] = {g_stop, op.hEvent};
    if (WaitForMultipleObjects(2, events, FALSE, INFINITE) != WAIT_OBJECT_0 + 1)
        CancelIoEx(g_pipe, &op);
    DWORD bytes;
    return GetOverlappedResult(g_pipe, &op, &bytes, TRUE) != FALSE;
}

DWORD WINAPI SendSettings(void*) {
    HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!done) {
        g_stopping.store(true);
        Wh_Log(L"Could not create the settings delivery event");
        return 1;
    }
    OVERLAPPED op{};
    op.hEvent = done;
    ULONG client = 0;
    const bool connected =
        (ConnectNamedPipe(g_pipe, &op) || GetLastError() == ERROR_PIPE_CONNECTED ||
         FinishIo(op)) && GetNamedPipeClientProcessId(g_pipe, &client) &&
        client == GetCurrentProcessId();
    // Retire the hook from the worker on success or exhausted retries.
    // During unload Windhawk owns hook removal.
    AcquireSRWLockExclusive(&g_installLock);
    if (!g_stopping.load() && g_callTarget && Wh_RemoveFunctionHook(g_callTarget))
        Wh_ApplyHookOperations();
    ReleaseSRWLockExclusive(&g_installLock);
    if (connected) {
        HANDLE events[] = {g_stop, g_changed};
        std::string previous;
        while (WaitForMultipleObjects(2, events, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
            auto line = ReadSettings();
            if (line.empty() || line == previous) continue;
            op = {};
            op.hEvent = done;
            ResetEvent(done);
            DWORD bytes;
            if (!WriteFile(g_pipe, line.data(), static_cast<DWORD>(line.size()), &bytes, &op) &&
                !FinishIo(op)) break;
            previous = std::move(line);
        }
    }
    CloseHandle(done);
    return 0;
}

void CloseChannel() {
    if (g_worker) {
        SetEvent(g_stop);
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
    }
    if (g_pipe != INVALID_HANDLE_VALUE) CloseHandle(g_pipe);
    if (g_changed) CloseHandle(g_changed);
    if (g_stop) CloseHandle(g_stop);
}

// Limit the pipe to the browser's Windows account. The worker additionally
// verifies the client PID before writing any settings.
HANDLE CreateSettingsPipe(PCSTR path) {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token))
        return INVALID_HANDLE_VALUE;
    SE_TOKEN_USER user{};
    DWORD size;
    const BOOL found = GetTokenInformation(token, TokenUser, &user, sizeof(user), &size);
    CloseHandle(token);
    if (!found) return INVALID_HANDLE_VALUE;

    alignas(DWORD) BYTE storage[sizeof(ACL) + sizeof(ACCESS_ALLOWED_ACE) + SECURITY_MAX_SID_SIZE];
    auto acl = reinterpret_cast<PACL>(storage);
    SECURITY_DESCRIPTOR descriptor;
    if (!InitializeAcl(acl, sizeof(storage), ACL_REVISION) ||
        !AddAccessAllowedAce(acl, ACL_REVISION, FILE_GENERIC_READ | FILE_GENERIC_WRITE,
                             user.TokenUser.User.Sid) ||
        !InitializeSecurityDescriptor(&descriptor, SECURITY_DESCRIPTOR_REVISION) ||
        !SetSecurityDescriptorDacl(&descriptor, TRUE, acl, FALSE))
        return INVALID_HANDLE_VALUE;

    SECURITY_ATTRIBUTES attributes{sizeof(SECURITY_ATTRIBUTES), &descriptor, FALSE};
    return CreateNamedPipeA(path, PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED |
        FILE_FLAG_FIRST_PIPE_INSTANCE, PIPE_TYPE_BYTE | PIPE_REJECT_REMOTE_CLIENTS,
        1, 4096, 4096, 0, &attributes);
}

bool OpenChannel() {
    std::random_device random;
    const auto session = std::to_string(GetCurrentProcessId()) + "-" +
                         std::to_string(random()) + "-" + std::to_string(random());
    const auto path = R"(\\.\pipe\translucent-chatgpt-)" + session;
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_changed = CreateEventW(nullptr, FALSE, TRUE, nullptr);
    g_pipe = CreateSettingsPipe(path.c_str());
    if (!g_stop || !g_changed || g_pipe == INVALID_HANDLE_VALUE) return false;
    g_bootstrap = std::string(R"BOOT((()=>{try{
      const load = process.getBuiltinModule.bind(process);
      const electron = load('module').createRequire(process.execPath)('electron');
      if (!electron?.app || !electron?.webContents) return false;
      const socket = load('net').createConnection('\\\\.\\pipe\\translucent-chatgpt-)BOOT") +
        session + "');\n(" + kLive + ")(electron,socket,'" + session +
        "',function(aeroSettings,windowSignature){\n" + kApplyStyle +
        "\n});return true;}catch{return false}})()";
    return true;
}

// Only bootstrap from a live browser callback, never a worker or renderer.
Handle* Bootstrap(void* function, Handle* result, void* isolate, Handle context,
                  Handle receiver, int argc, Handle* argv) {
    auto returned = g_call(function, result, isolate, context, receiver, argc, argv);
    if (!g_stopping.load() && result && *result && isolate && context &&
        g_getIsolate() == isolate && !g_bootstrapping.test_and_set()) {
        // The flag excludes recursive and concurrent callbacks. Leave it set
        // on success or failure until the worker removes the hook.
        static unsigned probesLeft = 256, installsLeft = 3;
        // Node can identify the browser before Electron's window APIs are
        // available. Reserve the three full attempts for a ready context.
        const bool ready = RunInContext(isolate, context, R"CHECK((()=>{try{
            if (typeof process !== 'object' || process.type !== 'browser' ||
                typeof process.getBuiltinModule !== 'function') return false;
            const electron = process.getBuiltinModule('module').createRequire(process.execPath)('electron');
            return !!(electron?.app && electron?.webContents);
        }catch{return false}})())CHECK");
        if (ready && RunInContext(isolate, context, g_bootstrap)) return returned;
        if (--probesLeft == 0 || (ready && --installsLeft == 0)) {
            Wh_Log(L"ChatGPT settings bootstrap failed, stopping retries");
            SetEvent(g_stop);
        } else {
            g_bootstrapping.clear();
        }
    }
    return returned;
}


bool InstallBrowserHook(HMODULE chrome) {
    g_getIsolate = reinterpret_cast<GetIsolate>(
        GetProcAddress(chrome, "?GetCurrent@Isolate@v8@@SAPEAV12@XZ"));
    g_newString = reinterpret_cast<NewString>(
        GetProcAddress(chrome,
                       "?NewFromUtf8@String@v8@@SA?AV?$MaybeLocal@VString@v8@@@2@"
                       "PEAVIsolate@2@PEBDW4NewStringType@2@H@Z"));
    g_compileScript = reinterpret_cast<CompileScript>(GetProcAddress(
        chrome,
        "?Compile@Script@v8@@SA?AV?$MaybeLocal@VScript@v8@@@2@V?$Local@VContext@v8@@@2@"
        "V?$Local@VString@v8@@@2@PEAVScriptOrigin@2@@Z"));
    g_isTrue = reinterpret_cast<ValuePredicate>(
        GetProcAddress(chrome, "?IsTrue@Value@v8@@QEBA_NXZ"));
    g_terminating = reinterpret_cast<ValuePredicate>(
        GetProcAddress(chrome, "?IsExecutionTerminating@Isolate@v8@@QEAA_NXZ"));
    if (!g_getIsolate || !g_newString || !g_compileScript || !g_isTrue ||
        !g_terminating) {
        Wh_Log(L"Unsupported ChatGPT browser, missing V8 exports");
        return false;
    }
    // Bootstrap requires this exact callback ABI.
    auto call = reinterpret_cast<CallFunction>(GetProcAddress(
        chrome,
        "?Call@Function@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@PEAVIsolate@2@"
        "V?$Local@VContext@v8@@@2@V?$Local@VValue@v8@@@2@HQEAV62@@Z"));

    auto run = reinterpret_cast<RunScript>(
        GetProcAddress(chrome,
                       "?Run@Script@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@V?$Local@"
                       "VContext@v8@@@2@@Z"));
    auto runWithOptions = reinterpret_cast<RunScriptWithOptions>(
        GetProcAddress(chrome,
                       "?Run@Script@v8@@QEAA?AV?$MaybeLocal@VValue@v8@@@2@V?$Local@"
                       "VContext@v8@@@2@V?$Local@VData@v8@@@2@@Z"));
    if (!call || (!run && !runWithOptions)) return false;
    g_run = run;
    g_runWithOptions = runWithOptions;
    g_callTarget = reinterpret_cast<void*>(call);
    return WindhawkUtils::SetFunctionHook(call, Bootstrap, &g_call);
}

using LoadLibraryExFn = decltype(&LoadLibraryExW);
LoadLibraryExFn g_loadLibraryEx = nullptr;
std::atomic<bool> g_attempted = false;

// One thread handles late initialization. A load that races the first
// module lookup is also checked in Wh_ModAfterInit.
void InstallAfterLoad(HMODULE module) {
    AcquireSRWLockExclusive(&g_installLock);
    if (!g_stopping.load() && InstallBrowserHook(module)) {
        if (!Wh_ApplyHookOperations()) {
            Wh_Log(L"Unable to apply the browser hook");
        }
    }
    ReleaseSRWLockExclusive(&g_installLock);
}

HMODULE WINAPI LoadLibraryExHook(LPCWSTR path, HANDLE file, DWORD flags) {
    HMODULE module = g_loadLibraryEx(path, file, flags);
    const DWORD lastError = GetLastError();
    constexpr DWORD nonExecutable =
        DONT_RESOLVE_DLL_REFERENCES | LOAD_LIBRARY_AS_DATAFILE |
        LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    if (module && !(flags & nonExecutable) && !g_stopping.load() &&
        !g_attempted.load(std::memory_order_acquire) &&
        module == GetModuleHandleW(L"chrome.dll") &&
        !g_attempted.exchange(true, std::memory_order_acq_rel)) {
        InstallAfterLoad(module);
    }
    SetLastError(lastError);
    return module;
}

// Skydive is a WinUI process with its own XAML and lifecycle. It never
// starts the Electron settings channel or hooks the browser.
namespace skydive {
using namespace std::literals;
static std::atomic<bool> enabled{true}, minimizeBlur{};

static decltype(&WindowsCreateString) createString;
static decltype(&WindowsCreateStringReference) createReference;
static decltype(&RoActivateInstance) activate;

static size_t LightAlpha(std::wstring_view xml) {
    constexpr auto field = LR"(x:Key="ComposerFieldFill" Color="#C0FCFCFC")"sv;
    auto pos = xml.find(field);
    if (pos == xml.npos || !xml.contains(LR"(x:Key="ComposerMaterial")")) return xml.npos;
    return pos + field.find(L"#C0") + 1;
}

enum class Style { none, glass, blossom, tips, flight };

static Style EditSurface(std::wstring_view xml, std::wstring& edited) {
    auto pos = LightAlpha(xml);
    if (pos != xml.npos) {
        edited.assign(xml);
        edited.replace(pos, 2, L"33");
        return Style::glass;
    }
    if (!xml.contains(LR"(x:Name="Blossom")") || !xml.contains(LR"(x:Name="FoldBase")"))
        return Style::none;

    // Pigment and Energy drive both the open petals and folded logo.
    // Keep the app's transition curves, edge shine and center glyph.
    edited.assign(xml);
    auto palette = [&](std::wstring_view key, const WCHAR* const(&colors)[7]) {
        auto start = edited.find(key);
        if (start == xml.npos) return false;
        auto end = edited.find(L"</LinearGradientBrush>", start);
        if (end == xml.npos) return false;
        constexpr auto color = LR"(Color="#)"sv;
        for (auto value : colors) {
            auto stop = edited.find(color, start);
            if (stop >= end) return false;
            start = stop + color.size();
            if (start + 6 >= end || edited[start + 6] != L'"') return false;
            edited.replace(start, 6, value);
            start += 6;
        }
        return edited.find(color, start) >= end;
    };
    if (!palette(LR"(x:Key="PigmentFill")", {L"B3F6FF", L"53D7FF", L"1EB5FF", L"1592FF",
                                             L"0655ED", L"187AFF", L"6ADFFF"}) ||
        !palette(LR"(x:Key="EnergyFill")", {L"E4FFFF", L"90F7FF", L"55E7FF", L"24C8FF",
                                            L"0085FF", L"20AFFF", L"91F6FF"}))
        return Style::none;
    auto begin = edited.find(LR"(x:Name="Blossom")");
    auto end = edited.find(LR"(x:Name="DockedCursor")", begin);
    if (end == xml.npos) return Style::none;
    constexpr auto base = LR"(Fill="#DDE4EE")"sv;
    while ((begin = edited.find(base, begin)) < end) {
        edited.replace(begin, base.size(), LR"(Fill="#258DFF")");
        begin += base.size();
    }
    return Style::blossom;
}

// Set the fill on the ToolTip itself so its template owns the only frame and padding.
// Keep named TextBlocks intact: Skydive updates their text at run time.
static bool BackTips(std::wstring& x) {
    constexpr auto open = L"<ToolTipService.ToolTip>"sv;
    constexpr auto close = L"</ToolTipService.ToolTip>"sv;
    constexpr auto attr = LR"(ToolTipService.ToolTip=")"sv;
    constexpr auto tipControl =
        LR"(<ToolTip Background="{ThemeResource SolidBackgroundFillColorBaseBrush}">)"sv;
    bool changed = false;
    size_t i = 0;
    while ((i = x.find(open, i)) != x.npos) {
        i += open.size();
        auto end = x.find(close, i);
        if (end == x.npos) break;
        if (x.compare(i, 10, L"<TextBlock") == 0) {
            x.insert(end, L"</ToolTip>");
            x.insert(i, tipControl);
            changed = true;
        }
    }
    // Convert literal attached properties on buttons into equivalent content.
    i = 0;
    while ((i = x.find(attr, i)) != x.npos) {
        auto start = x.rfind(L'<', i);
        auto value = i + attr.size();
        auto quote = x.find(L'"', value);
        auto end = x.find(L'>', quote);
        i = value;
        if (start == x.npos || quote == x.npos || end == x.npos || value == quote ||
            x[value] == L'{' || x.find(L'>', start) != end)
            continue;
        auto tag = x.substr(start + 1, x.find_first_of(L" \r\n\t", start) - start - 1);
        if (tag != L"Button" && tag != L"AppBarButton" && tag != L"ToggleButton") continue;
        auto content = std::wstring(open) + std::wstring(tipControl) +
                       L"<TextBlock Text=\"" + x.substr(value, quote - value) +
                       L"\" TextWrapping=\"Wrap\"/></ToolTip>" + std::wstring(close);
        if (x[end - 1] == L'/')
            x.replace(end - 1, 2, L">" + content + L"</" + tag + L">");
        else
            x.insert(end + 1, content);
        i = value - attr.size();
        x.erase(i, quote + 1 - i);
        changed = true;
    }
    return changed;
}

namespace mx = winrt::Microsoft::UI::Xaml;
namespace sb = winrt::Microsoft::UI::Composition::SystemBackdrops;
using Target = winrt::Microsoft::UI::Composition::ICompositionSupportsSystemBackdrop;
using Connect = HRESULT(WINAPI*)(void*, void*, void*);
using Add = HRESULT(WINAPI*)(void*, void*, bool*);
static Connect connectNative;
static Add addNative;
struct Launch {
    void *backdrop, *target, *root;
};
static thread_local Launch* connecting;
static std::atomic<bool> armed{}, stopping{};
static SRWLOCK setupLock = SRWLOCK_INIT;

template <typename T>
static T Copy(void* raw) {
    T value{nullptr};
    winrt::copy_from_abi(value, raw);
    return value;
}

static bool OwnsLaunch(mx::DependencyObject const& node, int depth = 0) {
    if (!node || depth > 12) return false;
    if (auto element = node.try_as<mx::FrameworkElement>()) {
        if (element.Name() == L"SkydiveFlightGlass" ||
            element.FindName(L"SkydiveFlightGlass")) {
            return true;
        }
    }
    using Tree = mx::Media::VisualTreeHelper;
    for (int i = 0, n = Tree::GetChildrenCount(node); i < n; ++i)
        if (OwnsLaunch(Tree::GetChild(node, i), depth + 1)) return true;
    return false;
}

static HRESULT WINAPI ConnectHook(void* self, void* target, void* root) {
    bool ours = false;
    if (enabled && !stopping && root && armed) {
        try {
            ours = OwnsLaunch(Copy<mx::XamlRoot>(root).Content());
        } catch (...) {
            // Fall back to the original WinUI behavior.
        }
    }
    auto prior = connecting;
    Launch launch{self, target, root};
    connecting = ours ? &launch : nullptr;
    auto hr = connectNative(self, target, root);
    connecting = prior;
    return hr;
}

static void ReduceOpacity(const sb::IDesktopAcrylicController& acrylic) {
    const float tint = acrylic.TintOpacity();
    const float luminosity = acrylic.LuminosityOpacity();
    acrylic.TintOpacity(tint * 0.25f);
    acrylic.LuminosityOpacity(luminosity * 0.25f);
}

static HRESULT WINAPI AddHook(void* self, void* target, bool* ok) {
    auto scope = connecting;
    if (enabled && !stopping && scope && scope->target == target) {
        try {
            auto controller = Copy<sb::ISystemBackdropControllerWithTargets>(self);
            auto acrylic = controller.as<sb::IDesktopAcrylicController>();
            auto backdrop = Copy<mx::Media::ISystemBackdropOverrides>(scope->backdrop)
                                .as<mx::Media::ISystemBackdrop>();
            auto config = backdrop.GetDefaultSystemBackdropConfiguration(
                Copy<Target>(target), Copy<mx::XamlRoot>(scope->root));
            if (config && !config.IsHighContrast()) {
                // The moving artwork never takes focus. Configure its native
                // acrylic before connecting the first visual, not after a timer.
                config.IsInputActive(true);
                controller.SetSystemBackdropConfiguration(config);
                ReduceOpacity(acrylic);
            }
        } catch (...) {
            // Fall back to the original WinUI behavior.
        }
    }
    return addNative(self, target, ok);
}

static bool ArmFlight() {
    if (armed || stopping) return armed && !stopping;
    if (!TryAcquireSRWLockExclusive(&setupLock)) return false;
    if (!armed && !stopping && !connectNative && !addNative) {
        try {
            auto backdrop = mx::Media::DesktopAcrylicBackdrop()
                                .as<mx::Media::ISystemBackdropOverrides>();
            sb::DesktopAcrylicController probe;
            auto controller = probe.as<sb::ISystemBackdropControllerWithTargets>();
            // First ISystemBackdropOverrides method and second controller method.
            auto connect = (*reinterpret_cast<void***>(winrt::get_abi(backdrop)))[6];
            auto add = (*reinterpret_cast<void***>(winrt::get_abi(controller)))[7];
            probe.Close();
            if (WindhawkUtils::SetFunctionHook(reinterpret_cast<Connect>(connect),
                                               ConnectHook, &connectNative) &&
                WindhawkUtils::SetFunctionHook(reinterpret_cast<Add>(add), AddHook, &addNative) &&
                Wh_ApplyHookOperations())
                armed = true;
        } catch (...) {
            // Fall back to the original WinUI behavior.
        }
    }
    ReleaseSRWLockExclusive(&setupLock);
    return armed && !stopping;
}

void BeforeUninit() {
    stopping = true;
    AcquireSRWLockExclusive(&setupLock);
    ReleaseSRWLockExclusive(&setupLock);
}

static bool AllowFlightGlass() {
    HIGHCONTRASTW contrast{sizeof(HIGHCONTRASTW), 0, nullptr};
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) ||
        (contrast.dwFlags & HCF_HIGHCONTRASTON))
        return false;
    DWORD enabled = 0, size = sizeof(enabled);
    return RegGetValueW(HKEY_CURRENT_USER,
                        LR"(Software\Microsoft\Windows\CurrentVersion\Themes\Personalize)",
                        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &enabled,
                        &size) == ERROR_SUCCESS &&
           enabled;
}

static bool FlightGlass(std::wstring_view xml, std::wstring& edited) {
    constexpr auto solid =
        LR"(<Border Background="{ThemeResource SolidBackgroundFillColorSecondaryBrush}"/>)"sv;
    auto at = xml.find(solid);
    if (at == xml.npos || xml.find(L"<Grid Name=\"Glass\"") >= at ||
        xml.find(L"<Grid Name=\"BottomLeft\"") >= at ||
        xml.find(L"<Grid Name=\"Caption\"", at) == xml.npos ||
        !xml.contains(L"<Image Name=\"Icon\"") || !AllowFlightGlass())
        return false;
    // Each outline tile moves with one corner. A single backdrop in the
    // nested fill grids is larger than the visible animation and gets cut
    // square. Give each clipped outline its own matching acrylic instead.
    constexpr auto tile = LR"(<Grid Name="Tile)"sv;
    constexpr auto rim = LR"(<Border CornerRadius=")"sv;
    auto limit = xml.find(L"<Grid Name=\"Caption\"", at);
    auto next = xml.find(tile, at);
    if (next >= limit) return false;
    std::wstring result(xml.substr(0, at));
    result += L"<Border/>";
    size_t cursor = at + solid.size();
    int count = 0;
    while (next < limit) {
        auto start = next;
        next = (std::min)(limit, xml.find(tile, start + tile.size()));
        auto clip = xml.find(L"</Grid.Clip>", start);
        auto shadow = xml.find(L"<Grid Name=\"Shadow", start);
        auto edge = xml.find(rim, shadow);
        if (clip >= shadow || shadow >= edge || edge >= next) return false;
        auto radius = edge + rim.size();
        auto end = xml.find(L'"', radius);
        if (end >= next || end == radius ||
            xml.find(L"FlyoutBorderThemeBrush", end) >= next)
            return false;
        result.append(xml.substr(cursor, edge - cursor));
        result += L"<SystemBackdropElement ";
        if (!count) result += L"Name=\"SkydiveFlightGlass\" ";
        result += L"CornerRadius=\"";
        result.append(xml.substr(radius, end - radius));
        result +=
            LR"(" UseLayoutRounding="False" IsHitTestVisible="False">
          <SystemBackdropElement.SystemBackdrop>
            <DesktopAcrylicBackdrop/>
          </SystemBackdropElement.SystemBackdrop>
        </SystemBackdropElement>)";
        cursor = edge;
        ++count;
    }
    if (!count || !ArmFlight()) return false;
    // The caption is a sibling of the nine moving tiles and has its own radius.
    // Retain the host's animated opacity; give its plate the same native material.
    constexpr auto captionFill =
        LR"(<Border Background="{ThemeResource SolidBackgroundFillColorSecondaryBrush}" Opacity="0.72")"sv;
    auto plate = xml.find(captionFill, limit);
    auto icon = xml.find(L"<Image Name=\"Icon\"", limit);
    if (minimizeBlur && plate < icon) {
        auto corner = xml.find(L"CornerRadius=\"", plate);
        auto end = xml.find(L"/>", plate);
        if (corner < end && end < icon) {
            result.append(xml.substr(cursor, plate - cursor));
            result +=
                L"<SystemBackdropElement Name=\"SkydiveFlightCaption\" "
                L"IsHitTestVisible=\"False\" ";
            result.append(xml.substr(corner, end - corner));
            result +=
                LR"(><SystemBackdropElement.SystemBackdrop><DesktopAcrylicBackdrop/></SystemBackdropElement.SystemBackdrop></SystemBackdropElement>)";
            cursor = end + 2;
        }
    }

    result.append(xml.substr(cursor));
    edited.swap(result);
    return true;
}

static Style Edit(std::wstring_view xml, std::wstring& edited) {
    if (FlightGlass(xml, edited)) return Style::flight;
    auto style = EditSurface(xml, edited);
    if (!xml.contains(L"ToolTipService.ToolTip") || !xml.contains(L"xmlns=")) return style;
    if (style == Style::none) edited.assign(xml);
    if (BackTips(edited) && style == Style::none) return Style::tips;
    return style;
}

// Reference HSTRINGs borrow their buffers. Retain bounded immutable copies per
// style for the host lifetime, including across a Windhawk unload.
struct Dictionary {
    UINT32 length;
    WCHAR* text() { return reinterpret_cast<WCHAR*>(this + 1); }
};
constexpr int bufferCount = 15;
static std::atomic<Dictionary*> buffers[bufferCount]{};
static const WCHAR* Retain(Style style, std::wstring_view xml) {
    // Reserve two slots for the animation with and without caption blur.
    const int first = style == Style::glass ? 0 : style == Style::blossom ? 1 :
                      style == Style::flight ? 2 : 4;
    const int last = first < 2 ? first + 1 : first == 2 ? 4 : bufferCount;
    for (int index = first; index < last; ++index) {
        auto& slot = buffers[index];
        auto cached = slot.load();
        if (!cached) {
            auto heap = GetProcessHeap();
            auto copy = static_cast<Dictionary*>(
                HeapAlloc(heap, 0, sizeof(Dictionary) + (xml.size() + 1) * sizeof(WCHAR)));
            if (!copy) return nullptr;
            copy->length = static_cast<UINT32>(xml.size());
            auto p = copy->text();
            xml.copy(p, xml.size());
            p[xml.size()] = 0;
            if (slot.compare_exchange_strong(cached, copy)) return p;
            HeapFree(heap, 0, copy);
        }
        std::wstring_view prior(cached->text(), cached->length);
        if (prior == xml) return prior.data();
    }
    return nullptr;
}

static bool LooksLikeXaml(std::wstring_view text) {
    const auto first = text.find_first_not_of(L" \t\r\n\uFEFF");
    return first != text.npos && text[first] == L'<';
}

template <class Make>
static HRESULT WithStyle(PCWSTR data, UINT32 length, bool borrowed, Make make) {
    if (enabled && data && length >= 64 && length <= 1024 * 1024 &&
        LooksLikeXaml({data, length})) {
        try {
            std::wstring edited;
            auto style = Edit({data, length}, edited);
            if (style != Style::none && edited.size() <= UINT32_MAX) {
                auto p = borrowed ? Retain(style, edited) : edited.data();
                if (p) {
                    auto hr = make(p, static_cast<UINT32>(edited.size()));
                    if (SUCCEEDED(hr)) return hr;
                }
            }
        } catch (...) {
        }
    }
    return make(data, length);
}

static HRESULT WINAPI CreateStringHook(PCNZWCH data, UINT32 length, HSTRING* out) {
    return WithStyle(data, length, false,
                     [&](PCWSTR p, UINT32 n) { return createString(p, n, out); });
}

static HRESULT WINAPI CreateReferenceHook(PCWSTR data, UINT32 length,
                                          HSTRING_HEADER* header, HSTRING* out) {
    return WithStyle(data, length, true, [&](PCWSTR p, UINT32 n) {
        return createReference(p, n, header, out);
    });
}

static HRESULT WINAPI ActivateHook(HSTRING name, IInspectable** result) {
    auto hr = activate(name, result);
    if (!enabled || FAILED(hr) || !result || !*result || !name) return hr;
    UINT32 n;
    auto p = WindowsGetStringRawBuffer(name, &n);
    if (std::wstring_view(p, n) ==
        L"Microsoft.UI.Composition.SystemBackdrops.DesktopAcrylicController"sv) {
        try {
            auto instance = Copy<winrt::Windows::Foundation::IInspectable>(*result);
            if (auto acrylic = instance.try_as<sb::IDesktopAcrylicController>())
                ReduceOpacity(acrylic);
        } catch (...) {
            // Keep the original activation result if styling is unavailable.
        }
    }
    return hr;
}

void SettingsChanged() {
    // Avoid reloading the DLL on a toggle. Existing XAML can still borrow
    // reference strings from this load, and new surfaces use the saved flags.
    bool active = Wh_GetIntSetting(L"EnableSkydive") != 0;
    if (active) minimizeBlur = Wh_GetIntSetting(L"SkydiveMinimizeBlur") != 0;
    enabled = active;
}

BOOL Init() {
    minimizeBlur = Wh_GetIntSetting(L"SkydiveMinimizeBlur") != 0;
    return WindhawkUtils::SetFunctionHook(WindowsCreateStringReference, CreateReferenceHook,
                                          &createReference) &&
           WindhawkUtils::SetFunctionHook(WindowsCreateString, CreateStringHook, &createString) &&
           WindhawkUtils::SetFunctionHook(RoActivateInstance, ActivateHook, &activate);
}
}  // namespace skydive

enum class Host { other, browser, skydive };
static Host host = Host::other;

static Host IdentifyHost(std::wstring_view exe, std::wstring_view command) {
    if (exe.find(L"\\WindowsApps\\OpenAI.Codex_") == exe.npos)
        return Host::other;
    if (exe.ends_with(L"__2p2nqsd0c76g0\\app\\resources\\skydive\\Skydive.exe"))
        return Host::skydive;
    if (exe.ends_with(L"__2p2nqsd0c76g0\\app\\ChatGPT.exe") &&
        command.find(L" --type=") == command.npos)
        return Host::browser;
    return Host::other;
}

static Host CurrentHost() {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length == ARRAYSIZE(path)) return Host::other;
    return IdentifyHost({path, length}, GetCommandLineW());
}

bool InitializeHook() {
    if (auto chrome = GetModuleHandleW(L"chrome.dll")) {
        g_attempted.store(true);
        if (!InstallBrowserHook(chrome))
            return false;
    } else {
        HMODULE base = GetModuleHandleW(L"kernelbase.dll");
        auto load = base ? reinterpret_cast<LoadLibraryExFn>(
                               GetProcAddress(base, "LoadLibraryExW"))
                         : nullptr;
        if (!load || !WindhawkUtils::SetFunctionHook(load, LoadLibraryExHook,
                                                     &g_loadLibraryEx)) {
            return false;
        }
    }

    return true;
}

BOOL Wh_ModInit() {
    host = CurrentHost();
    if (host == Host::skydive)
        return Wh_GetIntSetting(L"EnableSkydive") && skydive::Init();
    if (host != Host::browser) return FALSE;
    try {
        if (OpenChannel() && InitializeHook()) return TRUE;
    } catch (...) {
        Wh_Log(L"Could not initialize the settings channel");
    }
    CloseChannel();
    return FALSE;
}

void Wh_ModAfterInit() {
    if (host != Host::browser) return;
    g_worker = CreateThread(nullptr, 0, SendSettings, nullptr, 0, nullptr);
    if (!g_worker) {
        g_stopping.store(true);
        Wh_Log(L"Could not start settings delivery");
        return;
    }
    if (auto chrome = GetModuleHandleW(L"chrome.dll")) {
        if (!g_attempted.exchange(true))
            InstallAfterLoad(chrome);
    }
}

void Wh_ModSettingsChanged() {
    if (host == Host::skydive)
        skydive::SettingsChanged();
    else if (host == Host::browser)
        SetEvent(g_changed);
}

void Wh_ModBeforeUninit() {
    if (host == Host::skydive) {
        skydive::BeforeUninit();
        return;
    }
    if (host != Host::browser) return;
    g_stopping.store(true);
    SetEvent(g_stop);
    AcquireSRWLockExclusive(&g_installLock);
    ReleaseSRWLockExclusive(&g_installLock);
    if (g_worker) WaitForSingleObject(g_worker, INFINITE);
}

void Wh_ModUninit() {
    if (host != Host::browser) return;
    CloseChannel();
}

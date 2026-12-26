## 0.2 ([Dec 26, 2026](https://github.com/ramensoftware/windhawk-mods/blob/82ce073ae52d369aa367761cb9b899a70d00bf13/mods/windhawk-ui-translator.wh.cpp))

* Switch to Windhawk 2.0's UI extension channel (`WhUiExtensionRegister` / `PostMessage` / `Unregister`, requires Windhawk 2.0.0-beta.1+), so translation works immediately when the mod is enabled or reloaded while Windhawk's UI is already running and across page reloads.
* Follow Windhawk's `<html lang>` live instead of reading the registry, so UI language changes take effect immediately (including in portable builds), and add Hebrew (`he`) to the target language options.
* Defer thread startup, settings/credential reads, and cache loading until the UI page connects, avoiding unneeded work in Windhawk's windowless elevated helper process, and replace the Win32 message-only dispatch window with a lightweight condition-variable consumer.
* Add the `llmFallbackToEdge` setting (enforced in both the page engine and native HTTP allowlist) so users who select `provider: llm` can prevent any text from being sent to `edge.microsoft.com`.
* Isolate HTTP and cache requests across page reloads, raise the inbound message queue cap to handle large-page bursts, fix boot error reporting, and reset the automatic Edge fallback when LLM settings change.
* Unregister the UI extension first on unload so the page restores original text immediately, and harden WinHTTP deadlines, credential endpoint checks, and cache file handling.
* Clarify Privacy details (`edge.microsoft.com` host, default behavior, undocumented endpoint notice), interactive `cmdkey` setup, and `batchSize` / `batchChars` / `clearCache` setting descriptions.

## 0.1 ([Nov 4, 2026](https://github.com/ramensoftware/windhawk-mods/blob/680d719e41d0ce0736a4cb64b09e4d091977c261/mods/windhawk-ui-translator.wh.cpp))

Initial release.

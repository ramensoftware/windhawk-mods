Adds **Mac Volume & Brightness Pill**, an interactive macOS-style glass pill OSD for Windows 11 Volume and Brightness at the top-center of the screen.

### Why this is a separate mod
- **Different layout & collision model:** Unlike bottom-aligned notification pills (`osd-custom-pill`), this mod is designed specifically for a top-center notch/island layout and actively tracks top-edge island windows (`DWMWA_EXTENDED_FRAME_BOUNDS` / window region + Z-order occlusion checks) so it shifts smoothly below active top-island mods without overlapping them.
- **Interactive focus-safe controls:** Supports direct click/drag scrubbing, mouse-wheel fine stepping, and speaker-icon mute toggling (`WS_EX_NOACTIVATE`) rather than a passive indicator.
- **Multi-layer optical glass renderer:** Implements 6 distinct backdrop-sampled glass materials (Liquid Glass refractive dome/bounce, Smoked Glass, Acrylic grain, Mica tint, Window Glass, and Frosted Light) that go beyond simple solid/gradient pill styling.

## Changelog

If this pull request updates an existing mod, describe the changes inside the changelog markers. Don't include the version number:
<!-- changelog -->
- Changelog item 1...
- Changelog item 2...
<!-- /changelog -->

## Mod authorship

If this pull request introduces a new mod, please complete the section below.

This mod was created by:
- [ ] The submitter, without AI assistance.
- [x] The submitter, with AI assistance.
  - [ ] Claude.
  - [ ] ChatGPT.
  - [x] Gemini.
  - [ ] Another AI (please specify):
- [ ] Other (please specify):

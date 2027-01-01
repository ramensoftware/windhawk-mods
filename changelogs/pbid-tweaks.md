## 1.10.3 ([Jan 1, 2027](https://github.com/ramensoftware/windhawk-mods/blob/25fde607400c2f063f9dfde0f915aedd1ede3196/mods/pbid-tweaks.wh.cpp))

* Settings, Stencil blocks, templates, viewer choices and PC notes are saved in the mod's own storage folder instead of Power BI's browser storage. A repair or reset of Power BI's browser profile keeps them, and large Stencil work no longer hits the browser's storage limit. The first start moves what the older version saved. Each old copy is deleted only after the new file has been written and read back.
* Several Power BI windows pick up each other's changes within a few seconds.
* Export my data, at the bottom of the help panel, saves everything as one JSON file, in a place you pick in a Windows Save dialog. Uninstalling the mod removes its storage folder, so export first.
* A closed Power BI window or dialog no longer keeps a timer of the mod's running.
* Turning the mod off while a Power BI window or dialog is closing no longer risks a crash.
* The README lists every key the mod can leave in Power BI's browser storage.
* An export saved after a long wait in the Save dialog still says "Saved", and an export Windows could not put in place names the file that holds it.
* Theme check and Header check compare each visual with the style preset it uses (its own choice, else its type's default preset, else Base). The card names where each theme value came from and which preset it compared with.

## 1.9.2 ([Dec 20, 2026](https://github.com/ramensoftware/windhawk-mods/blob/0576c18899e5af721cdd44c06a24bd94d3d65955/mods/pbid-tweaks.wh.cpp))

* The readme shows the skins and the tools as they look in the current build: the Analytic Endeavors group on the View ribbon, Bookmarks' page cards and Stencil's scrim bar.
* In Model view's Annotate mode, a relationship line takes clicks only where it is drawn, so the inside of a bend stays clickable even if Power BI stops limiting a line's clicks to its stroke.

## 1.9.1 ([Dec 18, 2026](https://github.com/ramensoftware/windhawk-mods/blob/8e35c6f448526ca2e491440c85fc837b2086f862/mods/pbid-tweaks.wh.cpp))

* By page shows each page of the Bookmarks pane as a card: the page's heading and its bookmarks sit in one box, so names keep their room.
* Icons on every Bookmarks row tell pages, groups and bookmarks apart, with the names lined up.
* A bookmark group with bookmarks on several pages shows on each of them, headed with that page's share ("2 of 6"). Folding it on any page folds the whole group.
* A bookmark's glyphs and the caret that opens what it carries are one button at the right of the row, and More options takes less room, leaving more of each name.
* Stencil blocks deleted from a copied report stay deleted after Power BI restarts.
* The mod's description of Bookmarks matches what it does now: the inspector in Power BI's own pane, page cards, icons, "2 of 6" group headings and the breakdown on each row's glyphs.
* A click on a block in Stencil selects the block, also when its scrim wraps other blocks. The block's Scrim button selects the scrim, and the scrim's bar now starts with a ‹ Block button that goes back to the block.
* The Edit scrims bar no longer sits on top of Stencil's strip. It takes the strip's place under the page, and the strip comes back when the editor closes, so its Edit scrims and Refit buttons can no longer throw away or overwrite your edits.
* Edit scrims offers every scrim color, with the same menu as Stencil: theme colors, light tints, neutrals and a hex box.
* Esc in an Edit scrims x, y, w or h box puts the value back instead of closing the editor without asking.
* Stencil's "scrims off" count stays right while Edit scrims is open.
* The x, y, w and h boxes' arrows match the bar, dark or light in every skin and in Power BI's own look, and no longer cover the numbers.
* Drawings among related tables take clicks in Model view's Annotate mode. Power BI's layer of relationship lines covered them, so a group frame or shape inside it could not be selected, moved or right-clicked. The lines still take their own clicks.

## 1.8.2 ([Dec 16, 2026](https://github.com/ramensoftware/windhawk-mods/blob/79cec6a1ec4d3a44e15c1f3764cae32e69e92322/mods/pbid-tweaks.wh.cpp))

* New Analytic Endeavors group after Skins on the View ribbon, with two small buttons: Our website and More free tools. Each opens analyticendeavors.com in your default browser; nothing is sent until you click one.
* New setting, Advanced > Hide the Analytic Endeavors group, off by default: turn it on to hide the group from the View ribbon. Restart Power BI after changing it, as with every setting.

## 1.7.3 ([Dec 12, 2026](https://github.com/ramensoftware/windhawk-mods/blob/dfcce2ddb431a3c7290247743ec0e59b8ea840af/mods/pbid-tweaks.wh.cpp))

* Filter map badges no longer blink when you first hover them on a page. A badge whose content has not changed now stays as it is, and one whose content changed is redrawn at once.
* Moving from a held card to another badge shows that badge's card and outlines, such as the slicer behind a filter. Closing a card with Esc, or opening another tool, no longer opens the next badge's card.
* Opening the Drawings list in Model view no longer leaves a black band above the panel; that space takes the diagram's own background color.
* The small tab that joined each badge row to its visual is gone; hovering a badge still outlines its visual.
* A Filter map card opened right after the page redraws keeps its slicer and cross-filter sources (numbered pins and "from" text).

## 1.7.1 ([Dec 6, 2026](https://github.com/ramensoftware/windhawk-mods/blob/fef0d9b4e4f2ac612c42cae70308b2f7f76f3a97/mods/pbid-tweaks.wh.cpp))

Initial release.

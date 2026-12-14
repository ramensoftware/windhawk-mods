// ==WindhawkMod==
// @id              paprika-webview-extensions
// @name            Paprika 4 Browser Extensions
// @description     Loads unpacked, .zip, and .crx browser extensions into Paprika Recipe Manager 4's embedded WebView2 browser using the official AddBrowserExtensionAsync API.
// @version         1.2.0
// @author          sjain882
// @github          https://github.com/sjain882
// @include         Paprika.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lshell32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Paprika 4 Browser Extensions

Use Chromium browser extensions inside [Paprika Recipe Manager 4's](https://www.paprikaapp.com/) built-in browser (without affecting other browsers on your system)

> **Important:** Always close Paprika Recipe Manager 4 before disabling, updating or removing the mod.

> **Note:** Paprika 4 must be restarted to reflect new mod settings.

Recipe sites are notorious for large ad banners, auto-playing videos, cookie pop-ups and paywalls that get in the way of browsing and clipping recipes.

This mod allows Paprika 4 to load `.zip`, `.crx`, or unpacked extensions placed in a directory of your choice.

Extension onboarding pages, options pages and toolbar popup UIs function normally and are accessible via context menus. They open in separate windows rather than overriding your open recipes.

Manifest v2 extensions (such as the original uBlock Origin) are fully supported.

![Paprika built-in browser running with extensions enabled](https://raw.githubusercontent.com/sjain882/my-windhawk-mods/refs/heads/main/paprika-webview-extensions/preview.png)

---

## How to Use

1. **Open your extensions folder** (default: `%LocalAppData%\Paprika Browser Extensions`):
   
   In Paprika's built-in browser, use `Shift + Right-Click` (or `Ctrl + Shift + E`) → **Extensions** → **Open Extensions Folder...**.
   
   *(Note: if desired, you can specify a custom folder in the mod's settings)*
2. **Drop extensions inside** as `.zip` archives, `.crx` files, or unpacked folders.
3. **Restart Paprika** to load any newly added or removed extensions.

> **Note:** If you see popups like this that look like they're coming from Microsoft Edge:
> 
> ![Edge WebView2 Extension Permission Request Dialog](https://raw.githubusercontent.com/sjain882/my-windhawk-mods/refs/heads/main/paprika-webview-extensions/perms.png)
> 
> You can safely click allow.
> 
> Everything stays completely isolated inside Paprika's own separate browser profile - your desktop Microsoft Edge extensions, cookies, and settings remain untouched.
> 
> The popup only looks like it comes from Microsoft Edge as Paprika 4 uses Microsoft Edge WebView2 to power its built-in web browser.

---

## Accessing Extension Settings & Menus

Paprika replaces the normal browser right-click menu with its own recipe tools (*Add Photo to Recipe*, *Copy Photo*, *Save Photo*). To keep both workflows accessible:

* **Right-Click:** Opens Paprika's standard recipe menu as usual (to e.g, import site images)
* **`Shift + Right-Click`:** Opens the full browser context menu with an **Extensions** submenu at the bottom to open any extension's options page (or use extension right-click tools like uBlock Origin's element picker).
* **`Ctrl + Shift + E`:** Opens a quick popup menu anywhere in Paprika to jump straight to an extension's settings or open your extensions folder.

*(Note: you can flip the default click behavior in the mod's settings if you prefer normal right-click to open the browser menu.)*

> **Note:** Currently, if you try to access uBlock Origin's UI, you won't see the per-website popup menu with the power button allowing you to disable uBO for the current page. Instead, you'll only see the full uBO settings page.
> 
>  If you wish to exclude a site from uBO, you must add its domain to the "Trusted sites" tab on this options page, then click Apply changes.
> 
> At this time, I felt that resolving this issue and supporting popup GUIs for problematic extensions would overcomplicate the mod's internals, as it would need to adapt to each extension's code. I might consider this in a future update if I receive enough requests.

---

## Recommended Extensions

* **[uBlock Origin MV2](https://github.com/gorhill/ublock/releases/latest)** *(download the `uBlock0_*.chromium.zip` release)*
  * **Why:** Recipe blogs are among the heaviest ad-and-tracker pages on the web. Full uBlock Origin strips video overlays, sticky banners, and tracking scripts so pages load fast and Paprika's recipe clipper grabs clean text.
* **[Bypass Paywalls Clean](https://gitflic.ru/project/magnolia1234/bpc_uploads/blob?file=bypass-paywalls-chrome-clean-master.zip&branch=main)** *(click the download icon on the right - downloads the latest `.zip` Chromium release)*
  * **Why:** Unlocks recipes and food articles behind metered or soft paywalls (such as NYT Cooking, Bon Appétit, Epicurious, and The Telegraph) so you can read and download them directly inside Paprika.
  * Recommended to 1. Enable "Check for rule updates at startup" then 2. Go to bottom, 3. Select all sites, 4. Save.
  * Also highly recommended to enable all custom site options and accept all permissions.
  * There is little risk in doing so, since you won't be accessing anything other than recipe pages from within Paprika, and BPC is a well trusted extension in the community, but please do so at your own discretion.
* **[Consent-O-Matic](https://github.com/cavi-au/Consent-O-Matic/releases/latest)** (download the `*unpacked-release-chromium.zip` file) *OR* **[I still don't care about cookies](https://github.com/OhMyGuus/I-Still-Dont-Care-About-Cookies/releases/latest)** (download the `ISDCAC-chrome-source.zip` file)
  * **Why:** Automatically dismisses annoying cookie dialogs that add yet more barriers to sifting through thousands of meal prep recipes.
  * Consent-O-Matic is known to be more lightweight than the latter extension.

---

## Mod settings

> **Note:** Paprika 4 must be restarted to reflect new mod settings.

### Extensions Folder

Folder scanned for unpacked extensions, .zip, and .crx files. Defaults to `%LocalAppData%\Paprika Browser Extensions` (remains saved if the mod is uninstalled). Requires restarting Paprika.

### Extra Extension Paths

Optional semicolon-separated list of additional unpacked folders, .zip files, or .crx files outside Extensions Folder. Requires restarting Paprika.

### Excluded Extension IDs

Optional comma-separated extension IDs, folder names, archive names, or manifest names to skip and uninstall. Requires restarting Paprika.

### Allow Legacy Manifest V2 Extensions

Appends --disable-features=ExtensionManifestV2Disabled to AdditionalBrowserArguments so Manifest V2 extensions load alongside Manifest V3 extensions on WebView2 v158+. Requires restarting Paprika.

### Default Right-Click Menu

Choose which right-click menu opens normally in Paprika's browser; hold Shift while right-clicking to open the other menu. Takes effect immediately.

---

## Uninstallation

To disable all extensions, you can simply quit Paprika and remove the mod.

> **Note:** Your extension collection in `%LocalAppData%\Paprika Browser Extensions` (or your custom extensions folder) remains saved when you uninstall the mod, so you will not lose your downloaded extensions. The mod's internal extracted cache and state files in Windhawk's mod storage are removed automatically.

Installed extension files will remain in Paprika's WebView2 profile directory, but no longer load at startup.

If you would still like to remove all extension files from Paprika's profile (unnecessary), follow the below steps. This procedure allows the mod to perform its own cleanup.

1. Ensure the mod is **enabled** (!)
2. Open Paprika and navigate to the browser.
3. Open your extensions folder via `Shift + Right-Click` (or `Ctrl + Shift + E`) → **Extensions** → **Open Extensions Folder...**.
4. Quit Paprika.
5. Empty the extensions folder you opened.
6. Restart Paprika again and navigate to the browser.
7. Quit Paprika.
8. Remove the mod.

---

## Technical Details

Loads unpacked folders, `.zip` archives, and `.crx` packages into Paprika Recipe Manager 4's
embedded WebView2 browser using WebView2's official `ICoreWebView2Profile7::AddBrowserExtension`
API, and lets you switch between Paprika's right-click menu and the native Edge WebView2
right-click menu (with an **Extensions ▸** submenu).

### How It Works Internally

1. **Official WebView2 Extension API (No Chromium Internals)**
   - Hooks `WebView2Loader.dll`'s `CreateCoreWebView2EnvironmentWithOptions` and `CreateCoreWebView2Environment` (including delayed `LoadLibraryExW` loads) to enable `ICoreWebView2EnvironmentOptions6::put_AreBrowserExtensionsEnabled(TRUE)` directly on Paprika's options object (avoiding retained mod-owned COM wrappers across unload) and optionally merge `--disable-features=ExtensionManifestV2Disabled` into `AdditionalBrowserArguments` without clobbering existing flags.
   - Wraps the environment and controller completion handlers across all four WebView2 controller creation paths (`CreateCoreWebView2Controller`, `CreateCoreWebView2CompositionController`, and both `*WithOptions` variants) to reach `ICoreWebView2_13::get_Profile` → `ICoreWebView2Profile7`.
   - Reconciles extensions through the official profile API: `GetBrowserExtensions` → `Remove` (for deleted or excluded extensions) → `AddBrowserExtension` (for new or updated ones).

2. **Background Archive Extraction & Stable Mod-Storage Cache**
   - Unpacked folders load directly. `.zip` and `.crx` packages (CRX2/CRX3 header-parsed with a `PK\x03\x04` fallback) are extracted on a background worker thread using `%windir%\System32\tar.exe` into stable per-extension folders under Windhawk's dedicated mod storage (`Wh_GetModStoragePath`, `cache\<SanitizedManifestName>`), so Paprika's UI thread never freezes and archive updates keep the same path, extension ID, and saved settings/filter lists.
   - Lightweight `archive_cache.tsv` and `installed.tsv` files in Windhawk's mod storage track archive signatures and `extension_id` → path + `manifest.json` signature, keeping unchanged extensions in place while cleanly uninstalling removed ones and pruning orphaned cache folders without following symlinks or junctions.

3. **Standalone Extension Windows, Context Menu Switcher & Safe Unloading**
   - Opening an extension from the **Extensions ▸** submenu or `Ctrl + Shift + E`—as well as extension/onboarding navigations intercepted via `ICoreWebView2::add_NavigationStarting` and `ICoreWebView2::add_NewWindowRequested`—launches a dedicated resizable WebView2 popup window sharing Paprika's environment/profile so your open recipe page is never replaced.
   - Wraps Paprika's `ICoreWebView2_11::add_ContextMenuRequested` handler in a COM proxy. When Paprika's menu is active, the event forwards untouched; when Edge's native menu is active (via setting or `Shift + Right-Click`), Paprika's handler is bypassed (`put_Handled(FALSE)`) and an **Extensions ▸** submenu is inserted via `ICoreWebView2Environment9::CreateContextMenuItem`.
   - `Ctrl + Shift + E` uses `WindhawkUtils::SetWindowSubclassFromAnyThread` on `HwndWrapper[Paprika...]` paired with `ICoreWebView2Controller::add_AcceleratorKeyPressed` (posting out of the WebView2 callback before calling `TrackPopupMenuEx` to avoid re-entrant modal loops).
   - During `Wh_ModUninit`, a per-UI-thread `HWND_MESSAGE` cleanup window dismisses any open popup menu (`EndMenu`), destroys open extension popup windows, unregisters all WebView2 event callbacks (restoring Paprika's original handlers), releases all WebView2 COM references on their owning UI thread, and removes subclasses synchronously via `WindhawkUtils::RemoveWindowSubclassFromAnyThread`.

### Why This Approach Holds Up Across Paprika Updates

- **No Paprika-specific offsets or patching:** The mod never hooks `Paprika.dll` internals, WPF visual trees, or private Chromium symbols. As long as Paprika hosts WebView2, Paprika updates will not break it.
- **Immutable COM ABI:** Every hooked interface (`ICoreWebView2Environment*`, `ICoreWebView2_11`, `ICoreWebView2_13`, `ICoreWebView2Profile7`) is a published, versioned Microsoft COM contract whose IIDs and vtable layouts remain stable across WebView2 Runtime updates.
- **Compile-time vtable verification:** Every inline COM vtable slot is verified against `Microsoft.Web.WebView2.Core.dll` metadata and enforced with `static_assert(offsetof(...))`, preventing silent ABI mismatches without requiring external WebView2 SDK headers.
- **Zero external dependencies:** Self-contained C++23 using only standard Windows/COM libraries (`ole32`, `shell32`, `comctl32`) and built-in `%windir%\System32\tar.exe`, compiling cleanly under Windhawk's Clang toolchain with zero warnings.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- ExtensionsFolder: "%LocalAppData%\\Paprika Browser Extensions"
  $name: Extensions Folder
  $description: Folder scanned for unpacked extensions, .zip, and .crx files. Defaults to %LocalAppData%\Paprika Browser Extensions (remains saved if the mod is uninstalled). Requires restarting Paprika.
- ExtraExtensionPaths: ""
  $name: Extra Extension Paths
  $description: Optional semicolon-separated list of additional unpacked folders, .zip files, or .crx files outside Extensions Folder. Requires restarting Paprika.
- ExcludedExtensionIds: ""
  $name: Excluded Extension IDs
  $description: Optional comma-separated extension IDs, folder names, archive names, or manifest names to skip and uninstall. Requires restarting Paprika.
- AllowLegacyMV2: true
  $name: Allow Legacy Manifest V2 Extensions
  $description: Appends --disable-features=ExtensionManifestV2Disabled to AdditionalBrowserArguments so Manifest V2 extensions load alongside Manifest V3 extensions on WebView2 v158+. Requires restarting Paprika.
- DefaultRightClickMenu: paprika
  $name: Default Right-Click Menu
  $description: Choose which right-click menu opens normally in Paprika's browser; hold Shift while right-clicking to open the other menu. Takes effect immediately.
  $options:
  - paprika: Paprika menu (Shift+Right-Click for Edge menu + Extensions)
  - edge: Edge menu + Extensions (Shift+Right-Click for Paprika menu)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <commctrl.h>
#include <objbase.h>
#include <shellapi.h>
#include <shlobj.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// ============================================================================
// Verified WebView2 COM IIDs & Vtable Definitions
// Verified against C:\Program Files\Paprika Recipe Manager 4\Microsoft.Web.WebView2.Core.dll (v1.0.4191.47)
// ============================================================================

namespace wv2 {

// {00000000-0000-0000-c000-000000000046} (inline to avoid requiring -luuid)
constexpr GUID IID_IUnknownLocal = {
    0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};

// {80a22ae3-be7c-4ce2-afe1-5a50056cdeeb}
constexpr GUID IID_ICoreWebView2Environment3 = {
    0x80a22ae3, 0xbe7c, 0x4ce2, {0xaf, 0xe1, 0x5a, 0x50, 0x05, 0x6c, 0xde, 0xeb}};

// {f06f41bf-4b5a-49d8-b9f6-fa16cd29f274}
constexpr GUID IID_ICoreWebView2Environment9 = {
    0xf06f41bf, 0x4b5a, 0x49d8, {0xb9, 0xf6, 0xfa, 0x16, 0xcd, 0x29, 0xf2, 0x74}};

// {ee0eb9df-6f12-46ce-b53f-3f47b9c928e0}
constexpr GUID IID_ICoreWebView2Environment10 = {
    0xee0eb9df, 0x6f12, 0x46ce, {0xb5, 0x3f, 0x3f, 0x47, 0xb9, 0xc9, 0x28, 0xe0}};

// {2fde08a8-1e9a-4766-8c05-95a9ceb9d1c5}
constexpr GUID IID_ICoreWebView2EnvironmentOptions = {
    0x2fde08a8, 0x1e9a, 0x4766, {0x8c, 0x05, 0x95, 0xa9, 0xce, 0xb9, 0xd1, 0xc5}};

// {57d29cc3-c84f-42a0-b0e2-effbd5e179de}
constexpr GUID IID_ICoreWebView2EnvironmentOptions6 = {
    0x57d29cc3, 0xc84f, 0x42a0, {0xb0, 0xe2, 0xef, 0xfb, 0xd5, 0xe1, 0x79, 0xde}};

// {4e8a3389-c9d8-4bd2-b6b5-124fee6cc14d}
constexpr GUID IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler = {
    0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};

// {6c4819f3-c9b7-4260-8127-c9f5bde7f68c}
constexpr GUID IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler = {
    0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};

// {02fab84b-1428-4fb7-ad45-1b2e64736184}
constexpr GUID IID_ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler = {
    0x02fab84b, 0x1428, 0x4fb7, {0xad, 0x45, 0x1b, 0x2e, 0x64, 0x73, 0x61, 0x84}};

// {4d00c0d1-9434-4eb6-8078-8697a560334f}
constexpr GUID IID_ICoreWebView2Controller = {
    0x4d00c0d1, 0x9434, 0x4eb6, {0x80, 0x78, 0x86, 0x97, 0xa5, 0x60, 0x33, 0x4f}};

// {0be78e56-c193-4051-b943-23b460c08bdb}
constexpr GUID IID_ICoreWebView2_11 = {
    0x0be78e56, 0xc193, 0x4051, {0xb9, 0x43, 0x23, 0xb4, 0x60, 0xc0, 0x8b, 0xdb}};

// {f75f09a8-667e-4983-88d6-c8773f315e84}
constexpr GUID IID_ICoreWebView2_13 = {
    0xf75f09a8, 0x667e, 0x4983, {0x88, 0xd6, 0xc8, 0x77, 0x3f, 0x31, 0x5e, 0x84}};

// {7b4c7906-a1aa-4cb4-b723-db09f813d541}
constexpr GUID IID_ICoreWebView2Profile7 = {
    0x7b4c7906, 0xa1aa, 0x4cb4, {0xb7, 0x23, 0xdb, 0x09, 0xf8, 0x13, 0xd5, 0x41}};

// {fce16a1c-f107-4601-8b75-fc4940ae25d0}
constexpr GUID IID_ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler = {
    0xfce16a1c, 0xf107, 0x4601, {0x8b, 0x75, 0xfc, 0x49, 0x40, 0xae, 0x25, 0xd0}};

// {df1aab27-82b9-4ab6-aae8-017a49398c14}
constexpr GUID IID_ICoreWebView2ProfileAddBrowserExtensionCompletedHandler = {
    0xdf1aab27, 0x82b9, 0x4ab6, {0xaa, 0xe8, 0x01, 0x7a, 0x49, 0x39, 0x8c, 0x14}};

// {8e41909a-9b18-4bb1-8cdf-930f467a50be}
constexpr GUID IID_ICoreWebView2BrowserExtensionRemoveCompletedHandler = {
    0x8e41909a, 0x9b18, 0x4bb1, {0x8c, 0xdf, 0x93, 0x0f, 0x46, 0x7a, 0x50, 0xbe}};

// {04d3fe1d-ab87-42fb-a898-da241d35b63c}
constexpr GUID IID_ICoreWebView2ContextMenuRequestedEventHandler = {
    0x04d3fe1d, 0xab87, 0x42fb, {0xa8, 0x98, 0xda, 0x24, 0x1d, 0x35, 0xb6, 0x3c}};

// {49e1d0bc-fe9e-4481-b7c2-32324aa21998}
constexpr GUID IID_ICoreWebView2CustomItemSelectedEventHandler = {
    0x49e1d0bc, 0xfe9e, 0x4481, {0xb7, 0xc2, 0x32, 0x32, 0x4a, 0xa2, 0x19, 0x98}};

// {b29c7e28-fa79-41a8-8e44-65811c76dcb2}
constexpr GUID IID_ICoreWebView2AcceleratorKeyPressedEventHandler = {
    0xb29c7e28, 0xfa79, 0x41a8, {0x8e, 0x44, 0x65, 0x81, 0x1c, 0x76, 0xdc, 0xb2}};

// {9adbe429-f36d-432b-9ddc-f8881fbd76e3}
constexpr GUID IID_ICoreWebView2NavigationStartingEventHandler = {
    0x9adbe429, 0xf36d, 0x432b, {0x9d, 0xdc, 0xf8, 0x88, 0x1f, 0xbd, 0x76, 0xe3}};

// {d4c185fe-c81c-4989-97af-2d3fa7ab5651}
constexpr GUID IID_ICoreWebView2NewWindowRequestedEventHandler = {
    0xd4c185fe, 0xc81c, 0x4989, {0x97, 0xaf, 0x2d, 0x3f, 0xa7, 0xab, 0x56, 0x51}};

// {5c19e9e0-092f-486b-affa-ca8231913039}
constexpr GUID IID_ICoreWebView2WindowCloseRequestedEventHandler = {
    0x5c19e9e0, 0x092f, 0x486b, {0xaf, 0xfa, 0xca, 0x82, 0x31, 0x91, 0x30, 0x39}};

struct EventRegistrationToken {
    int64_t value;
};

enum COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND : int32_t {
    COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_COMMAND = 0,
    COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_CHECK_BOX = 1,
    COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_RADIO = 2,
    COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_SEPARATOR = 3,
    COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_SUBMENU = 4,
};

enum COREWEBVIEW2_KEY_EVENT_KIND : int32_t {
    COREWEBVIEW2_KEY_EVENT_KIND_KEY_DOWN = 0,
    COREWEBVIEW2_KEY_EVENT_KIND_KEY_UP = 1,
    COREWEBVIEW2_KEY_EVENT_KIND_SYSTEM_KEY_DOWN = 2,
    COREWEBVIEW2_KEY_EVENT_KIND_SYSTEM_KEY_UP = 3,
};

struct ICoreWebView2Environment;
struct ICoreWebView2Environment3;
struct ICoreWebView2Environment9;
struct ICoreWebView2Environment10;
struct ICoreWebView2EnvironmentOptions;
struct ICoreWebView2EnvironmentOptions6;
struct ICoreWebView2Controller;
struct ICoreWebView2CompositionController;
struct ICoreWebView2ControllerOptions;
struct ICoreWebView2;
struct ICoreWebView2_11;
struct ICoreWebView2_13;
struct ICoreWebView2Profile;
struct ICoreWebView2Profile7;
struct ICoreWebView2BrowserExtension;
struct ICoreWebView2BrowserExtensionList;
struct ICoreWebView2ContextMenuItem;
struct ICoreWebView2ContextMenuItemCollection;
struct ICoreWebView2ContextMenuRequestedEventArgs;
struct ICoreWebView2ContextMenuRequestedEventHandler;
struct ICoreWebView2CustomItemSelectedEventHandler;
struct ICoreWebView2AcceleratorKeyPressedEventArgs;
struct ICoreWebView2AcceleratorKeyPressedEventHandler;
struct ICoreWebView2NavigationStartingEventArgs;
struct ICoreWebView2NavigationStartingEventHandler;
struct ICoreWebView2NewWindowRequestedEventArgs;
struct ICoreWebView2NewWindowRequestedEventHandler;
struct ICoreWebView2WindowCloseRequestedEventHandler;
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler;
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler;
struct ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler;
struct ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler;
struct ICoreWebView2ProfileAddBrowserExtensionCompletedHandler;
struct ICoreWebView2BrowserExtensionRemoveCompletedHandler;
struct ICoreWebView2BrowserExtensionEnableCompletedHandler;

// ICoreWebView2Environment (slot 3: CreateCoreWebView2Controller)
struct ICoreWebView2EnvironmentVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Environment*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Environment*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Environment*);
    HRESULT(STDMETHODCALLTYPE* CreateCoreWebView2Controller)(
        ICoreWebView2Environment*,
        HWND,
        ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
};
static_assert(offsetof(ICoreWebView2EnvironmentVtbl, CreateCoreWebView2Controller) == 3 * sizeof(void*));
struct ICoreWebView2Environment {
    const ICoreWebView2EnvironmentVtbl* lpVtbl;
};

// ICoreWebView2Environment3 (slot 9: CreateCoreWebView2CompositionController)
struct ICoreWebView2Environment3Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Environment3*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Environment3*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Environment3*);
    void* _gap3_8[6];
    HRESULT(STDMETHODCALLTYPE* CreateCoreWebView2CompositionController)(
        ICoreWebView2Environment3*,
        HWND,
        ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
};
static_assert(offsetof(ICoreWebView2Environment3Vtbl, CreateCoreWebView2CompositionController) == 9 * sizeof(void*));
struct ICoreWebView2Environment3 {
    const ICoreWebView2Environment3Vtbl* lpVtbl;
};

// ICoreWebView2Environment9 (slot 19: CreateContextMenuItem; _VtblGap1_16)
struct ICoreWebView2Environment9Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Environment9*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Environment9*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Environment9*);
    void* _gap3_18[16];
    HRESULT(STDMETHODCALLTYPE* CreateContextMenuItem)(
        ICoreWebView2Environment9*,
        LPCWSTR,
        IStream*,
        COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND,
        ICoreWebView2ContextMenuItem**);
};
static_assert(offsetof(ICoreWebView2Environment9Vtbl, CreateContextMenuItem) == 19 * sizeof(void*));
struct ICoreWebView2Environment9 {
    const ICoreWebView2Environment9Vtbl* lpVtbl;
};

// ICoreWebView2Environment10 (slots 21 & 22: *WithOptions; _VtblGap1_17)
struct ICoreWebView2Environment10Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Environment10*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Environment10*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Environment10*);
    void* _gap3_19[17];
    void* CreateCoreWebView2ControllerOptions;
    HRESULT(STDMETHODCALLTYPE* CreateCoreWebView2ControllerWithOptions)(
        ICoreWebView2Environment10*,
        HWND,
        ICoreWebView2ControllerOptions*,
        ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* CreateCoreWebView2CompositionControllerWithOptions)(
        ICoreWebView2Environment10*,
        HWND,
        ICoreWebView2ControllerOptions*,
        ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
};
static_assert(offsetof(ICoreWebView2Environment10Vtbl, CreateCoreWebView2ControllerWithOptions) == 21 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Environment10Vtbl, CreateCoreWebView2CompositionControllerWithOptions) == 22 * sizeof(void*));
struct ICoreWebView2Environment10 {
    const ICoreWebView2Environment10Vtbl* lpVtbl;
};

// ICoreWebView2EnvironmentOptions (slots 3..10)
struct ICoreWebView2EnvironmentOptionsVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2EnvironmentOptions*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2EnvironmentOptions*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2EnvironmentOptions*);
    HRESULT(STDMETHODCALLTYPE* get_AdditionalBrowserArguments)(ICoreWebView2EnvironmentOptions*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* put_AdditionalBrowserArguments)(ICoreWebView2EnvironmentOptions*, LPCWSTR);
    HRESULT(STDMETHODCALLTYPE* get_Language)(ICoreWebView2EnvironmentOptions*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* put_Language)(ICoreWebView2EnvironmentOptions*, LPCWSTR);
    HRESULT(STDMETHODCALLTYPE* get_TargetCompatibleBrowserVersion)(ICoreWebView2EnvironmentOptions*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* put_TargetCompatibleBrowserVersion)(ICoreWebView2EnvironmentOptions*, LPCWSTR);
    HRESULT(STDMETHODCALLTYPE* get_AllowSingleSignOnUsingOSPrimaryAccount)(ICoreWebView2EnvironmentOptions*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* put_AllowSingleSignOnUsingOSPrimaryAccount)(ICoreWebView2EnvironmentOptions*, BOOL);
};
static_assert(offsetof(ICoreWebView2EnvironmentOptionsVtbl, get_AdditionalBrowserArguments) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2EnvironmentOptionsVtbl, put_AllowSingleSignOnUsingOSPrimaryAccount) == 10 * sizeof(void*));
struct ICoreWebView2EnvironmentOptions {
    const ICoreWebView2EnvironmentOptionsVtbl* lpVtbl;
};

// ICoreWebView2EnvironmentOptions6 (inherits IUnknown directly; slots 3 & 4)
struct ICoreWebView2EnvironmentOptions6Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2EnvironmentOptions6*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2EnvironmentOptions6*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2EnvironmentOptions6*);
    HRESULT(STDMETHODCALLTYPE* get_AreBrowserExtensionsEnabled)(ICoreWebView2EnvironmentOptions6*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* put_AreBrowserExtensionsEnabled)(ICoreWebView2EnvironmentOptions6*, BOOL);
};
static_assert(offsetof(ICoreWebView2EnvironmentOptions6Vtbl, get_AreBrowserExtensionsEnabled) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2EnvironmentOptions6Vtbl, put_AreBrowserExtensionsEnabled) == 4 * sizeof(void*));
struct ICoreWebView2EnvironmentOptions6 {
    const ICoreWebView2EnvironmentOptions6Vtbl* lpVtbl;
};

// ICoreWebView2Controller (slot 4: put_IsVisible, slot 6: put_Bounds, slot 19: add_AcceleratorKeyPressed,
//                          slot 20: remove_AcceleratorKeyPressed, slot 21: get_ParentWindow,
//                          slot 24: Close, slot 25: get_CoreWebView2)
struct ICoreWebView2ControllerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Controller*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Controller*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Controller*);
    void* get_IsVisible;
    HRESULT(STDMETHODCALLTYPE* put_IsVisible)(ICoreWebView2Controller*, BOOL);
    void* get_Bounds;
    HRESULT(STDMETHODCALLTYPE* put_Bounds)(ICoreWebView2Controller*, RECT);
    void* _gap7_18[12];
    HRESULT(STDMETHODCALLTYPE* add_AcceleratorKeyPressed)(
        ICoreWebView2Controller*,
        ICoreWebView2AcceleratorKeyPressedEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_AcceleratorKeyPressed)(
        ICoreWebView2Controller*,
        EventRegistrationToken);
    HRESULT(STDMETHODCALLTYPE* get_ParentWindow)(ICoreWebView2Controller*, HWND*);
    void* put_ParentWindow;
    void* NotifyParentWindowPositionChanged;
    HRESULT(STDMETHODCALLTYPE* Close)(ICoreWebView2Controller*);
    HRESULT(STDMETHODCALLTYPE* get_CoreWebView2)(ICoreWebView2Controller*, ICoreWebView2**);
};
static_assert(offsetof(ICoreWebView2ControllerVtbl, put_IsVisible) == 4 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, put_Bounds) == 6 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, add_AcceleratorKeyPressed) == 19 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, remove_AcceleratorKeyPressed) == 20 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, get_ParentWindow) == 21 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, Close) == 24 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ControllerVtbl, get_CoreWebView2) == 25 * sizeof(void*));
struct ICoreWebView2Controller {
    const ICoreWebView2ControllerVtbl* lpVtbl;
};

// ICoreWebView2CompositionController (QI -> ICoreWebView2Controller)
struct ICoreWebView2CompositionControllerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2CompositionController*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2CompositionController*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2CompositionController*);
};
struct ICoreWebView2CompositionController {
    const ICoreWebView2CompositionControllerVtbl* lpVtbl;
};

// ICoreWebView2 (slot 5: Navigate, slot 7/8: NavigationStarting, slot 44/45: NewWindowRequested,
//                slot 59/60: WindowCloseRequested)
struct ICoreWebView2Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2*);
    void* get_Settings;
    void* get_Source;
    HRESULT(STDMETHODCALLTYPE* Navigate)(ICoreWebView2*, LPCWSTR);
    void* NavigateToString;
    HRESULT(STDMETHODCALLTYPE* add_NavigationStarting)(
        ICoreWebView2*,
        ICoreWebView2NavigationStartingEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_NavigationStarting)(
        ICoreWebView2*,
        EventRegistrationToken);
    void* _gap9_43[35];
    HRESULT(STDMETHODCALLTYPE* add_NewWindowRequested)(
        ICoreWebView2*,
        ICoreWebView2NewWindowRequestedEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_NewWindowRequested)(
        ICoreWebView2*,
        EventRegistrationToken);
    void* _gap46_58[13];
    HRESULT(STDMETHODCALLTYPE* add_WindowCloseRequested)(
        ICoreWebView2*,
        ICoreWebView2WindowCloseRequestedEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_WindowCloseRequested)(
        ICoreWebView2*,
        EventRegistrationToken);
};
static_assert(offsetof(ICoreWebView2Vtbl, Navigate) == 5 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, add_NavigationStarting) == 7 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, remove_NavigationStarting) == 8 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, add_NewWindowRequested) == 44 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, remove_NewWindowRequested) == 45 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, add_WindowCloseRequested) == 59 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Vtbl, remove_WindowCloseRequested) == 60 * sizeof(void*));
struct ICoreWebView2 {
    const ICoreWebView2Vtbl* lpVtbl;
};

// ICoreWebView2_11 (slot 100: add_ContextMenuRequested, slot 101: remove_ContextMenuRequested; _VtblGap1_96)
struct ICoreWebView2_11Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2_11*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2_11*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2_11*);
    void* _gap3_98[96];
    void* CallDevToolsProtocolMethodForSession;
    HRESULT(STDMETHODCALLTYPE* add_ContextMenuRequested)(
        ICoreWebView2_11*,
        ICoreWebView2ContextMenuRequestedEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_ContextMenuRequested)(
        ICoreWebView2_11*,
        EventRegistrationToken);
};
static_assert(offsetof(ICoreWebView2_11Vtbl, add_ContextMenuRequested) == 100 * sizeof(void*));
static_assert(offsetof(ICoreWebView2_11Vtbl, remove_ContextMenuRequested) == 101 * sizeof(void*));
struct ICoreWebView2_11 {
    const ICoreWebView2_11Vtbl* lpVtbl;
};

// ICoreWebView2_13 (slot 105: get_Profile; _VtblGap1_102)
struct ICoreWebView2_13Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2_13*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2_13*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2_13*);
    void* _gap3_104[102];
    HRESULT(STDMETHODCALLTYPE* get_Profile)(ICoreWebView2_13*, ICoreWebView2Profile**);
};
static_assert(offsetof(ICoreWebView2_13Vtbl, get_Profile) == 105 * sizeof(void*));
struct ICoreWebView2_13 {
    const ICoreWebView2_13Vtbl* lpVtbl;
};

// ICoreWebView2Profile (slot 3: get_ProfileName, slot 5: get_ProfilePath)
struct ICoreWebView2ProfileVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Profile*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Profile*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Profile*);
    HRESULT(STDMETHODCALLTYPE* get_ProfileName)(ICoreWebView2Profile*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* get_IsInPrivateModeEnabled)(ICoreWebView2Profile*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* get_ProfilePath)(ICoreWebView2Profile*, LPWSTR*);
};
static_assert(offsetof(ICoreWebView2ProfileVtbl, get_ProfilePath) == 5 * sizeof(void*));
struct ICoreWebView2Profile {
    const ICoreWebView2ProfileVtbl* lpVtbl;
};

// ICoreWebView2Profile7 (slot 22: AddBrowserExtension, slot 23: GetBrowserExtensions; _VtblGap1_19)
struct ICoreWebView2Profile7Vtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2Profile7*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2Profile7*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2Profile7*);
    void* _gap3_21[19];
    HRESULT(STDMETHODCALLTYPE* AddBrowserExtension)(
        ICoreWebView2Profile7*,
        LPCWSTR,
        ICoreWebView2ProfileAddBrowserExtensionCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* GetBrowserExtensions)(
        ICoreWebView2Profile7*,
        ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler*);
};
static_assert(offsetof(ICoreWebView2Profile7Vtbl, AddBrowserExtension) == 22 * sizeof(void*));
static_assert(offsetof(ICoreWebView2Profile7Vtbl, GetBrowserExtensions) == 23 * sizeof(void*));
struct ICoreWebView2Profile7 {
    const ICoreWebView2Profile7Vtbl* lpVtbl;
};

// ICoreWebView2BrowserExtension (slots 3..7)
struct ICoreWebView2BrowserExtensionVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2BrowserExtension*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2BrowserExtension*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2BrowserExtension*);
    HRESULT(STDMETHODCALLTYPE* get_Id)(ICoreWebView2BrowserExtension*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* get_Name)(ICoreWebView2BrowserExtension*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* Remove)(
        ICoreWebView2BrowserExtension*,
        ICoreWebView2BrowserExtensionRemoveCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* get_IsEnabled)(ICoreWebView2BrowserExtension*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* Enable)(
        ICoreWebView2BrowserExtension*,
        BOOL,
        ICoreWebView2BrowserExtensionEnableCompletedHandler*);
};
static_assert(offsetof(ICoreWebView2BrowserExtensionVtbl, get_Id) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2BrowserExtensionVtbl, Remove) == 5 * sizeof(void*));
static_assert(offsetof(ICoreWebView2BrowserExtensionVtbl, Enable) == 7 * sizeof(void*));
struct ICoreWebView2BrowserExtension {
    const ICoreWebView2BrowserExtensionVtbl* lpVtbl;
};

// ICoreWebView2BrowserExtensionList (slots 3..4)
struct ICoreWebView2BrowserExtensionListVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2BrowserExtensionList*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2BrowserExtensionList*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2BrowserExtensionList*);
    HRESULT(STDMETHODCALLTYPE* get_Count)(ICoreWebView2BrowserExtensionList*, UINT32*);
    HRESULT(STDMETHODCALLTYPE* GetValueAtIndex)(
        ICoreWebView2BrowserExtensionList*,
        UINT32,
        ICoreWebView2BrowserExtension**);
};
static_assert(offsetof(ICoreWebView2BrowserExtensionListVtbl, get_Count) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2BrowserExtensionListVtbl, GetValueAtIndex) == 4 * sizeof(void*));
struct ICoreWebView2BrowserExtensionList {
    const ICoreWebView2BrowserExtensionListVtbl* lpVtbl;
};

// Completion Handler Vtables (all inherit IUnknown directly; slot 3: Invoke)
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*,
        HRESULT,
        ICoreWebView2Environment*);
};
struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler {
    const ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*,
        HRESULT,
        ICoreWebView2Controller*);
};
struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler {
    const ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*,
        HRESULT,
        ICoreWebView2CompositionController*);
};
struct ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler {
    const ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2ProfileGetBrowserExtensionsCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler*,
        HRESULT,
        ICoreWebView2BrowserExtensionList*);
};
struct ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler {
    const ICoreWebView2ProfileGetBrowserExtensionsCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2ProfileAddBrowserExtensionCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ProfileAddBrowserExtensionCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ProfileAddBrowserExtensionCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ProfileAddBrowserExtensionCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2ProfileAddBrowserExtensionCompletedHandler*,
        HRESULT,
        ICoreWebView2BrowserExtension*);
};
struct ICoreWebView2ProfileAddBrowserExtensionCompletedHandler {
    const ICoreWebView2ProfileAddBrowserExtensionCompletedHandlerVtbl* lpVtbl;
};

struct ICoreWebView2BrowserExtensionRemoveCompletedHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2BrowserExtensionRemoveCompletedHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2BrowserExtensionRemoveCompletedHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2BrowserExtensionRemoveCompletedHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2BrowserExtensionRemoveCompletedHandler*,
        HRESULT);
};
struct ICoreWebView2BrowserExtensionRemoveCompletedHandler {
    const ICoreWebView2BrowserExtensionRemoveCompletedHandlerVtbl* lpVtbl;
};

// ICoreWebView2ContextMenuItem (slots 3..15)
struct ICoreWebView2ContextMenuItemVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ContextMenuItem*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ContextMenuItem*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ContextMenuItem*);
    HRESULT(STDMETHODCALLTYPE* get_Name)(ICoreWebView2ContextMenuItem*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* get_Label)(ICoreWebView2ContextMenuItem*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* get_CommandId)(ICoreWebView2ContextMenuItem*, INT32*);
    HRESULT(STDMETHODCALLTYPE* get_ShortcutKeyDescription)(ICoreWebView2ContextMenuItem*, LPWSTR*);
    HRESULT(STDMETHODCALLTYPE* get_Icon)(ICoreWebView2ContextMenuItem*, IStream**);
    HRESULT(STDMETHODCALLTYPE* get_Kind)(ICoreWebView2ContextMenuItem*, COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND*);
    HRESULT(STDMETHODCALLTYPE* put_IsEnabled)(ICoreWebView2ContextMenuItem*, BOOL);
    HRESULT(STDMETHODCALLTYPE* get_IsEnabled)(ICoreWebView2ContextMenuItem*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* put_IsChecked)(ICoreWebView2ContextMenuItem*, BOOL);
    HRESULT(STDMETHODCALLTYPE* get_IsChecked)(ICoreWebView2ContextMenuItem*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* get_Children)(ICoreWebView2ContextMenuItem*, ICoreWebView2ContextMenuItemCollection**);
    HRESULT(STDMETHODCALLTYPE* add_CustomItemSelected)(
        ICoreWebView2ContextMenuItem*,
        ICoreWebView2CustomItemSelectedEventHandler*,
        EventRegistrationToken*);
    HRESULT(STDMETHODCALLTYPE* remove_CustomItemSelected)(
        ICoreWebView2ContextMenuItem*,
        EventRegistrationToken);
};
static_assert(offsetof(ICoreWebView2ContextMenuItemVtbl, put_IsEnabled) == 9 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuItemVtbl, get_Children) == 13 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuItemVtbl, add_CustomItemSelected) == 14 * sizeof(void*));
struct ICoreWebView2ContextMenuItem {
    const ICoreWebView2ContextMenuItemVtbl* lpVtbl;
};

// ICoreWebView2ContextMenuItemCollection (slots 3..6)
struct ICoreWebView2ContextMenuItemCollectionVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ContextMenuItemCollection*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ContextMenuItemCollection*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ContextMenuItemCollection*);
    HRESULT(STDMETHODCALLTYPE* get_Count)(ICoreWebView2ContextMenuItemCollection*, UINT32*);
    HRESULT(STDMETHODCALLTYPE* GetValueAtIndex)(
        ICoreWebView2ContextMenuItemCollection*,
        UINT32,
        ICoreWebView2ContextMenuItem**);
    HRESULT(STDMETHODCALLTYPE* RemoveValueAtIndex)(ICoreWebView2ContextMenuItemCollection*, UINT32);
    HRESULT(STDMETHODCALLTYPE* InsertValueAtIndex)(
        ICoreWebView2ContextMenuItemCollection*,
        UINT32,
        ICoreWebView2ContextMenuItem*);
};
static_assert(offsetof(ICoreWebView2ContextMenuItemCollectionVtbl, get_Count) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuItemCollectionVtbl, GetValueAtIndex) == 4 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuItemCollectionVtbl, InsertValueAtIndex) == 6 * sizeof(void*));
struct ICoreWebView2ContextMenuItemCollection {
    const ICoreWebView2ContextMenuItemCollectionVtbl* lpVtbl;
};

// ICoreWebView2ContextMenuRequestedEventArgs (slot 3: get_MenuItems, slot 8: put_Handled, slot 9: get_Handled)
struct ICoreWebView2ContextMenuRequestedEventArgsVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ContextMenuRequestedEventArgs*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ContextMenuRequestedEventArgs*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ContextMenuRequestedEventArgs*);
    HRESULT(STDMETHODCALLTYPE* get_MenuItems)(
        ICoreWebView2ContextMenuRequestedEventArgs*,
        ICoreWebView2ContextMenuItemCollection**);
    void* get_ContextMenuTarget;
    void* get_Location;
    void* put_SelectedCommandId;
    void* get_SelectedCommandId;
    HRESULT(STDMETHODCALLTYPE* put_Handled)(ICoreWebView2ContextMenuRequestedEventArgs*, BOOL);
    HRESULT(STDMETHODCALLTYPE* get_Handled)(ICoreWebView2ContextMenuRequestedEventArgs*, BOOL*);
};
static_assert(offsetof(ICoreWebView2ContextMenuRequestedEventArgsVtbl, get_MenuItems) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuRequestedEventArgsVtbl, put_Handled) == 8 * sizeof(void*));
static_assert(offsetof(ICoreWebView2ContextMenuRequestedEventArgsVtbl, get_Handled) == 9 * sizeof(void*));
struct ICoreWebView2ContextMenuRequestedEventArgs {
    const ICoreWebView2ContextMenuRequestedEventArgsVtbl* lpVtbl;
};

// ICoreWebView2ContextMenuRequestedEventHandler (slot 3: Invoke)
struct ICoreWebView2ContextMenuRequestedEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2ContextMenuRequestedEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2ContextMenuRequestedEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2ContextMenuRequestedEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2ContextMenuRequestedEventHandler*,
        ICoreWebView2*,
        ICoreWebView2ContextMenuRequestedEventArgs*);
};
static_assert(offsetof(ICoreWebView2ContextMenuRequestedEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2ContextMenuRequestedEventHandler {
    const ICoreWebView2ContextMenuRequestedEventHandlerVtbl* lpVtbl;
};

// ICoreWebView2CustomItemSelectedEventHandler (slot 3: Invoke)
struct ICoreWebView2CustomItemSelectedEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2CustomItemSelectedEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2CustomItemSelectedEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2CustomItemSelectedEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2CustomItemSelectedEventHandler*,
        ICoreWebView2ContextMenuItem*,
        IUnknown*);
};
static_assert(offsetof(ICoreWebView2CustomItemSelectedEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2CustomItemSelectedEventHandler {
    const ICoreWebView2CustomItemSelectedEventHandlerVtbl* lpVtbl;
};

// ICoreWebView2AcceleratorKeyPressedEventArgs (slot 3: get_KeyEventKind, slot 4: get_VirtualKey, slot 8: put_Handled)
struct ICoreWebView2AcceleratorKeyPressedEventArgsVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2AcceleratorKeyPressedEventArgs*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2AcceleratorKeyPressedEventArgs*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2AcceleratorKeyPressedEventArgs*);
    HRESULT(STDMETHODCALLTYPE* get_KeyEventKind)(
        ICoreWebView2AcceleratorKeyPressedEventArgs*,
        COREWEBVIEW2_KEY_EVENT_KIND*);
    HRESULT(STDMETHODCALLTYPE* get_VirtualKey)(ICoreWebView2AcceleratorKeyPressedEventArgs*, UINT*);
    void* get_KeyEventLParam;
    void* get_PhysicalKeyStatus;
    HRESULT(STDMETHODCALLTYPE* get_Handled)(ICoreWebView2AcceleratorKeyPressedEventArgs*, BOOL*);
    HRESULT(STDMETHODCALLTYPE* put_Handled)(ICoreWebView2AcceleratorKeyPressedEventArgs*, BOOL);
};
static_assert(offsetof(ICoreWebView2AcceleratorKeyPressedEventArgsVtbl, get_KeyEventKind) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2AcceleratorKeyPressedEventArgsVtbl, get_VirtualKey) == 4 * sizeof(void*));
static_assert(offsetof(ICoreWebView2AcceleratorKeyPressedEventArgsVtbl, put_Handled) == 8 * sizeof(void*));
struct ICoreWebView2AcceleratorKeyPressedEventArgs {
    const ICoreWebView2AcceleratorKeyPressedEventArgsVtbl* lpVtbl;
};

// ICoreWebView2AcceleratorKeyPressedEventHandler (slot 3: Invoke)
struct ICoreWebView2AcceleratorKeyPressedEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2AcceleratorKeyPressedEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2AcceleratorKeyPressedEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2AcceleratorKeyPressedEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2AcceleratorKeyPressedEventHandler*,
        ICoreWebView2Controller*,
        ICoreWebView2AcceleratorKeyPressedEventArgs*);
};
static_assert(offsetof(ICoreWebView2AcceleratorKeyPressedEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2AcceleratorKeyPressedEventHandler {
    const ICoreWebView2AcceleratorKeyPressedEventHandlerVtbl* lpVtbl;
};

// ICoreWebView2NavigationStartingEventArgs (slot 3: get_Uri, slot 8: put_Cancel)
struct ICoreWebView2NavigationStartingEventArgsVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2NavigationStartingEventArgs*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2NavigationStartingEventArgs*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2NavigationStartingEventArgs*);
    HRESULT(STDMETHODCALLTYPE* get_Uri)(ICoreWebView2NavigationStartingEventArgs*, LPWSTR*);
    void* get_IsUserInitiated;
    HRESULT(STDMETHODCALLTYPE* get_IsRedirected)(ICoreWebView2NavigationStartingEventArgs*, BOOL*);
    void* get_RequestHeaders;
    void* get_Cancel;
    HRESULT(STDMETHODCALLTYPE* put_Cancel)(ICoreWebView2NavigationStartingEventArgs*, BOOL);
};
static_assert(offsetof(ICoreWebView2NavigationStartingEventArgsVtbl, get_Uri) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2NavigationStartingEventArgsVtbl, get_IsRedirected) == 5 * sizeof(void*));
static_assert(offsetof(ICoreWebView2NavigationStartingEventArgsVtbl, put_Cancel) == 8 * sizeof(void*));
struct ICoreWebView2NavigationStartingEventArgs {
    const ICoreWebView2NavigationStartingEventArgsVtbl* lpVtbl;
};

struct ICoreWebView2NavigationStartingEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2NavigationStartingEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2NavigationStartingEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2NavigationStartingEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2NavigationStartingEventHandler*,
        ICoreWebView2*,
        ICoreWebView2NavigationStartingEventArgs*);
};
static_assert(offsetof(ICoreWebView2NavigationStartingEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2NavigationStartingEventHandler {
    const ICoreWebView2NavigationStartingEventHandlerVtbl* lpVtbl;
};

// ICoreWebView2NewWindowRequestedEventArgs (slot 3: get_Uri, slot 6: put_Handled, slot 8: get_IsUserInitiated)
struct ICoreWebView2NewWindowRequestedEventArgsVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2NewWindowRequestedEventArgs*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2NewWindowRequestedEventArgs*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2NewWindowRequestedEventArgs*);
    HRESULT(STDMETHODCALLTYPE* get_Uri)(ICoreWebView2NewWindowRequestedEventArgs*, LPWSTR*);
    void* put_NewWindow;
    void* get_NewWindow;
    HRESULT(STDMETHODCALLTYPE* put_Handled)(ICoreWebView2NewWindowRequestedEventArgs*, BOOL);
    void* get_Handled;
    HRESULT(STDMETHODCALLTYPE* get_IsUserInitiated)(ICoreWebView2NewWindowRequestedEventArgs*, BOOL*);
};
static_assert(offsetof(ICoreWebView2NewWindowRequestedEventArgsVtbl, get_Uri) == 3 * sizeof(void*));
static_assert(offsetof(ICoreWebView2NewWindowRequestedEventArgsVtbl, put_Handled) == 6 * sizeof(void*));
static_assert(offsetof(ICoreWebView2NewWindowRequestedEventArgsVtbl, get_IsUserInitiated) == 8 * sizeof(void*));
struct ICoreWebView2NewWindowRequestedEventArgs {
    const ICoreWebView2NewWindowRequestedEventArgsVtbl* lpVtbl;
};

struct ICoreWebView2NewWindowRequestedEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2NewWindowRequestedEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2NewWindowRequestedEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2NewWindowRequestedEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2NewWindowRequestedEventHandler*,
        ICoreWebView2*,
        ICoreWebView2NewWindowRequestedEventArgs*);
};
static_assert(offsetof(ICoreWebView2NewWindowRequestedEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2NewWindowRequestedEventHandler {
    const ICoreWebView2NewWindowRequestedEventHandlerVtbl* lpVtbl;
};

struct ICoreWebView2WindowCloseRequestedEventHandlerVtbl {
    HRESULT(STDMETHODCALLTYPE* QueryInterface)(ICoreWebView2WindowCloseRequestedEventHandler*, REFIID, void**);
    ULONG(STDMETHODCALLTYPE* AddRef)(ICoreWebView2WindowCloseRequestedEventHandler*);
    ULONG(STDMETHODCALLTYPE* Release)(ICoreWebView2WindowCloseRequestedEventHandler*);
    HRESULT(STDMETHODCALLTYPE* Invoke)(
        ICoreWebView2WindowCloseRequestedEventHandler*,
        ICoreWebView2*,
        IUnknown*);
};
static_assert(offsetof(ICoreWebView2WindowCloseRequestedEventHandlerVtbl, Invoke) == 3 * sizeof(void*));
struct ICoreWebView2WindowCloseRequestedEventHandler {
    const ICoreWebView2WindowCloseRequestedEventHandlerVtbl* lpVtbl;
};

}  // namespace wv2

// ============================================================================
// Settings & Global State
// ============================================================================

struct ModSettings {
    std::wstring extensionsFolder;
    std::vector<std::wstring> extraExtensionPaths;
    std::unordered_set<std::wstring> excludedLower;
    bool allowLegacyMV2 = true;
    bool defaultEdgeMenu = false;
};

struct DiscoveredExtension {
    std::wstring unpackedPath;
    std::wstring normalizedPathKey;
    std::wstring manifestSig;
    std::wstring displayName;
    std::wstring pagePath;
};

struct PreparedExtensions {
    ModSettings settings;
    std::wstring stateFile;
    std::vector<DiscoveredExtension> activeExtensions;
};

struct LoadedExtensionEntry {
    std::wstring id;
    std::wstring name;
    std::wstring pagePath;
};

struct AccelRegistration {
    DWORD uiThreadId = 0;
    HWND hostHwnd = nullptr;
    wv2::ICoreWebView2Controller* controller = nullptr;
    wv2::EventRegistrationToken token{};
};

struct ContextMenuRegistration {
    DWORD uiThreadId = 0;
    wv2::ICoreWebView2_11* webView11 = nullptr;
    wv2::EventRegistrationToken proxyToken{};
    wv2::ICoreWebView2ContextMenuRequestedEventHandler* paprikaHandler = nullptr;
};

struct NavStartingRegistration {
    DWORD uiThreadId = 0;
    HWND hostHwnd = nullptr;
    wv2::ICoreWebView2* webView = nullptr;
    wv2::EventRegistrationToken token{};
};

struct NewWindowRegistration {
    DWORD uiThreadId = 0;
    wv2::ICoreWebView2* webView = nullptr;
    wv2::EventRegistrationToken proxyToken{};
    wv2::ICoreWebView2NewWindowRequestedEventHandler* paprikaHandler = nullptr;
};

struct CustomMenuItemRegistration {
    DWORD uiThreadId = 0;
    wv2::ICoreWebView2ContextMenuItem* item = nullptr;
    wv2::EventRegistrationToken token{};
};

struct PendingProfileSync {
    DWORD uiThreadId = 0;
    HWND hostHwnd = nullptr;
    wv2::ICoreWebView2* webView = nullptr;
};

static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_storageErrorShown{false};
static std::atomic<int> g_inPopupMenuLoop{0};
static std::atomic<int> g_liveComObjects{0};

struct ComObjectLifeCounter {
    ComObjectLifeCounter() { g_liveComObjects.fetch_add(1, std::memory_order_relaxed); }
    ~ComObjectLifeCounter() { g_liveComObjects.fetch_sub(1, std::memory_order_acq_rel); }
    ComObjectLifeCounter(const ComObjectLifeCounter&) = delete;
    ComObjectLifeCounter& operator=(const ComObjectLifeCounter&) = delete;
};
static std::atomic<int> g_onboardingPopupBudget{0};
static std::atomic<uint64_t> g_lastExtensionAddedTickMs{0};

static std::mutex g_settingsMutex;
static ModSettings g_settings;

static std::mutex g_hookMutex;
static bool g_loaderHooked = false;
static std::unordered_set<void*> g_hookedVtableTargets;

static std::mutex g_profileMutex;
static std::unordered_set<std::wstring> g_syncedProfiles;

static std::mutex g_prepareMutex;
static std::optional<PreparedExtensions> g_preparedExtensions;
static std::vector<PendingProfileSync> g_pendingSyncs;
[[clang::no_destroy]] static std::optional<std::thread> g_prepareThread;

static std::mutex g_runtimeMutex;
static DWORD g_envThreadId = 0;
static wv2::ICoreWebView2Environment* g_env = nullptr;
static wv2::ICoreWebView2Environment9* g_env9 = nullptr;
static std::vector<LoadedExtensionEntry> g_loadedExtensions;
static std::vector<AccelRegistration> g_accelRegistrations;
static std::vector<ContextMenuRegistration> g_menuRegistrations;
static std::vector<NavStartingRegistration> g_navStartingRegistrations;
static std::vector<NewWindowRegistration> g_newWindowRegistrations;
static std::vector<CustomMenuItemRegistration> g_customMenuItemRegistrations;
static std::unordered_set<HWND> g_popupWindows;
static std::unordered_map<DWORD, HWND> g_uiCleanupWindows;
static bool g_popupClassRegistered = false;
static bool g_cleanupClassRegistered = false;
static constexpr wchar_t kPopupWindowClass[] = L"PaprikaWebViewExtensions_PopupWindow";
static constexpr wchar_t kCleanupWindowClass[] = L"PaprikaWebViewExtensions_UiCleanup";

static std::mutex g_subclassMutex;
static std::unordered_set<HWND> g_subclassedHwnds;
static UINT g_uiCleanupMsg = 0;
static UINT g_showPopupMsg = 0;
static UINT g_syncReadyMsg = 0;

// ============================================================================
// String, Path & Mod Storage Utilities
// ============================================================================

static std::wstring Trim(std::wstring_view sv) {
    size_t start = 0;
    while (start < sv.size() && std::iswspace(sv[start])) {
        ++start;
    }
    size_t end = sv.size();
    while (end > start && std::iswspace(sv[end - 1])) {
        --end;
    }
    return std::wstring(sv.substr(start, end - start));
}

static std::wstring ToLower(std::wstring_view sv) {
    std::wstring out;
    out.reserve(sv.size());
    for (wchar_t ch : sv) {
        out.push_back(static_cast<wchar_t>(std::towlower(ch)));
    }
    return out;
}

static std::wstring Utf8ToWide(std::string_view utf8) {
    if (utf8.empty()) {
        return {};
    }
    int len = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    if (len <= 0) {
        return {};
    }
    std::wstring wide(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wide.data(), len);
    return wide;
}

static std::string WideToUtf8(std::wstring_view wide) {
    if (wide.empty()) {
        return {};
    }
    int len = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (len <= 0) {
        return {};
    }
    std::string utf8(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), utf8.data(), len, nullptr, nullptr);
    return utf8;
}

static std::wstring ExpandEnv(std::wstring_view input) {
    if (input.empty()) {
        return {};
    }
    std::wstring s(input);
    DWORD needed = ExpandEnvironmentStringsW(s.c_str(), nullptr, 0);
    if (needed == 0) {
        return s;
    }
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(s.c_str(), out.data(), needed);
    if (written == 0 || written > needed) {
        return s;
    }
    out.resize(written - 1);
    return out;
}

static std::wstring StripQuotes(std::wstring_view sv) {
    std::wstring s = Trim(sv);
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

static std::wstring NormalizePath(std::wstring_view path) {
    if (path.empty()) {
        return {};
    }
    std::wstring s(path);
    DWORD len = GetFullPathNameW(s.c_str(), 0, nullptr, nullptr);
    if (len > 0) {
        std::wstring full(len, L'\0');
        DWORD written = GetFullPathNameW(s.c_str(), len, full.data(), nullptr);
        if (written > 0 && written < len) {
            full.resize(written);
            s = std::move(full);
        }
    }
    for (wchar_t& ch : s) {
        if (ch == L'/') {
            ch = L'\\';
        }
    }
    while (s.size() > 3 && s.back() == L'\\') {
        s.pop_back();
    }
    return s;
}

static std::wstring NormalizePathKey(std::wstring_view path) {
    return ToLower(NormalizePath(path));
}

static std::wstring JoinPath(std::wstring_view a, std::wstring_view b) {
    if (a.empty()) {
        return std::wstring(b);
    }
    std::wstring out(a);
    while (!out.empty() && (out.back() == L'\\' || out.back() == L'/')) {
        out.pop_back();
    }
    out.push_back(L'\\');
    out.append(b);
    return out;
}

static std::wstring PathFileName(std::wstring_view path) {
    size_t pos = path.find_last_of(L"\\/");
    return std::wstring(pos == std::wstring_view::npos ? path : path.substr(pos + 1));
}

static std::wstring PathStem(std::wstring_view filename) {
    std::wstring name = PathFileName(filename);
    size_t dot = name.find_last_of(L'.');
    if (dot != std::wstring::npos && dot > 0) {
        return name.substr(0, dot);
    }
    return name;
}

static std::wstring PathExtensionLower(std::wstring_view path) {
    std::wstring name = PathFileName(path);
    size_t dot = name.find_last_of(L'.');
    if (dot == std::wstring::npos) {
        return {};
    }
    return ToLower(name.substr(dot));
}

static bool FileExists(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && !(attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static bool DirExists(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}

static bool EnsureDirectory(const std::wstring& path) {
    if (path.empty()) {
        return false;
    }
    if (DirExists(path)) {
        return true;
    }
    int res = SHCreateDirectoryExW(nullptr, path.c_str(), nullptr);
    return res == ERROR_SUCCESS || res == ERROR_ALREADY_EXISTS || res == ERROR_FILE_EXISTS;
}

static std::wstring GetModStorageRoot(size_t* outReturnedLen = nullptr, DWORD* outLastError = nullptr) {
    wchar_t buf[MAX_PATH * 2]{};
    SetLastError(ERROR_SUCCESS);
    size_t len = Wh_GetModStoragePath(buf, std::size(buf));
    DWORD err = GetLastError();
    if (outReturnedLen) {
        *outReturnedLen = len;
    }
    if (outLastError) {
        *outLastError = err;
    }
    if (len > 0 && len < std::size(buf)) {
        return NormalizePath(std::wstring_view(buf, len));
    }
    return {};
}

static void ReportModStorageFailure(const std::wstring& reason,
                                    const std::wstring& pathAttempted,
                                    size_t returnedLen,
                                    DWORD win32Err) {
    Wh_Log(L"Mod storage error: %s (path=%s, len=%zu, err=%lu)",
           reason.c_str(), pathAttempted.empty() ? L"<none>" : pathAttempted.c_str(), returnedLen, win32Err);
    if (g_unloading.load(std::memory_order_acquire) ||
        g_storageErrorShown.exchange(true, std::memory_order_acq_rel)) {
        return;
    }
    wchar_t details[1024]{};
    swprintf_s(
        details,
        L"Paprika 4 Browser Extensions could not initialize Windhawk's mod storage folder.\n\n"
        L"Reason: %s\n"
        L"Path: %s\n"
        L"Wh_GetModStoragePath returned: %zu (buffer: %zu)\n"
        L"Win32 GetLastError: %lu (0x%08lX)\n\n"
        L"Archive extraction (.zip / .crx) and persisted extension state tracking will be skipped for this session. "
        L"Unpacked extension folders can still load.\n\n"
        L"Verify that Windhawk is up to date and has write permissions to its mod storage directory.",
        reason.c_str(),
        pathAttempted.empty() ? L"<unavailable>" : pathAttempted.c_str(),
        returnedLen,
        static_cast<size_t>(MAX_PATH * 2),
        win32Err,
        win32Err);
    MessageBoxW(nullptr, details, L"Paprika 4 Browser Extensions — Mod Storage Error",
                MB_OK | MB_ICONERROR | MB_TASKMODAL);
}

// Removes a directory tree without following directory symlinks or junctions.
static void RemoveDirectoryRecursive(const std::wstring& dir) {
    DWORD rootAttrs = GetFileAttributesW(dir.c_str());
    if (rootAttrs == INVALID_FILE_ATTRIBUTES) {
        return;
    }
    if (rootAttrs & FILE_ATTRIBUTE_REPARSE_POINT) {
        if (rootAttrs & FILE_ATTRIBUTE_DIRECTORY) {
            RemoveDirectoryW(dir.c_str());
        } else {
            DeleteFileW(dir.c_str());
        }
        return;
    }
    if (!(rootAttrs & FILE_ATTRIBUTE_DIRECTORY)) {
        SetFileAttributesW(dir.c_str(), FILE_ATTRIBUTE_NORMAL);
        DeleteFileW(dir.c_str());
        return;
    }

    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPath(dir, L"*").c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
                continue;
            }
            std::wstring child = JoinPath(dir, fd.cFileName);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) {
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    RemoveDirectoryW(child.c_str());
                } else {
                    DeleteFileW(child.c_str());
                }
            } else if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                RemoveDirectoryRecursive(child);
            } else {
                SetFileAttributesW(child.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(child.c_str());
            }
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }
    SetFileAttributesW(dir.c_str(), FILE_ATTRIBUTE_NORMAL);
    RemoveDirectoryW(dir.c_str());
}

static std::vector<std::wstring> SplitList(std::wstring_view text, wchar_t delim) {
    std::vector<std::wstring> items;
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t next = text.find(delim, pos);
        std::wstring_view part = (next == std::wstring_view::npos) ? text.substr(pos) : text.substr(pos, next - pos);
        std::wstring cleaned = StripQuotes(part);
        if (!cleaned.empty()) {
            items.push_back(std::move(cleaned));
        }
        if (next == std::wstring_view::npos) {
            break;
        }
        pos = next + 1;
    }
    return items;
}

static std::wstring SanitizeCacheComponent(std::wstring_view name) {
    std::wstring out;
    out.reserve(name.size());
    for (wchar_t ch : name) {
        if (std::iswalnum(ch) || ch == L'-' || ch == L'_') {
            out.push_back(ch);
        } else {
            out.push_back(L'_');
        }
    }
    while (!out.empty() && out.front() == L'_') {
        out.erase(0, 1);
    }
    while (!out.empty() && (out.back() == L'_' || out.back() == L'.' || out.back() == L' ')) {
        out.pop_back();
    }
    if (out.size() > 64) {
        out.resize(64);
    }
    return out.empty() ? L"extension" : out;
}

static std::wstring GetFileSignature(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) {
        return {};
    }
    uint64_t size = (static_cast<uint64_t>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
    uint64_t mtime = (static_cast<uint64_t>(fad.ftLastWriteTime.dwHighDateTime) << 32) |
                     fad.ftLastWriteTime.dwLowDateTime;
    wchar_t buf[64];
    swprintf_s(buf, L"%llu_%llx", static_cast<unsigned long long>(size), static_cast<unsigned long long>(mtime));
    return buf;
}

static LPWSTR CoTaskDupString(std::wstring_view s) {
    size_t bytes = (s.size() + 1) * sizeof(wchar_t);
    auto* mem = static_cast<LPWSTR>(CoTaskMemAlloc(bytes));
    if (!mem) {
        return nullptr;
    }
    if (!s.empty()) {
        std::memcpy(mem, s.data(), s.size() * sizeof(wchar_t));
    }
    mem[s.size()] = L'\0';
    return mem;
}

static std::wstring TakeCoTaskString(LPWSTR p) {
    if (!p) {
        return {};
    }
    std::wstring s(p);
    CoTaskMemFree(p);
    return s;
}

static void LoadSettings() {
    ModSettings loaded;

    auto folderSetting = WindhawkUtils::StringSetting::make(L"ExtensionsFolder");
    std::wstring folder = StripQuotes(folderSetting.get());
    if (folder.empty()) {
        folder = L"%LocalAppData%\\Paprika Browser Extensions";
    }
    loaded.extensionsFolder = NormalizePath(ExpandEnv(folder));

    auto extraSetting = WindhawkUtils::StringSetting::make(L"ExtraExtensionPaths");
    for (const auto& entry : SplitList(extraSetting.get(), L';')) {
        std::wstring expanded = NormalizePath(ExpandEnv(entry));
        if (!expanded.empty()) {
            loaded.extraExtensionPaths.push_back(std::move(expanded));
        }
    }

    auto excludedSetting = WindhawkUtils::StringSetting::make(L"ExcludedExtensionIds");
    for (const auto& entry : SplitList(excludedSetting.get(), L',')) {
        loaded.excludedLower.insert(ToLower(entry));
    }

    loaded.allowLegacyMV2 = Wh_GetIntSetting(L"AllowLegacyMV2") != 0;

    auto menuSetting = WindhawkUtils::StringSetting::make(L"DefaultRightClickMenu");
    loaded.defaultEdgeMenu = (ToLower(StripQuotes(menuSetting.get())) == L"edge");

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(loaded);
}

static ModSettings SnapshotSettings() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ============================================================================
// Minimal JSON String Extractor (for manifest.json & _locales/*/messages.json)
// ============================================================================

static bool ReadFileUtf8(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart <= 0 || sz.QuadPart > 4 * 1024 * 1024) {
        CloseHandle(h);
        return false;
    }
    out.resize(static_cast<size_t>(sz.QuadPart));
    DWORD readBytes = 0;
    bool ok = ReadFile(h, out.data(), static_cast<DWORD>(out.size()), &readBytes, nullptr) != FALSE;
    CloseHandle(h);
    if (!ok) {
        out.clear();
        return false;
    }
    out.resize(readBytes);
    if (out.size() >= 3 && static_cast<unsigned char>(out[0]) == 0xEF &&
        static_cast<unsigned char>(out[1]) == 0xBB && static_cast<unsigned char>(out[2]) == 0xBF) {
        out.erase(0, 3);
    }
    return true;
}

static bool ParseJsonStringAt(std::string_view json, size_t& pos, std::string& out) {
    if (pos >= json.size() || json[pos] != '"') {
        return false;
    }
    ++pos;
    out.clear();
    while (pos < json.size()) {
        char c = json[pos++];
        if (c == '"') {
            return true;
        }
        if (c == '\\' && pos < json.size()) {
            char esc = json[pos++];
            switch (esc) {
                case '"':
                case '\\':
                case '/':
                    out.push_back(esc);
                    break;
                case 'b':
                    out.push_back('\b');
                    break;
                case 'f':
                    out.push_back('\f');
                    break;
                case 'n':
                    out.push_back('\n');
                    break;
                case 'r':
                    out.push_back('\r');
                    break;
                case 't':
                    out.push_back('\t');
                    break;
                case 'u': {
                    if (pos + 4 <= json.size()) {
                        unsigned int cp = 0;
                        bool hexOk = true;
                        for (int i = 0; i < 4; ++i) {
                            char h = json[pos + i];
                            cp <<= 4;
                            if (h >= '0' && h <= '9') cp |= static_cast<unsigned int>(h - '0');
                            else if (h >= 'a' && h <= 'f') cp |= static_cast<unsigned int>(h - 'a' + 10);
                            else if (h >= 'A' && h <= 'F') cp |= static_cast<unsigned int>(h - 'A' + 10);
                            else { hexOk = false; break; }
                        }
                        if (hexOk) {
                            pos += 4;
                            wchar_t wch = static_cast<wchar_t>(cp);
                            out.append(WideToUtf8(std::wstring_view(&wch, 1)));
                        }
                    }
                    break;
                }
                default:
                    out.push_back(esc);
                    break;
            }
        } else {
            out.push_back(c);
        }
    }
    return false;
}

static void SkipJsonWhitespace(std::string_view json, size_t& pos) {
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) {
        ++pos;
    }
}

static void SkipJsonValue(std::string_view json, size_t& pos);

static void SkipJsonObjectOrArray(std::string_view json, size_t& pos, char openCh, char closeCh) {
    if (pos >= json.size() || json[pos] != openCh) {
        return;
    }
    int depth = 0;
    while (pos < json.size()) {
        char c = json[pos];
        if (c == '"') {
            std::string dummy;
            ParseJsonStringAt(json, pos, dummy);
            continue;
        }
        if (c == openCh) {
            ++depth;
        } else if (c == closeCh) {
            --depth;
            ++pos;
            if (depth <= 0) {
                return;
            }
            continue;
        }
        ++pos;
    }
}

static void SkipJsonValue(std::string_view json, size_t& pos) {
    SkipJsonWhitespace(json, pos);
    if (pos >= json.size()) {
        return;
    }
    char c = json[pos];
    if (c == '"') {
        std::string dummy;
        ParseJsonStringAt(json, pos, dummy);
    } else if (c == '{') {
        SkipJsonObjectOrArray(json, pos, '{', '}');
    } else if (c == '[') {
        SkipJsonObjectOrArray(json, pos, '[', ']');
    } else {
        while (pos < json.size() && json[pos] != ',' && json[pos] != '}' && json[pos] != ']') {
            ++pos;
        }
    }
}

static std::optional<std::string> ExtractTopLevelJsonString(std::string_view json, std::string_view targetKey,
                                                            bool caseInsensitiveKey = false) {
    size_t pos = 0;
    SkipJsonWhitespace(json, pos);
    if (pos >= json.size() || json[pos] != '{') {
        return std::nullopt;
    }
    ++pos;
    while (pos < json.size()) {
        SkipJsonWhitespace(json, pos);
        if (pos >= json.size() || json[pos] == '}') {
            break;
        }
        if (json[pos] == ',') {
            ++pos;
            continue;
        }
        std::string key;
        if (!ParseJsonStringAt(json, pos, key)) {
            break;
        }
        SkipJsonWhitespace(json, pos);
        if (pos >= json.size() || json[pos] != ':') {
            break;
        }
        ++pos;
        SkipJsonWhitespace(json, pos);

        bool match = false;
        if (!caseInsensitiveKey) {
            match = (key == targetKey);
        } else if (key.size() == targetKey.size()) {
            match = true;
            for (size_t i = 0; i < key.size(); ++i) {
                if (std::tolower(static_cast<unsigned char>(key[i])) !=
                    std::tolower(static_cast<unsigned char>(targetKey[i]))) {
                    match = false;
                    break;
                }
            }
        }

        if (match && pos < json.size() && json[pos] == '"') {
            std::string val;
            if (ParseJsonStringAt(json, pos, val)) {
                return val;
            }
            return std::nullopt;
        }
        SkipJsonValue(json, pos);
    }
    return std::nullopt;
}

static std::optional<std::string> ExtractLocaleMessage(std::string_view messagesJson, std::string_view msgKey) {
    size_t pos = 0;
    SkipJsonWhitespace(messagesJson, pos);
    if (pos >= messagesJson.size() || messagesJson[pos] != '{') {
        return std::nullopt;
    }
    ++pos;
    while (pos < messagesJson.size()) {
        SkipJsonWhitespace(messagesJson, pos);
        if (pos >= messagesJson.size() || messagesJson[pos] == '}') {
            break;
        }
        if (messagesJson[pos] == ',') {
            ++pos;
            continue;
        }
        std::string key;
        if (!ParseJsonStringAt(messagesJson, pos, key)) {
            break;
        }
        SkipJsonWhitespace(messagesJson, pos);
        if (pos >= messagesJson.size() || messagesJson[pos] != ':') {
            break;
        }
        ++pos;
        SkipJsonWhitespace(messagesJson, pos);

        bool match = (key.size() == msgKey.size());
        if (match) {
            for (size_t i = 0; i < key.size(); ++i) {
                if (std::tolower(static_cast<unsigned char>(key[i])) !=
                    std::tolower(static_cast<unsigned char>(msgKey[i]))) {
                    match = false;
                    break;
                }
            }
        }

        if (match && pos < messagesJson.size() && messagesJson[pos] == '{') {
            size_t objStart = pos;
            SkipJsonObjectOrArray(messagesJson, pos, '{', '}');
            return ExtractTopLevelJsonString(messagesJson.substr(objStart, pos - objStart), "message", true);
        }
        SkipJsonValue(messagesJson, pos);
    }
    return std::nullopt;
}

static std::optional<std::string> ExtractNestedJsonString(std::string_view json,
                                                          std::string_view objectKey,
                                                          std::string_view innerKey) {
    size_t pos = 0;
    SkipJsonWhitespace(json, pos);
    if (pos >= json.size() || json[pos] != '{') {
        return std::nullopt;
    }
    ++pos;
    while (pos < json.size()) {
        SkipJsonWhitespace(json, pos);
        if (pos >= json.size() || json[pos] == '}') {
            break;
        }
        if (json[pos] == ',') {
            ++pos;
            continue;
        }
        std::string key;
        if (!ParseJsonStringAt(json, pos, key)) {
            break;
        }
        SkipJsonWhitespace(json, pos);
        if (pos >= json.size() || json[pos] != ':') {
            break;
        }
        ++pos;
        SkipJsonWhitespace(json, pos);

        if (key == objectKey && pos < json.size() && json[pos] == '{') {
            size_t objStart = pos;
            SkipJsonObjectOrArray(json, pos, '{', '}');
            return ExtractTopLevelJsonString(json.substr(objStart, pos - objStart), innerKey);
        }
        SkipJsonValue(json, pos);
    }
    return std::nullopt;
}

static std::wstring ReadManifestDisplayName(const std::wstring& unpackedDir, const std::wstring& fallbackName) {
    std::string manifestJson;
    if (!ReadFileUtf8(JoinPath(unpackedDir, L"manifest.json"), manifestJson)) {
        return fallbackName;
    }
    auto nameOpt = ExtractTopLevelJsonString(manifestJson, "name");
    if (!nameOpt || nameOpt->empty()) {
        return fallbackName;
    }
    std::string rawName = *nameOpt;
    if (rawName.size() > 8 && rawName.starts_with("__MSG_") && rawName.ends_with("__")) {
        std::string msgKey = rawName.substr(6, rawName.size() - 8);
        std::vector<std::wstring> locales;
        if (auto defLoc = ExtractTopLevelJsonString(manifestJson, "default_locale"); defLoc && !defLoc->empty()) {
            locales.push_back(Utf8ToWide(*defLoc));
        }
        locales.push_back(L"en");
        locales.push_back(L"en_US");
        for (const auto& loc : locales) {
            std::string locJson;
            if (ReadFileUtf8(JoinPath(JoinPath(JoinPath(unpackedDir, L"_locales"), loc), L"messages.json"), locJson)) {
                if (auto resolved = ExtractLocaleMessage(locJson, msgKey); resolved && !resolved->empty()) {
                    return Utf8ToWide(*resolved);
                }
            }
        }
    }
    std::wstring wide = Utf8ToWide(rawName);
    return wide.empty() ? fallbackName : wide;
}

static std::wstring NormalizeRelativeExtensionPage(std::string_view raw) {
    std::wstring page = Trim(Utf8ToWide(raw));
    for (wchar_t& ch : page) {
        if (ch == L'\\') {
            ch = L'/';
        }
    }
    while (page.starts_with(L"./")) {
        page.erase(0, 2);
    }
    while (!page.empty() && page.front() == L'/') {
        page.erase(0, 1);
    }
    return page;
}

static std::wstring ReadManifestPagePath(const std::wstring& unpackedDir) {
    std::string manifestJson;
    if (!ReadFileUtf8(JoinPath(unpackedDir, L"manifest.json"), manifestJson)) {
        return {};
    }
    if (auto p = ExtractNestedJsonString(manifestJson, "options_ui", "page"); p && !p->empty()) {
        return NormalizeRelativeExtensionPage(*p);
    }
    if (auto p = ExtractTopLevelJsonString(manifestJson, "options_page"); p && !p->empty()) {
        return NormalizeRelativeExtensionPage(*p);
    }
    if (auto p = ExtractNestedJsonString(manifestJson, "action", "default_popup"); p && !p->empty()) {
        return NormalizeRelativeExtensionPage(*p);
    }
    if (auto p = ExtractNestedJsonString(manifestJson, "browser_action", "default_popup"); p && !p->empty()) {
        return NormalizeRelativeExtensionPage(*p);
    }
    if (auto p = ExtractNestedJsonString(manifestJson, "page_action", "default_popup"); p && !p->empty()) {
        return NormalizeRelativeExtensionPage(*p);
    }
    return {};
}

// ============================================================================
// Archive Extraction (.zip & .crx -> Mod Storage Stable Cache via System32\tar.exe)
// ============================================================================

static std::wstring ResolveManifestDirectory(const std::wstring& rootDir) {
    if (FileExists(JoinPath(rootDir, L"manifest.json"))) {
        return rootDir;
    }
    std::vector<std::wstring> subDirs;
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPath(rootDir, L"*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return {};
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
            !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
            if (wcscmp(fd.cFileName, L"__MACOSX") == 0) {
                continue;
            }
            subDirs.push_back(JoinPath(rootDir, fd.cFileName));
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);

    if (subDirs.size() == 1 && FileExists(JoinPath(subDirs[0], L"manifest.json"))) {
        return subDirs[0];
    }
    for (const auto& sub : subDirs) {
        if (FileExists(JoinPath(sub, L"manifest.json"))) {
            return sub;
        }
    }
    return {};
}

static bool ExtractZipArchiveWithSystemTar(const std::wstring& zipPath, const std::wstring& destDir) {
    wchar_t sysDir[MAX_PATH]{};
    DWORD sysLen = GetSystemDirectoryW(sysDir, MAX_PATH);
    if (sysLen == 0 || sysLen >= MAX_PATH) {
        Wh_Log(L"GetSystemDirectoryW failed; cannot locate System32\\tar.exe");
        return false;
    }
    std::wstring tarExe = JoinPath(std::wstring_view(sysDir, sysLen), L"tar.exe");
    if (!FileExists(tarExe)) {
        Wh_Log(L"System tar.exe not found at %s", tarExe.c_str());
        return false;
    }
    if (!EnsureDirectory(destDir)) {
        return false;
    }

    std::wstring cmdLine = L"\"" + tarExe + L"\" -xf \"" + zipPath + L"\" -C \"" + destDir + L"\"";

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;

    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(tarExe.c_str(), cmdLine.data(), nullptr, nullptr, FALSE,
                        CREATE_NO_WINDOW | NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi)) {
        Wh_Log(L"CreateProcessW failed for %s (err=%lu)", tarExe.c_str(), GetLastError());
        return false;
    }

    constexpr DWORD kTotalTimeoutMs = 60000;
    constexpr DWORD kPollSliceMs = 200;
    DWORD elapsed = 0;
    DWORD waitRes = WAIT_TIMEOUT;
    while (elapsed < kTotalTimeoutMs) {
        waitRes = WaitForSingleObject(pi.hProcess, kPollSliceMs);
        if (waitRes != WAIT_TIMEOUT) {
            break;
        }
        if (g_unloading.load(std::memory_order_acquire)) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 1000);
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            return false;
        }
        elapsed += kPollSliceMs;
    }

    DWORD exitCode = 1;
    if (waitRes == WAIT_OBJECT_0) {
        GetExitCodeProcess(pi.hProcess, &exitCode);
    } else {
        TerminateProcess(pi.hProcess, 1);
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return waitRes == WAIT_OBJECT_0 && exitCode == 0 && !ResolveManifestDirectory(destDir).empty();
}

static uint32_t ReadLE32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

static bool StripCrxToTempZip(const std::wstring& crxPath, const std::wstring& outZipPath) {
    HANDLE hIn = CreateFileW(crxPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                             OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hIn == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hIn, &fileSize) || fileSize.QuadPart < 16 || fileSize.QuadPart > 256LL * 1024 * 1024) {
        CloseHandle(hIn);
        return false;
    }

    std::vector<uint8_t> data(static_cast<size_t>(fileSize.QuadPart));
    size_t totalRead = 0;
    while (totalRead < data.size()) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(data.size() - totalRead, 4 * 1024 * 1024));
        DWORD got = 0;
        if (!ReadFile(hIn, data.data() + totalRead, chunk, &got, nullptr) || got == 0) {
            CloseHandle(hIn);
            return false;
        }
        totalRead += got;
    }
    CloseHandle(hIn);

    auto hasZipMagic = [&](size_t off) -> bool {
        return off + 4 <= data.size() && data[off] == 0x50 && data[off + 1] == 0x4B &&
               data[off + 2] == 0x03 && data[off + 3] == 0x04;
    };

    size_t zipOffset = 0;
    bool found = false;

    if (data.size() >= 16 && data[0] == 'C' && data[1] == 'r' && data[2] == '2' && data[3] == '4') {
        uint32_t version = ReadLE32(data.data() + 4);
        if (version == 2) {
            uint64_t pubKeyLen = ReadLE32(data.data() + 8);
            uint64_t sigLen = ReadLE32(data.data() + 12);
            uint64_t candidate = 16ULL + pubKeyLen + sigLen;
            if (candidate < data.size() && hasZipMagic(static_cast<size_t>(candidate))) {
                zipOffset = static_cast<size_t>(candidate);
                found = true;
            }
        } else if (version == 3) {
            uint64_t headerSize = ReadLE32(data.data() + 8);
            uint64_t candidate = 12ULL + headerSize;
            if (candidate < data.size() && hasZipMagic(static_cast<size_t>(candidate))) {
                zipOffset = static_cast<size_t>(candidate);
                found = true;
            }
        }
    }

    if (!found) {
        constexpr uint8_t kZipSig[4] = {0x50, 0x4B, 0x03, 0x04};
        auto it = std::search(data.begin(), data.end(), std::begin(kZipSig), std::end(kZipSig));
        if (it != data.end()) {
            zipOffset = static_cast<size_t>(it - data.begin());
            found = true;
        }
    }

    if (!found || zipOffset >= data.size()) {
        Wh_Log(L"Could not locate ZIP payload inside CRX: %s", crxPath.c_str());
        return false;
    }

    HANDLE hOut = CreateFileW(outZipPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hOut == INVALID_HANDLE_VALUE) {
        return false;
    }

    size_t remaining = data.size() - zipOffset;
    size_t writtenTotal = 0;
    bool ok = true;
    while (writtenTotal < remaining) {
        DWORD chunk = static_cast<DWORD>(std::min<size_t>(remaining - writtenTotal, 4 * 1024 * 1024));
        DWORD written = 0;
        if (!WriteFile(hOut, data.data() + zipOffset + writtenTotal, chunk, &written, nullptr) || written == 0) {
            ok = false;
            break;
        }
        writtenTotal += written;
    }
    CloseHandle(hOut);
    if (!ok) {
        DeleteFileW(outZipPath.c_str());
    }
    return ok;
}

// ============================================================================
// Extension Discovery, Stable Cache Map & Persisted State Map
// ============================================================================

struct InstalledRecord {
    std::wstring id;
    std::wstring normalizedPathKey;
    std::wstring manifestSig;
};

struct ArchiveCacheEntry {
    std::wstring archiveSig;
    std::wstring stableFolder;
};

static bool IsExcluded(const ModSettings& settings,
                       std::wstring_view candidate1,
                       std::wstring_view candidate2 = {},
                       std::wstring_view candidate3 = {},
                       std::wstring_view candidate4 = {}) {
    if (settings.excludedLower.empty()) {
        return false;
    }
    auto check = [&](std::wstring_view s) {
        return !s.empty() && settings.excludedLower.contains(ToLower(s));
    };
    return check(candidate1) || check(candidate2) || check(candidate3) || check(candidate4);
}

static std::unordered_map<std::wstring, ArchiveCacheEntry> LoadArchiveCacheMap(const std::wstring& mapFile) {
    std::unordered_map<std::wstring, ArchiveCacheEntry> map;
    std::string content;
    if (!ReadFileUtf8(mapFile, content)) {
        return map;
    }
    std::istringstream iss(content);
    std::string line;
    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        size_t t1 = line.find('\t');
        if (t1 == std::string::npos) continue;
        size_t t2 = line.find('\t', t1 + 1);
        if (t2 == std::string::npos) continue;
        std::wstring pathKey = Utf8ToWide(std::string_view(line).substr(0, t1));
        ArchiveCacheEntry entry;
        entry.archiveSig = Utf8ToWide(std::string_view(line).substr(t1 + 1, t2 - t1 - 1));
        entry.stableFolder = Utf8ToWide(std::string_view(line).substr(t2 + 1));
        if (!pathKey.empty() && !entry.stableFolder.empty()) {
            map[pathKey] = std::move(entry);
        }
    }
    return map;
}

static void SaveArchiveCacheMap(const std::wstring& mapFile,
                                const std::unordered_map<std::wstring, ArchiveCacheEntry>& map) {
    std::string out;
    for (const auto& [pathKey, entry] : map) {
        out.append(WideToUtf8(pathKey));
        out.push_back('\t');
        out.append(WideToUtf8(entry.archiveSig));
        out.push_back('\t');
        out.append(WideToUtf8(entry.stableFolder));
        out.push_back('\n');
    }
    HANDLE h = CreateFileW(mapFile.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return;
    }
    if (!out.empty()) {
        DWORD written = 0;
        WriteFile(h, out.data(), static_cast<DWORD>(out.size()), &written, nullptr);
    }
    CloseHandle(h);
}

static std::unordered_map<std::wstring, InstalledRecord> LoadInstalledState(const std::wstring& stateFile) {
    std::unordered_map<std::wstring, InstalledRecord> map;
    std::string content;
    if (!ReadFileUtf8(stateFile, content)) {
        return map;
    }
    std::istringstream iss(content);
    std::string line;
    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        size_t t1 = line.find('\t');
        if (t1 == std::string::npos) continue;
        size_t t2 = line.find('\t', t1 + 1);
        if (t2 == std::string::npos) continue;
        InstalledRecord rec;
        rec.id = Utf8ToWide(std::string_view(line).substr(0, t1));
        rec.normalizedPathKey = Utf8ToWide(std::string_view(line).substr(t1 + 1, t2 - t1 - 1));
        rec.manifestSig = Utf8ToWide(std::string_view(line).substr(t2 + 1));
        if (!rec.id.empty() && !rec.normalizedPathKey.empty()) {
            map[ToLower(rec.id)] = std::move(rec);
        }
    }
    return map;
}

static void SaveInstalledState(const std::wstring& stateFile,
                               const std::unordered_map<std::wstring, InstalledRecord>& records) {
    if (stateFile.empty()) {
        return;
    }
    std::string out;
    for (const auto& [_, rec] : records) {
        out.append(WideToUtf8(rec.id));
        out.push_back('\t');
        out.append(WideToUtf8(rec.normalizedPathKey));
        out.push_back('\t');
        out.append(WideToUtf8(rec.manifestSig));
        out.push_back('\n');
    }
    HANDLE h = CreateFileW(stateFile.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        return;
    }
    if (!out.empty()) {
        DWORD written = 0;
        WriteFile(h, out.data(), static_cast<DWORD>(out.size()), &written, nullptr);
    }
    CloseHandle(h);
}

static std::wstring PrepareArchiveExtension(
    const std::wstring& archivePath,
    bool isCrx,
    const std::wstring& cacheRoot,
    const std::unordered_map<std::wstring, ArchiveCacheEntry>& prevArchiveMap,
    std::unordered_map<std::wstring, ArchiveCacheEntry>& nextArchiveMap,
    std::unordered_set<std::wstring>& activeCacheFolderNamesLower) {
    std::wstring archiveKey = NormalizePathKey(archivePath);
    std::wstring sig = GetFileSignature(archivePath);
    if (sig.empty()) {
        return {};
    }

    // Fast path: unchanged archive whose stable folder already exists.
    if (auto it = prevArchiveMap.find(archiveKey); it != prevArchiveMap.end() && it->second.archiveSig == sig) {
        std::wstring stableLower = ToLower(it->second.stableFolder);
        std::wstring cachedDir = JoinPath(cacheRoot, it->second.stableFolder);
        if (!activeCacheFolderNamesLower.contains(stableLower) &&
            FileExists(JoinPath(cachedDir, L"manifest.json"))) {
            activeCacheFolderNamesLower.insert(stableLower);
            nextArchiveMap[archiveKey] = it->second;
            return cachedDir;
        }
    }

    // Extract into a temporary staging folder first so we can derive a stable folder name from manifest.json.
    std::wstring stageDir = JoinPath(cacheRoot, L"_stage_" + SanitizeCacheComponent(PathStem(archivePath)) + L"_" + sig);
    RemoveDirectoryRecursive(stageDir);

    std::wstring zipToExtract = archivePath;
    std::wstring tempZip;
    if (isCrx) {
        tempZip = stageDir + L".tmp.zip";
        if (!StripCrxToTempZip(archivePath, tempZip)) {
            return {};
        }
        zipToExtract = tempZip;
    }

    Wh_Log(L"Extracting %s via System32\\tar.exe", archivePath.c_str());
    bool extracted = ExtractZipArchiveWithSystemTar(zipToExtract, stageDir);
    if (!tempZip.empty()) {
        DeleteFileW(tempZip.c_str());
    }
    if (!extracted) {
        Wh_Log(L"Failed to extract archive: %s", archivePath.c_str());
        RemoveDirectoryRecursive(stageDir);
        return {};
    }

    std::wstring resolvedInStage = ResolveManifestDirectory(stageDir);
    if (resolvedInStage.empty()) {
        RemoveDirectoryRecursive(stageDir);
        return {};
    }

    // Derive a stable folder name from manifest display name so archive version bumps keep the same path & ID.
    std::wstring manifestName = ReadManifestDisplayName(resolvedInStage, PathStem(archivePath));
    std::wstring baseStable = SanitizeCacheComponent(manifestName);
    std::wstring stableFolder = baseStable;
    for (int suffix = 2; activeCacheFolderNamesLower.contains(ToLower(stableFolder)); ++suffix) {
        stableFolder = baseStable + L"_" + std::to_wstring(suffix);
    }

    std::wstring finalDir = JoinPath(cacheRoot, stableFolder);
    RemoveDirectoryRecursive(finalDir);

    if (!MoveFileExW(resolvedInStage.c_str(), finalDir.c_str(), 0)) {
        Wh_Log(L"Failed to move extracted extension into stable cache %s (err=%lu)", finalDir.c_str(), GetLastError());
        RemoveDirectoryRecursive(stageDir);
        return {};
    }
    if (NormalizePathKey(resolvedInStage) != NormalizePathKey(stageDir)) {
        RemoveDirectoryRecursive(stageDir);
    }

    activeCacheFolderNamesLower.insert(ToLower(stableFolder));
    nextArchiveMap[archiveKey] = ArchiveCacheEntry{sig, stableFolder};
    Wh_Log(L"Cached [%s] at stable path %s", manifestName.c_str(), finalDir.c_str());
    return finalDir;
}

static void PruneOrphanedCacheDirs(const std::wstring& cacheRoot,
                                   const std::unordered_set<std::wstring>& activeCacheFolderNamesLower) {
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPath(cacheRoot, L"*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
            continue;
        }
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;
        }
        std::wstring nameLower = ToLower(fd.cFileName);
        if (!activeCacheFolderNamesLower.contains(nameLower)) {
            std::wstring orphan = JoinPath(cacheRoot, fd.cFileName);
            Wh_Log(L"Removing orphaned cache directory: %s", orphan.c_str());
            RemoveDirectoryRecursive(orphan);
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
}

static PreparedExtensions DiscoverAndPrepareExtensions(const ModSettings& settings) {
    PreparedExtensions prepared;
    prepared.settings = settings;

    size_t storageReturnedLen = 0;
    DWORD storageWin32Err = 0;
    std::wstring storageRoot = GetModStorageRoot(&storageReturnedLen, &storageWin32Err);
    std::wstring cacheRoot;
    std::wstring archiveMapFile;
    bool hasModStorage = false;

    if (storageRoot.empty()) {
        ReportModStorageFailure(
            L"Wh_GetModStoragePath returned an empty or invalid path.",
            L"", storageReturnedLen, storageWin32Err);
    } else if (!EnsureDirectory(storageRoot)) {
        ReportModStorageFailure(
            L"Failed to create Windhawk mod storage root directory.",
            storageRoot, storageReturnedLen, GetLastError());
    } else {
        cacheRoot = JoinPath(storageRoot, L"cache");
        if (!EnsureDirectory(cacheRoot)) {
            ReportModStorageFailure(
                L"Failed to create cache directory inside Windhawk mod storage.",
                cacheRoot, storageReturnedLen, GetLastError());
            cacheRoot.clear();
        } else {
            prepared.stateFile = JoinPath(storageRoot, L"installed.tsv");
            archiveMapFile = JoinPath(storageRoot, L"archive_cache.tsv");
            hasModStorage = true;
        }
    }

    if (!EnsureDirectory(settings.extensionsFolder)) {
        Wh_Log(L"Warning: could not ensure ExtensionsFolder: %s", settings.extensionsFolder.c_str());
    }

    auto prevArchiveMap = hasModStorage ? LoadArchiveCacheMap(archiveMapFile)
                                        : std::unordered_map<std::wstring, ArchiveCacheEntry>{};
    std::unordered_map<std::wstring, ArchiveCacheEntry> nextArchiveMap;
    std::unordered_set<std::wstring> seenPaths;
    std::unordered_set<std::wstring> activeCacheNamesLower;

    auto processCandidate = [&](const std::wstring& candidatePath) {
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }
        std::wstring norm = NormalizePath(candidatePath);
        if (norm.empty()) {
            return;
        }
        std::wstring sourceName = PathFileName(norm);
        std::wstring sourceStem = PathStem(sourceName);
        if (IsExcluded(settings, sourceName, sourceStem)) {
            Wh_Log(L"Skipping excluded entry: %s", norm.c_str());
            return;
        }

        DWORD attrs = GetFileAttributesW(norm.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) {
            Wh_Log(L"Extension path not found: %s", norm.c_str());
            return;
        }

        std::wstring unpackedDir;
        if (attrs & FILE_ATTRIBUTE_DIRECTORY) {
            unpackedDir = ResolveManifestDirectory(norm);
            if (unpackedDir.empty()) {
                Wh_Log(L"Skipping folder without manifest.json: %s", norm.c_str());
                return;
            }
        } else {
            std::wstring ext = PathExtensionLower(norm);
            if (ext == L".zip" || ext == L".crx") {
                if (!hasModStorage) {
                    Wh_Log(L"Skipping archive %s because Windhawk mod storage is unavailable", norm.c_str());
                    return;
                }
                unpackedDir = PrepareArchiveExtension(
                    norm, ext == L".crx", cacheRoot, prevArchiveMap, nextArchiveMap, activeCacheNamesLower);
            } else {
                return;
            }
            if (unpackedDir.empty()) {
                return;
            }
        }

        unpackedDir = NormalizePath(unpackedDir);
        std::wstring pathKey = ToLower(unpackedDir);
        if (!seenPaths.insert(pathKey).second) {
            return;
        }

        std::wstring displayName = ReadManifestDisplayName(unpackedDir, sourceStem);
        if (IsExcluded(settings, displayName, PathFileName(unpackedDir))) {
            Wh_Log(L"Skipping excluded extension [%s]: %s", displayName.c_str(), unpackedDir.c_str());
            return;
        }

        DiscoveredExtension extInfo;
        extInfo.unpackedPath = std::move(unpackedDir);
        extInfo.normalizedPathKey = std::move(pathKey);
        extInfo.manifestSig = GetFileSignature(JoinPath(extInfo.unpackedPath, L"manifest.json"));
        extInfo.displayName = std::move(displayName);
        extInfo.pagePath = ReadManifestPagePath(extInfo.unpackedPath);
        prepared.activeExtensions.push_back(std::move(extInfo));
    };

    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(JoinPath(settings.extensionsFolder, L"*").c_str(), &fd);
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (g_unloading.load(std::memory_order_acquire)) {
                break;
            }
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) {
                continue;
            }
            if (fd.cFileName[0] == L'.') {
                continue;
            }
            processCandidate(JoinPath(settings.extensionsFolder, fd.cFileName));
        } while (FindNextFileW(hFind, &fd));
        FindClose(hFind);
    }

    for (const auto& extra : settings.extraExtensionPaths) {
        if (g_unloading.load(std::memory_order_acquire)) {
            break;
        }
        processCandidate(extra);
    }

    if (hasModStorage && !g_unloading.load(std::memory_order_acquire)) {
        SaveArchiveCacheMap(archiveMapFile, nextArchiveMap);
        if (DirExists(cacheRoot)) {
            PruneOrphanedCacheDirs(cacheRoot, activeCacheNamesLower);
        }
    }

    return prepared;
}

// ============================================================================
// AdditionalBrowserArguments Merging (AllowLegacyMV2)
// ============================================================================

static std::wstring MergeDisableLegacyMV2Flag(std::wstring_view existingArgs) {
    constexpr std::wstring_view kFeature = L"ExtensionManifestV2Disabled";
    constexpr std::wstring_view kFlag = L"--disable-features=";

    if (existingArgs.find(kFeature) != std::wstring_view::npos) {
        return std::wstring(existingArgs);
    }

    std::wstring result(existingArgs);
    size_t pos = result.find(kFlag);
    if (pos != std::wstring::npos) {
        size_t valStart = pos + kFlag.size();
        if (valStart < result.size() && result[valStart] == L'"') {
            size_t closeQuote = result.find(L'"', valStart + 1);
            if (closeQuote != std::wstring::npos) {
                std::wstring insert = (closeQuote > valStart + 1) ? (L"," + std::wstring(kFeature)) : std::wstring(kFeature);
                result.insert(closeQuote, insert);
                return result;
            }
        }
        size_t valEnd = valStart;
        while (valEnd < result.size() && !std::iswspace(result[valEnd])) {
            ++valEnd;
        }
        std::wstring insert = (valEnd > valStart) ? (L"," + std::wstring(kFeature)) : std::wstring(kFeature);
        result.insert(valEnd, insert);
        return result;
    }

    if (!result.empty() && !std::iswspace(result.back())) {
        result.push_back(L' ');
    }
    result.append(kFlag);
    result.append(kFeature);
    return result;
}

// ============================================================================
// Inline COM Implementations: EnvironmentOptions & Options6
// ============================================================================

struct MinimalEnvironmentOptions {
    wv2::ICoreWebView2EnvironmentOptions optsIface;
    wv2::ICoreWebView2EnvironmentOptions6 opts6Iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;

    std::wstring additionalBrowserArguments;
    std::wstring language;
    std::wstring targetCompatibleBrowserVersion;
    BOOL allowSingleSignOn = FALSE;
    BOOL areBrowserExtensionsEnabled = TRUE;

    static MinimalEnvironmentOptions* FromOpts(wv2::ICoreWebView2EnvironmentOptions* p) {
        return reinterpret_cast<MinimalEnvironmentOptions*>(
            reinterpret_cast<char*>(p) - offsetof(MinimalEnvironmentOptions, optsIface));
    }

    static MinimalEnvironmentOptions* FromOpts6(wv2::ICoreWebView2EnvironmentOptions6* p) {
        return reinterpret_cast<MinimalEnvironmentOptions*>(
            reinterpret_cast<char*>(p) - offsetof(MinimalEnvironmentOptions, opts6Iface));
    }

    HRESULT QueryInterfaceImpl(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) || IsEqualIID(riid, wv2::IID_ICoreWebView2EnvironmentOptions)) {
            *ppv = &optsIface;
            AddRefImpl();
            return S_OK;
        }
        if (IsEqualIID(riid, wv2::IID_ICoreWebView2EnvironmentOptions6)) {
            *ppv = &opts6Iface;
            AddRefImpl();
            return S_OK;
        }
        return E_NOINTERFACE;
    }

    ULONG AddRefImpl() {
        return refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }

    ULONG ReleaseImpl() {
        ULONG r = refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete this;
        }
        return r;
    }

    static HRESULT STDMETHODCALLTYPE Opts_QI(wv2::ICoreWebView2EnvironmentOptions* self, REFIID riid, void** ppv) {
        return FromOpts(self)->QueryInterfaceImpl(riid, ppv);
    }
    static ULONG STDMETHODCALLTYPE Opts_AddRef(wv2::ICoreWebView2EnvironmentOptions* self) {
        return FromOpts(self)->AddRefImpl();
    }
    static ULONG STDMETHODCALLTYPE Opts_Release(wv2::ICoreWebView2EnvironmentOptions* self) {
        return FromOpts(self)->ReleaseImpl();
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_Args(wv2::ICoreWebView2EnvironmentOptions* self, LPWSTR* value) {
        if (!value) return E_POINTER;
        auto* o = FromOpts(self);
        *value = o->additionalBrowserArguments.empty() ? nullptr : CoTaskDupString(o->additionalBrowserArguments);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_Args(wv2::ICoreWebView2EnvironmentOptions* self, LPCWSTR value) {
        FromOpts(self)->additionalBrowserArguments = value ? value : L"";
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_Lang(wv2::ICoreWebView2EnvironmentOptions* self, LPWSTR* value) {
        if (!value) return E_POINTER;
        auto* o = FromOpts(self);
        *value = o->language.empty() ? nullptr : CoTaskDupString(o->language);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_Lang(wv2::ICoreWebView2EnvironmentOptions* self, LPCWSTR value) {
        FromOpts(self)->language = value ? value : L"";
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_TargetVer(wv2::ICoreWebView2EnvironmentOptions* self, LPWSTR* value) {
        if (!value) return E_POINTER;
        auto* o = FromOpts(self);
        *value = o->targetCompatibleBrowserVersion.empty() ? nullptr : CoTaskDupString(o->targetCompatibleBrowserVersion);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_TargetVer(wv2::ICoreWebView2EnvironmentOptions* self, LPCWSTR value) {
        FromOpts(self)->targetCompatibleBrowserVersion = value ? value : L"";
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_SSO(wv2::ICoreWebView2EnvironmentOptions* self, BOOL* value) {
        if (!value) return E_POINTER;
        *value = FromOpts(self)->allowSingleSignOn;
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_SSO(wv2::ICoreWebView2EnvironmentOptions* self, BOOL value) {
        FromOpts(self)->allowSingleSignOn = value;
        return S_OK;
    }

    static HRESULT STDMETHODCALLTYPE Opts6_QI(wv2::ICoreWebView2EnvironmentOptions6* self, REFIID riid, void** ppv) {
        return FromOpts6(self)->QueryInterfaceImpl(riid, ppv);
    }
    static ULONG STDMETHODCALLTYPE Opts6_AddRef(wv2::ICoreWebView2EnvironmentOptions6* self) {
        return FromOpts6(self)->AddRefImpl();
    }
    static ULONG STDMETHODCALLTYPE Opts6_Release(wv2::ICoreWebView2EnvironmentOptions6* self) {
        return FromOpts6(self)->ReleaseImpl();
    }
    static HRESULT STDMETHODCALLTYPE Opts6_get_Ext(wv2::ICoreWebView2EnvironmentOptions6* self, BOOL* value) {
        if (!value) return E_POINTER;
        *value = FromOpts6(self)->areBrowserExtensionsEnabled;
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts6_put_Ext(wv2::ICoreWebView2EnvironmentOptions6* self, BOOL value) {
        FromOpts6(self)->areBrowserExtensionsEnabled = value;
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2EnvironmentOptionsVtbl kOptsVtbl = {
        Opts_QI, Opts_AddRef, Opts_Release, Opts_get_Args, Opts_put_Args,
        Opts_get_Lang, Opts_put_Lang, Opts_get_TargetVer, Opts_put_TargetVer,
        Opts_get_SSO, Opts_put_SSO};

    static constexpr wv2::ICoreWebView2EnvironmentOptions6Vtbl kOpts6Vtbl = {
        Opts6_QI, Opts6_AddRef, Opts6_Release, Opts6_get_Ext, Opts6_put_Ext};

    explicit MinimalEnvironmentOptions(std::wstring args)
        : optsIface{&kOptsVtbl},
          opts6Iface{&kOpts6Vtbl},
          additionalBrowserArguments(std::move(args)) {}
};

// Non-mutating wrapper around Paprika's options object: provides Options6 (AreBrowserExtensionsEnabled=TRUE)
// and merged MV2 AdditionalBrowserArguments without modifying the caller's object.
struct EnvironmentOptionsWrapper {
    wv2::ICoreWebView2EnvironmentOptions optsIface;
    wv2::ICoreWebView2EnvironmentOptions6 opts6Iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2EnvironmentOptions* inner = nullptr;
    BOOL areBrowserExtensionsEnabled = TRUE;
    std::optional<std::wstring> overrideArgs;

    static EnvironmentOptionsWrapper* FromOpts(wv2::ICoreWebView2EnvironmentOptions* p) {
        return reinterpret_cast<EnvironmentOptionsWrapper*>(
            reinterpret_cast<char*>(p) - offsetof(EnvironmentOptionsWrapper, optsIface));
    }
    static EnvironmentOptionsWrapper* FromOpts6(wv2::ICoreWebView2EnvironmentOptions6* p) {
        return reinterpret_cast<EnvironmentOptionsWrapper*>(
            reinterpret_cast<char*>(p) - offsetof(EnvironmentOptionsWrapper, opts6Iface));
    }

    HRESULT QueryInterfaceImpl(REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) || IsEqualIID(riid, wv2::IID_ICoreWebView2EnvironmentOptions)) {
            *ppv = &optsIface;
            AddRefImpl();
            return S_OK;
        }
        if (IsEqualIID(riid, wv2::IID_ICoreWebView2EnvironmentOptions6)) {
            *ppv = &opts6Iface;
            AddRefImpl();
            return S_OK;
        }
        return inner ? inner->lpVtbl->QueryInterface(inner, riid, ppv) : E_NOINTERFACE;
    }

    ULONG AddRefImpl() {
        return refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }

    ULONG ReleaseImpl() {
        ULONG r = refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (inner) {
                inner->lpVtbl->Release(inner);
            }
            delete this;
        }
        return r;
    }

    static HRESULT STDMETHODCALLTYPE Opts_QI(wv2::ICoreWebView2EnvironmentOptions* s, REFIID r, void** p) {
        return FromOpts(s)->QueryInterfaceImpl(r, p);
    }
    static ULONG STDMETHODCALLTYPE Opts_AddRef(wv2::ICoreWebView2EnvironmentOptions* s) {
        return FromOpts(s)->AddRefImpl();
    }
    static ULONG STDMETHODCALLTYPE Opts_Release(wv2::ICoreWebView2EnvironmentOptions* s) {
        return FromOpts(s)->ReleaseImpl();
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_Args(wv2::ICoreWebView2EnvironmentOptions* s, LPWSTR* v) {
        if (!v) return E_POINTER;
        auto* w = FromOpts(s);
        if (w->overrideArgs.has_value()) {
            *v = w->overrideArgs->empty() ? nullptr : CoTaskDupString(*w->overrideArgs);
            return S_OK;
        }
        return w->inner->lpVtbl->get_AdditionalBrowserArguments(w->inner, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_Args(wv2::ICoreWebView2EnvironmentOptions* s, LPCWSTR v) {
        FromOpts(s)->overrideArgs = v ? v : L"";
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_Lang(wv2::ICoreWebView2EnvironmentOptions* s, LPWSTR* v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->get_Language(i, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_Lang(wv2::ICoreWebView2EnvironmentOptions* s, LPCWSTR v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->put_Language(i, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_TargetVer(wv2::ICoreWebView2EnvironmentOptions* s, LPWSTR* v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->get_TargetCompatibleBrowserVersion(i, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_TargetVer(wv2::ICoreWebView2EnvironmentOptions* s, LPCWSTR v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->put_TargetCompatibleBrowserVersion(i, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_get_SSO(wv2::ICoreWebView2EnvironmentOptions* s, BOOL* v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->get_AllowSingleSignOnUsingOSPrimaryAccount(i, v);
    }
    static HRESULT STDMETHODCALLTYPE Opts_put_SSO(wv2::ICoreWebView2EnvironmentOptions* s, BOOL v) {
        auto* i = FromOpts(s)->inner;
        return i->lpVtbl->put_AllowSingleSignOnUsingOSPrimaryAccount(i, v);
    }

    static HRESULT STDMETHODCALLTYPE Opts6_QI(wv2::ICoreWebView2EnvironmentOptions6* s, REFIID r, void** p) {
        return FromOpts6(s)->QueryInterfaceImpl(r, p);
    }
    static ULONG STDMETHODCALLTYPE Opts6_AddRef(wv2::ICoreWebView2EnvironmentOptions6* s) {
        return FromOpts6(s)->AddRefImpl();
    }
    static ULONG STDMETHODCALLTYPE Opts6_Release(wv2::ICoreWebView2EnvironmentOptions6* s) {
        return FromOpts6(s)->ReleaseImpl();
    }
    static HRESULT STDMETHODCALLTYPE Opts6_get_Ext(wv2::ICoreWebView2EnvironmentOptions6* s, BOOL* v) {
        if (!v) return E_POINTER;
        *v = FromOpts6(s)->areBrowserExtensionsEnabled;
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Opts6_put_Ext(wv2::ICoreWebView2EnvironmentOptions6* s, BOOL v) {
        FromOpts6(s)->areBrowserExtensionsEnabled = v;
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2EnvironmentOptionsVtbl kOptsVtbl = {
        Opts_QI, Opts_AddRef, Opts_Release, Opts_get_Args, Opts_put_Args,
        Opts_get_Lang, Opts_put_Lang, Opts_get_TargetVer, Opts_put_TargetVer,
        Opts_get_SSO, Opts_put_SSO};

    static constexpr wv2::ICoreWebView2EnvironmentOptions6Vtbl kOpts6Vtbl = {
        Opts6_QI, Opts6_AddRef, Opts6_Release, Opts6_get_Ext, Opts6_put_Ext};

    EnvironmentOptionsWrapper(wv2::ICoreWebView2EnvironmentOptions* orig, bool allowLegacyMV2)
        : optsIface{&kOptsVtbl}, opts6Iface{&kOpts6Vtbl}, inner(orig) {
        if (inner) {
            inner->lpVtbl->AddRef(inner);
            if (allowLegacyMV2) {
                LPWSTR existingArgsRaw = nullptr;
                inner->lpVtbl->get_AdditionalBrowserArguments(inner, &existingArgsRaw);
                std::wstring existingArgs = TakeCoTaskString(existingArgsRaw);
                overrideArgs = MergeDisableLegacyMV2Flag(existingArgs);
            }
        }
    }
};

// ============================================================================
// Runtime Extension Registry, Navigation & Window Subclass (Ctrl+Shift+E)
// ============================================================================

static void SyncProfileExtensions(wv2::ICoreWebView2* webView, const PreparedExtensions& prepared);
static HWND EnsureUiThreadCleanupWindow();

static void UpsertLoadedExtension(LoadedExtensionEntry entry) {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    std::wstring idLower = ToLower(entry.id);
    for (auto& existing : g_loadedExtensions) {
        if (ToLower(existing.id) == idLower) {
            existing = std::move(entry);
            return;
        }
    }
    g_loadedExtensions.push_back(std::move(entry));
    std::sort(g_loadedExtensions.begin(), g_loadedExtensions.end(),
              [](const LoadedExtensionEntry& a, const LoadedExtensionEntry& b) {
                  return ToLower(a.name) < ToLower(b.name);
              });
}

static void RemoveLoadedExtensionById(std::wstring_view id) {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    std::wstring idLower = ToLower(id);
    std::erase_if(g_loadedExtensions, [&](const LoadedExtensionEntry& e) {
        return ToLower(e.id) == idLower;
    });
}

static std::vector<LoadedExtensionEntry> SnapshotMenuExtensions() {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    std::vector<LoadedExtensionEntry> withPages;
    for (const auto& ext : g_loadedExtensions) {
        if (!ext.pagePath.empty()) {
            withPages.push_back(ext);
        }
    }
    return withPages;
}

static void SetCachedEnvironment(wv2::ICoreWebView2Environment* env) {
    if (!env || g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    EnsureUiThreadCleanupWindow();
    env->lpVtbl->AddRef(env);
    wv2::ICoreWebView2Environment9* env9 = nullptr;
    if (FAILED(env->lpVtbl->QueryInterface(env, wv2::IID_ICoreWebView2Environment9,
                                           reinterpret_cast<void**>(&env9)))) {
        env9 = nullptr;
    }
    wv2::ICoreWebView2Environment* oldEnv = nullptr;
    wv2::ICoreWebView2Environment9* oldEnv9 = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        oldEnv = g_env;
        g_env = env;
        oldEnv9 = g_env9;
        g_env9 = env9;
        g_envThreadId = GetCurrentThreadId();
    }
    if (oldEnv9) {
        oldEnv9->lpVtbl->Release(oldEnv9);
    }
    if (oldEnv) {
        oldEnv->lpVtbl->Release(oldEnv);
    }
}

static wv2::ICoreWebView2Environment* GetCachedEnvironmentAddRef() {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    if (g_env) {
        g_env->lpVtbl->AddRef(g_env);
    }
    return g_env;
}

static wv2::ICoreWebView2Environment9* GetCachedEnvironment9AddRef() {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    if (g_env9) {
        g_env9->lpVtbl->AddRef(g_env9);
    }
    return g_env9;
}

static bool IsExtensionSchemeUri(std::wstring_view uri) {
    std::wstring lower = ToLower(uri);
    return lower.starts_with(L"extension://") || lower.starts_with(L"chrome-extension://");
}

static std::wstring FindExtensionNameByUri(std::wstring_view uri) {
    std::wstring lower = ToLower(uri);
    size_t hostStart = std::wstring::npos;
    if (lower.starts_with(L"extension://")) {
        hostStart = 12;
    } else if (lower.starts_with(L"chrome-extension://")) {
        hostStart = 19;
    }
    if (hostStart != std::wstring::npos) {
        size_t slash = lower.find(L'/', hostStart);
        std::wstring extId = (slash == std::wstring::npos) ? lower.substr(hostStart)
                                                           : lower.substr(hostStart, slash - hostStart);
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (const auto& ext : g_loadedExtensions) {
            if (ToLower(ext.id) == extId) {
                return ext.name;
            }
        }
    }
    return L"Extension";
}

// ============================================================================
// Standalone Extension Popup Window Host (Never Overrides Paprika's Built-in View)
// ============================================================================

using CreateController_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2Environment*,
    HWND,
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
static CreateController_t CreateController_Original = nullptr;

static bool IsExtensionPopupWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    wchar_t cls[64]{};
    int len = GetClassNameW(hWnd, cls, static_cast<int>(std::size(cls)));
    return len > 0 && std::wstring_view(cls, static_cast<size_t>(len)) == kPopupWindowClass;
}

struct ExtensionPopupWindowState {
    HWND hwnd = nullptr;
    wv2::ICoreWebView2Controller* controller = nullptr;
    wv2::ICoreWebView2* webView = nullptr;
    wv2::EventRegistrationToken closeToken{};
    bool hasCloseToken = false;
};

struct PopupWindowCloseRequestedHandler {
    wv2::ICoreWebView2WindowCloseRequestedEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    HWND popupHwnd = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2WindowCloseRequestedEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2WindowCloseRequestedEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2WindowCloseRequestedEventHandler* self) {
        auto* h = reinterpret_cast<PopupWindowCloseRequestedHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2WindowCloseRequestedEventHandler* self) {
        auto* h = reinterpret_cast<PopupWindowCloseRequestedHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2WindowCloseRequestedEventHandler* self,
                                            wv2::ICoreWebView2* /*sender*/,
                                            IUnknown* /*args*/) {
        auto* h = reinterpret_cast<PopupWindowCloseRequestedHandler*>(self);
        if (!g_unloading.load(std::memory_order_acquire) && IsWindow(h->popupHwnd)) {
            PostMessageW(h->popupHwnd, WM_CLOSE, 0, 0);
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2WindowCloseRequestedEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit PopupWindowCloseRequestedHandler(HWND hwnd) : iface{&kVtbl}, popupHwnd(hwnd) {}
};

struct PopupControllerReadyHandler {
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    HWND popupHwnd = nullptr;
    std::wstring url;
    std::wstring fallbackUrl;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self) {
        auto* h = reinterpret_cast<PopupControllerReadyHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self) {
        auto* h = reinterpret_cast<PopupControllerReadyHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self,
                                            HRESULT errorCode,
                                            wv2::ICoreWebView2Controller* controller) {
        auto* h = reinterpret_cast<PopupControllerReadyHandler*>(self);
        if (FAILED(errorCode) || !controller) {
            Wh_Log(L"Extension popup CreateCoreWebView2Controller failed (hr=0x%08X)",
                   static_cast<unsigned int>(errorCode));
            if (IsWindow(h->popupHwnd)) {
                DestroyWindow(h->popupHwnd);
            }
            return S_OK;
        }
        if (g_unloading.load(std::memory_order_acquire) || !IsWindow(h->popupHwnd)) {
            controller->lpVtbl->Close(controller);
            return S_OK;
        }

        auto* state = reinterpret_cast<ExtensionPopupWindowState*>(GetWindowLongPtrW(h->popupHwnd, GWLP_USERDATA));
        if (!state) {
            controller->lpVtbl->Close(controller);
            return S_OK;
        }

        controller->lpVtbl->AddRef(controller);
        state->controller = controller;

        RECT rc{};
        GetClientRect(h->popupHwnd, &rc);
        controller->lpVtbl->put_Bounds(controller, rc);
        controller->lpVtbl->put_IsVisible(controller, TRUE);

        wv2::ICoreWebView2* wv = nullptr;
        if (SUCCEEDED(controller->lpVtbl->get_CoreWebView2(controller, &wv)) && wv) {
            state->webView = wv;  // Transfers AddRef from get_CoreWebView2.
            auto* closeHandler = new PopupWindowCloseRequestedHandler(h->popupHwnd);
            if (SUCCEEDED(wv->lpVtbl->add_WindowCloseRequested(wv, &closeHandler->iface, &state->closeToken))) {
                state->hasCloseToken = true;
            }
            closeHandler->iface.lpVtbl->Release(&closeHandler->iface);

            HRESULT navHr = wv->lpVtbl->Navigate(wv, h->url.c_str());
            if (FAILED(navHr) && !h->fallbackUrl.empty()) {
                HRESULT navHr2 = wv->lpVtbl->Navigate(wv, h->fallbackUrl.c_str());
                Wh_Log(L"Popup navigated via fallback %s (hr1=0x%08X, hr2=0x%08X)",
                       h->fallbackUrl.c_str(), static_cast<unsigned int>(navHr), static_cast<unsigned int>(navHr2));
            } else {
                Wh_Log(L"Opened extension popup window -> %s (hr=0x%08X)",
                       h->url.c_str(), static_cast<unsigned int>(navHr));
            }
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    PopupControllerReadyHandler(HWND hwnd, std::wstring primaryUrl, std::wstring altUrl)
        : iface{&kVtbl}, popupHwnd(hwnd), url(std::move(primaryUrl)), fallbackUrl(std::move(altUrl)) {}
};

static LRESULT CALLBACK ExtensionPopupWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* state = reinterpret_cast<ExtensionPopupWindowState*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    switch (uMsg) {
        case WM_SIZE:
            if (state && state->controller) {
                RECT rc{};
                GetClientRect(hWnd, &rc);
                state->controller->lpVtbl->put_Bounds(state->controller, rc);
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;
        case WM_NCDESTROY: {
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, 0);
            {
                std::lock_guard<std::mutex> lock(g_runtimeMutex);
                g_popupWindows.erase(hWnd);
            }
            if (state) {
                if (state->webView) {
                    if (state->hasCloseToken) {
                        state->webView->lpVtbl->remove_WindowCloseRequested(state->webView, state->closeToken);
                        state->hasCloseToken = false;
                    }
                    state->webView->lpVtbl->Release(state->webView);
                    state->webView = nullptr;
                }
                if (state->controller) {
                    state->controller->lpVtbl->Close(state->controller);
                    state->controller->lpVtbl->Release(state->controller);
                    state->controller = nullptr;
                }
                delete state;
            }
            return DefWindowProcW(hWnd, uMsg, wParam, lParam);
        }
        default:
            return DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }
}

static HMODULE GetCurrentModInstance() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ExtensionPopupWndProc), &hMod);
    return hMod;
}

static bool EnsurePopupWindowClassRegistered() {
    std::lock_guard<std::mutex> lock(g_runtimeMutex);
    if (g_popupClassRegistered) {
        return true;
    }
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = ExtensionPopupWndProc;
    wc.hInstance = GetCurrentModInstance();
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = kPopupWindowClass;
    if (RegisterClassExW(&wc)) {
        g_popupClassRegistered = true;
        return true;
    }
    Wh_Log(L"RegisterClassExW(%s) failed (err=%lu)", kPopupWindowClass, GetLastError());
    return false;
}

static void ComputeScaledPopupSize(int& outWidth, int& outHeight) {
    HWND refHwnd = GetActiveWindow();
    if (!refHwnd || !IsWindow(refHwnd)) {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        for (HWND h : g_subclassedHwnds) {
            if (IsWindow(h)) {
                refHwnd = h;
                break;
            }
        }
    }

    UINT dpi = (refHwnd && IsWindow(refHwnd)) ? GetDpiForWindow(refHwnd) : GetDpiForSystem();
    if (dpi == 0) {
        dpi = USER_DEFAULT_SCREEN_DPI;
    }

    int w = MulDiv(1000, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
    int h = MulDiv(720, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);

    HMONITOR mon = (refHwnd && IsWindow(refHwnd)) ? MonitorFromWindow(refHwnd, MONITOR_DEFAULTTONEAREST)
                                                  : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (mon && GetMonitorInfoW(mon, &mi)) {
        int maxW = (mi.rcWork.right - mi.rcWork.left) - 40;
        int maxH = (mi.rcWork.bottom - mi.rcWork.top) - 40;
        if (maxW > 320 && w > maxW) w = maxW;
        if (maxH > 240 && h > maxH) h = maxH;
    }

    outWidth = w;
    outHeight = h;
}

static void OpenUrlInNewExtensionWindow(std::wstring title, std::wstring url, std::wstring fallbackUrl = {}) {
    if (g_unloading.load(std::memory_order_acquire) || url.empty()) {
        return;
    }
    EnsureUiThreadCleanupWindow();
    wv2::ICoreWebView2Environment* env = GetCachedEnvironmentAddRef();
    if (!env) {
        Wh_Log(L"Cannot open extension popup window: WebView2 environment not cached");
        return;
    }
    if (!EnsurePopupWindowClassRegistered()) {
        env->lpVtbl->Release(env);
        return;
    }

    int width = 1000;
    int height = 720;
    ComputeScaledPopupSize(width, height);

    std::wstring windowTitle = title.empty() ? L"Extension — Paprika" : (title + L" — Paprika Extensions");
    HWND popupHwnd = CreateWindowExW(
        0, kPopupWindowClass, windowTitle.c_str(), WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height, nullptr, nullptr, GetCurrentModInstance(), nullptr);
    if (!popupHwnd) {
        Wh_Log(L"CreateWindowExW failed for extension popup (err=%lu)", GetLastError());
        env->lpVtbl->Release(env);
        return;
    }

    auto* state = new ExtensionPopupWindowState{};
    state->hwnd = popupHwnd;
    SetWindowLongPtrW(popupHwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        g_popupWindows.insert(popupHwnd);
    }

    auto* readyHandler = new PopupControllerReadyHandler(popupHwnd, std::move(url), std::move(fallbackUrl));
    HRESULT hr = CreateController_Original
                     ? CreateController_Original(env, popupHwnd, &readyHandler->iface)
                     : env->lpVtbl->CreateCoreWebView2Controller(env, popupHwnd, &readyHandler->iface);
    readyHandler->iface.lpVtbl->Release(&readyHandler->iface);
    env->lpVtbl->Release(env);

    if (FAILED(hr)) {
        Wh_Log(L"Failed to start WebView2 controller for extension popup (hr=0x%08X)",
               static_cast<unsigned int>(hr));
        DestroyWindow(popupHwnd);
    }
}

static std::wstring BuildExtensionUrl(const LoadedExtensionEntry& ext, bool chromeScheme = false) {
    return (chromeScheme ? L"chrome-extension://" : L"extension://") + ext.id + L"/" + ext.pagePath;
}

static void OpenExtensionInNewWindow(const LoadedExtensionEntry& ext) {
    if (ext.id.empty() || ext.pagePath.empty()) {
        return;
    }
    OpenUrlInNewExtensionWindow(ext.name, BuildExtensionUrl(ext, false), BuildExtensionUrl(ext, true));
}

static void CleanupWindowOnDestroy(HWND hostHwnd) {
    std::vector<AccelRegistration> oldAccels;
    std::vector<NavStartingRegistration> oldNavs;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_accelRegistrations.begin(); it != g_accelRegistrations.end();) {
            if (it->hostHwnd == hostHwnd) {
                oldAccels.push_back(*it);
                it = g_accelRegistrations.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_navStartingRegistrations.begin(); it != g_navStartingRegistrations.end();) {
            if (it->hostHwnd == hostHwnd) {
                oldNavs.push_back(*it);
                it = g_navStartingRegistrations.erase(it);
            } else {
                ++it;
            }
        }
    }
    std::vector<wv2::ICoreWebView2*> oldPending;
    {
        std::lock_guard<std::mutex> lock(g_prepareMutex);
        for (auto it = g_pendingSyncs.begin(); it != g_pendingSyncs.end();) {
            if (it->hostHwnd == hostHwnd) {
                oldPending.push_back(it->webView);
                it = g_pendingSyncs.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto& r : oldNavs) {
        if (r.webView) {
            r.webView->lpVtbl->remove_NavigationStarting(r.webView, r.token);
            r.webView->lpVtbl->Release(r.webView);
        }
    }
    for (auto& r : oldAccels) {
        if (r.controller) {
            r.controller->lpVtbl->remove_AcceleratorKeyPressed(r.controller, r.token);
            r.controller->lpVtbl->Release(r.controller);
        }
    }
    for (auto* wv : oldPending) {
        if (wv) {
            wv->lpVtbl->Release(wv);
        }
    }
}

static void OpenExtensionsFolderInExplorer() {
    ModSettings settings = SnapshotSettings();
    EnsureDirectory(settings.extensionsFolder);
    ShellExecuteW(nullptr, L"open", settings.extensionsFolder.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

static void ShowNativeExtensionsPopupMenu(HWND hWnd) {
    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) {
        return;
    }

    constexpr UINT kFirstExtId = 1001;
    constexpr UINT kOpenFolderId = 2000;
    std::vector<LoadedExtensionEntry> extensions = SnapshotMenuExtensions();

    if (extensions.empty()) {
        AppendMenuW(hMenu, MF_STRING | MF_GRAYED, 0, L"(No extension pages available)");
    } else {
        for (size_t i = 0; i < extensions.size(); ++i) {
            AppendMenuW(hMenu, MF_STRING, kFirstExtId + static_cast<UINT>(i), extensions[i].name.c_str());
        }
    }
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, kOpenFolderId, L"Open Extensions Folder...");

    POINT pt{};
    if (!GetCursorPos(&pt)) {
        RECT rc{};
        if (GetWindowRect(hWnd, &rc)) {
            pt.x = (rc.left + rc.right) / 2;
            pt.y = (rc.top + rc.bottom) / 2;
        }
    }

    SetForegroundWindow(hWnd);
    UINT cmd = 0;
    {
        struct PopupLoopGuard {
            PopupLoopGuard() { g_inPopupMenuLoop.fetch_add(1, std::memory_order_acq_rel); }
            ~PopupLoopGuard() { g_inPopupMenuLoop.fetch_sub(1, std::memory_order_acq_rel); }
        } guard;
        cmd = static_cast<UINT>(
            TrackPopupMenuEx(hMenu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, pt.x, pt.y, hWnd, nullptr));
    }
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);

    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    if (cmd == kOpenFolderId) {
        OpenExtensionsFolderInExplorer();
    } else if (cmd >= kFirstExtId && cmd < kFirstExtId + extensions.size()) {
        OpenExtensionInNewWindow(extensions[cmd - kFirstExtId]);
    }
}

static bool IsPaprikaWrapperWindow(HWND hWnd) {
    if (!hWnd || !IsWindow(hWnd)) {
        return false;
    }
    wchar_t cls[128]{};
    int len = GetClassNameW(hWnd, cls, static_cast<int>(std::size(cls)));
    if (len <= 0) {
        return false;
    }
    return std::wstring_view(cls, static_cast<size_t>(len)).starts_with(L"HwndWrapper[Paprika");
}

static HWND ResolvePaprikaHostWindow(HWND anyWindow) {
    if (!anyWindow || !IsWindow(anyWindow)) {
        return nullptr;
    }
    HWND root = GetAncestor(anyWindow, GA_ROOT);
    if (!root) {
        root = anyWindow;
    }
    return IsPaprikaWrapperWindow(root) ? root : nullptr;
}

static void ClearCustomMenuItemRegistrationsOnUiThread(DWORD tid) {
    std::vector<CustomMenuItemRegistration> itemsToUndo;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_customMenuItemRegistrations.begin(); it != g_customMenuItemRegistrations.end();) {
            if (it->uiThreadId == tid) {
                itemsToUndo.push_back(*it);
                it = g_customMenuItemRegistrations.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto& r : itemsToUndo) {
        if (r.item) {
            r.item->lpVtbl->remove_CustomItemSelected(r.item, r.token);
            r.item->lpVtbl->Release(r.item);
        }
    }
}

// Runs on each Paprika UI thread during Wh_ModUninit (after all vtable hooks are already removed).
static void CleanupUiThreadWebViewObjects() {
    DWORD tid = GetCurrentThreadId();

    // Dismiss any open TrackPopupMenuEx modal menu on this UI thread immediately so it unwinds before DLL unload.
    EndMenu();

    std::vector<HWND> popupsToClose;
    std::vector<AccelRegistration> accelsToUndo;
    std::vector<ContextMenuRegistration> menusToUndo;
    std::vector<NavStartingRegistration> navsToUndo;
    std::vector<NewWindowRegistration> newWindowsToUndo;
    wv2::ICoreWebView2Environment* envToRelease = nullptr;
    wv2::ICoreWebView2Environment9* env9ToRelease = nullptr;

    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_popupWindows.begin(); it != g_popupWindows.end();) {
            if (GetWindowThreadProcessId(*it, nullptr) == tid) {
                popupsToClose.push_back(*it);
                it = g_popupWindows.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_accelRegistrations.begin(); it != g_accelRegistrations.end();) {
            if (it->uiThreadId == tid) {
                accelsToUndo.push_back(*it);
                it = g_accelRegistrations.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_menuRegistrations.begin(); it != g_menuRegistrations.end();) {
            if (it->uiThreadId == tid) {
                menusToUndo.push_back(*it);
                it = g_menuRegistrations.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_navStartingRegistrations.begin(); it != g_navStartingRegistrations.end();) {
            if (it->uiThreadId == tid) {
                navsToUndo.push_back(*it);
                it = g_navStartingRegistrations.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_newWindowRegistrations.begin(); it != g_newWindowRegistrations.end();) {
            if (it->uiThreadId == tid) {
                newWindowsToUndo.push_back(*it);
                it = g_newWindowRegistrations.erase(it);
            } else {
                ++it;
            }
        }
        if (g_envThreadId == tid) {
            envToRelease = g_env;
            g_env = nullptr;
            env9ToRelease = g_env9;
            g_env9 = nullptr;
            g_envThreadId = 0;
        }
    }

    std::vector<wv2::ICoreWebView2*> pendingToRelease;
    {
        std::lock_guard<std::mutex> lock(g_prepareMutex);
        for (auto it = g_pendingSyncs.begin(); it != g_pendingSyncs.end();) {
            if (it->uiThreadId == tid) {
                pendingToRelease.push_back(it->webView);
                it = g_pendingSyncs.erase(it);
            } else {
                ++it;
            }
        }
    }

    for (HWND popup : popupsToClose) {
        if (IsWindow(popup)) {
            DestroyWindow(popup);
        }
    }
    ClearCustomMenuItemRegistrationsOnUiThread(tid);
    for (auto& r : navsToUndo) {
        if (r.webView) {
            r.webView->lpVtbl->remove_NavigationStarting(r.webView, r.token);
            r.webView->lpVtbl->Release(r.webView);
        }
    }
    for (auto& r : newWindowsToUndo) {
        if (r.webView) {
            r.webView->lpVtbl->remove_NewWindowRequested(r.webView, r.proxyToken);
            if (r.paprikaHandler) {
                wv2::EventRegistrationToken restoredToken{};
                r.webView->lpVtbl->add_NewWindowRequested(r.webView, r.paprikaHandler, &restoredToken);
                r.paprikaHandler->lpVtbl->Release(r.paprikaHandler);
            }
            r.webView->lpVtbl->Release(r.webView);
        } else if (r.paprikaHandler) {
            r.paprikaHandler->lpVtbl->Release(r.paprikaHandler);
        }
    }
    for (auto& r : accelsToUndo) {
        if (r.controller) {
            r.controller->lpVtbl->remove_AcceleratorKeyPressed(r.controller, r.token);
            r.controller->lpVtbl->Release(r.controller);
        }
    }
    for (auto& r : menusToUndo) {
        if (r.webView11) {
            r.webView11->lpVtbl->remove_ContextMenuRequested(r.webView11, r.proxyToken);
            if (r.paprikaHandler) {
                wv2::EventRegistrationToken restoredToken{};
                r.webView11->lpVtbl->add_ContextMenuRequested(r.webView11, r.paprikaHandler, &restoredToken);
                r.paprikaHandler->lpVtbl->Release(r.paprikaHandler);
            }
            r.webView11->lpVtbl->Release(r.webView11);
        } else if (r.paprikaHandler) {
            r.paprikaHandler->lpVtbl->Release(r.paprikaHandler);
        }
    }
    for (auto* wv : pendingToRelease) {
        if (wv) {
            wv->lpVtbl->Release(wv);
        }
    }
    if (env9ToRelease) {
        env9ToRelease->lpVtbl->Release(env9ToRelease);
    }
    if (envToRelease) {
        envToRelease->lpVtbl->Release(envToRelease);
    }
}

static void DrainPendingProfileSyncsForCurrentThread() {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    DWORD tid = GetCurrentThreadId();
    std::optional<PreparedExtensions> prepared;
    std::vector<wv2::ICoreWebView2*> webViews;
    {
        std::lock_guard<std::mutex> lock(g_prepareMutex);
        if (!g_preparedExtensions.has_value()) {
            return;
        }
        prepared = g_preparedExtensions;
        for (auto it = g_pendingSyncs.begin(); it != g_pendingSyncs.end();) {
            if (it->uiThreadId == tid) {
                webViews.push_back(it->webView);
                it = g_pendingSyncs.erase(it);
            } else {
                ++it;
            }
        }
    }
    for (auto* wv : webViews) {
        if (wv) {
            SyncProfileExtensions(wv, *prepared);
            wv->lpVtbl->Release(wv);
        }
    }
}

static LRESULT CALLBACK UiCleanupWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (g_uiCleanupMsg != 0 && uMsg == g_uiCleanupMsg) {
        CleanupUiThreadWebViewObjects();
        DestroyWindow(hWnd);
        return 0;
    }
    if (g_syncReadyMsg != 0 && uMsg == g_syncReadyMsg) {
        DrainPendingProfileSyncsForCurrentThread();
        return 0;
    }
    if (uMsg == WM_NCDESTROY) {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_uiCleanupWindows.begin(); it != g_uiCleanupWindows.end();) {
            if (it->second == hWnd) {
                it = g_uiCleanupWindows.erase(it);
            } else {
                ++it;
            }
        }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static HWND EnsureUiThreadCleanupWindow() {
    if (g_unloading.load(std::memory_order_acquire)) {
        return nullptr;
    }
    DWORD tid = GetCurrentThreadId();
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        if (auto it = g_uiCleanupWindows.find(tid); it != g_uiCleanupWindows.end() && IsWindow(it->second)) {
            return it->second;
        }
        if (!g_cleanupClassRegistered) {
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = UiCleanupWndProc;
            wc.hInstance = GetCurrentModInstance();
            wc.lpszClassName = kCleanupWindowClass;
            if (RegisterClassExW(&wc)) {
                g_cleanupClassRegistered = true;
            } else {
                Wh_Log(L"RegisterClassExW(%s) failed (err=%lu)", kCleanupWindowClass, GetLastError());
                return nullptr;
            }
        }
    }

    HWND hwnd = CreateWindowExW(
        0, kCleanupWindowClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, GetCurrentModInstance(), nullptr);
    if (hwnd) {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        g_uiCleanupWindows[tid] = hwnd;
    }
    return hwnd;
}

static LRESULT CALLBACK PaprikaWindowSubclassProc(
    HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam, DWORD_PTR /*dwRefData*/) {
    if (g_uiCleanupMsg != 0 && uMsg == g_uiCleanupMsg) {
        CleanupUiThreadWebViewObjects();
        return 0;
    }

    if (uMsg == WM_NCDESTROY) {
        CleanupWindowOnDestroy(hWnd);
        {
            std::lock_guard<std::mutex> lock(g_subclassMutex);
            g_subclassedHwnds.erase(hWnd);
        }
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (g_syncReadyMsg != 0 && uMsg == g_syncReadyMsg) {
        DrainPendingProfileSyncsForCurrentThread();
        return 0;
    }

    if (g_showPopupMsg != 0 && uMsg == g_showPopupMsg) {
        ShowNativeExtensionsPopupMenu(hWnd);
        return 0;
    }

    if (uMsg == WM_KEYDOWN && wParam == 'E' && (lParam & (1LL << 30)) == 0) {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
        if (ctrl && shift && !alt) {
            ShowNativeExtensionsPopupMenu(hWnd);
            return 0;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

static HWND EnsureSubclassPaprikaWindow(HWND anyWindow) {
    if (g_unloading.load(std::memory_order_acquire)) {
        return nullptr;
    }
    HWND root = ResolvePaprikaHostWindow(anyWindow);
    if (!root) {
        return nullptr;
    }

    {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        if (g_subclassedHwnds.contains(root)) {
            return root;
        }
    }

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(root, PaprikaWindowSubclassProc, 0)) {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        g_subclassedHwnds.insert(root);
        Wh_Log(L"Subclassed Paprika window %p for Ctrl+Shift+E hotkey", root);
    }
    return root;
}

static void StartBackgroundPrepareThread() {
    ModSettings settings = SnapshotSettings();
    g_prepareThread.emplace([settings = std::move(settings)]() {
        PreparedExtensions prepared = DiscoverAndPrepareExtensions(settings);
        if (g_unloading.load(std::memory_order_acquire)) {
            return;
        }

        std::unordered_set<HWND> windowsToNotify;
        {
            std::lock_guard<std::mutex> lock(g_prepareMutex);
            g_preparedExtensions = std::move(prepared);
            for (const auto& item : g_pendingSyncs) {
                if (item.hostHwnd) {
                    windowsToNotify.insert(item.hostHwnd);
                }
            }
        }
        for (HWND hwnd : windowsToNotify) {
            if (IsWindow(hwnd) && g_syncReadyMsg != 0) {
                PostMessageW(hwnd, g_syncReadyMsg, 0, 0);
            }
        }
    });
}

// ============================================================================
// Profile Extension Reconciliation Pipeline (Get -> Remove -> Add)
// ============================================================================

struct SyncSession : std::enable_shared_from_this<SyncSession> {
    wv2::ICoreWebView2Profile7* profile7 = nullptr;
    ModSettings settings;
    std::wstring stateFile;
    std::vector<DiscoveredExtension> activeExtensions;
    std::unordered_map<std::wstring, InstalledRecord> previousState;
    std::unordered_map<std::wstring, InstalledRecord> nextState;
    std::unordered_map<std::wstring, InstalledRecord> keptByPathKey;
    std::atomic<size_t> pendingRemovals{0};
    std::atomic<size_t> pendingAdds{0};
    std::atomic<size_t> addedCount{0};
    std::atomic<size_t> removedCount{0};
    std::mutex stateMutex;

    ~SyncSession() {
        if (profile7) {
            profile7->lpVtbl->Release(profile7);
            profile7 = nullptr;
        }
    }

    void Finish() {
        {
            std::lock_guard<std::mutex> lock(stateMutex);
            SaveInstalledState(stateFile, nextState);
        }
        Wh_Log(L"Extension sync complete: kept=%zu, added=%zu, removed=%zu",
               keptByPathKey.size(), addedCount.load(), removedCount.load());
    }

    void StartAdds();
};

struct RemoveExtensionHandler {
    wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    std::shared_ptr<SyncSession> session;
    std::wstring extId;
    std::wstring extName;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2BrowserExtensionRemoveCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandler* self) {
        auto* h = reinterpret_cast<RemoveExtensionHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandler* self) {
        auto* h = reinterpret_cast<RemoveExtensionHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandler* self,
                                            HRESULT errorCode) {
        auto* h = reinterpret_cast<RemoveExtensionHandler*>(self);
        if (g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        Wh_Log(L"Removed stale extension [%s] (id=%s, hr=0x%08X)",
               h->extName.c_str(), h->extId.c_str(), static_cast<unsigned int>(errorCode));
        if (SUCCEEDED(errorCode)) {
            h->session->removedCount.fetch_add(1, std::memory_order_relaxed);
            RemoveLoadedExtensionById(h->extId);
        }
        if (h->session->pendingRemovals.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            h->session->StartAdds();
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2BrowserExtensionRemoveCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    RemoveExtensionHandler(std::shared_ptr<SyncSession> s, std::wstring id, std::wstring name)
        : iface{&kVtbl}, session(std::move(s)), extId(std::move(id)), extName(std::move(name)) {}
};

struct AddExtensionHandler {
    wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    std::shared_ptr<SyncSession> session;
    DiscoveredExtension extInfo;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2ProfileAddBrowserExtensionCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandler* self) {
        auto* h = reinterpret_cast<AddExtensionHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandler* self) {
        auto* h = reinterpret_cast<AddExtensionHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandler* self,
                                            HRESULT errorCode,
                                            wv2::ICoreWebView2BrowserExtension* extension) {
        auto* h = reinterpret_cast<AddExtensionHandler*>(self);
        if (g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        if (SUCCEEDED(errorCode) && extension) {
            LPWSTR idRaw = nullptr;
            LPWSTR nameRaw = nullptr;
            extension->lpVtbl->get_Id(extension, &idRaw);
            extension->lpVtbl->get_Name(extension, &nameRaw);
            std::wstring id = TakeCoTaskString(idRaw);
            std::wstring name = TakeCoTaskString(nameRaw);
            if (name.empty()) {
                name = h->extInfo.displayName;
            }

            if (IsExcluded(h->session->settings, id, name)) {
                Wh_Log(L"Extension [%s] (id=%s) matched ExcludedExtensionIds after load; removing",
                       name.c_str(), id.c_str());
                extension->lpVtbl->Remove(extension, nullptr);
            } else {
                Wh_Log(L"Loaded extension [%s] -> id=%s (hr=0x%08X) from %s",
                       name.c_str(), id.c_str(), static_cast<unsigned int>(errorCode),
                       h->extInfo.unpackedPath.c_str());
                g_lastExtensionAddedTickMs.store(GetTickCount64(), std::memory_order_release);
                h->session->addedCount.fetch_add(1, std::memory_order_relaxed);
                UpsertLoadedExtension(LoadedExtensionEntry{id, name, h->extInfo.pagePath});
                std::lock_guard<std::mutex> lock(h->session->stateMutex);
                h->session->nextState[ToLower(id)] = InstalledRecord{
                    id, h->extInfo.normalizedPathKey, h->extInfo.manifestSig};
            }
        } else {
            Wh_Log(L"Failed to load extension [%s] from %s (hr=0x%08X)",
                   h->extInfo.displayName.c_str(), h->extInfo.unpackedPath.c_str(),
                   static_cast<unsigned int>(errorCode));
        }

        if (h->session->pendingAdds.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            h->session->Finish();
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2ProfileAddBrowserExtensionCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    AddExtensionHandler(std::shared_ptr<SyncSession> s, DiscoveredExtension info)
        : iface{&kVtbl}, session(std::move(s)), extInfo(std::move(info)) {}
};

static bool TryConsumeOnboardingPopupBudget() {
    int cur = g_onboardingPopupBudget.load(std::memory_order_acquire);
    while (cur > 0) {
        if (g_onboardingPopupBudget.compare_exchange_weak(cur, cur - 1, std::memory_order_acq_rel)) {
            return true;
        }
    }
    return false;
}

void SyncSession::StartAdds() {
    if (g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    std::vector<DiscoveredExtension> toAdd;
    for (const auto& ext : activeExtensions) {
        bool excludedByKnownId = false;
        for (const auto& [idLower, rec] : previousState) {
            if (rec.normalizedPathKey == ext.normalizedPathKey && settings.excludedLower.contains(idLower)) {
                excludedByKnownId = true;
                break;
            }
        }
        if (excludedByKnownId) {
            Wh_Log(L"Skipping extension [%s] (excluded by known ID)", ext.displayName.c_str());
            continue;
        }

        auto keptIt = keptByPathKey.find(ext.normalizedPathKey);
        if (keptIt != keptByPathKey.end() && keptIt->second.manifestSig == ext.manifestSig) {
            Wh_Log(L"Keeping persisted extension [%s] (id=%s)", ext.displayName.c_str(), keptIt->second.id.c_str());
            UpsertLoadedExtension(LoadedExtensionEntry{keptIt->second.id, ext.displayName, ext.pagePath});
            std::lock_guard<std::mutex> lock(stateMutex);
            nextState[ToLower(keptIt->second.id)] = keptIt->second;
            continue;
        }
        toAdd.push_back(ext);
    }

    if (toAdd.empty()) {
        Finish();
        return;
    }

    pendingAdds.store(toAdd.size(), std::memory_order_release);
    for (auto& ext : toAdd) {
        bool isFreshInstall = !keptByPathKey.contains(ext.normalizedPathKey);
        if (isFreshInstall) {
            g_onboardingPopupBudget.fetch_add(1, std::memory_order_acq_rel);
            g_lastExtensionAddedTickMs.store(GetTickCount64(), std::memory_order_release);
        }
        auto* handler = new AddExtensionHandler(shared_from_this(), ext);
        HRESULT hr = profile7->lpVtbl->AddBrowserExtension(profile7, ext.unpackedPath.c_str(), &handler->iface);
        handler->iface.lpVtbl->Release(&handler->iface);
        if (FAILED(hr)) {
            if (isFreshInstall) {
                TryConsumeOnboardingPopupBudget();
            }
            Wh_Log(L"AddBrowserExtension call failed immediately for [%s] (hr=0x%08X)",
                   ext.displayName.c_str(), static_cast<unsigned int>(hr));
            if (pendingAdds.fetch_sub(1, std::memory_order_acq_rel) == 1) {
                Finish();
            }
        }
    }
}

struct GetExtensionsHandler {
    wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    std::shared_ptr<SyncSession> session;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler* self) {
        auto* h = reinterpret_cast<GetExtensionsHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler* self) {
        auto* h = reinterpret_cast<GetExtensionsHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandler* self,
                                            HRESULT errorCode,
                                            wv2::ICoreWebView2BrowserExtensionList* extensionList) {
        auto* h = reinterpret_cast<GetExtensionsHandler*>(self);
        if (g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        auto session = h->session;

        if (FAILED(errorCode) || !extensionList) {
            Wh_Log(L"GetBrowserExtensions failed (hr=0x%08X); proceeding directly to AddBrowserExtension",
                   static_cast<unsigned int>(errorCode));
            session->StartAdds();
            return S_OK;
        }

        std::unordered_set<std::wstring> activePathKeys;
        for (const auto& ext : session->activeExtensions) {
            activePathKeys.insert(ext.normalizedPathKey);
        }

        struct PendingRemove {
            wv2::ICoreWebView2BrowserExtension* ext;
            std::wstring id;
            std::wstring name;
        };
        std::vector<PendingRemove> toRemove;

        UINT32 count = 0;
        extensionList->lpVtbl->get_Count(extensionList, &count);
        Wh_Log(L"Profile currently has %u persisted browser extension(s)", count);

        for (UINT32 i = 0; i < count; ++i) {
            wv2::ICoreWebView2BrowserExtension* ext = nullptr;
            if (FAILED(extensionList->lpVtbl->GetValueAtIndex(extensionList, i, &ext)) || !ext) {
                continue;
            }
            LPWSTR idRaw = nullptr;
            LPWSTR nameRaw = nullptr;
            ext->lpVtbl->get_Id(ext, &idRaw);
            ext->lpVtbl->get_Name(ext, &nameRaw);
            std::wstring id = TakeCoTaskString(idRaw);
            std::wstring name = TakeCoTaskString(nameRaw);
            std::wstring idLower = ToLower(id);

            bool keep = false;
            if (!IsExcluded(session->settings, id, name)) {
                auto prevIt = session->previousState.find(idLower);
                if (prevIt != session->previousState.end() &&
                    activePathKeys.contains(prevIt->second.normalizedPathKey)) {
                    keep = true;
                    session->keptByPathKey[prevIt->second.normalizedPathKey] = prevIt->second;
                    BOOL isEnabled = TRUE;
                    if (SUCCEEDED(ext->lpVtbl->get_IsEnabled(ext, &isEnabled)) && !isEnabled) {
                        ext->lpVtbl->Enable(ext, TRUE, nullptr);
                    }
                }
            }

            if (keep) {
                ext->lpVtbl->Release(ext);
            } else {
                toRemove.push_back(PendingRemove{ext, std::move(id), std::move(name)});
            }
        }

        if (toRemove.empty()) {
            session->StartAdds();
            return S_OK;
        }

        session->pendingRemovals.store(toRemove.size(), std::memory_order_release);
        for (auto& item : toRemove) {
            auto* remHandler = new RemoveExtensionHandler(session, item.id, item.name);
            HRESULT hr = item.ext->lpVtbl->Remove(item.ext, &remHandler->iface);
            remHandler->iface.lpVtbl->Release(&remHandler->iface);
            item.ext->lpVtbl->Release(item.ext);
            if (FAILED(hr)) {
                Wh_Log(L"Remove call failed immediately for [%s] (id=%s, hr=0x%08X)",
                       item.name.c_str(), item.id.c_str(), static_cast<unsigned int>(hr));
                if (session->pendingRemovals.fetch_sub(1, std::memory_order_acq_rel) == 1) {
                    session->StartAdds();
                }
            }
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2ProfileGetBrowserExtensionsCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit GetExtensionsHandler(std::shared_ptr<SyncSession> s)
        : iface{&kVtbl}, session(std::move(s)) {}
};

static void SyncProfileExtensions(wv2::ICoreWebView2* webView, const PreparedExtensions& prepared) {
    if (!webView || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    wv2::ICoreWebView2_13* wv13 = nullptr;
    HRESULT hr = webView->lpVtbl->QueryInterface(webView, wv2::IID_ICoreWebView2_13, reinterpret_cast<void**>(&wv13));
    if (FAILED(hr) || !wv13) {
        Wh_Log(L"QueryInterface(ICoreWebView2_13) failed (hr=0x%08X)", static_cast<unsigned int>(hr));
        return;
    }

    wv2::ICoreWebView2Profile* profile = nullptr;
    hr = wv13->lpVtbl->get_Profile(wv13, &profile);
    wv13->lpVtbl->Release(wv13);
    if (FAILED(hr) || !profile) {
        Wh_Log(L"ICoreWebView2_13::get_Profile failed (hr=0x%08X)", static_cast<unsigned int>(hr));
        return;
    }

    LPWSTR profilePathRaw = nullptr;
    profile->lpVtbl->get_ProfilePath(profile, &profilePathRaw);
    std::wstring profilePath = TakeCoTaskString(profilePathRaw);
    std::wstring profileKey = profilePath.empty() ? L"<default>" : NormalizePathKey(profilePath);

    {
        std::lock_guard<std::mutex> lock(g_profileMutex);
        if (!g_syncedProfiles.insert(profileKey).second) {
            profile->lpVtbl->Release(profile);
            return;
        }
    }

    wv2::ICoreWebView2Profile7* profile7 = nullptr;
    hr = profile->lpVtbl->QueryInterface(profile, wv2::IID_ICoreWebView2Profile7, reinterpret_cast<void**>(&profile7));
    profile->lpVtbl->Release(profile);
    if (FAILED(hr) || !profile7) {
        Wh_Log(L"QueryInterface(ICoreWebView2Profile7) failed (hr=0x%08X)", static_cast<unsigned int>(hr));
        return;
    }

    auto session = std::make_shared<SyncSession>();
    session->profile7 = profile7;
    session->settings = prepared.settings;
    session->stateFile = prepared.stateFile;
    session->activeExtensions = prepared.activeExtensions;
    session->previousState = LoadInstalledState(session->stateFile);

    Wh_Log(L"Syncing WebView2 profile (%s): %zu active extension(s) discovered",
           profilePath.empty() ? L"<default>" : profilePath.c_str(),
           session->activeExtensions.size());

    auto* getHandler = new GetExtensionsHandler(session);
    hr = profile7->lpVtbl->GetBrowserExtensions(profile7, &getHandler->iface);
    getHandler->iface.lpVtbl->Release(&getHandler->iface);
    if (FAILED(hr)) {
        Wh_Log(L"GetBrowserExtensions call failed immediately (hr=0x%08X)", static_cast<unsigned int>(hr));
        session->StartAdds();
    }
}

static void ScheduleProfileSync(HWND hostHwnd, wv2::ICoreWebView2* webView) {
    if (!webView || g_unloading.load(std::memory_order_acquire)) {
        return;
    }
    HWND notifyHwnd = hostHwnd ? hostHwnd : EnsureUiThreadCleanupWindow();
    std::optional<PreparedExtensions> ready;
    {
        std::lock_guard<std::mutex> lock(g_prepareMutex);
        if (g_preparedExtensions.has_value()) {
            ready = g_preparedExtensions;
        } else if (notifyHwnd) {
            webView->lpVtbl->AddRef(webView);
            g_pendingSyncs.push_back(PendingProfileSync{GetCurrentThreadId(), notifyHwnd, webView});
            return;
        }
    }
    if (ready.has_value()) {
        SyncProfileExtensions(webView, *ready);
    } else {
        // Fallback if no notification window could be created: run discovery synchronously so sync is never dropped.
        Wh_Log(L"No notification window available for deferred sync; preparing extensions inline");
        PreparedExtensions inlinePrepared = DiscoverAndPrepareExtensions(SnapshotSettings());
        SyncProfileExtensions(webView, inlinePrepared);
    }
}

// ============================================================================
// Context Menu Switcher (Paprika <-> Edge + Extensions Submenu) & Accelerator
// ============================================================================

struct CustomItemSelectedHandler {
    wv2::ICoreWebView2CustomItemSelectedEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    LoadedExtensionEntry ext;
    bool openFolder = false;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2CustomItemSelectedEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2CustomItemSelectedEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2CustomItemSelectedEventHandler* self) {
        auto* h = reinterpret_cast<CustomItemSelectedHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2CustomItemSelectedEventHandler* self) {
        auto* h = reinterpret_cast<CustomItemSelectedHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2CustomItemSelectedEventHandler* self,
                                            wv2::ICoreWebView2ContextMenuItem* /*sender*/,
                                            IUnknown* /*args*/) {
        if (g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        auto* h = reinterpret_cast<CustomItemSelectedHandler*>(self);
        if (h->openFolder) {
            OpenExtensionsFolderInExplorer();
        } else {
            OpenExtensionInNewWindow(h->ext);
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2CustomItemSelectedEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit CustomItemSelectedHandler(LoadedExtensionEntry entry)
        : iface{&kVtbl}, ext(std::move(entry)), openFolder(false) {}

    explicit CustomItemSelectedHandler(bool folderAction)
        : iface{&kVtbl}, openFolder(folderAction) {}
};

static void PopulateExtensionsSubmenu(wv2::ICoreWebView2ContextMenuRequestedEventArgs* args) {
    DWORD tid = GetCurrentThreadId();
    EnsureUiThreadCleanupWindow();
    ClearCustomMenuItemRegistrationsOnUiThread(tid);

    wv2::ICoreWebView2Environment9* env9 = GetCachedEnvironment9AddRef();
    if (!env9) {
        Wh_Log(L"Cannot build Extensions submenu: ICoreWebView2Environment9 not cached");
        return;
    }

    wv2::ICoreWebView2ContextMenuItemCollection* menuItems = nullptr;
    if (FAILED(args->lpVtbl->get_MenuItems(args, &menuItems)) || !menuItems) {
        env9->lpVtbl->Release(env9);
        return;
    }

    wv2::ICoreWebView2ContextMenuItem* extSubmenu = nullptr;
    HRESULT hr = env9->lpVtbl->CreateContextMenuItem(
        env9, L"Extensions", nullptr, wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_SUBMENU, &extSubmenu);
    if (FAILED(hr) || !extSubmenu) {
        Wh_Log(L"CreateContextMenuItem(Extensions submenu) failed (hr=0x%08X)", static_cast<unsigned int>(hr));
        menuItems->lpVtbl->Release(menuItems);
        env9->lpVtbl->Release(env9);
        return;
    }

    wv2::ICoreWebView2ContextMenuItemCollection* children = nullptr;
    if (SUCCEEDED(extSubmenu->lpVtbl->get_Children(extSubmenu, &children)) && children) {
        UINT32 childIdx = 0;
        std::vector<LoadedExtensionEntry> extensions = SnapshotMenuExtensions();

        auto trackMenuItem = [&](wv2::ICoreWebView2ContextMenuItem* item, wv2::EventRegistrationToken tok) {
            item->lpVtbl->AddRef(item);
            std::lock_guard<std::mutex> lock(g_runtimeMutex);
            g_customMenuItemRegistrations.push_back(CustomMenuItemRegistration{tid, item, tok});
        };

        if (extensions.empty()) {
            wv2::ICoreWebView2ContextMenuItem* emptyItem = nullptr;
            if (SUCCEEDED(env9->lpVtbl->CreateContextMenuItem(
                    env9, L"(No extension pages available)", nullptr,
                    wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_COMMAND, &emptyItem)) &&
                emptyItem) {
                emptyItem->lpVtbl->put_IsEnabled(emptyItem, FALSE);
                children->lpVtbl->InsertValueAtIndex(children, childIdx++, emptyItem);
                emptyItem->lpVtbl->Release(emptyItem);
            }
        } else {
            for (const auto& ext : extensions) {
                wv2::ICoreWebView2ContextMenuItem* extItem = nullptr;
                if (SUCCEEDED(env9->lpVtbl->CreateContextMenuItem(
                        env9, ext.name.c_str(), nullptr,
                        wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_COMMAND, &extItem)) &&
                    extItem) {
                    auto* selHandler = new CustomItemSelectedHandler(ext);
                    wv2::EventRegistrationToken tok{};
                    if (SUCCEEDED(extItem->lpVtbl->add_CustomItemSelected(extItem, &selHandler->iface, &tok))) {
                        trackMenuItem(extItem, tok);
                    }
                    selHandler->iface.lpVtbl->Release(&selHandler->iface);
                    children->lpVtbl->InsertValueAtIndex(children, childIdx++, extItem);
                    extItem->lpVtbl->Release(extItem);
                }
            }
        }

        wv2::ICoreWebView2ContextMenuItem* subSep = nullptr;
        if (SUCCEEDED(env9->lpVtbl->CreateContextMenuItem(
                env9, L"", nullptr, wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_SEPARATOR, &subSep)) &&
            subSep) {
            children->lpVtbl->InsertValueAtIndex(children, childIdx++, subSep);
            subSep->lpVtbl->Release(subSep);
        }

        wv2::ICoreWebView2ContextMenuItem* openFolderItem = nullptr;
        if (SUCCEEDED(env9->lpVtbl->CreateContextMenuItem(
                env9, L"Open Extensions Folder...", nullptr,
                wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_COMMAND, &openFolderItem)) &&
            openFolderItem) {
            auto* folderHandler = new CustomItemSelectedHandler(true);
            wv2::EventRegistrationToken tok{};
            if (SUCCEEDED(openFolderItem->lpVtbl->add_CustomItemSelected(openFolderItem, &folderHandler->iface, &tok))) {
                trackMenuItem(openFolderItem, tok);
            }
            folderHandler->iface.lpVtbl->Release(&folderHandler->iface);
            children->lpVtbl->InsertValueAtIndex(children, childIdx++, openFolderItem);
            openFolderItem->lpVtbl->Release(openFolderItem);
        }

        children->lpVtbl->Release(children);
    }

    UINT32 count = 0;
    menuItems->lpVtbl->get_Count(menuItems, &count);

    wv2::ICoreWebView2ContextMenuItem* topSep = nullptr;
    if (SUCCEEDED(env9->lpVtbl->CreateContextMenuItem(
            env9, L"", nullptr, wv2::COREWEBVIEW2_CONTEXT_MENU_ITEM_KIND_SEPARATOR, &topSep)) &&
        topSep) {
        menuItems->lpVtbl->InsertValueAtIndex(menuItems, count++, topSep);
        topSep->lpVtbl->Release(topSep);
    }
    menuItems->lpVtbl->InsertValueAtIndex(menuItems, count, extSubmenu);

    extSubmenu->lpVtbl->Release(extSubmenu);
    menuItems->lpVtbl->Release(menuItems);
    env9->lpVtbl->Release(env9);
}

struct ContextMenuRequestedProxy {
    wv2::ICoreWebView2ContextMenuRequestedEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2ContextMenuRequestedEventHandler* orig = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2ContextMenuRequestedEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2ContextMenuRequestedEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2ContextMenuRequestedEventHandler* self) {
        auto* p = reinterpret_cast<ContextMenuRequestedProxy*>(self);
        return p->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2ContextMenuRequestedEventHandler* self) {
        auto* p = reinterpret_cast<ContextMenuRequestedProxy*>(self);
        ULONG r = p->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (p->orig) {
                p->orig->lpVtbl->Release(p->orig);
            }
            delete p;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2ContextMenuRequestedEventHandler* self,
                                            wv2::ICoreWebView2* sender,
                                            wv2::ICoreWebView2ContextMenuRequestedEventArgs* args) {
        auto* p = reinterpret_cast<ContextMenuRequestedProxy*>(self);
        if (g_unloading.load(std::memory_order_acquire)) {
            return p->orig ? p->orig->lpVtbl->Invoke(p->orig, sender, args) : S_OK;
        }

        bool shiftHeld = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
        bool useEdgeMenu = SnapshotSettings().defaultEdgeMenu ^ shiftHeld;
        if (!useEdgeMenu) {
            return p->orig ? p->orig->lpVtbl->Invoke(p->orig, sender, args) : S_OK;
        }

        if (args) {
            args->lpVtbl->put_Handled(args, FALSE);
            PopulateExtensionsSubmenu(args);
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2ContextMenuRequestedEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit ContextMenuRequestedProxy(wv2::ICoreWebView2ContextMenuRequestedEventHandler* o)
        : iface{&kVtbl}, orig(o) {
        if (orig) {
            orig->lpVtbl->AddRef(orig);
        }
    }
};

using AddContextMenuRequested_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2_11*,
    wv2::ICoreWebView2ContextMenuRequestedEventHandler*,
    wv2::EventRegistrationToken*);
static AddContextMenuRequested_t AddContextMenuRequested_Original = nullptr;

using RemoveContextMenuRequested_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2_11*,
    wv2::EventRegistrationToken);
static RemoveContextMenuRequested_t RemoveContextMenuRequested_Original = nullptr;

static HRESULT STDMETHODCALLTYPE AddContextMenuRequested_Hook(
    wv2::ICoreWebView2_11* self,
    wv2::ICoreWebView2ContextMenuRequestedEventHandler* eventHandler,
    wv2::EventRegistrationToken* token) {
    if (!eventHandler || g_unloading.load(std::memory_order_acquire)) {
        return AddContextMenuRequested_Original(self, eventHandler, token);
    }
    auto* proxy = new ContextMenuRequestedProxy(eventHandler);
    wv2::EventRegistrationToken localToken{};
    wv2::EventRegistrationToken* outToken = token ? token : &localToken;
    HRESULT hr = AddContextMenuRequested_Original(self, &proxy->iface, outToken);
    proxy->iface.lpVtbl->Release(&proxy->iface);

    if (SUCCEEDED(hr)) {
        EnsureUiThreadCleanupWindow();
        self->lpVtbl->AddRef(self);
        eventHandler->lpVtbl->AddRef(eventHandler);
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        g_menuRegistrations.push_back(ContextMenuRegistration{
            GetCurrentThreadId(), self, *outToken, eventHandler});
    }
    Wh_Log(L"Wrapped Paprika ICoreWebView2_11::add_ContextMenuRequested handler (hr=0x%08X)",
           static_cast<unsigned int>(hr));
    return hr;
}

static HRESULT STDMETHODCALLTYPE RemoveContextMenuRequested_Hook(
    wv2::ICoreWebView2_11* self,
    wv2::EventRegistrationToken token) {
    ContextMenuRegistration removed{};
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_menuRegistrations.begin(); it != g_menuRegistrations.end(); ++it) {
            if (it->webView11 == self && it->proxyToken.value == token.value) {
                removed = *it;
                g_menuRegistrations.erase(it);
                found = true;
                break;
            }
        }
    }
    HRESULT hr = RemoveContextMenuRequested_Original(self, token);
    if (found) {
        if (removed.paprikaHandler) {
            removed.paprikaHandler->lpVtbl->Release(removed.paprikaHandler);
        }
        if (removed.webView11) {
            removed.webView11->lpVtbl->Release(removed.webView11);
        }
    }
    return hr;
}

struct NavigationStartingHandler {
    wv2::ICoreWebView2NavigationStartingEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2NavigationStartingEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2NavigationStartingEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2NavigationStartingEventHandler* self) {
        auto* h = reinterpret_cast<NavigationStartingHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2NavigationStartingEventHandler* self) {
        auto* h = reinterpret_cast<NavigationStartingHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2NavigationStartingEventHandler* /*self*/,
                                            wv2::ICoreWebView2* /*sender*/,
                                            wv2::ICoreWebView2NavigationStartingEventArgs* args) {
        if (!args || g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        LPWSTR uriRaw = nullptr;
        args->lpVtbl->get_Uri(args, &uriRaw);
        std::wstring uri = TakeCoTaskString(uriRaw);

        // Leave redirected extension:// pages (e.g., a content blocker's "page blocked" page) in place.
        BOOL isRedirected = FALSE;
        args->lpVtbl->get_IsRedirected(args, &isRedirected);
        if (!isRedirected && IsExtensionSchemeUri(uri)) {
            args->lpVtbl->put_Cancel(args, TRUE);
            Wh_Log(L"Redirected built-in extension navigation to popup window: %s", uri.c_str());
            OpenUrlInNewExtensionWindow(FindExtensionNameByUri(uri), uri);
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2NavigationStartingEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    NavigationStartingHandler() : iface{&kVtbl} {}
};

struct NewWindowRequestedProxy {
    wv2::ICoreWebView2NewWindowRequestedEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2NewWindowRequestedEventHandler* orig = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2NewWindowRequestedEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2NewWindowRequestedEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2NewWindowRequestedEventHandler* self) {
        auto* p = reinterpret_cast<NewWindowRequestedProxy*>(self);
        return p->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2NewWindowRequestedEventHandler* self) {
        auto* p = reinterpret_cast<NewWindowRequestedProxy*>(self);
        ULONG r = p->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (p->orig) {
                p->orig->lpVtbl->Release(p->orig);
            }
            delete p;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2NewWindowRequestedEventHandler* self,
                                            wv2::ICoreWebView2* sender,
                                            wv2::ICoreWebView2NewWindowRequestedEventArgs* args) {
        auto* p = reinterpret_cast<NewWindowRequestedProxy*>(self);
        if (!args || g_unloading.load(std::memory_order_acquire)) {
            return p->orig ? p->orig->lpVtbl->Invoke(p->orig, sender, args) : S_OK;
        }

        LPWSTR uriRaw = nullptr;
        args->lpVtbl->get_Uri(args, &uriRaw);
        std::wstring uri = TakeCoTaskString(uriRaw);

        BOOL isUserInitiated = TRUE;
        args->lpVtbl->get_IsUserInitiated(args, &isUserInitiated);

        uint64_t lastAdd = g_lastExtensionAddedTickMs.load(std::memory_order_acquire);
        bool withinWindow = !isUserInitiated && lastAdd != 0 && (GetTickCount64() - lastAdd) < 15000ULL && !uri.empty();

        if (IsExtensionSchemeUri(uri) || (withinWindow && TryConsumeOnboardingPopupBudget())) {
            args->lpVtbl->put_Handled(args, TRUE);
            Wh_Log(L"Opened extension/onboarding NewWindowRequested in popup window: %s", uri.c_str());
            OpenUrlInNewExtensionWindow(FindExtensionNameByUri(uri), uri);
            return S_OK;
        }

        return p->orig ? p->orig->lpVtbl->Invoke(p->orig, sender, args) : S_OK;
    }

    static constexpr wv2::ICoreWebView2NewWindowRequestedEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit NewWindowRequestedProxy(wv2::ICoreWebView2NewWindowRequestedEventHandler* o)
        : iface{&kVtbl}, orig(o) {
        if (orig) {
            orig->lpVtbl->AddRef(orig);
        }
    }
};

using AddNewWindowRequested_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2*,
    wv2::ICoreWebView2NewWindowRequestedEventHandler*,
    wv2::EventRegistrationToken*);
static AddNewWindowRequested_t AddNewWindowRequested_Original = nullptr;

using RemoveNewWindowRequested_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2*,
    wv2::EventRegistrationToken);
static RemoveNewWindowRequested_t RemoveNewWindowRequested_Original = nullptr;

static HRESULT STDMETHODCALLTYPE AddNewWindowRequested_Hook(
    wv2::ICoreWebView2* self,
    wv2::ICoreWebView2NewWindowRequestedEventHandler* eventHandler,
    wv2::EventRegistrationToken* token) {
    if (!eventHandler || g_unloading.load(std::memory_order_acquire)) {
        return AddNewWindowRequested_Original(self, eventHandler, token);
    }
    auto* proxy = new NewWindowRequestedProxy(eventHandler);
    wv2::EventRegistrationToken localToken{};
    wv2::EventRegistrationToken* outToken = token ? token : &localToken;
    HRESULT hr = AddNewWindowRequested_Original(self, &proxy->iface, outToken);
    proxy->iface.lpVtbl->Release(&proxy->iface);

    if (SUCCEEDED(hr)) {
        EnsureUiThreadCleanupWindow();
        self->lpVtbl->AddRef(self);
        eventHandler->lpVtbl->AddRef(eventHandler);
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        g_newWindowRegistrations.push_back(NewWindowRegistration{
            GetCurrentThreadId(), self, *outToken, eventHandler});
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE RemoveNewWindowRequested_Hook(
    wv2::ICoreWebView2* self,
    wv2::EventRegistrationToken token) {
    NewWindowRegistration removed{};
    bool found = false;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (auto it = g_newWindowRegistrations.begin(); it != g_newWindowRegistrations.end(); ++it) {
            if (it->webView == self && it->proxyToken.value == token.value) {
                removed = *it;
                g_newWindowRegistrations.erase(it);
                found = true;
                break;
            }
        }
    }
    HRESULT hr = RemoveNewWindowRequested_Original(self, token);
    if (found) {
        if (removed.paprikaHandler) {
            removed.paprikaHandler->lpVtbl->Release(removed.paprikaHandler);
        }
        if (removed.webView) {
            removed.webView->lpVtbl->Release(removed.webView);
        }
    }
    return hr;
}

static void HookWebViewEvents(wv2::ICoreWebView2* webView) {
    if (!webView || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    auto addNewWinFn = webView->lpVtbl->add_NewWindowRequested;
    auto removeNewWinFn = webView->lpVtbl->remove_NewWindowRequested;

    decltype(wv2::ICoreWebView2_11Vtbl::add_ContextMenuRequested) addCtxFn = nullptr;
    decltype(wv2::ICoreWebView2_11Vtbl::remove_ContextMenuRequested) removeCtxFn = nullptr;
    wv2::ICoreWebView2_11* wv11 = nullptr;
    if (SUCCEEDED(webView->lpVtbl->QueryInterface(webView, wv2::IID_ICoreWebView2_11,
                                                  reinterpret_cast<void**>(&wv11))) &&
        wv11) {
        addCtxFn = wv11->lpVtbl->add_ContextMenuRequested;
        removeCtxFn = wv11->lpVtbl->remove_ContextMenuRequested;
        wv11->lpVtbl->Release(wv11);
    }

    std::lock_guard<std::mutex> lock(g_hookMutex);
    bool addedAny = false;
    if (addCtxFn && g_hookedVtableTargets.insert(reinterpret_cast<void*>(addCtxFn)).second) {
        if (WindhawkUtils::SetFunctionHook(addCtxFn, AddContextMenuRequested_Hook, &AddContextMenuRequested_Original)) {
            Wh_Log(L"Hooked ICoreWebView2_11::add_ContextMenuRequested at %p", reinterpret_cast<void*>(addCtxFn));
            addedAny = true;
        }
    }
    if (removeCtxFn && g_hookedVtableTargets.insert(reinterpret_cast<void*>(removeCtxFn)).second) {
        if (WindhawkUtils::SetFunctionHook(removeCtxFn, RemoveContextMenuRequested_Hook, &RemoveContextMenuRequested_Original)) {
            Wh_Log(L"Hooked ICoreWebView2_11::remove_ContextMenuRequested at %p", reinterpret_cast<void*>(removeCtxFn));
            addedAny = true;
        }
    }
    if (addNewWinFn && g_hookedVtableTargets.insert(reinterpret_cast<void*>(addNewWinFn)).second) {
        if (WindhawkUtils::SetFunctionHook(addNewWinFn, AddNewWindowRequested_Hook, &AddNewWindowRequested_Original)) {
            Wh_Log(L"Hooked ICoreWebView2::add_NewWindowRequested at %p", reinterpret_cast<void*>(addNewWinFn));
            addedAny = true;
        }
    }
    if (removeNewWinFn && g_hookedVtableTargets.insert(reinterpret_cast<void*>(removeNewWinFn)).second) {
        if (WindhawkUtils::SetFunctionHook(removeNewWinFn, RemoveNewWindowRequested_Hook, &RemoveNewWindowRequested_Original)) {
            Wh_Log(L"Hooked ICoreWebView2::remove_NewWindowRequested at %p", reinterpret_cast<void*>(removeNewWinFn));
            addedAny = true;
        }
    }
    if (addedAny) {
        Wh_ApplyHookOperations();
    }
}

struct AcceleratorKeyPressedHandler {
    wv2::ICoreWebView2AcceleratorKeyPressedEventHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2AcceleratorKeyPressedEventHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2AcceleratorKeyPressedEventHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2AcceleratorKeyPressedEventHandler* self) {
        auto* h = reinterpret_cast<AcceleratorKeyPressedHandler*>(self);
        return h->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2AcceleratorKeyPressedEventHandler* self) {
        auto* h = reinterpret_cast<AcceleratorKeyPressedHandler*>(self);
        ULONG r = h->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            delete h;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2AcceleratorKeyPressedEventHandler* /*self*/,
                                            wv2::ICoreWebView2Controller* sender,
                                            wv2::ICoreWebView2AcceleratorKeyPressedEventArgs* args) {
        if (!args || g_unloading.load(std::memory_order_acquire)) {
            return S_OK;
        }
        wv2::COREWEBVIEW2_KEY_EVENT_KIND kind = wv2::COREWEBVIEW2_KEY_EVENT_KIND_KEY_UP;
        UINT vk = 0;
        args->lpVtbl->get_KeyEventKind(args, &kind);
        args->lpVtbl->get_VirtualKey(args, &vk);

        if (kind == wv2::COREWEBVIEW2_KEY_EVENT_KIND_KEY_DOWN && vk == 'E') {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            bool alt = (GetKeyState(VK_MENU) & 0x8000) != 0;
            if (ctrl && shift && !alt && sender) {
                HWND parentHwnd = nullptr;
                sender->lpVtbl->get_ParentWindow(sender, &parentHwnd);
                HWND hostHwnd = EnsureSubclassPaprikaWindow(parentHwnd);
                if (hostHwnd && g_showPopupMsg != 0) {
                    args->lpVtbl->put_Handled(args, TRUE);
                    PostMessageW(hostHwnd, g_showPopupMsg, 0, 0);
                }
            }
        }
        return S_OK;
    }

    static constexpr wv2::ICoreWebView2AcceleratorKeyPressedEventHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    AcceleratorKeyPressedHandler() : iface{&kVtbl} {}
};

static void OnControllerReady(wv2::ICoreWebView2Controller* controller) {
    if (!controller || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    EnsureUiThreadCleanupWindow();

    HWND parentHwnd = nullptr;
    controller->lpVtbl->get_ParentWindow(controller, &parentHwnd);
    HWND hostHwnd = EnsureSubclassPaprikaWindow(parentHwnd);

    auto* accelHandler = new AcceleratorKeyPressedHandler();
    wv2::EventRegistrationToken tok{};
    HRESULT accelHr = controller->lpVtbl->add_AcceleratorKeyPressed(controller, &accelHandler->iface, &tok);
    accelHandler->iface.lpVtbl->Release(&accelHandler->iface);
    if (SUCCEEDED(accelHr)) {
        controller->lpVtbl->AddRef(controller);
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        g_accelRegistrations.push_back(AccelRegistration{GetCurrentThreadId(), hostHwnd, controller, tok});
    }

    wv2::ICoreWebView2* webView = nullptr;
    if (SUCCEEDED(controller->lpVtbl->get_CoreWebView2(controller, &webView)) && webView) {
        auto* navHandler = new NavigationStartingHandler();
        wv2::EventRegistrationToken navTok{};
        HRESULT navHr = webView->lpVtbl->add_NavigationStarting(webView, &navHandler->iface, &navTok);
        navHandler->iface.lpVtbl->Release(&navHandler->iface);
        if (SUCCEEDED(navHr)) {
            webView->lpVtbl->AddRef(webView);
            std::lock_guard<std::mutex> lock(g_runtimeMutex);
            g_navStartingRegistrations.push_back(NavStartingRegistration{
                GetCurrentThreadId(), hostHwnd, webView, navTok});
        }

        HookWebViewEvents(webView);
        ScheduleProfileSync(hostHwnd, webView);
        webView->lpVtbl->Release(webView);
    }
}

// ============================================================================
// Controller & Environment Completion Wrappers + Vtable Hooks
// ============================================================================

struct ControllerCompletedHandlerWrapper {
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* orig = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self) {
        auto* w = reinterpret_cast<ControllerCompletedHandlerWrapper*>(self);
        return w->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self) {
        auto* w = reinterpret_cast<ControllerCompletedHandlerWrapper*>(self);
        ULONG r = w->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (w->orig) {
                w->orig->lpVtbl->Release(w->orig);
            }
            delete w;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* self,
                                            HRESULT errorCode,
                                            wv2::ICoreWebView2Controller* controller) {
        auto* w = reinterpret_cast<ControllerCompletedHandlerWrapper*>(self);
        if (!g_unloading.load(std::memory_order_acquire) && SUCCEEDED(errorCode) && controller) {
            OnControllerReady(controller);
        }
        return w->orig ? w->orig->lpVtbl->Invoke(w->orig, errorCode, controller) : S_OK;
    }

    static constexpr wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit ControllerCompletedHandlerWrapper(wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* o)
        : iface{&kVtbl}, orig(o) {
        if (orig) {
            orig->lpVtbl->AddRef(orig);
        }
    }
};

struct CompositionControllerCompletedHandlerWrapper {
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* orig = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(
        wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* self,
        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(
        wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* self) {
        auto* w = reinterpret_cast<CompositionControllerCompletedHandlerWrapper*>(self);
        return w->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(
        wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* self) {
        auto* w = reinterpret_cast<CompositionControllerCompletedHandlerWrapper*>(self);
        ULONG r = w->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (w->orig) {
                w->orig->lpVtbl->Release(w->orig);
            }
            delete w;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(
        wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* self,
        HRESULT errorCode,
        wv2::ICoreWebView2CompositionController* compController) {
        auto* w = reinterpret_cast<CompositionControllerCompletedHandlerWrapper*>(self);
        if (!g_unloading.load(std::memory_order_acquire) && SUCCEEDED(errorCode) && compController) {
            wv2::ICoreWebView2Controller* controller = nullptr;
            if (SUCCEEDED(compController->lpVtbl->QueryInterface(
                    compController, wv2::IID_ICoreWebView2Controller, reinterpret_cast<void**>(&controller))) &&
                controller) {
                OnControllerReady(controller);
                controller->lpVtbl->Release(controller);
            }
        }
        return w->orig ? w->orig->lpVtbl->Invoke(w->orig, errorCode, compController) : S_OK;
    }

    static constexpr wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit CompositionControllerCompletedHandlerWrapper(
        wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* o)
        : iface{&kVtbl}, orig(o) {
        if (orig) {
            orig->lpVtbl->AddRef(orig);
        }
    }
};

using CreateCompositionController_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2Environment3*,
    HWND,
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
static CreateCompositionController_t CreateCompositionController_Original = nullptr;

using CreateControllerWithOptions_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2Environment10*,
    HWND,
    wv2::ICoreWebView2ControllerOptions*,
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*);
static CreateControllerWithOptions_t CreateControllerWithOptions_Original = nullptr;

using CreateCompositionControllerWithOptions_t = HRESULT(STDMETHODCALLTYPE*)(
    wv2::ICoreWebView2Environment10*,
    HWND,
    wv2::ICoreWebView2ControllerOptions*,
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler*);
static CreateCompositionControllerWithOptions_t CreateCompositionControllerWithOptions_Original = nullptr;

static HRESULT STDMETHODCALLTYPE CreateController_Hook(
    wv2::ICoreWebView2Environment* self,
    HWND parentWindow,
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* handler) {
    if (IsExtensionPopupWindow(parentWindow)) {
        return CreateController_Original(self, parentWindow, handler);
    }
    EnsureSubclassPaprikaWindow(parentWindow);
    auto* wrapped = new ControllerCompletedHandlerWrapper(handler);
    HRESULT hr = CreateController_Original(self, parentWindow, &wrapped->iface);
    wrapped->iface.lpVtbl->Release(&wrapped->iface);
    return hr;
}

static HRESULT STDMETHODCALLTYPE CreateCompositionController_Hook(
    wv2::ICoreWebView2Environment3* self,
    HWND parentWindow,
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* handler) {
    if (IsExtensionPopupWindow(parentWindow)) {
        return CreateCompositionController_Original(self, parentWindow, handler);
    }
    EnsureSubclassPaprikaWindow(parentWindow);
    auto* wrapped = new CompositionControllerCompletedHandlerWrapper(handler);
    HRESULT hr = CreateCompositionController_Original(self, parentWindow, &wrapped->iface);
    wrapped->iface.lpVtbl->Release(&wrapped->iface);
    return hr;
}

static HRESULT STDMETHODCALLTYPE CreateControllerWithOptions_Hook(
    wv2::ICoreWebView2Environment10* self,
    HWND parentWindow,
    wv2::ICoreWebView2ControllerOptions* options,
    wv2::ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* handler) {
    if (IsExtensionPopupWindow(parentWindow)) {
        return CreateControllerWithOptions_Original(self, parentWindow, options, handler);
    }
    EnsureSubclassPaprikaWindow(parentWindow);
    auto* wrapped = new ControllerCompletedHandlerWrapper(handler);
    HRESULT hr = CreateControllerWithOptions_Original(self, parentWindow, options, &wrapped->iface);
    wrapped->iface.lpVtbl->Release(&wrapped->iface);
    return hr;
}

static HRESULT STDMETHODCALLTYPE CreateCompositionControllerWithOptions_Hook(
    wv2::ICoreWebView2Environment10* self,
    HWND parentWindow,
    wv2::ICoreWebView2ControllerOptions* options,
    wv2::ICoreWebView2CreateCoreWebView2CompositionControllerCompletedHandler* handler) {
    if (IsExtensionPopupWindow(parentWindow)) {
        return CreateCompositionControllerWithOptions_Original(self, parentWindow, options, handler);
    }
    EnsureSubclassPaprikaWindow(parentWindow);
    auto* wrapped = new CompositionControllerCompletedHandlerWrapper(handler);
    HRESULT hr = CreateCompositionControllerWithOptions_Original(self, parentWindow, options, &wrapped->iface);
    wrapped->iface.lpVtbl->Release(&wrapped->iface);
    return hr;
}

static void HookEnvironmentControllerMethods(wv2::ICoreWebView2Environment* env) {
    if (!env || g_unloading.load(std::memory_order_acquire)) {
        return;
    }

    std::lock_guard<std::mutex> lock(g_hookMutex);
    bool addedAny = false;

    auto tryHook = [&]<typename Fn>(Fn targetFn, Fn hookFn, Fn* origFn, const wchar_t* label) {
        if (!targetFn || !g_hookedVtableTargets.insert(reinterpret_cast<void*>(targetFn)).second) {
            return;
        }
        if (WindhawkUtils::SetFunctionHook(targetFn, hookFn, origFn)) {
            Wh_Log(L"Hooked %s at %p", label, reinterpret_cast<void*>(targetFn));
            addedAny = true;
        } else {
            Wh_Log(L"Failed to hook %s at %p", label, reinterpret_cast<void*>(targetFn));
        }
    };

    tryHook(env->lpVtbl->CreateCoreWebView2Controller,
            CreateController_Hook,
            &CreateController_Original,
            L"ICoreWebView2Environment::CreateCoreWebView2Controller");

    wv2::ICoreWebView2Environment3* env3 = nullptr;
    if (SUCCEEDED(env->lpVtbl->QueryInterface(env, wv2::IID_ICoreWebView2Environment3,
                                              reinterpret_cast<void**>(&env3))) &&
        env3) {
        tryHook(env3->lpVtbl->CreateCoreWebView2CompositionController,
                CreateCompositionController_Hook,
                &CreateCompositionController_Original,
                L"ICoreWebView2Environment3::CreateCoreWebView2CompositionController");
        env3->lpVtbl->Release(env3);
    }

    wv2::ICoreWebView2Environment10* env10 = nullptr;
    if (SUCCEEDED(env->lpVtbl->QueryInterface(env, wv2::IID_ICoreWebView2Environment10,
                                              reinterpret_cast<void**>(&env10))) &&
        env10) {
        tryHook(env10->lpVtbl->CreateCoreWebView2ControllerWithOptions,
                CreateControllerWithOptions_Hook,
                &CreateControllerWithOptions_Original,
                L"ICoreWebView2Environment10::CreateCoreWebView2ControllerWithOptions");
        tryHook(env10->lpVtbl->CreateCoreWebView2CompositionControllerWithOptions,
                CreateCompositionControllerWithOptions_Hook,
                &CreateCompositionControllerWithOptions_Original,
                L"ICoreWebView2Environment10::CreateCoreWebView2CompositionControllerWithOptions");
        env10->lpVtbl->Release(env10);
    }

    if (addedAny) {
        Wh_ApplyHookOperations();
    }
}

struct EnvironmentCompletedHandlerWrapper {
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler iface;
    std::atomic<ULONG> refCount{1};
    ComObjectLifeCounter lifeCounter;
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* orig = nullptr;

    static HRESULT STDMETHODCALLTYPE QI(wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* self,
                                        REFIID riid, void** ppv) {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (IsEqualIID(riid, wv2::IID_IUnknownLocal) ||
            IsEqualIID(riid, wv2::IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler)) {
            *ppv = self;
            AddRef(self);
            return S_OK;
        }
        return E_NOINTERFACE;
    }
    static ULONG STDMETHODCALLTYPE AddRef(wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* self) {
        auto* w = reinterpret_cast<EnvironmentCompletedHandlerWrapper*>(self);
        return w->refCount.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    static ULONG STDMETHODCALLTYPE Release(wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* self) {
        auto* w = reinterpret_cast<EnvironmentCompletedHandlerWrapper*>(self);
        ULONG r = w->refCount.fetch_sub(1, std::memory_order_acq_rel) - 1;
        if (r == 0) {
            if (w->orig) {
                w->orig->lpVtbl->Release(w->orig);
            }
            delete w;
        }
        return r;
    }
    static HRESULT STDMETHODCALLTYPE Invoke(wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* self,
                                            HRESULT errorCode,
                                            wv2::ICoreWebView2Environment* createdEnvironment) {
        auto* w = reinterpret_cast<EnvironmentCompletedHandlerWrapper*>(self);
        if (!g_unloading.load(std::memory_order_acquire) && SUCCEEDED(errorCode) && createdEnvironment) {
            SetCachedEnvironment(createdEnvironment);
            HookEnvironmentControllerMethods(createdEnvironment);
        } else if (FAILED(errorCode)) {
            Wh_Log(L"CreateCoreWebView2Environment completed with hr=0x%08X", static_cast<unsigned int>(errorCode));
        }
        return w->orig ? w->orig->lpVtbl->Invoke(w->orig, errorCode, createdEnvironment) : S_OK;
    }

    static constexpr wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl kVtbl = {
        QI, AddRef, Release, Invoke};

    explicit EnvironmentCompletedHandlerWrapper(wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* o)
        : iface{&kVtbl}, orig(o) {
        if (orig) {
            orig->lpVtbl->AddRef(orig);
        }
    }
};

// ============================================================================
// WebView2Loader.dll & LoadLibraryExW Hooks
// ============================================================================

using CreateCoreWebView2EnvironmentWithOptions_t = HRESULT(STDAPICALLTYPE*)(
    PCWSTR,
    PCWSTR,
    wv2::ICoreWebView2EnvironmentOptions*,
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
static CreateCoreWebView2EnvironmentWithOptions_t CreateCoreWebView2EnvironmentWithOptions_Original = nullptr;

using CreateCoreWebView2Environment_t = HRESULT(STDAPICALLTYPE*)(
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
static CreateCoreWebView2Environment_t CreateCoreWebView2Environment_Original = nullptr;

static HRESULT STDAPICALLTYPE CreateCoreWebView2EnvironmentWithOptions_Hook(
    PCWSTR browserExecutableFolder,
    PCWSTR userDataFolder,
    wv2::ICoreWebView2EnvironmentOptions* environmentOptions,
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* environmentCreatedHandler) {
    ModSettings settings = SnapshotSettings();
    wv2::ICoreWebView2EnvironmentOptions* effectiveOptions = environmentOptions;
    wv2::ICoreWebView2EnvironmentOptions* ownedOptions = nullptr;

    if (environmentOptions) {
        // Prefer configuring Paprika's own options object directly via QI(Options6) so
        // WebView2 does not retain a mod-owned COM options wrapper across DLL unload.
        wv2::ICoreWebView2EnvironmentOptions6* opts6 = nullptr;
        HRESULT qiHr = environmentOptions->lpVtbl->QueryInterface(
            environmentOptions, wv2::IID_ICoreWebView2EnvironmentOptions6, reinterpret_cast<void**>(&opts6));
        if (SUCCEEDED(qiHr) && opts6) {
            HRESULT putHr = opts6->lpVtbl->put_AreBrowserExtensionsEnabled(opts6, TRUE);
            Wh_Log(L"Set AreBrowserExtensionsEnabled=TRUE on caller options (hr=0x%08X)",
                   static_cast<unsigned int>(putHr));
            opts6->lpVtbl->Release(opts6);

            if (settings.allowLegacyMV2) {
                LPWSTR existingArgsRaw = nullptr;
                environmentOptions->lpVtbl->get_AdditionalBrowserArguments(environmentOptions, &existingArgsRaw);
                std::wstring existingArgs = TakeCoTaskString(existingArgsRaw);
                std::wstring mergedArgs = MergeDisableLegacyMV2Flag(existingArgs);
                if (mergedArgs != existingArgs) {
                    HRESULT argsHr = environmentOptions->lpVtbl->put_AdditionalBrowserArguments(
                        environmentOptions, mergedArgs.c_str());
                    Wh_Log(L"Updated AdditionalBrowserArguments for MV2 support (hr=0x%08X)",
                           static_cast<unsigned int>(argsHr));
                }
            }
        } else {
            auto* wrappedOpts = new EnvironmentOptionsWrapper(environmentOptions, settings.allowLegacyMV2);
            effectiveOptions = &wrappedOpts->optsIface;
            ownedOptions = effectiveOptions;
            Wh_Log(L"Wrapped caller environmentOptions lacking Options6 (AllowLegacyMV2=%d)",
                   settings.allowLegacyMV2 ? 1 : 0);
        }
    } else {
        std::wstring args = settings.allowLegacyMV2 ? L"--disable-features=ExtensionManifestV2Disabled" : L"";
        auto* minimalOpts = new MinimalEnvironmentOptions(std::move(args));
        effectiveOptions = &minimalOpts->optsIface;
        ownedOptions = effectiveOptions;
        Wh_Log(L"Created MinimalEnvironmentOptions (AreBrowserExtensionsEnabled=TRUE, AllowLegacyMV2=%d)",
               settings.allowLegacyMV2 ? 1 : 0);
    }

    auto* wrappedHandler = new EnvironmentCompletedHandlerWrapper(environmentCreatedHandler);
    HRESULT hr = CreateCoreWebView2EnvironmentWithOptions_Original(
        browserExecutableFolder, userDataFolder, effectiveOptions, &wrappedHandler->iface);

    wrappedHandler->iface.lpVtbl->Release(&wrappedHandler->iface);
    if (ownedOptions) {
        ownedOptions->lpVtbl->Release(ownedOptions);
    }
    return hr;
}

static HRESULT STDAPICALLTYPE CreateCoreWebView2Environment_Hook(
    wv2::ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler* environmentCreatedHandler) {
    if (CreateCoreWebView2EnvironmentWithOptions_Original) {
        return CreateCoreWebView2EnvironmentWithOptions_Hook(nullptr, nullptr, nullptr, environmentCreatedHandler);
    }
    return CreateCoreWebView2Environment_Original(environmentCreatedHandler);
}

static bool TryHookWebView2Loader(HMODULE hLoader, bool applyNow) {
    if (!hLoader || g_unloading.load(std::memory_order_acquire)) {
        return false;
    }

    std::lock_guard<std::mutex> lock(g_hookMutex);
    if (g_loaderHooked) {
        return true;
    }

    auto fnWithOptions = reinterpret_cast<CreateCoreWebView2EnvironmentWithOptions_t>(
        GetProcAddress(hLoader, "CreateCoreWebView2EnvironmentWithOptions"));
    auto fnSimple = reinterpret_cast<CreateCoreWebView2Environment_t>(
        GetProcAddress(hLoader, "CreateCoreWebView2Environment"));

    if (!fnWithOptions && !fnSimple) {
        return false;
    }

    bool ok = false;
    if (fnWithOptions) {
        if (WindhawkUtils::SetFunctionHook(
                fnWithOptions,
                CreateCoreWebView2EnvironmentWithOptions_Hook,
                &CreateCoreWebView2EnvironmentWithOptions_Original)) {
            Wh_Log(L"Hooked WebView2Loader!CreateCoreWebView2EnvironmentWithOptions");
            ok = true;
        }
    }
    if (fnSimple) {
        if (WindhawkUtils::SetFunctionHook(
                fnSimple,
                CreateCoreWebView2Environment_Hook,
                &CreateCoreWebView2Environment_Original)) {
            Wh_Log(L"Hooked WebView2Loader!CreateCoreWebView2Environment");
            ok = true;
        }
    }

    if (ok) {
        g_loaderHooked = true;
        if (applyNow) {
            Wh_ApplyHookOperations();
        }
    }
    return ok;
}

static bool IsWebView2LoaderPath(LPCWSTR path) {
    if (!path) {
        return false;
    }
    std::wstring name = ToLower(PathFileName(path));
    return name == L"webview2loader.dll" || name == L"webview2loader";
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
static LoadLibraryExW_t LoadLibraryExW_Original = nullptr;

static HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (hMod && !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE))) {
        if (IsWebView2LoaderPath(lpLibFileName)) {
            TryHookWebView2Loader(hMod, true);
        }
    }
    return hMod;
}

// ============================================================================
// Windhawk Mod Entry Points
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing Paprika 4 Browser Extensions mod");
    g_unloading.store(false, std::memory_order_release);
    g_uiCleanupMsg = RegisterWindowMessageW(L"PaprikaWebViewExtensions_UiCleanup");
    g_showPopupMsg = RegisterWindowMessageW(L"PaprikaWebViewExtensions_ShowPopup");
    g_syncReadyMsg = RegisterWindowMessageW(L"PaprikaWebViewExtensions_SyncReady");
    LoadSettings();

    // Run extension discovery and archive extraction off Paprika's UI thread.
    StartBackgroundPrepareThread();

    if (HMODULE hLoader = GetModuleHandleW(L"WebView2Loader.dll")) {
        TryHookWebView2Loader(hLoader, false);
    }

    HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
    auto pLoadLibraryExW = hKernelBase
                               ? reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(hKernelBase, "LoadLibraryExW"))
                               : nullptr;
    if (!pLoadLibraryExW) {
        HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
        pLoadLibraryExW = hKernel32
                              ? reinterpret_cast<LoadLibraryExW_t>(GetProcAddress(hKernel32, "LoadLibraryExW"))
                              : nullptr;
    }
    if (pLoadLibraryExW) {
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true, std::memory_order_release);
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing Paprika 4 Browser Extensions mod");
    g_unloading.store(true, std::memory_order_release);

    if (g_prepareThread && g_prepareThread->joinable()) {
        g_prepareThread->join();
    }
    g_prepareThread.reset();

    // Run UI-thread WebView2 cleanup on EVERY UI thread that touched WebView2 via its
    // dedicated HWND_MESSAGE cleanup window (works even if no Paprika root window was subclassed).
    std::vector<HWND> cleanupHwnds;
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        for (const auto& [_, hwnd] : g_uiCleanupWindows) {
            cleanupHwnds.push_back(hwnd);
        }
    }
    for (HWND hwnd : cleanupHwnds) {
        if (IsWindow(hwnd) && g_uiCleanupMsg != 0) {
            SendMessageW(hwnd, g_uiCleanupMsg, 0, 0);
        }
    }

    // Remove all Paprika window subclasses synchronously (also running cleanup if any thread remained).
    std::vector<HWND> hwnds;
    {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        hwnds.assign(g_subclassedHwnds.begin(), g_subclassedHwnds.end());
    }
    for (HWND hwnd : hwnds) {
        if (IsWindow(hwnd)) {
            if (g_uiCleanupMsg != 0) {
                SendMessageW(hwnd, g_uiCleanupMsg, 0, 0);
            }
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, PaprikaWindowSubclassProc);
        }
    }

    // Wait for any TrackPopupMenuEx modal menu loop dismissed by EndMenu() to unwind off the UI stack.
    for (int i = 0; i < 500 && g_inPopupMenuLoop.load(std::memory_order_acquire) > 0; ++i) {
        Sleep(10);
    }

    // Unregister custom Win32 window classes now that all owned windows are destroyed.
    HMODULE hMod = GetCurrentModInstance();
    {
        std::lock_guard<std::mutex> lock(g_runtimeMutex);
        if (g_popupClassRegistered) {
            UnregisterClassW(kPopupWindowClass, hMod);
            g_popupClassRegistered = false;
        }
        if (g_cleanupClassRegistered) {
            UnregisterClassW(kCleanupWindowClass, hMod);
            g_cleanupClassRegistered = false;
        }
        g_uiCleanupWindows.clear();
        g_loadedExtensions.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_subclassMutex);
        g_subclassedHwnds.clear();
    }

    // Wait briefly for any final in-flight COM Release() callbacks to finish before DLL unload.
    for (int i = 0; i < 50 && g_liveComObjects.load(std::memory_order_acquire) > 0; ++i) {
        Sleep(10);
    }
    Wh_Log(L"Uninit complete (liveComObjects=%d, inPopupLoop=%d)",
           g_liveComObjects.load(std::memory_order_acquire),
           g_inPopupMenuLoop.load(std::memory_order_acquire));
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed; reloading configuration");
    LoadSettings();
}

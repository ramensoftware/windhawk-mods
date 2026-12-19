// ==WindhawkMod==
// @id              chrome-acrylic-titlebar
// @name            Chrome Acrylic Titlebar
// @description     Show the Windows Acrylic backdrop behind Chrome's tab strip and toolbar
// @version         1.2.1
// @author          shiinamachi
// @github          https://github.com/kentakang
// @homepage        https://github.com/shiinamachi
// @license         MIT
// @architecture    x86-64
// @include         chrome.exe
// @compilerOptions -ldwmapi -lshell32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chrome Acrylic Titlebar

Lets the Windows 11 Acrylic effect show through the top of Google Chrome.
The tab strip and the toolbar become see-through and blurred, like the rest of
a Windows 11 style desktop, while web pages stay exactly as they are.

![Chrome with Chrome Acrylic Titlebar](https://raw.githubusercontent.com/shiinamachi/wh-chrome-acrylic-titlebar/refs/heads/main/images/chrome-normal.webp)

Incognito windows get a darker tint, so you can still tell them apart:

![An incognito window with Chrome Acrylic Titlebar](https://raw.githubusercontent.com/shiinamachi/wh-chrome-acrylic-titlebar/refs/heads/main/images/chrome-incognito.webp)

## Requirements

- Windows 11 22H2 or later, with **Transparency effects** turned on
  (Settings > Personalization > Colors).
- Google Chrome, 64-bit. The symbol cache covers the Stable and Beta
  channels; for other channels, see "If the effect doesn't appear" below.
  Tested with Chrome 158 and 159.
- [Helium](https://github.com/imputnet/helium-windows), 64-bit, also works:
  the symbol cache covers its releases too.

## Getting started

1. Enable the mod.
2. Fully exit Chrome, including any instance running in the background, and
   start it again. The effect is applied.

To find the parts of Chrome it changes, the mod needs to know where they are in
your exact Chrome build. When Chrome starts, or when you enable the mod while
Chrome is running, Windhawk downloads a small file (a few KB) with these
locations from the mod's
[symbol cache](https://github.com/shiinamachi/wh-chrome-acrylic-titlebar/tree/symbol-cache)
on GitHub, once for each Chrome build. The cache is run by the mod's author,
not by Windhawk or Google. It is made from Google's official Chrome builds and
debug symbols, and new Chrome releases are usually added within an hour.
Helium builds are made from Helium's GitHub releases and the debug symbols
its build publishes, and are added the same way.

If the download takes more than 4 seconds, Chrome starts without the effect;
it's applied the next time you start Chrome.

### If the effect doesn't appear

Chrome then works as usual, just without the effect. This happens when your
Chrome build isn't in the cache:

- for a short time after a Chrome or Helium update;
- for the Extended Stable, Dev and Canary channels.

To use the mod with these Chrome builds, turn on **Download symbols from
Google as a fallback**. Windhawk then downloads Chrome's full debug symbols
from Google when the cache doesn't have your build: about 1.1 GB, taking about
6 GB on disk for each Chrome version. Chrome starts without the effect until
the download is done, which can take several minutes; the effect is applied
the next time you start Chrome after that. Google doesn't have Helium's
symbols, so for Helium, wait until its build is added to the cache.

After a failed attempt, Windhawk waits up to 4 hours before trying again. To
try again right away, disable and enable the mod in Windhawk, then restart
Chrome.

### Upgrading from version 1.0

Version 1.0 downloaded Chrome's debug symbols instead, about 6 GB on disk for
each Chrome version. Unless you turn on the fallback above, they're no
longer needed: you can delete the
`chrome.dll.pdb` folder in Windhawk's Symbols folder
(`C:\ProgramData\Windhawk\Engine\Symbols` for a regular install).

If you turned off "Download symbols from Google" in version 1.0, the new "Use
the online symbol cache" setting stays off. Turn it on to use the cache.

## Settings

### Backdrop

Default: Acrylic

The Windows effect shown behind the tab strip. Applies right away.

- **Acrylic**: a strong blur of whatever is behind the window.
- **Mica Alt**: a darker, subtle tint taken from your wallpaper.
- **Mica**: a lighter, subtle tint taken from your wallpaper.

### Transparent inactive tabs

Default: on

Tabs you're not viewing don't get a background of their own, so the effect
shows behind them too. The current tab and the tab under the mouse are still
highlighted. Applies right away.

### Transparent toolbar

Default: on

Extends the effect to the row with the address bar and to the bookmarks bar.
With vertical tabs, this includes the space around the minimize, maximize and
close buttons. Turn it off to keep that row solid. Applies right away.

### Translucent controls

Default: on

Restyles the controls on top of the effect:

- the address bar becomes translucent, and its site info icon sits on it
  without a separate background;
- the current tab is shown as a soft, light rounded highlight;
- the lines between tabs and the divider next to your profile picture are
  hidden;
- the tab search and new tab buttons only show a background while you hover
  them;
- the "Incognito" label gets the same soft highlight as the current tab.

While you type in the address bar, it stays solid so it matches the list of
suggestions below it. Restart Chrome to apply.

### Incognito tint

Default: on

Adds a dark tint behind the tab strip and toolbar of incognito windows.

### Installed web apps

Default: off

Also shows the effect in installed web apps (PWAs). Most of them have a title
bar in their own color, and Chrome picks black or white title text to stand
out against that color. The effect replaces the color, so the text can become
hard to read. When this is off, installed web apps keep their own title bar.
Applies to web app windows opened after the change.

Web apps that show tabs still get the tab changes from the settings above,
such as the soft highlight for the current tab.

### Hide duplicate Windows caption buttons

Default: on

Once the tab strip is see-through, Windows' own minimize, maximize and close
buttons would show up behind Chrome's. This hides them. As a side effect, the
Alt+Space window menu may not open in Chrome windows.

### Use the online symbol cache

Default: on

Lets Windhawk download the file for your Chrome build from the mod's symbol
cache on GitHub (`raw.githubusercontent.com`). GitHub sees your IP address and
which Chrome build you use. If you turn it off, the mod only works with Chrome
builds it already worked with, unless the fallback below is on. Restart Chrome
to apply.

### Download symbols from Google as a fallback

Default: off

When your Chrome build isn't in the symbol cache, or the cache is turned off,
lets Windhawk download Chrome's full debug symbols from Google's symbol server
(`chromium-browser-symsrv.commondatastorage.googleapis.com`) instead: about
1.1 GB, taking about 6 GB on disk for each Chrome version. Google sees your IP
address and which Chrome build you use. Restart Chrome to apply.

The symbols are kept in Windhawk's Symbols folder
(`C:\ProgramData\Windhawk\Engine\Symbols` for a regular install). Symbols for
old Chrome versions aren't removed automatically; delete their folders to free
disk space. If you turn the mod off or update it during a download, Windhawk
waits until the download finishes.

## Good to know

- With vertical tabs, the effect shows behind the tab strip on the side of the
  window too. When the collapsed strip expands over the page while you point
  at it, the effect can't show through the page, so the strip becomes
  translucent over a blurred view of the page instead. In Helium, the page
  isn't blurred.
- When a Chrome window isn't focused, Windows shows the backdrop as a plain
  color. It returns when you click the window.
- The tint follows the Windows light or dark mode.
- If you use a Chrome theme with a background image, the image isn't shown
  behind the tab strip; the Windows effect is shown there instead.
- If something looks wrong, disable the mod and restart Chrome to get the
  original look back.

## Credits

Hiding the duplicate caption buttons and loading symbols in the background are
adapted from [Brave Acrylic](https://windhawk.net/mods/brave-acrylic) by
bardelyne (MIT), which also showed the way for an author-hosted symbol cache.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- backdrop: acrylic
  $name: Backdrop
  $description: The Windows effect shown behind the tab strip. Applies right away.
  $options:
  - acrylic: Acrylic
  - tabbed: Mica Alt
  - mica: Mica
- inactiveTabs: true
  $name: Transparent inactive tabs
  $description: Tabs you're not viewing don't get a background of their own, so the effect shows behind them too. Applies right away.
- toolbar: true
  $name: Transparent toolbar
  $description: Extend the effect to the address bar row and the bookmarks bar (with vertical tabs, also the space around the window buttons). Applies right away.
- translucentControls: true
  $name: Translucent controls
  $description: Make the address bar translucent, show the current tab as a soft highlight, hide the lines between tabs, and show the tab strip buttons' background only on hover. Restart Chrome to apply.
- incognitoTint: true
  $name: Incognito tint
  $description: Add a dark tint behind the tab strip and toolbar of incognito windows.
- webApps: false
  $name: Installed web apps
  $description: Also show the effect in installed web apps. Most of them have a title bar in their own color, with title text picked to stand out against it, so the text can be hard to read on the effect. When off, they keep their own title bar. Applies to web app windows opened after the change.
- hideNativeCaptionButtons: true
  $name: Hide duplicate Windows caption buttons
  $description: Hide the Windows minimize, maximize and close buttons that would show behind Chrome's own. The Alt+Space window menu may not open in Chrome windows.
- downloadSymbols: true
  $name: Use the online symbol cache
  $description: Download the small file that tells the mod where to find what it changes in your Chrome build, from the mod's symbol cache on GitHub. GitHub sees your IP address and which Chrome build you use. When off, the mod only works with Chrome builds it already worked with, unless the fallback below is on. Restart Chrome to apply.
- googleSymbolsFallback: false
  $name: Download symbols from Google as a fallback
  $description: When your Chrome build isn't in the symbol cache, or the cache is off, let Windhawk download Chrome's full debug symbols from Google instead (about 1.1 GB to download and 6 GB on disk for each Chrome version). Google sees your IP address and which Chrome build you use. Chrome starts without the effect while they download; restart Chrome when it's done. Restart Chrome to apply.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <propsys.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <iterator>
#include <string_view>

#include <windhawk_utils.h>

namespace {

constexpr DWORD kBackdropTypeAttribute = 38;  // DWMWA_SYSTEMBACKDROP_TYPE
constexpr UINT kBackdropMica = 2;             // DWMSBT_MAINWINDOW
constexpr UINT kBackdropAcrylic = 3;          // DWMSBT_TRANSIENTWINDOW
constexpr UINT kBackdropMicaAlt = 4;          // DWMSBT_TABBEDWINDOW

// Chrome continues without the effect if symbols take longer than this.
constexpr DWORD kSymbolWaitMs = 4000;
// The author-hosted symbol cache: one small file per chrome.dll build, made from
// Chrome's official installers and Chromium's symbol server by the workflow in
// this mod's repository. The last path part is the version of the symbol list in
// ResolveAddresses; a new list gets a new one, so older mod versions keep theirs.
constexpr wchar_t kSymbolCacheUrl[] =
    L"https://raw.githubusercontent.com/shiinamachi/wh-chrome-acrylic-titlebar/"
    L"symbol-cache/s4";
// Chromium's symbol server, used only when the fallback setting is on.
constexpr wchar_t kChromeSymbolServer[] =
    L"https://chromium-browser-symsrv.commondatastorage.googleapis.com";

// Where each resolved address is stored. The names are in ResolveAddresses.
enum Slot : unsigned {
    kTransparent,
    kFrameOnPaint,
    kOnPaintBackground,
    kGetClassName,
    kDrawColor,
    kShouldPaintTabBackground,
    kGetColor,
    kChromeColorIdName,
    kGetTabPath,
    kPaintTab,
    kDrawRoundRect,
    kGetBrowserView,
    kGetProfile,
    kIsIncognitoProfile,
    kHwndForView,
    kPaintPath,
    kFloatingCornerOnPaint,
    kGetLocalBounds,
    kGetPreferredSize,
    kCornersBackgroundPaint,
    kSetUseBackgroundBlur,
    kSlotCount,
};

// TabStyle::PathType. kActiveTab is only used for the active tab's fill;
// kHighlight is the rounded rectangle Chrome uses for hover and focus.
constexpr int kTabPathActiveTab = 0;
constexpr int kTabPathHighlight = 3;

// Native x64 ABI shapes. A member function returning std::string_view writes
// it through a hidden pointer passed after `this`.
struct NativeClassName {
    const char* data;
    size_t size;
};
using Transparent_t = bool (*)(const void* host);
using Paint_t = void (*)(void* view, void* canvas);
using BackgroundPaint_t = void (*)(const void* background, void* canvas, void* view);
using SetUseBackgroundBlur_t = void (*)(void* background, bool use);
using GetClassName_t = NativeClassName* (*)(const void* view, NativeClassName* out);
using DrawColor_t = void (*)(void* canvas, unsigned int color, int mode);
using TabFill_t = bool (*)(const void* delegate);
using GetColor_t = unsigned int (*)(const void* provider, int id);
// SkPath is returned through a hidden pointer passed after `this`.
using GetTabPath_t = void* (*)(const void* style, void* path, int type, float scale,
                               const void* flags);
using PaintTab_t = void (*)(const void* style, void* canvas);
using GetPointer_t = void* (*)(const void* self);
using IsIncognitoProfile_t = bool (*)(const void* profile);
using HwndForView_t = HWND (*)(const void* view);
using DrawRoundRect_t = void (*)(void* canvas, const void* rect, float radius,
                                 const void* flags);
// CustomCorners::ColorChoiceWithAlpha: a std::variant<FrameTheme, ToolbarTheme,
// ui::ColorId> and an opacity. It is larger than 8 bytes, so it is passed as a
// pointer to a copy.
struct NativeColorChoice {
    int32_t colorId;
    uint8_t index;
    float opacity;
};
static_assert(offsetof(NativeColorChoice, index) == 4 &&
              offsetof(NativeColorChoice, opacity) == 8);
constexpr uint8_t kColorChoiceFrameTheme = 0;
constexpr uint8_t kColorChoiceToolbarTheme = 1;
using PaintPath_t = void (*)(const void* corners, void* canvas, const void* path,
                             const NativeColorChoice* color, bool antiAlias);
struct NativeRect {
    int x, y, width, height;
};
struct NativeSize {
    int width, height;
};
// views::SizeBounds: two views::SizeBound, each a std::optional<int>; all zero
// is unbounded. Checked against Chrome 160 (ui/views/layout/layout_types.h).
// The decorated name of GetPreferredSize wouldn't change with this layout.
struct NativeSizeBounds {
    int32_t width, widthSet, height, heightSet;
};
using GetLocalBounds_t = NativeRect* (*)(const void* view, NativeRect* out);
using GetPreferredSize_t = NativeSize* (*)(const void* view, NativeSize* out,
                                           const NativeSizeBounds* available);
constexpr int kSkBlendModeClear = 0;
constexpr int kSkBlendModeSrcOver = 3;
// ARGB, painted over the backdrop of incognito windows.
constexpr unsigned int kIncognitoTint = 0x80181A1C;

// Settings.
std::atomic<UINT> g_backdrop{kBackdropAcrylic};
std::atomic<bool> g_inactiveTabs{true};
std::atomic<bool> g_toolbar{true};
std::atomic<bool> g_translucentControls{true};
std::atomic<bool> g_incognitoTint{true};
std::atomic<bool> g_webApps{false};
std::atomic<bool> g_hideCaptions{true};
std::atomic<bool> g_symbolCache{true};
std::atomic<bool> g_googleSymbolsFallback{false};

// Set once the chrome.dll hooks are applied, before any browser window exists.
std::atomic<bool> g_active{false};
std::atomic<bool> g_toolbarAvailable{false};
std::atomic<bool> g_verticalTabsAvailable{false};
std::atomic<bool> g_chromeAttempted{false};
bool g_isBrowserProcess = false;

Transparent_t g_origTransparent = nullptr;
Paint_t g_origFrameOnPaint = nullptr;
Paint_t g_origOnPaintBackground = nullptr;
GetClassName_t g_getClassName = nullptr;
DrawColor_t g_drawColor = nullptr;
TabFill_t g_origShouldPaintTabBackground = nullptr;
GetColor_t g_origGetColor = nullptr;
GetTabPath_t g_origGetTabPath = nullptr;
PaintTab_t g_origPaintTab = nullptr;
DrawRoundRect_t g_origDrawRoundRect = nullptr;
GetPointer_t g_getBrowserView = nullptr;
GetPointer_t g_getProfile = nullptr;
IsIncognitoProfile_t g_isIncognitoProfile = nullptr;
HwndForView_t g_hwndForView = nullptr;
PaintPath_t g_origPaintPath = nullptr;
Paint_t g_origFloatingCornerOnPaint = nullptr;
GetLocalBounds_t g_getLocalBounds = nullptr;
GetPreferredSize_t g_getPreferredSize = nullptr;
BackgroundPaint_t g_origCornersBackgroundPaint = nullptr;
SetUseBackgroundBlur_t g_setUseBackgroundBlur = nullptr;
thread_local unsigned t_tabPaintDepth = 0;
// Set while the vertical tab strip or one of its corners paints, so that their
// frame-colored fills are left out.
thread_local unsigned t_themeFillDepth = 0;
// Set while the vertical tab strip paints expanded over the page, so that its
// frame-colored fill is made translucent.
thread_local unsigned t_flyoverFillDepth = 0;
// While the vertical tab strip paints its background: -1 otherwise, 1 if it
// should blur the page behind it, 0 if not.
thread_local int t_stripBlur = -1;
// Opacity of the vertical tab strip's fill while it expands over the page.
constexpr float kFlyoverFillOpacity = 0.8f;

// Chrome colors to restyle, resolved by name at startup.
// kScaleAlpha keeps the RGB, so the light or dark theme still applies, and
// scales the alpha. kHighlight turns a dark color into a translucent white
// highlight (a light color is scaled like kScaleAlpha). Tab text colors come
// from their own ids, so their contrast doesn't depend on these.
enum class ColorMode { kScaleAlpha, kHighlight };
// kControls follows the translucent controls setting. kTabFill follows the
// transparent inactive tabs setting and applies only while a horizontal tab
// paints its background, so other uses of these ids keep the real colors.
enum class ColorScope { kControls, kTabFill };
struct ColorOverride {
    const char* name;
    ColorMode mode;
    unsigned alpha;
    ColorScope scope;
    int id;
};
ColorOverride g_colorOverrides[] = {
    {"kColorLocationBarBackground", ColorMode::kScaleAlpha, 0x80, ColorScope::kControls, -1},
    {"kColorLocationBarBackgroundHovered", ColorMode::kScaleAlpha, 0xA0, ColorScope::kControls, -1},
    {"kColorTabBackgroundActiveFrameActive", ColorMode::kHighlight, 0x29, ColorScope::kControls, -1},
    {"kColorTabBackgroundActiveFrameInactive", ColorMode::kHighlight, 0x1C, ColorScope::kControls, -1},
    // Hover feedback stays: it is drawn by the button's ink drop.
    {"kColorNewTabButtonBackgroundFrameActive", ColorMode::kScaleAlpha, 0, ColorScope::kControls, -1},
    {"kColorNewTabButtonBackgroundFrameInactive", ColorMode::kScaleAlpha, 0, ColorScope::kControls, -1},
    {"kColorNewTabButtonCRBackgroundFrameActive", ColorMode::kScaleAlpha, 0, ColorScope::kControls, -1},
    {"kColorNewTabButtonCRBackgroundFrameInactive", ColorMode::kScaleAlpha, 0, ColorScope::kControls, -1},
    {"kColorTabSearchButtonBackground", ColorMode::kScaleAlpha, 0, ColorScope::kControls, -1},
    {"kColorAvatarButtonHighlightIncognito", ColorMode::kHighlight, 0x24, ColorScope::kControls, -1},
    // Inactive tabs keep their fill, but it is transparent. The hover color is
    // blended over it, so the tab under the mouse is still highlighted; Helium
    // draws that highlight only through this fill.
    {"kColorTabBackgroundInactiveFrameActive", ColorMode::kScaleAlpha, 0, ColorScope::kTabFill, -1},
    {"kColorTabBackgroundInactiveFrameInactive", ColorMode::kScaleAlpha, 0, ColorScope::kTabFill, -1},
    // Selected tabs (in a multi-tab selection) let some of the backdrop through.
    {"kColorTabBackgroundSelectedFrameActive", ColorMode::kScaleAlpha, 0xCC, ColorScope::kTabFill, -1},
    {"kColorTabBackgroundSelectedFrameInactive", ColorMode::kScaleAlpha, 0xCC, ColorScope::kTabFill, -1},
    {"kColorTabBackgroundSelectedHoverFrameActive", ColorMode::kScaleAlpha, 0xCC, ColorScope::kTabFill, -1},
    {"kColorTabBackgroundSelectedHoverFrameInactive", ColorMode::kScaleAlpha, 0xCC, ColorScope::kTabFill, -1},
};
constexpr unsigned kLightColorAlpha = 0xCC;
int g_colorMin = 0;
int g_colorMax = -1;
std::atomic<bool> g_colorsReady{false};
// Set when tab painting is tracked and both inactive tab fill colors resolved.
std::atomic<bool> g_tabFillReady{false};

decltype(&DwmSetWindowAttribute) g_origDwmSetWindowAttribute = nullptr;
decltype(&LoadLibraryExW) g_origLoadLibraryExW = nullptr;

// ---------------------------------------------------------------------------
// Settings

void LoadSettings() {
    const auto backdrop = WindhawkUtils::StringSetting::make(L"backdrop");
    UINT type = kBackdropAcrylic;
    if (!wcscmp(backdrop, L"mica")) {
        type = kBackdropMica;
    } else if (!wcscmp(backdrop, L"tabbed")) {
        type = kBackdropMicaAlt;
    }
    g_backdrop.store(type);
    g_inactiveTabs.store(Wh_GetIntSetting(L"inactiveTabs") != 0);
    g_toolbar.store(Wh_GetIntSetting(L"toolbar") != 0);
    g_translucentControls.store(Wh_GetIntSetting(L"translucentControls") != 0);
    g_incognitoTint.store(Wh_GetIntSetting(L"incognitoTint") != 0);
    g_webApps.store(Wh_GetIntSetting(L"webApps") != 0);
    g_hideCaptions.store(Wh_GetIntSetting(L"hideNativeCaptionButtons") != 0);
    // Version 1.0 used this key for downloading Chrome's symbols. Keeping it
    // keeps the network access off for users who turned that off.
    g_symbolCache.store(Wh_GetIntSetting(L"downloadSymbols") != 0);
    g_googleSymbolsFallback.store(Wh_GetIntSetting(L"googleSymbolsFallback") != 0);
}

// ---------------------------------------------------------------------------
// Browser window identification
//
// Only browser windows paint through BrowserFrameViewWin::OnPaint. The first
// time a frame paints, its HWND (views::HWNDForView) gets a property, and only
// marked windows get the backdrop and caption-button changes. Dialogs, task
// manager and other Chrome windows keep their native frame untouched.
//
// Installed web apps paint through it too. Unless the web apps setting is on,
// their windows get another property instead and keep their own title bar.

constexpr wchar_t kBrowserFrameProperty[] = L"Windhawk.ChromeAcrylicTitlebar.Frame";
constexpr wchar_t kExcludedProperty[] = L"Windhawk.ChromeAcrylicTitlebar.Excluded";
// Set on incognito browser windows when their frame paints, so views painted
// later (the toolbar) can repaint the tint after clearing their background.
constexpr wchar_t kIncognitoProperty[] = L"Windhawk.ChromeAcrylicTitlebar.Incognito";
LONG_PTR RealStyle(HWND window);
void QueueNativeCaption();

bool IsBrowserFrameWindow(HWND window) {
    return window && GetPropW(window, kBrowserFrameProperty) != nullptr;
}

// Chrome gives the window of an installed web app its own taskbar identity,
// the AppUserModelID "<browser>._crx_<app id>[.<profile>]", when the window is
// created. Browser windows, DevTools and windows opened with --app=<url> don't
// have the "_crx_" part. Long parts are shortened, but their start is kept.
bool IsWebAppWindow(HWND window) {
    // PKEY_AppUserModel_ID
    constexpr PROPERTYKEY kAppUserModelId = {
        {0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
    IPropertyStore* store = nullptr;
    if (FAILED(SHGetPropertyStoreForWindow(window, IID_PPV_ARGS(&store)))) {
        return false;
    }
    PROPVARIANT value;
    PropVariantInit(&value);
    bool webApp = false;
    if (SUCCEEDED(store->GetValue(kAppUserModelId, &value)) && value.vt == VT_LPWSTR &&
        value.pwszVal) {
        webApp = wcsstr(value.pwszVal, L"._crx_") != nullptr;
    }
    PropVariantClear(&value);
    store->Release();
    return webApp;
}

// Whether the effect stays out of this window, deciding it the first time.
bool IsExcludedWindow(HWND window) {
    if (GetPropW(window, kExcludedProperty)) {
        return true;
    }
    if (g_webApps.load(std::memory_order_relaxed) || !IsWebAppWindow(window)) {
        return false;
    }
    SetPropW(window, kExcludedProperty, reinterpret_cast<HANDLE>(1));
    return true;
}

bool IsExcludedWindowOf(const void* view) {
    const HWND window = g_hwndForView ? g_hwndForView(view) : nullptr;
    return window && GetPropW(window, kExcludedProperty);
}

void MarkBrowserFrame(HWND window) {
    if (!SetPropW(window, kBrowserFrameProperty, reinterpret_cast<HANDLE>(1))) {
        return;
    }
    // Chrome already asked for Mica while creating the window.
    const UINT backdrop = g_backdrop.load();
    g_origDwmSetWindowAttribute(window, kBackdropTypeAttribute, &backdrop,
                                sizeof(backdrop));
    // Changing the style sends window messages, so don't do it while Chrome is
    // painting.
    QueueNativeCaption();
}

// ---------------------------------------------------------------------------
// chrome.dll hooks

bool Transparent_Hook(const void* host) {
    if (!g_active.load(std::memory_order_acquire)) {
        return g_origTransparent(host);
    }
    return true;
}

bool IsIncognitoFrame(const void* frameView) {
    if (!g_getBrowserView || !g_getProfile || !g_isIncognitoProfile) {
        return false;
    }
    const void* browserView = g_getBrowserView(frameView);
    const void* profile = browserView ? g_getProfile(browserView) : nullptr;
    return profile && g_isIncognitoProfile(profile);
}

bool IsIncognitoWindowOf(const void* view) {
    const HWND window = g_hwndForView ? g_hwndForView(view) : nullptr;
    return window && GetPropW(window, kIncognitoProperty);
}

void FrameOnPaint_Hook(void* view, void* canvas) {
    if (!g_active.load(std::memory_order_acquire)) {
        g_origFrameOnPaint(view, canvas);
        return;
    }
    const HWND window = g_hwndForView ? g_hwndForView(view) : nullptr;
    if (window && !IsBrowserFrameWindow(window) && IsExcludedWindow(window)) {
        g_origFrameOnPaint(view, canvas);
        return;
    }
    const bool incognito = IsIncognitoFrame(view);
    if (window) {
        if (!IsBrowserFrameWindow(window)) {
            MarkBrowserFrame(window);
        }
        if (incognito) {
            SetPropW(window, kIncognitoProperty, reinterpret_cast<HANDLE>(1));
        } else if (GetPropW(window, kIncognitoProperty)) {
            RemovePropW(window, kIncognitoProperty);
        }
    }
    // Leave the titlebar unpainted so the DWM backdrop shows through. Child
    // views (tabs, caption buttons, toolbar) paint afterwards as usual.
    if (canvas && g_drawColor && incognito &&
        g_incognitoTint.load(std::memory_order_relaxed)) {
        g_drawColor(canvas, kIncognitoTint, kSkBlendModeSrcOver);
    }
}

enum class ViewRole {
    kOther,
    kToolbarRow,
    kOmniboxText,
    kOmniboxIcon,
    kToolbarDivider,
    kVerticalTabStrip,
    kTabStripRegion,
};

ViewRole GetViewRole(void* view) {
    NativeClassName name{};
    g_getClassName(view, &name);
    if (!name.data || name.size == 0 || name.size > 64) {
        return ViewRole::kOther;
    }
    const std::string_view cls(name.data, name.size);
    // TopContainerView holds the toolbar and the bookmarks bar. With vertical
    // tabs it also spans the space behind the caption buttons, next to the
    // toolbar.
    if (cls == "ToolbarView" || cls == "BookmarkBarView" || cls == "TopContainerView") {
        return ViewRole::kToolbarRow;
    }
    if (cls == "VerticalTabStripRegionView") {
        return ViewRole::kVerticalTabStrip;
    }
    // Helium gives the horizontal tab strip a frame-colored background;
    // Chrome's has none.
    if (cls == "HorizontalTabStripRegionViewNew" || cls == "HorizontalTabStripRegionViewOld") {
        return ViewRole::kTabStripRegion;
    }
    if (cls == "OmniboxViewViews") {
        return ViewRole::kOmniboxText;
    }
    if (cls == "LocationIconView") {
        return ViewRole::kOmniboxIcon;
    }
    if (cls == "ToolbarDivider") {
        return ViewRole::kToolbarDivider;
    }
    return ViewRole::kOther;
}

// Whether the vertical tab strip is wider than the space it takes from the
// window: it then expands over the page while the mouse is on it (or shows the
// tab organizer), and needs its background.
bool IsVerticalTabStripOverContents(const void* view) {
    NativeRect bounds{};
    NativeSize preferred{};
    const NativeSizeBounds available{};
    g_getLocalBounds(view, &bounds);
    g_getPreferredSize(view, &preferred, &available);
    return bounds.width > preferred.width;
}

void OnPaintBackground_Hook(void* view, void* canvas) {
    const bool toolbar = g_toolbar.load(std::memory_order_relaxed);
    const bool controls = g_colorsReady.load(std::memory_order_acquire) &&
                          g_translucentControls.load(std::memory_order_relaxed);
    const bool verticalTabs = g_verticalTabsAvailable.load(std::memory_order_acquire);
    if (view && canvas && g_toolbarAvailable.load(std::memory_order_acquire) &&
        g_active.load(std::memory_order_acquire)) {
        const ViewRole role = GetViewRole(view);
        if (role != ViewRole::kOther && IsExcludedWindowOf(view)) {
            g_origOnPaintBackground(view, canvas);
            return;
        }
        if (role == ViewRole::kTabStripRegion) {
            // Like the frame behind it, it isn't painted.
            return;
        }
        if (verticalTabs && role == ViewRole::kVerticalTabStrip) {
            // The strip paints on its own layer; leaving out its fill lets the
            // frame (and its incognito tint) show through. Its edge line stays.
            // Expanded over the page, there is no backdrop behind it: blur the
            // page instead (where Chrome can) and make the fill translucent.
            const bool overContents = IsVerticalTabStripOverContents(view);
            unsigned& depth = overContents ? t_flyoverFillDepth : t_themeFillDepth;
            const int previousBlur = t_stripBlur;
            t_stripBlur = overContents;
            ++depth;
            g_origOnPaintBackground(view, canvas);
            --depth;
            t_stripBlur = previousBlur;
            return;
        }
        if (toolbar && role == ViewRole::kToolbarRow) {
            // The canvas is clipped to this view; clear it to reveal the
            // backdrop. Chrome paints an opaque layer under the toolbar too, so
            // skipping the background alone isn't enough. Clearing also removes
            // the frame's incognito tint, so paint it again.
            g_drawColor(canvas, 0, kSkBlendModeClear);
            if (g_incognitoTint.load(std::memory_order_relaxed) && IsIncognitoWindowOf(view)) {
                g_drawColor(canvas, kIncognitoTint, kSkBlendModeSrcOver);
            }
            return;
        }
        if (controls && (role == ViewRole::kOmniboxText || role == ViewRole::kOmniboxIcon)) {
            // The location bar already paints its translucent background behind
            // these. Painting another background on top would stand out. The
            // icon's hover feedback is an ink drop and still shows.
            return;
        }
        if (controls && role == ViewRole::kToolbarDivider) {
            return;
        }
    }
    g_origOnPaintBackground(view, canvas);
}

unsigned int GetColor_Hook(const void* provider, int id) {
    const unsigned int color = g_origGetColor(provider, id);
    if (id < g_colorMin || id > g_colorMax ||
        !g_colorsReady.load(std::memory_order_acquire) ||
        !g_active.load(std::memory_order_acquire)) {
        return color;
    }
    for (const ColorOverride& entry : g_colorOverrides) {
        if (entry.id != id) {
            continue;
        }
        const bool enabled =
            entry.scope == ColorScope::kControls
                ? g_translucentControls.load(std::memory_order_relaxed)
                : t_tabPaintDepth && g_tabFillReady.load(std::memory_order_relaxed) &&
                      g_inactiveTabs.load(std::memory_order_relaxed);
        if (!enabled) {
            continue;
        }
        unsigned int scale = entry.alpha;
        if (entry.mode == ColorMode::kHighlight) {
            const unsigned int luma = (((color >> 16) & 0xFF) * 299 +
                                       ((color >> 8) & 0xFF) * 587 + (color & 0xFF) * 114) /
                                      1000;
            if (luma < 0x80) {
                return 0x00FFFFFF | (entry.alpha << 24);
            }
            scale = kLightColorAlpha;
        }
        const unsigned int alpha = (color >> 24) * scale / 0xFF;
        return (color & 0x00FFFFFF) | (alpha << 24);
    }
    return color;
}

void* GetTabPath_Hook(const void* style, void* path, int type, float scale,
                      const void* flags) {
    if (type == kTabPathActiveTab && g_colorsReady.load(std::memory_order_acquire) &&
        g_translucentControls.load(std::memory_order_relaxed) &&
        g_active.load(std::memory_order_acquire)) {
        type = kTabPathHighlight;
    }
    return g_origGetTabPath(style, path, type, scale, flags);
}

void PaintTab_Hook(const void* style, void* canvas) {
    ++t_tabPaintDepth;
    g_origPaintTab(style, canvas);
    --t_tabPaintDepth;
}

void DrawRoundRect_Hook(void* canvas, const void* rect, float radius, const void* flags) {
    if (t_tabPaintDepth && g_colorsReady.load(std::memory_order_acquire) &&
        g_translucentControls.load(std::memory_order_relaxed) &&
        g_active.load(std::memory_order_acquire)) {
        return;  // A separator between tabs.
    }
    g_origDrawRoundRect(canvas, rect, radius, flags);
}

// Fills a shape of a CustomCornersBackground or a CustomFloatingCorner with the
// frame or toolbar color (or theme image), or with a color id. Outlines are
// drawn separately.
void PaintPath_Hook(const void* corners, void* canvas, const void* path,
                    const NativeColorChoice* color, bool antiAlias) {
    if ((t_themeFillDepth || t_flyoverFillDepth) && color &&
        g_active.load(std::memory_order_acquire)) {
        if (t_themeFillDepth) {
            if (color->index == kColorChoiceFrameTheme) {
                return;
            }
            if (color->index == kColorChoiceToolbarTheme &&
                g_toolbar.load(std::memory_order_relaxed)) {
                return;
            }
        } else if (color->index == kColorChoiceFrameTheme &&
                   color->opacity > kFlyoverFillOpacity) {
            NativeColorChoice translucent = *color;
            translucent.opacity = kFlyoverFillOpacity;
            g_origPaintPath(corners, canvas, path, &translucent, antiAlias);
            return;
        }
    }
    g_origPaintPath(corners, canvas, path, color, antiAlias);
}

// Paints a CustomCornersBackground. For the vertical tab strip, turn the blur
// of the page behind it on while it expands over the page, and off otherwise.
// Chrome only does this in its glass mode, which Windows doesn't have. The
// call returns early when nothing changes.
void CornersBackgroundPaint_Hook(const void* background, void* canvas, void* view) {
    if (t_stripBlur >= 0 && g_setUseBackgroundBlur && background &&
        g_active.load(std::memory_order_acquire)) {
        g_setUseBackgroundBlur(const_cast<void*>(background), t_stripBlur == 1);
    }
    g_origCornersBackgroundPaint(background, canvas, view);
}

// The small curved pieces that round the corners between the vertical tab
// strip, the toolbar and the page. They fill with the frame color (next to the
// vertical tab strip) or the toolbar color (next to the page).
void FloatingCornerOnPaint_Hook(void* view, void* canvas) {
    if (IsExcludedWindowOf(view)) {
        g_origFloatingCornerOnPaint(view, canvas);
        return;
    }
    ++t_themeFillDepth;
    g_origFloatingCornerOnPaint(view, canvas);
    --t_themeFillDepth;
}

// PaintPath reads the opacity of its color argument with
// `movss xmm0, dword ptr [r9+8]` and the variant index with
// `cmp byte ptr [r9+4], 1` (the two theme alternatives come first). Finding
// both checks the argument layout that PaintPath_Hook relies on.
bool HasExpectedColorChoiceLayout(HMODULE module, const void* paintPath) {
    const auto* base = reinterpret_cast<const unsigned char*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    constexpr size_t kScanBytes = 0x80;
    constexpr unsigned char kOpacityLoad[] = {0xF3, 0x41, 0x0F, 0x10, 0x41, 0x08};
    constexpr unsigned char kIndexCheck[] = {0x41, 0x80, 0x79, 0x04, 0x01};
    const auto* code = static_cast<const unsigned char*>(paintPath);
    if (code < base ||
        static_cast<size_t>(code - base) > nt->OptionalHeader.SizeOfImage - kScanBytes) {
        return false;
    }
    const auto contains = [code](const unsigned char* bytes, size_t size) {
        for (size_t i = 0; i + size <= kScanBytes; ++i) {
            if (std::memcmp(code + i, bytes, size) == 0) {
                return true;
            }
        }
        return false;
    };
    return contains(kOpacityLoad, sizeof(kOpacityLoad)) &&
           contains(kIndexCheck, sizeof(kIndexCheck));
}

// ChromeColorIdName() looks names up in a table that its first instructions
// point to. Two layouts are known. Every entry is validated before use, and the
// ids are used only if the whole table checks out.
//
// Up to Chrome 158, a sorted {ColorId, const char*} array of "kColorFooBar"
// names, found from `mov r8d, <count>` and `lea rax, [rip + <table>]`.
//
// From Chrome 159, CSS style names ("--color-foo-bar") concatenated without
// separators, then a uint16_t array of their start offsets indexed by id, with
// one more entry for the end of the last name. The id range check is
// `lea r32, [rdx + <bias>]` and `cmp r32, <threshold>` followed by `jb`, the
// names come from `lea rax, [rip + <names>]` and the offsets from
// `movzx edx, word ptr [rax + rcx*2 + <offsets>]`.
struct ColorNameEntry {
    int id;
    const char* name;
};
static_assert(sizeof(ColorNameEntry) == 16);

constexpr size_t kColorCount = sizeof(g_colorOverrides) / sizeof(g_colorOverrides[0]);
constexpr size_t kColorNameScanBytes = 0x60;
constexpr unsigned int kMaxColorNames = 8192;

struct ImageView {
    const unsigned char* base;
    size_t size;

    bool Contains(const void* p, size_t length) const {
        const auto* bytes = static_cast<const unsigned char*>(p);
        return bytes >= base && length <= size &&
               static_cast<size_t>(bytes - base) <= size - length;
    }
};

// The first `lea r64, [rip + <disp32>]` in the scanned code.
const unsigned char* FindRipRelativeLea(const unsigned char* code) {
    for (size_t i = 0; i + 7 <= kColorNameScanBytes; ++i) {
        if (code[i] == 0x48 && code[i + 1] == 0x8D && (code[i + 2] & 0xC7) == 0x05) {
            int32_t displacement = 0;
            std::memcpy(&displacement, code + i + 3, sizeof(displacement));
            return code + i + 7 + displacement;
        }
    }
    return nullptr;
}

// Whether a "kColorFooBarCR" name has the CSS form "--color-foo-bar-c-r".
bool MatchesCssColorName(const char* name, const char* css, size_t cssLength) {
    constexpr char kPrefix[] = "kColor";
    constexpr char kCssPrefix[] = "--color";
    constexpr size_t kPrefixLength = sizeof(kPrefix) - 1;
    constexpr size_t kCssPrefixLength = sizeof(kCssPrefix) - 1;
    if (std::strncmp(name, kPrefix, kPrefixLength) != 0 || cssLength < kCssPrefixLength ||
        std::memcmp(css, kCssPrefix, kCssPrefixLength) != 0) {
        return false;
    }
    size_t j = kCssPrefixLength;
    for (const char* p = name + kPrefixLength; *p; ++p) {
        char c = *p;
        if (c >= 'A' && c <= 'Z') {
            if (j >= cssLength || css[j] != '-') {
                return false;
            }
            ++j;
            c = static_cast<char>(c - 'A' + 'a');
        }
        if (j >= cssLength || css[j] != c) {
            return false;
        }
        ++j;
    }
    return j == cssLength;
}

bool ReadSortedColorNames(const ImageView& image, const unsigned char* code, int* ids) {
    unsigned int count = 0;
    for (size_t i = 0; i + 6 <= kColorNameScanBytes; ++i) {
        if (code[i] == 0x41 && code[i + 1] == 0xB8) {
            std::memcpy(&count, code + i + 2, sizeof(count));
            break;
        }
    }
    const auto* table = reinterpret_cast<const ColorNameEntry*>(FindRipRelativeLea(code));
    if (count < 16 || count > kMaxColorNames || !table ||
        !image.Contains(table, count * sizeof(ColorNameEntry))) {
        return false;
    }

    int previous = INT_MIN;
    for (unsigned int i = 0; i < count; ++i) {
        const ColorNameEntry& entry = table[i];
        if (entry.id <= previous || !image.Contains(entry.name, 8) ||
            std::strncmp(entry.name, "kColor", 6) != 0) {
            return false;
        }
        previous = entry.id;
        for (size_t c = 0; c < kColorCount; ++c) {
            const size_t length = std::strlen(g_colorOverrides[c].name) + 1;
            if (image.Contains(entry.name, length) &&
                std::memcmp(entry.name, g_colorOverrides[c].name, length) == 0) {
                ids[c] = entry.id;
            }
        }
    }
    return true;
}

bool ReadPackedColorNames(const ImageView& image, const unsigned char* code, int* ids) {
    bool haveBias = false;
    bool haveThreshold = false;
    bool haveOffsets = false;
    int32_t bias = 0;
    uint32_t threshold = 0;
    int32_t offsetsDisplacement = 0;
    for (size_t i = 0; i + 10 <= kColorNameScanBytes; ++i) {
        const unsigned char* c = code + i;
        const bool rex = (c[0] & 0xF0) == 0x40;
        const unsigned char* op = rex ? c + 1 : c;
        // The scan goes byte by byte, so an instruction refused for its REX
        // prefix is skipped whole: without the prefix, its opcode would match
        // as a different instruction one byte later. The table validation in
        // the end is what rejects a wrong match.
        if (!haveBias) {
            // lea r32, [rdx + disp32]: no REX.W, no REX.X, no REX.B.
            if (op[0] == 0x8D && (op[1] & 0xC7) == 0x82) {
                if (rex && (c[0] & 0x0B) != 0) {
                    ++i;
                    continue;
                }
                std::memcpy(&bias, op + 2, sizeof(bias));
                haveBias = true;
            }
        } else if (!haveThreshold) {
            // cmp r32, imm32 (or its short form for eax), then jb. No REX.W.
            const unsigned char* imm = nullptr;
            if (op[0] == 0x81 && (op[1] & 0xF8) == 0xF8) {
                imm = op + 2;
            } else if (op[0] == 0x3D) {
                imm = op + 1;
            }
            if (imm && rex && (c[0] & 0x08) != 0) {
                ++i;
                continue;
            }
            const unsigned char* next = imm ? imm + 4 : nullptr;
            if (next && (next[0] == 0x72 || (next[0] == 0x0F && next[1] == 0x82))) {
                std::memcpy(&threshold, imm, sizeof(threshold));
                haveThreshold = true;
            }
        } else if (!haveOffsets) {
            // movzx r32, word ptr [base + index*2 + disp32]
            if (op[0] == 0x0F && op[1] == 0xB7 && (op[2] & 0xC7) == 0x84 &&
                (op[3] & 0xC0) == 0x40) {
                std::memcpy(&offsetsDisplacement, op + 4, sizeof(offsetsDisplacement));
                haveOffsets = true;
            }
        }
    }
    const auto* names = reinterpret_cast<const char*>(FindRipRelativeLea(code));
    if (!haveOffsets || !names) {
        return false;
    }

    // Ids pass the check when (uint32_t)(id + bias) >= threshold, which is
    // [threshold - 2^32 - bias, -bias - 1].
    const int64_t first = static_cast<int64_t>(threshold) - (int64_t{1} << 32) - bias;
    const int64_t last = -static_cast<int64_t>(bias) - 1;
    if (first < 0 || last < first || last - first + 1 > kMaxColorNames) {
        return false;
    }
    const size_t count = static_cast<size_t>(last - first + 1);
    const char* offsets = names + offsetsDisplacement + first * 2;
    if (!image.Contains(names, 1) || !image.Contains(offsets, (count + 1) * 2)) {
        return false;
    }
    const auto offsetAt = [offsets](size_t index) {
        uint16_t value = 0;
        std::memcpy(&value, offsets + index * 2, sizeof(value));
        return value;
    };

    constexpr char kCssPrefix[] = "--color-";
    constexpr size_t kCssPrefixLength = sizeof(kCssPrefix) - 1;
    if (offsetAt(0) != 0) {
        return false;
    }
    for (size_t i = 0; i < count; ++i) {
        const uint16_t start = offsetAt(i);
        const uint16_t end = offsetAt(i + 1);
        const char* name = names + start;
        const size_t length = end > start ? end - start : 0;
        if (length <= kCssPrefixLength || !image.Contains(name, length) ||
            std::memcmp(name, kCssPrefix, kCssPrefixLength) != 0) {
            return false;
        }
        for (size_t k = kCssPrefixLength; k < length; ++k) {
            const char ch = name[k];
            if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-')) {
                return false;
            }
        }
        for (size_t c = 0; c < kColorCount; ++c) {
            if (MatchesCssColorName(g_colorOverrides[c].name, name, length)) {
                ids[c] = static_cast<int>(first + i);
            }
        }
    }
    return true;
}

bool ResolveColorIds(HMODULE module, const void* nameFunction) {
    const auto* base = reinterpret_cast<const unsigned char*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const ImageView image{base, nt->OptionalHeader.SizeOfImage};
    const auto* code = static_cast<const unsigned char*>(nameFunction);
    if (!image.Contains(code, kColorNameScanBytes)) {
        return false;
    }

    int ids[kColorCount];
    std::fill(std::begin(ids), std::end(ids), -1);
    if (!ReadSortedColorNames(image, code, ids)) {
        std::fill(std::begin(ids), std::end(ids), -1);
        if (!ReadPackedColorNames(image, code, ids)) {
            Wh_Log(L"Color name table not recognized");
            return false;
        }
    }

    int minId = INT_MAX;
    int maxId = INT_MIN;
    for (size_t c = 0; c < kColorCount; ++c) {
        g_colorOverrides[c].id = ids[c];
        if (ids[c] >= 0) {
            minId = std::min(minId, ids[c]);
            maxId = std::max(maxId, ids[c]);
        }
    }
    if (minId > maxId) {
        return false;
    }
    g_colorMin = minId;
    g_colorMax = maxId;
    return true;
}

bool ShouldPaintTabBackground_Hook(const void* delegate) {
    if (g_inactiveTabs.load(std::memory_order_relaxed) &&
        g_active.load(std::memory_order_acquire)) {
        // While a horizontal tab paints, its inactive fill is transparent (see
        // g_colorOverrides) and also carries the hover highlight in Helium.
        // Elsewhere, leave the fill out.
        return t_tabPaintDepth && g_tabFillReady.load(std::memory_order_relaxed)
                   ? g_origShouldPaintTabBackground(delegate)
                   : false;
    }
    return g_origShouldPaintTabBackground(delegate);
}

// ---------------------------------------------------------------------------
// Backdrop type

HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND window,
                                          DWORD attribute,
                                          LPCVOID value,
                                          DWORD size) {
    if (attribute == kBackdropTypeAttribute && value && size == sizeof(UINT) &&
        *static_cast<const UINT*>(value) == kBackdropMica &&
        g_active.load(std::memory_order_acquire) && IsBrowserFrameWindow(window)) {
        const UINT backdrop = g_backdrop.load();
        return g_origDwmSetWindowAttribute(window, attribute, &backdrop,
                                           sizeof(backdrop));
    }
    return g_origDwmSetWindowAttribute(window, attribute, value, size);
}

// ---------------------------------------------------------------------------
// Native caption buttons
//
// Windows still draws its caption buttons underneath Chromium's transparent
// custom frame. Hide only WS_SYSMENU and keep reporting it to Chromium, so its
// own logic (including saving the style for fullscreen) sees the original.
// Adapted from Brave Acrylic (MIT, bardelyne).

constexpr wchar_t kCaptionProperty[] = L"Windhawk.ChromeAcrylicTitlebar.NativeCaption";
std::atomic<bool> g_captionFixActive{false};
std::atomic<bool> g_captionStopping{false};
std::atomic<bool> g_captionPropertyUsed{false};
bool g_captionHooksInstalled = false;
decltype(&GetWindowLongPtrW) g_origGetWindowLongPtrW = nullptr;
decltype(&SetWindowLongPtrW) g_origSetWindowLongPtrW = nullptr;
decltype(&GetWindowLongW) g_origGetWindowLongW = nullptr;
decltype(&SetWindowLongW) g_origSetWindowLongW = nullptr;
thread_local HWND t_captionStyleWrite = nullptr;

LONG_PTR RealStyle(HWND window) {
    return g_origGetWindowLongPtrW ? g_origGetWindowLongPtrW(window, GWL_STYLE)
                                   : GetWindowLongPtrW(window, GWL_STYLE);
}

void RefreshFrame(HWND window) {
    SetWindowPos(window, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
}

void RestoreNativeCaption(HWND window) {
    if (!GetPropW(window, kCaptionProperty)) {
        return;
    }
    RemovePropW(window, kCaptionProperty);
    // The property is gone, so the hooks pass this write through unchanged.
    const LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    SetWindowLongPtrW(window, GWL_STYLE, style | WS_SYSMENU);
    RefreshFrame(window);
}

template <typename Value>
Value ReadCaptionStyle(HWND window, int index, Value(WINAPI* original)(HWND, int)) {
    if (index != GWL_STYLE ||
        (!g_captionFixActive.load(std::memory_order_acquire) &&
         !g_captionPropertyUsed.load(std::memory_order_relaxed))) {
        return original(window, index);
    }
    Value value = original(window, index);
    const DWORD error = GetLastError();
    if (GetPropW(window, kCaptionProperty)) {
        value |= WS_SYSMENU;
    }
    SetLastError(error);
    return value;
}

LONG_PTR WINAPI GetWindowLongPtrW_Hook(HWND window, int index) {
    return ReadCaptionStyle(window, index, g_origGetWindowLongPtrW);
}

LONG WINAPI GetWindowLongW_Hook(HWND window, int index) {
    return ReadCaptionStyle(window, index, g_origGetWindowLongW);
}

template <typename Value>
Value WriteCaptionStyle(HWND window,
                        int index,
                        Value value,
                        Value(WINAPI* original)(HWND, int, Value)) {
    // Windows may forward one API to the other; translate the style only once.
    if (index != GWL_STYLE || t_captionStyleWrite == window ||
        (!g_captionFixActive.load(std::memory_order_acquire) &&
         !g_captionPropertyUsed.load(std::memory_order_relaxed))) {
        return original(window, index, value);
    }
    const bool owned = GetPropW(window, kCaptionProperty) != nullptr;
    const bool hide = g_captionFixActive.load(std::memory_order_acquire) &&
                      (value & WS_SYSMENU) && (owned || IsBrowserFrameWindow(window));
    bool marked = owned;
    if (hide && !owned) {
        g_captionPropertyUsed.store(true, std::memory_order_relaxed);
        marked = SetPropW(window, kCaptionProperty, reinterpret_cast<HANDLE>(1)) != FALSE;
    } else if (!hide && owned) {
        RemovePropW(window, kCaptionProperty);
        marked = false;
    }
    const HWND previousWrite = t_captionStyleWrite;
    t_captionStyleWrite = window;
    // Zero is a valid previous style; clear stale errors first.
    SetLastError(ERROR_SUCCESS);
    const Value previous = original(
        window, index, hide && marked ? value & ~static_cast<Value>(WS_SYSMENU) : value);
    const DWORD error = GetLastError();
    t_captionStyleWrite = previousWrite;
    if (!previous && error) {
        if (owned) {
            SetPropW(window, kCaptionProperty, reinterpret_cast<HANDLE>(1));
        } else {
            RemovePropW(window, kCaptionProperty);
        }
    } else if (hide && marked && !g_captionFixActive.load(std::memory_order_acquire)) {
        // The setting changed while SetWindowLong dispatched style messages.
        RestoreNativeCaption(window);
    }
    SetLastError(error);
    return previous && owned ? previous | WS_SYSMENU : previous;
}

LONG_PTR WINAPI SetWindowLongPtrW_Hook(HWND window, int index, LONG_PTR value) {
    return WriteCaptionStyle(window, index, value, g_origSetWindowLongPtrW);
}

LONG WINAPI SetWindowLongW_Hook(HWND window, int index, LONG value) {
    return WriteCaptionStyle(window, index, value, g_origSetWindowLongW);
}

void ApplyNativeCaption(HWND window) {
    if (!g_captionFixActive.load(std::memory_order_acquire) ||
        GetPropW(window, kCaptionProperty)) {
        return;
    }
    const LONG_PTR style = RealStyle(window);
    if (!(style & WS_SYSMENU) || !IsBrowserFrameWindow(window)) {
        return;
    }
    SetWindowLongPtrW_Hook(window, GWL_STYLE, style);
    if (GetPropW(window, kCaptionProperty)) {
        RefreshFrame(window);
    }
}

// Applies the caption fix on a thread-pool thread. SetWindowLong from another
// thread reaches Chrome's UI thread as a sent message, which it handles back in
// its message loop instead of in the middle of painting. A single work object
// goes over the process's windows; ApplyNativeCaption skips unmarked windows
// and windows that are already done, so submitting it several times is
// harmless. Wh_ModBeforeUninit waits for it before restoring the windows.
SRWLOCK g_captionWorkLock = SRWLOCK_INIT;
PTP_WORK g_captionWork = nullptr;

BOOL CALLBACK ApplyCaptionWindow(HWND window, LPARAM) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId()) {
        ApplyNativeCaption(window);
    }
    return TRUE;
}

void CALLBACK NativeCaptionWork(PTP_CALLBACK_INSTANCE, void*, PTP_WORK) {
    EnumWindows(ApplyCaptionWindow, 0);
}

void QueueNativeCaption() {
    AcquireSRWLockShared(&g_captionWorkLock);
    if (g_captionWork && g_captionFixActive.load(std::memory_order_acquire)) {
        SubmitThreadpoolWork(g_captionWork);
    }
    ReleaseSRWLockShared(&g_captionWorkLock);
}

BOOL CALLBACK SyncCaptionWindow(HWND window, LPARAM) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId()) {
        if (g_captionFixActive.load(std::memory_order_acquire)) {
            ApplyNativeCaption(window);
        } else {
            RestoreNativeCaption(window);
        }
    }
    return TRUE;
}

BOOL CALLBACK ForgetBrowserFrame(HWND window, LPARAM) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId()) {
        RemovePropW(window, kBrowserFrameProperty);
        RemovePropW(window, kIncognitoProperty);
        RemovePropW(window, kExcludedProperty);
    }
    return TRUE;
}

void SyncCaptions() {
    const bool active = g_captionHooksInstalled &&
                        !g_captionStopping.load(std::memory_order_acquire) &&
                        g_active.load(std::memory_order_acquire) &&
                        g_hideCaptions.load(std::memory_order_relaxed);
    g_captionFixActive.store(active, std::memory_order_release);
    if (g_captionHooksInstalled) {
        EnumWindows(SyncCaptionWindow, 0);
    }
}

BOOL CALLBACK UpdateBackdropWindow(HWND window, LPARAM) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process == GetCurrentProcessId() && IsBrowserFrameWindow(window)) {
        const UINT backdrop = g_backdrop.load();
        g_origDwmSetWindowAttribute(window, kBackdropTypeAttribute, &backdrop,
                                    sizeof(backdrop));
    }
    return TRUE;
}

// ---------------------------------------------------------------------------
// Symbol lookup

SRWLOCK g_lock = SRWLOCK_INIT;
CONDITION_VARIABLE g_lookupChanged = CONDITION_VARIABLE_INIT;
HANDLE g_worker = nullptr;
bool g_stopping = false;
struct {
    HMODULE module;
    ULONGLONG deadline;
    bool finished;
    bool succeeded;
    void* address[kSlotCount];
} g_lookup{};

// Whether `address` is in one of the module's executable sections. The online
// cache is data from outside this PC, and every address is called or hooked.
bool IsInModuleCode(HMODULE module, const void* address) {
    const auto* base = reinterpret_cast<const BYTE*>(module);
    const auto* p = static_cast<const BYTE*>(address);
    if (p < base) {
        return false;
    }
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    const ULONG_PTR rva = static_cast<ULONG_PTR>(p - base);
    const IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; i++, section++) {
        if ((section->Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
            rva >= section->VirtualAddress &&
            rva < section->VirtualAddress + section->Misc.VirtualSize) {
            return true;
        }
    }
    return false;
}

bool ResolveAddresses(HMODULE module, void** result) {
    void* address[kSlotCount]{};
    // Decorated names, checked against the Chrome 158.0.8127.37 PDB. The symbol
    // cache workflow checks every build: a hooked function never shares its
    // address with another function (identical-code folding), but one the mod
    // only calls or reads may, since folded functions have the same code.
    WindhawkUtils::SYMBOL_HOOK chromeDllHooks[] = {
        // private: virtual bool BrowserDesktopWindowTreeHostWin::ShouldWindowContentsBeTransparent() const
        {{L"?ShouldWindowContentsBeTransparent@BrowserDesktopWindowTreeHostWin@@EEBA_NXZ"},
         &address[kTransparent], nullptr, true},
        // protected: virtual void BrowserFrameViewWin::OnPaint(gfx::Canvas*)
        {{L"?OnPaint@BrowserFrameViewWin@@MEAAXPEAVCanvas@gfx@@@Z"},
         &address[kFrameOnPaint], nullptr, true},
        // protected: virtual void views::View::OnPaintBackground(gfx::Canvas*)
        {{L"?OnPaintBackground@View@views@@MEAAXPEAVCanvas@gfx@@@Z"},
         &address[kOnPaintBackground], nullptr, true},
        // public: std::string_view views::View::GetClassName() const (windows.h renames it)
        {{L"?GetClassNameW@View@views@@QEBA?AV?$basic_string_view@DU?$char_traits@D@__Cr@std@@@__Cr@std@@XZ"},
         &address[kGetClassName], nullptr, true},
        // public: void gfx::Canvas::DrawColor(SkColor, SkBlendMode)
        {{L"?DrawColor@Canvas@gfx@@QEAAXIW4SkBlendMode@@@Z"},
         &address[kDrawColor], nullptr, true},
        // public: virtual bool TabStyleViewDelegateImpl::ShouldPaintTabBackgroundColor() const
        // (tabs/common/tab_view.cc, the delegate of the TabView that draws tabs).
        // HorizontalTabStyleViews asks it only for inactive, unselected tabs:
        // active and selected tabs are painted before it is asked. The classic
        // Tab path uses its own delegate, which only reads a theme property.
        {{L"?ShouldPaintTabBackgroundColor@TabStyleViewDelegateImpl@@UEBA_NXZ"},
         &address[kShouldPaintTabBackground], nullptr, true},
        // public: SkColor ui::ColorProvider::GetColor(ui::ColorId) const
        {{L"?GetColor@ColorProvider@ui@@QEBAIH@Z"},
         &address[kGetColor], nullptr, true},
        // std::string ChromeColorIdName(ui::ColorId)
        // Not called: only the name table it points to is read (see
        // ResolveColorIds), because it reports an error for unknown ids.
        {{L"?ChromeColorIdName@@YA?AV?$basic_string@DU?$char_traits@D@__Cr@std@@V?$allocator@D@23@@__Cr@std@@H@Z"},
         &address[kChromeColorIdName], nullptr, true},
        // protected: virtual SkPath HorizontalTabStyleViews::GetPath(
        //     TabStyle::PathType, float, const TabPathFlags&) const
        {{L"?GetPath@HorizontalTabStyleViews@@MEBA?AVSkPath@@W4PathType@TabStyle@@MAEBUTabPathFlags@@@Z"},
         &address[kGetTabPath], nullptr, true},
        // protected: virtual void HorizontalTabStyleViews::PaintTab(gfx::Canvas*) const
        {{L"?PaintTab@HorizontalTabStyleViews@@MEBAXPEAVCanvas@gfx@@@Z"},
         &address[kPaintTab], nullptr, true},
        // public: void gfx::Canvas::DrawRoundRect(const gfx::RectF&, float,
        //     const cc::PaintFlags&)
        // Tab painting fills with DrawRect and strokes with DrawPath; DrawRoundRect
        // only draws the separators, whose alpha Chrome sets itself.
        {{L"?DrawRoundRect@Canvas@gfx@@QEAAXAEBVRectF@2@MAEBVPaintFlags@cc@@@Z"},
         &address[kDrawRoundRect], nullptr, true},
        // Incognito detection for a frame view:
        // public: BrowserView* BrowserFrameView::GetBrowserView() const
        {{L"?GetBrowserView@BrowserFrameView@@QEBAPEAVBrowserView@@XZ"},
         &address[kGetBrowserView], nullptr, true},
        // public: Profile* BrowserView::GetProfile() const
        {{L"?GetProfile@BrowserView@@QEBAPEAVProfile@@XZ"},
         &address[kGetProfile], nullptr, true},
        // public: bool Profile::IsIncognitoProfile() const
        {{L"?IsIncognitoProfile@Profile@@QEBA_NXZ"},
         &address[kIsIncognitoProfile], nullptr, true},
        // HWND views::HWNDForView(const views::View*)
        {{L"?HWNDForView@views@@YAPEAUHWND__@@PEBVView@1@@Z"},
         &address[kHwndForView], nullptr, true},
        // Vertical tabs. These six were checked against the Chrome
        // 158.0.8127.108 PDB.
        // protected: void CustomCorners::PaintPath(gfx::Canvas*, const SkPath&,
        //     CustomCorners::ColorChoiceWithAlpha, bool) const
        // Fills the vertical tab strip's background (frame color) and the
        // corners of the toolbar, top container and floating corners.
        {{L"?PaintPath@CustomCorners@@IEBAXPEAVCanvas@gfx@@AEBVSkPath@@UColorChoiceWithAlpha@1@_N@Z"},
         &address[kPaintPath], nullptr, true},
        // public: virtual void CustomFloatingCorner::OnPaint(gfx::Canvas*)
        // Helium removed these corners, so its chrome.dll doesn't have it.
        {{L"?OnPaint@CustomFloatingCorner@@UEAAXPEAVCanvas@gfx@@@Z"},
         &address[kFloatingCornerOnPaint], nullptr, true},
        // public: gfx::Rect views::View::GetLocalBounds() const
        {{L"?GetLocalBounds@View@views@@QEBA?AVRect@gfx@@XZ"},
         &address[kGetLocalBounds], nullptr, true},
        // public: gfx::Size views::View::GetPreferredSize(const views::SizeBounds&) const
        {{L"?GetPreferredSize@View@views@@QEBA?AVSize@gfx@@AEBVSizeBounds@2@@Z"},
         &address[kGetPreferredSize], nullptr, true},
        // public: virtual void CustomCornersBackground::Paint(gfx::Canvas*,
        //     views::View*) const
        {{L"?Paint@CustomCornersBackground@@UEBAXPEAVCanvas@gfx@@PEAVView@views@@@Z"},
         &address[kCornersBackgroundPaint], nullptr, true},
        // public: void CustomCornersBackground::SetUseBackgroundBlur(bool)
        // Helium doesn't have it, so its expanded strip isn't blurred.
        {{L"?SetUseBackgroundBlur@CustomCornersBackground@@QEAAX_N@Z"},
         &address[kSetUseBackgroundBlur], nullptr, true},
    };
    static_assert(std::size(chromeDllHooks) == kSlotCount);
    WH_HOOK_SYMBOLS_OPTIONS options{};
    options.optionsSize = sizeof(options);
    // Windhawk checks its local cache first, then the online cache, then the
    // Chrome PDB. The PDB (about 1.1 GB to download, 5.8 GB on disk) is only
    // downloaded when the fallback is on; an empty server leaves only a PDB
    // already in Windhawk's Symbols folder.
    options.onlineCacheUrl = g_symbolCache.load() ? kSymbolCacheUrl : L"";
    options.symbolServer = g_googleSymbolsFallback.load() ? kChromeSymbolServer : L"";
    // A Chrome PDB has millions of symbols. Undecorating all of them is very
    // slow, so match the decorated names only.
    options.noUndecoratedSymbols = TRUE;
    if (!WindhawkUtils::HookSymbols(module, chromeDllHooks, std::size(chromeDllHooks),
                                    &options)) {
        return false;
    }
    for (void* resolved : address) {
        if (resolved && !IsInModuleCode(module, resolved)) {
            Wh_Log(L"A symbol address is outside chrome.dll's code; Chrome stays "
                   L"unmodified");
            return false;
        }
    }
    std::memcpy(result, address, sizeof(address));
    // Without HWNDForView no window could be marked, which would leave windows
    // transparent without the backdrop and caption changes, so it's required too.
    return address[kTransparent] && address[kFrameOnPaint] && address[kHwndForView];
}

DWORD WINAPI LookupWorker(void*) {
    void* address[kSlotCount]{};
    HMODULE pinned = nullptr;
    const HMODULE module = g_lookup.module;
    const bool succeeded =
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                           reinterpret_cast<LPCWSTR>(module), &pinned) &&
        ResolveAddresses(module, address);
    if (pinned) {
        FreeLibrary(pinned);
    }

    AcquireSRWLockExclusive(&g_lock);
    std::memcpy(g_lookup.address, address, sizeof(address));
    g_lookup.succeeded = succeeded;
    g_lookup.finished = true;
    const bool late = GetTickCount64() >= g_lookup.deadline;
    WakeAllConditionVariable(&g_lookupChanged);
    ReleaseSRWLockExclusive(&g_lock);

    if (!succeeded) {
        Wh_Log(L"Symbol lookup failed; Chrome stays unmodified");
    } else if (late) {
        Wh_Log(L"Symbols are ready; fully exit and restart Chrome to apply");
    }
    return 0;
}

bool InstallChromeHooks() {
    void* const* address = g_lookup.address;
    if (!WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Transparent_t>(address[kTransparent]), Transparent_Hook,
            &g_origTransparent) ||
        !WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Paint_t>(address[kFrameOnPaint]), FrameOnPaint_Hook,
            &g_origFrameOnPaint)) {
        return false;
    }
    // Also used by the frame's incognito tint, independently of the toolbar hook.
    g_drawColor = reinterpret_cast<DrawColor_t>(address[kDrawColor]);
    if (address[kOnPaintBackground] && address[kGetClassName] && address[kDrawColor]) {
        g_getClassName = reinterpret_cast<GetClassName_t>(address[kGetClassName]);
        g_toolbarAvailable.store(WindhawkUtils::SetFunctionHook(
            reinterpret_cast<Paint_t>(address[kOnPaintBackground]),
            OnPaintBackground_Hook, &g_origOnPaintBackground));
    }
    // Vertical tabs also need the background hook above, for the strip itself.
    // The floating corners are optional: Helium doesn't have them.
    if (g_toolbarAvailable.load() && address[kPaintPath] && address[kGetLocalBounds] &&
        address[kGetPreferredSize]) {
        g_getLocalBounds = reinterpret_cast<GetLocalBounds_t>(address[kGetLocalBounds]);
        g_getPreferredSize = reinterpret_cast<GetPreferredSize_t>(address[kGetPreferredSize]);
        if (HasExpectedColorChoiceLayout(g_lookup.module, address[kPaintPath]) &&
            WindhawkUtils::SetFunctionHook(reinterpret_cast<PaintPath_t>(address[kPaintPath]),
                                           PaintPath_Hook, &g_origPaintPath) &&
            (!address[kFloatingCornerOnPaint] ||
             WindhawkUtils::SetFunctionHook(
                 reinterpret_cast<Paint_t>(address[kFloatingCornerOnPaint]),
                 FloatingCornerOnPaint_Hook, &g_origFloatingCornerOnPaint))) {
            g_verticalTabsAvailable.store(true, std::memory_order_release);
            // Optional: without it, the expanded strip is only translucent.
            if (address[kCornersBackgroundPaint] && address[kSetUseBackgroundBlur]) {
                g_setUseBackgroundBlur =
                    reinterpret_cast<SetUseBackgroundBlur_t>(address[kSetUseBackgroundBlur]);
                if (!WindhawkUtils::SetFunctionHook(
                        reinterpret_cast<BackgroundPaint_t>(address[kCornersBackgroundPaint]),
                        CornersBackgroundPaint_Hook, &g_origCornersBackgroundPaint)) {
                    g_setUseBackgroundBlur = nullptr;
                    Wh_Log(L"Vertical tab strip blur unavailable");
                }
            }
        } else {
            Wh_Log(L"Vertical tab strip hooks unavailable");
        }
    }
    if (address[kShouldPaintTabBackground] &&
        !WindhawkUtils::SetFunctionHook(
            reinterpret_cast<TabFill_t>(address[kShouldPaintTabBackground]),
            ShouldPaintTabBackground_Hook, &g_origShouldPaintTabBackground)) {
        Wh_Log(L"Inactive tab background hook unavailable");
    }
    // Incognito detection doesn't depend on the color hooks below.
    g_hwndForView = reinterpret_cast<HwndForView_t>(address[kHwndForView]);
    if (address[kGetBrowserView] && address[kGetProfile] && address[kIsIncognitoProfile]) {
        g_getBrowserView = reinterpret_cast<GetPointer_t>(address[kGetBrowserView]);
        g_getProfile = reinterpret_cast<GetPointer_t>(address[kGetProfile]);
        g_isIncognitoProfile =
            reinterpret_cast<IsIncognitoProfile_t>(address[kIsIncognitoProfile]);
    }
    if (address[kGetColor] && address[kChromeColorIdName]) {
        if (ResolveColorIds(g_lookup.module, address[kChromeColorIdName]) &&
            WindhawkUtils::SetFunctionHook(reinterpret_cast<GetColor_t>(address[kGetColor]),
                                           GetColor_Hook, &g_origGetColor)) {
            g_colorsReady.store(true, std::memory_order_release);
            if (address[kGetTabPath] &&
                !WindhawkUtils::SetFunctionHook(
                    reinterpret_cast<GetTabPath_t>(address[kGetTabPath]), GetTabPath_Hook,
                    &g_origGetTabPath)) {
                Wh_Log(L"Active tab shape hook unavailable");
            }
            if (address[kPaintTab] &&
                WindhawkUtils::SetFunctionHook(reinterpret_cast<PaintTab_t>(address[kPaintTab]),
                                               PaintTab_Hook, &g_origPaintTab)) {
                bool inactiveFillResolved = true;
                for (const ColorOverride& color : g_colorOverrides) {
                    if (color.scope == ColorScope::kTabFill && color.alpha == 0 &&
                        color.id < 0) {
                        inactiveFillResolved = false;
                    }
                }
                if (inactiveFillResolved) {
                    g_tabFillReady.store(true, std::memory_order_relaxed);
                } else {
                    Wh_Log(L"Inactive tab colors unavailable");
                }
                if (address[kDrawRoundRect] &&
                    !WindhawkUtils::SetFunctionHook(
                        reinterpret_cast<DrawRoundRect_t>(address[kDrawRoundRect]),
                        DrawRoundRect_Hook, &g_origDrawRoundRect)) {
                    Wh_Log(L"Tab separator hook unavailable");
                }
            } else {
                Wh_Log(L"Tab paint hook unavailable");
            }
        } else {
            Wh_Log(L"Translucent controls unavailable");
        }
    }
    return true;
}

// Resolve symbols and, if they arrive within the budget, hook chrome.dll.
// `install` is false when Chrome already has windows: those decided to be
// opaque at creation, so the lookup only fills Windhawk's cache.
void AttemptChrome(HMODULE module, bool install) {
    if (!module || g_chromeAttempted.exchange(true)) {
        return;
    }
    AcquireSRWLockExclusive(&g_lock);
    if (g_stopping) {
        ReleaseSRWLockExclusive(&g_lock);
        return;
    }
    g_lookup.module = module;
    g_lookup.deadline = GetTickCount64() + (install ? kSymbolWaitMs : 0);
    g_worker = CreateThread(nullptr, 0, LookupWorker, nullptr, 0, nullptr);
    if (!g_worker) {
        ReleaseSRWLockExclusive(&g_lock);
        Wh_Log(L"Could not start the symbol lookup");
        return;
    }
    if (!install) {
        ReleaseSRWLockExclusive(&g_lock);
        Wh_Log(L"Chrome was already running; restart Chrome to apply");
        return;
    }
    while (!g_lookup.finished && !g_stopping) {
        const ULONGLONG now = GetTickCount64();
        if (now >= g_lookup.deadline ||
            !SleepConditionVariableSRW(&g_lookupChanged, &g_lock,
                                       static_cast<DWORD>(g_lookup.deadline - now), 0)) {
            break;
        }
    }
    bool active = false;
    if (!g_stopping && g_lookup.finished && g_lookup.succeeded) {
        active = InstallChromeHooks() && Wh_ApplyHookOperations();
        if (!active) {
            Wh_Log(L"Could not hook chrome.dll; Chrome stays unmodified");
        }
    } else if (!g_lookup.finished) {
        Wh_Log(L"Symbols are still loading; Chrome starts without the effect");
    }
    g_active.store(active, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_lock);
    if (active) {
        Wh_Log(L"Transparent titlebar is active");
        SyncCaptions();
    }
}

bool IsExecutableLoad(DWORD flags) {
    return !(flags & (DONT_RESOLVE_DLL_REFERENCES | LOAD_LIBRARY_AS_DATAFILE |
                      LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE |
                      LOAD_LIBRARY_AS_IMAGE_RESOURCE));
}

HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    const HMODULE module = g_origLoadLibraryExW(name, file, flags);
    const DWORD error = GetLastError();
    if (module && !g_chromeAttempted.load(std::memory_order_acquire) &&
        IsExecutableLoad(flags) && module == GetModuleHandleW(L"chrome.dll")) {
        // Chrome cannot use chrome.dll until this returns, so no window exists yet.
        AttemptChrome(module, true);
    }
    SetLastError(error);
    return module;
}

BOOL CALLBACK FindChromeWindow(HWND window, LPARAM found) {
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    wchar_t name[32]{};
    if (process == GetCurrentProcessId() &&
        GetClassNameW(window, name, ARRAYSIZE(name)) &&
        !wcscmp(name, L"Chrome_WidgetWin_1")) {
        *reinterpret_cast<bool*>(found) = true;
        return FALSE;
    }
    return TRUE;
}

bool IsBrowserProcess() {
    int count = 0;
    LPWSTR* args = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!args) {
        return false;
    }
    bool browser = true;
    for (int i = 1; i < count; ++i) {
        if (!wcscmp(args[i], L"--") || !wcscmp(args[i], L"--single-argument")) {
            break;
        }
        if (!wcsncmp(args[i], L"--type=", 7)) {
            browser = false;
            break;
        }
    }
    LocalFree(args);
    return browser;
}

}  // namespace

// DWMWA_SYSTEMBACKDROP_TYPE exists from Windows 11 22H2 (build 22621). Without
// it the tab strip would be left transparent with no backdrop behind it.
static bool IsSystemBackdropSupported() {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    const HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
    const auto rtlGetVersion =
        ntdll ? reinterpret_cast<RtlGetVersion_t>(GetProcAddress(ntdll, "RtlGetVersion"))
              : nullptr;
    OSVERSIONINFOW version{};
    version.dwOSVersionInfoSize = sizeof(version);
    return rtlGetVersion && rtlGetVersion(&version) == 0 && version.dwBuildNumber >= 22621;
}

BOOL Wh_ModInit() {
    if (!IsBrowserProcess()) {
        return FALSE;
    }
    if (!IsSystemBackdropSupported()) {
        Wh_Log(L"Windows 11 22H2 or later is required");
        return FALSE;
    }
    g_isBrowserProcess = true;
    LoadSettings();

    if (!WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute,
                                        DwmSetWindowAttribute_Hook,
                                        &g_origDwmSetWindowAttribute)) {
        Wh_Log(L"Could not hook DwmSetWindowAttribute");
        return FALSE;
    }
    g_captionHooksInstalled =
        WindhawkUtils::SetFunctionHook(GetWindowLongPtrW, GetWindowLongPtrW_Hook,
                                       &g_origGetWindowLongPtrW) &&
        WindhawkUtils::SetFunctionHook(SetWindowLongPtrW, SetWindowLongPtrW_Hook,
                                       &g_origSetWindowLongPtrW) &&
        WindhawkUtils::SetFunctionHook(GetWindowLongW, GetWindowLongW_Hook,
                                       &g_origGetWindowLongW) &&
        WindhawkUtils::SetFunctionHook(SetWindowLongW, SetWindowLongW_Hook,
                                       &g_origSetWindowLongW);
    if (!g_captionHooksInstalled) {
        Wh_Log(L"Caption button fix unavailable");
    }

    // When chrome.dll is already loaded, Wh_ModAfterInit handles it once the
    // hooks above are active.
    if (!GetModuleHandleW(L"chrome.dll")) {
        const HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
        const auto loader =
            kernelBase ? reinterpret_cast<decltype(&LoadLibraryExW)>(
                             GetProcAddress(kernelBase, "LoadLibraryExW"))
                       : nullptr;
        if (!loader ||
            !WindhawkUtils::SetFunctionHook(loader, LoadLibraryExW_Hook,
                                            &g_origLoadLibraryExW)) {
            Wh_Log(L"Could not hook LoadLibraryExW");
            return FALSE;
        }
    }
    // Created last, so that no failing path above has to close it.
    if (g_captionHooksInstalled) {
        g_captionWork = CreateThreadpoolWork(NativeCaptionWork, nullptr, nullptr);
        if (!g_captionWork) {
            Wh_Log(L"Caption button fix unavailable");
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isBrowserProcess) {
        return;
    }
    // chrome.dll was loaded before the loader hook became active.
    if (const HMODULE chrome = GetModuleHandleW(L"chrome.dll")) {
        bool hasWindows = false;
        EnumWindows(FindChromeWindow, reinterpret_cast<LPARAM>(&hasWindows));
        AttemptChrome(chrome, !hasWindows);
    }
}

void Wh_ModSettingsChanged() {
    if (!g_isBrowserProcess) {
        return;
    }
    LoadSettings();
    SyncCaptions();
    if (g_active.load(std::memory_order_acquire)) {
        EnumWindows(UpdateBackdropWindow, 0);
    }
}

void Wh_ModBeforeUninit() {
    g_captionStopping.store(true, std::memory_order_release);
    g_captionFixActive.store(false, std::memory_order_release);
    // Let a queued caption fix finish before the windows are restored below.
    AcquireSRWLockExclusive(&g_captionWorkLock);
    const PTP_WORK captionWork = g_captionWork;
    g_captionWork = nullptr;
    ReleaseSRWLockExclusive(&g_captionWorkLock);
    if (captionWork) {
        // No lock is held here: a running callback may be waiting for Chrome's
        // UI thread to handle the style change.
        WaitForThreadpoolWorkCallbacks(captionWork, TRUE);
        CloseThreadpoolWork(captionWork);
    }
    AcquireSRWLockExclusive(&g_lock);
    g_stopping = true;
    g_active.store(false, std::memory_order_release);
    const HANDLE worker = g_worker;
    g_worker = nullptr;
    WakeAllConditionVariable(&g_lookupChanged);
    ReleaseSRWLockExclusive(&g_lock);
    // Give WS_SYSMENU back while the style hooks are still installed.
    if (g_isBrowserProcess && g_captionHooksInstalled) {
        EnumWindows(SyncCaptionWindow, 0);
    }
    if (g_isBrowserProcess) {
        EnumWindows(ForgetBrowserFrame, 0);
    }
    // Windhawk's symbol lookup cannot be cancelled; it must finish before the
    // mod DLL unloads.
    if (worker) {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
}

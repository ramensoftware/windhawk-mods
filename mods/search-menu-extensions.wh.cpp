// ==WindhawkMod==
// @id              search-menu-extensions
// @name            New Windows Search Extensions
// @description     Weather, calculator, unit and currency conversion, world clock, dictionary and more in the NEW Windows 11 Insider search box (build 26320+). Pick what you want in the settings
// @version         0.2.0
// @author          TurtlesMaster1
// @github          https://github.com/TurtlesMaster1
// @include         shellhost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshlwapi -lshell32 -luuid -ladvapi32 -lwinhttp -lbcrypt
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
> **Needs the NEW Windows search box**, the compact one in recent Windows 11
> Insider builds (26320 and up). It does nothing for the classic Start menu
> search or on regular Windows 11 and 10.

# New Windows Search Extensions

Type a question into Windows search and get the answer right there, mixed in
with your apps and files. Press Enter to copy it.

![Weather with a 5-day forecast, and a dictionary definition, in Windows search](https://raw.githubusercontent.com/TurtlesMaster1/windhawk-search-menu-extensions/main/images/weather-dictionary.png)

![Calculator, currency conversion, world clock and colors in Windows search](https://raw.githubusercontent.com/TurtlesMaster1/windhawk-search-menu-extensions/main/images/answers.png)

## What you can type

| | Type something like | |
|---|---|---|
| **Calculator** | `12*7.5`<br>`sqrt(2)`<br>`18% of 250` | Sums, percentages, powers and functions. Enter copies the result |
| **Colors** | `#3399ff`<br>`rgb 255 136 0` | Shows a color and converts it between HEX, RGB and HSL |
| **Dates** | `days until christmas`<br>`90 days from now`<br>`week number` | Countdowns, days between dates and dates from now. Knows the common holidays |
| **Kill process** | `kill notepad` | Lists matching processes. Enter ends the selected one at once, so unsaved work in it is lost |
| **Passwords, dice and coins** | `new password`<br>`roll 2d6`<br>`flip a coin`<br>`random 1-50` | Strong passwords, random numbers, dice rolls, coin flips and GUIDs |
| **Unit converter** | `5 km in mi`<br>`72 f to c`<br>`3 cups to ml` | Length, weight, volume, temperature, speed, time and data sizes |
| **World clock** | `time in tokyo`<br>`london time` | The time in cities, countries and time zones around the world |
| **Currency converter** | `100 usd in eur`<br>`$50 to pounds` | Converts between 160 currencies at today's rate *(off by default)* |
| **Dictionary** | `define serendipity`<br>`ephemeral meaning` | English definitions *(off by default)* |
| **Weather** | `weather paris`<br>`tokyo weather` | Current conditions and a 5-day forecast *(off by default)* |
| **Custom commands** | `g windhawk`<br>`yt lofi` | Your own keywords for websites, programs and folders. `g` searches Google and `yt` YouTube to start with |

**Pick what you want under Features in the mod's settings.** Everything is a
separate switch.

## What goes online

Features that need the internet are off until you turn them on. They only send
something when what you typed looks meant for them. That happens while you type,
so if you pause in the middle of a word, the part so far can be sent ("par" on
the way to "paris"). Answers are only kept in memory.

* **Currency converter**: downloads a table of rates from `open.er-api.com` ([Exchange Rate API](https://www.exchangerate-api.com)), kept for 6 hours. It isn't told what you convert.
* **Dictionary**: sends the word to `api.dictionaryapi.dev` ([Free Dictionary API](https://dictionaryapi.dev), definitions from Wiktionary, CC BY-SA). Answers are kept for 24 hours.
* **Weather**: sends the words next to "weather" or "forecast", or your city from the settings, to `geocoding-api.open-meteo.com` (answers kept for 24 hours), then the place's coordinates to `api.open-meteo.com` (kept for 10 minutes). Both are [Open-Meteo](https://open-meteo.com). Pressing Enter opens a Google search for that weather.

Everything else is worked out on your PC.

## Good to know

* Turning the mod on, off or updating it can close the search box once. It's
  back the next time you open it.
* **Weather:** for some cities Windows shows Bing's own weather card. You'll see
  that one instead.
* **Calculator:** Trig is in radians. Dates and phone numbers like `2026-11-11`
  aren't calculated; put `=` in front to force a sum.
* **Units:** cups, pints and gallons are US. KB, MB and GB are binary, as in File
  Explorer; bits are decimal, so `100 Mb to MB` is 11.92 MB.
* **Custom commands:** put `{query}` where the text after your keyword should go.
  In a program's arguments, write `"{query}"` to keep several words together.
* Insider builds change quickly, so a new one may break this until it's updated.

## Add your own

Every feature is one small file. To add one, send a pull request:
[how to write an extension](https://github.com/TurtlesMaster1/windhawk-search-menu-extensions/blob/main/CONTRIBUTING.md).
Other mods and scripts can add results too:
[developer guide](https://github.com/TurtlesMaster1/windhawk-search-menu-extensions/blob/main/docs/developers.md).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- features:
  - calculator: true
    $name: "Calculator"
    $description: "Sums, percentages, powers and functions. Enter copies the result. Type \"12*7.5\" or \"sqrt(2)\""
  - colors: true
    $name: "Colors"
    $description: "Shows a color and converts it between HEX, RGB and HSL. Type \"#3399ff\" or \"rgb 255 136 0\""
  - dates: true
    $name: "Dates"
    $description: "Countdowns, days between dates and dates from now. Knows the common holidays. Type \"days until christmas\" or \"90 days from now\""
  - killProcess: true
    $name: "Kill process"
    $description: "Lists matching processes. Enter ends the selected one at once, so unsaved work in it is lost. Type \"kill notepad\""
  - random: true
    $name: "Passwords, dice and coins"
    $description: "Strong passwords, random numbers, dice rolls, coin flips and GUIDs. Type \"new password\" or \"roll 2d6\""
  - units: true
    $name: "Unit converter"
    $description: "Length, weight, volume, temperature, speed, time and data sizes. Type \"5 km in mi\" or \"72 f to c\""
  - worldClock: true
    $name: "World clock"
    $description: "The time in cities, countries and time zones around the world. Type \"time in tokyo\" or \"london time\""
  - currency: false
    $name: "Currency converter (goes online)"
    $description: "Converts between 160 currencies at today's rate. Type \"100 usd in eur\" or \"$50 to pounds\""
  - dictionary: false
    $name: "Dictionary (goes online)"
    $description: "English definitions. Type \"define serendipity\" or \"ephemeral meaning\""
  - weather: false
    $name: "Weather (goes online)"
    $description: "Current conditions and a 5-day forecast. Type \"weather paris\" or \"tokyo weather\""
  $name: Features
  $description: Pick what you want in search. The ones that go online are off until you turn them on
- homeCurrency: ""
  $name: Your currency
  $description: Used when you type just an amount, like "$50". A code such as USD or EUR. Leave empty to use the one from Windows
  #! $showIf:
  #!   features.currency: true
- weatherCity: ""
  $name: Your city for weather
  $description: Used when you type just "weather". For example "London" or "Portland, Oregon"
  #! $showIf:
  #!   features.weather: true
- weatherUnits: auto
  $name: Weather units
  $options:
  - auto: Same as Windows
  - metric: Celsius, km/h
  - imperial: Fahrenheit, mph
  #! $showIf:
  #!   features.weather: true
- commands:
  - - keyword: g
      $name: Keyword
      $description: What to type in search
    - title: Search Google for {query}
      $name: Title
      $description: Shown in the results
    - command: https://www.google.com/search?q={query}
      $name: Program, file, folder or URL
      $description: Put {query} where the text typed after the keyword should go
    - args: ""
      $name: Arguments
      $description: Optional, for programs. {query} is passed as typed, so wrap it in quotes to keep several words together. Inside a URL it's encoded
  - - keyword: yt
    - title: Search YouTube for {query}
    - command: https://www.youtube.com/results?search_query={query}
    - args: ""
  $name: Custom commands
  $description: Your own keywords. Without {query}, the command also shows up when you type the start of the keyword or part of the title
- developerOptions: false
  $name: Developer options
  $description: Only for people writing their own extensions. The settings below do nothing while this is off
- developer:
  - demoProvider: false
    $name: Demo provider
    $description: Adds sample items when you type "wh"
  - pipeServer: false
    $name: Named pipe API
    $description: Lets other programs you run add results, and see what you type into search
  - queryTimeoutMs: 4000
    $name: Provider timeout (ms)
    $description: How long to wait for a provider's results
  - restartIfLate: true
    $name: Restart search when enabled late
    $description: Windows only looks for providers when search starts
  $name: Developer
  #! $showIf:
  #!   developerOptions: true
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <inspectable.h>
#include <roapi.h>
#include <winstring.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <sddl.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <winhttp.h>
#include <bcrypt.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <functional>
#include <initializer_list>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>

// combaseapi.h only declares these for NTDDI_VERSION >= Windows 8, and windows.h is already
// included (by windhawk_api.h) before this file could raise it.
#if !defined(NTDDI_VERSION) || NTDDI_VERSION < 0x06020000
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* cookie);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE cookie);
#endif
// The same goes for this one in timezoneapi.h.
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0602
extern "C" WINBASEAPI WINBOOL WINAPI SystemTimeToTzSpecificLocalTimeEx(CONST DYNAMIC_TIME_ZONE_INFORMATION* tz, CONST SYSTEMTIME* utc, LPSYSTEMTIME local);
#endif

namespace wf = winrt::Windows::Foundation;
namespace wfc = winrt::Windows::Foundation::Collections;
namespace wdj = winrt::Windows::Data::Json;

struct Settings {
    bool demoProvider = false;
    bool pipeServer = false;
    int queryTimeoutMs = 4000;
    bool restartIfLate = true;
} g_settings;

// ---- generated from Windows.UI.winmd (Windows.UI.Palettes) ----
namespace Pal {
struct IKnownPaletteKindsStatics;
struct IKnownPalettePropertiesStatics;
struct IPaletteCatalog;
struct IPaletteCatalogStatics;
struct IPaletteContent;
struct IPaletteContentFactory;
struct IPaletteContentView;
struct IPaletteContentViewFactory;
struct IPaletteDelegateInvoker;
struct IPaletteDelegateInvokerFactory;
struct IPaletteExtensionDefinition;
struct IPaletteExtensionHost;
struct IPaletteIconData;
struct IPaletteIconDataStatics;
struct IPaletteInvoker;
struct IPaletteInvokerFactory;
struct IPaletteItem;
struct IPaletteItemAnalytics;
struct IPaletteItemAnalyticsFactory;
struct IPaletteItemFactory;
struct IPaletteItemSourceExtension;
struct IPaletteItemView;
struct IPaletteKinds;
struct IPaletteKindsFactory;
struct IPaletteProgressState;
struct IPaletteProgressStateFactory;
struct IPaletteProgressStateView;
struct IPalettePropertyChangedEventArgs;
struct IPaletteQuery;
struct IPaletteQueryProgress;
struct IPaletteQueryProgressFactory;
struct IPaletteQueryResults;
struct IPaletteQueryResultsFactory;
struct IPaletteQueryResultsView;
struct IPaletteQueryStatics;
struct IPaletteStatus;
struct IPaletteStatusFactory;
struct IPaletteSystemInvoker;
struct IPaletteSystemInvokerFactory;
struct IPaletteTag;
struct IPaletteTagFactory;
struct IPaletteTemplateContent;
struct IPaletteTemplateContentFactory;
struct IPaletteTemplateContentView;
struct IPaletteToggleInvoker;
struct IPaletteToggleInvokerFactory;
struct IPaletteUriInvoker;
struct IPaletteUriInvokerFactory;
struct IVersionInfoStatics;
struct ExecutePaletteQueryDelegate;
struct IconResourceDelegate;
struct PaletteContentDelegate;
struct PaletteItemInvokeDelegate;
struct PaletteTemplateActionInvokeDelegate;
[[maybe_unused]] constexpr GUID IID_ExecutePaletteQueryDelegate = {0xD28C2DE0, 0x91DB, 0x55D2, {0xB3, 0x00, 0x27, 0x60, 0x4B, 0xAA, 0xC8, 0x19}};
struct ExecutePaletteQueryDelegate : IUnknown { virtual HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteItemFactory* factory, Pal::IPaletteQuery* query, IInspectable** operation) = 0; };
[[maybe_unused]] constexpr GUID IID_IconResourceDelegate = {0x7BE9EF24, 0x7260, 0x5189, {0x83, 0x14, 0x1D, 0x9F, 0x3E, 0xF9, 0xC1, 0xE5}};
struct IconResourceDelegate : IUnknown { virtual HRESULT STDMETHODCALLTYPE Invoke(IInspectable* qualifierValues, IInspectable** result) = 0; };
[[maybe_unused]] constexpr GUID IID_PaletteContentDelegate = {0xAA523F7D, 0xE64D, 0x514F, {0x8F, 0xD7, 0x35, 0xD6, 0x5E, 0x86, 0x6E, 0xE7}};
struct PaletteContentDelegate : IUnknown { virtual HRESULT STDMETHODCALLTYPE Invoke(HSTRING itemId, IInspectable** operation) = 0; };
[[maybe_unused]] constexpr GUID IID_PaletteItemInvokeDelegate = {0xA2335A2E, 0xABC8, 0x5C1D, {0x8B, 0x62, 0x89, 0xC7, 0xF3, 0x9B, 0x0E, 0x0A}};
struct PaletteItemInvokeDelegate : IUnknown { virtual HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteQuery* query) = 0; };
[[maybe_unused]] constexpr GUID IID_PaletteTemplateActionInvokeDelegate = {0xD3A63B88, 0xA52B, 0x59A7, {0x9E, 0x44, 0x50, 0xA5, 0x7A, 0x7F, 0x6E, 0xBF}};
struct PaletteTemplateActionInvokeDelegate : IUnknown { virtual HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteTemplateContent* content, HSTRING actionId, HSTRING data, HSTRING inputs) = 0; };
[[maybe_unused]] constexpr GUID IID_IPaletteCatalog = {0x75D4E7E7, 0x9B3E, 0x577D, {0x9C, 0x34, 0x86, 0x76, 0x43, 0xFD, 0x71, 0x1A}};
struct IPaletteCatalog : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE GetPalette(HSTRING extensionId, Pal::IPaletteExtensionDefinition** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetPalettes(UINT32* __resultSize, Pal::IPaletteExtensionDefinition*** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_Changed(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_Changed(INT64 token) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteCatalogStatics = {0x084D2066, 0x3184, 0x50F3, {0xA0, 0xFF, 0x98, 0x04, 0xFF, 0x4C, 0x00, 0x02}};
struct IPaletteCatalogStatics : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE Parse(HSTRING input, UINT32* __resultSize, Pal::IPaletteItemView*** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE Parse2(HSTRING input, Pal::IPaletteExtensionHost* host, UINT32* __resultSize, Pal::IPaletteItemView*** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE TryParse(HSTRING input, UINT32* __itemsSize, Pal::IPaletteItemView*** items, boolean* succeeded) = 0;
  virtual HRESULT STDMETHODCALLTYPE TryParse2(HSTRING input, Pal::IPaletteExtensionHost* host, UINT32* __itemsSize, Pal::IPaletteItemView*** items, boolean* succeeded) = 0;
  virtual HRESULT STDMETHODCALLTYPE OpenDefault(Pal::IPaletteCatalog** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE OpenWithKinds(Pal::IPaletteKinds* kindSpecs, Pal::IPaletteCatalog** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE OpenWithKindsAndConfig(Pal::IPaletteKinds* kindSpecs, HSTRING configRegistryKeyPath, Pal::IPaletteCatalog** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE IsCallerIdentityAccessSystemFor(IInspectable* calledObject, boolean* result) = 0;
  virtual HRESULT STDMETHODCALLTYPE TryGetItem(HSTRING extensionId, HSTRING itemId, Pal::IPaletteItemView** result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteContent = {0x42CD7936, 0x3FDD, 0x59CF, {0xAF, 0x35, 0x55, 0x84, 0x42, 0x89, 0x12, 0x5F}};
struct IPaletteContent : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Kind(INT32* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetView(Pal::IPaletteContentView** result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteDelegateInvokerFactory = {0xE7898783, 0xCE65, 0x5218, {0xB5, 0x94, 0x9A, 0x6E, 0x9D, 0xBC, 0x5E, 0x6F}};
struct IPaletteDelegateInvokerFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(Pal::PaletteItemInvokeDelegate* handler, Pal::IPaletteDelegateInvoker** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteExtensionDefinition = {0xCA5CC86A, 0x8C7E, 0x5DB6, {0xB4, 0x6E, 0xD5, 0x88, 0xDE, 0xEE, 0x0A, 0xE7}};
struct IPaletteExtensionDefinition : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateExtension(Pal::IPaletteExtensionHost* host, Pal::IPaletteItemSourceExtension** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ItemFactory(Pal::IPaletteItemFactory** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_PackageFamilyName(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ApplicationId(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Icon(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Description(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_AcceptedKindSpecs(UINT32* __valueSize, HSTRING** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Publisher(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Kinds(Pal::IPaletteKinds** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ContainedKinds(Pal::IPaletteKinds** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteExtensionHost = {0x3E789EFC, 0x49DD, 0x5670, {0x84, 0x58, 0x7F, 0xB5, 0x8C, 0x45, 0x72, 0x65}};
struct IPaletteExtensionHost : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE ReportStatusAsync(Pal::IPaletteStatus* status, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE ReportStatusAsyncWithMessage(HSTRING message, INT32 severity, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE ReportStatusAsyncWithProgress(HSTRING message, INT32 severity, Pal::IPaletteProgressState* progress, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE ReportStatusAsyncWithItem(HSTRING message, INT32 severity, Pal::IPaletteProgressState* progress, Pal::IPaletteItemView* item, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetSystemInvoker(INT32 kind, Pal::IPaletteSystemInvoker** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetSystemInvokerWithContext(INT32 kind, IInspectable* context, Pal::IPaletteSystemInvoker** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_Dismissed(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_Dismissed(INT64 token) = 0;
  virtual HRESULT STDMETHODCALLTYPE RequestUnload() = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteIconData = {0xA2C917A5, 0x6B93, 0x5D6D, {0xA3, 0xBB, 0x44, 0x3B, 0x82, 0xBE, 0x5B, 0x5C}};
struct IPaletteIconData : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_IconUri(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IconGlyph(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_FontFamily(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ImageStreamReference(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Bitmap(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetBitmapAsync(IInspectable* qualifierValues, IInspectable** operation) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteIconDataStatics = {0xBDE0245B, 0x9389, 0x565C, {0x8B, 0xF2, 0x09, 0x49, 0xA7, 0xBE, 0x7C, 0xD4}};
struct IPaletteIconDataStatics : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE FromResourceQualifier(Pal::IconResourceDelegate* handler, Pal::IPaletteIconData** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE FromBitmap(IInspectable* bitmap, Pal::IPaletteIconData** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE FromUri(IInspectable* iconUri, Pal::IPaletteIconData** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE FromGlyph(HSTRING iconGlyph, Pal::IPaletteIconData** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE FromGlyph2(HSTRING iconGlyph, HSTRING fontFamily, Pal::IPaletteIconData** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE FromStreamReference(IInspectable* streamReference, Pal::IPaletteIconData** result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteInvoker = {0x4DCE3641, 0xD67A, 0x5402, {0x82, 0xE6, 0xF7, 0x7B, 0xE4, 0x62, 0xC9, 0x42}};
struct IPaletteInvoker : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteQuery* query) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteItem = {0x095B1F54, 0x5206, 0x5F2B, {0xAC, 0xC5, 0xAE, 0x72, 0xBE, 0x80, 0x1E, 0x11}};
struct IPaletteItem : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Icon(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Icon(Pal::IPaletteIconData* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IconOverlay(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_IconOverlay(Pal::IPaletteIconData* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Title(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Title(HSTRING value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Subtitle(UINT32* __valueSize, IInspectable*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Subtitle(UINT32 __valueSize, IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Tags(UINT32* __valueSize, Pal::IPaletteTag*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Tags(UINT32 __valueSize, Pal::IPaletteTag** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetView(Pal::IPaletteItemView** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Status(Pal::IPaletteStatus** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Status(Pal::IPaletteStatus* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Kinds(Pal::IPaletteKinds** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Invoker(Pal::IPaletteInvoker** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Invoker(Pal::IPaletteInvoker* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ExecuteQueryDelegate(Pal::ExecutePaletteQueryDelegate** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_ExecuteQueryDelegate(Pal::ExecutePaletteQueryDelegate* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ContentDelegate(Pal::PaletteContentDelegate** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_ContentDelegate(Pal::PaletteContentDelegate* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_PropertyChanged(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_PropertyChanged(INT64 token) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteItemFactory = {0x72784ABE, 0xDA8A, 0x5F48, {0x89, 0x5C, 0xD8, 0xE3, 0x1D, 0x03, 0xAE, 0x40}};
struct IPaletteItemFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE Create(HSTRING id, Pal::IPaletteItem** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE Create2(HSTRING id, Pal::IPaletteKinds* kinds, Pal::IPaletteItem** result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteItemSourceExtension = {0x2F89BC97, 0x3238, 0x5E81, {0x8E, 0x02, 0x5D, 0xAA, 0x9C, 0x56, 0x3F, 0x81}};
struct IPaletteItemSourceExtension : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE Initialize(Pal::IPaletteItemFactory* factory, Pal::IPaletteExtensionHost* host) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetItem(HSTRING id, Pal::IPaletteItemView** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetItems(UINT32* __resultSize, Pal::IPaletteItemView*** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE ExecuteQueryAsync(Pal::IPaletteQuery* query, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE ReportItemAnalyticsAsync(UINT32 __analyticsSize, Pal::IPaletteItemAnalytics** analytics, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE ReportConversationAnalyticsAsync(UINT32 __itemAnalyticsSize, Pal::IPaletteItemAnalytics** itemAnalytics, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ItemsChanged(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ItemsChanged(INT64 token) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteItemView = {0x49D58C99, 0x5BBF, 0x5745, {0xA6, 0x93, 0x67, 0xC1, 0x67, 0x15, 0xF0, 0xC0}};
struct IPaletteItemView : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Id(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Icon(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IconOverlay(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Title(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Subtitle(UINT32* __valueSize, IInspectable*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Tags(UINT32* __valueSize, Pal::IPaletteTag*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE ExecuteQueryAsync(Pal::IPaletteQuery* query, IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Status(Pal::IPaletteStatus** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_IsContentAvailable(boolean* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetContentAsync(IInspectable** operation) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Kinds(Pal::IPaletteKinds** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_ContentChanged(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_ContentChanged(INT64 token) = 0;
  virtual HRESULT STDMETHODCALLTYPE TryGetInvoker(Pal::IPaletteInvoker** result) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_PropertyChanged(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_PropertyChanged(INT64 token) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteKinds = {0x666CB275, 0x1764, 0x5016, {0xA7, 0x30, 0x1B, 0xF7, 0xE9, 0xE1, 0xD1, 0xBC}};
struct IPaletteKinds : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Values(UINT32* __valueSize, HSTRING** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetPrimaryKind(HSTRING* result) = 0;
  virtual HRESULT STDMETHODCALLTYPE IsOfKind(HSTRING kindSpec, boolean* result) = 0;
  virtual HRESULT STDMETHODCALLTYPE IsOfKinds(UINT32 __kindSpecsSize, HSTRING* kindSpecs, INT32 selector, boolean* result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteKindsFactory = {0xBE554067, 0x0C61, 0x5273, {0xB6, 0x6E, 0xDC, 0x14, 0x2F, 0x6E, 0x01, 0xA9}};
struct IPaletteKindsFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(UINT32 __valuesSize, HSTRING* values, Pal::IPaletteKinds** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteProgressStateFactory = {0xDBC1B51F, 0x0FD4, 0x5C73, {0x9F, 0x3E, 0xD1, 0xDE, 0x7E, 0x18, 0x5B, 0x72}};
struct IPaletteProgressStateFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(boolean isIndeterminate, FLOAT progress, Pal::IPaletteProgressState** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteQuery = {0xA3D9EE47, 0x0151, 0x5A33, {0x96, 0x4A, 0xD2, 0xD4, 0xC9, 0x1E, 0x97, 0xEA}};
struct IPaletteQuery : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE ToJson(HSTRING* result) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_QueryId(GUID* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Arguments(UINT32* __valueSize, IInspectable*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Arguments(UINT32 __valueSize, IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_DisplayLanguageTag(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_DisplayLanguageTag(HSTRING value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_SystemLanguageTag(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_SystemLanguageTag(HSTRING value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ItemCount(INT32* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_ItemCount(INT32 value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Scopes(UINT32* __valueSize, Pal::IPaletteItemView*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Scopes(UINT32 __valueSize, Pal::IPaletteItemView** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_RequestedProperties(UINT32* __valueSize, HSTRING** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_RequestedProperties(UINT32 __valueSize, HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Context(IInspectable** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Mode(INT32* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Mode(INT32 value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteQueryProgressFactory = {0x16412CF9, 0x3F5E, 0x5E6C, {0x85, 0xCD, 0x8F, 0xE5, 0x7F, 0x1B, 0xC5, 0x38}};
struct IPaletteQueryProgressFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(UINT32 __itemsSize, Pal::IPaletteItemView** items, Pal::IPaletteProgressState* progressState, Pal::IPaletteQueryProgress** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteQueryResults = {0x587B3BED, 0x2C37, 0x53AF, {0xB4, 0x79, 0xC2, 0x98, 0x6B, 0xCA, 0x59, 0xDC}};
struct IPaletteQueryResults : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_QueryId(GUID* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Items(UINT32* __valueSize, Pal::IPaletteItemView*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_Items(UINT32 __valueSize, Pal::IPaletteItemView** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_HasMoreItems(boolean* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_HasMoreItems(boolean value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetView(Pal::IPaletteQueryResultsView** result) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteQueryResultsFactory = {0x3C262865, 0xA9E4, 0x5C17, {0xB3, 0x03, 0xEC, 0xC3, 0x10, 0xF5, 0xEB, 0x71}};
struct IPaletteQueryResultsFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(Pal::IPaletteQuery* query, Pal::IPaletteQueryResults** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE CreateInstance2(Pal::IPaletteQuery* query, Pal::ExecutePaletteQueryDelegate* getNextDelegate, Pal::IPaletteQueryResults** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteQueryResultsView = {0xE11F2FF3, 0x5F5B, 0x503F, {0x84, 0x4F, 0xFD, 0x2B, 0xB9, 0xF0, 0x63, 0x3D}};
struct IPaletteQueryResultsView : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_QueryId(GUID* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Items(UINT32* __valueSize, Pal::IPaletteItemView*** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_HasMoreItems(boolean* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE GetMoreItemsAsync(IInspectable** operation) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteTag = {0xEF42C037, 0xBC6B, 0x5802, {0xA6, 0xAE, 0xD4, 0xB4, 0x33, 0x2A, 0xBD, 0x32}};
struct IPaletteTag : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_Icon(Pal::IPaletteIconData** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_ToolTip(HSTRING* value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteTagFactory = {0x64702731, 0x160E, 0x580F, {0xAD, 0xD9, 0xC6, 0xA8, 0xB7, 0x78, 0x86, 0xC3}};
struct IPaletteTagFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(Pal::IPaletteIconData* icon, HSTRING text, HSTRING tooltip, Pal::IPaletteTag** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteTemplateContent = {0xA2561B14, 0x488B, 0x5B78, {0xAC, 0x4B, 0x00, 0x13, 0x9C, 0xCE, 0x94, 0x99}};
struct IPaletteTemplateContent : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE get_TemplateJson(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_TemplateJson(HSTRING value) = 0;
  virtual HRESULT STDMETHODCALLTYPE get_DataJson(HSTRING* value) = 0;
  virtual HRESULT STDMETHODCALLTYPE put_DataJson(HSTRING value) = 0;
  virtual HRESULT STDMETHODCALLTYPE add_PropertyChanged(IInspectable* handler, INT64* token) = 0;
  virtual HRESULT STDMETHODCALLTYPE remove_PropertyChanged(INT64 token) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteTemplateContentFactory = {0x1AFD3A97, 0x0151, 0x5E70, {0xA9, 0x6A, 0xFF, 0xD7, 0x14, 0xE9, 0xD8, 0x2D}};
struct IPaletteTemplateContentFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(Pal::PaletteTemplateActionInvokeDelegate* invokeAction, Pal::IPaletteTemplateContent** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteToggleInvokerFactory = {0x48CFA05A, 0x6C07, 0x5DEE, {0xA3, 0x63, 0x1F, 0x5A, 0x48, 0xBB, 0x5A, 0x8B}};
struct IPaletteToggleInvokerFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(Pal::IPaletteInvoker* invoker, boolean isToggled, Pal::IPaletteToggleInvoker** value) = 0;
};
[[maybe_unused]] constexpr GUID IID_IPaletteUriInvokerFactory = {0x8F2D6F1B, 0x4B0D, 0x5D77, {0xA4, 0x65, 0x6F, 0xD9, 0x67, 0x31, 0x70, 0x9D}};
struct IPaletteUriInvokerFactory : IInspectable {
  virtual HRESULT STDMETHODCALLTYPE CreateInstance(IInspectable* uri, Pal::IPaletteUriInvoker** value) = 0;
  virtual HRESULT STDMETHODCALLTYPE CreateInstance2(IInspectable* uri, IInspectable* launcherOptions, Pal::IPaletteUriInvoker** value) = 0;
};
} // namespace Pal


// ---------------------------------------------------------------------------
// Generic WinRT ABI pieces we implement by hand.
// ---------------------------------------------------------------------------
constexpr GUID kIID_IInspectable = {0xAF86E2E0, 0xB12D, 0x4c6a, {0x9C, 0x5A, 0xD7, 0xAA, 0x65, 0x10, 0x1E, 0x90}};
constexpr GUID IID_IAgileObject_ = {0x94ea2b94, 0xe9cc, 0x49e0, {0xc0, 0xff, 0xee, 0x64, 0xca, 0x8f, 0x5b, 0x90}};
constexpr GUID IID_IAsyncInfo_ = {0x00000036, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID IID_IAsyncAction_ = {0x5a648006, 0x843a, 0x4da9, {0x86, 0x5b, 0x9d, 0x26, 0xe5, 0xdf, 0xad, 0x7b}};
// IAsyncOperationWithProgress<PaletteQueryResultsView, PaletteQueryProgress>
constexpr GUID IID_AsyncOpResults = {0xcb62b7ba, 0x8e45, 0x55c1, {0xbd, 0x2e, 0x81, 0xb7, 0xf5, 0x13, 0xd1, 0x35}};
// IAsyncOperation<PaletteContent>
constexpr GUID IID_AsyncOpContent = {0xcb73ad0d, 0x69fd, 0x5ae3, {0x98, 0x8c, 0xad, 0x2b, 0xf6, 0x8a, 0x16, 0x60}};
constexpr GUID IID_IPaletteCatalogPrivate = {0xdcaa0cae, 0x03e9, 0x40b2, {0x94, 0x96, 0x67, 0x6c, 0xd0, 0x56, 0x82, 0x78}};
constexpr GUID IID_IValueUnmarshalByPropertySet = {0xecabe149, 0x4833, 0x452b, {0x81, 0x12, 0x3e, 0xee, 0xc6, 0xd2, 0x0c, 0xb0}};

struct IValueUnmarshalByPropertySet : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE UnmarshalObjectFromPropertySet(void* propertySet, void** result) = 0;
};

#ifndef E_ILLEGAL_DELEGATE_ASSIGNMENT
#define E_ILLEGAL_DELEGATE_ASSIGNMENT ((HRESULT)0x80000018L)
#endif
#ifndef E_ILLEGAL_METHOD_CALL
#define E_ILLEGAL_METHOD_CALL ((HRESULT)0x8000000EL)
#endif
enum AsyncStatus_ : INT32 { AS_Started = 0, AS_Completed = 1, AS_Canceled = 2, AS_Error = 3 };

struct IAsyncInfoRaw : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(UINT32* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(INT32* status) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT* code) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};
struct IAsyncOpWithProgressRaw : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE put_Progress(::IUnknown* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Progress(::IUnknown** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(::IUnknown** results) = 0;
};
struct IAsyncOpRaw : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(::IUnknown** results) = 0;
};
struct IAsyncActionRaw : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** handler) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults() = 0;
};
// Every completed/progress handler and TypedEventHandler has Invoke(a, b) at slot 3.
struct IHandler2Ptr : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(void* a, void* b) = 0;
};
struct IHandler2Int : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(void* a, INT32 b) = 0;
};

struct IPaletteCatalogPrivate : ::IInspectable {
    virtual void STDMETHODCALLTYPE SetEnumerateDisabledSources(BOOL v) = 0;
    virtual void STDMETHODCALLTYPE GetOrderedSourceDefinitions(HSTRING kind, UINT32* n, void*** defs) = 0;
    virtual BOOL STDMETHODCALLTYPE IsEnabled(HSTRING id) = 0;
    virtual BOOL STDMETHODCALLTYPE IsUserDisabled(HSTRING id) = 0;
    virtual void STDMETHODCALLTYPE SetItemSourceEnabled(HSTRING id, BOOL enabled) = 0;
};

// Every object handed to Windows derives from LiveToken (as its first base, so it is destroyed last), so uninit knows whether Windows still holds
// code from this DLL (and must restart the composer instead of letting it unload).
static std::atomic<int> g_liveObjects{0};
struct LiveToken {
    LiveToken() { ++g_liveObjects; }
    LiveToken(LiveToken const&) = delete;
    ~LiveToken() { --g_liveObjects; }
};

#define IMPL_REFCOUNT                                                         \
    std::atomic<ULONG> m_ref{1};                                              \
    ULONG STDMETHODCALLTYPE AddRef() override { return ++m_ref; }             \
    ULONG STDMETHODCALLTYPE Release() override {                              \
        ULONG r = --m_ref;                                                    \
        if (!r) delete this;                                                  \
        return r;                                                             \
    }
#define IMPL_INSPECTABLE(cls)                                                 \
    HRESULT STDMETHODCALLTYPE GetIids(ULONG* c, IID** i) override {           \
        *c = 0;                                                               \
        *i = nullptr;                                                         \
        return S_OK;                                                          \
    }                                                                         \
    HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING* n) override {      \
        return WindowsCreateString(cls, (UINT32)wcslen(cls), n);              \
    }                                                                         \
    HRESULT STDMETHODCALLTYPE GetTrustLevel(TrustLevel* t) override {         \
        *t = BaseTrust;                                                       \
        return S_OK;                                                          \
    }

static inline HSTRING H(winrt::hstring const& s) { return (HSTRING)winrt::get_abi(s); }
static inline winrt::hstring FromH(HSTRING h) {
    UINT32 n;
    const wchar_t* p = WindowsGetStringRawBuffer(h, &n);
    return winrt::hstring(p, n);
}
static HRESULT DupH(winrt::hstring const& s, HSTRING* out) {
    return WindowsDuplicateString(H(s), out);
}

static std::atomic<bool> g_alive{false};

// ---------------------------------------------------------------------------
// Worker pool. Everything that runs off Windows' threads goes through here, so uninit can drain
// it (CloseThreadpoolCleanupGroupMembers waits for every submitted callback and timer).
// ---------------------------------------------------------------------------
static TP_CALLBACK_ENVIRON g_tpEnv;
static PTP_CLEANUP_GROUP g_tpGroup;
static std::mutex g_tpLock;
static bool g_tpOpen;

static bool PoolOpen() {
    std::lock_guard l(g_tpLock);
    if (g_tpOpen) return true;
    g_tpGroup = CreateThreadpoolCleanupGroup();
    if (!g_tpGroup) return false;
    InitializeThreadpoolEnvironment(&g_tpEnv);
    SetThreadpoolCallbackCleanupGroup(&g_tpEnv, g_tpGroup, nullptr);
    g_tpOpen = true;
    return true;
}
static void PoolClose() {
    {
        std::lock_guard l(g_tpLock);
        if (!g_tpOpen) return;
        g_tpOpen = false;  // no new work from here on
    }
    CloseThreadpoolCleanupGroupMembers(g_tpGroup, FALSE, nullptr);  // waits for all callbacks
    CloseThreadpoolCleanupGroup(g_tpGroup);
    DestroyThreadpoolEnvironment(&g_tpEnv);
    g_tpGroup = nullptr;
}
static VOID CALLBACK PoolThunk(PTP_CALLBACK_INSTANCE, PVOID ctx) {
    std::unique_ptr<std::function<void()>> fn((std::function<void()>*)ctx);
    try {
        (*fn)();
    } catch (...) {
    }
}
static bool Submit(std::function<void()> fn) {
    auto* heap = new std::function<void()>(std::move(fn));
    std::lock_guard l(g_tpLock);
    if (!g_tpOpen || !TrySubmitThreadpoolCallback(PoolThunk, heap, &g_tpEnv)) {
        delete heap;
        return false;
    }
    return true;
}
// A pool timer (closed with the pool). Returns nullptr once the pool is closing.
static PTP_TIMER PoolTimer(PTP_TIMER_CALLBACK cb, void* ctx) {
    std::lock_guard l(g_tpLock);
    return g_tpOpen ? CreateThreadpoolTimer(cb, ctx, &g_tpEnv) : nullptr;
}
static void ArmTimer(PTP_TIMER t, int ms) {
    LARGE_INTEGER due;
    due.QuadPart = -10000LL * ms;
    FILETIME ft{due.LowPart, (DWORD)due.HighPart};
    SetThreadpoolTimer(t, &ft, 0, 0);
}

// Activation factories are agile; cache them.
template <class T>
static winrt::com_ptr<T> Factory(const wchar_t* cls, const GUID& iid) {
    winrt::com_ptr<T> out;
    try {
        auto f = winrt::get_activation_factory<wf::IInspectable>(cls);
        ((::IUnknown*)winrt::get_abi(f))->QueryInterface(iid, out.put_void());
    } catch (...) {
    }
    if (!out) Wh_Log(L"activation factory %s unavailable", cls);
    return out;
}
// Cached in trivially destructible slots and released by ReleaseFactories() at uninit, never by a
// static destructor (that would run at process exit, after COM is gone).
static std::mutex g_factoriesLock;
static std::vector<std::atomic<::IUnknown*>*> g_factorySlots;  // plain pointers
template <class T>
static T* CachedFactory(std::atomic<::IUnknown*>& slot, const wchar_t* cls, const GUID& iid) {
    if (auto* f = slot.load()) return (T*)f;
    auto f = Factory<T>(cls, iid);
    if (!f) return nullptr;
    std::lock_guard l(g_factoriesLock);
    if (auto* cur = slot.load()) return (T*)cur;
    slot = (::IUnknown*)f.detach();
    g_factorySlots.push_back(&slot);
    return (T*)slot.load();
}
static void ReleaseFactories() {
    std::lock_guard l(g_factoriesLock);
    for (auto* s : g_factorySlots)
        if (auto* f = s->exchange(nullptr)) f->Release();
    g_factorySlots.clear();
}
#define CACHED_FACTORY(T, cls)                                                \
    ([]() -> T* {                                                             \
        static std::atomic<::IUnknown*> slot{nullptr};                        \
        return CachedFactory<T>(slot, cls, IID_##T);                          \
    }())
#define IID_IPaletteKindsFactory Pal::IID_IPaletteKindsFactory
#define IID_IPaletteIconDataStatics Pal::IID_IPaletteIconDataStatics
#define IID_IPaletteTagFactory Pal::IID_IPaletteTagFactory
#define IID_IPaletteQueryResultsFactory Pal::IID_IPaletteQueryResultsFactory
#define IID_IPaletteDelegateInvokerFactory Pal::IID_IPaletteDelegateInvokerFactory
#define IID_IPaletteToggleInvokerFactory Pal::IID_IPaletteToggleInvokerFactory
#define IID_IPaletteUriInvokerFactory Pal::IID_IPaletteUriInvokerFactory
#define IID_IPaletteTemplateContentFactory Pal::IID_IPaletteTemplateContentFactory
#define IID_IPaletteQueryProgressFactory Pal::IID_IPaletteQueryProgressFactory
using Pal::IPaletteKindsFactory;
using Pal::IPaletteIconDataStatics;
using Pal::IPaletteTagFactory;
using Pal::IPaletteQueryResultsFactory;
using Pal::IPaletteDelegateInvokerFactory;
using Pal::IPaletteToggleInvokerFactory;
using Pal::IPaletteUriInvokerFactory;
using Pal::IPaletteTemplateContentFactory;
using Pal::IPaletteQueryProgressFactory;

static winrt::com_ptr<Pal::IPaletteKinds> MakeKinds(std::vector<std::wstring> const& v) {
    winrt::com_ptr<Pal::IPaletteKinds> k;
    auto* f = CACHED_FACTORY(IPaletteKindsFactory, L"Windows.UI.Palettes.PaletteKinds");
    if (!f) return k;
    std::vector<winrt::hstring> hs(v.begin(), v.end());
    std::vector<HSTRING> raw;
    for (auto& h : hs) raw.push_back(H(h));
    f->CreateInstance((UINT32)raw.size(), raw.data(), k.put());
    return k;
}

static bool KindMatches(std::wstring const& a, std::wstring const& b) {
    if (!_wcsicmp(a.c_str(), b.c_str())) return true;
    auto pref = [](std::wstring const& w, std::wstring const& x) {
        if (w.size() < 2 || w.compare(w.size() - 2, 2, L".*")) return false;
        std::wstring p = w.substr(0, w.size() - 1);  // keep the dot
        return x.size() >= p.size() && !_wcsnicmp(x.c_str(), p.c_str(), p.size());
    };
    return pref(a, b) || pref(b, a) || a == L"*" || b == L"*";
}

// ---------------------------------------------------------------------------
// Async operations
// ---------------------------------------------------------------------------
struct AsyncBase : IAsyncInfoRaw {
    std::mutex m;
    INT32 status = AS_Started;
    HRESULT error = S_OK;
    winrt::com_ptr<::IUnknown> completed;
    winrt::com_ptr<::IUnknown> result;
    UINT32 id;
    AsyncBase() {
        static std::atomic<UINT32> next{1};
        id = next++;
    }
    virtual ~AsyncBase() = default;
    virtual void* OpPtr() = 0;  // interface pointer passed to handlers

    HRESULT STDMETHODCALLTYPE get_Id(UINT32* v) override { *v = id; return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Status(INT32* v) override { std::lock_guard l(m); *v = status; return S_OK; }
    HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT* v) override { std::lock_guard l(m); *v = error; return S_OK; }
    HRESULT STDMETHODCALLTYPE Cancel() override {
        OnCancel();
        Finish(AS_Canceled, nullptr, HRESULT_FROM_WIN32(ERROR_CANCELLED));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE Close() override { return S_OK; }
    virtual void OnCancel() {}

    HRESULT SetCompleted(::IUnknown* h) {
        INT32 st;
        {
            std::lock_guard l(m);
            if (completed) return E_ILLEGAL_DELEGATE_ASSIGNMENT;
            if (!h) return S_OK;
            st = status;
            if (st == AS_Started) {
                completed.copy_from(h);
                return S_OK;
            }
        }
        ((IHandler2Int*)h)->Invoke(OpPtr(), st);
        return S_OK;
    }
    HRESULT GetCompleted(::IUnknown** h) {
        std::lock_guard l(m);
        completed.copy_to(h);
        return S_OK;
    }
    HRESULT Results(::IUnknown** r) {
        std::lock_guard l(m);
        if (status == AS_Completed) {
            result.copy_to(r);
            return S_OK;
        }
        if (status == AS_Error) return error;
        if (status == AS_Canceled) return HRESULT_FROM_WIN32(ERROR_CANCELLED);
        return E_ILLEGAL_METHOD_CALL;
    }
    // Returns false if already finished.
    bool Finish(INT32 st, ::IUnknown* res, HRESULT err = S_OK) {
        winrt::com_ptr<::IUnknown> h;
        {
            std::lock_guard l(m);
            if (status != AS_Started) return false;
            status = st;
            error = err;
            result.copy_from(res);
            h = std::move(completed);
        }
        if (h) ((IHandler2Int*)h.get())->Invoke(OpPtr(), st);
        return true;
    }
};

struct ResultsOp final : LiveToken, IAsyncOpWithProgressRaw, AsyncBase {
    IMPL_REFCOUNT
    IMPL_INSPECTABLE(L"Windows.Foundation.IAsyncOperationWithProgress`2<Windows.UI.Palettes.PaletteQueryResultsView, Windows.UI.Palettes.PaletteQueryProgress>")
    std::function<void()> onCancel;
    winrt::com_ptr<::IUnknown> progress;

    void* OpPtr() override { return static_cast<IAsyncOpWithProgressRaw*>(this); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IInspectable || riid == IID_AsyncOpResults || riid == IID_IAgileObject_)
            *ppv = static_cast<IAsyncOpWithProgressRaw*>(this);
        else if (riid == IID_IAsyncInfo_)
            *ppv = static_cast<IAsyncInfoRaw*>(this);
        else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE put_Progress(::IUnknown* h) override { std::lock_guard l(m); progress.copy_from(h); return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Progress(::IUnknown** h) override { std::lock_guard l(m); progress.copy_to(h); return S_OK; }
    HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* h) override { return SetCompleted(h); }
    HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** h) override { return GetCompleted(h); }
    HRESULT STDMETHODCALLTYPE GetResults(::IUnknown** r) override { return Results(r); }
    void OnCancel() override { if (onCancel) onCancel(); }
    void ReportProgress(::IUnknown* p) {
        winrt::com_ptr<::IUnknown> h;
        {
            std::lock_guard l(m);
            if (status != AS_Started) return;
            h = progress;
        }
        if (h) ((IHandler2Ptr*)h.get())->Invoke(OpPtr(), p);
    }
};

struct ContentOp final : LiveToken, IAsyncOpRaw, AsyncBase {
    IMPL_REFCOUNT
    IMPL_INSPECTABLE(L"Windows.Foundation.IAsyncOperation`1<Windows.UI.Palettes.PaletteContent>")
    void* OpPtr() override { return static_cast<IAsyncOpRaw*>(this); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IInspectable || riid == IID_AsyncOpContent || riid == IID_IAgileObject_)
            *ppv = static_cast<IAsyncOpRaw*>(this);
        else if (riid == IID_IAsyncInfo_)
            *ppv = static_cast<IAsyncInfoRaw*>(this);
        else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* h) override { return SetCompleted(h); }
    HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** h) override { return GetCompleted(h); }
    HRESULT STDMETHODCALLTYPE GetResults(::IUnknown** r) override { return Results(r); }
};

struct DoneAction final : LiveToken, IAsyncActionRaw, AsyncBase {
    IMPL_REFCOUNT
    IMPL_INSPECTABLE(L"Windows.Foundation.IAsyncAction")
    DoneAction() { status = AS_Completed; }
    void* OpPtr() override { return static_cast<IAsyncActionRaw*>(this); }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IInspectable || riid == IID_IAsyncAction_ || riid == IID_IAgileObject_)
            *ppv = static_cast<IAsyncActionRaw*>(this);
        else if (riid == IID_IAsyncInfo_)
            *ppv = static_cast<IAsyncInfoRaw*>(this);
        else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE put_Completed(::IUnknown* h) override { return SetCompleted(h); }
    HRESULT STDMETHODCALLTYPE get_Completed(::IUnknown** h) override { return GetCompleted(h); }
    HRESULT STDMETHODCALLTYPE GetResults() override { return S_OK; }
};

struct InvokeDelegate final : LiveToken, Pal::PaletteItemInvokeDelegate {
    IMPL_REFCOUNT
    std::function<void(Pal::IPaletteQuery*)> fn;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == Pal::IID_PaletteItemInvokeDelegate || riid == IID_IAgileObject_) {
            *ppv = static_cast<Pal::PaletteItemInvokeDelegate*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteQuery* q) override {
        try {
            if (fn && g_alive) fn(q);
        } catch (...) {
        }
        return S_OK;
    }
};

struct TemplateActionDelegate final : LiveToken, Pal::PaletteTemplateActionInvokeDelegate {
    IMPL_REFCOUNT
    std::function<void(HSTRING, HSTRING, HSTRING)> fn;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == Pal::IID_PaletteTemplateActionInvokeDelegate || riid == IID_IAgileObject_) {
            *ppv = static_cast<Pal::PaletteTemplateActionInvokeDelegate*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE Invoke(Pal::IPaletteTemplateContent*, HSTRING actionId, HSTRING data, HSTRING inputs) override {
        try {
            if (fn && g_alive) fn(actionId, data, inputs);
        } catch (...) {
        }
        return S_OK;
    }
};

struct ContentDelegate final : LiveToken, Pal::PaletteContentDelegate {
    IMPL_REFCOUNT
    std::function<winrt::com_ptr<::IUnknown>(winrt::hstring const&)> fn;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == Pal::IID_PaletteContentDelegate || riid == IID_IAgileObject_) {
            *ppv = static_cast<Pal::PaletteContentDelegate*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE Invoke(HSTRING itemId, IInspectable** operation) override {
        auto* op = new ContentOp();
        winrt::com_ptr<::IUnknown> content;
        try {
            if (fn && g_alive) content = fn(FromH(itemId));
        } catch (...) {
        }
        if (content)
            op->Finish(AS_Completed, content.get());
        else
            op->Finish(AS_Error, nullptr, E_FAIL);
        *operation = static_cast<IAsyncOpRaw*>(op);
        return S_OK;
    }
};

// ---------------------------------------------------------------------------
// Providers
// ---------------------------------------------------------------------------
struct ProviderCallbacks {
    std::function<void(UINT64 q, std::wstring const& text, std::wstring const& json)> onQuery;
    std::function<void(std::wstring const& item, std::wstring const& action, std::wstring const& data,
                       std::wstring const& inputs)>
        onInvoke;
    std::function<void(UINT64 q)> onCancel;
    std::function<void()> onDetach;
};

struct Extension;
struct Definition;

struct CardState {
    winrt::com_ptr<Pal::IPaletteTemplateContent> content;
    std::wstring templateJson, dataJson;
};

struct Provider {
    UINT64 handle = 0;
    std::wstring id, name, description, extId;
    std::wstring glyph, font, iconPath;
    bool zeroState = false;
    std::vector<std::wstring> kinds, containedKinds, itemKinds;
    ProviderCallbacks cb;

    winrt::com_ptr<Pal::IPaletteItemFactory> factory;
    winrt::com_ptr<Definition> def;

    std::mutex m;
    std::vector<winrt::com_ptr<Pal::IPaletteItemView>> staticItems;
    // Item lookup (GetItem/TryGetItem): the static items plus the latest query's results only.
    std::map<std::wstring, winrt::com_ptr<Pal::IPaletteItemView>> staticCache, resultCache;
    UINT64 resultQuery = 0;  // query whose results are in resultCache
    std::map<std::wstring, CardState> cards;
    std::vector<Extension*> extensions;  // weak, removed in ~Extension

    // Calls into the provider's callbacks, so unregistering can wait for them to finish.
    std::mutex cbLock;
    std::condition_variable cbIdle;
    int inFlight = 0;
    bool closed = false;
};

static thread_local Provider* t_inCallbackOf = nullptr;

// Run f (which calls p->cb.*) unless the provider is being unregistered.
template <class F>
static void CallProvider(Provider* p, F&& f) {
    {
        std::lock_guard l(p->cbLock);
        if (p->closed) return;
        p->inFlight++;
    }
    Provider* prev = t_inCallbackOf;
    t_inCallbackOf = p;
    try {
        f();
    } catch (...) {
    }
    t_inCallbackOf = prev;
    {
        std::lock_guard l(p->cbLock);
        p->inFlight--;
    }
    p->cbIdle.notify_all();
}
// Stop new callbacks and wait for running ones. Called from inside one of its own callbacks, it
// waits for the others only.
static void CloseProviderCallbacks(Provider* p) {
    std::unique_lock l(p->cbLock);
    p->closed = true;
    int self = t_inCallbackOf == p ? 1 : 0;
    p->cbIdle.wait(l, [&] { return p->inFlight <= self; });
}

static std::mutex g_providersLock;
[[clang::no_destroy]] static std::vector<std::shared_ptr<Provider>> g_providers;  // emptied at uninit
static std::atomic<UINT64> g_nextHandle{0x5E00};

static std::shared_ptr<Provider> FindProvider(UINT64 h) {
    std::lock_guard l(g_providersLock);
    for (auto& p : g_providers)
        if (p->handle == h) return p;
    return nullptr;
}
static std::shared_ptr<Provider> FindProviderByExtId(winrt::hstring const& ext) {
    std::lock_guard l(g_providersLock);
    for (auto& p : g_providers)
        if (ext == p->extId) return p;
    return nullptr;
}
static std::vector<std::shared_ptr<Provider>> ProvidersSnapshot() {
    std::lock_guard l(g_providersLock);
    return g_providers;
}

// ---------------------------------------------------------------------------
// JSON -> native PaletteItem
// ---------------------------------------------------------------------------
static std::wstring JStr(wdj::JsonObject const& o, const wchar_t* k, std::wstring def = L"") {
    if (!o.HasKey(k)) return def;
    auto v = o.GetNamedValue(k);
    switch (v.ValueType()) {
    case wdj::JsonValueType::String: return std::wstring(v.GetString());
    case wdj::JsonValueType::Null: return def;
    default: return std::wstring(v.Stringify());
    }
}
static std::vector<std::wstring> JStrArr(wdj::JsonObject const& o, const wchar_t* k) {
    std::vector<std::wstring> r;
    if (!o.HasKey(k)) return r;
    auto v = o.GetNamedValue(k);
    if (v.ValueType() == wdj::JsonValueType::String) {
        r.emplace_back(v.GetString());
    } else if (v.ValueType() == wdj::JsonValueType::Array) {
        for (auto e : v.GetArray())
            if (e.ValueType() == wdj::JsonValueType::String) r.emplace_back(e.GetString());
    }
    return r;
}
static wf::IInspectable JsonToBoxed(wdj::IJsonValue const& v) {
    switch (v.ValueType()) {
    case wdj::JsonValueType::String: return winrt::box_value(v.GetString());
    case wdj::JsonValueType::Number: return winrt::box_value(v.GetNumber());
    case wdj::JsonValueType::Boolean: return winrt::box_value(v.GetBoolean());
    case wdj::JsonValueType::Null: return nullptr;
    default: return winrt::box_value(v.Stringify());
    }
}

static winrt::com_ptr<Pal::IPaletteIconData> MakeIcon(std::wstring const& glyph, std::wstring const& font,
                                                      std::wstring const& uriOrPath) {
    winrt::com_ptr<Pal::IPaletteIconData> icon;
    auto* st = CACHED_FACTORY(IPaletteIconDataStatics, L"Windows.UI.Palettes.PaletteIconData");
    if (!st) return icon;
    try {
        if (!glyph.empty()) {
            winrt::hstring g(glyph), f(font.empty() ? L"Segoe Fluent Icons" : font);
            st->FromGlyph2(H(g), H(f), icon.put());
        } else if (!uriOrPath.empty()) {
            std::wstring u = uriOrPath;
            if (u.find(L"://") == std::wstring::npos && u.find(L":") == 1) {  // C:\path
                wchar_t buf[2048];
                DWORD n = ARRAYSIZE(buf);
                if (SUCCEEDED(UrlCreateFromPathW(u.c_str(), buf, &n, 0))) u = buf;
            }
            wf::Uri uri(u);
            st->FromUri((IInspectable*)winrt::get_abi(uri), icon.put());
        }
    } catch (...) {
        Wh_Log(L"bad icon '%s'", uriOrPath.c_str());
    }
    return icon;
}
static winrt::com_ptr<Pal::IPaletteIconData> MakeIconJson(wdj::IJsonValue const& v) {
    if (v.ValueType() == wdj::JsonValueType::String) {
        std::wstring s(v.GetString());
        if (s.size() <= 2) return MakeIcon(s, L"", L"");
        return MakeIcon(L"", L"", s);
    }
    if (v.ValueType() == wdj::JsonValueType::Object) {
        auto o = v.GetObject();
        std::wstring uri = JStr(o, L"uri");
        if (uri.empty()) uri = JStr(o, L"path");
        return MakeIcon(JStr(o, L"glyph"), JStr(o, L"font"), uri);
    }
    return nullptr;
}

// Runs on a pool thread. The clipboard needs an owner window for SetClipboardData to stick.
// secret: keep it out of clipboard history and cloud sync (Windows checks for these formats).
static void CopyToClipboard(std::wstring const& text, bool secret) {
    HWND owner = CreateWindowExW(0, L"STATIC", L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, nullptr, nullptr);
    bool opened = false;
    for (int i = 0; i < 10 && !(opened = OpenClipboard(owner)); i++) Sleep(20);  // another app may hold it
    if (opened) {
        EmptyClipboard();
        size_t bytes = (text.size() + 1) * sizeof(wchar_t);
        HGLOBAL g = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (g) {
            memcpy(GlobalLock(g), text.c_str(), bytes);
            GlobalUnlock(g);
            if (!SetClipboardData(CF_UNICODETEXT, g)) GlobalFree(g);
        }
        for (auto format : {L"CanIncludeInClipboardHistory", L"CanUploadToCloudClipboard"})
            if (HGLOBAL no = secret ? GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, sizeof(DWORD)) : nullptr)
                if (!SetClipboardData(RegisterClipboardFormatW(format), no)) GlobalFree(no);
        CloseClipboard();
    }
    if (owner) DestroyWindow(owner);
}

// Runs on a pool thread, in a temporary STA as ShellExecute expects.
static void RunCommand(std::wstring const& cmd, std::wstring const& args, std::wstring const& dir) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    ShellExecuteW(nullptr, L"open", cmd.c_str(), args.empty() ? nullptr : args.c_str(),
                  dir.empty() ? nullptr : dir.c_str(), SW_SHOWNORMAL);
    if (SUCCEEDED(hr)) CoUninitialize();
}

static void DispatchInvoke(std::shared_ptr<Provider> const& p, std::wstring const& item, std::wstring const& action,
                           std::wstring const& data, std::wstring const& inputs) {
    Wh_Log(L"[%s] invoke item=%s action=%s data=%s inputs=%s", p->id.c_str(), item.c_str(), action.c_str(),
         data.c_str(), inputs.c_str());
    if (!p->cb.onInvoke) return;
    Submit([p, item, action, data, inputs] {
        CallProvider(p.get(), [&] { p->cb.onInvoke(item, action, data, inputs); });
    });
}

static winrt::com_ptr<::IUnknown> MakeCardContent(std::shared_ptr<Provider> const& p, std::wstring const& itemId) {
    std::wstring tmpl, data;
    {
        std::lock_guard l(p->m);
        auto it = p->cards.find(itemId);
        if (it == p->cards.end()) return nullptr;
        tmpl = it->second.templateJson;
        data = it->second.dataJson;
    }
    auto* f = CACHED_FACTORY(IPaletteTemplateContentFactory, L"Windows.UI.Palettes.PaletteTemplateContent");
    if (!f) return nullptr;
    winrt::com_ptr<TemplateActionDelegate> act;
    act.attach(new TemplateActionDelegate());
    std::weak_ptr<Provider> wp = p;
    act->fn = [wp, itemId](HSTRING a, HSTRING d, HSTRING in) {
        if (auto p = wp.lock())
            DispatchInvoke(p, itemId, std::wstring(FromH(a)), std::wstring(FromH(d)), std::wstring(FromH(in)));
    };
    winrt::com_ptr<Pal::IPaletteTemplateContent> content;
    if (FAILED(f->CreateInstance(act.get(), content.put())) || !content) return nullptr;
    winrt::hstring ht(tmpl), hd(data);
    content->put_TemplateJson(H(ht));
    content->put_DataJson(H(hd));
    {
        std::lock_guard l(p->m);
        p->cards[itemId].content = content;
    }
    winrt::com_ptr<::IUnknown> asContent;
    content->QueryInterface(Pal::IID_IPaletteContent, asContent.put_void());
    Wh_Log(L"[%s] card content created for %s", p->id.c_str(), itemId.c_str());
    return asContent;
}

static winrt::com_ptr<Pal::IPaletteItemView> BuildItem(std::shared_ptr<Provider> const& p, wdj::JsonObject const& o,
                                                       int index) {
    winrt::com_ptr<Pal::IPaletteItemView> view;
    if (!p->factory) return view;
    std::wstring title = JStr(o, L"title");
    std::wstring id = JStr(o, L"id");
    if (id.empty()) id = L"item" + std::to_wstring(index) + L"-" + title;

    auto kindsV = JStrArr(o, L"kinds");
    if (kindsV.empty()) kindsV = p->itemKinds;
    auto kinds = MakeKinds(kindsV);

    winrt::com_ptr<Pal::IPaletteItem> item;
    winrt::hstring hid(id);
    HRESULT hr = kinds ? p->factory->Create2(H(hid), kinds.get(), item.put()) : p->factory->Create(H(hid), item.put());
    if (FAILED(hr) || !item) {
        Wh_Log(L"[%s] PaletteItemFactory.Create failed %08lx", p->id.c_str(), hr);
        return view;
    }

    winrt::hstring ht(title);
    item->put_Title(H(ht));

    auto subs = JStrArr(o, L"subtitle");
    if (!subs.empty()) {
        std::vector<wf::IInspectable> boxes;
        std::vector<IInspectable*> raw;
        for (auto& s : subs) boxes.push_back(winrt::box_value(winrt::hstring(s)));
        for (auto& b : boxes) raw.push_back((IInspectable*)winrt::get_abi(b));
        item->put_Subtitle((UINT32)raw.size(), raw.data());
    }

    if (o.HasKey(L"icon")) {
        if (auto icon = MakeIconJson(o.GetNamedValue(L"icon"))) item->put_Icon(icon.get());
    } else if (auto icon = MakeIcon(p->glyph, p->font, p->iconPath)) {
        item->put_Icon(icon.get());
    }
    if (o.HasKey(L"iconOverlay"))
        if (auto icon = MakeIconJson(o.GetNamedValue(L"iconOverlay"))) item->put_IconOverlay(icon.get());

    if (o.HasKey(L"tags") && o.GetNamedValue(L"tags").ValueType() == wdj::JsonValueType::Array) {
        auto* tf = CACHED_FACTORY(IPaletteTagFactory, L"Windows.UI.Palettes.PaletteTag");
        std::vector<winrt::com_ptr<Pal::IPaletteTag>> tags;
        for (auto tv : o.GetNamedArray(L"tags")) {
            if (!tf || tv.ValueType() != wdj::JsonValueType::Object) continue;
            auto to = tv.GetObject();
            winrt::com_ptr<Pal::IPaletteIconData> ti;
            if (to.HasKey(L"icon")) ti = MakeIconJson(to.GetNamedValue(L"icon"));
            winrt::hstring tt(JStr(to, L"text")), tip(JStr(to, L"tooltip"));
            winrt::com_ptr<Pal::IPaletteTag> tag;
            if (SUCCEEDED(tf->CreateInstance(ti.get(), H(tt), H(tip), tag.put()))) tags.push_back(tag);
        }
        std::vector<Pal::IPaletteTag*> raw;
        for (auto& t : tags) raw.push_back(t.get());
        if (!raw.empty()) item->put_Tags((UINT32)raw.size(), raw.data());
    }

    // Properties (score + arbitrary).
    winrt::com_ptr<IInspectable> propsRaw;
    if (SUCCEEDED(item->get_Properties(propsRaw.put())) && propsRaw) {
        wfc::IMap<winrt::hstring, wf::IInspectable> props{nullptr};
        winrt::copy_from_abi(props, propsRaw.get());
        try {
            if (o.HasKey(L"score")) props.Insert(L"Score", winrt::box_value(o.GetNamedNumber(L"score")));
            if (o.HasKey(L"properties") && o.GetNamedValue(L"properties").ValueType() == wdj::JsonValueType::Object)
                for (auto kv : o.GetNamedObject(L"properties")) props.Insert(kv.Key(), JsonToBoxed(kv.Value()));
        } catch (...) {
            Wh_Log(L"[%s] failed to set properties on %s", p->id.c_str(), id.c_str());
        }
    }

    // Action.
    std::wstring type = L"callback";
    wdj::JsonObject action{nullptr};
    if (o.HasKey(L"action") && o.GetNamedValue(L"action").ValueType() == wdj::JsonValueType::Object) {
        action = o.GetNamedObject(L"action");
        type = JStr(action, L"type", L"callback");
    }
    std::weak_ptr<Provider> wp = p;
    auto makeDelegateInvoker = [&](std::function<void(Pal::IPaletteQuery*)> fn) {
        winrt::com_ptr<Pal::IPaletteInvoker> inv;
        auto* df = CACHED_FACTORY(IPaletteDelegateInvokerFactory, L"Windows.UI.Palettes.PaletteDelegateInvoker");
        if (!df) return inv;
        winrt::com_ptr<InvokeDelegate> d;
        d.attach(new InvokeDelegate());
        d->fn = std::move(fn);
        winrt::com_ptr<IInspectable> di;
        if (SUCCEEDED(df->CreateInstance(d.get(), (Pal::IPaletteDelegateInvoker**)di.put())) && di)
            di->QueryInterface(Pal::IID_IPaletteInvoker, inv.put_void());
        return inv;
    };
    winrt::com_ptr<Pal::IPaletteInvoker> invoker;
    if (type == L"uri") {
        auto* uf = CACHED_FACTORY(IPaletteUriInvokerFactory, L"Windows.UI.Palettes.PaletteUriInvoker");
        try {
            wf::Uri uri(JStr(action, L"uri"));
            winrt::com_ptr<IInspectable> ui;
            if (uf && SUCCEEDED(uf->CreateInstance((IInspectable*)winrt::get_abi(uri), (Pal::IPaletteUriInvoker**)ui.put())) && ui)
                ui->QueryInterface(Pal::IID_IPaletteInvoker, invoker.put_void());
        } catch (...) {
            Wh_Log(L"[%s] bad uri on %s", p->id.c_str(), id.c_str());
        }
    } else if (type == L"run") {
        std::wstring cmd = JStr(action, L"command"), args = JStr(action, L"args"), dir = JStr(action, L"cwd");
        invoker = makeDelegateInvoker([cmd, args, dir](Pal::IPaletteQuery*) {
            Submit([cmd, args, dir] { RunCommand(cmd, args, dir); });
        });
    } else if (type == L"copy") {
        std::wstring text = JStr(action, L"text", title);
        bool secret = JStr(action, L"secret") == L"true";
        invoker = makeDelegateInvoker([text, secret](Pal::IPaletteQuery*) { Submit([text, secret] { CopyToClipboard(text, secret); }); });
    } else if (type == L"toggle") {
        bool on = action.HasKey(L"isToggled") && action.GetNamedBoolean(L"isToggled");
        auto inner = makeDelegateInvoker([wp, id, on](Pal::IPaletteQuery*) {
            if (auto p = wp.lock()) DispatchInvoke(p, id, L"toggle", on ? L"false" : L"true", L"");
        });
        auto* tf = CACHED_FACTORY(IPaletteToggleInvokerFactory, L"Windows.UI.Palettes.PaletteToggleInvoker");
        winrt::com_ptr<IInspectable> ti;
        if (tf && inner && SUCCEEDED(tf->CreateInstance(inner.get(), on, (Pal::IPaletteToggleInvoker**)ti.put())) && ti)
            ti->QueryInterface(Pal::IID_IPaletteInvoker, invoker.put_void());
    } else if (type != L"none") {
        invoker = makeDelegateInvoker([wp, id](Pal::IPaletteQuery*) {
            if (auto p = wp.lock()) DispatchInvoke(p, id, L"invoke", L"", L"");
        });
    }
    if (invoker) item->put_Invoker(invoker.get());

    // Card.
    if (o.HasKey(L"card") && o.GetNamedValue(L"card").ValueType() == wdj::JsonValueType::Object) {
        auto card = o.GetNamedObject(L"card");
        std::wstring tmpl = JStr(card, L"template"), data = JStr(card, L"data", L"{}");
        {
            std::lock_guard l(p->m);
            auto& cs = p->cards[id];
            cs.templateJson = tmpl;
            cs.dataJson = data;
            cs.content = nullptr;
        }
        winrt::com_ptr<ContentDelegate> cd;
        cd.attach(new ContentDelegate());
        cd->fn = [wp](winrt::hstring const& itemId) -> winrt::com_ptr<::IUnknown> {
            if (auto p = wp.lock()) return MakeCardContent(p, std::wstring(itemId));
            return nullptr;
        };
        item->put_ContentDelegate(cd.get());
    }

    if (FAILED(item->GetView(view.put()))) view = nullptr;
    return view;
}

struct BuiltItem {
    std::wstring id;
    winrt::com_ptr<Pal::IPaletteItemView> view;
};

static winrt::com_ptr<Pal::IPaletteItemView> FindItemView(Provider* p, std::wstring const& id) {
    std::lock_guard l(p->m);
    if (auto it = p->resultCache.find(id); it != p->resultCache.end()) return it->second;
    if (auto it = p->staticCache.find(id); it != p->staticCache.end()) return it->second;
    return nullptr;
}

// Drop card state for items that are in neither cache any more. Caller holds p->m.
static void PruneCards(Provider* p) {
    std::erase_if(p->cards, [&](auto const& kv) {
        return !p->resultCache.contains(kv.first) && !p->staticCache.contains(kv.first);
    });
}

static std::vector<BuiltItem> BuildItems(std::shared_ptr<Provider> const& p, std::wstring const& json) {
    std::vector<BuiltItem> out;
    try {
        auto v = wdj::JsonValue::Parse(json);
        wdj::JsonArray arr{nullptr};
        if (v.ValueType() == wdj::JsonValueType::Array)
            arr = v.GetArray();
        else if (v.ValueType() == wdj::JsonValueType::Object && v.GetObject().HasKey(L"items"))
            arr = v.GetObject().GetNamedArray(L"items");
        else if (v.ValueType() == wdj::JsonValueType::Object) {
            arr = wdj::JsonArray();
            arr.Append(v);
        }
        int i = 0;
        if (arr)
            for (auto e : arr) {
                if (e.ValueType() == wdj::JsonValueType::Object) {
                    auto o = e.GetObject();
                    std::wstring id = JStr(o, L"id");
                    if (id.empty()) id = L"item" + std::to_wstring(i) + L"-" + JStr(o, L"title");
                    if (auto view = BuildItem(p, o, i)) out.push_back({id, view});
                }
                i++;
            }
    } catch (winrt::hresult_error const& e) {
        Wh_Log(L"[%s] bad items JSON: %s", p->id.c_str(), e.message().c_str());
    } catch (...) {
        Wh_Log(L"[%s] bad items JSON", p->id.c_str());
    }
    return out;
}

// ---------------------------------------------------------------------------
// Queries
// ---------------------------------------------------------------------------
struct Query {
    UINT64 handle;
    std::weak_ptr<Provider> provider;
    winrt::com_ptr<Pal::IPaletteQuery> query;
    winrt::com_ptr<ResultsOp> op;
    std::mutex m;
    std::vector<winrt::com_ptr<Pal::IPaletteItemView>> items;
    std::atomic<PTP_TIMER> timer{nullptr};
    std::atomic<bool> finished{false};
};
static std::mutex g_queriesLock;
[[clang::no_destroy]] static std::map<UINT64, std::shared_ptr<Query>> g_queries;  // emptied at uninit
static std::atomic<UINT64> g_nextQuery{1};

// Remove the query from the table and stop its timeout. Exactly one caller gets true.
static bool RetireQuery(std::shared_ptr<Query> const& q) {
    if (q->finished.exchange(true)) return false;
    {
        std::lock_guard l(g_queriesLock);
        g_queries.erase(q->handle);
    }
    if (PTP_TIMER t = q->timer.exchange(nullptr)) {
        SetThreadpoolTimer(t, nullptr, 0, 0);
        CloseThreadpoolTimer(t);  // safe from inside its own callback too
    }
    return true;
}

static void FinishQuery(std::shared_ptr<Query> const& q, const wchar_t* why) {
    if (!RetireQuery(q)) return;
    std::vector<winrt::com_ptr<Pal::IPaletteItemView>> items;
    {
        std::lock_guard l(q->m);
        items = q->items;
    }
    winrt::com_ptr<Pal::IPaletteQueryResults> results;
    auto* rf = CACHED_FACTORY(IPaletteQueryResultsFactory, L"Windows.UI.Palettes.PaletteQueryResults");
    HRESULT hr = rf ? rf->CreateInstance(q->query.get(), results.put()) : E_FAIL;
    winrt::com_ptr<Pal::IPaletteQueryResultsView> view;
    if (SUCCEEDED(hr) && results) {
        std::vector<Pal::IPaletteItemView*> raw;
        for (auto& i : items) raw.push_back(i.get());
        results->put_Items((UINT32)raw.size(), raw.data());
        results->put_HasMoreItems(false);
        hr = results->GetView(view.put());
    }
    auto p = q->provider.lock();
    Wh_Log(L"[%s] query %llu finished (%s): %zu items, hr=%08lx", p ? p->id.c_str() : L"?", q->handle, why,
        items.size(), hr);
    if (view)
        q->op->Finish(AS_Completed, view.get());
    else
        q->op->Finish(AS_Error, nullptr, FAILED(hr) ? hr : E_FAIL);
}

static std::shared_ptr<Query> FindQuery(UINT64 h) {
    std::lock_guard l(g_queriesLock);
    auto it = g_queries.find(h);
    return it == g_queries.end() ? nullptr : it->second;
}

static bool SubmitResults(UINT64 qh, std::wstring const& json, bool done) {
    auto q = FindQuery(qh);
    if (!q) return false;
    auto p = q->provider.lock();
    if (!p) return false;
    auto built = BuildItems(p, json);
    {
        // Keep only the newest query's items for lookups (and their cards).
        std::lock_guard l(p->m);
        if (q->handle > p->resultQuery) {
            p->resultQuery = q->handle;
            p->resultCache.clear();
        }
        if (q->handle == p->resultQuery)
            for (auto& b : built) p->resultCache[b.id] = b.view;
        PruneCards(p.get());
    }
    std::vector<winrt::com_ptr<Pal::IPaletteItemView>> items;
    for (auto& b : built) items.push_back(b.view);
    {
        std::lock_guard l(q->m);
        for (auto& i : items) q->items.push_back(i);
    }
    if (done) {
        FinishQuery(q, L"done");
    } else if (!items.empty()) {
        // Stream partial results as progress.
        auto* pf = CACHED_FACTORY(IPaletteQueryProgressFactory, L"Windows.UI.Palettes.PaletteQueryProgress");
        if (pf) {
            std::vector<Pal::IPaletteItemView*> raw;
            for (auto& i : items) raw.push_back(i.get());
            winrt::com_ptr<IInspectable> prog;
            if (SUCCEEDED(pf->CreateInstance((UINT32)raw.size(), raw.data(), nullptr, (Pal::IPaletteQueryProgress**)prog.put())) && prog)
                q->op->ReportProgress(prog.get());
        }
    }
    return true;
}

static std::wstring QueryText(Pal::IPaletteQuery* q, std::wstring& jsonOut) {
    std::wstring text;
    winrt::hstring json;
    if (SUCCEEDED(q->ToJson((HSTRING*)winrt::put_abi(json)))) jsonOut = std::wstring(json);
    UINT32 n = 0;
    IInspectable** args = nullptr;
    if (SUCCEEDED(q->get_Arguments(&n, &args)) && args) {
        for (UINT32 i = 0; i < n; i++) {
            if (!args[i]) continue;
            if (text.empty()) {
                wf::IInspectable a{nullptr};
                winrt::copy_from_abi(a, args[i]);
                if (auto pv = a.try_as<wf::IPropertyValue>(); pv && pv.Type() == wf::PropertyType::String)
                    text = std::wstring(pv.GetString());
            }
            args[i]->Release();
        }
        CoTaskMemFree(args);
    }
    if (text.empty() && !jsonOut.empty()) {
        // Fall back to the JSON form: first string inside "Arguments"/"arguments", else "Query"/"text".
        try {
            auto o = wdj::JsonObject::Parse(jsonOut);
            for (auto k : {L"Arguments", L"arguments"}) {
                if (o.HasKey(k) && o.GetNamedValue(k).ValueType() == wdj::JsonValueType::Array)
                    for (auto e : o.GetNamedArray(k)) {
                        if (e.ValueType() == wdj::JsonValueType::String) return std::wstring(e.GetString());
                        if (e.ValueType() == wdj::JsonValueType::Object) {
                            auto eo = e.GetObject();
                            for (auto kk : {L"Value", L"value", L"Text", L"text"})
                                if (eo.HasKey(kk) && eo.GetNamedValue(kk).ValueType() == wdj::JsonValueType::String)
                                    return std::wstring(eo.GetNamedString(kk));
                        }
                    }
            }
            for (auto k : {L"Query", L"query", L"Text", L"text"})
                if (o.HasKey(k) && o.GetNamedValue(k).ValueType() == wdj::JsonValueType::String)
                    return std::wstring(o.GetNamedString(k));
        } catch (...) {
        }
    }
    return text;
}

static VOID CALLBACK QueryTimeout(PTP_CALLBACK_INSTANCE, PVOID ctx, PTP_TIMER) {
    if (auto q = FindQuery((UINT64)(UINT_PTR)ctx)) FinishQuery(q, L"timeout");
}

static IAsyncOpWithProgressRaw* StartQuery(std::shared_ptr<Provider> const& p, Pal::IPaletteQuery* pq) {
    auto q = std::make_shared<Query>();
    q->handle = g_nextQuery++;
    q->provider = p;
    q->query.copy_from(pq);
    q->op.attach(new ResultsOp());
    std::weak_ptr<Query> wq = q;
    q->op->onCancel = [wq] {
        // Called on Windows' thread: retire here, tell the provider from the pool.
        auto q = wq.lock();
        if (!q || !RetireQuery(q)) return;
        if (auto p = q->provider.lock(); p && p->cb.onCancel) {
            UINT64 h = q->handle;
            Submit([p, h] { CallProvider(p.get(), [&] { p->cb.onCancel(h); }); });
        }
    };
    std::wstring json;
    std::wstring text = QueryText(pq, json);
    INT32 mode = 0;
    pq->get_Mode(&mode);
    Wh_Log(L"[%s] query %llu mode=%d text='%s' json=%s", p->id.c_str(), q->handle, mode, text.c_str(), json.c_str());

    IAsyncOpWithProgressRaw* ret = static_cast<IAsyncOpWithProgressRaw*>(q->op.get());
    ret->AddRef();

    bool started = false;
    if (p->cb.onQuery && (!text.empty() || p->zeroState)) {
        // Arm the timeout before the query is visible to anything that could retire it.
        if (PTP_TIMER t = PoolTimer(QueryTimeout, (void*)(UINT_PTR)q->handle)) {
            q->timer = t;
            ArmTimer(t, g_settings.queryTimeoutMs);
        }
        std::lock_guard l(g_queriesLock);
        if (g_alive) {  // checked under the lock uninit takes before draining the table
            g_queries[q->handle] = q;
            started = true;
        }
    }
    if (!started) {
        FinishQuery(q, L"skipped");  // also closes the timer
        return ret;
    }
    // Never run provider code on Windows' thread.
    UINT64 h = q->handle;
    if (!Submit([p, h, text, json] { CallProvider(p.get(), [&] { p->cb.onQuery(h, text, json); }); }))
        FinishQuery(q, L"shutting down");
    return ret;
}

// ---------------------------------------------------------------------------
// IPaletteItemSourceExtension
// ---------------------------------------------------------------------------
struct Extension final : LiveToken, Pal::IPaletteItemSourceExtension {
    IMPL_REFCOUNT
    IMPL_INSPECTABLE(L"Windhawk.SearchMenuExtensions.ItemSource")
    std::weak_ptr<Provider> provider;
    winrt::com_ptr<Pal::IPaletteExtensionHost> host;
    std::mutex m;
    std::map<INT64, winrt::com_ptr<::IUnknown>> handlers;
    INT64 nextToken = 1;

    explicit Extension(std::shared_ptr<Provider> const& p) : provider(p) {
        std::lock_guard l(p->m);
        p->extensions.push_back(this);
    }
    ~Extension() {
        if (auto p = provider.lock()) {
            std::lock_guard l(p->m);
            std::erase(p->extensions, this);
        }
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IInspectable || riid == Pal::IID_IPaletteItemSourceExtension ||
            riid == IID_IAgileObject_) {
            *ppv = static_cast<Pal::IPaletteItemSourceExtension*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE Initialize(Pal::IPaletteItemFactory*, Pal::IPaletteExtensionHost* h) override {
        host.copy_from(h);
        auto p = provider.lock();
        Wh_Log(L"[%s] Initialize", p ? p->id.c_str() : L"?");
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetItem(HSTRING id, Pal::IPaletteItemView** result) override {
        *result = nullptr;
        auto p = provider.lock();
        if (!p) return S_OK;
        std::wstring k(FromH(id));
        Wh_Log(L"[%s] GetItem %s", p->id.c_str(), k.c_str());
        if (auto v = FindItemView(p.get(), k)) v.copy_to(result);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetItems(UINT32* n, Pal::IPaletteItemView*** result) override {
        *n = 0;
        *result = nullptr;
        auto p = provider.lock();
        if (!p || !g_alive) return S_OK;
        std::lock_guard l(p->m);
        Wh_Log(L"[%s] GetItems -> %zu", p->id.c_str(), p->staticItems.size());
        if (p->staticItems.empty()) return S_OK;
        auto** arr = (Pal::IPaletteItemView**)CoTaskMemAlloc(sizeof(void*) * p->staticItems.size());
        if (!arr) return E_OUTOFMEMORY;
        for (size_t i = 0; i < p->staticItems.size(); i++) p->staticItems[i].copy_to(&arr[i]);
        *n = (UINT32)p->staticItems.size();
        *result = arr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ExecuteQueryAsync(Pal::IPaletteQuery* query, IInspectable** operation) override {
        auto p = provider.lock();
        if (!p) {
            auto* op = new ResultsOp();
            op->Finish(AS_Error, nullptr, E_ABORT);
            *operation = static_cast<IAsyncOpWithProgressRaw*>(op);
            return S_OK;
        }
        *operation = StartQuery(p, query);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ReportItemAnalyticsAsync(UINT32, Pal::IPaletteItemAnalytics**, IInspectable** op) override {
        *op = static_cast<IAsyncActionRaw*>(new DoneAction());
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ReportConversationAnalyticsAsync(UINT32, Pal::IPaletteItemAnalytics**, IInspectable** op) override {
        *op = static_cast<IAsyncActionRaw*>(new DoneAction());
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE add_ItemsChanged(IInspectable* handler, INT64* token) override {
        std::lock_guard l(m);
        *token = nextToken++;
        handlers[*token].copy_from((::IUnknown*)handler);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE remove_ItemsChanged(INT64 token) override {
        std::lock_guard l(m);
        handlers.erase(token);
        return S_OK;
    }
    void RaiseItemsChanged() {
        std::vector<winrt::com_ptr<::IUnknown>> hs;
        {
            std::lock_guard l(m);
            for (auto& [k, h] : handlers) hs.push_back(h);
        }
        for (auto& h : hs) ((IHandler2Ptr*)h.get())->Invoke(static_cast<Pal::IPaletteItemSourceExtension*>(this), nullptr);
    }
};

// ---------------------------------------------------------------------------
// IPaletteExtensionDefinition
// ---------------------------------------------------------------------------
struct Definition final : LiveToken, Pal::IPaletteExtensionDefinition {
    IMPL_REFCOUNT
    IMPL_INSPECTABLE(L"Windows.UI.Palettes.PaletteExtensionDefinition")
    std::weak_ptr<Provider> provider;
    winrt::hstring extId, name, description;
    winrt::com_ptr<Pal::IPaletteItemFactory> factory;
    winrt::com_ptr<Pal::IPaletteKinds> kinds, contained;
    winrt::com_ptr<Pal::IPaletteIconData> icon;
    wfc::IMap<winrt::hstring, wf::IInspectable> props = wfc::PropertySet();  // Windows-implemented, no code of ours

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == IID_IUnknown || riid == kIID_IInspectable || riid == Pal::IID_IPaletteExtensionDefinition ||
            riid == IID_IAgileObject_) {
            *ppv = static_cast<Pal::IPaletteExtensionDefinition*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE CreateExtension(Pal::IPaletteExtensionHost* host, Pal::IPaletteItemSourceExtension** result) override {
        *result = nullptr;
        auto p = provider.lock();
        Wh_Log(L"CreateExtension for %s (provider %s)", extId.c_str(), p ? L"alive" : L"gone");
        if (!p || !g_alive) return E_ABORT;
        auto* e = new Extension(p);
        e->host.copy_from(host);
        *result = e;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_ItemFactory(Pal::IPaletteItemFactory** v) override { factory.copy_to(v); return S_OK; }
    HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* v) override { return DupH(extId, v); }
    HRESULT STDMETHODCALLTYPE get_PackageFamilyName(HSTRING* v) override { return DupH(L"Windhawk.SearchMenuExtensions_windhawk", v); }
    HRESULT STDMETHODCALLTYPE get_ApplicationId(HSTRING* v) override { return DupH(L"Windhawk.SearchMenuExtensions_windhawk!App", v); }
    HRESULT STDMETHODCALLTYPE get_Icon(Pal::IPaletteIconData** v) override { icon.copy_to(v); return S_OK; }
    HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* v) override { return DupH(name, v); }
    HRESULT STDMETHODCALLTYPE get_Description(HSTRING* v) override { return DupH(description, v); }
    HRESULT STDMETHODCALLTYPE get_AcceptedKindSpecs(UINT32* n, HSTRING** v) override { *n = 0; *v = nullptr; return S_OK; }
    HRESULT STDMETHODCALLTYPE get_Publisher(HSTRING* v) override { return DupH(L"windhawk", v); }
    HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** v) override {
        *v = (IInspectable*)winrt::detach_abi(wfc::IMap<winrt::hstring, wf::IInspectable>(props));
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_Kinds(Pal::IPaletteKinds** v) override { kinds.copy_to(v); return S_OK; }
    HRESULT STDMETHODCALLTYPE get_ContainedKinds(Pal::IPaletteKinds** v) override { contained.copy_to(v); return S_OK; }
};

// ---------------------------------------------------------------------------
// Catalog hooks. The functions behind the vtable slots of PaletteCatalog (in OSClient.API.dll)
// are hooked through Windhawk. Each hook checks that `self` really is the catalog class it was
// set up for, so a shared (identical-code-folded) function on another class is passed through.
// ---------------------------------------------------------------------------
using GetPalette_t = HRESULT(STDMETHODCALLTYPE*)(void*, HSTRING, void**);
using GetPalettes_t = HRESULT(STDMETHODCALLTYPE*)(void*, UINT32*, void***);
using AddChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, ::IUnknown*, INT64*);
using RemoveChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, INT64);
using OpenDefault_t = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
using TryGetItem_t = HRESULT(STDMETHODCALLTYPE*)(void*, HSTRING, HSTRING, void**);
using GetOrdered_t = void(STDMETHODCALLTYPE*)(void*, HSTRING, UINT32*, void***);
using IsEnabled_t = BOOL(STDMETHODCALLTYPE*)(void*, HSTRING);

static GetPalette_t o_GetPalette;
static GetPalettes_t o_GetPalettes;
static AddChanged_t o_AddChanged;
static RemoveChanged_t o_RemoveChanged;
static TryGetItem_t o_TryGetItem;
static GetOrdered_t o_GetOrdered;
static IsEnabled_t o_IsEnabled;
static IsEnabled_t o_IsUserDisabled;

// vtables of the objects the hooks were set up for
static void* g_staticsVt;
static void* g_catalogVt;
static void* g_privateVt;
static inline bool Is(void* self, void* vt) { return vt && self && *(void**)self == vt; }

struct ChangedSub {
    winrt::com_ptr<::IUnknown> catalog;  // IPaletteCatalog*
    winrt::com_ptr<::IUnknown> handler;
    INT64 token;
};
static std::mutex g_subsLock;
[[clang::no_destroy]] static std::vector<ChangedSub> g_subs;  // emptied at uninit

static std::vector<winrt::com_ptr<Definition>> DefinitionsFor(const std::wstring* kind) {
    std::vector<winrt::com_ptr<Definition>> r;
    if (!g_alive) return r;
    for (auto& p : ProvidersSnapshot()) {
        if (!p->def) continue;
        if (kind) {
            bool ok = false;
            for (auto& k : p->kinds)
                if (KindMatches(k, *kind)) ok = true;
            if (!ok) continue;
        }
        r.push_back(p->def);
    }
    return r;
}

static void AppendDefs(UINT32* n, void*** arr, std::vector<winrt::com_ptr<Definition>> const& defs) {
    if (defs.empty()) return;
    UINT32 old = *n;
    void** na = (void**)CoTaskMemAlloc(sizeof(void*) * (old + defs.size()));
    if (!na) return;
    if (old && *arr) memcpy(na, *arr, sizeof(void*) * old);
    for (size_t i = 0; i < defs.size(); i++) {
        defs[i]->AddRef();
        na[old + i] = static_cast<Pal::IPaletteExtensionDefinition*>(defs[i].get());
    }
    if (*arr) CoTaskMemFree(*arr);
    *arr = na;
    *n = old + (UINT32)defs.size();
}

static HRESULT STDMETHODCALLTYPE h_GetPalettes(void* self, UINT32* n, void*** arr) {
    HRESULT hr = o_GetPalettes(self, n, arr);
    if (SUCCEEDED(hr) && Is(self, g_catalogVt)) {
        UINT32 before = *n;
        AppendDefs(n, arr, DefinitionsFor(nullptr));
        Wh_Log(L"GetPalettes: %u native + %u ours", before, *n - before);
    }
    return hr;
}
static HRESULT STDMETHODCALLTYPE h_GetPalette(void* self, HSTRING id, void** result) {
    if (Is(self, g_catalogVt) && g_alive)
        if (auto p = FindProviderByExtId(FromH(id)); p && p->def) {
            Wh_Log(L"GetPalette(%s) -> ours", p->extId.c_str());
            p->def->AddRef();
            *result = static_cast<Pal::IPaletteExtensionDefinition*>(p->def.get());
            return S_OK;
        }
    return o_GetPalette(self, id, result);
}
static HRESULT STDMETHODCALLTYPE h_AddChanged(void* self, ::IUnknown* handler, INT64* token) {
    HRESULT hr = o_AddChanged(self, handler, token);
    if (SUCCEEDED(hr) && handler && g_alive && Is(self, g_catalogVt)) {
        ChangedSub s;
        s.catalog.copy_from((::IUnknown*)self);
        s.handler.copy_from(handler);
        s.token = *token;
        std::lock_guard l(g_subsLock);
        g_subs.push_back(std::move(s));
    }
    return hr;
}
static HRESULT STDMETHODCALLTYPE h_RemoveChanged(void* self, INT64 token) {
    if (Is(self, g_catalogVt)) {
        std::lock_guard l(g_subsLock);
        std::erase_if(g_subs, [&](ChangedSub const& s) { return s.catalog.get() == self && s.token == token; });
    }
    return o_RemoveChanged(self, token);
}
static void STDMETHODCALLTYPE h_GetOrdered(void* self, HSTRING kind, UINT32* n, void*** arr) {
    o_GetOrdered(self, kind, n, arr);
    if (!Is(self, g_privateVt)) return;
    std::wstring k(FromH(kind));
    UINT32 before = *n;
    AppendDefs(n, arr, DefinitionsFor(&k));
    Wh_Log(L"GetOrderedSourceDefinitions(%s): %u native + %u ours", k.c_str(), before, *n - before);
}
static BOOL STDMETHODCALLTYPE h_IsEnabled(void* self, HSTRING id) {
    if (Is(self, g_privateVt) && g_alive && FindProviderByExtId(FromH(id))) return TRUE;
    return o_IsEnabled(self, id);
}
static BOOL STDMETHODCALLTYPE h_IsUserDisabled(void* self, HSTRING id) {
    if (Is(self, g_privateVt) && g_alive && FindProviderByExtId(FromH(id))) return FALSE;
    return o_IsUserDisabled(self, id);
}
static HRESULT STDMETHODCALLTYPE h_TryGetItem(void* self, HSTRING ext, HSTRING item, void** result) {
    if (Is(self, g_staticsVt) && g_alive)
        if (auto p = FindProviderByExtId(FromH(ext))) {
            *result = nullptr;
            if (auto v = FindItemView(p.get(), std::wstring(FromH(item)))) v.copy_to((Pal::IPaletteItemView**)result);
            return S_OK;
        }
    return o_TryGetItem(self, ext, item, result);
}

// Typed so the hook, the original and the target must share one signature.
template <class F>
static bool Hook(void* target, F hook, F* orig, const wchar_t* name) {
    if (!target || !Wh_SetFunctionHook(target, (void*)hook, (void**)orig)) {
        Wh_Log(L"failed to hook %s", name);
        return false;
    }
    return true;
}

// Called from Wh_ModInit: everything is in place when Windhawk applies the hooks after it returns.
static bool SetCatalogHooks() {
    HMODULE mod = LoadLibraryExW(L"OSClient.API.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod) {
        Wh_Log(L"OSClient.API.dll not found - this build has no Windows.UI.Palettes");
        return false;
    }
    using DGAF = HRESULT(WINAPI*)(HSTRING, ::IUnknown**);
    auto dgaf = (DGAF)GetProcAddress(mod, "DllGetActivationFactory");
    if (!dgaf) return false;
    winrt::hstring cls = L"Windows.UI.Palettes.PaletteCatalog";
    winrt::com_ptr<::IUnknown> f;
    HRESULT hr = dgaf(H(cls), f.put());
    winrt::com_ptr<Pal::IPaletteCatalogStatics> statics;
    if (FAILED(hr) || !f || FAILED(f->QueryInterface(Pal::IID_IPaletteCatalogStatics, statics.put_void())) || !statics) {
        Wh_Log(L"PaletteCatalog statics unavailable (%08lx)", hr);
        return false;
    }
    // One catalog instance, to find the catalog class's methods.
    void** svt = *(void***)statics.get();
    winrt::com_ptr<::IUnknown> catalog, priv;
    hr = ((OpenDefault_t)svt[10])(statics.get(), catalog.put_void());
    if (FAILED(hr) || !catalog) {
        Wh_Log(L"PaletteCatalog.OpenDefault failed %08lx", hr);
        return false;
    }
    if (FAILED(catalog->QueryInterface(IID_IPaletteCatalogPrivate, priv.put_void())) || !priv) {
        Wh_Log(L"IPaletteCatalogPrivate missing - unsupported build");
        return false;
    }
    void** cvt = *(void***)catalog.get();
    void** pvt = *(void***)priv.get();
    g_staticsVt = svt;
    g_catalogVt = cvt;
    g_privateVt = pvt;
    bool ok = Hook(svt[14], h_TryGetItem, &o_TryGetItem, L"TryGetItem") &&
              Hook(cvt[6], h_GetPalette, &o_GetPalette, L"GetPalette") &&
              Hook(cvt[7], h_GetPalettes, &o_GetPalettes, L"GetPalettes") &&
              Hook(cvt[8], h_AddChanged, &o_AddChanged, L"add_Changed") &&
              Hook(cvt[9], h_RemoveChanged, &o_RemoveChanged, L"remove_Changed") &&
              Hook(pvt[7], h_GetOrdered, &o_GetOrdered, L"GetOrderedSourceDefinitions") &&
              Hook(pvt[8], h_IsEnabled, &o_IsEnabled, L"IsEnabled") &&
              Hook(pvt[9], h_IsUserDisabled, &o_IsUserDisabled, L"IsUserDisabled");
    if (ok) Wh_Log(L"catalog hooks set");
    return ok;
}

// Ask Windows to re-read the catalog (raises PaletteCatalog.Changed on every subscriber we saw).
static void RaiseCatalogChanged() {
    std::vector<ChangedSub> subs;
    {
        std::lock_guard l(g_subsLock);
        subs = g_subs;
    }
    Wh_Log(L"raising PaletteCatalog.Changed to %zu subscribers", subs.size());
    for (auto& s : subs) {
        try {
            ((IHandler2Ptr*)s.handler.get())->Invoke(s.catalog.get(), nullptr);
        } catch (...) {
        }
    }
}
static std::atomic<PTP_TIMER> g_changeTimer{nullptr};  // debounce; a pool timer, closed with the pool
static VOID CALLBACK ChangeTimerCb(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) { RaiseCatalogChanged(); }
static void ScheduleCatalogChanged() {
    if (PTP_TIMER t = g_changeTimer.load(); t && g_alive) ArmTimer(t, 300);  // re-arming restarts the delay
}

// ---------------------------------------------------------------------------
// Provider registration
// ---------------------------------------------------------------------------
static winrt::com_ptr<Pal::IPaletteItemFactory> MakeFactory(winrt::hstring const& extId) {
    winrt::com_ptr<Pal::IPaletteItemFactory> out;
    auto* um = CACHED_FACTORY(IValueUnmarshalByPropertySet, L"Windows.UI.Palettes.PaletteItemFactory");
    if (!um) return out;
    wfc::PropertySet ps;
    ps.Insert(L"ExtensionId", winrt::box_value(extId));
    HRESULT hr = um->UnmarshalObjectFromPropertySet(winrt::get_abi(ps), out.put_void());
    if (FAILED(hr)) Wh_Log(L"PaletteItemFactory unmarshal failed %08lx", hr);
    return out;
}

static bool ValidId(std::wstring const& id) {
    if (id.empty() || id.size() > 64) return false;
    for (wchar_t c : id)
        if (!(iswalnum(c) || c == L'.' || c == L'_' || c == L'-')) return false;
    return true;
}

static UINT64 RegisterProvider(std::wstring const& json, ProviderCallbacks cb, std::wstring* err) {
    if (!g_alive) {
        if (err) *err = L"library not running";
        return 0;
    }
    auto p = std::make_shared<Provider>();
    try {
        auto o = wdj::JsonObject::Parse(json);
        p->id = JStr(o, L"id");
        p->name = JStr(o, L"name", p->id);
        p->description = JStr(o, L"description");
        p->glyph = JStr(o, L"glyph");
        p->font = JStr(o, L"font");
        p->iconPath = JStr(o, L"icon");
        p->zeroState = o.HasKey(L"zeroState") && o.GetNamedValue(L"zeroState").ValueType() == wdj::JsonValueType::Boolean &&
                       o.GetNamedBoolean(L"zeroState");
        p->kinds = JStrArr(o, L"kinds");
        p->containedKinds = JStrArr(o, L"containedKinds");
        p->itemKinds = JStrArr(o, L"itemKinds");
    } catch (...) {
        if (err) *err = L"provider JSON is invalid";
        return 0;
    }
    if (!ValidId(p->id)) {
        if (err) *err = L"provider id must be 1-64 chars of [A-Za-z0-9._-]";
        return 0;
    }
    if (p->kinds.empty()) p->kinds = {L"QueryResult.SystemComposer"};
    if (p->zeroState) p->kinds.push_back(L"ZeroState.SystemComposer");
    if (p->itemKinds.empty()) p->itemKinds = {L"Command"};
    if (p->containedKinds.empty()) p->containedKinds = p->itemKinds;
    p->extId = L"Windhawk." + p->id;
    p->cb = std::move(cb);

    {
        std::lock_guard l(g_providersLock);
        for (auto& q : g_providers)
            if (q->id == p->id) {
                if (err) *err = L"provider id already registered";
                return 0;
            }
    }

    winrt::hstring ext(p->extId);
    p->factory = MakeFactory(ext);
    if (!p->factory) {
        if (err) *err = L"could not create PaletteItemFactory";
        return 0;
    }
    winrt::com_ptr<Definition> def;
    def.attach(new Definition());
    def->provider = p;
    def->extId = ext;
    def->name = winrt::hstring(p->name);
    def->description = winrt::hstring(p->description);
    def->factory = p->factory;
    std::vector<std::wstring> kinds = p->kinds;
    kinds.push_back(L"BuiltIn");  // skips the "new provider" delayed-enablement gate
    def->kinds = MakeKinds(kinds);
    def->contained = MakeKinds(p->containedKinds);
    def->icon = MakeIcon(p->glyph.empty() && p->iconPath.empty() ? std::wstring(L"") : p->glyph, p->font,
                         p->iconPath);
    p->def = def;
    p->handle = g_nextHandle++;
    {
        std::lock_guard l(g_providersLock);
        if (!g_alive) {  // unloading started after the check above
            if (err) *err = L"library not running";
            return 0;
        }
        g_providers.push_back(p);
    }
    Wh_Log(L"provider registered: %s (%s) handle=%llu", p->id.c_str(), p->extId.c_str(), p->handle);
    ScheduleCatalogChanged();
    return p->handle;
}

// Waits for the provider's callbacks that are already running (see CloseProviderCallbacks), so a
// client may unload right after this returns.
static bool UnregisterProvider(UINT64 h, bool notifyDetach = false) {
    std::shared_ptr<Provider> p;
    {
        std::lock_guard l(g_providersLock);
        for (auto it = g_providers.begin(); it != g_providers.end(); ++it)
            if ((*it)->handle == h) {
                p = *it;
                g_providers.erase(it);
                break;
            }
    }
    if (!p) return false;
    // Fail any of its pending queries.
    std::vector<std::shared_ptr<Query>> qs;
    {
        std::lock_guard l(g_queriesLock);
        for (auto& [k, q] : g_queries)
            if (q->provider.lock() == p) qs.push_back(q);
    }
    for (auto& q : qs) FinishQuery(q, L"unregistered");
    CloseProviderCallbacks(p.get());
    Wh_Log(L"provider unregistered: %s", p->id.c_str());
    if (notifyDetach && p->cb.onDetach) p->cb.onDetach();
    {
        // Let go of the native items (and the delegates of ours they hold) right away.
        std::lock_guard l(p->m);
        p->staticItems.clear();
        p->staticCache.clear();
        p->resultCache.clear();
        p->cards.clear();
    }
    ScheduleCatalogChanged();
    return true;
}

static bool NotifyChanged(UINT64 h) {
    auto p = FindProvider(h);
    if (!p) return false;
    std::vector<winrt::com_ptr<Extension>> exts;
    {
        std::lock_guard l(p->m);
        for (auto* e : p->extensions) {
            // Only take a reference while Windows still holds one: an Extension at 0 is already in
            // its destructor (waiting for p->m) and must not be revived.
            ULONG r = e->m_ref.load();
            while (r && !e->m_ref.compare_exchange_weak(r, r + 1)) {
            }
            if (r) {
                winrt::com_ptr<Extension> c;
                c.attach(e);
                exts.push_back(std::move(c));
            }
        }
    }
    for (auto& e : exts) e->RaiseItemsChanged();
    return true;
}

static bool SetStaticItems(UINT64 h, std::wstring const& json) {
    auto p = FindProvider(h);
    if (!p) return false;
    auto built = BuildItems(p, json);
    {
        std::lock_guard l(p->m);
        p->staticItems.clear();
        p->staticCache.clear();
        for (auto& b : built) {
            p->staticItems.push_back(b.view);
            p->staticCache[b.id] = b.view;
        }
        PruneCards(p.get());
    }
    return NotifyChanged(h);
}

static bool UpdateCard(UINT64 h, std::wstring const& itemId, std::wstring const& dataJson) {
    auto p = FindProvider(h);
    if (!p) return false;
    winrt::com_ptr<Pal::IPaletteTemplateContent> content;
    {
        std::lock_guard l(p->m);
        auto it = p->cards.find(itemId);
        if (it == p->cards.end()) return false;
        it->second.dataJson = dataJson;
        content = it->second.content;
    }
    if (content) {
        winrt::hstring d(dataJson);
        content->put_DataJson(H(d));
    }
    return true;
}

// ---------------------------------------------------------------------------
// Exported C API (in-process clients)
// ---------------------------------------------------------------------------
extern "C" {
typedef struct WSE_ProviderCallbacks {
    UINT32 cbSize;
    void* ctx;
    void(WINAPI* onQuery)(void* ctx, UINT64 queryHandle, PCWSTR text, PCWSTR queryJson);
    void(WINAPI* onInvoke)(void* ctx, PCWSTR itemId, PCWSTR actionId, PCWSTR dataJson, PCWSTR inputsJson);
    void(WINAPI* onCancel)(void* ctx, UINT64 queryHandle);
    void(WINAPI* onDetach)(void* ctx);
} WSE_ProviderCallbacks;

__declspec(dllexport) int WINAPI WSE_GetApiVersion(void) { return 1; }

__declspec(dllexport) UINT64 WINAPI WSE_RegisterProvider(PCWSTR providerJson, const WSE_ProviderCallbacks* c) {
    if (!providerJson || !c || c->cbSize < offsetof(WSE_ProviderCallbacks, onCancel)) return 0;
    WSE_ProviderCallbacks cc{};
    memcpy(&cc, c, std::min((size_t)c->cbSize, sizeof(cc)));
    ProviderCallbacks cb;
    if (cc.onQuery)
        cb.onQuery = [cc](UINT64 q, std::wstring const& t, std::wstring const& j) { cc.onQuery(cc.ctx, q, t.c_str(), j.c_str()); };
    if (cc.onInvoke)
        cb.onInvoke = [cc](std::wstring const& i, std::wstring const& a, std::wstring const& d, std::wstring const& in) {
            cc.onInvoke(cc.ctx, i.c_str(), a.c_str(), d.c_str(), in.c_str());
        };
    if (cc.onCancel) cb.onCancel = [cc](UINT64 q) { cc.onCancel(cc.ctx, q); };
    if (cc.onDetach) cb.onDetach = [cc] { cc.onDetach(cc.ctx); };
    std::wstring err;
    UINT64 h = RegisterProvider(providerJson, std::move(cb), &err);
    if (!h) Wh_Log(L"WSE_RegisterProvider failed: %s", err.c_str());
    return h;
}
__declspec(dllexport) BOOL WINAPI WSE_SubmitResults(UINT64 q, PCWSTR itemsJson, BOOL done) {
    return SubmitResults(q, itemsJson ? itemsJson : L"[]", done);
}
__declspec(dllexport) BOOL WINAPI WSE_SetStaticItems(UINT64 p, PCWSTR itemsJson) {
    return SetStaticItems(p, itemsJson ? itemsJson : L"[]");
}
__declspec(dllexport) BOOL WINAPI WSE_UpdateCard(UINT64 p, PCWSTR itemId, PCWSTR dataJson) {
    return itemId && dataJson && UpdateCard(p, itemId, dataJson);
}
__declspec(dllexport) BOOL WINAPI WSE_NotifyChanged(UINT64 p) { return NotifyChanged(p); }
// Blocks until the provider's running callbacks return, so it's safe to unload right after.
__declspec(dllexport) BOOL WINAPI WSE_UnregisterProvider(UINT64 p) { return UnregisterProvider(p); }
}

// ---------------------------------------------------------------------------
// Named pipe server (out-of-process clients)
// ---------------------------------------------------------------------------
// One pipe per session: \\.\pipe\WindhawkSearchExtensions-<session id>, current user only.
static std::wstring PipeName() {
    DWORD session = 0;
    ProcessIdToSessionId(GetCurrentProcessId(), &session);
    return L"\\\\.\\pipe\\WindhawkSearchExtensions-" + std::to_wstring(session);
}

static std::string ToUtf8(std::wstring const& w) {
    if (w.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.data(), (int)w.size(), s.data(), n, nullptr, nullptr);
    return s;
}
static std::wstring FromUtf8(std::string const& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(), (int)s.size(), w.data(), n);
    return w;
}

struct PipeClient : std::enable_shared_from_this<PipeClient> {
    HANDLE pipe = INVALID_HANDLE_VALUE;
    std::mutex writeLock;
    std::mutex provLock;
    std::map<std::wstring, UINT64> providers;  // id -> handle
    std::atomic<bool> closed{false};

    // Query handles are shared by all providers: only accept results for this client's own.
    bool OwnsQuery(UINT64 qh) {
        std::shared_ptr<Provider> p;
        {
            std::lock_guard l(g_queriesLock);
            auto it = g_queries.find(qh);
            if (it != g_queries.end()) p = it->second->provider.lock();
        }
        if (!p) return false;
        std::lock_guard l(provLock);
        for (auto& [id, h] : providers)
            if (h == p->handle) return true;
        return false;
    }

    void Send(wdj::JsonObject const& o) {
        if (closed) return;
        std::string line = ToUtf8(std::wstring(o.Stringify())) + "\n";
        std::lock_guard l(writeLock);
        if (pipe == INVALID_HANDLE_VALUE) return;
        OVERLAPPED ov{};
        ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        DWORD w = 0;
        if (!WriteFile(pipe, line.data(), (DWORD)line.size(), &w, &ov) && GetLastError() == ERROR_IO_PENDING) {
            if (WaitForSingleObject(ov.hEvent, 5000) != WAIT_OBJECT_0) CancelIoEx(pipe, &ov);
            GetOverlappedResult(pipe, &ov, &w, TRUE);
        }
        CloseHandle(ov.hEvent);
    }
    void Error(std::wstring const& msg) {
        wdj::JsonObject o;
        o.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"error"));
        o.SetNamedValue(L"message", wdj::JsonValue::CreateStringValue(msg));
        Send(o);
    }
    UINT64 Lookup(wdj::JsonObject const& o) {
        std::lock_guard l(provLock);
        auto it = providers.find(JStr(o, L"provider"));
        return it == providers.end() ? 0 : it->second;
    }
    static std::wstring ItemsOf(wdj::JsonObject const& o) {
        if (!o.HasKey(L"items")) return L"[]";
        return std::wstring(o.GetNamedValue(L"items").Stringify());
    }

    void Handle(std::wstring const& line) {
        wdj::JsonObject o{nullptr};
        if (!wdj::JsonObject::TryParse(line, o)) {
            Error(L"invalid JSON");
            return;
        }
        std::wstring op = JStr(o, L"op");
        if (op == L"register") {
            if (!o.HasKey(L"provider") || o.GetNamedValue(L"provider").ValueType() != wdj::JsonValueType::Object) {
                Error(L"register needs a provider object");
                return;
            }
            auto po = o.GetNamedObject(L"provider");
            std::wstring id = JStr(po, L"id");
            std::weak_ptr<PipeClient> self = shared_from_this();
            ProviderCallbacks cb;
            cb.onQuery = [self, id](UINT64 q, std::wstring const& text, std::wstring const& json) {
                auto c = self.lock();
                if (!c) return;
                wdj::JsonObject m;
                m.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"query"));
                m.SetNamedValue(L"provider", wdj::JsonValue::CreateStringValue(id));
                m.SetNamedValue(L"queryId", wdj::JsonValue::CreateStringValue(std::to_wstring(q)));
                m.SetNamedValue(L"text", wdj::JsonValue::CreateStringValue(text));
                wdj::JsonObject qj{nullptr};
                if (!json.empty() && wdj::JsonObject::TryParse(json, qj)) m.SetNamedValue(L"query", qj);
                c->Send(m);
            };
            cb.onInvoke = [self, id](std::wstring const& item, std::wstring const& action, std::wstring const& data,
                                     std::wstring const& inputs) {
                auto c = self.lock();
                if (!c) return;
                wdj::JsonObject m;
                m.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"invoke"));
                m.SetNamedValue(L"provider", wdj::JsonValue::CreateStringValue(id));
                m.SetNamedValue(L"itemId", wdj::JsonValue::CreateStringValue(item));
                m.SetNamedValue(L"actionId", wdj::JsonValue::CreateStringValue(action));
                m.SetNamedValue(L"data", wdj::JsonValue::CreateStringValue(data));
                m.SetNamedValue(L"inputs", wdj::JsonValue::CreateStringValue(inputs));
                c->Send(m);
            };
            cb.onCancel = [self, id](UINT64 q) {
                auto c = self.lock();
                if (!c) return;
                wdj::JsonObject m;
                m.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"cancel"));
                m.SetNamedValue(L"provider", wdj::JsonValue::CreateStringValue(id));
                m.SetNamedValue(L"queryId", wdj::JsonValue::CreateStringValue(std::to_wstring(q)));
                c->Send(m);
            };
            std::wstring err;
            UINT64 h = RegisterProvider(std::wstring(po.Stringify()), std::move(cb), &err);
            if (!h) {
                Error(L"register failed: " + err);
                return;
            }
            {
                std::lock_guard l(provLock);
                providers[id] = h;
            }
            wdj::JsonObject m;
            m.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"registered"));
            m.SetNamedValue(L"provider", wdj::JsonValue::CreateStringValue(id));
            m.SetNamedValue(L"extensionId", wdj::JsonValue::CreateStringValue(L"Windhawk." + id));
            Send(m);
        } else if (op == L"results") {
            UINT64 q = _wcstoui64(JStr(o, L"queryId").c_str(), nullptr, 10);
            bool done = !o.HasKey(L"done") || o.GetNamedValue(L"done").ValueType() != wdj::JsonValueType::Boolean ||
                        o.GetNamedBoolean(L"done");
            // Not ours, or already finished (timed out, superseded): a late answer is normal, drop it.
            if (OwnsQuery(q)) SubmitResults(q, ItemsOf(o), done);
        } else if (op == L"setItems") {
            if (UINT64 h = Lookup(o)) SetStaticItems(h, ItemsOf(o));
            else Error(L"unknown provider");
        } else if (op == L"updateCard") {
            UINT64 h = Lookup(o);
            std::wstring data = o.HasKey(L"data") ? std::wstring(o.GetNamedValue(L"data").Stringify()) : L"{}";
            if (o.HasKey(L"data") && o.GetNamedValue(L"data").ValueType() == wdj::JsonValueType::String)
                data = o.GetNamedString(L"data");
            if (!h || !UpdateCard(h, JStr(o, L"itemId"), data)) Error(L"updateCard: unknown provider or item");
        } else if (op == L"refresh") {
            if (UINT64 h = Lookup(o)) NotifyChanged(h);
        } else if (op == L"unregister") {
            UINT64 h = Lookup(o);
            if (h) {
                UnregisterProvider(h);
                std::lock_guard l(provLock);
                providers.erase(JStr(o, L"provider"));
            }
        } else if (op == L"ping") {
            wdj::JsonObject m;
            m.SetNamedValue(L"op", wdj::JsonValue::CreateStringValue(L"pong"));
            Send(m);
        } else {
            Error(L"unknown op '" + op + L"'");
        }
    }

    void Run(HANDLE stopEvent) {
        std::string buf;
        char chunk[8192];
        HANDLE ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        while (!closed) {
            OVERLAPPED ov{};
            ov.hEvent = ev;
            ResetEvent(ev);
            DWORD n = 0;
            BOOL ok = ReadFile(pipe, chunk, sizeof(chunk), &n, &ov);
            if (!ok && GetLastError() == ERROR_IO_PENDING) {
                HANDLE hs[2] = {ev, stopEvent};
                DWORD w = WaitForMultipleObjects(2, hs, FALSE, INFINITE);
                if (w != WAIT_OBJECT_0) {
                    CancelIoEx(pipe, &ov);
                    GetOverlappedResult(pipe, &ov, &n, TRUE);
                    break;
                }
                ok = GetOverlappedResult(pipe, &ov, &n, FALSE);
            }
            if (!ok && GetLastError() != ERROR_MORE_DATA) break;
            if (n == 0) continue;
            buf.append(chunk, n);
            if (buf.size() > 16 * 1024 * 1024) break;  // runaway client
            size_t pos;
            while ((pos = buf.find('\n')) != std::string::npos) {
                std::string line = buf.substr(0, pos);
                buf.erase(0, pos + 1);
                if (!line.empty() && line.back() == '\r') line.pop_back();
                if (line.empty()) continue;
                try {
                    Handle(FromUtf8(line));
                } catch (winrt::hresult_error const& e) {
                    Error(std::wstring(L"error: ") + e.message().c_str());
                } catch (...) {
                    Error(L"internal error");
                }
            }
        }
        CloseHandle(ev);
        // Unregistering waits for this client's callbacks (which write to the pipe) to finish.
        std::map<std::wstring, UINT64> ps;
        {
            std::lock_guard l(provLock);
            ps.swap(providers);
        }
        for (auto& [id, h] : ps) UnregisterProvider(h);
        closed = true;
        std::lock_guard l(writeLock);
        DisconnectNamedPipe(pipe);
        CloseHandle(pipe);
        pipe = INVALID_HANDLE_VALUE;
    }
};

// Raw handles only: nothing here has a destructor that could run at process exit.
static HANDLE g_pipeStop;
static HANDLE g_pipeThread;
static std::mutex g_clientThreadsLock;
static std::vector<HANDLE> g_clientThreads;  // plain handles

static DWORD WINAPI ClientThread(void* ctx) {
    std::unique_ptr<std::shared_ptr<PipeClient>> c((std::shared_ptr<PipeClient>*)ctx);
    (*c)->Run(g_pipeStop);
    return 0;
}

// Security descriptor for the pipe: the current user and SYSTEM only.
static bool PipeSecurity(SECURITY_ATTRIBUTES* sa) {
    HANDLE token;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    BYTE buf[256];
    DWORD len = 0;
    bool ok = GetTokenInformation(token, TokenUser, buf, sizeof(buf), &len);
    CloseHandle(token);
    if (!ok) return false;
    LPWSTR sid = nullptr;
    if (!ConvertSidToStringSidW(((TOKEN_USER*)buf)->User.Sid, &sid)) return false;
    std::wstring sddl = L"D:P(A;;GA;;;" + std::wstring(sid) + L")(A;;GA;;;SY)";
    LocalFree(sid);
    PSECURITY_DESCRIPTOR sd = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &sd, nullptr)) return false;
    sa->nLength = sizeof(*sa);
    sa->lpSecurityDescriptor = sd;  // freed by the listener
    sa->bInheritHandle = FALSE;
    return true;
}

static DWORD WINAPI PipeListener(void*) {
    std::wstring name = PipeName();
    SECURITY_ATTRIBUTES sa{};
    if (!PipeSecurity(&sa)) {
        Wh_Log(L"pipe: could not build its security descriptor (%lu), not starting", GetLastError());
        return 0;
    }
    HANDLE ev = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    bool first = true;
    while (WaitForSingleObject(g_pipeStop, 0) != WAIT_OBJECT_0) {
        DWORD openMode = PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | (first ? FILE_FLAG_FIRST_PIPE_INSTANCE : 0);
        HANDLE pipe = CreateNamedPipeW(name.c_str(), openMode,
                                       PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
                                       PIPE_UNLIMITED_INSTANCES, 64 * 1024, 64 * 1024, 0, &sa);
        if (pipe == INVALID_HANDLE_VALUE) {
            // ACCESS_DENIED on the first instance: someone else already owns this name.
            Wh_Log(L"CreateNamedPipe(%s) failed: %lu", name.c_str(), GetLastError());
            if (WaitForSingleObject(g_pipeStop, 5000) == WAIT_OBJECT_0) break;
            continue;
        }
        if (first) Wh_Log(L"pipe server listening on %s", name.c_str());
        first = false;
        OVERLAPPED ov{};
        ov.hEvent = ev;
        ResetEvent(ev);
        BOOL connected = ConnectNamedPipe(pipe, &ov);
        DWORD err = GetLastError();
        if (!connected && err == ERROR_IO_PENDING) {
            HANDLE hs[2] = {ev, g_pipeStop};
            DWORD dummy;
            if (WaitForMultipleObjects(2, hs, FALSE, INFINITE) != WAIT_OBJECT_0) {
                CancelIoEx(pipe, &ov);
                GetOverlappedResult(pipe, &ov, &dummy, TRUE);  // the kernel is done with ov after this
                CloseHandle(pipe);
                break;
            }
            connected = GetOverlappedResult(pipe, &ov, &dummy, FALSE);
        } else if (!connected && err == ERROR_PIPE_CONNECTED) {
            connected = TRUE;
        }
        if (!connected) {
            CloseHandle(pipe);
            continue;
        }
        auto c = std::make_shared<PipeClient>();
        c->pipe = pipe;
        Wh_Log(L"pipe client connected");
        std::lock_guard l(g_clientThreadsLock);
        // Forget clients that have already disconnected.
        std::erase_if(g_clientThreads, [](HANDLE t) {
            if (WaitForSingleObject(t, 0) != WAIT_OBJECT_0) return false;
            CloseHandle(t);
            return true;
        });
        auto* ctx = new std::shared_ptr<PipeClient>(c);
        if (HANDLE t = CreateThread(nullptr, 0, ClientThread, ctx, 0, nullptr)) {
            g_clientThreads.push_back(t);
        } else {
            delete ctx;
            DisconnectNamedPipe(pipe);
            CloseHandle(pipe);
        }
    }
    CloseHandle(ev);
    LocalFree(sa.lpSecurityDescriptor);
    return 0;
}

static void StartPipe() {
    if (g_pipeThread) return;
    g_pipeStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_pipeThread = CreateThread(nullptr, 0, PipeListener, nullptr, 0, nullptr);
}
static void StopPipe() {
    if (!g_pipeStop) return;
    SetEvent(g_pipeStop);
    if (g_pipeThread) {
        WaitForSingleObject(g_pipeThread, INFINITE);
        CloseHandle(g_pipeThread);
        g_pipeThread = nullptr;
    }
    std::vector<HANDLE> ts;
    {
        std::lock_guard l(g_clientThreadsLock);
        ts.swap(g_clientThreads);
    }
    for (HANDLE t : ts) {
        WaitForSingleObject(t, INFINITE);
        CloseHandle(t);
    }
    CloseHandle(g_pipeStop);
    g_pipeStop = nullptr;
}

// ---------------------------------------------------------------------------
// Demo provider
// ---------------------------------------------------------------------------
static std::atomic<UINT64> g_demo{0};
static std::atomic<bool> g_demoToggle{false};
static std::atomic<int> g_demoClicks{0};

static std::wstring JsonEscape(std::wstring const& s) {
    return std::wstring(wdj::JsonValue::CreateStringValue(s).Stringify());
}

static void DemoQuery(UINT64 q, std::wstring const& text) {
    std::wstring t = text;
    if (_wcsnicmp(t.c_str(), L"wh", 2) != 0) {
        SubmitResults(q, L"[]", TRUE);
        return;
    }
    std::wstring rest = t.size() > 2 ? t.substr(2) : L"";
    while (!rest.empty() && rest[0] == L' ') rest.erase(0, 1);
    std::wstring json = L"[";
    json += L"{\"id\":\"echo\",\"title\":" + JsonEscape(L"Windhawk heard: " + (rest.empty() ? std::wstring(L"(nothing yet)") : rest)) +
            L",\"subtitle\":\"Search Menu Extensions demo. Press Enter to copy\",\"score\":1.0,"
            L"\"icon\":{\"glyph\":\"\\uE8D4\"},\"tags\":[{\"text\":\"Windhawk\"}],"
            L"\"action\":{\"type\":\"copy\",\"text\":" + JsonEscape(rest) + L"}},";
    json += L"{\"id\":\"toggle\",\"title\":\"Demo toggle\",\"subtitle\":\"Flips a value inside the library\","
            L"\"icon\":{\"glyph\":\"\\uE7E8\"},\"kinds\":[\"Toggle\",\"Command\"],"
            L"\"action\":{\"type\":\"toggle\",\"isToggled\":" + std::wstring(g_demoToggle ? L"true" : L"false") + L"}},";
    json += L"{\"id\":\"notepad\",\"title\":\"Open Notepad\",\"subtitle\":\"A \\\"run\\\" action\","
            L"\"icon\":{\"glyph\":\"\\uE70B\"},"
            L"\"action\":{\"type\":\"run\",\"command\":\"notepad.exe\"}},";
    json += L"{\"id\":\"card\",\"title\":\"Demo card\",\"subtitle\":\"Adaptive Card content from a mod\","
            L"\"icon\":{\"glyph\":\"\\uE9E9\"},"
            L"\"card\":{\"template\":{\"type\":\"AdaptiveCard\",\"version\":\"1.5\",\"body\":["
            L"{\"type\":\"TextBlock\",\"text\":\"${title}\",\"weight\":\"Bolder\",\"size\":\"Large\"},"
            L"{\"type\":\"TextBlock\",\"text\":\"Invoked ${clicks} times\",\"wrap\":true}]},"
            L"\"data\":{\"title\":\"Hello from Windhawk\",\"clicks\":" + std::to_wstring(g_demoClicks.load()) + L"}}}";
    json += L"]";
    SubmitResults(q, json, TRUE);
}

static void RegisterDemo() {
    if (g_demo) return;
    ProviderCallbacks cb;
    cb.onQuery = [](UINT64 q, std::wstring const& text, std::wstring const&) { DemoQuery(q, text); };
    cb.onInvoke = [](std::wstring const& item, std::wstring const& action, std::wstring const& data, std::wstring const&) {
        if (item == L"toggle") g_demoToggle = (data == L"true");
        if (item == L"card") {
            int n = ++g_demoClicks;
            UpdateCard(g_demo, L"card", L"{\"title\":\"Hello from Windhawk\",\"clicks\":" + std::to_wstring(n) + L"}");
        }
        Wh_Log(L"demo invoke %s/%s", item.c_str(), action.c_str());
    };
    std::wstring err;
    UINT64 h = RegisterProvider(
        L"{\"id\":\"demo\",\"name\":\"Windhawk demo\",\"description\":\"Search Menu Extensions sample items\",\"glyph\":\"\\uE8D4\"}",
        std::move(cb), &err);
    if (!h) Wh_Log(L"demo registration failed: %s", err.c_str());
    g_demo = h;
}
static void UnregisterDemo() {
    if (UINT64 h = g_demo.exchange(0)) UnregisterProvider(h);
}

// ---------------------------------------------------------------------------
// Helpers for the extensions in extensions/ (see CONTRIBUTING.md)
// ---------------------------------------------------------------------------
static std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(s.data(), (DWORD)s.size());
    return s;
}
static std::wstring Trim(std::wstring const& s) {
    size_t a = 0, b = s.size();
    while (a < b && s[a] == L' ') a++;
    while (b > a && s[b - 1] == L' ') b--;
    return s.substr(a, b - a);
}
static std::wstring Num(double v, int sig) {
    if (v == 0) v = 0;  // no "-0"
    wchar_t b[64];
    if (v == std::floor(v) && std::fabs(v) <= 9007199254740992.0)  // whole numbers up to 2^53 in full
        swprintf(b, 64, L"%.0f", v);
    else
        swprintf(b, 64, L"%.*g", sig, v);
    return b;
}

// Recursive-descent arithmetic: + - * / ^ ( ), "%" as percent or modulo, a few functions.
struct Calc {
    const wchar_t* p;
    bool ok = true;
    int ops = 0;    // operators and function calls seen; 0 means it was just a number
    int depth = 0;
    bool pct = false;      // the operand just parsed was a postfix "N%"
    bool termPct = false;  // the term just parsed was a single "N%"

    void Ws() { while (*p == L' ') p++; }
    static bool StartsOperand(wchar_t c) { return iswalnum(c) || c == L'(' || c == L'.'; }
    // A "%" that isn't followed by another operand is a postfix percent ("10 % 3" is a remainder).
    bool PostfixPercent() {
        const wchar_t* s = p;
        while (*s == L' ') s++;
        if (*s != L'%') return false;
        const wchar_t* after = s + 1;
        while (*after == L' ') after++;
        if (StartsOperand(*after)) return false;
        p = s + 1;
        ops++;
        return true;
    }
    // "50 + 10%" is 55: a percentage on the right takes that share of the left side, like a pocket
    // calculator, unless the left side is a percentage too ("20% + 5%" is 0.25, not 0.21).
    double Expr() {
        double v = Term();
        bool lhsPct = termPct;
        double mag = 0;
        for (;;) {
            Ws();
            bool minus = *p == L'-' || *p == 0x2212;
            if (*p != L'+' && !minus) return v;
            p++; ops++;
            double t = Term();
            bool tp = termPct;
            if (tp && !lhsPct) t *= v;
            double nv = minus ? v - t : v + t;
            // A sum that cancels ("45.30-20.10-25.20") leaves binary noise: snap it to 0. Whole numbers
            // don't have any, so "1e15+1-1e15" stays 1.
            mag = std::max({mag, std::fabs(v), std::fabs(t)});
            bool whole = v == std::floor(v) && t == std::floor(t);
            if (!whole && std::fabs(nv) < mag * 1e-14 && std::fabs(nv) < std::max(std::fabs(v), std::fabs(t)) * 1e-3) nv = 0;
            v = nv;
            lhsPct = lhsPct && tp;
        }
    }
    double Term() {
        double v = Unary();
        termPct = pct;
        for (;;) {
            Ws();
            wchar_t c = *p;
            if (c == L'*' || c == 0xD7) { p++; ops++; v *= Unary(); termPct = false; }
            else if (c == L'/' || c == 0xF7) { p++; ops++; v /= Unary(); termPct = false; }
            else if (c == L'%') { p++; ops++; v = std::fmod(v, Unary()); termPct = false; }  // "10 % 3"
            else return v;
        }
    }
    double Unary() {
        Ws();
        if (++depth > 64) { ok = false; return 0; }
        double v;
        bool isPct = false;
        if (*p == L'-' || *p == 0x2212) { p++; v = -Unary(); isPct = pct; }
        else if (*p == L'+') { p++; v = Unary(); isPct = pct; }
        else {
            v = Primary();
            if (PostfixPercent()) { v /= 100; isPct = true; }  // binds to this operand, before ^ * /
            Ws();
            if (*p == L'^') { p++; ops++; v = std::pow(v, Unary()); isPct = false; }
        }
        depth--;
        pct = isPct;
        return v;
    }
    double Primary() {
        Ws();
        if (*p == L'(') {
            p++;
            double v = Expr();
            Ws();
            if (*p == L')') p++; else ok = false;
            return v;
        }
        if (iswdigit(*p) || *p == L'.') {
            wchar_t* end = nullptr;
            double v;
            if (p[0] == L'0' && (p[1] == L'x' || p[1] == L'X')) v = (double)wcstoull(p + 2, &end, 16);
            else v = wcstod(p, &end);
            if (!end || end == p || (end == p + 2 && p[1] != L'.' && !iswdigit(p[1]))) { ok = false; return 0; }
            p = end;
            return v;
        }
        std::wstring name;
        while (iswalpha(*p) || (!name.empty() && iswdigit(*p))) name += (wchar_t)towlower(*p++);
        if (name.empty()) { ok = false; return 0; }
        Ws();
        if (*p != L'(') {
            if (name == L"pi") return 3.14159265358979323846;
            if (name == L"e") return 2.71828182845904523536;
            ok = false;
            return 0;
        }
        p++; ops++;
        double a = Expr();
        Ws();
        if (*p == L')') p++; else ok = false;
        if (name == L"sqrt") return std::sqrt(a);
        if (name == L"cbrt") return std::cbrt(a);
        if (name == L"abs") return std::fabs(a);
        auto clean = [](double x) { return std::fabs(x) < 1e-15 ? 0 : x; };  // sin(pi) is 0, not 1.22e-16
        if (name == L"sin") return clean(std::sin(a));
        if (name == L"cos") return clean(std::cos(a));
        if (name == L"tan") return clean(std::tan(a));
        if (name == L"asin") return std::asin(a);
        if (name == L"acos") return std::acos(a);
        if (name == L"atan") return std::atan(a);
        if (name == L"ln") return std::log(a);
        if (name == L"log") return std::log10(a);
        if (name == L"log2") return std::log2(a);
        if (name == L"exp") return std::exp(a);
        if (name == L"round") return std::round(a);
        if (name == L"floor") return std::floor(a);
        if (name == L"ceil") return std::ceil(a);
        ok = false;
        return 0;
    }
};

// needOps: a bare number isn't worth a result row.
static bool Evaluate(std::wstring const& text, bool needOps, double* out) {
    if (text.empty() || text.size() > 200) return false;
    Calc c{text.c_str()};
    double v = c.Expr();
    c.Ws();
    if (!c.ok || *c.p || (needOps && !c.ops) || !std::isfinite(v)) return false;
    *out = v;
    return true;
}

static std::wstring UrlEncode(std::wstring const& s) {
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string u(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), u.data(), n, nullptr, nullptr);
    std::wstring r;
    for (unsigned char c : u) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') r += (wchar_t)c;
        else { wchar_t b[4]; swprintf(b, 4, L"%%%02X", c); r += b; }
    }
    return r;
}
static bool StartsWith(std::wstring const& s, const wchar_t* p) { return s.rfind(p, 0) == 0; }
static bool EndsWith(std::wstring const& s, const wchar_t* p) {
    size_t n = wcslen(p);
    return s.size() >= n && s.compare(s.size() - n, n, p) == 0;
}
// If s starts (After) or ends (Before) with one of the phrases, puts the rest in *rest and returns
// true, unless nothing is left. *rest may be s itself.
static bool After(std::wstring const& s, std::initializer_list<const wchar_t*> phrases, std::wstring* rest) {
    for (auto p : phrases)
        if (StartsWith(s, p)) {
            *rest = Trim(s.substr(wcslen(p)));
            return !rest->empty();
        }
    return false;
}
static bool Before(std::wstring const& s, std::initializer_list<const wchar_t*> phrases, std::wstring* rest) {
    for (auto p : phrases)
        if (EndsWith(s, p)) {
            *rest = Trim(s.substr(0, s.size() - wcslen(p)));
            return !rest->empty();
        }
    return false;
}
// Lowercase and trimmed. Curly apostrophes and a trailing question mark don't matter.
static std::wstring Normalize(std::wstring const& text) {
    std::wstring t = Lower(Trim(text));
    for (auto& c : t)
        if (c == 0x2019) c = L'\'';
    while (!t.empty() && (t.back() == L'?' || t.back() == L' ')) t.pop_back();
    return t;
}
static std::wstring TitleCase(std::wstring s) {
    for (size_t i = 0; i < s.size(); i++)
        if (i == 0 || s[i - 1] == L' ' || s[i - 1] == L'-') s[i] = (wchar_t)towupper(s[i]);
    return s;
}
static std::wstring Plural(long long n, const wchar_t* unit) { return std::to_wstring(n) + L" " + unit + (n == 1 ? L"" : L"s"); }

// A string setting, declared in an extension's settings block.
static std::wstring Setting(const wchar_t* name) {
    PCWSTR s = Wh_GetStringSetting(name);
    std::wstring r = Trim(s);
    Wh_FreeStringSetting(s);
    return r;
}

// --- Building results ---
static const wchar_t kNothing[] = L"[]";
// An icon from Segoe Fluent Icons.
static std::wstring Glyph(wchar_t code) {
    wchar_t b[32];
    swprintf(b, 32, L"{\"glyph\":\"\\u%04X\"}", code);
    return b;
}
// secret keeps the text out of clipboard history and cloud sync.
static std::wstring CopyAction(std::wstring const& text, bool secret = false) {
    return L"{\"type\":\"copy\",\"text\":" + JsonEscape(text) + (secret ? L",\"secret\":true}" : L"}");
}
static std::wstring OpenAction(std::wstring const& url) { return L"{\"type\":\"uri\",\"uri\":" + JsonEscape(url) + L"}"; }
static const wchar_t kNoAction[] = L"{\"type\":\"none\"}";
[[maybe_unused]] static const wchar_t kInvokeAction[] = L"{\"type\":\"callback\"}";  // calls the extension's Invoke(id)
// One row. extra is more item JSON, starting with a comma (tags, card: see docs/developers.md).
static std::wstring Item(std::wstring const& id, std::wstring const& title, std::wstring const& subtitle, std::wstring const& icon,
                         std::wstring const& action, double score = 1.0, std::wstring const& extra = L"") {
    return L"{\"id\":" + JsonEscape(id) + L",\"title\":" + JsonEscape(title) + L",\"subtitle\":" + JsonEscape(subtitle) +
           L",\"icon\":" + icon + L",\"score\":" + Num(score, 3) + L",\"action\":" + action + extra + L"}";
}
// An Adaptive Card shown under the selected row; body is its elements, comma-separated.
static std::wstring Card(std::wstring const& body) {
    return L",\"card\":{\"template\":{\"type\":\"AdaptiveCard\",\"version\":\"1.5\",\"body\":[" + body + L"]},\"data\":{}}";
}
static std::wstring CardText(std::wstring const& text, const wchar_t* more = L"") {
    return L"{\"type\":\"TextBlock\",\"text\":" + JsonEscape(text) + more + L"}";
}
// A small label at the end of the row, such as where the data came from.
static std::wstring Tag(std::wstring const& text) { return L",\"tags\":[{\"text\":" + JsonEscape(text) + L"}]"; }
static std::wstring Offline(const wchar_t* what) {
    return L"[" + Item(L"offline", std::wstring(what) + L" isn't available right now", L"Couldn't reach the service", Glyph(0xE783), kNoAction, 0.5) + L"]";
}

// --- Going online (only for extensions marked @online) ---
struct Http {
    HINTERNET h;
    explicit Http(HINTERNET x) : h(x) {}
    Http(Http const&) = delete;
    ~Http() { if (h) WinHttpCloseHandle(h); }
    operator HINTERNET() const { return h; }
};
static std::mutex g_cacheLock;
static HINTERNET g_session;  // shared, so connections are reused. Closed at uninit
// HTTPS GET, returns the status or 0. The timeouts are short because unloading the mod waits for it.
static int HttpGet(const wchar_t* host, std::wstring const& path, std::wstring* body) {
    if (!g_alive) return 0;  // unloading: don't start another request
    HINTERNET s;
    {
        std::lock_guard l(g_cacheLock);
        if (!g_session && (g_session = WinHttpOpen(L"WindhawkSearchExtensions", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0)))
            WinHttpSetTimeouts(g_session, 2000, 2000, 2000, 3000);
        s = g_session;
    }
    if (!s) return 0;
    Http c(WinHttpConnect(s, host, INTERNET_DEFAULT_HTTPS_PORT, 0));
    Http r(c ? WinHttpOpenRequest(c, L"GET", path.c_str(), nullptr, nullptr, nullptr, WINHTTP_FLAG_SECURE) : nullptr);
    DWORD status = 0, size = sizeof(status);
    if (!r || !WinHttpSendRequest(r, nullptr, 0, nullptr, 0, 0, 0) || !WinHttpReceiveResponse(r, nullptr) ||
        !WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &status, &size, nullptr)) {
        Wh_Log(L"%s: request failed (%lu)", host, GetLastError());
        return 0;
    }
    std::string data;
    ULONGLONG start = GetTickCount64();
    char buf[8192];
    for (DWORD n = 0;; data.append(buf, n)) {
        if (!WinHttpReadData(r, buf, sizeof(buf), &n)) return 0;
        if (!n) break;
        if (!g_alive || data.size() > 1024 * 1024 || GetTickCount64() - start > 5000) return 0;
    }
    *body = FromUtf8(data);
    return (int)status;
}
struct CacheEntry { ULONGLONG at; bool failed; std::wstring body; };
static std::map<std::wstring, CacheEntry> g_cache;  // plain strings; emptied at uninit
// HttpGet that remembers answers for maxAgeMs. A 404 is remembered too, as an empty body. After a
// failure it fails at once for 30 seconds, so a service that hangs isn't asked over and over.
static bool CachedGet(const wchar_t* host, std::wstring const& path, ULONGLONG maxAgeMs, std::wstring* body) {
    std::wstring key = host + path;
    {
        std::lock_guard l(g_cacheLock);
        auto it = g_cache.find(key);
        if (it != g_cache.end() && GetTickCount64() - it->second.at <= (it->second.failed ? 30000 : maxAgeMs)) {
            *body = it->second.body;
            return !it->second.failed;
        }
    }
    int status = HttpGet(host, path, body);
    bool failed = status != 200 && status != 404;
    if (status != 200) body->clear();
    std::lock_guard l(g_cacheLock);
    if (g_cache.size() > 200) g_cache.clear();
    g_cache[key] = {GetTickCount64(), failed, *body};
    return !failed;
}
static void ClearCache() {
    std::lock_guard l(g_cacheLock);
    if (g_session) WinHttpCloseHandle(g_session);
    g_session = nullptr;
    std::map<std::wstring, CacheEntry>().swap(g_cache);
}

// ---------------------------------------------------------------------------
// Custom commands
// ---------------------------------------------------------------------------
// Custom commands from the settings: keyword -> program, file or URL. "{query}" stands for
// whatever is typed after the keyword.
struct CustomCommand { std::wstring keyword, title, command, args; };
static std::mutex g_commandsLock;
static std::vector<CustomCommand> g_commands;  // plain strings

static std::wstring FillQuery(std::wstring s, std::wstring const& query) {
    for (size_t i = 0; (i = s.find(L"{query}", i)) != std::wstring::npos; i += query.size()) s.replace(i, 7, query);
    return s;
}
static bool HasQuery(std::wstring const& s) { return s.find(L"{query}") != std::wstring::npos; }
// {query} in the arguments goes in as typed, so several words are several arguments, as on a command
// line (wrap it in quotes, "{query}", to keep them together). Inside a URL it is percent-encoded.
static std::wstring FillArgs(std::wstring s, std::wstring const& query) {
    for (size_t i = 0; (i = s.find(L"{query}", i)) != std::wstring::npos;) {
        std::wstring with = s.substr(0, i).find(L"://") != std::wstring::npos ? UrlEncode(query) : query;
        s.replace(i, 7, with);
        i += with.size();
    }
    return s;
}

static void CommandsQuery(UINT64 q, std::wstring const& text) {
    std::wstring t = Trim(text), lt = Lower(t), json = L"[";
    std::vector<CustomCommand> cmds;
    {
        std::lock_guard l(g_commandsLock);
        cmds = g_commands;
    }
    for (size_t i = 0; i < cmds.size() && !lt.empty(); i++) {
        auto& c = cmds[i];
        std::wstring kw = Lower(c.keyword), rest;
        if (HasQuery(c.command) || HasQuery(c.args)) {
            // "g cats": the keyword, then the text to pass on. The bare keyword shows nothing.
            if (lt.rfind(kw + L" ", 0) != 0) continue;
            rest = Trim(t.substr(kw.size()));
            if (rest.empty()) continue;
        } else {
            // No {query}: the keyword, or the start of it, or part of the title (its placeholder doesn't count).
            std::wstring plainTitle = Lower(FillQuery(c.title, L""));
            if (lt != kw && (lt.size() < 2 || (kw.rfind(lt, 0) != 0 && plainTitle.find(lt) == std::wstring::npos))) continue;
        }
        bool url = c.command.find(L"://") != std::wstring::npos;
        std::wstring command = FillQuery(c.command, url ? UrlEncode(rest) : rest), args = FillArgs(c.args, rest);
        std::wstring title = Trim(FillQuery(c.title.empty() ? c.command : c.title, rest));
        if (json.size() > 1) json += L",";
        json += L"{\"id\":\"c" + std::to_wstring(i) + L"\",\"title\":" + JsonEscape(title) + L",\"subtitle\":" +
                JsonEscape(args.empty() ? command : command + L" " + args) + L",\"icon\":{\"glyph\":\"" +
                (url ? L"\\uE774" : L"\\uE756") + L"\"},\"score\":1.0,\"action\":{\"type\":\"run\",\"command\":" +
                JsonEscape(command) + L",\"args\":" + JsonEscape(args) + L"}}";
    }
    SubmitResults(q, json + L"]", TRUE);
}

static std::wstring StringSetting(const wchar_t* fmt, int i) {
    PCWSTR s = Wh_GetStringSetting(fmt, i);
    std::wstring r = s;
    Wh_FreeStringSetting(s);
    return r;
}
static void LoadCommands() {
    std::vector<CustomCommand> cmds;
    int blanks = 0;  // a cleared entry keeps its place in the settings list: skip it, and a long run ends the list
    for (int i = 0; i < 200 && blanks < 16; i++) {
        CustomCommand c{Trim(StringSetting(L"commands[%d].keyword", i)), StringSetting(L"commands[%d].title", i),
                        Trim(StringSetting(L"commands[%d].command", i)), StringSetting(L"commands[%d].args", i)};
        if (c.keyword.empty() && c.command.empty()) {
            blanks++;
            continue;
        }
        blanks = 0;
        if (!c.keyword.empty() && !c.command.empty()) cmds.push_back(std::move(c));
    }
    std::lock_guard l(g_commandsLock);
    g_commands.swap(cmds);
}

// ---------------------------------------------------------------------------
// Extensions: one search provider each, switched on and off by the "features" settings
// ---------------------------------------------------------------------------
struct Ext {
    const wchar_t* id;
    const wchar_t* name;
    const wchar_t* about;
    const wchar_t* glyph;
    bool online;
    bool (*wants)(std::wstring const& text);          // is this text for the extension? (optional when offline)
    std::wstring (*items)(std::wstring const& text);  // the rows, as items JSON
    void (*invoke)(std::wstring const& item);         // optional
    std::atomic<UINT64> handle{0}, latest{0};
};

// ---- extensions/calculator.cpp ----
namespace ext_calculator {
// Digit groups joined by - or /, like "2026-11-11", "11/10/2026", "555-123-4567" or "0800-123-456":
// dates, phone numbers and IDs, not sums. Two or more separators, or a group with a leading zero.
static bool IsDateLike(std::wstring const& t) {
    size_t start = !t.empty() && t[0] == L'+' ? 1 : 0, seps = 0;
    for (size_t k = start; k <= t.size(); k++) {
        if (k == t.size() || t[k] == L'-' || t[k] == L'/') {
            size_t len = k - start;
            if (len == 0) return false;
            if (len > 1 && t[start] == L'0') return true;
            if (k < t.size()) seps++;
            start = k + 1;
        } else if (t[k] < L'0' || t[k] > L'9') {
            return false;
        }
    }
    return seps >= 2;
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Trim(text);
    bool forced = !t.empty() && t[0] == L'=';  // "=2026-11-11" is always a sum
    if (forced) t = Trim(t.substr(1));
    if (!t.empty() && t.back() == L'=') t = Trim(t.substr(0, t.size() - 1));  // "1+1="
    std::wstring sum = t;
    if (size_t of = Lower(sum).find(L"% of "); of != std::wstring::npos) sum.replace(of + 1, 4, L" * ");  // "18% of 250"
    double v;
    if ((!forced && IsDateLike(t)) || !Evaluate(sum, true, &v)) return kNothing;
    std::wstring value = Num(v, 12);
    return L"[" + Item(L"result", L"= " + value, t + L" · Enter to copy", Glyph(0xE8EF), CopyAction(value)) + L"]";
}
}  // namespace ext_calculator

// ---- extensions/colors.cpp ----
namespace ext_colors {
// A small picture of the color for the row's icon, in the mod's storage folder. Empty if it can't be made.
static std::wstring SwatchFile(int r, int g, int b) {
    wchar_t dir[MAX_PATH], name[32];
    if (!Wh_GetModStoragePath(dir, MAX_PATH)) return L"";
    CreateDirectoryW(dir, nullptr);
    static std::atomic<bool> cleaned{false};
    if (!cleaned.exchange(true)) {  // pictures left from last time
        WIN32_FIND_DATAW fd;
        HANDLE h = FindFirstFileW((std::wstring(dir) + L"\\color-*.bmp").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do DeleteFileW((std::wstring(dir) + L"\\" + fd.cFileName).c_str());
            while (FindNextFileW(h, &fd));
            FindClose(h);
        }
    }
    constexpr int kSide = 32;  // a multiple of 4, so rows need no padding
    std::vector<BYTE> px(54 + kSide * kSide * 3);
    BITMAPFILEHEADER fh{0x4D42, (DWORD)px.size(), 0, 0, 54};
    BITMAPINFOHEADER ih{sizeof(ih), kSide, kSide, 1, 24, BI_RGB};
    memcpy(px.data(), &fh, sizeof(fh));
    memcpy(px.data() + sizeof(fh), &ih, sizeof(ih));
    for (size_t i = 54; i < px.size(); i += 3) px[i] = (BYTE)b, px[i + 1] = (BYTE)g, px[i + 2] = (BYTE)r;
    // One file per color, or Windows could show a cached picture of the previous one.
    swprintf(name, 32, L"\\color-%02X%02X%02X.bmp", r, g, b);
    std::wstring path = std::wstring(dir) + name;
    HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return GetLastError() == ERROR_FILE_EXISTS ? path : L"";
    DWORD w = 0;
    bool ok = WriteFile(f, px.data(), (DWORD)px.size(), &w, nullptr) && w == px.size();
    CloseHandle(f);
    if (!ok) DeleteFileW(path.c_str());
    return ok ? path : L"";
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Normalize(text);
    int r, g, b;
    if (t.size() > 1 && t[0] == L'#') {
        std::wstring h = t.substr(1);
        for (wchar_t c : h)
            if (!iswxdigit(c)) return kNothing;
        if (h.size() == 3) h = {h[0], h[0], h[1], h[1], h[2], h[2]};
        if (h.size() != 6) return kNothing;
        unsigned long v = wcstoul(h.c_str(), nullptr, 16);
        r = v >> 16 & 255, g = v >> 8 & 255, b = v & 255;
    } else if (StartsWith(t, L"rgb")) {  // "rgb(51, 153, 255)" or "rgb 51 153 255"
        std::vector<int> v;
        for (size_t i = 3; i < t.size();) {
            if (iswdigit(t[i])) {
                wchar_t* end;
                unsigned long n = wcstoul(t.c_str() + i, &end, 10);
                if (n > 255) return kNothing;
                v.push_back((int)n);
                i = end - t.c_str();
            } else if (wcschr(L"(), ", t[i])) {
                i++;
            } else {
                return kNothing;
            }
        }
        if (v.size() != 3) return kNothing;
        r = v[0], g = v[1], b = v[2];
    } else {
        return kNothing;
    }
    double R = r / 255.0, G = g / 255.0, B = b / 255.0, hi = std::max({R, G, B}), lo = std::min({R, G, B}), d = hi - lo, l = (hi + lo) / 2;
    double s = d == 0 ? 0 : d / (1 - std::fabs(2 * l - 1)), h = 0;
    if (d > 0) h = 60 * (hi == R ? std::fmod((G - B) / d + 6, 6) : hi == G ? (B - R) / d + 2 : (R - G) / d + 4);
    wchar_t hex[16], rgb[32], hsl[32];
    swprintf(hex, 16, L"#%02X%02X%02X", r, g, b);
    swprintf(rgb, 32, L"rgb(%d, %d, %d)", r, g, b);
    swprintf(hsl, 32, L"hsl(%.0f, %.0f%%, %.0f%%)", h, s * 100, l * 100);
    std::wstring file = SwatchFile(r, g, b), icon = file.empty() ? Glyph(0xE790) : L"{\"path\":" + JsonEscape(file) + L"}";
    return L"[" + Item(L"hex", hex, L"HEX · Enter to copy", icon, CopyAction(hex), 1.0) + L"," +
           Item(L"rgb", rgb, L"RGB · Enter to copy", icon, CopyAction(rgb), 0.99) + L"," +
           Item(L"hsl", hsl, L"HSL · Enter to copy", icon, CopyAction(hsl), 0.98) + L"]";
}
}  // namespace ext_colors

// ---- extensions/dates.cpp ----
namespace ext_dates {
// Days since 1970-01-01 in the Gregorian calendar, and back.
static long long DayNumber(int y, int m, int d) {
    y -= m <= 2;
    long long era = (y >= 0 ? y : y - 399) / 400;
    int yoe = (int)(y - era * 400), doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    return era * 146097 + (yoe * 365 + yoe / 4 - yoe / 100 + doy) - 719468;
}
static void FromDayNumber(long long z, int* y, int* m, int* d) {
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = (int)(z - era * 146097), yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100), mp = (5 * doy + 2) / 153;
    *d = doy - (153 * mp + 2) / 5 + 1;
    *m = mp < 10 ? mp + 3 : mp - 9;
    *y = (int)(yoe + era * 400) + (*m <= 2);
}
static int Weekday(long long n) { return (int)(((n + 4) % 7 + 7) % 7); }  // 0 = Sunday
static int DaysInMonth(int y, int m) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[m - 1] + (m == 2 && y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
}
static bool ValidDate(int y, int m, int d) { return y >= 1601 && y <= 9999 && m >= 1 && m <= 12 && d >= 1 && d <= DaysInMonth(y, m); }
static long long Today() {
    SYSTEMTIME st;
    GetLocalTime(&st);
    return DayNumber(st.wYear, st.wMonth, st.wDay);
}
static std::wstring LongDate(long long n) {
    int y, m, d;
    FromDayNumber(n, &y, &m, &d);
    SYSTEMTIME st{(WORD)y, (WORD)m, (WORD)Weekday(n), (WORD)d};
    wchar_t b[96] = L"";
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &st, nullptr, b, 96, nullptr);
    return b;
}
static long long EasterDay(int y) {
    int a = y % 19, b = y / 100, c = y % 100, d = b / 4, e = b % 4, f = (b + 8) / 25, g = (b - f + 1) / 3, h = (19 * a + b - d - g + 15) % 30;
    int i = c / 4, k = c % 4, l = (32 + 2 * e + 2 * i - h - k) % 7, m = (a + 11 * h + 22 * l) / 451, x = h + l - 7 * m + 114;
    return DayNumber(y, x / 31, x % 31 + 1);
}
static bool Holiday(std::wstring const& s, int y, long long* n) {
    struct Fixed { const wchar_t* names; int m, d; };
    static const Fixed fixed[] = {
        {L"|christmas|xmas|christmas day|", 12, 25}, {L"|christmas eve|", 12, 24}, {L"|boxing day|", 12, 26},
        {L"|new year|new years|new year's|new year's day|new years day|", 1, 1}, {L"|new year's eve|new years eve|", 12, 31},
        {L"|halloween|", 10, 31}, {L"|valentine's day|valentines day|valentines|valentine's|", 2, 14},
        {L"|st patrick's day|st patricks day|", 3, 17}, {L"|independence day|4th of july|fourth of july|", 7, 4}};
    for (auto& f : fixed)
        if (wcsstr(f.names, (L"|" + s + L"|").c_str())) return *n = DayNumber(y, f.m, f.d), true;
    if (s == L"easter" || s == L"easter sunday") return *n = EasterDay(y), true;
    if (s == L"thanksgiving" || s == L"thanksgiving day") {  // US: the fourth Thursday of November
        long long first = DayNumber(y, 11, 1);
        return *n = first + (4 - Weekday(first) + 7) % 7 + 21, true;
    }
    return false;
}
// A date without a year is its next occurrence (dir > 0) or its last one (dir < 0).
static bool ParseDate(std::wstring s, int dir, long long* out) {
    s = Trim(s);
    long long today = Today(), probe;
    int thisYear, tm, td;
    FromDayNumber(today, &thisYear, &tm, &td);
    if (s == L"today" || s == L"now") return *out = today, true;
    if (s == L"tomorrow") return *out = today + 1, true;
    if (s == L"yesterday") return *out = today - 1, true;
    auto nearest = [&](auto&& inYear) {  // inYear may fail for a year (Feb 29)
        for (int k = 0; k <= 8; k++) {
            long long n;
            if (inYear(thisYear + (dir > 0 ? k : -k), &n) && (dir > 0 ? n >= today : n <= today)) return *out = n, true;
        }
        return false;
    };
    if (Holiday(s, thisYear, &probe)) return nearest([&](int y, long long* n) { return Holiday(s, y, n); });
    static const wchar_t* const days[] = {L"sunday", L"monday", L"tuesday", L"wednesday", L"thursday", L"friday", L"saturday"};
    static const wchar_t* const months[] = {L"january", L"february", L"march", L"april", L"may", L"june",
                                            L"july", L"august", L"september", L"october", L"november", L"december"};
    auto isName = [](std::wstring const& w, const wchar_t* full) { return w == full || (w.size() == 3 && !wcsncmp(full, w.c_str(), 3)); };
    std::wstring w = StartsWith(s, L"next ") || StartsWith(s, L"last ") ? s.substr(5) : s;
    for (int i = 0; i < 7; i++)
        if (isName(w, days[i])) {
            int away = dir > 0 ? (i - Weekday(today) + 7) % 7 : (Weekday(today) - i + 7) % 7;
            return *out = today + dir * (away ? away : 7), true;
        }
    std::vector<int> nums;
    std::vector<size_t> digits;
    int month = 0;
    for (size_t i = 0; i < s.size();) {
        size_t b = i;
        if (iswdigit(s[i])) {
            while (i < s.size() && iswdigit(s[i])) i++;
            if (i - b > 4) return false;
            nums.push_back(_wtoi(s.substr(b, i - b).c_str()));
            digits.push_back(i - b);
            std::wstring suffix = s.substr(i, 2);  // "25th"
            if ((suffix == L"st" || suffix == L"nd" || suffix == L"rd" || suffix == L"th") && (i + 2 == s.size() || !iswalpha(s[i + 2]))) i += 2;
        } else if (iswalpha(s[i])) {
            while (i < s.size() && iswalpha(s[i])) i++;
            std::wstring word = s.substr(b, i - b);
            if (word == L"of" || word == L"the") continue;
            if (month) return false;
            for (int k = 0; k < 12; k++)
                if (isName(word, months[k]) || (k == 8 && word == L"sept")) month = k + 1;
            if (!month) return false;
        } else if (wcschr(L" ,-/.", s[i])) {
            i++;
        } else {
            return false;
        }
    }
    int y = 0, m = 0, d = 0;
    if (month) {  // "dec 25", "25 december 2026"
        if (nums.empty() || nums.size() > 2 || digits[0] > 2 || (nums.size() == 2 && digits[1] != 4)) return false;
        m = month, d = nums[0], y = nums.size() == 2 ? nums[1] : 0;
    } else if (nums.size() == 3 && digits[0] == 4) {  // 2026-12-25
        y = nums[0], m = nums[1], d = nums[2];
    } else if (nums.size() == 2 || (nums.size() == 3 && digits[2] == 4)) {  // 12/25 or 25/12, whichever the user's region uses
        wchar_t order[4] = L"0";
        GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IDATE, order, 4);
        bool monthFirst = order[0] != L'1';
        m = nums[monthFirst ? 0 : 1], d = nums[monthFirst ? 1 : 0], y = nums.size() == 3 ? nums[2] : 0;
    } else {
        return false;
    }
    if (y) return ValidDate(y, m, d) && (*out = DayNumber(y, m, d), true);
    return nearest([&](int yy, long long* n) { return ValidDate(yy, m, d) && (*n = DayNumber(yy, m, d), true); });
}
static std::wstring WeeksAndDays(long long n) {
    if (n < 7) return L"";
    return L" · " + Plural(n / 7, L"week") + (n % 7 ? L" and " + Plural(n % 7, L"day") : L"");
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Normalize(text), rest;
    long long a, b;
    auto answer = [](std::wstring const& title, std::wstring const& sub, std::wstring const& copy) {
        return L"[" + Item(L"date", title, sub, Glyph(0xE787), CopyAction(copy)) + L"]";
    };
    if (After(t, {L"how many days until ", L"how many days till ", L"how many days to ", L"how long until ", L"days until ", L"days till ", L"days to "}, &rest)) {
        if (!ParseDate(rest, 1, &a)) return kNothing;
        long long n = a - Today();
        if (n < 0) return answer(Plural(-n, L"day") + L" ago", LongDate(a) + WeeksAndDays(-n), std::to_wstring(-n));
        return answer(n == 0 ? L"That's today" : Plural(n, L"day") + L" to go", LongDate(a) + WeeksAndDays(n), std::to_wstring(n));
    }
    if (After(t, {L"how many days since ", L"how long since ", L"days since "}, &rest)) {
        if (!ParseDate(rest, -1, &a) || a > Today()) return kNothing;
        long long n = Today() - a;
        return answer(Plural(n, L"day"), L"Since " + LongDate(a) + WeeksAndDays(n), std::to_wstring(n));
    }
    if (After(t, {L"how many days between ", L"days between "}, &rest)) {
        size_t at = rest.find(L" and ");
        if (at == std::wstring::npos || !ParseDate(rest.substr(0, at), 1, &a) || !ParseDate(rest.substr(at + 5), 1, &b)) return kNothing;
        long long n = std::llabs(b - a);
        return answer(Plural(n, L"day"), LongDate(std::min(a, b)) + L" – " + LongDate(std::max(a, b)) + WeeksAndDays(n), std::to_wstring(n));
    }
    if (After(t, {L"what day is ", L"what day was ", L"what day of the week is "}, &rest))
        return ParseDate(rest, 1, &a) ? answer(LongDate(a), L"Enter to copy", LongDate(a)) : kNothing;
    if (t == L"week number" || t == L"what week is it") {
        long long n = Today(), thursday = n - (Weekday(n) + 6) % 7 + 3;  // ISO 8601: a week belongs to the year of its Thursday
        int y, m, d;
        FromDayNumber(thursday, &y, &m, &d);
        long long week = (thursday - DayNumber(y, 1, 1)) / 7 + 1;
        return answer(L"Week " + std::to_wstring(week), LongDate(n) + L" · ISO week of " + std::to_wstring(y), std::to_wstring(week));
    }
    // "90 days from now", "3 weeks ago", "in 6 months"
    int sign = Before(t, {L" from now", L" from today"}, &rest) || After(t, {L"in "}, &rest) ? 1 : Before(t, {L" ago"}, &rest) ? -1 : 0;
    if (!sign) return kNothing;
    wchar_t* end = nullptr;
    long long n = wcstol(rest.c_str(), &end, 10);
    if (end == rest.c_str() || n < 0 || n > 100000) return kNothing;
    std::wstring unit = Trim(end);
    if (unit.size() > 1 && unit.back() == L's') unit.pop_back();
    long long r;
    if (unit == L"day") {
        r = Today() + sign * n;
    } else if (unit == L"week") {
        r = Today() + sign * 7 * n;
    } else if (unit == L"month" || unit == L"year") {
        int y, m, d;
        FromDayNumber(Today(), &y, &m, &d);
        long long total = y * 12LL + (m - 1) + sign * (unit == L"year" ? 12 * n : n);
        if (total < 1601 * 12 || total >= 9999 * 12) return kNothing;
        y = (int)(total / 12), m = (int)(total % 12) + 1;
        r = DayNumber(y, m, std::min(d, DaysInMonth(y, m)));  // Jan 31 + 1 month = Feb 28
    } else {
        return kNothing;
    }
    if (r < DayNumber(1601, 1, 1) || r > DayNumber(9999, 12, 31)) return kNothing;
    return answer(LongDate(r), Plural(n, unit.c_str()) + (sign > 0 ? L" from today" : L" ago"), LongDate(r));
}
}  // namespace ext_dates

// ---- extensions/killProcess.cpp ----
namespace ext_killProcess {
static ULONGLONG ProcessCreated(HANDLE h) {
    FILETIME c{}, e, k, u;
    return GetProcessTimes(h, &c, &e, &k, &u) ? ((ULONGLONG)c.dwHighDateTime << 32) | c.dwLowDateTime : 0;
}

// "kill <part of a process name>": Enter ends that process. Nothing is listed until two letters are
// typed, so "kill" + Enter can't end something by accident, and "kill e" doesn't list half the machine.
static std::wstring Items(std::wstring const& text) {
    std::wstring t = Lower(Trim(text));
    std::wstring filter = t.rfind(L"kill ", 0) == 0 ? Trim(t.substr(5)) : L"";
    if (filter.size() > 4 && filter.compare(filter.size() - 4, 4, L".exe") == 0) filter.resize(filter.size() - 4);
    if (filter.size() < 2) {
        return kNothing;
    }
    struct Proc { DWORD pid; ULONGLONG created; std::wstring name, path; SIZE_T mem; int tier; };
    std::vector<Proc> procs;
    DWORD self = GetCurrentProcessId();
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W pe{sizeof(pe)};
        for (BOOL ok = Process32FirstW(snap, &pe); ok; ok = Process32NextW(snap, &pe)) {
            if (pe.th32ProcessID <= 4 || pe.th32ProcessID == self) continue;  // never the search host itself
            // Match the name without ".exe", so "exe" or "." doesn't match every process.
            std::wstring base = Lower(pe.szExeFile);
            if (size_t dot = base.rfind(L'.'); dot != std::wstring::npos && dot > 0) base.resize(dot);
            size_t at = base.find(filter);
            if (at == std::wstring::npos) continue;
            // The exact name first, then names that start with it, then matches after a separator.
            int tier = base.size() == filter.size() ? 0 : at == 0 ? 1 : (wcschr(L"-_. ", base[at - 1]) ? 2 : 3);
            // Only list what we could actually end.
            HANDLE h = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
            if (!h) continue;
            Proc p{pe.th32ProcessID, ProcessCreated(h), pe.szExeFile, L"", 0, tier};
            PROCESS_MEMORY_COUNTERS pmc{sizeof(pmc)};
            if (K32GetProcessMemoryInfo(h, &pmc, sizeof(pmc))) p.mem = pmc.WorkingSetSize;
            wchar_t path[MAX_PATH];
            DWORD n = MAX_PATH;
            if (QueryFullProcessImageNameW(h, 0, path, &n)) p.path = path;
            CloseHandle(h);
            procs.push_back(std::move(p));
        }
        CloseHandle(snap);
    }
    std::stable_sort(procs.begin(), procs.end(), [](Proc const& a, Proc const& b) {
        return a.tier != b.tier ? a.tier < b.tier : a.mem > b.mem;  // the best name match first, then the biggest
    });
    if (procs.size() > 8) procs.resize(8);
    std::wstring json = L"[";
    double score = 0.9;  // in that order
    for (auto& p : procs) {
        wchar_t sub[128];
        swprintf(sub, 128, L"PID %lu \u00b7 %.0f MB \u00b7 Enter to end it", p.pid, p.mem / 1048576.0);
        if (json.size() > 1) json += L",";
        json += L"{\"id\":\"" + std::to_wstring(p.pid) + L":" + std::to_wstring(p.created) + L"\",\"title\":" + JsonEscape(L"End " + p.name) +
                L",\"subtitle\":" + JsonEscape(sub) + L",\"icon\":" +
                (p.path.empty() ? std::wstring(L"{\"glyph\":\"\\uE71A\"}") : L"{\"path\":" + JsonEscape(p.path) + L"}") +
                L",\"score\":" + Num(score, 3) + L"}";
        score -= 0.01;
    }
    return json + L"]";
}
// The id is "<pid>:<creation time>": PIDs are reused, so make sure it's still the listed process.
static void Invoke(std::wstring const& item) {
    wchar_t* end = nullptr;
    DWORD pid = wcstoul(item.c_str(), &end, 10);
    ULONGLONG created = end && *end == L':' ? wcstoull(end + 1, nullptr, 10) : 0;
    if (pid <= 4 || pid == GetCurrentProcessId() || !created) return;
    HANDLE h = OpenProcess(PROCESS_TERMINATE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return;
    bool same = ProcessCreated(h) == created;
    BOOL ok = same && TerminateProcess(h, 1);
    CloseHandle(h);
    Wh_Log(L"kill %lu: %s", pid, ok ? L"ok" : same ? L"failed" : L"process changed");
}
}  // namespace ext_killProcess

// ---- extensions/random.cpp ----
namespace ext_random {
// Uniform in [0, n), from the system's cryptographic generator, without modulo bias.
static bool RandomBelow(UINT32 n, UINT32* out) {
    UINT32 limit = 0xFFFFFFFFu - 0xFFFFFFFFu % n, v;
    do {
        if (BCryptGenRandom(nullptr, (PUCHAR)&v, sizeof(v), BCRYPT_USE_SYSTEM_PREFERRED_RNG) < 0) return false;
    } while (v >= limit);
    *out = v % n;
    return true;
}
static bool IsNumber(std::wstring const& s, size_t maxDigits) {
    return !s.empty() && s.size() <= maxDigits && s.find_first_not_of(L"0123456789") == std::wstring::npos;
}
static std::wstring Row(const wchar_t* id, std::wstring const& result, std::wstring const& sub) {
    return L"[" + Item(id, result, sub + L" · Enter to copy", Glyph(0xE8B1), CopyAction(result)) + L"]";
}
static std::wstring Password(size_t length) {
    // No look-alikes (0/O, 1/l/I), and at least one of each kind.
    static const wchar_t kChars[] = L"abcdefghijkmnopqrstuvwxyzABCDEFGHJKLMNPQRSTUVWXYZ23456789!#$%&*+-=?@_";
    for (int tries = 0; tries < 1000; tries++) {
        std::wstring pw;
        bool lower = false, upper = false, digit = false, sign = false;
        while (pw.size() < length) {
            UINT32 v;
            if (!RandomBelow(ARRAYSIZE(kChars) - 1, &v)) return L"";
            wchar_t c = kChars[v];
            pw += c;
            (c >= L'a' && c <= L'z' ? lower : c >= L'A' && c <= L'Z' ? upper : c >= L'0' && c <= L'9' ? digit : sign) = true;
        }
        if (lower && upper && digit && sign) return pw;
    }
    return L"";
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Normalize(text), rest;
    UINT32 v;
    if (t == L"flip a coin" || t == L"flip coin" || t == L"coin flip" || t == L"coin toss" || t == L"heads or tails")
        return RandomBelow(2, &v) ? Row(L"coin", v ? L"Heads" : L"Tails", L"Coin flip") : kNothing;
    if (t == L"guid" || t == L"uuid" || t == L"new guid" || t == L"new uuid") {
        GUID g;
        wchar_t s[64];
        if (FAILED(CoCreateGuid(&g)) || !StringFromGUID2(g, s, 64)) return kNothing;
        return Row(L"guid", Lower(std::wstring(s + 1, wcslen(s) - 2)), L"New GUID");
    }
    // A bare "password" is left alone: that's someone looking for a setting or an app.
    bool named = t == L"new password" || t == L"generate password" || t == L"random password" || t == L"password generator";
    if (named || After(t, {L"new password ", L"generate password ", L"random password ", L"password "}, &rest)) {
        if (!named && !IsNumber(rest, 3)) return kNothing;
        int n = named ? 20 : _wtoi(rest.c_str());
        if (n < 8 || n > 128) return kNothing;
        std::wstring pw = Password(n);
        if (pw.empty()) return kNothing;
        return L"[" + Item(L"password", pw, L"New password, " + std::to_wstring(n) + L" characters · Enter to copy, kept out of clipboard history",
                           Glyph(0xE8D7), CopyAction(pw, true)) + L"]";
    }
    // "roll a die", "roll 2d6", "d20"
    std::wstring dice = t;
    if (After(t, {L"roll a ", L"roll "}, &rest)) dice = rest == L"die" || rest == L"dice" ? L"1d6" : rest;
    if (size_t d = dice.find(L'd'); d != std::wstring::npos && (d == 0 || IsNumber(dice.substr(0, d), 2)) && IsNumber(dice.substr(d + 1), 4)) {
        int count = d ? _wtoi(dice.c_str()) : 1, sides = _wtoi(dice.c_str() + d + 1), sum = 0;
        if (count < 1 || count > 20 || sides < 2) return kNothing;
        std::wstring each;
        for (int i = 0; i < count; i++) {
            if (!RandomBelow(sides, &v)) return kNothing;
            sum += v + 1;
            each += (i ? L" + " : L"") + std::to_wstring(v + 1);
        }
        std::wstring name = L"Rolled " + std::to_wstring(count) + L"d" + std::to_wstring(sides);
        return Row(L"dice", std::to_wstring(sum), count > 1 ? name + L": " + each : name);
    }
    // "random number", "random 1-50", "random number between 1 and 50"
    long long lo = 1, hi = 100;
    if (t != L"random number") {
        if (!After(t, {L"random number between ", L"random number from ", L"random number ", L"random "}, &rest)) return kNothing;
        size_t at = rest.find_first_not_of(L"0123456789");
        std::wstring second;
        if (at == std::wstring::npos || at == 0 || !After(rest.substr(at), {L" and ", L" to ", L" - ", L"-", L" "}, &second)) return kNothing;
        std::wstring first = rest.substr(0, at);
        if (!IsNumber(first, 9) || !IsNumber(second, 9)) return kNothing;
        lo = _wtoi64(first.c_str()), hi = _wtoi64(second.c_str());
        if (lo > hi) std::swap(lo, hi);
    }
    if (!RandomBelow((UINT32)(hi - lo + 1), &v)) return kNothing;
    return Row(L"number", std::to_wstring(lo + v), L"Random number from " + std::to_wstring(lo) + L" to " + std::to_wstring(hi));
}
}  // namespace ext_random

// ---- extensions/units.cpp ----
namespace ext_units {
// names: space-separated aliases (matched ignoring case), the first is shown. cat 'T' (temperature): f is 1=C, 2=F, 3=K.
struct Unit { const wchar_t* names; char cat; double f; };
static const Unit kUnits[] = {
    {L"mm millimeter millimeters millimetre millimetres", 'L', 0.001},
    {L"cm centimeter centimeters centimetre centimetres", 'L', 0.01},
    {L"m meter meters metre metres", 'L', 1},
    {L"km kilometer kilometers kilometre kilometres kms", 'L', 1000},
    {L"in inch inches \"", 'L', 0.0254},
    {L"ft foot feet '", 'L', 0.3048},
    {L"yd yard yards yds", 'L', 0.9144},
    {L"mi mile miles", 'L', 1609.344},
    {L"nmi", 'L', 1852},
    {L"mg milligram milligrams", 'M', 1e-6},
    {L"g gram grams", 'M', 0.001},
    {L"kg kilogram kilograms kilo kilos kgs", 'M', 1},
    {L"t tonne tonnes", 'M', 1000},
    {L"oz ounce ounces", 'M', 0.028349523125},
    {L"lb lbs pound pounds", 'M', 0.45359237},
    {L"st stone", 'M', 6.35029318},
    {L"ml milliliter milliliters millilitre millilitres", 'V', 0.001},
    {L"l liter liters litre litres", 'V', 1},
    {L"tsp teaspoon teaspoons", 'V', 0.00492892159375},
    {L"tbsp tablespoon tablespoons", 'V', 0.01478676478125},
    {L"floz", 'V', 0.0295735295625},
    {L"cup cups", 'V', 0.2365882365},
    {L"pt pint pints", 'V', 0.473176473},
    {L"qt quart quarts", 'V', 0.946352946},
    {L"gal gallon gallons", 'V', 3.785411784},
    {L"ms millisecond milliseconds", 'D', 0.001},
    {L"s sec secs second seconds", 'D', 1},
    {L"min mins minute minutes", 'D', 60},
    {L"h hr hrs hour hours", 'D', 3600},
    {L"d day days", 'D', 86400},
    {L"wk week weeks wks", 'D', 604800},
    {L"yr year years yrs", 'D', 31557600},
    {L"m/s", 'S', 1},
    {L"km/h kmh kph km/hr", 'S', 1 / 3.6},
    {L"mph", 'S', 0.44704},
    {L"kn knot knots", 'S', 1852.0 / 3600},
    {L"ft/s", 'S', 0.3048},
    // Bytes are binary, as File Explorer shows them (1 MB = 1048576 bytes). Bits are decimal (1 Mb =
    // 1000000 bits). The byte rows come first, so "mb" still means megabytes while "Mb" is megabits.
    {L"B byte bytes", 'B', 1},
    {L"KB kilobyte kilobytes", 'B', 1024.0},
    {L"MB megabyte megabytes", 'B', 1048576.0},
    {L"GB gigabyte gigabytes", 'B', 1073741824.0},
    {L"TB terabyte terabytes", 'B', 1099511627776.0},
    {L"bit b bits", 'B', 0.125},
    {L"Kb kbit kbits kilobit kilobits", 'B', 125.0},
    {L"Mb mbit mbits megabit megabits", 'B', 125000.0},
    {L"Gb gbit gbits gigabit gigabits", 'B', 125000000.0},
    {L"Tb tbit tbits terabit terabits", 'B', 125000000000.0},
    {L"\u00b0C c celsius \u2103", 'T', 1},
    {L"\u00b0F f fahrenheit \u2109", 'T', 2},
    {L"K kelvin", 'T', 3},
};

// Exact case first, so "Mb" is megabits and "MB" megabytes; then any case, so "mb" or "KG" still work.
static const Unit* FindUnitAs(std::wstring const& name, std::wstring* shown, bool exactCase) {
    for (auto& u : kUnits) {
        const wchar_t* s = u.names;
        while (*s) {
            const wchar_t* e = wcschr(s, L' ');
            size_t n = e ? (size_t)(e - s) : wcslen(s);
            bool same = n == name.size() && (exactCase ? !wcsncmp(s, name.c_str(), n) : !_wcsnicmp(s, name.c_str(), n));
            if (same) {
                const wchar_t* fe = wcschr(u.names, L' ');
                *shown = fe ? std::wstring(u.names, fe) : std::wstring(u.names);
                return &u;
            }
            s += n;
            while (*s == L' ') s++;
        }
    }
    return nullptr;
}
static const Unit* FindUnit(std::wstring const& name, std::wstring* shown) {
    const Unit* u = FindUnitAs(name, shown, true);
    return u ? u : FindUnitAs(name, shown, false);
}

// Replaces every case-insensitive occurrence of from (lowercase) with to.
static void ReplaceCI(std::wstring& s, const wchar_t* from, const wchar_t* to) {
    size_t n = wcslen(from), m = wcslen(to);
    for (size_t i = Lower(s).find(from); i != std::wstring::npos; i = Lower(s).find(from, i + m)) s.replace(i, n, to);
}

// "<number or expression> <unit> to|in <unit>"
static bool ConvertUnits(std::wstring const& input, std::wstring* title, std::wstring* value) {
    std::wstring text = input;
    ReplaceCI(text, L"fl. oz", L"floz");  // "fl oz" is one unit
    ReplaceCI(text, L"fl oz", L"floz");
    std::wstring t = Lower(text);  // same length as text, so a position in t is a position in text
    size_t a = t.rfind(L" to "), b = t.rfind(L" in ");
    size_t pos = a == std::wstring::npos ? b : (b == std::wstring::npos ? a : std::max(a, b));
    if (pos == std::wstring::npos) return false;
    std::wstring left = Trim(text.substr(0, pos)), toName = Trim(text.substr(pos + 4));  // unit names keep their case
    size_t i = left.size();
    while (i > 0 && !iswdigit(left[i - 1]) && left[i - 1] != L')' && left[i - 1] != L'.' && left[i - 1] != L' ') i--;
    std::wstring fromName = left.substr(i), num = Trim(left.substr(0, i));
    if (fromName.empty() || toName.empty() || num.empty()) return false;
    std::wstring fromShown, toShown;
    const Unit* from = FindUnit(fromName, &fromShown);
    const Unit* to = FindUnit(toName, &toShown);
    double x;
    if (!from || !to || from->cat != to->cat || !Evaluate(num, false, &x)) return false;
    if (fromShown == L"floz") fromShown = L"fl oz";
    if (toShown == L"floz") toShown = L"fl oz";
    double y;
    if (from->cat == 'T') {
        double k = from->f == 1 ? x + 273.15 : from->f == 2 ? (x - 32) * 5 / 9 + 273.15 : x;
        y = to->f == 1 ? k - 273.15 : to->f == 2 ? (k - 273.15) * 9 / 5 + 32 : k;
        if (std::fabs(y) < 1e-9) y = 0;
    } else {
        y = x * from->f / to->f;
    }
    if (!std::isfinite(y)) return false;
    *value = Num(y, 12);  // copied in full, shown shorter
    *title = Num(x, 12) + L" " + fromShown + L" = " + (std::fabs(y) < 1e5 ? Num(y, 6) : *value) + L" " + toShown;
    return true;
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Trim(text), title, value;
    if (!ConvertUnits(t, &title, &value)) return kNothing;
    return L"[" + Item(L"result", title, t + L" · Enter to copy", Glyph(0xECC6), CopyAction(value)) + L"]";
}
}  // namespace ext_units

// ---- extensions/worldClock.cpp ----
namespace ext_worldClock {
// Places by Windows time zone. To add a city, put it in the right row.
struct ZoneNames { const wchar_t* zone; const wchar_t* names; };
static const ZoneNames kZones[] = {
    {L"UTC", L"utc|gmt|zulu"},
    {L"GMT Standard Time", L"london|uk|england|scotland|wales|edinburgh|manchester|dublin|ireland|lisbon|portugal|united kingdom"},
    {L"Greenwich Standard Time", L"reykjavik|iceland|accra|ghana|dakar|senegal"},
    {L"Morocco Standard Time", L"casablanca|morocco|marrakesh|rabat"},
    {L"Romance Standard Time", L"paris|france|madrid|spain|barcelona|brussels|belgium|copenhagen|denmark|cet|lyon|nice"},
    {L"W. Europe Standard Time", L"berlin|germany|munich|frankfurt|hamburg|amsterdam|netherlands|rome|italy|milan|venice|florence|vienna|austria|"
                                 L"zurich|geneva|bern|switzerland|stockholm|sweden|oslo|norway|luxembourg|monaco|malta"},
    {L"Central Europe Standard Time", L"prague|czech republic|czechia|budapest|hungary|belgrade|serbia|bratislava|slovakia|ljubljana|slovenia"},
    {L"Central European Standard Time", L"warsaw|poland|krakow|zagreb|croatia|sarajevo|bosnia|skopje"},
    {L"W. Central Africa Standard Time", L"lagos|nigeria|algiers|algeria|tunis|tunisia"},
    {L"GTB Standard Time", L"athens|greece|bucharest|romania|eet"},
    {L"FLE Standard Time", L"helsinki|finland|kyiv|kiev|ukraine|riga|latvia|tallinn|estonia|vilnius|lithuania|sofia|bulgaria"},
    {L"Egypt Standard Time", L"cairo|egypt"},
    {L"Israel Standard Time", L"jerusalem|tel aviv|israel"},
    {L"Middle East Standard Time", L"beirut|lebanon"},
    {L"South Africa Standard Time", L"johannesburg|cape town|south africa|harare|zimbabwe"},
    {L"Turkey Standard Time", L"istanbul|turkey|ankara"},
    {L"Russian Standard Time", L"moscow|russia|saint petersburg|st petersburg"},
    {L"Arab Standard Time", L"riyadh|saudi arabia|kuwait|doha|qatar|bahrain"},
    {L"Arabic Standard Time", L"baghdad|iraq"},
    {L"E. Africa Standard Time", L"nairobi|kenya|addis ababa|ethiopia|tanzania|uganda"},
    {L"Iran Standard Time", L"tehran|iran"},
    {L"Arabian Standard Time", L"dubai|abu dhabi|uae|united arab emirates|muscat|oman"},
    {L"Pakistan Standard Time", L"karachi|lahore|islamabad|pakistan"},
    {L"India Standard Time", L"mumbai|delhi|new delhi|bangalore|bengaluru|chennai|kolkata|hyderabad|pune|india|ist"},
    {L"Sri Lanka Standard Time", L"colombo|sri lanka"},
    {L"Nepal Standard Time", L"kathmandu|nepal"},
    {L"Bangladesh Standard Time", L"dhaka|bangladesh"},
    {L"SE Asia Standard Time", L"bangkok|thailand|jakarta|indonesia|hanoi|vietnam|ho chi minh city|saigon|phnom penh|cambodia"},
    {L"China Standard Time", L"beijing|shanghai|china|shenzhen|guangzhou|hong kong|macau|chongqing|chengdu"},
    {L"Taipei Standard Time", L"taipei|taiwan"},
    {L"Singapore Standard Time", L"singapore|kuala lumpur|malaysia|manila|philippines|bali"},
    {L"W. Australia Standard Time", L"perth"},
    {L"Tokyo Standard Time", L"tokyo|japan|osaka|kyoto|sapporo|jst"},
    {L"Korea Standard Time", L"seoul|korea|south korea|busan|kst"},
    {L"Cen. Australia Standard Time", L"adelaide"},
    {L"AUS Central Standard Time", L"darwin"},
    {L"AUS Eastern Standard Time", L"sydney|melbourne|canberra|australia|aest"},
    {L"E. Australia Standard Time", L"brisbane|gold coast|queensland"},
    {L"Tasmania Standard Time", L"hobart|tasmania"},
    {L"New Zealand Standard Time", L"auckland|wellington|christchurch|new zealand"},
    {L"Fiji Standard Time", L"fiji|suva"},
    {L"Hawaiian Standard Time", L"honolulu|hawaii|hst"},
    {L"Alaskan Standard Time", L"anchorage|alaska|juneau"},
    {L"Pacific Standard Time", L"los angeles|la|san francisco|sf|seattle|san diego|san jose|sacramento|portland|las vegas|vancouver|california|oregon|"
                               L"nevada|pst|pt|pacific"},
    {L"US Mountain Standard Time", L"phoenix|arizona|tucson"},
    {L"Mountain Standard Time", L"denver|colorado|salt lake city|utah|boise|calgary|edmonton|albuquerque|new mexico|montana|mst|mt|mountain"},
    {L"Central Standard Time", L"chicago|houston|dallas|austin|san antonio|texas|minneapolis|new orleans|nashville|memphis|st louis|kansas city|"
                               L"milwaukee|winnipeg|cst|ct|central"},
    {L"Central Standard Time (Mexico)", L"mexico city|mexico|guadalajara|monterrey"},
    {L"Canada Central Standard Time", L"regina|saskatchewan"},
    {L"Central America Standard Time", L"guatemala|costa rica|san salvador|honduras|nicaragua"},
    {L"Eastern Standard Time", L"new york|nyc|ny|boston|washington dc|washington|dc|miami|orlando|florida|atlanta|philadelphia|detroit|pittsburgh|"
                               L"charlotte|cleveland|toronto|montreal|ottawa|quebec|est|et|eastern"},
    {L"SA Pacific Standard Time", L"bogota|colombia|lima|peru|quito|ecuador|panama|jamaica|kingston"},
    {L"Cuba Standard Time", L"havana|cuba"},
    {L"Venezuela Standard Time", L"caracas|venezuela"},
    {L"SA Western Standard Time", L"puerto rico|san juan|la paz|bolivia"},
    {L"Atlantic Standard Time", L"halifax|nova scotia|bermuda"},
    {L"Newfoundland Standard Time", L"newfoundland|st john's"},
    {L"Pacific SA Standard Time", L"santiago|chile"},
    {L"Argentina Standard Time", L"buenos aires|argentina"},
    {L"E. South America Standard Time", L"sao paulo|rio de janeiro|rio|brazil|brasilia"},
    {L"Montevideo Standard Time", L"montevideo|uruguay"},
};
static const wchar_t* FindZone(std::wstring const& place) {
    for (auto& z : kZones)
        for (const wchar_t* s = z.names; *s;) {
            const wchar_t* e = wcschr(s, L'|');
            size_t n = e ? (size_t)(e - s) : wcslen(s);
            if (n == place.size() && !wcsncmp(s, place.c_str(), n)) return z.zone;
            s += n + (e ? 1 : 0);
        }
    return nullptr;
}
static long long Minutes(SYSTEMTIME const& st) {
    FILETIME ft{};
    SystemTimeToFileTime(&st, &ft);
    return (long long)((((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime) / 600000000ULL);
}

static std::wstring Items(std::wstring const& text) {
    std::wstring t = Normalize(text), place;
    if (!After(t, {L"what time is it in ", L"what's the time in ", L"current time in ", L"time in ", L"time at "}, &place) &&
        !Before(t, {L" time now", L" time"}, &place))
        return kNothing;
    const wchar_t* zone = FindZone(place);
    if (!zone) return kNothing;
    // Straight from the registry: EnumDynamicTimeZoneInformation loads the display names of every zone.
    struct { LONG bias, standardBias, daylightBias; SYSTEMTIME standardDate, daylightDate; } tzi;
    DWORD size = sizeof(tzi);
    std::wstring key = L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\Time Zones\\" + std::wstring(zone);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, key.c_str(), L"TZI", RRF_RT_REG_BINARY, nullptr, &tzi, &size) != ERROR_SUCCESS || size != sizeof(tzi)) return kNothing;
    DYNAMIC_TIME_ZONE_INFORMATION tz{};
    tz.Bias = tzi.bias, tz.StandardBias = tzi.standardBias, tz.DaylightBias = tzi.daylightBias;
    tz.StandardDate = tzi.standardDate, tz.DaylightDate = tzi.daylightDate;
    wcscpy_s(tz.TimeZoneKeyName, zone);
    SYSTEMTIME utc, there, here;
    GetSystemTime(&utc);
    if (!SystemTimeToTzSpecificLocalTimeEx(&tz, &utc, &there) || !SystemTimeToTzSpecificLocalTimeEx(nullptr, &utc, &here)) return kNothing;
    wchar_t clock[64] = L"", day[96] = L"";
    GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &there, nullptr, clock, 64);
    GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_LONGDATE, &there, nullptr, day, 96, nullptr);
    std::wstring diff = L"same time as you";
    if (long long mins = Minutes(there) - Minutes(here)) {
        double h = std::llabs(mins) / 60.0;
        diff = Num(h, 4) + (h == 1 ? L" hour " : L" hours ") + (mins > 0 ? L"ahead of you" : L"behind you");
    }
    std::wstring shown = TitleCase(place);
    if (place.size() <= 3 && place != L"rio") CharUpperBuffW(shown.data(), (DWORD)shown.size());  // "NYC", "EST"
    return L"[" + Item(L"time", std::wstring(clock) + L" in " + shown, std::wstring(day) + L" · " + diff, Glyph(0xE823), CopyAction(clock)) + L"]";
}
}  // namespace ext_worldClock

// ---- extensions/currency.cpp ----
namespace ext_currency {
static const wchar_t kCodes[] =
    L"USD AED AFN ALL AMD ANG AOA ARS AUD AWG AZN BAM BBD BDT BGN BHD BIF BMD BND BOB BRL BSD BTN BWP BYN "
    L"BZD CAD CDF CHF CLF CLP CNH CNY COP CRC CUP CVE CZK DJF DKK DOP DZD EGP ERN ETB EUR FJD FKP FOK GBP "
    L"GEL GGP GHS GIP GMD GNF GTQ GYD HKD HNL HRK HTG HUF IDR ILS IMP INR IQD IRR ISK JEP JMD JOD JPY KES "
    L"KGS KHR KID KMF KRW KWD KYD KZT LAK LBP LKR LRD LSL LYD MAD MDL MGA MKD MMK MNT MOP MRU MUR MVR MWK "
    L"MXN MYR MZN NAD NGN NIO NOK NPR NZD OMR PAB PEN PGK PHP PKR PLN PYG QAR RON RSD RUB RWF SAR SBD SCR "
    L"SDG SEK SGD SHP SLE SLL SOS SRD SSP STN SYP SZL THB TJS TMT TND TOP TRY TTD TVD TWD TZS UAH UGX UYU "
    L"UZS VES VND VUV WST XAF XCD XCG XDR XOF XPF YER ZAR ZMW ZWG ZWL";
struct CurrencyName { const wchar_t* names; const wchar_t* code; };
static const CurrencyName kNames[] = {
    {L"|$|us$|dollar|dollars|buck|bucks|us dollar|us dollars|", L"USD"}, {L"|€|euro|euros|", L"EUR"},
    {L"|£|pound|pounds|quid|pound sterling|british pounds|", L"GBP"}, {L"|¥|yen|japanese yen|", L"JPY"},
    {L"|₹|rupee|rupees|indian rupees|", L"INR"}, {L"|₩|won|korean won|", L"KRW"}, {L"|yuan|rmb|renminbi|", L"CNY"},
    {L"|c$|ca$|canadian dollar|canadian dollars|", L"CAD"}, {L"|a$|au$|australian dollar|australian dollars|", L"AUD"},
    {L"|nz$|new zealand dollars|", L"NZD"}, {L"|hk$|hong kong dollars|", L"HKD"}, {L"|s$|singapore dollars|", L"SGD"},
    {L"|swiss franc|swiss francs|franc|francs|", L"CHF"}, {L"|mexican peso|mexican pesos|", L"MXN"}, {L"|r$|real|reais|", L"BRL"},
    {L"|₽|ruble|rubles|", L"RUB"}, {L"|₺|lira|", L"TRY"}, {L"|₪|shekel|shekels|", L"ILS"}, {L"|₴|hryvnia|", L"UAH"},
    {L"|₱|philippine pesos|", L"PHP"}, {L"|฿|baht|", L"THB"}, {L"|₫|dong|", L"VND"}, {L"|zł|zloty|", L"PLN"}, {L"|rand|", L"ZAR"}};
// *common: a name, a symbol or a big currency, so "50 usd" is safe to answer without "to ...".
static std::wstring Code(std::wstring const& name, bool* common = nullptr) {
    if (common) *common = true;
    if (name.empty() || name.find(L'|') != std::wstring::npos) return L"";
    for (auto& c : kNames)
        if (wcsstr(c.names, (L"|" + name + L"|").c_str())) return c.code;
    std::wstring up = name;
    CharUpperBuffW(up.data(), (DWORD)up.size());
    if (name.size() != 3 || name.find(L' ') != std::wstring::npos || !wcsstr(kCodes, up.c_str())) return L"";
    if (common) *common = wcsstr(L"USD EUR GBP JPY CAD AUD CHF CNY INR KRW MXN BRL NZD SEK NOK DKK SGD HKD", up.c_str()) != nullptr;
    return up;
}
// "$1,200", "50 eur", "usd 20", "10k yen", or just "usd" (one of it).
static bool ParseMoney(std::wstring const& s, double* amount, std::wstring* code, bool* common, bool* hasNumber) {
    size_t a = s.find_first_of(L"0123456789.");
    *hasNumber = a != std::wstring::npos;
    std::wstring name = s, num = L"1";
    double scale = 1;
    if (*hasNumber) {
        size_t b = s.find_last_of(L"0123456789.") + 1;
        num = s.substr(a, b - a);
        std::wstring before = Trim(s.substr(0, a)), after = Trim(s.substr(b));
        if (!after.empty() && (after[0] == L'k' || after[0] == L'm') && (after.size() == 1 || after[1] == L' ')) {  // "10k usd", "$10k"
            scale = after[0] == L'k' ? 1e3 : 1e6;
            after = Trim(after.substr(1));
        }
        if (!before.empty() && !after.empty()) return false;
        name = before.empty() ? after : before;
    }
    for (size_t i = 0; (i = num.find(L',', i)) != std::wstring::npos;) {  // thousands separators
        size_t e = i + 1;
        while (e < num.size() && iswdigit(num[e])) e++;
        if (e - i != 4) return false;
        num.erase(i, 1);
    }
    *code = Code(name, common);
    if (code->empty() || !Evaluate(num, false, amount)) return false;
    *amount *= scale;
    return *amount >= 0 && std::isfinite(*amount);
}
struct Ask { double amount; std::wstring from, to; };
static bool Parse(std::wstring const& text, Ask* ask) {
    std::wstring t = Normalize(text), left = t, right;
    for (auto sep : {L" to ", L" into ", L" in "})
        if (size_t at = t.rfind(sep); at != std::wstring::npos) {
            left = Trim(t.substr(0, at)), right = Trim(t.substr(at + wcslen(sep)));
            break;
        }
    bool common, hasNumber;
    if (left.empty() || !ParseMoney(left, &ask->amount, &ask->from, &common, &hasNumber)) return false;
    if (!right.empty()) {
        ask->to = Code(right);
    } else {  // "$50": into the user's own currency
        if (!hasNumber || !common) return false;
        ask->to = Code(Lower(Setting(L"homeCurrency")));
        if (ask->to.empty()) {
            wchar_t b[16] = L"";
            GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SINTLSYMBOL, b, 16);
            ask->to = Code(Lower(b));
        }
    }
    return !ask->to.empty() && ask->to != ask->from;
}
// In the user's number format when shown, plain when copied.
static std::wstring Money(double v, bool shown) {
    int digits = v != 0 && v < 0.1 ? 6 : shown && v == std::floor(v) ? 0 : 2;
    wchar_t b[400], out[512], dec[8] = L".", thou[8] = L",";
    swprintf(b, 400, L"%.*f", digits, v);
    if (!shown) return b;
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, dec, 8);
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, thou, 8);
    NUMBERFMTW f{(UINT)digits, 1, 3, dec, thou, 1};
    return GetNumberFormatEx(LOCALE_NAME_USER_DEFAULT, 0, b, &f, out, 512) ? out : b;
}

static bool Wants(std::wstring const& text) {
    Ask ask;
    return Parse(text, &ask);
}
static std::wstring Items(std::wstring const& text) {
    Ask ask;
    std::wstring body;
    wdj::JsonObject o{nullptr};
    if (!Parse(text, &ask)) return kNothing;
    // The whole table for one base, so what's being converted never leaves the PC.
    if (!CachedGet(L"open.er-api.com", L"/v6/latest/USD", 6 * 3600 * 1000, &body) || !wdj::JsonObject::TryParse(body, o) || !o.HasKey(L"rates"))
        return Offline(L"Currency conversion");
    auto rates = o.GetNamedObject(L"rates");
    if (!rates.HasKey(ask.from) || !rates.HasKey(ask.to)) return kNothing;
    double from = rates.GetNamedNumber(ask.from), to = rates.GetNamedNumber(ask.to);
    if (from <= 0) return kNothing;
    double v = ask.amount * to / from;
    return L"[" + Item(L"money", Money(ask.amount, true) + L" " + ask.from + L" = " + Money(v, true) + L" " + ask.to,
                       L"1 " + ask.from + L" = " + Num(to / from, 5) + L" " + ask.to + L" · Daily rate · Enter to copy", Glyph(0xE8C7),
                       CopyAction(Money(v, false)), 1.0, Tag(L"Exchange Rate API")) + L"]";
}
}  // namespace ext_currency

// ---- extensions/dictionary.cpp ----
namespace ext_dictionary {
static bool Parse(std::wstring const& text, std::wstring* word) {
    std::wstring t = Normalize(text);
    if (!After(t, {L"define ", L"definition of ", L"meaning of "}, word) && !Before(t, {L" definition", L" meaning"}, word)) return false;
    if (word->size() < 2 || word->size() > 40) return false;
    for (wchar_t c : *word)
        if (!iswalpha(c) && c != L'-' && c != L'\'' && c != L' ') return false;
    return true;
}

static bool Wants(std::wstring const& text) {
    std::wstring word;
    return Parse(text, &word);
}
static std::wstring Items(std::wstring const& text) {
    std::wstring word, body, json = L"[";
    if (!Parse(text, &word)) return kNothing;
    if (!CachedGet(L"api.dictionaryapi.dev", L"/api/v2/entries/en/" + UrlEncode(word), 24 * 3600 * 1000ULL, &body)) return Offline(L"The dictionary");
    wdj::JsonArray entries{nullptr};
    if (body.empty() || !wdj::JsonArray::TryParse(body, entries)) return kNothing;
    std::vector<std::wstring> kinds;  // one row per part of speech
    for (auto e : entries) {
        auto entry = e.GetObject();
        std::wstring phonetic = JStr(entry, L"phonetic");
        if (!entry.HasKey(L"meanings")) continue;
        for (auto me : entry.GetNamedArray(L"meanings")) {
            auto m = me.GetObject();
            std::wstring kind = JStr(m, L"partOfSpeech"), first, list;
            if (kinds.size() >= 3 || std::find(kinds.begin(), kinds.end(), kind) != kinds.end() || !m.HasKey(L"definitions")) continue;
            int n = 0;
            for (auto de : m.GetNamedArray(L"definitions")) {
                std::wstring def = JStr(de.GetObject(), L"definition");
                if (def.empty() || n == 4) continue;
                if (!n++) first = def;
                list += (n > 1 ? L"," : L"") + CardText(std::to_wstring(n) + L". " + def, L",\"wrap\":true,\"spacing\":\"Small\"");
            }
            if (!n) continue;
            if (!kinds.empty()) json += L",";
            json += Item(L"def" + std::to_wstring(kinds.size()), JStr(entry, L"word", word) + L" (" + kind + L")" + (phonetic.empty() ? L"" : L"  " + phonetic),
                         first, Glyph(0xE82D), CopyAction(first), 1.0 - kinds.size() * 0.01, Tag(L"Wiktionary") + Card(list));
            kinds.push_back(kind);
        }
    }
    return json + L"]";
}
}  // namespace ext_dictionary

// ---- extensions/weather.cpp ----
namespace ext_weather {
struct Sky { int upTo; const wchar_t* text; const wchar_t* emoji; wchar_t glyph; };
static const Sky kSkies[] = {  // WMO weather codes, in order
    {0, L"clear", L"☀️", 0xE706}, {1, L"mostly clear", L"🌤️", 0xE706}, {2, L"partly cloudy", L"⛅", 0xE753}, {3, L"cloudy", L"☁️", 0xE753},
    {48, L"fog", L"🌫️", 0xE753}, {57, L"drizzle", L"🌦️", 0xE9E2}, {67, L"rain", L"🌧️", 0xE9E2}, {77, L"snow", L"🌨️", 0xE9C8},
    {82, L"rain showers", L"🌧️", 0xE9E2}, {86, L"snow showers", L"🌨️", 0xE9C8}, {99, L"thunderstorms", L"⛈️", 0xE9C6}};
static const Sky& SkyFor(int code) {
    for (auto& s : kSkies)
        if (code <= s.upTo) return s;
    return kSkies[3];
}

// Is this text about the weather? *place stays empty for "weather" on its own.
static bool Parse(std::wstring const& text, std::wstring* place) {
    std::wstring t = Normalize(text), rest;
    for (auto w : {L" right now", L" today", L" now", L" tonight", L" tomorrow", L" this week", L" this weekend"})
        if (EndsWith(t, w)) t = Trim(t.substr(0, t.size() - wcslen(w)));
    if (t == L"weather" || t == L"forecast" || t == L"weather forecast") return true;
    if (!After(t, {L"weather forecast ", L"weather ", L"forecast ", L"temperature in "}, &rest) && !Before(t, {L" weather forecast", L" weather", L" forecast"}, &rest))
        return false;
    After(rest, {L"in ", L"for ", L"at "}, &rest);
    // Only what can be a place name is sent anywhere, so not "weather widget" or "msn weather".
    if (rest.size() < 2 || rest.size() > 60) return false;
    static const wchar_t kNotPlaces[] = L" in for at on app apps widget widgets setting settings radar map maps msn news taskbar desktop windows microsoft google bing edge "
                                        L"channel station report alert alerts warning warnings icon icons wallpaper api website site live hourly daily weekly my ";
    for (std::wstring words = rest + L" "; !words.empty();) {
        size_t end = words.find(L' ');
        if (end && wcsstr(kNotPlaces, (L" " + words.substr(0, end + 1)).c_str())) return false;
        words.erase(0, end + 1);
    }
    for (wchar_t c : rest)
        if (!iswalpha(c) && !wcschr(L" ,.'-", c)) return false;
    *place = rest;
    return true;
}

struct Place { std::wstring name; double lat, lon; };
// 1: found, 0: no such place, -1: couldn't ask.
static int FindPlace(std::wstring const& text, Place* out) {
    std::wstring name = text, region;
    if (size_t c = text.find(L','); c != std::wstring::npos) name = Trim(text.substr(0, c)), region = Trim(text.substr(c + 1));
    for (int pass = 0; pass < 2; pass++) {
        std::wstring body;
        if (!CachedGet(L"geocoding-api.open-meteo.com", L"/v1/search?count=10&language=en&format=json&name=" + UrlEncode(name), 24 * 3600 * 1000ULL, &body)) return -1;
        wdj::JsonObject o{nullptr};
        if (wdj::JsonObject::TryParse(body, o) && o.HasKey(L"results"))
            for (auto e : o.GetNamedArray(L"results")) {
                auto p = e.GetObject();
                std::wstring state = JStr(p, L"admin1"), country = JStr(p, L"country"), code = JStr(p, L"country_code");
                if (!region.empty() && !StartsWith(Lower(state), region.c_str()) && !StartsWith(Lower(country), region.c_str()) && Lower(code) != region &&
                    !(region == L"uk" && code == L"GB") && !(region == L"usa" && code == L"US"))
                    continue;
                std::wstring where = code == L"US" && !state.empty() ? state : country;
                out->name = JStr(p, L"name") + (where.empty() ? L"" : L", " + where);
                out->lat = p.GetNamedNumber(L"latitude");
                out->lon = p.GetNamedNumber(L"longitude");
                return 1;
            }
        size_t space = text.rfind(L' ');  // "paris texas": try the last word as the region
        if (pass || !region.empty() || space == std::wstring::npos) return 0;
        name = Trim(text.substr(0, space)), region = text.substr(space + 1);
    }
    return 0;
}

static bool Imperial() {
    std::wstring units = Setting(L"weatherUnits");
    if (units == L"metric" || units == L"imperial") return units == L"imperial";
    wchar_t measure[4] = L"0";
    GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_IMEASURE, measure, 4);
    return measure[0] == L'1';
}
static std::wstring Degrees(double v) { return Num(std::round(v), 4) + L"°"; }

static bool Wants(std::wstring const& text) {
    std::wstring place;
    return Parse(text, &place);
}
static std::wstring Items(std::wstring const& text) {
    std::wstring want, body;
    if (!Parse(text, &want)) return kNothing;
    if (want.empty()) want = Lower(Setting(L"weatherCity"));
    if (want.empty())
        return L"[" + Item(L"setup", L"Weather where?", L"Type \"weather paris\", or set your city in the mod settings", Glyph(0xE706), kNoAction) + L"]";
    Place p;
    int found = FindPlace(want, &p);
    if (found < 0) return Offline(L"Weather");
    if (!found) return kNothing;
    bool us = Imperial();
    wchar_t path[512];
    swprintf(path, 512, L"/v1/forecast?latitude=%.4f&longitude=%.4f&current=temperature_2m,apparent_temperature,weather_code,wind_speed_10m"
                        L"&daily=weather_code,temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=auto&forecast_days=5%s",
             p.lat, p.lon, us ? L"&temperature_unit=fahrenheit&wind_speed_unit=mph" : L"");
    wdj::JsonObject o{nullptr};
    if (!CachedGet(L"api.open-meteo.com", path, 10 * 60 * 1000, &body) || !wdj::JsonObject::TryParse(body, o)) return Offline(L"Weather");
    auto now = o.GetNamedObject(L"current"), daily = o.GetNamedObject(L"daily");
    auto dates = daily.GetNamedArray(L"time"), codes = daily.GetNamedArray(L"weather_code"), highs = daily.GetNamedArray(L"temperature_2m_max"),
         lows = daily.GetNamedArray(L"temperature_2m_min"), rain = daily.GetNamedArray(L"precipitation_probability_max");
    auto num = [](wdj::JsonArray const& a, UINT32 i) { return a.GetAt(i).ValueType() == wdj::JsonValueType::Number ? a.GetNumberAt(i) : 0; };
    const Sky& sky = SkyFor((int)now.GetNamedNumber(L"weather_code"));
    std::wstring title = p.name + L": " + Degrees(now.GetNamedNumber(L"temperature_2m")) + (us ? L"F, " : L"C, ") + sky.text;
    std::wstring sub = L"Feels like " + Degrees(now.GetNamedNumber(L"apparent_temperature")) + L" · High " + Degrees(num(highs, 0)) + L", low " +
                       Degrees(num(lows, 0)) + L" · " + Num(num(rain, 0), 3) + L"% chance of rain · Wind " +
                       Num(std::round(now.GetNamedNumber(L"wind_speed_10m")), 4) + (us ? L" mph" : L" km/h");
    std::wstring columns;
    for (UINT32 i = 0; i < std::min({dates.Size(), codes.Size(), highs.Size(), lows.Size()}); i++) {
        int y, m, d;
        wchar_t day[32] = L"Today";
        if (i && swscanf(dates.GetStringAt(i).c_str(), L"%d-%d-%d", &y, &m, &d) == 3) {
            SYSTEMTIME st{(WORD)y, (WORD)m, 0, (WORD)d};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, L"ddd", day, 32, nullptr);
        }
        columns += std::wstring(i ? L"," : L"") + L"{\"type\":\"Column\",\"width\":\"stretch\",\"items\":[" +
                   CardText(day, L",\"horizontalAlignment\":\"Center\",\"weight\":\"Bolder\"") + L"," +
                   CardText(SkyFor((int)num(codes, i)).emoji, L",\"horizontalAlignment\":\"Center\",\"size\":\"ExtraLarge\",\"spacing\":\"Small\"") + L"," +
                   CardText(Degrees(num(highs, i)), L",\"horizontalAlignment\":\"Center\",\"spacing\":\"Small\"") + L"," +
                   CardText(Degrees(num(lows, i)), L",\"horizontalAlignment\":\"Center\",\"isSubtle\":true,\"spacing\":\"None\"") + L"]}";
    }
    return L"[" + Item(L"weather", title, sub, Glyph(sky.glyph), OpenAction(L"https://www.google.com/search?q=" + UrlEncode(L"weather " + p.name)), 1.0,
                       Tag(L"Open-Meteo") + Card(L"{\"type\":\"ColumnSet\",\"columns\":[" + columns + L"]}")) + L"]";
}
}  // namespace ext_weather

static Ext g_exts[] = {
    {L"calculator", L"Calculator", L"Sums, percentages, powers and functions. Enter copies the result", L"\xE8EF", false,
     nullptr, ext_calculator::Items, nullptr},
    {L"colors", L"Colors", L"Shows a color and converts it between HEX, RGB and HSL", L"\xE790", false,
     nullptr, ext_colors::Items, nullptr},
    {L"dates", L"Dates", L"Countdowns, days between dates and dates from now. Knows the common holidays", L"\xE787", false,
     nullptr, ext_dates::Items, nullptr},
    {L"killProcess", L"Kill process", L"Lists matching processes. Enter ends the selected one at once, so unsaved work in it is lost", L"\xE71A", false,
     nullptr, ext_killProcess::Items, ext_killProcess::Invoke},
    {L"random", L"Passwords, dice and coins", L"Strong passwords, random numbers, dice rolls, coin flips and GUIDs", L"\xE8B1", false,
     nullptr, ext_random::Items, nullptr},
    {L"units", L"Unit converter", L"Length, weight, volume, temperature, speed, time and data sizes", L"\xECC6", false,
     nullptr, ext_units::Items, nullptr},
    {L"worldClock", L"World clock", L"The time in cities, countries and time zones around the world", L"\xE823", false,
     nullptr, ext_worldClock::Items, nullptr},
    {L"currency", L"Currency converter", L"Converts between 160 currencies at today's rate", L"\xE8C7", true,
     ext_currency::Wants, ext_currency::Items, nullptr},
    {L"dictionary", L"Dictionary", L"English definitions", L"\xE82D", true,
     ext_dictionary::Wants, ext_dictionary::Items, nullptr},
    {L"weather", L"Weather", L"Current conditions and a 5-day forecast", L"\xE706", true,
     ext_weather::Wants, ext_weather::Items, nullptr},
};


static void ExtQuery(Ext& e, UINT64 q, std::wstring const& text) {
    e.latest = q;
    std::wstring r = kNothing;
    bool wanted = !e.wants || e.wants(text);
    ULONGLONG start = GetTickCount64();
    // Windows only sends a query once typing has paused. Online, wait a little longer, and don't ask
    // if a newer query replaced this one.
    if (e.online && wanted) {
        Sleep(100);
        wanted = g_alive && e.latest == q && FindQuery(q);
    }
    if (wanted) {
        try {
            r = e.items(text);
        } catch (...) {  // such as an online answer in an unknown shape
            Wh_Log(L"[%s] failed on this query", e.id);
        }
    }
    SubmitResults(q, r, TRUE);
    // Now and then Windows leaves out an answer that comes in after its other results. When this one had
    // to be fetched, have Windows ask this extension again; the answer is remembered by now.
    if (e.online && r != kNothing && e.latest == q && GetTickCount64() - start > 250) NotifyChanged(e.handle);
}

static UINT64 RegisterBuiltIn(std::wstring const& id, const wchar_t* name, const wchar_t* about, const wchar_t* glyph, ProviderCallbacks cb) {
    std::wstring err;
    UINT64 h = RegisterProvider(L"{\"id\":" + JsonEscape(L"builtin." + id) + L",\"name\":" + JsonEscape(name) + L",\"description\":" + JsonEscape(about) +
                                    L",\"glyph\":" + JsonEscape(glyph) + L"}",
                                std::move(cb), &err);
    if (!h) Wh_Log(L"built-in %s failed: %s", id.c_str(), err.c_str());
    return h;
}
static void SyncExt(Ext& e, bool want) {
    if (want && !e.handle) {
        ProviderCallbacks cb;
        cb.onQuery = [&e](UINT64 q, std::wstring const& text, std::wstring const&) { ExtQuery(e, q, text); };
        if (e.invoke)
            cb.onInvoke = [&e](std::wstring const& item, std::wstring const&, std::wstring const&, std::wstring const&) { e.invoke(item); };
        e.handle = RegisterBuiltIn(e.id, e.name, e.about, e.glyph, std::move(cb));
    } else if (!want) {
        if (UINT64 h = e.handle.exchange(0)) UnregisterProvider(h);
    }
}
static std::atomic<UINT64> g_customHandle{0};
static void SyncCommands(bool want) {
    if (want && !g_customHandle) {
        ProviderCallbacks cb;
        cb.onQuery = [](UINT64 q, std::wstring const& text, std::wstring const&) { CommandsQuery(q, text); };
        static const wchar_t kIcon[] = {0xE756, 0};
        g_customHandle = RegisterBuiltIn(L"commands", L"Custom commands", L"Keywords from the mod settings", kIcon, std::move(cb));
    } else if (!want) {
        if (UINT64 h = g_customHandle.exchange(0)) UnregisterProvider(h);
    }
}


// ---------------------------------------------------------------------------
// Lifetime
// ---------------------------------------------------------------------------
static void LoadSettings() {
    LoadCommands();
    // The developer settings only count while "developerOptions" is on (Windhawk 2.0 hides them otherwise).
    bool dev = Wh_GetIntSetting(L"developerOptions") != 0;
    g_settings.demoProvider = dev && Wh_GetIntSetting(L"developer.demoProvider");
    g_settings.pipeServer = dev && Wh_GetIntSetting(L"developer.pipeServer");
    g_settings.restartIfLate = !dev || Wh_GetIntSetting(L"developer.restartIfLate");
    int timeout = dev ? Wh_GetIntSetting(L"developer.queryTimeoutMs") : 0;
    g_settings.queryTimeoutMs = timeout >= 100 && timeout <= 60000 ? timeout : 4000;
}

// Registers or removes the built-in providers to match the settings.
static void SyncProviders() {
    for (auto& e : g_exts) SyncExt(e, Wh_GetIntSetting(L"features.%s", e.id) != 0);
    bool haveCommands;
    {
        std::lock_guard l(g_commandsLock);
        haveCommands = !g_commands.empty();
    }
    SyncCommands(haveCommands);
    if (g_settings.demoProvider) RegisterDemo();
    else UnregisterDemo();
}

static bool IsComposerProcess() {
    const wchar_t* cmd = GetCommandLineW();
    return cmd && StrStrIW(cmd, L"SystemComposerControl");
}

static CO_MTA_USAGE_COOKIE g_mtaCookie;
static bool g_started;
static bool g_stopped;

// Enabled while search was already running: Windows has read its provider list and won't re-read
// it (we never saw its Changed subscription), so restart the composer. It relaunches the next
// time search opens, with us in it.
static VOID CALLBACK LateLoadCheck(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    bool haveSubs;
    {
        std::lock_guard l(g_subsLock);
        haveSubs = !g_subs.empty();
    }
    if (!haveSubs && g_alive) {
        Wh_Log(L"loaded after search started; restarting the composer so it picks up our providers");
        TerminateProcess(GetCurrentProcess(), 0);
    }
}

BOOL Wh_ModInit() {
    g_stopped = false;
    LoadSettings();
    if (!IsComposerProcess()) return FALSE;  // not the search composer: nothing to do here
    if (FAILED(CoIncrementMTAUsage(&g_mtaCookie))) g_mtaCookie = nullptr;  // lets any thread use WinRT
    if (!PoolOpen()) return FALSE;
    g_alive = true;
    if (!SetCatalogHooks()) {
        g_alive = false;
        PoolClose();
        if (g_mtaCookie) CoDecrementMTAUsage(g_mtaCookie);
        return FALSE;
    }
    g_changeTimer = PoolTimer(ChangeTimerCb, nullptr);
    bool lateLoad = GetModuleHandleW(L"RunUX.AOT.dll") != nullptr;
    SyncProviders();
    if (g_settings.pipeServer) StartPipe();
    if (lateLoad && g_settings.restartIfLate)
        if (PTP_TIMER t = PoolTimer(LateLoadCheck, nullptr)) ArmTimer(t, 1500);
    g_started = true;
    Wh_Log(L"Search Menu Extensions running (pid %lu)", GetCurrentProcessId());
    return TRUE;
}

// Hooks are still active here: take our providers out and tell Windows to re-read the catalog.
void Wh_ModBeforeUninit() {
    if (!g_started || g_stopped) return;
    g_stopped = true;
    {
        std::lock_guard l(g_queriesLock);
        g_alive = false;  // no new providers or queries from here on (both re-check it under a lock)
    }
    StopPipe();  // pipe clients unregister their providers as they disconnect
    std::vector<UINT64> hs;
    for (auto& p : ProvidersSnapshot()) hs.push_back(p->handle);
    for (auto h : hs) UnregisterProvider(h, true);  // in-process clients get onDetach
    g_demo = 0;
    for (auto& e : g_exts) e.handle = 0;
    g_customHandle = 0;
    std::vector<std::shared_ptr<Query>> qs;
    {
        std::lock_guard l(g_queriesLock);
        for (auto& [k, q] : g_queries) qs.push_back(q);
    }
    for (auto& q : qs) FinishQuery(q, L"unloading");
    RaiseCatalogChanged();
}

void Wh_ModUninit() {
    if (!g_started) return;
    Wh_ModBeforeUninit();
    g_changeTimer = nullptr;
    PoolClose();  // waits for every worker callback and timer
    {
        std::lock_guard l(g_subsLock);
        std::vector<ChangedSub>().swap(g_subs);  // frees the buffer too
    }
    {
        std::lock_guard l(g_providersLock);
        std::vector<std::shared_ptr<Provider>>().swap(g_providers);
    }
    {
        std::lock_guard l(g_queriesLock);
        g_queries.clear();
    }
    ClearCache();
    ReleaseFactories();
    // Windows may still hold objects whose code lives in this DLL (definitions, items' delegates,
    // finished async operations). Give it a moment to drop them after the Changed event; if it
    // doesn't, restart the composer rather than let the DLL unload under them. Search relaunches
    // it on next use.
    for (int i = 0; i < 40 && g_liveObjects > 0; i++) Sleep(50);
    if (g_liveObjects == 0) Sleep(50);  // let the last Release return out of our code
    if (g_liveObjects > 0) {
        Wh_Log(L"Windows still holds %d of our objects; restarting the composer", g_liveObjects.load());
        TerminateProcess(GetCurrentProcess(), 0);
    }
    if (g_mtaCookie) CoDecrementMTAUsage(g_mtaCookie);
    g_mtaCookie = nullptr;
    g_started = false;
    Wh_Log(L"Search Menu Extensions stopped");
}

void Wh_ModSettingsChanged() {
    bool oldPipe = g_settings.pipeServer;
    LoadSettings();
    if (!g_started || g_stopped) return;
    SyncProviders();
    if (g_settings.pipeServer && !oldPipe) StartPipe();
    if (!g_settings.pipeServer && oldPipe) StopPipe();
}

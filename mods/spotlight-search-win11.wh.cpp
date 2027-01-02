// ==WindhawkMod==
// @id              spotlight-search-win11
// @name            Spotlight-Style Windows 11 Search
// @description     Transforms the redesigned Windows 11 Search (SystemComposerControl) into a macOS Spotlight launcher with Normal and Compact presets - keeping all native WinUI 3 UI and animations intact.
// @version         1.5.0
// @author          abdel
// @github          https://github.com/abdelrahman151112-byte
// @include         shellhost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lshlwapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Spotlight-Style Windows 11 Search

Transforms the redesigned Windows 11 Search (`Win + S`) into a macOS
Spotlight-style launcher at the top-center of the screen while keeping all
native Windows 11 animations and dynamic resizing intact.

> **Requirements:** Windows 11 builds with the redesigned Search experience
> (`SystemComposerControl` in `shellhost.exe`, e.g., Windows 11 Insider build
> 26320+ / KB5135566). On older Windows 11 builds this mod does nothing.

## Style Presets

Pick a preset in **Mod Settings -> Style preset** (switches live without
restarting):

### 1. Spotlight (Normal)
Native Windows 11 Search look and height, anchored at the top-center of the
screen with the search box on top, results expanding downward, and Bing /
empty-query recommendations removed.

![Spotlight Normal](https://i.imgur.com/6tWbEDO.png)

### 2. Spotlight Compact
Slims the search bar down to a single row:
- Vertically centers the search text.
- Keeps the native **Open** button vertically centered on the right of the same
  row (left-hand command-bar items are hidden in this preset).
- Automatically raises the bar slightly so it aligns cleanly where the Normal
  bar sits.

![Spotlight Compact](https://i.imgur.com/eFiSU8Q.png)

## Features & Settings

- **Top-center positioning:** Centers Search horizontally with configurable
  **Top margin** and **Horizontal shift** so results expand downward. *(If you
  also use Shell Flyout Positions, leave its "New search experience" setting at
  Windows default so the two mods don't compete.)*
- **Search bar on top, results below:** Reverses the internal layout order so
  the input bar sits above the results list.
- **Remove Bing & empty-query recommendations:** Strips "Search with Bing" web
  results and zero-state recommendations before they render, avoiding layout
  flicker.
- **Taskbar untouched:** Never modifies `explorer.exe` or hides the taskbar
  search pill - you can toggle that natively in Windows Taskbar Settings.

## Credits & Related Mods

Unlike [Shell Flyout Positions](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/shell-flyout-positions.wh.cpp)
(which repositions many different Windows shell flyouts) and
[New Windows Search Extensions](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/search-menu-extensions.wh.cpp)
(which adds and manages extra search providers), this mod is built solely to
turn the redesigned Windows 11 Search into a single cohesive macOS Spotlight
launcher—combining top-center downward expansion, a reversed input-on-top
layout, a single-row Compact bar, and Bing/zero-state removal.

- **m417z** ([Shell Flyout Positions](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/shell-flyout-positions.wh.cpp),
  MIT License) - `shellhost.exe` window tracking and top-center positioning
  approach.
- **TurtlesMaster1** ([New Windows Search Extensions](https://github.com/ramensoftware/windhawk-mods/blob/main/mods/search-menu-extensions.wh.cpp),
  MIT License) - `PaletteCatalog` provider filtering hooks and late-load
  restart pattern.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- stylePreset: normal
  $name: Style preset
  $description: Choose between Normal and Compact height for the Spotlight search bar (switches live)
  $options:
  - normal: Spotlight (Normal)
  - compact: Spotlight Compact (Slim single-row bar with Open button)
- topMargin: 140
  $name: Top margin (DIPs)
  $description: Distance from the top of the monitor work area to the top of the search bar (Compact mode auto-raises by 24 DIPs to match Normal)
- horizontalShift: 0
  $name: Horizontal shift (DIPs)
  $description: Optional horizontal offset from screen center (positive moves right, negative moves left)
- flipLayout: true
  $name: Search bar on top, results below
  $description: Reverses the internal PaletteComposer layout so the search input box sits above the results list
- removeBingResults: true
  $name: Remove Bing / web search results
  $description: Filters out "Search with Bing" and WebSearch palette providers at the catalog level before rendering
- removeZeroStateRecommendations: true
  $name: Remove empty-query recommendations
  $description: Filters out zero-state recommendations so Win + S opens as a clean search bar
- restartIfLate: true
  $name: Restart search when enabled late
  $description: If enabled while Search is already running, restarts the composer once so Windows reloads the filtered provider list on next Win + S
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <roapi.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <winrt/base.h>
#include <winstring.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>

#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <optional>
#include <set>
#include <string>
#include <vector>

// combaseapi.h only declares these for NTDDI_VERSION >= Windows 8, and
// windows.h is already included by windhawk_api.h before this file.
#if !defined(NTDDI_VERSION) || NTDDI_VERSION < 0x06020000
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI
CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* cookie);
extern "C" DECLSPEC_IMPORT HRESULT WINAPI
CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE cookie);
#endif

// ---------------------------------------------------------------------------
// Settings & global state
// ---------------------------------------------------------------------------
enum class StylePreset {
    Normal,
    Compact,
};

struct ModSettings {
    StylePreset preset = StylePreset::Normal;
    int topMargin = 140;
    int horizontalShift = 0;
    bool flipLayout = true;
    bool restartIfLate = true;

    bool IsCompact() const { return preset == StylePreset::Compact; }
};

static ModSettings g_settings;
static std::atomic<bool> g_removeBingResults{true};
static std::atomic<bool> g_removeZeroStateRecommendations{true};
static std::atomic<bool> g_unloading{false};
static bool g_started = false;
static CO_MTA_USAGE_COOKIE g_mtaCookie = nullptr;

static void LoadFilterSettings() {
    g_removeBingResults.store(Wh_GetIntSetting(L"removeBingResults") != 0,
                              std::memory_order_relaxed);
    g_removeZeroStateRecommendations.store(
        Wh_GetIntSetting(L"removeZeroStateRecommendations") != 0,
        std::memory_order_relaxed);
}

static void LoadUiSettings() {
    auto presetStr = WindhawkUtils::StringSetting::make(L"stylePreset");
    if (wcscmp(presetStr.get(), L"compact") == 0) {
        g_settings.preset = StylePreset::Compact;
    } else {
        g_settings.preset = StylePreset::Normal;
    }

    g_settings.topMargin = Wh_GetIntSetting(L"topMargin");
    g_settings.horizontalShift = Wh_GetIntSetting(L"horizontalShift");
    g_settings.flipLayout = Wh_GetIntSetting(L"flipLayout") != 0;
    g_settings.restartIfLate = Wh_GetIntSetting(L"restartIfLate") != 0;
}

static void LoadSettings() {
    LoadFilterSettings();
    LoadUiSettings();
}

static bool IsComposerProcess() {
    const wchar_t* cmd = GetCommandLineW();
    return cmd && StrStrIW(cmd, L"SystemComposerControl") != nullptr;
}

static bool ContainsIgnoreCase(std::wstring const& haystack,
                               const wchar_t* needle) {
    return !haystack.empty() &&
           StrStrIW(haystack.c_str(), needle) != nullptr;
}

// ---------------------------------------------------------------------------
// Cross-thread helper (runs a callback synchronously on the XAML UI thread)
// ---------------------------------------------------------------------------
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

static bool RunFromWindowThread(HWND hWnd,
                                RunFromWindowThreadProc_t proc,
                                PVOID procParam) {
    static const UINT runFromWindowThreadMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Param {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == runFromWindowThreadMsg) {
                    auto* p = reinterpret_cast<Param*>(cwp->lParam);
                    p->proc(p->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    Param param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadMsg, 0,
                 reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

// ---------------------------------------------------------------------------
// Part 1: PaletteCatalog filtering (strips Bing / WebSearch & ZeroState)
// PaletteCatalog vtable hooks, Changed subscriber tracking, and late-load
// restart pattern adapted from New Windows Search Extensions by
// TurtlesMaster1 (MIT License).
// ---------------------------------------------------------------------------
namespace CatalogFilter {

constexpr GUID IID_IPaletteCatalogStatics = {
    0x084D2066,
    0x3184,
    0x50F3,
    {0xA0, 0xFF, 0x98, 0x04, 0xFF, 0x4C, 0x00, 0x02}};
constexpr GUID IID_IPaletteCatalogPrivate = {
    0xDCAA0CAE,
    0x03E9,
    0x40B2,
    {0x94, 0x96, 0x67, 0x6C, 0xD0, 0x56, 0x82, 0x78}};

struct IPaletteKinds : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Values(UINT32* size,
                                                 HSTRING** values) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPrimaryKind(HSTRING* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsOfKind(HSTRING kindSpec,
                                               boolean* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsOfKinds(UINT32 size,
                                                HSTRING* kindSpecs,
                                                INT32 selector,
                                                boolean* result) = 0;
};

struct IPaletteExtensionDefinition : ::IInspectable {
    virtual HRESULT STDMETHODCALLTYPE CreateExtension(void* host,
                                                      void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ItemFactory(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ExtensionId(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PackageFamilyName(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ApplicationId(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Icon(void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Description(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AcceptedKindSpecs(UINT32* size,
                                                            HSTRING** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Publisher(HSTRING* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Properties(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Kinds(IPaletteKinds** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    get_ContainedKinds(IPaletteKinds** value) = 0;
};

struct IHandler2Ptr : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(void* a, void* b) = 0;
};

static std::wstring TakeHString(HSTRING h) {
    if (!h) {
        return {};
    }
    UINT32 len = 0;
    const wchar_t* buf = WindowsGetStringRawBuffer(h, &len);
    std::wstring out(buf ? buf : L"", len);
    WindowsDeleteString(h);
    return out;
}

static std::wstring BorrowHString(HSTRING h) {
    if (!h) {
        return {};
    }
    UINT32 len = 0;
    const wchar_t* buf = WindowsGetStringRawBuffer(h, &len);
    return std::wstring(buf ? buf : L"", len);
}

static std::vector<std::wstring> ReadKinds(IPaletteKinds* kinds) {
    std::vector<std::wstring> out;
    if (!kinds) {
        return out;
    }
    UINT32 count = 0;
    HSTRING* vals = nullptr;
    if (SUCCEEDED(kinds->get_Values(&count, &vals)) && vals) {
        out.reserve(count);
        for (UINT32 i = 0; i < count; i++) {
            out.push_back(TakeHString(vals[i]));
        }
        CoTaskMemFree(vals);
    }
    return out;
}

static std::mutex g_blockedIdsLock;
static std::set<std::wstring> g_blockedBingIds;

static void RecordBlockedBingId(std::wstring const& extId) {
    if (extId.empty()) {
        return;
    }
    std::lock_guard lock(g_blockedIdsLock);
    g_blockedBingIds.insert(extId);
}

static bool IsKnownBlockedBingId(std::wstring const& extId) {
    if (extId.empty()) {
        return false;
    }
    if (ContainsIgnoreCase(extId, L"BingSearch") ||
        ContainsIgnoreCase(extId, L"Microsoft.Bing") ||
        ContainsIgnoreCase(extId, L"WebSearch")) {
        return true;
    }
    std::lock_guard lock(g_blockedIdsLock);
    return g_blockedBingIds.count(extId) > 0;
}

struct DefInfo {
    std::wstring extId;
    std::wstring displayName;
    std::wstring pkgFamily;
    std::vector<std::wstring> kinds;
    std::vector<std::wstring> containedKinds;
    bool isBingOrWeb = false;
    bool isPureZeroState = false;
};

static DefInfo InspectDefinition(IPaletteExtensionDefinition* def) {
    DefInfo info;
    if (!def) {
        return info;
    }

    HSTRING h = nullptr;
    if (SUCCEEDED(def->get_ExtensionId(&h))) {
        info.extId = TakeHString(h);
    }
    h = nullptr;
    if (SUCCEEDED(def->get_DisplayName(&h))) {
        info.displayName = TakeHString(h);
    }
    h = nullptr;
    if (SUCCEEDED(def->get_PackageFamilyName(&h))) {
        info.pkgFamily = TakeHString(h);
    }

    winrt::com_ptr<IPaletteKinds> kinds;
    if (SUCCEEDED(def->get_Kinds(kinds.put())) && kinds) {
        info.kinds = ReadKinds(kinds.get());
    }
    winrt::com_ptr<IPaletteKinds> contained;
    if (SUCCEEDED(def->get_ContainedKinds(contained.put())) && contained) {
        info.containedKinds = ReadKinds(contained.get());
    }

    if (_wcsnicmp(info.extId.c_str(), L"Windhawk.", 9) == 0) {
        return info;
    }

    if (ContainsIgnoreCase(info.extId, L"BingSearch") ||
        ContainsIgnoreCase(info.extId, L"Microsoft.Bing") ||
        ContainsIgnoreCase(info.extId, L"WebSearch") ||
        ContainsIgnoreCase(info.pkgFamily, L"Microsoft.Bing") ||
        ContainsIgnoreCase(info.pkgFamily, L"WebSearch")) {
        info.isBingOrWeb = true;
    }

    bool hasZeroState = false;
    bool hasQueryResult = false;
    for (auto const& k : info.kinds) {
        if (ContainsIgnoreCase(k, L"WebSearch")) {
            info.isBingOrWeb = true;
        }
        if (ContainsIgnoreCase(k, L"ZeroState")) {
            hasZeroState = true;
        }
        if (ContainsIgnoreCase(k, L"QueryResult")) {
            hasQueryResult = true;
        }
    }
    for (auto const& ck : info.containedKinds) {
        if (ContainsIgnoreCase(ck, L"WebLink") ||
            ContainsIgnoreCase(ck, L"WebSearch")) {
            info.isBingOrWeb = true;
        }
    }

    info.isPureZeroState = hasZeroState && !hasQueryResult;

    if (info.isBingOrWeb) {
        RecordBlockedBingId(info.extId);
    }

    return info;
}

using GetPalette_t = HRESULT(STDMETHODCALLTYPE*)(void*, HSTRING, void**);
using GetPalettes_t = HRESULT(STDMETHODCALLTYPE*)(void*, UINT32*, void***);
using AddChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, ::IUnknown*, INT64*);
using RemoveChanged_t = HRESULT(STDMETHODCALLTYPE*)(void*, INT64);
using OpenDefault_t = HRESULT(STDMETHODCALLTYPE*)(void*, void**);
using GetOrdered_t = void(STDMETHODCALLTYPE*)(void*, HSTRING, UINT32*, void***);
using IsEnabled_t = BOOL(STDMETHODCALLTYPE*)(void*, HSTRING);

static GetPalette_t o_GetPalette = nullptr;
static GetPalettes_t o_GetPalettes = nullptr;
static AddChanged_t o_AddChanged = nullptr;
static RemoveChanged_t o_RemoveChanged = nullptr;
static GetOrdered_t o_GetOrdered = nullptr;
static IsEnabled_t o_IsEnabled = nullptr;
static IsEnabled_t o_IsUserDisabled = nullptr;

static void* g_catalogVt = nullptr;
static void* g_privateVt = nullptr;

static inline bool IsVtable(void* self, void* vt) {
    return vt && self && *reinterpret_cast<void**>(self) == vt;
}

struct ChangedSub {
    winrt::com_ptr<::IUnknown> catalog;
    winrt::com_ptr<::IUnknown> handler;
    INT64 token;
};

static std::mutex g_subsLock;
[[clang::no_destroy]] static std::vector<ChangedSub> g_subs;

static void ClearDefinitionsArray(UINT32* n, void*** arr) {
    if (!n || !arr) {
        return;
    }
    if (*arr) {
        for (UINT32 i = 0; i < *n; i++) {
            if ((*arr)[i]) {
                reinterpret_cast<::IUnknown*>((*arr)[i])->Release();
            }
        }
        CoTaskMemFree(*arr);
        *arr = nullptr;
    }
    *n = 0;
}

static void FilterDefinitionsArray(UINT32* n,
                                   void*** arr,
                                   const wchar_t* callerTag) {
    if (!n || !arr || !*arr || *n == 0) {
        return;
    }

    UINT32 originalCount = *n;
    UINT32 kept = 0;

    for (UINT32 i = 0; i < originalCount; i++) {
        auto* def =
            reinterpret_cast<IPaletteExtensionDefinition*>((*arr)[i]);
        if (!def) {
            continue;
        }

        DefInfo info = InspectDefinition(def);
        bool drop = (g_removeBingResults.load(std::memory_order_relaxed) &&
                     info.isBingOrWeb) ||
                    (g_removeZeroStateRecommendations.load(
                         std::memory_order_relaxed) &&
                     info.isPureZeroState);

        if (drop) {
            Wh_Log(L"[%s] Filtered provider: id='%s' name='%s' (bing=%d zero=%d)",
                   callerTag, info.extId.c_str(), info.displayName.c_str(),
                   info.isBingOrWeb ? 1 : 0, info.isPureZeroState ? 1 : 0);
            def->Release();
        } else {
            (*arr)[kept++] = (*arr)[i];
        }
    }

    if (kept == 0) {
        CoTaskMemFree(*arr);
        *arr = nullptr;
        *n = 0;
    } else {
        *n = kept;
    }
}

static HRESULT STDMETHODCALLTYPE h_GetPalettes(void* self,
                                               UINT32* n,
                                               void*** arr) {
    HRESULT hr = o_GetPalettes(self, n, arr);
    if (SUCCEEDED(hr) && !g_unloading && IsVtable(self, g_catalogVt)) {
        FilterDefinitionsArray(n, arr, L"GetPalettes");
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE h_GetPalette(void* self,
                                              HSTRING id,
                                              void** result) {
    if (!g_unloading && g_removeBingResults.load(std::memory_order_relaxed) &&
        IsVtable(self, g_catalogVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        if (result) {
            *result = nullptr;
        }
        return S_OK;
    }
    return o_GetPalette(self, id, result);
}

static HRESULT STDMETHODCALLTYPE h_AddChanged(void* self,
                                              ::IUnknown* handler,
                                              INT64* token) {
    HRESULT hr = o_AddChanged(self, handler, token);
    if (SUCCEEDED(hr) && handler && !g_unloading &&
        IsVtable(self, g_catalogVt)) {
        ChangedSub sub;
        sub.catalog.copy_from(reinterpret_cast<::IUnknown*>(self));
        sub.handler.copy_from(handler);
        sub.token = token ? *token : 0;
        std::lock_guard lock(g_subsLock);
        g_subs.push_back(std::move(sub));
    }
    return hr;
}

static HRESULT STDMETHODCALLTYPE h_RemoveChanged(void* self, INT64 token) {
    if (IsVtable(self, g_catalogVt)) {
        std::lock_guard lock(g_subsLock);
        std::erase_if(g_subs, [&](ChangedSub const& s) {
            return s.catalog.get() == self && s.token == token;
        });
    }
    return o_RemoveChanged(self, token);
}

static void STDMETHODCALLTYPE h_GetOrdered(void* self,
                                           HSTRING kind,
                                           UINT32* n,
                                           void*** arr) {
    o_GetOrdered(self, kind, n, arr);
    if (g_unloading || !IsVtable(self, g_privateVt)) {
        return;
    }

    std::wstring kindStr = BorrowHString(kind);
    if (g_removeZeroStateRecommendations.load(std::memory_order_relaxed) &&
        ContainsIgnoreCase(kindStr, L"ZeroState")) {
        ClearDefinitionsArray(n, arr);
        return;
    }

    if (g_removeBingResults.load(std::memory_order_relaxed) &&
        ContainsIgnoreCase(kindStr, L"WebSearch")) {
        ClearDefinitionsArray(n, arr);
        return;
    }

    FilterDefinitionsArray(n, arr, kindStr.c_str());
}

static BOOL STDMETHODCALLTYPE h_IsEnabled(void* self, HSTRING id) {
    if (!g_unloading && g_removeBingResults.load(std::memory_order_relaxed) &&
        IsVtable(self, g_privateVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        return FALSE;
    }
    return o_IsEnabled(self, id);
}

static BOOL STDMETHODCALLTYPE h_IsUserDisabled(void* self, HSTRING id) {
    if (!g_unloading && g_removeBingResults.load(std::memory_order_relaxed) &&
        IsVtable(self, g_privateVt) &&
        IsKnownBlockedBingId(BorrowHString(id))) {
        return TRUE;
    }
    return o_IsUserDisabled(self, id);
}

template <class F>
static bool HookSlot(void* target, F hook, F* orig, const wchar_t* name) {
    if (!target ||
        !Wh_SetFunctionHook(target, reinterpret_cast<void*>(hook),
                            reinterpret_cast<void**>(orig))) {
        Wh_Log(L"Failed to hook PaletteCatalog::%s", name);
        return false;
    }
    return true;
}

static bool SetCatalogHooks() {
    HMODULE mod = LoadLibraryExW(L"OSClient.API.dll", nullptr,
                                 LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!mod) {
        Wh_Log(L"OSClient.API.dll not found; catalog filtering skipped");
        return false;
    }

    using DGAF = HRESULT(WINAPI*)(HSTRING, ::IUnknown**);
    auto dgaf =
        reinterpret_cast<DGAF>(GetProcAddress(mod, "DllGetActivationFactory"));
    if (!dgaf) {
        return false;
    }

    winrt::hstring cls = L"Windows.UI.Palettes.PaletteCatalog";
    winrt::com_ptr<::IUnknown> factory;
    HRESULT hr = dgaf(static_cast<HSTRING>(winrt::get_abi(cls)), factory.put());
    winrt::com_ptr<::IInspectable> statics;
    if (FAILED(hr) || !factory ||
        FAILED(factory->QueryInterface(IID_IPaletteCatalogStatics,
                                       statics.put_void())) ||
        !statics) {
        Wh_Log(L"PaletteCatalog statics unavailable (0x%08lX)", hr);
        return false;
    }

    void** svt = *reinterpret_cast<void***>(statics.get());
    winrt::com_ptr<::IUnknown> catalog;
    winrt::com_ptr<::IUnknown> priv;
    hr = reinterpret_cast<OpenDefault_t>(svt[10])(statics.get(),
                                                  catalog.put_void());
    if (FAILED(hr) || !catalog) {
        Wh_Log(L"PaletteCatalog.OpenDefault failed (0x%08lX)", hr);
        return false;
    }
    if (FAILED(catalog->QueryInterface(IID_IPaletteCatalogPrivate,
                                       priv.put_void())) ||
        !priv) {
        Wh_Log(L"IPaletteCatalogPrivate unavailable");
        return false;
    }

    void** cvt = *reinterpret_cast<void***>(catalog.get());
    void** pvt = *reinterpret_cast<void***>(priv.get());
    g_catalogVt = cvt;
    g_privateVt = pvt;

    bool ok =
        HookSlot(cvt[6], h_GetPalette, &o_GetPalette, L"GetPalette") &&
        HookSlot(cvt[7], h_GetPalettes, &o_GetPalettes, L"GetPalettes") &&
        HookSlot(cvt[8], h_AddChanged, &o_AddChanged, L"add_Changed") &&
        HookSlot(cvt[9], h_RemoveChanged, &o_RemoveChanged,
                 L"remove_Changed") &&
        HookSlot(pvt[7], h_GetOrdered, &o_GetOrdered,
                 L"GetOrderedSourceDefinitions") &&
        HookSlot(pvt[8], h_IsEnabled, &o_IsEnabled, L"IsEnabled") &&
        HookSlot(pvt[9], h_IsUserDisabled, &o_IsUserDisabled,
                 L"IsUserDisabled");

    if (ok) {
        Wh_Log(L"PaletteCatalog hooks installed");
    }
    return ok;
}

static void RaiseCatalogChanged() {
    std::vector<ChangedSub> subs;
    {
        std::lock_guard lock(g_subsLock);
        subs = g_subs;
    }
    for (auto const& sub : subs) {
        try {
            reinterpret_cast<IHandler2Ptr*>(sub.handler.get())
                ->Invoke(sub.catalog.get(), nullptr);
        } catch (...) {
        }
    }
}

static bool HasSubscribers() {
    std::lock_guard lock(g_subsLock);
    return !g_subs.empty();
}

static void ClearSubscribers() {
    std::lock_guard lock(g_subsLock);
    std::vector<ChangedSub>().swap(g_subs);
}

}  // namespace CatalogFilter

// ---------------------------------------------------------------------------
// Part 2: Spotlight positioning, layout flip, and Compact preset
// Window tracking (ShowWindow/DestroyWindow + FocusManager) and ClippingAnchor
// margin positioning adapted from Shell Flyout Positions by m417z (MIT
// License).
// ---------------------------------------------------------------------------
namespace SpotlightUI {

namespace mux = winrt::Microsoft::UI::Xaml;

static std::atomic<HWND> g_searchWnd{nullptr};
static winrt::event_token g_gettingFocusToken{};
static winrt::event_token g_gotFocusToken{};
static bool g_inApplyStyle = false;

static winrt::weak_ref<mux::FrameworkElement> g_rootGridWeakRef;
static winrt::weak_ref<mux::FrameworkElement> g_clippingAnchorWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_backPlateWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_composerWeakRef;
static winrt::weak_ref<mux::Controls::Grid> g_composerCommandBarWeakRef;
static winrt::weak_ref<mux::Controls::Control> g_entryWeakRef;
static winrt::weak_ref<mux::Controls::Control> g_resultsListWeakRef;

static int64_t g_rootGridMarginToken = 0;
static int64_t g_horizontalAlignmentToken = 0;
static int64_t g_verticalAlignmentToken = 0;
static int64_t g_marginToken = 0;
static int64_t g_composerMarginToken = 0;
static int64_t g_composerCommandBarMarginToken = 0;
static int64_t g_resultsListMarginToken = 0;
static winrt::event_token g_backPlateLayoutUpdatedToken{};

// Saved original positioning & layout values
static std::optional<mux::HorizontalAlignment> g_origHorizontalAlignment;
static std::optional<mux::VerticalAlignment> g_origVerticalAlignment;
static std::optional<mux::Thickness> g_origClippingMargin;
static std::optional<mux::Thickness> g_origComposerMargin;
static std::optional<mux::Thickness> g_origComposerCommandBarMargin;
static std::optional<mux::Thickness> g_origResultsListMargin;

// Saved original Compact-affected values
static std::optional<double> g_origCmdBarRowMinHeight;
static std::optional<mux::GridLength> g_origCmdBarRowHeight;
static std::optional<mux::HorizontalAlignment> g_origCmdBarHorizAlign;
static std::optional<mux::VerticalAlignment> g_origCmdBarVertAlign;
static std::optional<mux::Thickness> g_origCmdBarPadding;
static std::vector<mux::Visibility> g_origCmdBarChildVis;
static std::vector<mux::VerticalAlignment> g_origCmdBarChildVertAlign;
static std::optional<double> g_origComposerMinHeight;
static std::optional<mux::Thickness> g_origComposerPadding;
static std::optional<double> g_origEntryMinHeight;
static std::optional<mux::Thickness> g_origEntryPadding;
static std::optional<mux::Thickness> g_origEntryMargin;
static std::optional<mux::VerticalAlignment> g_origEntryVertAlign;
static std::optional<mux::VerticalAlignment> g_origEntryVertContentAlign;
static bool g_compactApplied = false;

// Original 5 RowDefinition objects of BackPlate
static std::vector<winrt::weak_ref<mux::Controls::RowDefinition>> g_origRowDefs;
static bool g_rowsCurrentlyFlipped = false;
static uint32_t g_lastBackPlateChildCount = 0;

static bool IsSearchWindow(HWND hWnd) {
    DWORD processId = 0;
    if (!hWnd || !GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR className[64];
    return GetClassNameW(hWnd, className, ARRAYSIZE(className)) > 0 &&
           _wcsicmp(className, L"ShellUXFrameWindowClass") == 0;
}

static HWND FindSearchWindow() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (!IsSearchWindow(hWnd)) {
                return TRUE;
            }
            *reinterpret_cast<HWND*>(lParam) = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

static mux::FrameworkElement FindDirectChildByName(
    mux::DependencyObject const& parent,
    PCWSTR name) {
    int count = mux::Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = mux::Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<mux::FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }
    return nullptr;
}

static mux::FrameworkElement FindDescendantByName(
    mux::DependencyObject const& root,
    PCWSTR name,
    int maxDepth = 16) {
    if (!root || maxDepth <= 0) {
        return nullptr;
    }

    int count = mux::Media::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = mux::Media::VisualTreeHelper::GetChild(root, i);
        if (!child) {
            continue;
        }
        if (auto fe = child.try_as<mux::FrameworkElement>()) {
            if (fe.Name() == name) {
                return fe;
            }
        }
        if (auto found = FindDescendantByName(child, name, maxDepth - 1)) {
            return found;
        }
    }
    return nullptr;
}

static void ApplyBackPlateRowOrder(mux::Controls::Grid const& backPlate,
                                   bool wantFlipped) {
    if (!backPlate) {
        return;
    }

    auto rowDefs = backPlate.RowDefinitions();
    if (g_origRowDefs.empty()) {
        if (rowDefs.Size() != 5) {
            return;
        }
        g_origRowDefs.reserve(5);
        for (uint32_t i = 0; i < 5; i++) {
            g_origRowDefs.emplace_back(rowDefs.GetAt(i));
        }
        g_rowsCurrentlyFlipped = false;
    }

    if (g_rowsCurrentlyFlipped == wantFlipped) {
        return;
    }

    std::vector<mux::Controls::RowDefinition> orig;
    orig.reserve(5);
    for (auto const& weak : g_origRowDefs) {
        auto rd = weak.get();
        if (!rd) {
            return;
        }
        orig.push_back(std::move(rd));
    }

    rowDefs.Clear();
    if (wantFlipped) {
        rowDefs.Append(orig[3]);
        rowDefs.Append(orig[4]);
        rowDefs.Append(orig[0]);
        rowDefs.Append(orig[2]);
        rowDefs.Append(orig[1]);
    } else {
        for (uint32_t i = 0; i < 5; i++) {
            rowDefs.Append(orig[i]);
        }
    }

    g_rowsCurrentlyFlipped = wantFlipped;
}

static void SyncBackPlateChildRows(mux::Controls::Grid const& backPlate,
                                   bool wantFlipped) {
    if (!backPlate || g_origRowDefs.size() != 5) {
        return;
    }

    auto children = backPlate.Children();
    g_lastBackPlateChildCount = children.Size();

    for (uint32_t i = 0; i < children.Size(); i++) {
        auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
        if (!fe) {
            continue;
        }

        winrt::hstring name = fe.Name();
        int targetRow = -1;

        if (name == L"ComposerTipControl" || name == L"ComposerStatusControl") {
            targetRow = wantFlipped ? 0 : 3;
        } else if (name == L"Composer" || name == L"ComposerCommandBar") {
            targetRow = wantFlipped ? 1 : 4;
        } else if (name == L"NavigationBar") {
            targetRow = wantFlipped ? 2 : 0;
        } else if (name == L"StatusBannerArea") {
            targetRow = wantFlipped ? 3 : 2;
        } else if (name == L"ResultsHeightPresenter" ||
                   name == L"CategoryEmptyState") {
            targetRow = wantFlipped ? 4 : 1;
        }

        if (targetRow >= 0 && mux::Controls::Grid::GetRow(fe) != targetRow) {
            mux::Controls::Grid::SetRow(fe, targetRow);
        }
    }
}

static void ApplyLayoutFlip(bool restore) {
    auto backPlate = g_backPlateWeakRef.get();
    if (!backPlate) {
        return;
    }

    bool wantFlipped = !restore && g_settings.flipLayout;

    ApplyBackPlateRowOrder(backPlate, wantFlipped);
    SyncBackPlateChildRows(backPlate, wantFlipped);

    auto composer = g_composerWeakRef.get();
    auto composerCommandBar = g_composerCommandBarWeakRef.get();
    auto resultsList = g_resultsListWeakRef.get();

    if (composer) {
        if (!g_origComposerMargin) {
            g_origComposerMargin = composer.Margin();
        }
        if (wantFlipped) {
            auto origC = *g_origComposerMargin;
            composer.Margin(mux::Thickness{origC.Left, 0.0, origC.Right, 0.0});
        } else if (g_origComposerMargin) {
            composer.Margin(*g_origComposerMargin);
            if (restore) {
                g_origComposerMargin.reset();
            }
        }
    }

    if (composerCommandBar) {
        if (!g_origComposerCommandBarMargin) {
            g_origComposerCommandBarMargin = composerCommandBar.Margin();
        }
        if (wantFlipped) {
            auto origB = *g_origComposerCommandBarMargin;
            composerCommandBar.Margin(
                mux::Thickness{origB.Left, 0.0, origB.Right, 0.0});
        } else if (g_origComposerCommandBarMargin) {
            composerCommandBar.Margin(*g_origComposerCommandBarMargin);
            if (restore) {
                g_origComposerCommandBarMargin.reset();
            }
        }
    }

    if (resultsList) {
        if (!g_origResultsListMargin) {
            g_origResultsListMargin = resultsList.Margin();
        }
        if (wantFlipped) {
            auto origR = *g_origResultsListMargin;
            double composerTop =
                g_origComposerMargin ? g_origComposerMargin->Top : 4.0;
            resultsList.Margin(mux::Thickness{
                origR.Left,
                origR.Bottom + composerTop,
                origR.Right,
                origR.Top,
            });
        } else if (g_origResultsListMargin) {
            resultsList.Margin(*g_origResultsListMargin);
            if (restore) {
                g_origResultsListMargin.reset();
            }
        }
    }
}

// Compact mode: cuts Composer cleanly in half to a single sleek row (~48 DIPs)
// with vertically centered search text AND the Open button vertically centered
// on the right side of the same row.
static void ApplyCompactMode(bool restore) {
    auto composer = g_composerWeakRef.get();
    auto composerCommandBar = g_composerCommandBarWeakRef.get();
    auto entry = g_entryWeakRef.get();

    bool wantCompact = !restore && g_settings.IsCompact();

    if (!wantCompact && !g_compactApplied) {
        return;
    }

    if (composer) {
        auto cRows = composer.RowDefinitions();
        if (cRows.Size() >= 3) {
            auto cmdRow = cRows.GetAt(2);
            if (!g_origCmdBarRowMinHeight) {
                g_origCmdBarRowMinHeight = cmdRow.MinHeight();
                g_origCmdBarRowHeight = cmdRow.Height();
            }
            if (wantCompact) {
                cmdRow.MinHeight(0.0);
                cmdRow.Height(mux::GridLength{0.0, mux::GridUnitType::Pixel});
            } else {
                cmdRow.MinHeight(*g_origCmdBarRowMinHeight);
                cmdRow.Height(*g_origCmdBarRowHeight);
                if (restore) {
                    g_origCmdBarRowMinHeight.reset();
                    g_origCmdBarRowHeight.reset();
                }
            }
        }

        if (!g_origComposerPadding) {
            g_origComposerPadding = composer.Padding();
            g_origComposerMinHeight = composer.MinHeight();
        }
        if (wantCompact) {
            auto p = *g_origComposerPadding;
            composer.Padding(mux::Thickness{p.Left, 4.0, p.Right, 4.0});
            composer.MinHeight(46.0);
        } else {
            composer.Padding(*g_origComposerPadding);
            composer.MinHeight(*g_origComposerMinHeight);
            if (restore) {
                g_origComposerPadding.reset();
                g_origComposerMinHeight.reset();
            }
        }
    }

    if (entry) {
        if (!g_origEntryPadding) {
            g_origEntryMinHeight = entry.MinHeight();
            g_origEntryPadding = entry.Padding();
            g_origEntryMargin = entry.Margin();
            g_origEntryVertAlign = entry.VerticalAlignment();
            g_origEntryVertContentAlign = entry.VerticalContentAlignment();
        }
        if (wantCompact) {
            // Native EntryTextBoxPadding is (12, 12, 12, 0) with Margin
            // (0, 0, 0, -2), which pushes text to the bottom when Row 2 is
            // collapsed. Symmetric (12, 6, 86, 6) centers the text cleanly
            // while reserving space on the right for the Open button.
            auto origP = *g_origEntryPadding;
            entry.MinHeight(36.0);
            entry.Padding(mux::Thickness{
                origP.Left,
                6.0,
                std::max(origP.Right, 86.0),
                6.0,
            });
            entry.Margin(mux::Thickness{0.0, 0.0, 0.0, 0.0});
            entry.VerticalAlignment(mux::VerticalAlignment::Center);
            entry.VerticalContentAlignment(mux::VerticalAlignment::Center);
        } else {
            entry.MinHeight(*g_origEntryMinHeight);
            entry.Padding(*g_origEntryPadding);
            entry.Margin(*g_origEntryMargin);
            entry.VerticalAlignment(*g_origEntryVertAlign);
            entry.VerticalContentAlignment(*g_origEntryVertContentAlign);
            if (restore) {
                g_origEntryMinHeight.reset();
                g_origEntryPadding.reset();
                g_origEntryMargin.reset();
                g_origEntryVertAlign.reset();
                g_origEntryVertContentAlign.reset();
            }
        }
    }

    if (composerCommandBar) {
        if (!g_origCmdBarHorizAlign) {
            g_origCmdBarHorizAlign = composerCommandBar.HorizontalAlignment();
            g_origCmdBarVertAlign = composerCommandBar.VerticalAlignment();
            g_origCmdBarPadding = composerCommandBar.Padding();

            auto children = composerCommandBar.Children();
            g_origCmdBarChildVis.clear();
            g_origCmdBarChildVertAlign.clear();
            for (uint32_t i = 0; i < children.Size(); i++) {
                auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
                g_origCmdBarChildVis.push_back(
                    fe ? fe.Visibility() : mux::Visibility::Visible);
                g_origCmdBarChildVertAlign.push_back(
                    fe ? fe.VerticalAlignment()
                       : mux::VerticalAlignment::Bottom);
            }
        }

        if (wantCompact) {
            // Keep ComposerCommandBar VISIBLE so the Open button stays right
            // there! Anchor it Right + Center so it sits vertically centered
            // next to the text without intercepting clicks over Entry.
            auto origP = *g_origCmdBarPadding;
            composerCommandBar.HorizontalAlignment(
                mux::HorizontalAlignment::Right);
            composerCommandBar.VerticalAlignment(
                mux::VerticalAlignment::Center);
            composerCommandBar.Padding(
                mux::Thickness{0.0, 0.0, origP.Right, 0.0});

            auto children = composerCommandBar.Children();
            for (uint32_t i = 0; i < children.Size(); i++) {
                auto fe = children.GetAt(i).try_as<mux::FrameworkElement>();
                if (!fe) {
                    continue;
                }
                // Children 0 & 1 are left-aligned Leading/Context commands;
                // Child 2 is the right-aligned StackPanel holding Open.
                if (fe.HorizontalAlignment() ==
                    mux::HorizontalAlignment::Left) {
                    fe.Visibility(mux::Visibility::Collapsed);
                } else {
                    fe.VerticalAlignment(mux::VerticalAlignment::Center);
                }
            }
        } else {
            composerCommandBar.HorizontalAlignment(*g_origCmdBarHorizAlign);
            composerCommandBar.VerticalAlignment(*g_origCmdBarVertAlign);
            composerCommandBar.Padding(*g_origCmdBarPadding);

            auto children = composerCommandBar.Children();
            for (uint32_t i = 0;
                 i < children.Size() && i < g_origCmdBarChildVis.size(); i++) {
                if (auto fe =
                        children.GetAt(i).try_as<mux::FrameworkElement>()) {
                    fe.Visibility(g_origCmdBarChildVis[i]);
                    fe.VerticalAlignment(g_origCmdBarChildVertAlign[i]);
                }
            }
            if (restore) {
                g_origCmdBarHorizAlign.reset();
                g_origCmdBarVertAlign.reset();
                g_origCmdBarPadding.reset();
                g_origCmdBarChildVis.clear();
                g_origCmdBarChildVertAlign.clear();
            }
        }
    }

    g_compactApplied = wantCompact;
}

static void ApplySpotlightPosition(mux::FrameworkElement const& rootGrid,
                                   mux::FrameworkElement const& clippingAnchor,
                                   bool restore) {
    if (restore) {
        if (g_origHorizontalAlignment) {
            clippingAnchor.HorizontalAlignment(*g_origHorizontalAlignment);
            g_origHorizontalAlignment.reset();
        }
        if (g_origVerticalAlignment) {
            clippingAnchor.VerticalAlignment(*g_origVerticalAlignment);
            g_origVerticalAlignment.reset();
        }
        if (g_origClippingMargin) {
            clippingAnchor.Margin(*g_origClippingMargin);
            g_origClippingMargin.reset();
        }
        return;
    }

    if (!g_origHorizontalAlignment) {
        g_origHorizontalAlignment = clippingAnchor.HorizontalAlignment();
    }
    if (!g_origVerticalAlignment) {
        g_origVerticalAlignment = clippingAnchor.VerticalAlignment();
    }
    if (!g_origClippingMargin) {
        g_origClippingMargin = clippingAnchor.Margin();
    }

    HWND hWnd = g_searchWnd.load();
    if (!hWnd || !IsWindow(hWnd)) {
        return;
    }

    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{.cbSize = sizeof(MONITORINFO)};
    if (!GetMonitorInfoW(monitor, &monitorInfo)) {
        return;
    }

    UINT dpiX = 96;
    UINT dpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
    double scale = dpiX / 96.0;

    RECT windowRect{};
    if (!GetWindowRect(hWnd, &windowRect)) {
        return;
    }

    mux::Thickness rootMargin = rootGrid.Margin();
    double rootWidth = (windowRect.right - windowRect.left) / scale -
                       rootMargin.Left - rootMargin.Right;

    double workLeft =
        (monitorInfo.rcWork.left - windowRect.left) / scale - rootMargin.Left;
    double workTop =
        (monitorInfo.rcWork.top - windowRect.top) / scale - rootMargin.Top;
    double workRight =
        (monitorInfo.rcWork.right - windowRect.left) / scale - rootMargin.Left;

    mux::Thickness padding{};
    if (auto grid = clippingAnchor.try_as<mux::Controls::Grid>()) {
        padding = grid.Padding();
    }

    double shiftX = static_cast<double>(g_settings.horizontalShift);
    double topMargin = static_cast<double>(g_settings.topMargin);

    // Raise the slimmer Compact bar by 24 DIPs so it visually aligns cleanly
    // where the full-height Normal bar sits.
    constexpr double kCompactTopRaise = 24.0;
    if (g_settings.IsCompact()) {
        topMargin = std::max(0.0, topMargin - kCompactTopRaise);
    }

    mux::Thickness margin{};
    margin.Left = workLeft - padding.Left + shiftX;
    margin.Right = rootWidth - workRight - padding.Right - shiftX;
    margin.Top = workTop + topMargin - padding.Top;
    margin.Bottom = 0.0;

    clippingAnchor.HorizontalAlignment(mux::HorizontalAlignment::Center);
    clippingAnchor.VerticalAlignment(mux::VerticalAlignment::Top);
    clippingAnchor.Margin(margin);
}

static void ApplyAll(bool restore = false) {
    auto rootGrid = g_rootGridWeakRef.get();
    auto clippingAnchor = g_clippingAnchorWeakRef.get();
    if (!rootGrid || !clippingAnchor) {
        return;
    }

    g_inApplyStyle = true;
    try {
        ApplySpotlightPosition(rootGrid, clippingAnchor, restore);
        ApplyLayoutFlip(restore);
        ApplyCompactMode(restore);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"ApplyAll error 0x%08lX", hr);
    }
    g_inApplyStyle = false;
}

static void OnPropertyChanged(mux::DependencyObject const&,
                              mux::DependencyProperty const&) {
    if (!g_inApplyStyle && !g_unloading) {
        ApplyAll(false);
    }
}

static void UninitElements() {
    if (auto rootGrid = g_rootGridWeakRef.get()) {
        if (g_rootGridMarginToken) {
            rootGrid.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_rootGridMarginToken);
        }
    }
    if (auto clippingAnchor = g_clippingAnchorWeakRef.get()) {
        if (g_horizontalAlignmentToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::HorizontalAlignmentProperty(),
                g_horizontalAlignmentToken);
        }
        if (g_verticalAlignmentToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::VerticalAlignmentProperty(),
                g_verticalAlignmentToken);
        }
        if (g_marginToken) {
            clippingAnchor.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_marginToken);
        }
    }
    if (auto composer = g_composerWeakRef.get()) {
        if (g_composerMarginToken) {
            composer.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), g_composerMarginToken);
        }
    }
    if (auto composerCommandBar = g_composerCommandBarWeakRef.get()) {
        if (g_composerCommandBarMarginToken) {
            composerCommandBar.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(),
                g_composerCommandBarMarginToken);
        }
    }
    if (auto resultsList = g_resultsListWeakRef.get()) {
        if (g_resultsListMarginToken) {
            resultsList.UnregisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(),
                g_resultsListMarginToken);
        }
    }
    if (auto backPlate = g_backPlateWeakRef.get()) {
        if (g_backPlateLayoutUpdatedToken) {
            backPlate.LayoutUpdated(g_backPlateLayoutUpdatedToken);
        }
    }

    g_rootGridMarginToken = 0;
    g_horizontalAlignmentToken = 0;
    g_verticalAlignmentToken = 0;
    g_marginToken = 0;
    g_composerMarginToken = 0;
    g_composerCommandBarMarginToken = 0;
    g_resultsListMarginToken = 0;
    g_backPlateLayoutUpdatedToken = {};
}

static void InitElements(mux::FrameworkElement const& rootGrid,
                         mux::FrameworkElement const& clippingAnchor) {
    UninitElements();

    g_rootGridWeakRef = rootGrid;
    g_clippingAnchorWeakRef = clippingAnchor;
    g_origHorizontalAlignment.reset();
    g_origVerticalAlignment.reset();
    g_origClippingMargin.reset();
    g_origComposerMargin.reset();
    g_origComposerCommandBarMargin.reset();
    g_origResultsListMargin.reset();
    g_origCmdBarRowMinHeight.reset();
    g_origCmdBarRowHeight.reset();
    g_origCmdBarHorizAlign.reset();
    g_origCmdBarVertAlign.reset();
    g_origCmdBarPadding.reset();
    g_origCmdBarChildVis.clear();
    g_origCmdBarChildVertAlign.clear();
    g_origComposerMinHeight.reset();
    g_origComposerPadding.reset();
    g_origEntryMinHeight.reset();
    g_origEntryPadding.reset();
    g_origEntryMargin.reset();
    g_origEntryVertAlign.reset();
    g_origEntryVertContentAlign.reset();
    g_compactApplied = false;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
    g_lastBackPlateChildCount = 0;

    auto backPlateFe = FindDescendantByName(clippingAnchor, L"BackPlate");
    auto backPlate =
        backPlateFe ? backPlateFe.try_as<mux::Controls::Grid>() : nullptr;
    g_backPlateWeakRef = backPlate;

    auto composerFe =
        backPlate ? FindDirectChildByName(backPlate, L"Composer") : nullptr;
    auto composer =
        composerFe ? composerFe.try_as<mux::Controls::Grid>() : nullptr;
    auto composerCommandBarFe =
        backPlate ? FindDirectChildByName(backPlate, L"ComposerCommandBar")
                  : nullptr;
    auto composerCommandBar =
        composerCommandBarFe
            ? composerCommandBarFe.try_as<mux::Controls::Grid>()
            : nullptr;
    auto entryFe =
        composer ? FindDirectChildByName(composer, L"Entry") : nullptr;
    auto entry =
        entryFe ? entryFe.try_as<mux::Controls::Control>() : nullptr;
    auto resultsListFe =
        backPlate ? FindDescendantByName(backPlate, L"ResultsList", 8)
                  : nullptr;
    auto resultsList = resultsListFe
                           ? resultsListFe.try_as<mux::Controls::Control>()
                           : nullptr;

    g_composerWeakRef = composer;
    g_composerCommandBarWeakRef = composerCommandBar;
    g_entryWeakRef = entry;
    g_resultsListWeakRef = resultsList;

    Wh_Log(L"Bound elements: BackPlate=%d Composer=%d CommandBar=%d Entry=%d "
           L"ResultsList=%d",
           backPlate ? 1 : 0, composer ? 1 : 0, composerCommandBar ? 1 : 0,
           entry ? 1 : 0, resultsList ? 1 : 0);

    g_rootGridMarginToken = rootGrid.RegisterPropertyChangedCallback(
        mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    g_horizontalAlignmentToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::HorizontalAlignmentProperty(),
        OnPropertyChanged);
    g_verticalAlignmentToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::VerticalAlignmentProperty(), OnPropertyChanged);
    g_marginToken = clippingAnchor.RegisterPropertyChangedCallback(
        mux::FrameworkElement::MarginProperty(), OnPropertyChanged);

    if (composer) {
        g_composerMarginToken = composer.RegisterPropertyChangedCallback(
            mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    }
    if (composerCommandBar) {
        g_composerCommandBarMarginToken =
            composerCommandBar.RegisterPropertyChangedCallback(
                mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    }
    if (resultsList) {
        g_resultsListMarginToken = resultsList.RegisterPropertyChangedCallback(
            mux::FrameworkElement::MarginProperty(), OnPropertyChanged);
    }
    if (backPlate) {
        g_backPlateLayoutUpdatedToken = backPlate.LayoutUpdated(
            [](winrt::Windows::Foundation::IInspectable const&,
               winrt::Windows::Foundation::IInspectable const&) {
                if (g_inApplyStyle || g_unloading || !g_settings.flipLayout) {
                    return;
                }
                if (auto bp = g_backPlateWeakRef.get()) {
                    if (bp.Children().Size() != g_lastBackPlateChildCount) {
                        g_inApplyStyle = true;
                        try {
                            SyncBackPlateChildRows(bp, true);
                        } catch (...) {
                        }
                        g_inApplyStyle = false;
                    }
                }
            });
    }
}

static void OnFocusChanged(mux::DependencyObject const& newFocusedElement) {
    if (g_unloading) {
        return;
    }

    if (g_clippingAnchorWeakRef.get()) {
        return;
    }

    auto element = newFocusedElement.try_as<mux::UIElement>();
    if (!element) {
        return;
    }

    auto xamlRoot = element.XamlRoot();
    if (!xamlRoot) {
        return;
    }

    auto content = xamlRoot.Content().try_as<mux::FrameworkElement>();
    if (!content ||
        winrt::get_class_name(content) != L"RunUX.SystemComposerControl") {
        return;
    }

    auto rootGrid = FindDirectChildByName(content, L"RootGrid");
    auto clippingAnchor =
        rootGrid ? FindDirectChildByName(rootGrid, L"ClippingAnchor") : nullptr;
    if (!clippingAnchor) {
        return;
    }

    InitElements(rootGrid, clippingAnchor);
    ApplyAll(false);
}

static bool TrackSearchWindow(HWND hWnd) {
    HWND current = g_searchWnd.load();
    if (hWnd == current) {
        return true;
    }

    if (current && IsWindow(current)) {
        return false;
    }

    g_rootGridWeakRef = nullptr;
    g_clippingAnchorWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
    g_composerWeakRef = nullptr;
    g_composerCommandBarWeakRef = nullptr;
    g_entryWeakRef = nullptr;
    g_resultsListWeakRef = nullptr;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
    g_searchWnd = hWnd;

    g_gettingFocusToken = mux::Input::FocusManager::GettingFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::GettingFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"GettingFocus error 0x%08lX", hr);
            }
        });

    g_gotFocusToken = mux::Input::FocusManager::GotFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::FocusManagerGotFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"GotFocus error 0x%08lX", hr);
            }
        });

    return true;
}

static void Uninit() {
    if (g_gettingFocusToken) {
        mux::Input::FocusManager::GettingFocus(g_gettingFocusToken);
        g_gettingFocusToken = {};
    }
    if (g_gotFocusToken) {
        mux::Input::FocusManager::GotFocus(g_gotFocusToken);
        g_gotFocusToken = {};
    }

    UninitElements();
    ApplyAll(/*restore=*/true);

    g_rootGridWeakRef = nullptr;
    g_clippingAnchorWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
    g_composerWeakRef = nullptr;
    g_composerCommandBarWeakRef = nullptr;
    g_entryWeakRef = nullptr;
    g_resultsListWeakRef = nullptr;
    g_origRowDefs.clear();
    g_rowsCurrentlyFlipped = false;
}

using ShowWindow_t = decltype(&ShowWindow);
static ShowWindow_t ShowWindow_Original = nullptr;
static BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading && nCmdShow != SW_HIDE && IsSearchWindow(hWnd) &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        try {
            if (TrackSearchWindow(hWnd)) {
                ApplyAll(false);
                if (g_unloading) {
                    Uninit();
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"ShowWindow_Hook error 0x%08lX", hr);
        }
    }
    return ShowWindow_Original(hWnd, nCmdShow);
}

using DestroyWindow_t = decltype(&DestroyWindow);
static DestroyWindow_t DestroyWindow_Original = nullptr;
static BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    if (hWnd && hWnd == g_searchWnd.load() &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        try {
            Uninit();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"DestroyWindow_Hook error 0x%08lX", hr);
        }
        g_searchWnd = nullptr;
    }
    return DestroyWindow_Original(hWnd);
}

}  // namespace SpotlightUI

// ---------------------------------------------------------------------------
// Late-load restart timer (adapted from New Windows Search Extensions by
// TurtlesMaster1, MIT License)
// ---------------------------------------------------------------------------
static TP_CALLBACK_ENVIRON g_tpEnv{};
static PTP_CLEANUP_GROUP g_tpGroup = nullptr;

static VOID CALLBACK LateLoadCheck(PTP_CALLBACK_INSTANCE, PVOID, PTP_TIMER) {
    if (g_unloading || CatalogFilter::HasSubscribers()) {
        return;
    }
    // Avoid closing Search mid-session if the user currently has it open.
    HWND hSearch = SpotlightUI::FindSearchWindow();
    if (hSearch && IsWindowVisible(hSearch)) {
        Wh_Log(L"Search window is visible; skipping late-load restart");
        return;
    }
    Wh_Log(L"Enabled after composer initialized; restarting shellhost.exe "
           L"so Windows reloads filtered providers on next Win + S");
    TerminateProcess(GetCurrentProcess(), 0);
}

static void ScheduleLateLoadRestart() {
    g_tpGroup = CreateThreadpoolCleanupGroup();
    if (!g_tpGroup) {
        return;
    }
    InitializeThreadpoolEnvironment(&g_tpEnv);
    SetThreadpoolCallbackCleanupGroup(&g_tpEnv, g_tpGroup, nullptr);

    PTP_TIMER timer = CreateThreadpoolTimer(LateLoadCheck, nullptr, &g_tpEnv);
    if (timer) {
        LARGE_INTEGER due;
        due.QuadPart = -10000LL * 1500;  // 1500 ms
        FILETIME ft{due.LowPart, static_cast<DWORD>(due.HighPart)};
        SetThreadpoolTimer(timer, &ft, 0, 0);
    }
}

static void CloseLateLoadPool() {
    if (!g_tpGroup) {
        return;
    }
    CloseThreadpoolCleanupGroupMembers(g_tpGroup, TRUE, nullptr);
    CloseThreadpoolCleanupGroup(g_tpGroup);
    DestroyThreadpoolEnvironment(&g_tpEnv);
    g_tpGroup = nullptr;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------
BOOL Wh_ModInit() {
    Wh_Log(L">");
    g_unloading = false;
    LoadSettings();

    if (!IsComposerProcess()) {
        Wh_Log(L"Not the SystemComposerControl shellhost process; skipping");
        return FALSE;
    }

    if (FAILED(CoIncrementMTAUsage(&g_mtaCookie))) {
        g_mtaCookie = nullptr;
    }

    bool lateLoad = GetModuleHandleW(L"RunUX.AOT.dll") != nullptr;

    CatalogFilter::SetCatalogHooks();

    WindhawkUtils::SetFunctionHook(ShowWindow, SpotlightUI::ShowWindow_Hook,
                                   &SpotlightUI::ShowWindow_Original);
    WindhawkUtils::SetFunctionHook(DestroyWindow,
                                   SpotlightUI::DestroyWindow_Hook,
                                   &SpotlightUI::DestroyWindow_Original);

    if (lateLoad && g_settings.restartIfLate &&
        (g_removeBingResults.load(std::memory_order_relaxed) ||
         g_removeZeroStateRecommendations.load(std::memory_order_relaxed))) {
        ScheduleLateLoadRestart();
    }

    g_started = true;
    Wh_Log(L"Spotlight-Style Windows 11 Search v" WH_MOD_VERSION
           L" initialized (pid %lu, late=%d)",
           GetCurrentProcessId(), lateLoad ? 1 : 0);
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    HWND hSearchWnd = SpotlightUI::FindSearchWindow();
    if (hSearchWnd) {
        RunFromWindowThread(
            hSearchWnd,
            [](PVOID param) {
                try {
                    SpotlightUI::TrackSearchWindow(
                        reinterpret_cast<HWND>(param));
                } catch (...) {
                    HRESULT hr = winrt::to_hresult();
                    Wh_Log(L"AfterInit attach error 0x%08lX", hr);
                }
            },
            hSearchWnd);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    g_unloading = true;
    CloseLateLoadPool();

    CatalogFilter::RaiseCatalogChanged();

    HWND hSearchWnd = SpotlightUI::g_searchWnd.load();
    if (hSearchWnd && IsWindow(hSearchWnd)) {
        RunFromWindowThread(
            hSearchWnd, [](PVOID) { SpotlightUI::Uninit(); }, nullptr);
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (!g_started) {
        return;
    }

    CloseLateLoadPool();
    CatalogFilter::ClearSubscribers();

    if (g_mtaCookie) {
        CoDecrementMTAUsage(g_mtaCookie);
        g_mtaCookie = nullptr;
    }
    g_started = false;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    if (!g_started || g_unloading) {
        return;
    }

    bool prevBing = g_removeBingResults.load(std::memory_order_relaxed);
    bool prevZero =
        g_removeZeroStateRecommendations.load(std::memory_order_relaxed);
    LoadFilterSettings();

    if (prevBing != g_removeBingResults.load(std::memory_order_relaxed) ||
        prevZero != g_removeZeroStateRecommendations.load(
                        std::memory_order_relaxed)) {
        CatalogFilter::RaiseCatalogChanged();
    }

    HWND hSearchWnd = SpotlightUI::g_searchWnd.load();
    if (hSearchWnd && IsWindow(hSearchWnd)) {
        RunFromWindowThread(
            hSearchWnd,
            [](PVOID) {
                LoadUiSettings();
                SpotlightUI::ApplyAll(false);
            },
            nullptr);
    } else {
        LoadUiSettings();
    }
}

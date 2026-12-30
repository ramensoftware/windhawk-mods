// ==WindhawkMod==
// @id              edge-infinity
// @name            Edge Infinity
// @description     Windows 11 Acrylic/Mica or pure OLED black for Microsoft Edge with fixed Infinity borders & hover 360° Galaxy Orbit
// @version         1.0.0
// @author          Juliano Mendonça
// @github          https://github.com/julianom71
// @homepage        https://github.com/julianom71/edge-infinity
// @license         MIT
// @architecture    amd64
// @include         msedge.exe
// @compilerOptions -ldwmapi -lshell32 -lole32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Edge Infinity

Applies Windows 11 **Acrylic**, **Mica Alt**, **Mica**, or pure **OLED Black**
(`#000000`) to Microsoft Edge's titlebar, tab strip, toolbar, bookmarks bar,
frame border, and native web viewport — with a refined 360° orbiting **Galaxy
gradient** around the active tab and address bar.

Zero PDB downloads or symbol caches: all internal targets in `msedge.dll` are
resolved dynamically in memory across Edge updates.

## Requirements

- Windows 11 22H2 (build 22621) or later with **Transparency effects** enabled.
- Microsoft Edge 64-bit (Default theme recommended).

## Companion Extension (Optional — For Extra Web Effects)

- **Windhawk only:** If you only want **Acrylic**, **Mica**, or **OLED Black**
  on Microsoft Edge's interface (titlebar, tabs, address bar, toolbar, bookmarks
  bar, frame border, and vertical tabs), this Windhawk mod works **100%
  standalone** — no extension is required.
- **Windhawk + Companion Extension:** If you also want the extra web effects —
  **Full OLED (`#000000`) / Acrylic** inside websites (**YouTube**, **YouTube
  Music**, **Google**, **Gmail**, **Spotify**, **WhatsApp Web**, **Mercado
  Livre**, **Shopee**, **AliExpress**, **Epic Games**, **Steam**, **EA**,
  **Ubisoft**, **GitHub**, **Reddit**, and dark sites in general),
  **hover-triggered 360° Galaxy Orbit borders**, and the **gradient video
  progress bar** — install the **Edge Infinity** companion extension from the
  [Microsoft Edge Add-ons store](https://microsoftedge.microsoft.com/addons/detail/edge-infinity/hliiafhenfoioaanoaapkijjalakeonn)
  or the included `edge-web-backdrop-extension`:

1. **Download the companion extension:** [Microsoft Edge Add-ons store](https://microsoftedge.microsoft.com/addons/detail/edge-infinity/hliiafhenfoioaanoaapkijjalakeonn) (recommended, one click) or the direct ZIP [`edge-infinity-extension.zip`](https://github.com/julianom71/edge-infinity/releases/latest/download/edge-infinity-extension.zip). If you use the ZIP, extract it and follow the next steps; from the store, skip to step 5.
2. Open `edge://extensions/` in Microsoft Edge.
3. Enable **Developer mode** (left sidebar).
4. Click **Load unpacked** and select the extracted folder.
5. Click the **Edge Infinity** toolbar icon. The popup has three tabs:
   **Themes** (Default, Full OLED `#000000`, Acrylic), **Movement**
   (hover animation on/off and animation speed from 0.25x to 3x), and
   **Colors** (gradient profiles: Infinity, Ocean, Sunset, Emerald,
   Golden Hour, and Arctic).
   - *Tip:* When using **Acrylic** on websites, also set **Web page background =
     Acrylic** in this Windhawk mod's settings.

## Why a separate mod?

Edge Infinity is a separate mod because it targets `msedge.exe`, which neither
Chrome Acrylic Titlebar nor Brave Acrylic supports. Edge's UI internals differ
enough that the internal targets are resolved with in-memory pattern scans
instead of symbol downloads, and every resolved target is validated before
use: if a future Edge update changes the layout and a target cannot be
confirmed, the affected hook is simply not installed instead of risking a
crash. On top of the backdrop, the mod adds features the others don't have: a
pure OLED black mode, animated gradient borders on the active tab and address
bar (six color profiles matching the companion extension), and an optional
web page background that works together with the companion extension. The
Credits section below acknowledges both mods as inspiration.

## Screenshots

<!-- TODO (before /ready-for-reviewer): add real screenshots/GIF hosted in the
     GitHub repo and replace these placeholders with their URLs.
     Capture, in order: 1) Acrylic backdrop with the desktop wallpaper showing
     through; 2) OLED (Full Black); 3) Mica Alt; 4) a short GIF of the
     gradient border orbiting the active tab and address bar on hover. -->

- Acrylic: _screenshot to be added_
- OLED (Full Black): _screenshot to be added_
- Mica Alt: _screenshot to be added_
- Gradient orbit animation: _GIF to be added_

## Settings

- **Theme / Backdrop**: `Acrylic`, `Mica Alt`, `Mica`, or `OLED (Full Black)`.
- **OLED black active tab & address bar**: on paints the active tab & URL pill
  in pure `#000000`; off paints them in acrylic glass.
- **Gradient color**: `Infinity`, `Ocean`, `Sunset`, `Emerald`, `Golden Hour`,
  `Arctic`, or `Off` (same profiles as the companion extension).
- **Gradient animation**: `Hover only (recommended)`, `Always - Normal (3.5s)`,
  `Always - Smooth (6s)`, `Always - Fast (1.8s)`, or `Static (Off)`.
- **Web page background**: `Default`, `OLED (Full Black)`, or `Acrylic`
  (pair with the companion extension for full web page support).

## Credits

Transparency architecture, PWA detection, and native caption hiding adapted from
[Chrome Acrylic Titlebar](https://github.com/shiinamachi/wh-chrome-acrylic-titlebar)
(MIT, shiinamachi) and [Brave Acrylic](https://windhawk.net/mods/brave-acrylic)
(MIT, bardelyne).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- backdrop: acrylic
  $name: Tema / Theme
  $description: Acrylic, Mica Alt, Mica ou OLED (Full Black) na moldura, abas e barra de ferramentas.
  $options:
  - acrylic: Acrylic
  - tabbed: Mica Alt
  - mica: Mica
  - oled: OLED (Full Black)
- oledActiveTabAndAddressBar: false
  $name: Aba ativa e barra de endereços OLED
  $description: Ligado pinta aba ativa e barra de endereços em preto OLED. Desligado pinta em vidro acrílico.
- infinityGradient: arctic
  $name: Cor do gradiente / Gradient color
  $description: Mesmos perfis da extensão Edge Infinity.
  $options:
  - infinity: Infinity · Infinito
  - ocean: Ocean · Oceano
  - sunset: Sunset · Fim de Tarde
  - emerald: Emerald · Esmeralda
  - golden: Golden Hour · Hora Dourada
  - arctic: Arctic · Ártico
  - off: Off
- gradientAnimSpeed: normal
  $name: Animação do gradiente
  $options:
  - hover: Só no hover (recomendado)
  - normal: Sempre — Normal (3.5s)
  - smooth: Sempre — Suave (6s)
  - fast: Sempre — Rápida (1.8s)
  - off: Parada
- webPageBackdrop: acrylic
  $name: Fundo da página web
  $description: Acrylic deixa o papel de parede aparecer com a extensão em Acrílico. OLED pinta preto. Default não mexe.
  $options:
  - default: Default
  - oled: OLED (Full Black)
  - acrylic: Acrylic
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <dwmapi.h>
#include <propsys.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

constexpr DWORD kBorderColorAttr = 34, kCaptionColorAttr = 35, kBackdropAttr = 38, kLegacyMicaAttr = 1029;
constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF, kOledDwmBlack = 0x00000000;
constexpr UINT kBackdropAuto = 0, kBackdropNone = 1, kBackdropMica = 2, kBackdropAcrylic = 3, kBackdropTabbed = 4, kBackdropOled = 100;
constexpr UINT kWebDefault = 0, kWebOled = 1, kWebAcrylic = 2;
constexpr UINT kGradOff = 0, kGradInfinity = 1, kGradOcean = 2, kGradSunset = 3, kGradEmerald = 4, kGradGolden = 5, kGradArctic = 6;
constexpr unsigned int kBlendClear = 0, kBlendSrc = 1, kOledArgb = 0xFF000000U, kAcrylicArgb = 0x4012121CU;
constexpr uint64_t kOledColorVariant = 0x00000001FF000000ULL, kAcrylicColorVariant = 0x000000014012121CULL;
constexpr UINT_PTR kAnimTimerId = 0x45444745;

constexpr wchar_t kPropManaged[] = L"WH.EdgeAcrylic.Managed";
constexpr wchar_t kPropOrigBg[] = L"WH.EdgeAcrylic.OrigBg";
constexpr wchar_t kPropCaption[] = L"WH.EdgeAcrylic.Caption";
constexpr wchar_t kPropStyleCache[] = L"WH.EdgeAcrylic.StyleCache";

struct NativeRectI { int x, y, w, h; };
struct SkRectF { float l, t, r, b; };
struct SkColor4f { float r, g, b, a; };
struct NativeStrView { const char* data; size_t size; };
struct Section { const BYTE* start = nullptr; size_t size = 0; };
struct FuncSpan { const BYTE* start = nullptr; size_t size = 0; };

using Transparent_t = bool (*)(const void*);
using Paint_t = void (*)(void*, void*);
using DrawColor_t = void (*)(void*, unsigned int, unsigned int);
using GetMeta_t = const void* (*)(const void*);
using GetTabBg_t = uint32_t (*)(const void*, int, bool);
using PaintTab_t = void (*)(const void*, void*);
using TabDtor_t = void* (*)(void*, unsigned int);
using SchedPaint_t = void (*)(void*, const NativeRectI*);
using SetColor_t = void (*)(void*, uint32_t);
using VoidThis_t = void (*)(void*);

std::atomic<bool> g_active{false}, g_edgeTried{false}, g_toolbarReady{false};
std::atomic<bool> g_oledActive{true}, g_transInactive{true}, g_transToolbar{true};
std::atomic<bool> g_frameBorder{true}, g_extendFrame{true}, g_webApps{false};
std::atomic<bool> g_hideCaptions{true}, g_logViews{false};
std::atomic<bool> g_capActive{false}, g_capStop{false}, g_capUsed{false};
std::atomic<bool> g_animHoverOnly{true}, g_hoverTab{false}, g_hoverUrl{false};
std::atomic<UINT> g_backdrop{kBackdropAcrylic}, g_webBg{kWebDefault}, g_grad{kGradInfinity}, g_animMs{2200};
std::atomic<int> g_inTimer{0};

bool g_isBrowser = false, g_capHooksOk = false;
decltype(&LoadLibraryExW) g_origLoadLib = nullptr;
decltype(&DwmSetWindowAttribute) g_origDwmSet = nullptr;
decltype(&DwmExtendFrameIntoClientArea) g_origDwmExt = nullptr;
decltype(&ShowWindow) g_origShowWin = nullptr;
decltype(&SetWindowPos) g_origSetWinPos = nullptr;
decltype(&GetWindowLongPtrW) g_origGetWLP = nullptr;
decltype(&SetWindowLongPtrW) g_origSetWLP = nullptr;
decltype(&GetWindowLongW) g_origGetWL = nullptr;
decltype(&SetWindowLongW) g_origSetWL = nullptr;

Transparent_t g_origTrans = nullptr;
Paint_t g_origFramePaint = nullptr, g_origBgPaint = nullptr;
GetTabBg_t g_origTabBg = nullptr;
PaintTab_t g_origPaintTab = nullptr;
TabDtor_t g_origTabDtor = nullptr;
SchedPaint_t g_schedPaint = nullptr;
SetColor_t g_origWebBg = nullptr, g_origRwhvSetBg = nullptr;
VoidThis_t g_origRwhvUpd = nullptr;
DrawColor_t g_drawColor = nullptr;

uintptr_t g_textBeg = 0, g_textEnd = 0, g_rdataBeg = 0, g_rdataEnd = 0;
ptrdiff_t g_metaOff = 0, g_bgOff = 0, g_parentOff = 0, g_rwhvBgOff = 0;

thread_local HWND t_styleWrite = nullptr, t_capApply = nullptr;
SRWLOCK g_lock = SRWLOCK_INIT, g_logLock = SRWLOCK_INIT;
CONDITION_VARIABLE g_cv = CONDITION_VARIABLE_INIT;
HANDLE g_worker = nullptr;
HMODULE g_edgeMod = nullptr;
bool g_stopping = false, g_lookupDone = false, g_lookupOk = false;

std::unordered_set<std::string> g_logged;
std::unordered_set<const void*> g_activeTabs;
std::unordered_set<HWND> g_timerHwnds;
std::unordered_map<HWND, UINT> g_timerInterval;  // current interval per window (item 4)

struct Targets {
    void *framePaint = nullptr, *trans = nullptr, *bgPaint = nullptr, *schedPaint = nullptr;
    void *drawColor = nullptr, *tabBg = nullptr, *paintTab = nullptr, *tabDtor = nullptr;
    void *webBg = nullptr, *rwhvSetBg = nullptr, *rwhvUpd = nullptr;
    ptrdiff_t metaOff = 0, bgOff = 0, parentOff = 0, rwhvBgOff = 0;
    uintptr_t textBeg = 0, textEnd = 0, rdataBeg = 0, rdataEnd = 0;
} g_targets{};

bool IsOled() { return g_backdrop.load(std::memory_order_relaxed) == kBackdropOled; }

// Item 1 (fixed offsets): never dereference a layout-derived pointer without
// first confirming the memory is committed and readable. If a future Edge
// update changes an internal layout, these checks fail closed (the feature
// is skipped) instead of crashing the browser.
bool IsCommittedReadable(const void* ptr, size_t bytes) {
    if (!ptr || reinterpret_cast<uintptr_t>(ptr) <= 0x10000) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(ptr, &mbi, sizeof(mbi)) != sizeof(mbi)) return false;
    if (mbi.State != MEM_COMMIT) return false;
    if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
    const uintptr_t start = reinterpret_cast<uintptr_t>(ptr);
    const uintptr_t regionEnd = reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
    return start + bytes >= start && start + bytes <= regionEnd;
}

template <typename T>
bool SafeRead(const void* base, ptrdiff_t off, T* out) {
    if (!base || !out) return false;
    const auto* addr = reinterpret_cast<const BYTE*>(base) + off;
    if (!IsCommittedReadable(addr, sizeof(T))) return false;
    std::memcpy(out, addr, sizeof(T));
    return true;
}
UINT EffectiveDwm() { UINT m = g_backdrop.load(std::memory_order_relaxed); return m == kBackdropOled ? kBackdropNone : m; }

void LoadSettings() {
    auto strSet = [](PCWSTR name) {
        PCWSTR v = Wh_GetStringSetting(name);
        std::wstring s = v ? v : L"";
        if (v) Wh_FreeStringSetting(v);
        return s;
    };
    const auto bg = strSet(L"backdrop");
    g_backdrop.store(bg == L"tabbed" ? kBackdropTabbed : bg == L"mica" ? kBackdropMica : bg == L"oled" ? kBackdropOled : kBackdropAcrylic, std::memory_order_relaxed);
    const auto wb = strSet(L"webPageBackdrop");
    g_webBg.store(wb == L"oled" ? kWebOled : wb == L"acrylic" ? kWebAcrylic : kWebDefault, std::memory_order_relaxed);
    const auto gr = strSet(L"infinityGradient");
    g_grad.store(gr == L"off" ? kGradOff : gr == L"ocean" || gr == L"aurora" ? kGradOcean : gr == L"sunset" ? kGradSunset : gr == L"emerald" ? kGradEmerald : gr == L"golden" ? kGradGolden : gr == L"arctic" || gr == L"ice" ? kGradArctic : kGradInfinity, std::memory_order_relaxed);
    const auto sp = strSet(L"gradientAnimSpeed");
    const bool hoverOnly = sp == L"hover";
    g_animHoverOnly.store(hoverOnly, std::memory_order_relaxed);
    g_animMs.store(sp == L"off" ? 0u : sp == L"smooth" ? 6000u : sp == L"fast" ? 1800u : 3500u, std::memory_order_relaxed);
    if (!hoverOnly) { g_hoverTab.store(false, std::memory_order_relaxed); g_hoverUrl.store(false, std::memory_order_relaxed); }

    g_oledActive.store(Wh_GetIntSetting(L"oledActiveTabAndAddressBar") != 0, std::memory_order_relaxed);
    g_transInactive.store(true, std::memory_order_relaxed);
    g_transToolbar.store(true, std::memory_order_relaxed);
    g_frameBorder.store(true, std::memory_order_relaxed);
    g_extendFrame.store(true, std::memory_order_relaxed);
    g_webApps.store(false, std::memory_order_relaxed);
    g_hideCaptions.store(true, std::memory_order_relaxed);
    g_logViews.store(false, std::memory_order_relaxed);
}

// ---------------------------------------------------------------------------
// Compact zero-PDB PE & pattern helpers

bool FindSection(HMODULE mod, const char* name, Section* out) {
    const auto* base = reinterpret_cast<const BYTE*>(mod);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE || nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC) return false;
    const auto* sec = IMAGE_FIRST_SECTION(nt);
    for (WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
        if (std::strncmp(reinterpret_cast<const char*>(sec[i].Name), name, 8) == 0) {
            out->start = base + sec[i].VirtualAddress;
            out->size = sec[i].Misc.VirtualSize;
            return true;
        }
    }
    return false;
}

const BYTE* FindBytes(const BYTE* hay, size_t hayLen, const char* ndl, size_t ndlLen) {
    if (!hay || !ndl || !ndlLen || ndlLen > hayLen) return nullptr;
    const BYTE* cur = hay;
    const BYTE* end = hay + hayLen - ndlLen + 1;
    while (cur < end) {
        const auto* hit = static_cast<const BYTE*>(std::memchr(cur, static_cast<BYTE>(ndl[0]), static_cast<size_t>(end - cur)));
        if (!hit) return nullptr;
        if (std::memcmp(hit, ndl, ndlLen) == 0) return hit;
        cur = hit + 1;
    }
    return nullptr;
}

bool GetFuncSpan(HMODULE mod, const BYTE* ptr, FuncSpan* out) {
    DWORD64 base = 0;
    PRUNTIME_FUNCTION rf = RtlLookupFunctionEntry(reinterpret_cast<DWORD64>(ptr), &base, nullptr);
    if (!rf || base != reinterpret_cast<DWORD64>(mod)) return false;
    out->start = reinterpret_cast<const BYTE*>(base) + rf->BeginAddress;
    out->size = rf->EndAddress > rf->BeginAddress ? static_cast<size_t>(rf->EndAddress - rf->BeginAddress) : 0;
    return true;
}

std::vector<FuncSpan> FindLeaFuncs(HMODULE mod, const Section& text, uintptr_t targetAddr, size_t maxHits = 4) {
    std::vector<FuncSpan> res;
    const BYTE* cur = text.start + 1;
    const BYTE* end = text.start + (text.size > 6 ? text.size - 6 : 0);
    while (cur < end && res.size() < maxHits) {
        const auto* hit = static_cast<const BYTE*>(std::memchr(cur, 0x8D, static_cast<size_t>(end - cur)));
        if (!hit) break;
        cur = hit + 1;
        if ((hit[-1] != 0x48 && hit[-1] != 0x4C) || (hit[1] & 0xC7) != 0x05) continue;
        int32_t disp = 0;
        std::memcpy(&disp, hit + 2, 4);
        if (reinterpret_cast<uintptr_t>(hit + 6) + static_cast<intptr_t>(disp) != targetAddr) continue;
        FuncSpan sp{};
        if (GetFuncSpan(mod, hit - 1, &sp) && std::none_of(res.begin(), res.end(), [&](const FuncSpan& s) { return s.start == sp.start; })) {
            res.push_back(sp);
        }
    }
    return res;
}

FuncSpan FindRelBranchCaller(HMODULE mod, const Section& text, BYTE op, uintptr_t targetAddr, size_t minLen, size_t maxLen) {
    const BYTE* cur = text.start;
    const BYTE* end = text.start + (text.size > 6 ? text.size - 6 : 0);
    while (cur < end) {
        const auto* hit = static_cast<const BYTE*>(std::memchr(cur, op, static_cast<size_t>(end - cur)));
        if (!hit) break;
        cur = hit + 1;
        size_t hdr = 1;
        if (op == 0x0F) {
            if (hit[1] != 0x84 && hit[1] != 0x85) continue;
            hdr = 2;
        }
        int32_t rel = 0;
        std::memcpy(&rel, hit + hdr, 4);
        if (reinterpret_cast<uintptr_t>(hit + hdr + 4) + static_cast<intptr_t>(rel) != targetAddr) continue;
        FuncSpan sp{};
        if (GetFuncSpan(mod, hit, &sp) && sp.size >= minLen && sp.size <= maxLen) return sp;
    }
    return {};
}

ptrdiff_t ExtractDisp32(const void* fn, BYTE b2a, BYTE b2b, int32_t lo, int32_t hi, size_t scan) {
    if (!fn) return 0;
    const auto* p = static_cast<const BYTE*>(fn);
    for (size_t i = 0; i + 7 <= scan; ++i) {
        if (p[i] == 0x48 && p[i + 1] == 0x8B && (p[i + 2] == b2a || p[i + 2] == b2b)) {
            int32_t d = 0;
            std::memcpy(&d, p + i + 3, 4);
            if (d >= lo && d <= hi && (d & 7) == 0) return d;
        }
    }
    return 0;
}

bool ResolveEdgeFunctions(HMODULE mod, Targets* out) {
    const ULONGLONG t0 = GetTickCount64();
    Section text{}, rdata{};
    if (!FindSection(mod, ".text", &text) || !FindSection(mod, ".rdata", &rdata)) return false;

    out->textBeg = reinterpret_cast<uintptr_t>(text.start);
    out->textEnd = out->textBeg + text.size;
    out->rdataBeg = reinterpret_cast<uintptr_t>(rdata.start);
    out->rdataEnd = out->rdataBeg + rdata.size;
    const auto* slots = reinterpret_cast<const uintptr_t*>((out->rdataBeg + 7) & ~uintptr_t(7));
    const size_t slotCount = (out->rdataEnd - reinterpret_cast<uintptr_t>(slots)) / sizeof(uintptr_t);
    auto inText = [&](uintptr_t a, size_t pad = 1) { return a >= out->textBeg && a + pad <= out->textEnd; };

    auto findStrAddr = [&](const char* s, size_t len) -> uintptr_t {
        const BYTE* h = FindBytes(rdata.start, rdata.size, s, len);
        return h ? reinterpret_cast<uintptr_t>(h + 1) : 0;
    };

    const uintptr_t sOnPaint = findStrAddr("\0BrowserFrameViewWin::OnPaint\0", 30);
    const uintptr_t sSetCur = findStrAddr("\0DesktopWindowTreeHostWin::SetCursorNative\0", 43);
    if (!sOnPaint || !sSetCur) return false;

    const auto onPaintFns = FindLeaFuncs(mod, text, sOnPaint, 2);
    const auto setCurFns = FindLeaFuncs(mod, text, sSetCur, 2);
    if (onPaintFns.size() != 1 || setCurFns.size() != 1) return false;

    out->framePaint = const_cast<BYTE*>(onPaintFns[0].start);
    const uintptr_t onPaintAddr = reinterpret_cast<uintptr_t>(out->framePaint);
    const uintptr_t setCurAddr = reinterpret_cast<uintptr_t>(setCurFns[0].start);

    void* onPaintBorder = nullptr;
    std::vector<const uintptr_t*> curSlots;
    for (size_t i = 0; i < slotCount; ++i) {
        if (slots[i] == setCurAddr) curSlots.push_back(&slots[i]);
        if (!out->bgPaint && slots[i] == onPaintAddr && i + 3 < slotCount && inText(slots[i + 1]) && inText(slots[i + 2])) {
            out->bgPaint = reinterpret_cast<void*>(slots[i + 1]);
            onPaintBorder = reinterpret_cast<void*>(slots[i + 2]);
            if (inText(slots[i + 3])) out->schedPaint = reinterpret_cast<void*>(slots[i + 3]);
        }
    }

    // ShouldWindowContentsBeTransparent override in BrowserDesktopWindowTreeHostWin vtable.
    std::vector<void*> transHits;
    for (int d = -90; d <= -20; ++d) {
        size_t valid = 0;
        for (const uintptr_t* vt : curSlots) {
            uintptr_t a = reinterpret_cast<uintptr_t>(vt + d);
            if (a >= out->rdataBeg && a + 8 <= out->rdataEnd && inText(vt[d], 20)) ++valid;
        }
        if (valid < 3) continue;
        for (const uintptr_t* vt : curSlots) {
            uintptr_t a = reinterpret_cast<uintptr_t>(vt + d);
            if (a < out->rdataBeg || a + 8 > out->rdataEnd || !inText(vt[d], 20)) continue;
            const auto* p = reinterpret_cast<const BYTE*>(vt[d]);
            if (p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xB9 && !p[5] && !p[6] && !p[7] &&
                p[8] == 0x0F && p[9] == 0x84 && p[14] == 0x31 && p[15] == 0xC0 && p[16] == 0xC3) {
                void* fn = reinterpret_cast<void*>(vt[d]);
                if (std::find(transHits.begin(), transHits.end(), fn) == transHits.end()) transHits.push_back(fn);
            }
        }
    }
    if (transHits.size() != 1) return false;
    out->trans = transHits[0];

    // gfx::Canvas::DrawColor(SkColor, SkBlendMode)
    {
        std::vector<void*> dcHits;
        const BYTE* cur = text.start;
        const BYTE* end = text.start + (text.size > 48 ? text.size - 48 : 0);
        while (cur < end) {
            const BYTE* p = FindBytes(cur, static_cast<size_t>(end - cur), "\x48\x8B\xB9\xC0\x00\x00\x00", 7);
            if (!p) break;
            cur = p + 1;
            if (FindBytes(p, 40, "\x48\x8B\x07\x48\x8B\x80\xB8\x00\x00\x00", 10) && FindBytes(p, 40, "\x41\x89\xF0", 3)) {
                FuncSpan sp{};
                if (GetFuncSpan(mod, p, &sp) && std::find(dcHits.begin(), dcHits.end(), const_cast<BYTE*>(sp.start)) == dcHits.end())
                    dcHits.push_back(const_cast<BYTE*>(sp.start));
            }
        }
        if (dcHits.size() == 1) out->drawColor = dcHits[0];
    }

    // MetaDataProvider offset from EdgeBrowserFrameViewWin (+0xD8)
    if (const uintptr_t sFrame = findStrAddr("\0EdgeBrowserFrameViewWin\0", 25)) {
        const auto initFns = FindLeaFuncs(mod, text, sFrame, 1);
        if (!initFns.empty()) {
            const FuncSpan metaFn = FindRelBranchCaller(mod, text, 0xE8, reinterpret_cast<uintptr_t>(initFns[0].start), 1, 2000);
            if (metaFn.start) {
                const uintptr_t ma = reinterpret_cast<uintptr_t>(metaFn.start);
                for (uintptr_t cand : {ma, ma - 6, ma - 5, ma - 16}) {
                    for (size_t i = 4; i < slotCount && !out->metaOff; ++i) {
                        if (slots[i] != cand || !inText(slots[i - 4], 10)) continue;
                        const auto* p = reinterpret_cast<const BYTE*>(slots[i - 4]);
                        if (p[0] == 0x48 && p[1] == 0x81 && p[2] == 0xC1) {
                            int32_t adj = 0; std::memcpy(&adj, p + 3, 4);
                            if (adj < 0 && -adj <= 0x400) out->metaOff = -adj;
                        } else if (p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xC1 && static_cast<int8_t>(p[3]) < 0) {
                            out->metaOff = -static_cast<int8_t>(p[3]);
                        }
                    }
                }
            }
        }
    }

    out->bgOff = ExtractDisp32(out->bgPaint, 0x89, 0x89, 0x100, 0x600, 48);
    out->parentOff = ExtractDisp32(out->schedPaint, 0x8F, 0x89, 0x100, 0x300, 64);

    // Item 1: every derived offset must be pointer-aligned and inside the
    // plausible range for its struct; anything else means the layout changed
    // and that feature stays disabled rather than dereferencing blindly.
    auto plausibleOff = [](ptrdiff_t off, ptrdiff_t lo, ptrdiff_t hi) {
        return off >= lo && off <= hi && (off & 7) == 0;
    };
    if (!plausibleOff(out->metaOff, 8, 0x400)) out->metaOff = 0;
    if (!plausibleOff(out->bgOff, 0x100, 0x600)) out->bgOff = 0;
    if (!plausibleOff(out->parentOff, 0x100, 0x300)) out->parentOff = 0;

    // TabStyleViews {dtor=slot0, GetTabBackgroundColor=slot3, PaintTab=slot7}
    if (out->bgPaint && onPaintBorder) {
        uintptr_t tabVt = 0; uint32_t tsOff = 0;
        for (size_t i = 1; i + 1 < slotCount; ++i) {
            if (slots[i] != reinterpret_cast<uintptr_t>(out->bgPaint) ||
                slots[i + 1] != reinterpret_cast<uintptr_t>(onPaintBorder) || !inText(slots[i - 1], 16)) continue;
            const auto* c = reinterpret_cast<const BYTE*>(slots[i - 1]);
            if (c[0] == 0x48 && c[1] == 0x8B && c[2] == 0x89 && c[7] == 0x48 && c[8] == 0x8B &&
                c[9] == 0x01 && c[10] == 0x48 && c[11] == 0x8B && c[12] == 0x40 && c[13] == 0x38) {
                std::memcpy(&tsOff, c + 3, 4);
                size_t s = i - 1;
                while (s > 0 && inText(slots[s - 1])) --s;
                tabVt = reinterpret_cast<uintptr_t>(&slots[s]);
                break;
            }
        }
        if (tabVt && tsOff) {
            struct TsHit { void *dtor, *bg, *paint; };
            std::vector<TsHit> hits;
            for (const FuncSpan& ctor : FindLeaFuncs(mod, text, tabVt, 4)) {
                if (ctor.size < 200) continue;
                for (uint32_t offVal : {tsOff + 0x18u, tsOff}) {
                    char ndl[4]; std::memcpy(ndl, &offVal, 4);
                    const BYTE* p = ctor.start;
                    const BYTE* end = ctor.start + ctor.size;
                    while (const BYTE* h = FindBytes(p, static_cast<size_t>(end - p), ndl, 4)) {
                        p = h + 1;
                        for (const BYTE* j = h > ctor.start + 40 ? h - 40 : ctor.start; j < h; ++j) {
                            if (*j != 0xE8 || j + 5 > end) continue;
                            int32_t r1 = 0; std::memcpy(&r1, j + 1, 4);
                            uintptr_t c1 = reinterpret_cast<uintptr_t>(j + 5) + r1;
                            FuncSpan sp1{};
                            if (!inText(c1) || !GetFuncSpan(mod, reinterpret_cast<const BYTE*>(c1), &sp1) || reinterpret_cast<uintptr_t>(sp1.start) != c1) continue;
                            for (size_t k = 0; k + 5 <= sp1.size; ++k) {
                                if (sp1.start[k] != 0xE8) continue;
                                int32_t r2 = 0; std::memcpy(&r2, sp1.start + k + 1, 4);
                                uintptr_t c2 = reinterpret_cast<uintptr_t>(sp1.start + k + 5) + r2;
                                FuncSpan sp2{};
                                if (!inText(c2) || !GetFuncSpan(mod, reinterpret_cast<const BYTE*>(c2), &sp2) || reinterpret_cast<uintptr_t>(sp2.start) != c2) continue;
                                for (size_t m = 1; m + 6 <= sp2.size; ++m) {
                                    if (sp2.start[m] != 0x8D || (sp2.start[m - 1] != 0x48 && sp2.start[m - 1] != 0x4C) || (sp2.start[m + 1] & 0xC7) != 0x05) continue;
                                    int32_t d2 = 0; std::memcpy(&d2, sp2.start + m + 2, 4);
                                    uintptr_t vtA = reinterpret_cast<uintptr_t>(sp2.start + m + 6) + d2;
                                    if (vtA < out->rdataBeg || vtA + 80 > out->rdataEnd || (vtA & 7)) continue;
                                    const auto* vt = reinterpret_cast<const uintptr_t*>(vtA);
                                    bool ok = true;
                                    for (int q = 0; q < 10 && ok; ++q) ok = inText(vt[q]);
                                    FuncSpan f3{}, f4{}, f7{};
                                    if (ok && GetFuncSpan(mod, reinterpret_cast<const BYTE*>(vt[3]), &f3) &&
                                        GetFuncSpan(mod, reinterpret_cast<const BYTE*>(vt[4]), &f4) &&
                                        GetFuncSpan(mod, reinterpret_cast<const BYTE*>(vt[7]), &f7) &&
                                        f3.size >= 100 && f4.size >= 500 && f7.size >= 100 &&
                                        std::none_of(hits.begin(), hits.end(), [&](const TsHit& x) { return x.bg == reinterpret_cast<void*>(vt[3]); })) {
                                        hits.push_back({reinterpret_cast<void*>(vt[0]), reinterpret_cast<void*>(vt[3]), reinterpret_cast<void*>(vt[7])});
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (hits.size() == 1) { out->tabDtor = hits[0].dtor; out->tabBg = hits[0].bg; out->paintTab = hits[0].paint; }
        }
    }

    // ContentsWebView::SetBackgroundColorForWebContents
    if (const uintptr_t sUpd = findStrAddr("\0UpdateBackgroundColor\0", 23)) {
        const auto cold = FindLeaFuncs(mod, text, sUpd, 1);
        if (!cold.empty()) {
            FuncSpan hot = FindRelBranchCaller(mod, text, 0x0F, reinterpret_cast<uintptr_t>(cold[0].start), 100, 512);
            if (!hot.start) hot = cold[0];
            for (size_t i = 0; i + 5 <= hot.size; ++i) {
                if (hot.start[i] != 0xE8) continue;
                int32_t rel = 0; std::memcpy(&rel, hot.start + i + 1, 4);
                uintptr_t t = reinterpret_cast<uintptr_t>(hot.start + i + 5) + rel;
                FuncSpan sp{};
                if (inText(t) && GetFuncSpan(mod, reinterpret_cast<const BYTE*>(t), &sp) &&
                    reinterpret_cast<uintptr_t>(sp.start) == t && sp.size >= 80 && sp.size <= 400) {
                    out->webBg = reinterpret_cast<void*>(t);
                }
            }
        }
    }

    // RenderWidgetHostViewBase::SetBackgroundColor & RenderWidgetHostViewAura::UpdateBackgroundColor
    if (const uintptr_t sIns = findStrAddr("\0RenderWidgetHostViewAura::SetInsets\0", 37)) {
        const auto cold = FindLeaFuncs(mod, text, sIns, 1);
        if (!cold.empty()) {
            FuncSpan hot = FindRelBranchCaller(mod, text, 0xE9, reinterpret_cast<uintptr_t>(cold[0].start), 16, 256);
            const uintptr_t insAddr = reinterpret_cast<uintptr_t>(hot.start ? hot.start : cold[0].start);
            size_t insIdx = 0;
            for (size_t i = 0; i < slotCount; ++i) if (slots[i] == insAddr) { insIdx = i; break; }
            size_t bgIdx = 0;
            for (size_t b = 5; b <= 40 && b <= insIdx; ++b) {
                if (inText(slots[insIdx - b], 96) &&
                    FindBytes(reinterpret_cast<const BYTE*>(slots[insIdx - b]), 32, "\x89\xD0\xC1\xE8\x18\xFF\xC8\x3D\xFD\x00\x00\x00", 12)) {
                    bgIdx = insIdx - b;
                    out->rwhvSetBg = reinterpret_cast<void*>(slots[bgIdx]);
                    break;
                }
            }
            if (bgIdx >= 29) {
                const ptrdiff_t voff = ExtractDisp32(out->rwhvSetBg, 0x80, 0x80, 0x200, 0x800, 112);
                const size_t uIdx = bgIdx - 29 + static_cast<size_t>(voff / 8);
                if (voff > 0 && uIdx < slotCount && inText(slots[uIdx], 64)) {
                    out->rwhvUpd = reinterpret_cast<void*>(slots[uIdx]);
                    const auto* ub = reinterpret_cast<const BYTE*>(slots[uIdx]);
                    for (size_t i = 0; i + 8 <= 64; ++i) {
                        if (ub[i] == 0x48 && ub[i + 1] == 0x8B && ub[i + 2] == 0x94 && ub[i + 3] == 0xC1) {
                            int32_t d = 0; std::memcpy(&d, ub + i + 4, 4);
                            if (d >= 0x80 && d <= 0x400 && (d & 7) == 0) { out->rwhvBgOff = d; break; }
                        }
                    }
                }
            }
        }
    }

    if (!plausibleOff(out->rwhvBgOff, 0x80, 0x400)) out->rwhvBgOff = 0;

    Wh_Log(L"[EdgeInfinity] v1.0.0 resolved in %llu ms (tab=%d paintTab=%d web=%d rwhv=%d)",
           static_cast<unsigned long long>(GetTickCount64() - t0),
           out->tabBg != nullptr, out->paintTab != nullptr, out->webBg != nullptr, out->rwhvUpd != nullptr);
    return true;
}

std::string_view ViewClass(const void* view) {
    if (!view || g_metaOff <= 0) return {};
    const auto* mp = reinterpret_cast<const BYTE*>(view) + g_metaOff;
    uintptr_t vt = 0;
    if (!SafeRead(mp, 0, &vt)) return {};
    if (vt < g_rdataBeg || vt + 40 > g_rdataEnd) return {};
    const uintptr_t fn = reinterpret_cast<const uintptr_t*>(vt)[4];
    if (fn < g_textBeg || fn >= g_textEnd) return {};
    if (!IsCommittedReadable(mp, 16)) return {};
    const void* meta = reinterpret_cast<GetMeta_t>(fn)(mp);
    if (!meta || !IsCommittedReadable(reinterpret_cast<const BYTE*>(meta) + 8, sizeof(NativeStrView))) return {};
    const auto* nv = reinterpret_cast<const NativeStrView*>(reinterpret_cast<const BYTE*>(meta) + 8);
    const uintptr_t da = reinterpret_cast<uintptr_t>(nv->data);
    return (nv->data && nv->size && nv->size <= 96 && da >= g_rdataBeg && da + nv->size <= g_rdataEnd)
               ? std::string_view(nv->data, nv->size)
               : std::string_view{};
}

// ---------------------------------------------------------------------------
// 360-degree orbiting Galaxy gradient via cc::PaintCanvas

SkColor4f SampleGalaxy(float p, UINT preset, float alpha, bool orbit) {
    struct C { float r, g, b; };
    // Fixed at rest: bright full-perimeter Infinity gradient (zero dark gaps).
    static constexpr C kFixed[6][4] = {
        {{0.00f, 0.90f, 1.00f}, {0.30f, 0.49f, 1.00f}, {0.72f, 0.27f, 1.00f}, {1.00f, 0.18f, 0.58f}},  // Infinity
        {{0.00f, 1.00f, 0.84f}, {0.00f, 0.71f, 1.00f}, {0.00f, 0.40f, 1.00f}, {0.49f, 0.30f, 1.00f}},  // Ocean
        {{1.00f, 0.84f, 0.00f}, {1.00f, 0.57f, 0.00f}, {1.00f, 0.24f, 0.00f}, {1.00f, 0.09f, 0.27f}},  // Sunset
        {{0.70f, 1.00f, 0.35f}, {0.00f, 0.90f, 0.46f}, {0.00f, 0.75f, 0.71f}, {0.00f, 0.69f, 1.00f}},  // Emerald
        {{1.00f, 0.98f, 0.77f}, {1.00f, 0.88f, 0.51f}, {1.00f, 0.70f, 0.00f}, {1.00f, 0.44f, 0.00f}},  // Golden Hour
        {{1.00f, 1.00f, 1.00f}, {0.25f, 0.77f, 1.00f}, {0.16f, 0.47f, 1.00f}, {0.00f, 0.90f, 1.00f}},  // Arctic
    };
    // Orbiting (hover / continuous): 8-stop true Galaxy Cursor comet beam.
    static constexpr C kOrbit[6][8] = {
        {{0.00f, 0.90f, 1.00f}, {0.30f, 0.49f, 1.00f}, {0.72f, 0.27f, 1.00f}, {1.00f, 0.18f, 0.58f}, {0.00f, 0.90f, 1.00f}, {0.30f, 0.49f, 1.00f}, {0.72f, 0.27f, 1.00f}, {1.00f, 0.18f, 0.58f}},
        {{0.00f, 1.00f, 0.84f}, {0.00f, 0.71f, 1.00f}, {0.00f, 0.40f, 1.00f}, {0.49f, 0.30f, 1.00f}, {0.00f, 1.00f, 0.84f}, {0.00f, 0.71f, 1.00f}, {0.00f, 0.40f, 1.00f}, {0.49f, 0.30f, 1.00f}},
        {{1.00f, 0.84f, 0.00f}, {1.00f, 0.57f, 0.00f}, {1.00f, 0.24f, 0.00f}, {1.00f, 0.09f, 0.27f}, {1.00f, 0.84f, 0.00f}, {1.00f, 0.57f, 0.00f}, {1.00f, 0.24f, 0.00f}, {1.00f, 0.09f, 0.27f}},
        {{0.70f, 1.00f, 0.35f}, {0.00f, 0.90f, 0.46f}, {0.00f, 0.75f, 0.71f}, {0.00f, 0.69f, 1.00f}, {0.70f, 1.00f, 0.35f}, {0.00f, 0.90f, 0.46f}, {0.00f, 0.75f, 0.71f}, {0.00f, 0.69f, 1.00f}},
        {{1.00f, 0.98f, 0.77f}, {1.00f, 0.88f, 0.51f}, {1.00f, 0.70f, 0.00f}, {1.00f, 0.44f, 0.00f}, {1.00f, 0.98f, 0.77f}, {1.00f, 0.88f, 0.51f}, {1.00f, 0.70f, 0.00f}, {1.00f, 0.44f, 0.00f}},
        {{1.00f, 1.00f, 1.00f}, {0.25f, 0.77f, 1.00f}, {0.16f, 0.47f, 1.00f}, {0.00f, 0.90f, 1.00f}, {1.00f, 1.00f, 1.00f}, {0.25f, 0.77f, 1.00f}, {0.16f, 0.47f, 1.00f}, {0.00f, 0.90f, 1.00f}},
    };
    const int idx = (preset >= kGradInfinity && preset <= kGradArctic) ? static_cast<int>(preset - 1) : 0;
    const UINT period = orbit ? g_animMs.load(std::memory_order_relaxed) : 0u;
    if (!period) {
        const C* pal = kFixed[idx];
        const float scaled = std::clamp(p, 0.0f, 0.9999f) * 4.0f;
        const int s0 = static_cast<int>(scaled) % 4, s1 = (s0 + 1) % 4;
        const float f = scaled - std::floor(scaled);
        return {pal[s0].r + (pal[s1].r - pal[s0].r) * f,
                pal[s0].g + (pal[s1].g - pal[s0].g) * f,
                pal[s0].b + (pal[s1].b - pal[s0].b) * f, alpha};
    }
    const C* pal = kOrbit[idx];
    const float phase = static_cast<float>(GetTickCount64() % period) / static_cast<float>(period);
    const float u = std::fmod(p - phase + 2.0f, 1.0f);
    const float scaled = u * 8.0f;
    const int s0 = static_cast<int>(scaled) % 8, s1 = (s0 + 1) % 8;
    const float f = scaled - std::floor(scaled);
    return {pal[s0].r + (pal[s1].r - pal[s0].r) * f,
            pal[s0].g + (pal[s1].g - pal[s0].g) * f,
            pal[s0].b + (pal[s1].b - pal[s0].b) * f, alpha};
}

// Draws a refined, thin rounded-rectangle/pill border (fixed Infinity or 360° Galaxy Orbit).
void DrawGalaxyBorder(void* canvas, float x, float y, float w, float h, float radius, float stroke, UINT preset, float alpha, bool orbit, bool tabShape = false) {
    if (!canvas || preset == kGradOff || w < 16.0f || h < 10.0f) return;
    void* sk = nullptr;
    if (!SafeRead(canvas, 0xC0, &sk) || !sk) return;
    uintptr_t vtA = 0;
    if (!SafeRead(sk, 0, &vtA)) return;
    if (vtA < g_rdataBeg || vtA + 192 > g_rdataEnd) return;
    const auto* vt = reinterpret_cast<const uintptr_t*>(vtA);
    if (vt[4] < g_textBeg || vt[4] >= g_textEnd || vt[10] < g_textBeg || vt[10] >= g_textEnd ||
        vt[18] < g_textBeg || vt[18] >= g_textEnd || vt[23] < g_textBeg || vt[23] >= g_textEnd) return;

    const auto fnSave = reinterpret_cast<int (*)(void*)>(vt[4]);
    const auto fnRest = reinterpret_cast<void (*)(void*)>(vt[10]);
    const auto fnClip = reinterpret_cast<void (*)(void*, const SkRectF*, int, bool)>(vt[18]);
    const auto fnDraw = reinterpret_cast<void (*)(void*, const SkColor4f*, int)>(vt[23]);

    auto box = [&](float l, float t, float r, float b, float perimeterPos) {
        if (r <= l || b <= t) return;
        const SkRectF rc{l, t, r, b};
        const SkColor4f col = SampleGalaxy(perimeterPos, preset, alpha, orbit);
        fnSave(sk);
        fnClip(sk, &rc, 1, true); // anti-aliased clip: smooth border contour, no pixelated steps
        fnDraw(sk, &col, 3);
        fnRest(sk);
    };

    const float r = std::min(radius, std::min(w * 0.5f, h * 0.5f));
    const float sw = std::max(0.0f, w - 2.0f * r);
    const float sh = std::max(0.0f, h - 2.0f * r);
    const float arcLen = 1.5707963f * r;
    const float perim = std::max(1.0f, 2.0f * sw + 2.0f * sh + 4.0f * arcLen);

    // Clockwise perimeter positions:
    //   Top straight: [0 .. sw]
    //   TR arc:       [sw .. sw+arc]
    //   Right side:   [sw+arc .. sw+arc+sh]
    //   BR arc:       [sw+arc+sh .. sw+2*arc+sh]
    //   Bottom str:   [sw+2*arc+sh .. 2*sw+2*arc+sh] (right -> left!)
    //   BL arc:       [2*sw+2*arc+sh .. 2*sw+3*arc+sh]
    //   Left side:    [2*sw+3*arc+sh .. 2*sw+3*arc+2*sh] (bottom -> top!)
    //   TL arc:       [2*sw+3*arc+2*sh .. perim]
    if (sw > 1.0f) {
        constexpr int kN = 96;
        const float dx = sw / kN;
        for (int i = 0; i < kN; ++i) {
            const float mid = (i + 0.5f) * dx;
            const float lx = x + r + i * dx;
            const float rx = lx + dx + 0.5f;
            box(lx, y, rx, y + stroke, mid / perim);
            box(lx, y + h - stroke, rx, y + h, (sw + 2.0f * arcLen + sh + (sw - mid)) / perim);
        }
    }
    if (sh > 0.5f) {
        constexpr int kV = 16;
        const float dyV = sh / kV;
        for (int i = 0; i < kV; ++i) {
            const float mid = (i + 0.5f) * dyV;
            const float ly = y + r + i * dyV;
            const float ry = ly + dyV + 0.5f;
            box(x + w - stroke, ly, x + w, ry, (sw + arcLen + mid) / perim);
            box(x, ly, x + stroke, ry, (2.0f * sw + 3.0f * arcLen + sh + (sh - mid)) / perim);
        }
    }

    const int steps = std::clamp(static_cast<int>(std::ceil(r * 3.0f)), 12, 72);
    const float stepH = r / static_cast<float>(steps);
    const float inR = std::max(0.0f, r - stroke);
    for (int i = 0; i < steps; ++i) {
        const float py = (i + 0.5f) * stepH;
        const float dy = r - py;
        const float oDx = r - std::sqrt(std::max(0.0f, r * r - dy * dy));
        const float iDx = (dy < inR) ? (r - std::sqrt(std::max(0.0f, inR * inR - dy * dy))) : r;
        const float span = std::max(stroke, iDx - oDx);
        const float frac = py / r;
        const float yt0 = y + i * stepH, yt1 = yt0 + stepH + 0.5f;
        const float yb1 = y + h - i * stepH, yb0 = yb1 - stepH - 0.5f;

        box(x + w - oDx - span, yt0, x + w - oDx, yt1, (sw + frac * arcLen) / perim);                                   // TR
        box(x + w - oDx - span, yb0, x + w - oDx, yb1, (sw + arcLen + sh + (1.0f - frac) * arcLen) / perim);            // BR
        box(x + oDx, yb0, x + oDx + span, yb1, (2.0f * sw + 2.0f * arcLen + sh + frac * arcLen) / perim);               // BL
        box(x + oDx, yt0, x + oDx + span, yt1, (2.0f * sw + 3.0f * arcLen + 2.0f * sh + (1.0f - frac) * arcLen) / perim); // TL
    }
    if (tabShape) {
        // No bottom bar: the native tab contour stays open at the base.
    }
}

// ---------------------------------------------------------------------------
// UI-thread 360° Galaxy animation timer (zero use-after-free)

void CALLBACK GalaxyTimerProc(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    g_inTimer.fetch_add(1, std::memory_order_acq_rel);
    if (!g_active.load(std::memory_order_acquire) || !g_animMs.load(std::memory_order_relaxed) ||
        g_grad.load(std::memory_order_relaxed) == kGradOff || !g_schedPaint || g_parentOff <= 0) {
        KillTimer(hwnd, id);
        g_timerHwnds.erase(hwnd);
        g_timerInterval.erase(hwnd);
        g_inTimer.fetch_sub(1, std::memory_order_acq_rel);
        return;
    }
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        g_inTimer.fetch_sub(1, std::memory_order_acq_rel);
        return;
    }

    const bool hoverOnly = g_animHoverOnly.load(std::memory_order_relaxed);
    bool paintTab = !hoverOnly, paintUrl = !hoverOnly;
    if (hoverOnly) {
        bool nowTab = false, nowUrl = false;
        POINT pt{};
        RECT cr{};
        if (GetCursorPos(&pt) && GetClientRect(hwnd, &cr)) {
            HWND under = WindowFromPoint(pt);
            if (under && GetAncestor(under, GA_ROOT) == hwnd) {
                ScreenToClient(hwnd, &pt);
                const UINT dpi = GetDpiForWindow(hwnd);
                const float sc = dpi ? static_cast<float>(dpi) / 96.0f : 1.0f;
                if (pt.x >= 0 && pt.x <= cr.right && pt.y >= 0) {
                    nowTab = pt.y <= static_cast<LONG>(46.0f * sc);
                    nowUrl = pt.y > static_cast<LONG>(42.0f * sc) && pt.y <= static_cast<LONG>(96.0f * sc);
                }
            }
        }
        const bool prevTab = g_hoverTab.exchange(nowTab, std::memory_order_relaxed);
        const bool prevUrl = g_hoverUrl.exchange(nowUrl, std::memory_order_relaxed);
        paintTab = nowTab || prevTab;
        paintUrl = nowUrl || prevUrl;
        // Item 4: in hover-only mode, poll slowly (250 ms) while the cursor is
        // elsewhere and only run at animation rate (28 ms) during an actual
        // hover, instead of waking every window ~35x/s for the whole session.
        const UINT wantMs = (nowTab || nowUrl) ? 28u : 250u;
        auto itMs = g_timerInterval.find(hwnd);
        if (itMs == g_timerInterval.end() || itMs->second != wantMs) {
            if (SetTimer(hwnd, kAnimTimerId, wantMs, GalaxyTimerProc))
                g_timerInterval[hwnd] = wantMs;
        }
        if (!paintTab && !paintUrl) {
            g_inTimer.fetch_sub(1, std::memory_order_acq_rel);
            return;
        }
    }

    std::vector<const void*> drop;
    std::vector<void*> bvs;
    for (const void* ts : g_activeTabs) {
        const void* tab = nullptr;
        if (ts) SafeRead(ts, 0x10, &tab);
        uintptr_t vt = 0;
        if (tab) SafeRead(tab, 0, &vt);
        if (!tab || vt < g_rdataBeg || vt + 48 > g_rdataEnd) { drop.push_back(ts); continue; }
        const uintptr_t fn = reinterpret_cast<const uintptr_t*>(vt)[5];
        if (fn < g_textBeg || fn >= g_textEnd || !reinterpret_cast<bool (*)(const void*)>(fn)(tab)) { drop.push_back(ts); continue; }

        auto* tv = reinterpret_cast<BYTE*>(const_cast<void*>(tab)) + 0x18;
        if (paintTab) {
            int tw = 0, th = 0;
            SafeRead(tv, 0x1D0, &tw); SafeRead(tv, 0x1D4, &th);
            if (tw >= 20 && tw <= 2000 && th >= 16 && th <= 160) {
                const NativeRectI r{0, 0, tw, th};
                g_schedPaint(tv, &r);
            }
        }
        if (paintUrl) {
            BYTE* cur = tv;
            for (int d = 0; d < 8 && cur; ++d) {
                BYTE* parent = nullptr;
                if (!SafeRead(cur, g_parentOff, &parent)) break;
                cur = parent;
                if (!cur || reinterpret_cast<uintptr_t>(cur) <= 0x10000) break;
                if (ViewClass(cur) == "BrowserView") {
                    if (std::find(bvs.begin(), bvs.end(), cur) == bvs.end()) bvs.push_back(cur);
                    break;
                }
            }
        }
    }
    for (const void* d : drop) g_activeTabs.erase(d);
    for (void* bv : bvs) {
        int bw = 0, bh = 0;
        SafeRead(bv, 0x1D0, &bw); SafeRead(bv, 0x1D4, &bh);
        if (bw >= 200 && bw <= 8000 && bh >= 100 && bh <= 5000) {
            const NativeRectI strip{0, 36, bw, std::min(bh - 36, 72)};
            g_schedPaint(bv, &strip);
        }
    }
    g_inTimer.fetch_sub(1, std::memory_order_acq_rel);
}

void AttachAnimTimerIfNeeded(HWND hwnd) {
    if (!hwnd || !g_animMs.load(std::memory_order_relaxed) || g_grad.load(std::memory_order_relaxed) == kGradOff ||
        !g_schedPaint || g_parentOff <= 0 || !g_origTabDtor) return;
    if (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
        GetPropW(hwnd, kPropManaged) && !g_timerHwnds.count(hwnd)) {
        // Item 4: hover-only starts at the slow poll; the timer proc raises
        // the rate only while the cursor is actually over tab/address bar.
        const UINT startMs = g_animHoverOnly.load(std::memory_order_relaxed) ? 250u : 28u;
        if (SetTimer(hwnd, kAnimTimerId, startMs, GalaxyTimerProc)) {
            g_timerHwnds.insert(hwnd);
            g_timerInterval[hwnd] = startMs;
        }
    }
}

BOOL CALLBACK EnsureTimerEnum(HWND w, LPARAM) {
    if (GetPropW(w, kPropManaged)) AttachAnimTimerIfNeeded(w);
    return TRUE;
}

// Item 2: kill every animation timer and flush each window's queue while this
// code is still loaded, so no WM_TIMER can dispatch into the mod after unload.
// Timers were created on each window's UI thread; KillTimer alone from another
// thread is not guaranteed to drop an already-queued WM_TIMER, hence the
// synchronous WM_NULL round-trip per window before returning.
void StopAnimTimers() {
    std::vector<HWND> hwnds(g_timerHwnds.begin(), g_timerHwnds.end());
    g_timerHwnds.clear();
    g_timerInterval.clear();
    EnumWindows([](HWND w, LPARAM) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid == GetCurrentProcessId()) KillTimer(w, kAnimTimerId);
        return TRUE;
    }, 0);
    for (HWND w : hwnds) {
        if (!IsWindow(w)) continue;
        KillTimer(w, kAnimTimerId);
        DWORD_PTR unused = 0;
        SendMessageTimeoutW(w, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 200, &unused);
    }
    for (int i = 0; i < 100 && g_inTimer.load(std::memory_order_acquire) > 0; ++i) Sleep(5);
}

// ---------------------------------------------------------------------------
// msedge.dll internal hooks

bool Transparent_Hook(const void* h) { return g_active.load(std::memory_order_acquire) ? true : g_origTrans(h); }

void FrameOnPaint_Hook(void* v, void* c) {
    if (!g_active.load(std::memory_order_acquire)) { g_origFramePaint(v, c); return; }
    if (IsOled() && c && g_drawColor) g_drawColor(c, kOledArgb, kBlendSrc);
}

uint32_t TabBg_Hook(const void* ts, int st, bool fa) {
    if (g_active.load(std::memory_order_acquire)) {
        if (st == 0) {
            if (g_oledActive.load(std::memory_order_relaxed)) return kOledArgb;
            const uint32_t orig = g_origTabBg(ts, st, fa);
            const unsigned luma = (((orig >> 16) & 0xFF) * 299 + ((orig >> 8) & 0xFF) * 587 + (orig & 0xFF) * 114) / 1000;
            return luma < 0x80 ? 0x29FFFFFFU : ((orig & 0x00FFFFFFU) | (0xCCU << 24));
        }
        if (st == 2 && g_transInactive.load(std::memory_order_relaxed)) return g_origTabBg(ts, st, fa) & 0x00FFFFFFU;
    }
    return g_origTabBg(ts, st, fa);
}

void* TabDtor_Hook(void* ts, unsigned int f) { g_activeTabs.erase(ts); return g_origTabDtor(ts, f); }

void PaintTab_Hook(const void* ts, void* canvas) {
    g_origPaintTab(ts, canvas);
    if (!ts || !canvas || !g_active.load(std::memory_order_acquire)) return;
    const UINT preset = g_grad.load(std::memory_order_relaxed);
    if (preset == kGradOff) return;
    const void* tab = nullptr;
    if (!SafeRead(ts, 0x10, &tab) || !tab) return;
    uintptr_t vt = 0;
    if (!SafeRead(tab, 0, &vt) || vt < g_rdataBeg || vt + 48 > g_rdataEnd) return;
    const uintptr_t fn = reinterpret_cast<const uintptr_t*>(vt)[5];
    if (fn < g_textBeg || fn >= g_textEnd || !reinterpret_cast<bool (*)(const void*)>(fn)(tab)) return;

    if (g_origTabDtor && g_animMs.load(std::memory_order_relaxed)) {
        g_activeTabs.insert(ts);
        if (g_timerHwnds.empty()) EnumWindows(EnsureTimerEnum, 0);
    }
    const auto* vb = reinterpret_cast<const BYTE*>(tab) + 0x18;
    int w = 0, h = 0;
    SafeRead(vb, 0x1D0, &w); SafeRead(vb, 0x1D4, &h);
    if (w >= 28 && w <= 2000 && h >= 18 && h <= 160) {
        const bool orbit = !g_animHoverOnly.load(std::memory_order_relaxed) || g_hoverTab.load(std::memory_order_relaxed);
        DrawGalaxyBorder(canvas, 6.0f, 3.0f, static_cast<float>(w) - 12.0f, static_cast<float>(h) - 4.0f, 8.0f, 1.5f, preset, 0.96f, orbit, true);
    }
}

void WebBg_Hook(void* v, uint32_t c) {
    if (g_active.load(std::memory_order_acquire)) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if (m == kWebOled) c = kOledArgb;
        else if (m == kWebAcrylic) c = 0;
    }
    g_origWebBg(v, c);
}

void RwhvSetBg_Hook(void* v, uint32_t c) {
    if (g_active.load(std::memory_order_acquire)) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if (m == kWebOled) c = kOledArgb;
        else if (m == kWebAcrylic) c = 0;
    }
    g_origRwhvSetBg(v, c);
}

void RwhvUpd_Hook(void* v) {
    if (v && g_active.load(std::memory_order_acquire) && g_rwhvBgOff > 0) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if ((m == kWebAcrylic || m == kWebOled) &&
            IsCommittedReadable(reinterpret_cast<BYTE*>(v) + g_rwhvBgOff, 16)) {
            auto* cb = reinterpret_cast<uint64_t*>(reinterpret_cast<BYTE*>(v) + g_rwhvBgOff);
            cb[0] = 0ULL;
            cb[1] = (m == kWebAcrylic) ? 0x0000000100000000ULL : 0x00000001FF000000ULL;
        }
    }
    g_origRwhvUpd(v);
}

void PaintLocationBar(void* view, void* canvas) {
    bool painted = false;
    if (g_bgOff > 0) {
        BYTE* bg = nullptr;
        SafeRead(view, g_bgOff, &bg);
        uintptr_t bgVt = 0;
        if (bg) SafeRead(bg, 0, &bgVt);
        if (bg && bgVt >= g_rdataBeg && bgVt + 40 <= g_rdataEnd) {
            BYTE* pt = nullptr;
            SafeRead(bg, 0x10, &pt);
            if (pt && reinterpret_cast<uintptr_t>(pt) > 0x10000) {
                uintptr_t pVt = 0;
                uint32_t ptColor = 0;
                SafeRead(pt, 0, &pVt);
                SafeRead(pt, 8, &ptColor);
                if (pVt >= g_rdataBeg && pVt + 24 <= g_rdataEnd && (ptColor >> 24) == 0xFF &&
                    IsCommittedReadable(pt + 8, sizeof(uint32_t))) {
                    const uint32_t sv = *reinterpret_cast<uint32_t*>(pt + 8);
                    *reinterpret_cast<uint32_t*>(pt + 8) = g_oledActive.load(std::memory_order_relaxed) ? kOledArgb : kAcrylicArgb;
                    g_origBgPaint(view, canvas);
                    *reinterpret_cast<uint32_t*>(pt + 8) = sv;
                    painted = true;
                }
            }
            if (!painted && IsCommittedReadable(bg + 8, sizeof(uint64_t))) {
                auto* cf = reinterpret_cast<uint64_t*>(bg + 8);
                if ((*cf >> 32) <= 2) {
                    const uint64_t sv = *cf;
                    *cf = g_oledActive.load(std::memory_order_relaxed) ? kOledColorVariant : kAcrylicColorVariant;
                    g_origBgPaint(view, canvas);
                    *cf = sv;
                    painted = true;
                }
            }
        }
    }
    if (!painted) g_origBgPaint(view, canvas);

    const UINT preset = g_grad.load(std::memory_order_relaxed);
    if (preset != kGradOff) {
        if (g_origTabDtor && g_animMs.load(std::memory_order_relaxed) && g_timerHwnds.empty()) EnumWindows(EnsureTimerEnum, 0);
        int w = 0, h = 0;
        SafeRead(view, 0x1D0, &w); SafeRead(view, 0x1D4, &h);
        if (w >= 60 && w <= 4000 && h >= 18 && h <= 120) {
            const float fw = static_cast<float>(w), fh = static_cast<float>(h);
            const bool orbit = !g_animHoverOnly.load(std::memory_order_relaxed) || g_hoverUrl.load(std::memory_order_relaxed);
            DrawGalaxyBorder(canvas, 0.5f, 0.5f, fw - 1.0f, fh - 1.0f, fh * 0.5f, 1.8f, preset, 0.97f, orbit);
        }
    }
}

void OnPaintBg_Hook(void* view, void* canvas) {
    if (view && canvas && g_active.load(std::memory_order_acquire) && g_toolbarReady.load(std::memory_order_acquire)) {
        const std::string_view c = ViewClass(view);
        if (!c.empty()) {
            if (g_logViews.load(std::memory_order_relaxed)) {
                AcquireSRWLockExclusive(&g_logLock);
                if (g_logged.size() < 200 && g_logged.emplace(c).second) {
                    std::wstring w(c.begin(), c.end());
                    Wh_Log(L"[EdgeAcrylic] View=%ls", w.c_str());
                }
                ReleaseSRWLockExclusive(&g_logLock);
            }
            if (c == "ContentsWebView" || c == "WebView") {
                UINT wm = g_webBg.load(std::memory_order_relaxed);
                if (wm == kWebOled) { g_drawColor(canvas, kOledArgb, kBlendSrc); return; }
                if (wm == kWebAcrylic) { g_drawColor(canvas, 0, kBlendClear); return; }
            }
            if ((g_oledActive.load(std::memory_order_relaxed) || g_grad.load(std::memory_order_relaxed) != kGradOff) &&
                (c == "LocationBarView" || c == "CopilotOmniboxLocationBarView")) {
                PaintLocationBar(view, canvas);
                return;
            }
            const bool oled = IsOled();
            const unsigned int col = oled ? kOledArgb : 0U, bm = oled ? kBlendSrc : kBlendClear;
            const bool tb = g_transToolbar.load(std::memory_order_relaxed);
            const bool bd = g_frameBorder.load(std::memory_order_relaxed);
            if (tb && (c == "ToolbarView" || c == "BookmarkBarView" || c == "TopContainerView" || c == "EdgeToolbarView")) {
                g_drawColor(canvas, col, bm); return;
            }
            if ((tb || g_oledActive.load(std::memory_order_relaxed)) && (c == "OmniboxViewViews" || c == "LocationIconView" || c == "ToolbarDivider")) return;
            if (bd && (c == "BrowserView" || c == "BrowserRootView" || c == "EdgeContentsContainerView" || c == "ContentsContainerView" ||
                       c == "EdgeTabStripRegionView" || c == "BaseTabStripRegionView" || c == "VerticalTabStripRegionView" ||
                       c == "HorizontalTabStripRegionViewNew" || c == "HorizontalTabStripRegionViewOld" ||
                       c == "TabStripRegionView" || c == "SidePanel" || c == "SidePaneContainerView")) {
                g_drawColor(canvas, col, bm); return;
            }
            if (bd && c == "EdgeContentsContainerBorder") return;
        }
    }
    g_origBgPaint(view, canvas);
}

// ---------------------------------------------------------------------------
// Window, DWM, & native caption button helpers (UI-thread safe)

LONG_PTR RealStyle(HWND w) { return g_origGetWLP ? g_origGetWLP(w, GWL_STYLE) : GetWindowLongPtrW(w, GWL_STYLE); }

bool IsOwnWin(HWND w) {
    if (!w || !IsWindow(w)) return false;
    DWORD pid = 0; GetWindowThreadProcessId(w, &pid);
    return pid == GetCurrentProcessId();
}

bool ShouldStyle(HWND w) {
    if (!w) return false;
    // Item 3: validate identity before trusting the cache, so a recycled HWND
    // can never inherit a previous window's verdict.
    if (!IsOwnWin(w) || GetParent(w) || GetWindow(w, GW_OWNER)) return false;
    wchar_t cls[64]{};
    if (GetClassNameW(w, cls, 64) <= 0 || wcscmp(cls, L"Chrome_WidgetWin_1") != 0) return false;
    // Only real top-level browser frames: caption + sizing frame, and never
    // tool/utility windows (e.g. the browser task manager, find bars, and
    // other auxiliary windows have no frame of their own to restyle).
    if ((RealStyle(w) & (WS_CAPTION | WS_THICKFRAME)) != (WS_CAPTION | WS_THICKFRAME)) return false;
    const LONG_PTR ex = g_origGetWLP ? g_origGetWLP(w, GWL_EXSTYLE) : GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return false;
    if (HANDLE h = GetPropW(w, kPropStyleCache)) return reinterpret_cast<ULONG_PTR>(h) == 1;

    bool allowed = true;
    if (!g_webApps.load(std::memory_order_relaxed)) {
        constexpr PROPERTYKEY kAumid = {{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
        IPropertyStore* st = nullptr;
        if (SUCCEEDED(SHGetPropertyStoreForWindow(w, IID_PPV_ARGS(&st)))) {
            PROPVARIANT pv; PropVariantInit(&pv);
            // Installed web apps (PWA) carry an AppUserModelID with "._crx_";
            // they have no browser frame, so they stay out of scope unless
            // explicitly enabled.
            if (SUCCEEDED(st->GetValue(kAumid, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal &&
                (wcsstr(pv.pwszVal, L"._crx_") || wcsstr(pv.pwszVal, L"._crx")))
                allowed = false;
            PropVariantClear(&pv);
            st->Release();
        }
    }
    SetPropW(w, kPropStyleCache, reinterpret_cast<HANDLE>(allowed ? 1ULL : 2ULL));
    return allowed;
}

void ApplyDwm(HWND w, UINT origBg, bool extend) {
    if (!GetPropW(w, kPropOrigBg)) SetPropW(w, kPropOrigBg, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(origBg + 1)));
    SetPropW(w, kPropManaged, reinterpret_cast<HANDLE>(1));
    const BOOL noLegacy = FALSE;
    g_origDwmSet(w, kLegacyMicaAttr, &noLegacy, sizeof(noLegacy));
    if (extend && g_extendFrame.load(std::memory_order_relaxed) && g_origDwmExt) {
        const MARGINS m{-1, -1, -1, -1};
        g_origDwmExt(w, &m);
    }
    const COLORREF c = IsOled() ? kOledDwmBlack : kDwmColorDefault;
    g_origDwmSet(w, kCaptionColorAttr, &c, sizeof(c));
    g_origDwmSet(w, kBorderColorAttr, &c, sizeof(c));
    const UINT bd = EffectiveDwm();
    g_origDwmSet(w, kBackdropAttr, &bd, sizeof(bd));
}

void RestoreDwm(HWND w) {
    RemovePropW(w, kPropStyleCache);
    if (!GetPropW(w, kPropManaged)) return;
    const ULONG_PTR raw = reinterpret_cast<ULONG_PTR>(GetPropW(w, kPropOrigBg));
    const UINT orig = raw > 0 ? static_cast<UINT>(raw - 1) : kBackdropAuto;
    RemovePropW(w, kPropManaged);
    RemovePropW(w, kPropOrigBg);
    if (g_origDwmSet) {
        const COLORREF def = kDwmColorDefault;
        g_origDwmSet(w, kCaptionColorAttr, &def, sizeof(def));
        g_origDwmSet(w, kBorderColorAttr, &def, sizeof(def));
        g_origDwmSet(w, kBackdropAttr, &orig, sizeof(orig));
    }
}

void RefreshFrame(HWND w, bool asyncPos) {
    const UINT f = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | (asyncPos ? SWP_ASYNCWINDOWPOS : 0);
    (g_origSetWinPos ? g_origSetWinPos : SetWindowPos)(w, nullptr, 0, 0, 0, 0, f);
}

void RestoreCaption(HWND w, bool asyncPos) {
    if (!GetPropW(w, kPropCaption)) return;
    RemovePropW(w, kPropCaption);
    SetWindowLongPtrW(w, GWL_STYLE, GetWindowLongPtrW(w, GWL_STYLE) | WS_SYSMENU);
    RefreshFrame(w, asyncPos);
}

template <typename V>
V ReadCap(HWND w, int idx, V(WINAPI* orig)(HWND, int)) {
    if (idx != GWL_STYLE || (!g_capActive.load(std::memory_order_acquire) && !g_capUsed.load(std::memory_order_relaxed))) return orig(w, idx);
    V v = orig(w, idx);
    DWORD e = GetLastError();
    if (GetPropW(w, kPropCaption)) v |= WS_SYSMENU;
    SetLastError(e);
    return v;
}

template <typename V>
V WriteCap(HWND w, int idx, V val, V(WINAPI* orig)(HWND, int, V)) {
    if (idx != GWL_STYLE || t_styleWrite == w || (!g_capActive.load(std::memory_order_acquire) && !g_capUsed.load(std::memory_order_relaxed)))
        return orig(w, idx, val);
    const bool owned = GetPropW(w, kPropCaption) != nullptr;
    const bool hide = g_capActive.load(std::memory_order_acquire) && (val & WS_SYSMENU) &&
                      (owned || (GetPropW(w, kPropManaged) && IsWindowVisible(w)));
    bool marked = owned;
    if (hide && !owned) { g_capUsed.store(true, std::memory_order_relaxed); marked = SetPropW(w, kPropCaption, reinterpret_cast<HANDLE>(1)) != FALSE; }
    else if (!hide && owned) { RemovePropW(w, kPropCaption); marked = false; }
    const HWND prevW = t_styleWrite; t_styleWrite = w;
    SetLastError(ERROR_SUCCESS);
    const V prev = orig(w, idx, hide && marked ? val & ~static_cast<V>(WS_SYSMENU) : val);
    const DWORD e = GetLastError();
    t_styleWrite = prevW;
    if (!prev && e) { if (owned) SetPropW(w, kPropCaption, reinterpret_cast<HANDLE>(1)); else RemovePropW(w, kPropCaption); }
    else if (hide && marked && !g_capActive.load(std::memory_order_acquire)) RestoreCaption(w, true);
    SetLastError(e);
    return prev && owned ? prev | WS_SYSMENU : prev;
}

LONG_PTR WINAPI GetWLP_Hook(HWND w, int i) { return ReadCap(w, i, g_origGetWLP); }
LONG WINAPI GetWL_Hook(HWND w, int i) { return ReadCap(w, i, g_origGetWL); }
LONG_PTR WINAPI SetWLP_Hook(HWND w, int i, LONG_PTR v) { return WriteCap(w, i, v, g_origSetWLP); }
LONG WINAPI SetWL_Hook(HWND w, int i, LONG v) { return WriteCap(w, i, v, g_origSetWL); }

void ApplyCaption(HWND w, bool asyncPos) {
    if (!g_capActive.load(std::memory_order_acquire) || GetPropW(w, kPropCaption) || !IsWindowVisible(w) || !GetPropW(w, kPropManaged)) return;
    const LONG_PTR st = RealStyle(w);
    if (!(st & WS_SYSMENU)) return;
    SetWLP_Hook(w, GWL_STYLE, st);
    if (GetPropW(w, kPropCaption)) RefreshFrame(w, asyncPos);
}

void SyncCaptions() {
    const bool on = g_capHooksOk && !g_capStop.load(std::memory_order_acquire) && g_active.load(std::memory_order_acquire) && g_hideCaptions.load(std::memory_order_relaxed);
    g_capActive.store(on, std::memory_order_release);
    if (!g_capHooksOk) return;
    EnumWindows([](HWND w, LPARAM) -> BOOL {
        if (IsOwnWin(w)) {
            if (g_capActive.load(std::memory_order_acquire) && GetPropW(w, kPropManaged)) ApplyCaption(w, true);
            else RestoreCaption(w, true);
        }
        return TRUE;
    }, 0);
}

// ---------------------------------------------------------------------------
// DWM & Window visibility hooks

HRESULT WINAPI DwmSet_Hook(HWND w, DWORD attr, LPCVOID val, DWORD sz) {
    if (!g_active.load(std::memory_order_acquire) || !val) return g_origDwmSet(w, attr, val, sz);
    if ((attr == kCaptionColorAttr || attr == kBorderColorAttr) && sz == sizeof(COLORREF) && IsOled() && ShouldStyle(w)) {
        const COLORREF blk = kOledDwmBlack;
        return g_origDwmSet(w, attr, &blk, sizeof(blk));
    }
    if (attr == kBackdropAttr && sz == sizeof(UINT) && ShouldStyle(w)) {
        const UINT req = *static_cast<const UINT*>(val);
        if (req <= kBackdropTabbed) { ApplyDwm(w, req, false); return S_OK; }
    }
    if (attr == kLegacyMicaAttr && sz == sizeof(BOOL) && *static_cast<const BOOL*>(val) && ShouldStyle(w)) {
        ApplyDwm(w, kBackdropMica, false); return S_OK;
    }
    return g_origDwmSet(w, attr, val, sz);
}

HRESULT WINAPI DwmExt_Hook(HWND w, const MARGINS* m) {
    if (g_active.load(std::memory_order_acquire) && m && ShouldStyle(w)) {
        if (!GetPropW(w, kPropManaged) && g_origDwmSet) ApplyDwm(w, kBackdropAuto, false);
        if (g_extendFrame.load(std::memory_order_relaxed)) {
            const MARGINS sheet{-1, -1, -1, -1};
            return g_origDwmExt(w, &sheet);
        }
    }
    return g_origDwmExt(w, m);
}

void OnWindowShownUiThread(HWND w) {
    if (t_capApply == w || !g_active.load(std::memory_order_acquire)) return;
    if (!GetPropW(w, kPropManaged) && ShouldStyle(w)) ApplyDwm(w, kBackdropAuto, true);
    if (GetPropW(w, kPropManaged) && IsWindowVisible(w)) {
        AttachAnimTimerIfNeeded(w);
        if (g_capActive.load(std::memory_order_acquire) && !GetPropW(w, kPropCaption)) {
            t_capApply = w; ApplyCaption(w, false); t_capApply = nullptr;
        }
    }
}

BOOL WINAPI ShowWin_Hook(HWND w, int cmd) {
    const BOOL r = g_origShowWin(w, cmd);
    if (cmd != SW_HIDE) OnWindowShownUiThread(w);
    return r;
}

BOOL WINAPI SetWinPos_Hook(HWND w, HWND ins, int x, int y, int cx, int cy, UINT f) {
    const BOOL r = g_origSetWinPos(w, ins, x, y, cx, cy, f);
    if (r) OnWindowShownUiThread(w);
    return r;
}

// ---------------------------------------------------------------------------
// msedge.dll worker & Windhawk lifecycle

DWORD WINAPI LookupWorker(void*) {
    HMODULE pin = nullptr;
    Targets t{};
    const bool ok = GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(g_edgeMod), &pin) &&
                    ResolveEdgeFunctions(g_edgeMod, &t);
    if (pin) FreeLibrary(pin);
    AcquireSRWLockExclusive(&g_lock);
    g_targets = t; g_lookupOk = ok; g_lookupDone = true;
    WakeAllConditionVariable(&g_cv);
    ReleaseSRWLockExclusive(&g_lock);
    return 0;
}

void AttemptEdge(HMODULE mod) {
    if (g_edgeTried.exchange(true, std::memory_order_acq_rel)) return;
    AcquireSRWLockExclusive(&g_lock);
    if (g_stopping) { ReleaseSRWLockExclusive(&g_lock); return; }
    g_edgeMod = mod; g_lookupDone = false; g_lookupOk = false;
    g_worker = CreateThread(nullptr, 0, LookupWorker, nullptr, 0, nullptr);
    if (!g_worker) { ReleaseSRWLockExclusive(&g_lock); return; }
    const ULONGLONG dl = GetTickCount64() + 3000;
    while (!g_lookupDone && !g_stopping) {
        const ULONGLONG now = GetTickCount64();
        if (now >= dl || !SleepConditionVariableSRW(&g_cv, &g_lock, static_cast<DWORD>(dl - now), 0)) break;
    }
    const bool ready = !g_stopping && g_lookupDone && g_lookupOk;
    const Targets t = g_targets;
    ReleaseSRWLockExclusive(&g_lock);
    if (!ready) return;

    g_textBeg = t.textBeg; g_textEnd = t.textEnd; g_rdataBeg = t.rdataBeg; g_rdataEnd = t.rdataEnd;
    g_metaOff = t.metaOff; g_bgOff = t.bgOff; g_parentOff = t.parentOff; g_rwhvBgOff = t.rwhvBgOff;
    g_schedPaint = reinterpret_cast<SchedPaint_t>(t.schedPaint);
    g_drawColor = reinterpret_cast<DrawColor_t>(t.drawColor);

    if (!WindhawkUtils::SetFunctionHook(reinterpret_cast<Transparent_t>(t.trans), Transparent_Hook, &g_origTrans) ||
        !WindhawkUtils::SetFunctionHook(reinterpret_cast<Paint_t>(t.framePaint), FrameOnPaint_Hook, &g_origFramePaint)) return;
    if (t.bgPaint && t.drawColor && t.metaOff > 0 &&
        WindhawkUtils::SetFunctionHook(reinterpret_cast<Paint_t>(t.bgPaint), OnPaintBg_Hook, &g_origBgPaint))
        g_toolbarReady.store(true, std::memory_order_release);
    if (t.tabBg) WindhawkUtils::SetFunctionHook(reinterpret_cast<GetTabBg_t>(t.tabBg), TabBg_Hook, &g_origTabBg);
    if (t.paintTab) WindhawkUtils::SetFunctionHook(reinterpret_cast<PaintTab_t>(t.paintTab), PaintTab_Hook, &g_origPaintTab);
    if (t.tabDtor) WindhawkUtils::SetFunctionHook(reinterpret_cast<TabDtor_t>(t.tabDtor), TabDtor_Hook, &g_origTabDtor);
    if (t.webBg) WindhawkUtils::SetFunctionHook(reinterpret_cast<SetColor_t>(t.webBg), WebBg_Hook, &g_origWebBg);
    if (t.rwhvSetBg && t.rwhvUpd && t.rwhvBgOff > 0) {
        WindhawkUtils::SetFunctionHook(reinterpret_cast<SetColor_t>(t.rwhvSetBg), RwhvSetBg_Hook, &g_origRwhvSetBg);
        WindhawkUtils::SetFunctionHook(reinterpret_cast<VoidThis_t>(t.rwhvUpd), RwhvUpd_Hook, &g_origRwhvUpd);
    }
    if (Wh_ApplyHookOperations()) {
        g_active.store(true, std::memory_order_release);
        SyncCaptions();
    }
}

HMODULE WINAPI LoadLib_Hook(LPCWSTR n, HANDLE f, DWORD fl) {
    const HMODULE m = g_origLoadLib(n, f, fl);
    const DWORD e = GetLastError();
    constexpr DWORD kNonExec = DONT_RESOLVE_DLL_REFERENCES | LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE;
    if (m && !g_edgeTried.load(std::memory_order_acquire) && !(fl & kNonExec) && m == GetModuleHandleW(L"msedge.dll")) AttemptEdge(m);
    SetLastError(e);
    return m;
}

void SyncAllWindows() {
    EnumWindows([](HWND w, LPARAM) -> BOOL {
        if (!IsOwnWin(w)) return TRUE;
        RemovePropW(w, kPropStyleCache);
        if (g_active.load(std::memory_order_acquire) && ShouldStyle(w)) {
            ApplyDwm(w, kBackdropMica, true);
            RefreshFrame(w, true);
            InvalidateRect(w, nullptr, TRUE);
            RedrawWindow(w, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
        } else if (GetPropW(w, kPropManaged)) {
            RestoreDwm(w);
            RestoreCaption(w, true);
        }
        return TRUE;
    }, 0);
}

bool IsBrowserProc() {
    int argc = 0; LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return true;
    bool ok = true;
    for (int i = 1; i < argc; ++i) if (wcsncmp(argv[i], L"--type=", 7) == 0) { ok = false; break; }
    LocalFree(argv);
    return ok;
}

bool IsWin11_22H2() {
    using RtlVer_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    auto fn = reinterpret_cast<RtlVer_t>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion"));
    OSVERSIONINFOW v{};
    v.dwOSVersionInfoSize = sizeof(v);
    return fn && fn(&v) == 0 && v.dwBuildNumber >= 22621;
}

}  // namespace

BOOL Wh_ModInit() {
    if (!IsBrowserProc() || !IsWin11_22H2()) return FALSE;
    g_isBrowser = true;
    LoadSettings();
    if (!WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSet_Hook, &g_origDwmSet)) return FALSE;
    WindhawkUtils::SetFunctionHook(DwmExtendFrameIntoClientArea, DwmExt_Hook, &g_origDwmExt);
    WindhawkUtils::SetFunctionHook(ShowWindow, ShowWin_Hook, &g_origShowWin);
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWinPos_Hook, &g_origSetWinPos);
    if (!GetModuleHandleW(L"msedge.dll")) {
        auto ld = reinterpret_cast<decltype(&LoadLibraryExW)>(GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "LoadLibraryExW"));
        if (ld) WindhawkUtils::SetFunctionHook(ld, LoadLib_Hook, &g_origLoadLib);
    }
    g_capHooksOk = WindhawkUtils::SetFunctionHook(GetWindowLongPtrW, GetWLP_Hook, &g_origGetWLP) &&
                   WindhawkUtils::SetFunctionHook(SetWindowLongPtrW, SetWLP_Hook, &g_origSetWLP) &&
                   WindhawkUtils::SetFunctionHook(GetWindowLongW, GetWL_Hook, &g_origGetWL) &&
                   WindhawkUtils::SetFunctionHook(SetWindowLongW, SetWL_Hook, &g_origSetWL);
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isBrowser) return;
    if (HMODULE m = GetModuleHandleW(L"msedge.dll")) AttemptEdge(m);
    if (g_active.load(std::memory_order_acquire)) { SyncAllWindows(); SyncCaptions(); }
}

void Wh_ModSettingsChanged() {
    if (!g_isBrowser) return;
    LoadSettings();
    if (!g_animMs.load(std::memory_order_relaxed) ||
        g_grad.load(std::memory_order_relaxed) == kGradOff) {
        StopAnimTimers();
    } else {
        // Restart timers so a hover-only <-> always switch takes effect at
        // the right rate immediately instead of at the old interval.
        StopAnimTimers();
        if (g_active.load(std::memory_order_acquire)) EnumWindows(EnsureTimerEnum, 0);
    }
    if (g_active.load(std::memory_order_acquire)) SyncAllWindows();
    SyncCaptions();
}

void Wh_ModBeforeUninit() {
    if (!g_isBrowser) return;
    g_capStop.store(true, std::memory_order_release);
    g_capActive.store(false, std::memory_order_release);
    AcquireSRWLockExclusive(&g_lock);
    g_stopping = true;
    g_active.store(false, std::memory_order_release);
    HANDLE w = g_worker; g_worker = nullptr;
    WakeAllConditionVariable(&g_cv);
    ReleaseSRWLockExclusive(&g_lock);

    StopAnimTimers();
    EnumWindows([](HWND h, LPARAM) -> BOOL {
        if (IsOwnWin(h)) {
            RestoreCaption(h, true);
            RestoreDwm(h);
            RedrawWindow(h, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
        }
        return TRUE;
    }, 0);
    if (w) { WaitForSingleObject(w, INFINITE); CloseHandle(w); }
}

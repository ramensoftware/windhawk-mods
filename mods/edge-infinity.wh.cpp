// ==WindhawkMod==
// @id              edge-infinity
// @name            Edge Infinity
// @description     Windows 11 Acrylic or pure OLED black for Microsoft Edge with fixed Infinity borders & hover 360° Galaxy Orbit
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

Applies Windows 11 **Acrylic** or pure **OLED Black**
(`#000000`) to Microsoft Edge's titlebar, tab strip, toolbar, bookmarks bar,
frame border, and native web viewport — with a refined 360° orbiting **Galaxy
gradient** around the active tab and address bar.

Zero PDB downloads or symbol caches: internal function addresses in
`msedge.dll` are resolved by in-memory pattern scans, and the layout offsets
the drawing code needs are derived from the resolved code or validated at
runtime (function-start and writable-memory checks). If a future Edge update
changes a layout so a target cannot be confirmed, the affected feature (for
example the gradient border) is disabled instead of being used blindly; the
Acrylic/OLED backdrop itself keeps working.

## Requirements

- Windows 11 22H2 (build 22621) or later with **Transparency effects** enabled.
- Microsoft Edge 64-bit (Default theme recommended).

## Companion Extension (Optional — For Extra Web Effects)

- **Windhawk only:** If you only want **Acrylic** or **OLED Black**
  on Microsoft Edge's interface (titlebar, tabs, address bar, toolbar, bookmarks
  bar, frame border, and vertical tabs), this Windhawk mod works **100%
  standalone** — no extension is required.
- **Windhawk + Companion Extension:** If you also want the extra web effects —
  **Full OLED (`#000000`)** inside websites (**YouTube**, **YouTube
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
   **Themes** (Default, Full OLED `#000000`), **Movement**
   (hover animation on/off and animation speed from 0.25x to 3x), and
   **Colors** (gradient profiles: Infinity, Ocean, Sunset, Emerald,
   Golden Hour, and Arctic).

## Why a separate mod?

This is not a fork or a re-skin of Chrome Acrylic Titlebar or Brave Acrylic,
and it cannot be merged into either of them: both of those mods hook other
browsers (`chrome.exe` / `brave.exe`), while Edge Infinity hooks `msedge.exe`
only, and Edge's UI internals, settings surface and feature set are different
enough that the code paths do not carry over. The overlap is the *idea* —
a Windows 11 system backdrop behind a Chromium frame — which is why both
mods are credited as inspiration below.

| | Chrome Acrylic Titlebar | Brave Acrylic | Edge Infinity |
|---|---|---|---|
| Browser | Chrome | Brave | **Microsoft Edge** |
| Backdrop | Acrylic / Mica variants | Acrylic | **Acrylic or pure OLED black (`#000000`)** |
| Active tab & address bar | native/translucent | native/translucent | **animated gradient border, 6 color profiles, hover orbit** |
| Web page background | no | no | **optional, paired with the companion Edge extension** |
| Internal targets | symbol resolution | symbol resolution | **in-memory pattern scans, zero PDB downloads** |

Resolved function addresses are validated before use (exact function starts,
following simple thunks), layout offsets are confirmed from the resolved code
before they are dereferenced, and any feature whose layout cannot be
confirmed after an Edge update is skipped instead of falling back to a
hard-coded offset. Installed web apps and auxiliary windows (dialogs, the
browser task manager) are excluded and keep their native paint.

## Screenshots

![Acrylic](https://raw.githubusercontent.com/julianom71/edge-infinity/main/assets/edge-infinity-acrylic.png)

![OLED](https://raw.githubusercontent.com/julianom71/edge-infinity/main/assets/edge-infinity-oled.png)

## Settings

- **Theme / Backdrop**: `Acrylic` or `OLED (Full Black)`.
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
  $name: Theme
  $name:pt-BR: Tema
  $description: Acrylic or OLED (Full Black) on the frame, tabs and toolbar.
  $description:pt-BR: Acrylic ou OLED (Full Black) na moldura, abas e barra de ferramentas.
  $options:
  - acrylic: Acrylic
  - oled: OLED (Full Black)
- infinityGradient: arctic
  $name: Gradient color
  $name:pt-BR: Cor do gradiente
  $description: Same profiles as the Edge Infinity companion extension.
  $description:pt-BR: Mesmos perfis da extensão Edge Infinity.
  $options:
  - infinity: Infinity
  - ocean: Ocean
  - sunset: Sunset
  - emerald: Emerald
  - golden: Golden Hour
  - arctic: Arctic
  - off: Off
  $options:pt-BR:
  - infinity: Infinity · Infinito
  - ocean: Ocean · Oceano
  - sunset: Sunset · Fim de Tarde
  - emerald: Emerald · Esmeralda
  - golden: Golden Hour · Hora Dourada
  - arctic: Arctic · Ártico
  - off: Desligado
- gradientAnimSpeed: hover
  $name: Gradient animation
  $name:pt-BR: Animação do gradiente
  $description: Hover only animates the border while the cursor is over the active tab or address bar. Always modes animate continuously.
  $description:pt-BR: Só no hover anima a borda enquanto o cursor está sobre a aba ativa ou a barra de endereços. Os modos Sempre animam continuamente.
  $options:
  - hover: Hover only (recommended)
  - normal: Always - Normal (3.5s)
  - smooth: Always - Smooth (6s)
  - fast: Always - Fast (1.8s)
  - off: Static (Off)
  $options:pt-BR:
  - hover: Só no hover (recomendado)
  - normal: Sempre — Normal (3.5s)
  - smooth: Sempre — Suave (6s)
  - fast: Sempre — Rápida (1.8s)
  - off: Parada
- webPageBackdrop: default
  $name: Web page background
  $name:pt-BR: Fundo da página web
  $description: Default leaves web pages untouched. Acrylic lets the desktop wallpaper show through when paired with the companion extension. OLED paints it black.
  $description:pt-BR: Default não mexe nas páginas. Acrylic deixa o papel de parede aparecer com a extensão companheira. OLED pinta preto.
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
// DWM system-backdrop values. Mica/Tabbed are internal only (intercepting/
// restoring Edge's own requests); selectable themes are Acrylic and OLED.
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
constexpr wchar_t kPropBrowserFrame[] = L"WH.EdgeAcrylic.BrowserFrame";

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
std::atomic<bool> g_timerGate{true};  // cleared during timer teardown (item 2)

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
ptrdiff_t g_metaOff = 0, g_bgOff = 0, g_bgPtOff = 0, g_parentOff = 0, g_rwhvBgOff = 0;
// Layout values derived from resolved code at runtime (item 1); 0 = not
// confirmed, dependent feature disabled.
ptrdiff_t g_canvasOff = 0, g_tabOff = 0, g_tabViewOff = 0, g_viewWOff = 0, g_viewHOff = 0;
int g_drawColorSlot = -1, g_tabActiveSlot = -1;
// Runtime-confirmed layout probe. Only set after strict sanity checks
// on live objects; candidate offsets are never assumed blindly.
std::atomic<bool> g_probeLayout{false};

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
    ptrdiff_t metaOff = 0, bgOff = 0, bgPtOff = 0, parentOff = 0, rwhvBgOff = 0;
    ptrdiff_t canvasOff = 0, tabOff = 0, tabViewOff = 0, viewWOff = 0, viewHOff = 0;
    int drawColorSlot = -1, tabActiveSlot = -1;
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

// Writes need more than readability: a moved pointer can land in read-only
// memory (e.g. .rdata) and fault on write. Check the page protection allows
// writing before touching layout-derived fields (item 1).
bool IsCommittedWritable(const void* ptr, size_t bytes) {
    if (!ptr || reinterpret_cast<uintptr_t>(ptr) <= 0x10000) return false;
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(ptr, &mbi, sizeof(mbi)) != sizeof(mbi)) return false;
    if (mbi.State != MEM_COMMIT) return false;
    if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
    constexpr DWORD kWritable = PAGE_READWRITE | PAGE_WRITECOPY |
                                PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
    if (!(mbi.Protect & kWritable)) return false;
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
UINT EffectiveDwm() { return IsOled() ? kBackdropNone : kBackdropAcrylic; }

void LoadSettings() {
    auto strSet = [](PCWSTR name) {
        PCWSTR v = Wh_GetStringSetting(name);
        std::wstring s = v ? v : L"";
        if (v) Wh_FreeStringSetting(v);
        return s;
    };
    const auto bg = strSet(L"backdrop");
    // Only Acrylic/OLED are selectable; legacy saved "mica"/"tabbed" values fall back to Acrylic.
    g_backdrop.store(bg == L"oled" ? kBackdropOled : kBackdropAcrylic, std::memory_order_relaxed);
    const auto wb = strSet(L"webPageBackdrop");
    g_webBg.store(wb == L"oled" ? kWebOled : wb == L"acrylic" ? kWebAcrylic : kWebDefault, std::memory_order_relaxed);
    const auto gr = strSet(L"infinityGradient");
    g_grad.store(gr == L"off" ? kGradOff : gr == L"ocean" || gr == L"aurora" ? kGradOcean : gr == L"sunset" ? kGradSunset : gr == L"emerald" ? kGradEmerald : gr == L"golden" ? kGradGolden : gr == L"arctic" || gr == L"ice" ? kGradArctic : kGradInfinity, std::memory_order_relaxed);
    const auto sp = strSet(L"gradientAnimSpeed");
    const bool hoverOnly = sp == L"hover";
    g_animHoverOnly.store(hoverOnly, std::memory_order_relaxed);
    g_animMs.store(sp == L"off" ? 0u : sp == L"smooth" ? 6000u : sp == L"fast" ? 1800u : 3500u, std::memory_order_relaxed);
    if (!hoverOnly) { g_hoverTab.store(false, std::memory_order_relaxed); g_hoverUrl.store(false, std::memory_order_relaxed); }

    // Theme alone decides the active tab & address bar: Acrylic = acrylic
    // glass, OLED = pure black. (The former separate toggle was removed:
    // it no longer changed anything once the theme owned this choice.)
    g_oledActive.store(IsOled(), std::memory_order_relaxed);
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

// A vtable slot is only trusted when it points at the exact start of a
// function in msedge.dll, not merely somewhere inside .text (item 1).
bool IsFuncStart(HMODULE mod, uintptr_t addr) {
    if (!mod || !addr) return false;
    DWORD64 base = 0;
    PRUNTIME_FUNCTION rf = RtlLookupFunctionEntry(addr, &base, nullptr);
    return rf && base == reinterpret_cast<DWORD64>(mod) &&
           base + rf->BeginAddress == addr;
}

// A vtable entry is callable only when it is an exact function start in
// msedge.dll, a leaf function start (no unwind entry, but int3-padded
// alignment before it), or a thunk/adjustor whose final target is one.
// The ORIGINAL entry is returned, never the thunk target: adjustor thunks
// (add rcx, imm8; jmp target) fix up `this` for multiple inheritance, and
// calling the target directly breaks that adjustment. Anything else is
// rejected and the dependent feature is skipped.
uintptr_t ResolveCallable(HMODULE mod, uintptr_t addr) {
    if (!mod || !addr) return 0;
    uintptr_t cur = addr;
    for (int depth = 0; depth < 4; ++depth) {
        if (IsFuncStart(mod, cur)) return addr;
        const auto* b = reinterpret_cast<const BYTE*>(cur);
        if (!IsCommittedReadable(b, 16)) return 0;
        // Leaf function without unwind info: starts right after int3
        // padding and is not inside another function's unwind range
        // unless that range begins exactly here (checked above).
        DWORD64 base = 0;
        PRUNTIME_FUNCTION rf = RtlLookupFunctionEntry(cur, &base, nullptr);
        const bool insideOther = rf && base == reinterpret_cast<DWORD64>(mod) &&
                                 base + rf->BeginAddress != cur &&
                                 cur < base + rf->EndAddress;
        if (!insideOther && cur > reinterpret_cast<uintptr_t>(mod) &&
            IsCommittedReadable(b - 1, 1) && b[-1] == 0xCC)
            return addr;
        uintptr_t target = 0;
        size_t at = 0;
        // Adjustor thunk: add/sub rcx, imm8 (48 83 C1/E9 xx) before jmp.
        if (b[0] == 0x48 && b[1] == 0x83 && (b[2] == 0xC1 || b[2] == 0xE9)) at = 4;
        const BYTE* q = b + at;
        if (q[0] == 0xE9) {  // jmp rel32
            int32_t rel = 0; std::memcpy(&rel, q + 1, 4);
            target = cur + at + 5 + static_cast<intptr_t>(rel);
        } else if (q[0] == 0xEB) {  // jmp rel8
            target = cur + at + 2 + static_cast<int8_t>(q[1]);
        } else if (q[0] == 0xFF && q[1] == 0x25) {  // jmp [rip+disp32]
            int32_t disp = 0; std::memcpy(&disp, q + 2, 4);
            const auto* slot = reinterpret_cast<const uintptr_t*>(cur + at + 6 + static_cast<intptr_t>(disp));
            if (!IsCommittedReadable(slot, sizeof(uintptr_t))) return 0;
            target = *slot;
        } else if ((q[0] == 0x48 || q[0] == 0x49) && q[1] >= 0xB8 && q[1] <= 0xBF &&
                   q[10] == 0xFF && q[11] >= 0xE0 && q[11] <= 0xE7) {
            std::memcpy(&target, q + 2, 8);  // mov reg, imm64; jmp reg
        } else {
            return 0;
        }
        if (!target || target == cur) return 0;
        cur = target;
    }
    return IsFuncStart(mod, cur) ? addr : 0;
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
        struct DcCand { void* fn; int32_t canvasDisp; int32_t slotDisp; };
        std::vector<DcCand> dcCands;
        const BYTE* cur = text.start;
        const BYTE* end = text.start + (text.size > 48 ? text.size - 48 : 0);
        while (cur < end) {
            // mov rcx, [rcx+disp32] -- gfx::Canvas -> cc::PaintCanvas member.
            // The displacement is read from the instruction, not assumed.
            const BYTE* p = FindBytes(cur, static_cast<size_t>(end - cur), "\x48\x8B\xB9", 3);
            if (!p) break;
            cur = p + 1;
            int32_t canvasDisp = 0;
            std::memcpy(&canvasDisp, p + 3, 4);
            if (canvasDisp < 0x40 || canvasDisp > 0x200 || (canvasDisp & 7)) continue;
            // mov rax, [rdi]; mov rax, [rax+disp32] -- PaintCanvas vtable slot
            // for drawColor; derive the slot index from the displacement.
            const BYTE* vtLoad = FindBytes(p, 40, "\x48\x8B\x07\x48\x8B\x80", 6);
            if (vtLoad && FindBytes(p, 40, "\x41\x89\xF0", 3)) {
                int32_t slotDisp = 0;
                std::memcpy(&slotDisp, vtLoad + 6, 4);
                if (slotDisp < 0 || slotDisp > 0x200 || (slotDisp & 7)) continue;
                FuncSpan sp{};
                if (GetFuncSpan(mod, p, &sp)) {
                    void* fn = const_cast<BYTE*>(sp.start);
                    bool seen = false;
                    for (const auto& c : dcCands) if (c.fn == fn) seen = true;
                    if (!seen) dcCands.push_back({fn, canvasDisp, slotDisp});
                }
            }
        }
        // The generic pattern can match other Canvas methods; ambiguity must
        // not kill DrawColor (the toolbar/frame clearing depends on it).
        // Prefer a unique candidate; if several, fall back to the unique
        // candidate with the layout this mod was built/tested against
        // (canvas +0xC0, slot disp 0xB8), still read from its instructions.
        const DcCand* pick = nullptr;
        if (dcCands.size() == 1) {
            pick = &dcCands[0];
        } else {
            const DcCand* known = nullptr;
            int knownCount = 0;
            for (const auto& c : dcCands)
                if (c.canvasDisp == 0xC0 && c.slotDisp == 0xB8) { known = &c; ++knownCount; }
            if (knownCount == 1) pick = known;
        }
        if (!pick) {
            // Wider second pass: the vtable load/call encoding
            // varies by build (mov reg,[reg] + call [reg+disp32], other
            // destination registers). Re-scan the same Canvas-member
            // loads and derive the slot from any disp32 vtable call in
            // the following bytes, still requiring the SkColor argument
            // move (41 89 F0) that marks DrawColor.
            dcCands.clear();
            cur = text.start;
            while (cur < end) {
                const BYTE* q = FindBytes(cur, static_cast<size_t>(end - cur), "\x48\x8B\xB9", 3);
                if (!q) break;
                cur = q + 1;
                int32_t canvasDisp = 0;
                std::memcpy(&canvasDisp, q + 3, 4);
                if (canvasDisp < 0x40 || canvasDisp > 0x200 || (canvasDisp & 7)) continue;
                if (!FindBytes(q, 64, "\x41\x89\xF0", 3)) continue;
                int32_t slotDisp = -1;
                for (size_t i = 0; i + 6 <= 64 && slotDisp < 0; ++i) {
                    const BYTE* b = q + i;
                    if (b[0] == 0xFF && b[1] == 0x90) {  // call [rax+disp32]
                        std::memcpy(&slotDisp, b + 2, 4);
                    } else if (b[0] == 0x48 && b[1] == 0x8B && (b[2] & 0xC7) == 0x80) {
                        std::memcpy(&slotDisp, b + 3, 4);  // mov reg,[reg+disp32]
                    }
                    if (slotDisp < 0 || slotDisp > 0x200 || (slotDisp & 7)) slotDisp = -1;
                }
                if (slotDisp < 0) continue;
                FuncSpan sp{};
                if (GetFuncSpan(mod, q, &sp)) {
                    void* fn = const_cast<BYTE*>(sp.start);
                    bool seen = false;
                    for (const auto& c : dcCands) if (c.fn == fn) seen = true;
                    if (!seen) dcCands.push_back({fn, canvasDisp, slotDisp});
                }
            }
            if (dcCands.size() == 1) {
                pick = &dcCands[0];
            } else {
                const DcCand* known = nullptr;
                int knownCount = 0;
                for (const auto& c : dcCands)
                    if (c.canvasDisp == 0xC0 && c.slotDisp == 0xB8) { known = &c; ++knownCount; }
                if (knownCount == 1) pick = known;
            }
        }
        if (pick) {
            out->drawColor = pick->fn;
            out->canvasOff = pick->canvasDisp;
            out->drawColorSlot = pick->slotDisp / 8;
        } else { out->canvasOff = 0; out->drawColorSlot = -1; }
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
    // Background -> paint-object member (+0x10), used only to recolor the
    // location bar: accepted only when OnPaintBackground's own code loads
    // a pointer from [reg+0x10]; otherwise that recolor path is skipped
    // and the bar falls through to the drawColor clear/black paint.
    if (out->bgPaint) {
        FuncSpan bgSpan{};
        if (GetFuncSpan(mod, static_cast<const BYTE*>(out->bgPaint), &bgSpan)) {
            for (size_t i = 0; i + 4 <= bgSpan.size && !out->bgPtOff; ++i) {
                const BYTE* q = bgSpan.start + i;
                const bool rex = q[0] >= 0x48 && q[0] <= 0x4F;
                if (rex && q[1] == 0x8B && (q[2] & 0xC7) == 0x40 && q[3] == 0x10)
                    out->bgPtOff = 0x10;  // mov reg, [reg+0x10]
                if (rex && i + 7 <= bgSpan.size && q[1] == 0x8B &&
                    (q[2] & 0xC7) == 0x80) {
                    int32_t d = 0; std::memcpy(&d, q + 3, 4);
                    if (d == 0x10) out->bgPtOff = 0x10;  // disp32 form
                }
            }
        }
    }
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
            if (hits.size() == 1) {
                out->tabDtor = hits[0].dtor; out->tabBg = hits[0].bg; out->paintTab = hits[0].paint;
                // Item 1: confirm the TabStyle -> Tab member offset and the
                // Tab::IsActive vtable slot from PaintTab's own code instead
                // of assuming +0x10 / slot 5. PaintTab loads the tab pointer
                // from [rcx+disp8] and calls [rax+disp8] on its vtable; only
                // a unique, plausible pair is accepted.
                FuncSpan pt{};
                if (GetFuncSpan(mod, static_cast<const BYTE*>(out->paintTab), &pt)) {
                    std::vector<ptrdiff_t> tabOffs;
                    std::vector<int> activeSlots;
                    for (size_t i = 0; i + 4 <= pt.size; ++i) {
                        // mov reg, [rcx+disp8]  (48 8B 41/49/51/59/61/69/71/79 xx)
                        if (pt.start[i] == 0x48 && pt.start[i + 1] == 0x8B &&
                            (pt.start[i + 2] & 0xC7) == 0x41) {
                            const int8_t d = static_cast<int8_t>(pt.start[i + 3]);
                            if (d >= 8 && d <= 0x40 && (d & 7) == 0 &&
                                std::find(tabOffs.begin(), tabOffs.end(), d) == tabOffs.end())
                                tabOffs.push_back(d);
                        }
                        // Virtual call on the tab vtable, every encoding
                        // MSVC emits (accepting only the disp8 form
                        // missed the real build, which uses disp32):
                        //   call [reg+disp8]   FF 50 xx
                        //   call [reg+disp32]  FF 90 xx xx xx xx
                        //   mov reg,[reg+disp8/disp32] ... call reg
                        if (pt.start[i] == 0xFF && (pt.start[i + 1] & 0xF8) == 0x50) {
                            const int8_t d = static_cast<int8_t>(pt.start[i + 2]);
                            if (d >= 0 && d <= 0x60 && (d & 7) == 0 &&
                                std::find(activeSlots.begin(), activeSlots.end(), d / 8) == activeSlots.end())
                                activeSlots.push_back(d / 8);
                        }
                        if (i + 6 <= pt.size && pt.start[i] == 0xFF &&
                            (pt.start[i + 1] & 0xF8) == 0x90) {
                            int32_t d = 0; std::memcpy(&d, pt.start + i + 2, 4);
                            if (d >= 0 && d <= 0x60 && (d & 7) == 0 &&
                                std::find(activeSlots.begin(), activeSlots.end(), d / 8) == activeSlots.end())
                                activeSlots.push_back(d / 8);
                        }
                        {
                            // mov reg, [reg+disp] (REX 8B, disp8/disp32,
                            // optional SIB) followed shortly by call reg.
                            size_t at = (pt.start[i] >= 0x48 && pt.start[i] <= 0x4F) ? 1 : 0;
                            if (i + at + 3 <= pt.size && pt.start[i + at] == 0x8B) {
                                const BYTE modrm = pt.start[i + at + 1];
                                int32_t d = -1; size_t insnEnd = 0;
                                if ((modrm & 0xC7) == 0x40) {
                                    d = static_cast<int8_t>(pt.start[i + at + 2]);
                                    insnEnd = i + at + 3;
                                } else if ((modrm & 0xC7) == 0x44 && i + at + 4 <= pt.size) {
                                    d = static_cast<int8_t>(pt.start[i + at + 3]);  // SIB
                                    insnEnd = i + at + 4;
                                } else if ((modrm & 0xC7) == 0x80 && i + at + 6 <= pt.size) {
                                    std::memcpy(&d, pt.start + i + at + 2, 4);
                                    insnEnd = i + at + 6;
                                } else if ((modrm & 0xC7) == 0x84 && i + at + 7 <= pt.size) {
                                    std::memcpy(&d, pt.start + i + at + 3, 4);  // SIB
                                    insnEnd = i + at + 7;
                                }
                                if (d >= 0 && d <= 0x60 && (d & 7) == 0 && insnEnd) {
                                    for (size_t j = insnEnd; j + 2 <= pt.size && j < insnEnd + 16; ++j) {
                                        if (pt.start[j] == 0xFF &&
                                            (pt.start[j + 1] & 0xF8) == 0xD0) {  // call reg
                                            if (std::find(activeSlots.begin(), activeSlots.end(), d / 8) == activeSlots.end())
                                                activeSlots.push_back(d / 8);
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    // The known layout (tab at +0x10, IsActive at slot 5) is
                    // accepted only when PaintTab's code actually contains
                    // both accesses; otherwise the border/animation hooks
                    // that need them stay off.
                    if (std::find(tabOffs.begin(), tabOffs.end(), 0x10) != tabOffs.end())
                        out->tabOff = 0x10;
                    if (std::find(activeSlots.begin(), activeSlots.end(), 5) != activeSlots.end())
                        out->tabActiveSlot = 5;
                    // View size offsets (+0x1D0/+0x1D4) and Tab -> View
                    // base (+0x18): confirm the accesses exist in the
                    // resolved tab/paint code. The scan accepts every
                    // encoding the compiler emits for these members --
                    // REX-prefixed loads, disp8 and disp32 forms, cmp/test
                    // against the size fields, lea/add materializing the
                    // View subobject -- across PaintTab, GetTabBackground
                    // Color, OnPaintBackground and OnPaintBorder. A value
                    // is only accepted when its access is found; narrow
                    // patterns missed the real encodings and both borders
                    // vanished (observed 2026-12-30).
                    auto hasDispAccess = [](const FuncSpan& sp, int32_t disp, bool ptrMember) {
                        // Every encoding MSVC emits for a member access:
                        // REX/no-REX, disp8/disp32, optional SIB byte,
                        // load/store/lea/cmp/test/add/sub/xor, and SSE
                        // whole-struct loads (movups/movdqa/movaps/movdqu
                        // of the 16-byte gfx::Rect). A narrower scan left
                        // viewW/viewH unconfirmed: the size fields are reached
                        // through the bounds Rect base and SSE/SIB forms,
                        // not plain disp32 loads in these functions.
                        auto opOk = [](BYTE op) {
                            return op == 0x8B || op == 0x89 || op == 0x8D ||
                                   op == 0x3B || op == 0x39 || op == 0x85 ||
                                   op == 0x84 || op == 0x83 || op == 0x81 ||
                                   op == 0xC7 || op == 0x01 || op == 0x29 ||
                                   op == 0x31 || op == 0x2B || op == 0x03;
                        };
                        for (size_t i = 0; i + 4 <= sp.size; ++i) {
                            const BYTE* q = sp.start + i;
                            size_t at = (q[0] >= 0x40 && q[0] <= 0x4F) ? 1 : 0;
                            // SSE: [66/F2/F3] 0F 10/6F/28 modrm disp
                            {
                                size_t k = i;
                                if (q[0] == 0x66 || q[0] == 0xF2 || q[0] == 0xF3) ++k;
                                if (k + 3 < sp.size && sp.start[k] == 0x0F &&
                                    (sp.start[k + 1] == 0x10 || sp.start[k + 1] == 0x6F ||
                                     sp.start[k + 1] == 0x28)) {
                                    const BYTE modrm = sp.start[k + 2];
                                    if ((modrm & 0xC7) == 0x40 &&
                                        static_cast<int8_t>(sp.start[k + 3]) == disp)
                                        return true;
                                    if ((modrm & 0xC7) == 0x44 && k + 4 < sp.size &&
                                        static_cast<int8_t>(sp.start[k + 4]) == disp)
                                        return true;  // SIB
                                    if ((modrm & 0xC7) == 0x80 && k + 7 <= sp.size) {
                                        int32_t d = 0; std::memcpy(&d, sp.start + k + 3, 4);
                                        if (d == disp) return true;
                                    }
                                    if ((modrm & 0xC7) == 0x84 && k + 8 <= sp.size) {
                                        int32_t d = 0; std::memcpy(&d, sp.start + k + 4, 4);
                                        if (d == disp) return true;  // SIB
                                    }
                                }
                            }
                            if (i + at + 3 > sp.size) continue;
                            const BYTE op = q[at], modrm = q[at + 1];
                            if (!opOk(op)) {
                                // fall through to ptrMember add check below
                            } else {
                                if ((modrm & 0xC7) == 0x40 &&  // [reg+disp8]
                                    static_cast<int8_t>(q[at + 2]) == disp)
                                    return true;
                                if ((modrm & 0xC7) == 0x44 && i + at + 4 <= sp.size &&
                                    static_cast<int8_t>(q[at + 3]) == disp)
                                    return true;  // [reg+SIB+disp8]
                                if (i + at + 6 <= sp.size && (modrm & 0xC7) == 0x80) {
                                    int32_t d = 0; std::memcpy(&d, q + at + 2, 4);
                                    if (d == disp) return true;
                                }
                                if (i + at + 7 <= sp.size && (modrm & 0xC7) == 0x84) {
                                    int32_t d = 0; std::memcpy(&d, q + at + 3, 4);
                                    if (d == disp) return true;  // [reg+SIB+disp32]
                                }
                            }
                            if (ptrMember && q[0] >= 0x48 && q[0] <= 0x4F &&
                                q[1] == 0x83 && (q[2] & 0xF8) == 0xC0 &&
                                static_cast<int8_t>(q[3]) == disp)
                                return true;  // add reg, 0x18
                        }
                        return false;
                    };
                    // Scan every resolved view/paint function, not only
                    // the tab ones: bounds accesses live in whichever
                    // of them the compiler inlined GetBounds/width().
                    FuncSpan spans[8] = {pt, {}, {}, {}, {}, {}, {}, {}};
                    if (out->tabBg) GetFuncSpan(mod, static_cast<const BYTE*>(out->tabBg), &spans[1]);
                    if (out->bgPaint) GetFuncSpan(mod, static_cast<const BYTE*>(out->bgPaint), &spans[2]);
                    if (onPaintBorder) GetFuncSpan(mod, static_cast<const BYTE*>(onPaintBorder), &spans[3]);
                    if (out->framePaint) GetFuncSpan(mod, static_cast<const BYTE*>(out->framePaint), &spans[4]);
                    if (out->schedPaint) GetFuncSpan(mod, static_cast<const BYTE*>(out->schedPaint), &spans[5]);
                    if (out->trans) GetFuncSpan(mod, static_cast<const BYTE*>(out->trans), &spans[6]);
                    if (out->tabDtor) GetFuncSpan(mod, static_cast<const BYTE*>(out->tabDtor), &spans[7]);
                    // Also scan direct callees (E8) of the resolved
                    // spans -- width()/IsActive are often out-of-line helpers,
                    // so the confirming accesses live one call away.
                    std::vector<FuncSpan> allSpans(spans, spans + 8);
                    for (size_t si = 0; si < 8 && allSpans.size() < 160; ++si) {
                        const FuncSpan& sp = spans[si];
                        if (!sp.start) continue;
                        for (size_t i = 0; i + 5 <= sp.size && allSpans.size() < 160; ++i) {
                            if (sp.start[i] != 0xE8) continue;
                            int32_t rel = 0; std::memcpy(&rel, sp.start + i + 1, 4);
                            const uintptr_t t = reinterpret_cast<uintptr_t>(sp.start + i + 5) + rel;
                            FuncSpan cs{};
                            if (inText(t) && GetFuncSpan(mod, reinterpret_cast<const BYTE*>(t), &cs) &&
                                reinterpret_cast<uintptr_t>(cs.start) == t && cs.size >= 16 && cs.size <= 8192 &&
                                std::none_of(allSpans.begin(), allSpans.end(),
                                             [&](const FuncSpan& x) { return x.start == cs.start; }))
                                allSpans.push_back(cs);
                        }
                    }
                    bool foundW = false, foundH = false, foundRect = false;
                    for (const FuncSpan& sp : allSpans) {
                        if (!sp.start) continue;
                        if (hasDispAccess(sp, 0x1D0, false)) foundW = true;
                        if (hasDispAccess(sp, 0x1D4, false)) foundH = true;
                        // gfx::Rect bounds_ base: x=+0, y=+4, width=+8,
                        // height=+12. Confirming the Rect base access
                        // (lea/movups of the whole rect) confirms the
                        // width/height members at base+8/base+12.
                        if (hasDispAccess(sp, 0x1C8, false)) foundRect = true;
                        if (hasDispAccess(sp, 0x18, true)) out->tabViewOff = 0x18;
                    }
                    // Accept only as a confirmed pair: direct width+
                    // height accesses, or the bounds Rect base. A lone
                    // 0x1D0 access could be another struct's field.
                    if ((foundW && foundH) || foundRect) {
                        out->viewWOff = 0x1D0;
                        out->viewHOff = 0x1D4;
                    }
                    // The IsActive call may live in a callee too.
                    if (out->tabActiveSlot < 0) {
                        for (const FuncSpan& sp : allSpans) {
                            if (!sp.start) continue;
                            for (size_t i = 0; i + 6 <= sp.size; ++i) {
                                if (sp.start[i] == 0xFF && (sp.start[i + 1] & 0xF8) == 0x50 &&
                                    static_cast<int8_t>(sp.start[i + 2]) == 0x28) { out->tabActiveSlot = 5; break; }
                                if (sp.start[i] == 0xFF && (sp.start[i + 1] & 0xF8) == 0x90) {
                                    int32_t d = 0; std::memcpy(&d, sp.start + i + 2, 4);
                                    if (d == 0x28) { out->tabActiveSlot = 5; break; }
                                }
                            }
                            if (out->tabActiveSlot >= 0) break;
                        }
                    }
                }
            }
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
    Wh_Log(L"[EdgeInfinity] layout canvas=0x%zx drawSlot=%d tab=0x%zx activeSlot=%d tabView=0x%zx viewW=0x%zx viewH=0x%zx bgPt=0x%zx",
           static_cast<size_t>(out->canvasOff), out->drawColorSlot,
           static_cast<size_t>(out->tabOff), out->tabActiveSlot,
           static_cast<size_t>(out->tabViewOff), static_cast<size_t>(out->viewWOff),
           static_cast<size_t>(out->viewHOff), static_cast<size_t>(out->bgPtOff));
    return true;
}


bool LayoutDerived() {
    return g_tabOff > 0 && g_tabActiveSlot >= 0 && g_tabViewOff > 0 &&
           g_viewWOff > 0 && g_viewHOff > 0;
}
// Effective offsets: derived values win; candidate offsets are used
// only after the runtime probe confirmed them on live objects.
ptrdiff_t EffTabOff() { return g_tabOff > 0 ? g_tabOff : (g_probeLayout.load(std::memory_order_relaxed) ? 0x10 : 0); }
int EffActiveSlot() { return g_tabActiveSlot >= 0 ? g_tabActiveSlot : (g_probeLayout.load(std::memory_order_relaxed) ? 5 : -1); }
ptrdiff_t EffTabViewOff() { return g_tabViewOff > 0 ? g_tabViewOff : (g_probeLayout.load(std::memory_order_relaxed) ? 0x18 : 0); }
ptrdiff_t EffViewWOff() { return g_viewWOff > 0 ? g_viewWOff : (g_probeLayout.load(std::memory_order_relaxed) ? 0x1D0 : 0); }
ptrdiff_t EffViewHOff() { return g_viewHOff > 0 ? g_viewHOff : (g_probeLayout.load(std::memory_order_relaxed) ? 0x1D4 : 0); }

std::string_view ViewClass(const void* view) {
    if (!view || g_metaOff <= 0) return {};
    const auto* mp = reinterpret_cast<const BYTE*>(view) + g_metaOff;
    uintptr_t vt = 0;
    if (!SafeRead(mp, 0, &vt)) return {};
    if (vt < g_rdataBeg || vt + 40 > g_rdataEnd) return {};
    // Metadata getter (vtable slot 4): must resolve to an exact function
    // start, following a simple thunk when present. A plain IsFuncStart
    // gate rejected the thunked getter and emptied every view class name
    // (toolbar left on native grey paint, observed 2026-12-30); a .text
    // range check alone accepted mid-function pointers. ResolveCallable
    // is the middle ground, and the string view below is still validated.
    const uintptr_t fn = ResolveCallable(g_edgeMod, reinterpret_cast<const uintptr_t*>(vt)[4]);
    if (!fn) return {};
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
    // Item 1: only draw when the PaintCanvas member offset and drawColor
    // slot were derived from DrawColor's code at resolution time.
    if (!canvas || preset == kGradOff || w < 16.0f || h < 10.0f) return;
    if (!g_drawColor) return;
    // Derived layout preferred; candidate values (canvas+0xC0, drawColor
    // slot 23) are used only after the live-object sanity checks below
    // (vtable in .rdata, every entry inside .text). Requiring exact
    // function starts here dropped the border on adjustor-thunk entries,
    // which must be called through the vtable entry itself.
    const ptrdiff_t canvasOff = g_canvasOff > 0 ? g_canvasOff : 0xC0;
    const int drawSlot = g_drawColorSlot >= 0 ? g_drawColorSlot : 23;
    void* sk = nullptr;
    if (!SafeRead(canvas, canvasOff, &sk) || !sk) return;
    uintptr_t vtA = 0;
    if (!SafeRead(sk, 0, &vtA)) return;
    const size_t vtBytes = static_cast<size_t>(std::max(drawSlot, 18) + 1) * sizeof(uintptr_t);
    if (vtA < g_rdataBeg || vtA + vtBytes > g_rdataEnd) return;
    const auto* vt = reinterpret_cast<const uintptr_t*>(vtA);
    // Direct vtable entries: calling through the entry keeps any
    // multiple-inheritance this-adjustment in its thunk; resolving to
    // the thunk target loses it. Entries must lie inside .text, so a
    // shifted vtable after an Edge update fails closed here.
    if (vt[4] < g_textBeg || vt[4] >= g_textEnd || vt[10] < g_textBeg || vt[10] >= g_textEnd ||
        vt[18] < g_textBeg || vt[18] >= g_textEnd || vt[drawSlot] < g_textBeg || vt[drawSlot] >= g_textEnd)
        return;
    const uintptr_t saveFn = vt[4];
    const uintptr_t restFn = vt[10];
    const uintptr_t clipFn = vt[18];
    const uintptr_t drawFn = vt[drawSlot];

    const auto fnSave = reinterpret_cast<int (*)(void*)>(saveFn);
    const auto fnRest = reinterpret_cast<void (*)(void*)>(restFn);
    const auto fnClip = reinterpret_cast<void (*)(void*, const SkRectF*, int, bool)>(clipFn);
    const auto fnDraw = reinterpret_cast<void (*)(void*, const SkColor4f*, int)>(drawFn);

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
    // Uniform stroke end to end: segments only overlap by a fraction of
    // their own length (enough to hide anti-aliased clip seams) and never
    // extend past the straight run into the arcs, so no corner or end
    // gets a thicker double-painted patch (feedback 2026-12-30).
    if (sw > 1.0f) {
        const int kN = std::clamp(static_cast<int>(std::ceil(sw / 2.0f)), 96, 720);
        const float dx = sw / static_cast<float>(kN);
        const float overlap = std::min(0.5f, dx * 0.25f);
        for (int i = 0; i < kN; ++i) {
            const float mid = (i + 0.5f) * dx;
            const float lx = x + r + i * dx;
            const float rx = std::min(lx + dx + overlap, x + r + sw);
            box(lx, y, rx, y + stroke, mid / perim);
            box(lx, y + h - stroke, rx, y + h, (sw + 2.0f * arcLen + sh + (sw - mid)) / perim);
        }
    }
    if (sh > 0.5f) {
        const int kV = std::clamp(static_cast<int>(std::ceil(sh / 2.0f)), 16, 96);
        const float dyV = sh / static_cast<float>(kV);
        const float overlap = std::min(0.5f, dyV * 0.25f);
        for (int i = 0; i < kV; ++i) {
            const float mid = (i + 0.5f) * dyV;
            const float ly = y + r + i * dyV;
            const float ry = std::min(ly + dyV + overlap, y + r + sh);
            box(x + w - stroke, ly, x + w, ry, (sw + arcLen + mid) / perim);
            box(x, ly, x + stroke, ry, (2.0f * sw + 3.0f * arcLen + sh + (sh - mid)) / perim);
        }
    }

    const int steps = std::clamp(static_cast<int>(std::ceil(r * 6.0f)), 24, 144);
    const float stepH = r / static_cast<float>(steps);
    const float inR = std::max(0.0f, r - stroke);
    for (int i = 0; i < steps; ++i) {
        const float py = (i + 0.5f) * stepH;
        const float dy = r - py;
        const float oDx = r - std::sqrt(std::max(0.0f, r * r - dy * dy));
        const float iDx = (dy < inR) ? (r - std::sqrt(std::max(0.0f, inR * inR - dy * dy))) : r;
        // Exact ring slice: outer arc edge to inner arc edge, nothing
        // added. Forcing a minimum span or padding it made the corners
        // visibly thicker than the straight runs.
        const float span = std::max(0.0f, iDx - oDx);
        const float frac = py / r;
        const float yt0 = y + i * stepH;
        const float yt1 = std::min(yt0 + stepH * 1.5f, y + r);
        const float yb1 = y + h - i * stepH;
        const float yb0 = std::max(yb1 - stepH * 1.5f, y + h - r);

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
    if (!g_active.load(std::memory_order_acquire) || !g_animMs.load(std::memory_order_relaxed) ||
        g_grad.load(std::memory_order_relaxed) == kGradOff || !g_schedPaint || g_parentOff <= 0) {
        KillTimer(hwnd, id);
        g_timerHwnds.erase(hwnd);
        g_timerInterval.erase(hwnd);
        return;
    }
    if (!IsWindow(hwnd) || !IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return;
    }
    // Item 4: in Always modes, don't repaint at animation rate while the
    // window is not in the foreground.
    if (!g_animHoverOnly.load(std::memory_order_relaxed) &&
        GetForegroundWindow() != hwnd) {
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
            // Item 2: never re-arm after teardown began.
            if (!g_active.load(std::memory_order_acquire) ||
                !g_timerGate.load(std::memory_order_acquire)) {
                KillTimer(hwnd, id);
                g_timerHwnds.erase(hwnd);
                g_timerInterval.erase(hwnd);
                return;
            }
            if (SetTimer(hwnd, kAnimTimerId, wantMs, GalaxyTimerProc))
                g_timerInterval[hwnd] = wantMs;
        }
        if (!paintTab && !paintUrl) {
            return;
        }
    }

    std::vector<const void*> drop;
    std::vector<void*> bvs;
    for (const void* ts : g_activeTabs) {
        const void* tab = nullptr;
        if (ts && EffTabOff() > 0) SafeRead(ts, EffTabOff(), &tab);
        uintptr_t vt = 0;
        if (tab) SafeRead(tab, 0, &vt);
        if (!tab || vt < g_rdataBeg || vt + 48 > g_rdataEnd) { drop.push_back(ts); continue; }
        if (EffActiveSlot() < 0) { drop.push_back(ts); continue; }
        const uintptr_t fn = ResolveCallable(g_edgeMod, reinterpret_cast<const uintptr_t*>(vt)[EffActiveSlot()]);
        if (!fn || !reinterpret_cast<bool (*)(const void*)>(fn)(tab)) { drop.push_back(ts); continue; }

        if (EffTabViewOff() <= 0) { drop.push_back(ts); continue; }
        auto* tv = reinterpret_cast<BYTE*>(const_cast<void*>(tab)) + EffTabViewOff();
        if (paintTab) {
            int tw = 0, th = 0;
            if (EffViewWOff() > 0) SafeRead(tv, EffViewWOff(), &tw);
            if (EffViewHOff() > 0) SafeRead(tv, EffViewHOff(), &th);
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
        if (EffViewWOff() > 0) SafeRead(bv, EffViewWOff(), &bw);
        if (EffViewHOff() > 0) SafeRead(bv, EffViewHOff(), &bh);
        if (bw >= 200 && bw <= 8000 && bh >= 100 && bh <= 5000) {
            const NativeRectI strip{0, 36, bw, std::min(bh - 36, 72)};
            g_schedPaint(bv, &strip);
        }
    }
}

void AttachAnimTimerIfNeeded(HWND hwnd) {
    // Item 2: UI thread only (enforced below), and never after teardown.
    if (!hwnd || !g_active.load(std::memory_order_acquire) ||
        !g_timerGate.load(std::memory_order_acquire) ||
        !g_animMs.load(std::memory_order_relaxed) || g_grad.load(std::memory_order_relaxed) == kGradOff ||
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

// Item 2: timers and their containers live only on each window's UI thread.
// Teardown therefore runs on that thread via RunFromWindowThread: it is
// synchronous, cannot race a GalaxyTimerProc or paint hook on the same
// thread, and every later hook on that thread sees g_active/g_timerGate
// cleared, so nothing can re-arm a timer into the unloaded mod. No WM_NULL
// round-trip with a timeout and no g_inTimer spin.
using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc, void* procParam) {
    static const UINT kMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
    struct Param { RunFromWindowThreadProc_t proc; void* procParam; };
    const DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) return false;
    if (tid == GetCurrentThreadId()) { proc(procParam); return true; }
    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const auto* cwp = reinterpret_cast<const CWPSTRUCT*>(lParam);
                if (cwp->message == kMsg) {
                    auto* param = reinterpret_cast<Param*>(cwp->lParam);
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, tid);
    if (!hook) return false;
    Param param{proc, procParam};
    SendMessageW(hWnd, kMsg, 0, reinterpret_cast<LPARAM>(&param));
    UnhookWindowsHookEx(hook);
    return true;
}

void StopAnimTimers() {
    g_timerGate.store(false, std::memory_order_release);
    // Collect candidate windows without touching the UI-thread containers
    // from here: managed browser frames of this process.
    std::vector<HWND> hwnds;
    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid == GetCurrentProcessId() && GetPropW(w, kPropManaged))
            reinterpret_cast<std::vector<HWND>*>(lp)->push_back(w);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&hwnds));
    for (HWND w : hwnds) {
        if (!IsWindow(w)) continue;
        RunFromWindowThread(w, [](void* p) {
            const HWND hwnd = static_cast<HWND>(p);
            KillTimer(hwnd, kAnimTimerId);
            g_timerHwnds.erase(hwnd);
            g_timerInterval.erase(hwnd);
        }, w);
    }
}

// Defined with the window helpers below; used by the paint hooks (item 3).
bool ShouldStyle(HWND w);
bool IsOwnWin(HWND w);

// Item 3: paint hooks receive views, not HWNDs, and there is no symbol
// resolution here to call views::HWNDForView. Best available mapping: a
// frame paint whose view size matches only an excluded top-level window
// (installed web app / dialog / task manager) on this thread keeps the
// original paint; a size matching a managed browser frame is styled.
// Ambiguous or unmatched sizes fall back to styling only when a managed
// browser frame exists on this thread, preserving the approved look.
enum class PaintWindowKind { kBrowser, kExcluded, kUnknown };
PaintWindowKind ClassifyPaintWindow(int viewW, int viewH) {
    // The size-less query runs in hot paint paths; cache it briefly per
    // thread instead of enumerating windows on every paint.
    thread_local PaintWindowKind cachedKind = PaintWindowKind::kUnknown;
    thread_local ULONGLONG cachedAt = 0;
    if (viewW <= 0 && viewH <= 0 && cachedAt &&
        GetTickCount64() - cachedAt < 500)
        return cachedKind;
    struct Ctx {
        int w, h;
        bool browser = false, excluded = false;
        bool anyBrowser = false, anyExcluded = false;
        HWND foreground = nullptr;
        PaintWindowKind foregroundKind = PaintWindowKind::kUnknown;
    };
    Ctx ctx{viewW, viewH};
    ctx.foreground = GetForegroundWindow();
    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<Ctx*>(lp);
        DWORD pid = 0;
        const DWORD tid = GetWindowThreadProcessId(w, &pid);
        if (pid != GetCurrentProcessId() || tid != GetCurrentThreadId()) return TRUE;
        wchar_t cls[64]{};
        if (GetClassNameW(w, cls, 64) <= 0 || wcscmp(cls, L"Chrome_WidgetWin_1") != 0)
            return TRUE;
        if (GetParent(w)) return TRUE;
        const bool managed = GetPropW(w, kPropManaged) &&
                             GetPropW(w, kPropBrowserFrame);
        const bool excluded = !managed && !ShouldStyle(w);
        if (managed) c->anyBrowser = true;
        if (excluded) c->anyExcluded = true;
        if (w == c->foreground) {
            if (managed) c->foregroundKind = PaintWindowKind::kBrowser;
            else if (excluded) c->foregroundKind = PaintWindowKind::kExcluded;
        }
        if (c->w > 0 && c->h > 0) {
            RECT cr{};
            if (GetClientRect(w, &cr)) {
                // View sizes are in DIPs; the client rect is in physical
                // pixels. Convert with this window's DPI before comparing
                // (the former direct comparison only matched at 100%
                // scaling, so installed web apps were styled at 125%+).
                const UINT dpi = GetDpiForWindow(w);
                const double scale = dpi ? static_cast<double>(dpi) / 96.0 : 1.0;
                const int wantW = static_cast<int>(std::lround(c->w * scale));
                const int wantH = static_cast<int>(std::lround(c->h * scale));
                const int gotW = cr.right - cr.left;
                const int gotH = cr.bottom - cr.top;
                if (std::abs(gotW - wantW) <= 2 && std::abs(gotH - wantH) <= 2) {
                    if (managed) c->browser = true;
                    else if (excluded) c->excluded = true;
                }
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
    PaintWindowKind kind = PaintWindowKind::kUnknown;
    if (ctx.excluded && !ctx.browser) kind = PaintWindowKind::kExcluded;
    else if (ctx.browser && !ctx.excluded) kind = PaintWindowKind::kBrowser;
    else if (ctx.foregroundKind != PaintWindowKind::kUnknown)
        kind = ctx.foregroundKind;  // size-less/ambiguous: the focused window paints
    else if (ctx.anyExcluded && !ctx.anyBrowser) kind = PaintWindowKind::kExcluded;
    else if (ctx.anyBrowser) kind = PaintWindowKind::kBrowser;
    if (viewW <= 0 && viewH <= 0) {
        cachedKind = kind;
        cachedAt = GetTickCount64();
    }
    return kind;
}

// ---------------------------------------------------------------------------
// msedge.dll internal hooks

bool Transparent_Hook(const void* h) {
    if (!g_active.load(std::memory_order_acquire)) return g_origTrans(h);
    // Item 3, safe degradation: only a positively excluded window loses
    // transparent contents. Unknown (e.g. frame not marked yet, other
    // thread) must keep the backdrop working, never turn the frame opaque.
    return ClassifyPaintWindow(0, 0) == PaintWindowKind::kExcluded
               ? g_origTrans(h)
               : true;
}

void FrameOnPaint_Hook(void* v, void* c) {
    if (!g_active.load(std::memory_order_acquire)) { g_origFramePaint(v, c); return; }
    int vw = 0, vh = 0;
    if (v && g_viewWOff > 0) SafeRead(v, g_viewWOff, &vw);
    if (v && g_viewHOff > 0) SafeRead(v, g_viewHOff, &vh);
    if (ClassifyPaintWindow(vw, vh) == PaintWindowKind::kExcluded) {
        g_origFramePaint(v, c);
        return;
    }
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
    // Item 1/3: tabs only exist in browser frames (not web apps/dialogs);
    // border drawing additionally requires the derived canvas layout.
    if (!ts || !canvas || !g_active.load(std::memory_order_acquire) || !g_drawColor) return;
    const UINT preset = g_grad.load(std::memory_order_relaxed);
    if (preset == kGradOff) return;
    // Derived layout wins. If derivation missed a value, confirm the
    // candidate layout on this live object with strict sanity checks
    // before using it:
    // tab pointer with vtable in .rdata, IsActive slot resolving to a real
    // function returning a bool, and a bounds Rect with plausible x/y/w/h.
    // Anything else fails closed: the border is skipped.
    if (!LayoutDerived() && !g_probeLayout.load(std::memory_order_relaxed)) {
        const void* ptab = nullptr;
        uintptr_t pvt = 0;
        int rx = 0, ry = 0, rw = 0, rh = 0;
        const bool ptrOk = SafeRead(ts, 0x10, &ptab) && ptab &&
                           SafeRead(ptab, 0, &pvt) && pvt >= g_rdataBeg && pvt + 48 <= g_rdataEnd;
        bool slotOk = false;
        if (ptrOk) {
            const uintptr_t pfn = reinterpret_cast<const uintptr_t*>(pvt)[5];
            if (pfn >= g_textBeg && pfn < g_textEnd) {
                const unsigned char r = reinterpret_cast<unsigned char (*)(const void*)>(pfn)(ptab);
                slotOk = (r == 0 || r == 1);
            }
            const auto* pvb = reinterpret_cast<const BYTE*>(ptab) + 0x18;
            SafeRead(pvb, 0x1C8, &rx); SafeRead(pvb, 0x1CC, &ry);
            SafeRead(pvb, 0x1D0, &rw); SafeRead(pvb, 0x1D4, &rh);
        }
        const bool rectOk = rx >= -64 && rx <= 4096 && ry >= -64 && ry <= 512 &&
                            rw >= 28 && rw <= 2000 && rh >= 18 && rh <= 160;
        if (ptrOk && slotOk && rectOk) g_probeLayout.store(true, std::memory_order_release);
        else return;
    }
    const void* tab = nullptr;
    if (!SafeRead(ts, EffTabOff(), &tab) || !tab) return;
    uintptr_t vt = 0;
    if (!SafeRead(tab, 0, &vt) || vt < g_rdataBeg || vt + 48 > g_rdataEnd) return;
    const uintptr_t fn = reinterpret_cast<const uintptr_t*>(vt)[EffActiveSlot()];
    if (fn < g_textBeg || fn >= g_textEnd || !reinterpret_cast<bool (*)(const void*)>(fn)(tab))
        return;

    if (g_origTabDtor && g_animMs.load(std::memory_order_relaxed)) {
        g_activeTabs.insert(ts);
        if (g_timerHwnds.empty()) EnumWindows(EnsureTimerEnum, 0);
    }
    const auto* vb = reinterpret_cast<const BYTE*>(tab) + EffTabViewOff();
    int w = 0, h = 0;
    SafeRead(vb, EffViewWOff(), &w);
    SafeRead(vb, EffViewHOff(), &h);
    if (w >= 28 && w <= 2000 && h >= 18 && h <= 160) {
        const bool orbit = !g_animHoverOnly.load(std::memory_order_relaxed) || g_hoverTab.load(std::memory_order_relaxed);
        DrawGalaxyBorder(canvas, 6.0f, 3.0f, static_cast<float>(w) - 12.0f, static_cast<float>(h) - 4.0f, 8.0f, 1.5f, preset, 0.96f, orbit, true);
    }
}

void WebBg_Hook(void* v, uint32_t c) {
    if (g_active.load(std::memory_order_acquire) &&
        ClassifyPaintWindow(0, 0) != PaintWindowKind::kExcluded) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if (m == kWebOled) c = kOledArgb;
        else if (m == kWebAcrylic) c = 0;
    }
    g_origWebBg(v, c);
}

void RwhvSetBg_Hook(void* v, uint32_t c) {
    if (g_active.load(std::memory_order_acquire) &&
        ClassifyPaintWindow(0, 0) != PaintWindowKind::kExcluded) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if (m == kWebOled) c = kOledArgb;
        else if (m == kWebAcrylic) c = 0;
    }
    g_origRwhvSetBg(v, c);
}

void RwhvUpd_Hook(void* v) {
    if (v && g_active.load(std::memory_order_acquire) && g_rwhvBgOff > 0 &&
        ClassifyPaintWindow(0, 0) != PaintWindowKind::kExcluded) {
        UINT m = g_webBg.load(std::memory_order_relaxed);
        if ((m == kWebAcrylic || m == kWebOled) &&
            IsCommittedWritable(reinterpret_cast<BYTE*>(v) + g_rwhvBgOff, 16)) {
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
            if (g_bgPtOff > 0) SafeRead(bg, g_bgPtOff, &pt);
            if (pt && reinterpret_cast<uintptr_t>(pt) > 0x10000) {
                uintptr_t pVt = 0;
                uint32_t ptColor = 0;
                SafeRead(pt, 0, &pVt);
                SafeRead(pt, 8, &ptColor);
                if (pVt >= g_rdataBeg && pVt + 24 <= g_rdataEnd && (ptColor >> 24) == 0xFF &&
                    IsCommittedWritable(pt + 8, sizeof(uint32_t))) {
                    const uint32_t sv = *reinterpret_cast<uint32_t*>(pt + 8);
                    *reinterpret_cast<uint32_t*>(pt + 8) = g_oledActive.load(std::memory_order_relaxed) ? kOledArgb : kAcrylicArgb;
                    g_origBgPaint(view, canvas);
                    *reinterpret_cast<uint32_t*>(pt + 8) = sv;
                    painted = true;
                }
            }
            if (!painted && IsCommittedWritable(bg + 8, sizeof(uint64_t))) {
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
    if (!painted) {
        // Never leave the native (grey/dark) bar: Acrylic clears to the
        // backdrop, OLED paints pure black. Same for both themes.
        if (g_drawColor) g_drawColor(canvas, IsOled() ? kOledArgb : 0U, IsOled() ? kBlendSrc : kBlendClear);
        else g_origBgPaint(view, canvas);
    }

    const UINT preset = g_grad.load(std::memory_order_relaxed);
    if (preset != kGradOff) {
        if (g_origTabDtor && g_animMs.load(std::memory_order_relaxed) && g_timerHwnds.empty()) EnumWindows(EnsureTimerEnum, 0);
        int w = 0, h = 0;
        // Confirmed offsets only (derived or runtime-probed): otherwise
        // skip the address-bar border; the themed bar paint above is
        // unaffected.
        if (EffViewWOff() > 0) SafeRead(view, EffViewWOff(), &w);
        if (EffViewHOff() > 0) SafeRead(view, EffViewHOff(), &h);
        if (w >= 60 && w <= 4000 && h >= 18 && h <= 120) {
            const float fw = static_cast<float>(w), fh = static_cast<float>(h);
            const bool orbit = !g_animHoverOnly.load(std::memory_order_relaxed) || g_hoverUrl.load(std::memory_order_relaxed);
            DrawGalaxyBorder(canvas, 0.5f, 0.5f, fw - 1.0f, fh - 1.0f, fh * 0.5f, 1.8f, preset, 0.97f, orbit);
        }
    }
}

void OnPaintBg_Hook(void* view, void* canvas) {
    // Installed web apps / auxiliary windows keep native paint entirely.
    if (g_active.load(std::memory_order_acquire) &&
        ClassifyPaintWindow(0, 0) == PaintWindowKind::kExcluded) {
        g_origBgPaint(view, canvas);
        return;
    }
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
            // Never clear/paint tab-containing views: once ViewClass names
            // started resolving (final3), drawColor over TabStripRegion /
            // TopContainer / BrowserView erased tab titles and the active
            // tab border, leaving only the new-tab button visible.
            // Observed 2026-12-30. Tabs keep native background paint;
            // TabBg_Hook/PaintTab_Hook style the tabs themselves.
            if (c.find("Tab") != std::string_view::npos) {
                g_origBgPaint(view, canvas);
                return;
            }
            if (c == "ContentsWebView" || c == "WebView") {
                // Item 3: web contents also exist in installed web apps;
                // only clear/paint them for a managed browser frame.
                if (ClassifyPaintWindow(0, 0) == PaintWindowKind::kExcluded) {
                    g_origBgPaint(view, canvas);
                    return;
                }
                UINT wm = g_webBg.load(std::memory_order_relaxed);
                if (wm == kWebOled) { g_drawColor(canvas, kOledArgb, kBlendSrc); return; }
                if (wm == kWebAcrylic) { g_drawColor(canvas, 0, kBlendClear); return; }
            }
            // Always paint the location bar through PaintLocationBar: in
            // Acrylic g_oledActive is now false, and gating on it (or on the
            // gradient) would leave the native opaque bar unpainted.
            if (c == "LocationBarView" || c == "CopilotOmniboxLocationBarView") {
                PaintLocationBar(view, canvas);
                return;
            }
            const bool oled = IsOled();
            const unsigned int col = oled ? kOledArgb : 0U, bm = oled ? kBlendSrc : kBlendClear;
            const bool tb = g_transToolbar.load(std::memory_order_relaxed);
            const bool bd = g_frameBorder.load(std::memory_order_relaxed);
            // TopContainerView is deliberately NOT matched here: it contains
            // the tab strip, so clearing/painting it erases the tabs.
            if (c == "OmniboxViewViews") {
                // Skip background paint entirely: PaintLocationBar already
                // themed the bar and drew the gradient border; clearing or
                // filling this child rect afterwards cut border segments
                // along the arcs/ends. Skipping reveals the themed parent.
                return;
            }
            if (tb && (c.find("Toolbar") != std::string_view::npos ||
                       c.find("BookmarkBar") != std::string_view::npos)) {
                if (c == "ToolbarDivider") return;
                g_drawColor(canvas, col, bm); return;
            }
            // Omnibox icon leaves (lock at the start of the bar, star at
            // the end, page-action/content-setting icons): theme their
            // background like the toolbar instead of leaving the native
            // dark chip behind the icon. Observed 2026-12-30: with
            // everything else acrylic, only the lock and star areas stayed
            // dark/grey. LocationIconView used to be skipped without
            // painting and the star fell through to native paint. These
            // are small leaf views; the icon itself is foreground paint,
            // so clearing (Acrylic) / pure black (OLED) here cannot erase
            // the glyph. Tab views already returned above.
            // Same reasoning as OmniboxViewViews: skip, do not clear/fill,
            // so the leaf rect cannot erase the border behind lock/star.
            if (tb && (c.find("LocationIcon") != std::string_view::npos ||
                       c.find("StarView") != std::string_view::npos ||
                       c.find("BookmarkStar") != std::string_view::npos ||
                       c.find("PageActionIcon") != std::string_view::npos ||
                       c.find("ContentSettingImage") != std::string_view::npos ||
                       c.find("OmniboxIcon") != std::string_view::npos)) {
                return;
            }
            // Container views (BrowserView, BrowserRootView, contents and
            // side-panel containers) keep native background paint for the
            // same reason: a full-canvas drawColor over a container that
            // holds tabs/text can composite above its children. The DWM
            // backdrop plus toolbar/location-bar painting already theme
            // the frame, as the pre-final3 builds showed.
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
    // Dialogs/task manager stay out via owner/tool-window/AUMID checks
    // below. WS_MAXIMIZEBOX is deliberately NOT required: gating the whole
    // backdrop on it risks an opaque frame if Edge changes window styles.
    if ((RealStyle(w) & (WS_CAPTION | WS_THICKFRAME)) != (WS_CAPTION | WS_THICKFRAME)) return false;
    const LONG_PTR ex = g_origGetWLP ? g_origGetWLP(w, GWL_EXSTYLE) : GetWindowLongPtrW(w, GWL_EXSTYLE);
    if (ex & WS_EX_TOOLWINDOW) return false;

    // The AppUserModelID check runs before the cache is trusted: a window
    // can gain its web-app identity after first being seen, and a cached
    // "allowed" verdict must never let an installed web app be styled.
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
    // Defense in depth: never mark/style a window ShouldStyle excludes
    // (installed web app, dialog, task manager), whatever the call path.
    if (!ShouldStyle(w)) return;
    if (!GetPropW(w, kPropOrigBg)) SetPropW(w, kPropOrigBg, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(origBg + 1)));
    SetPropW(w, kPropManaged, reinterpret_cast<HANDLE>(1));
    SetPropW(w, kPropBrowserFrame, reinterpret_cast<HANDLE>(1));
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
    RemovePropW(w, kPropBrowserFrame);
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
    g_metaOff = t.metaOff; g_bgOff = t.bgOff; g_bgPtOff = t.bgPtOff; g_parentOff = t.parentOff; g_rwhvBgOff = t.rwhvBgOff;
    g_canvasOff = t.canvasOff; g_tabOff = t.tabOff; g_tabViewOff = t.tabViewOff;
    g_viewWOff = t.viewWOff; g_viewHOff = t.viewHOff;
    g_drawColorSlot = t.drawColorSlot; g_tabActiveSlot = t.tabActiveSlot;
    g_schedPaint = reinterpret_cast<SchedPaint_t>(t.schedPaint);
    g_drawColor = reinterpret_cast<DrawColor_t>(t.drawColor);

    if (!WindhawkUtils::SetFunctionHook(reinterpret_cast<Transparent_t>(t.trans), Transparent_Hook, &g_origTrans) ||
        !WindhawkUtils::SetFunctionHook(reinterpret_cast<Paint_t>(t.framePaint), FrameOnPaint_Hook, &g_origFramePaint)) return;
    if (t.bgPaint && t.drawColor && t.metaOff > 0 &&
        WindhawkUtils::SetFunctionHook(reinterpret_cast<Paint_t>(t.bgPaint), OnPaintBg_Hook, &g_origBgPaint))
        g_toolbarReady.store(true, std::memory_order_release);
    if (t.tabBg) WindhawkUtils::SetFunctionHook(reinterpret_cast<GetTabBg_t>(t.tabBg), TabBg_Hook, &g_origTabBg);
    // PaintTab installs when its target and DrawColor resolved; the
    // border inside the hook is gated on derived layout or the
    // runtime-confirmed probe, so unconfirmed offsets are never used.
    if (t.paintTab && t.drawColor)
        WindhawkUtils::SetFunctionHook(reinterpret_cast<PaintTab_t>(t.paintTab), PaintTab_Hook, &g_origPaintTab);
    if (t.tabDtor) WindhawkUtils::SetFunctionHook(reinterpret_cast<TabDtor_t>(t.tabDtor), TabDtor_Hook, &g_origTabDtor);
    if (t.webBg) WindhawkUtils::SetFunctionHook(reinterpret_cast<SetColor_t>(t.webBg), WebBg_Hook, &g_origWebBg);
    if (t.rwhvSetBg && t.rwhvUpd && t.rwhvBgOff > 0) {
        WindhawkUtils::SetFunctionHook(reinterpret_cast<SetColor_t>(t.rwhvSetBg), RwhvSetBg_Hook, &g_origRwhvSetBg);
        WindhawkUtils::SetFunctionHook(reinterpret_cast<VoidThis_t>(t.rwhvUpd), RwhvUpd_Hook, &g_origRwhvUpd);
    }
    const bool applied = Wh_ApplyHookOperations();
    if (applied) {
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
            ApplyDwm(w, kBackdropAuto, true);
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
    // Same UI-thread teardown as unload; timers re-attach on the next paint
    // (AttachAnimTimerIfNeeded is UI-thread only) at the new rate/mode.
    StopAnimTimers();
    if (g_animMs.load(std::memory_order_relaxed) &&
        g_grad.load(std::memory_order_relaxed) != kGradOff &&
        g_active.load(std::memory_order_acquire)) {
        g_timerGate.store(true, std::memory_order_release);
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

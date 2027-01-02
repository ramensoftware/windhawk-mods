// ==WindhawkMod==
// @id              metro11-search-look
// @name            metro11: Search like Windows 8.1
// @description     Windows Search as Windows 8.1's Search pane at the right edge, with Windows' own results. Needs metro11, and is only on while metro11's Windows 8 mode is on.
// @version         1.0
// @author          ptrkhh
// @github          https://github.com/ptrkhh
// @homepage        https://github.com/ptrkhh/metro11
// @license         MIT
// @include         SearchHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32 -luser32 -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# metro11: Search like Windows 8.1

Windows Search as a full-height pane at the right edge, as it was in Windows 8.1. It slides in from the right, for touch, mouse
and keyboard alike. The searching itself and the results stay Windows' own.

![Windows Search as a pane at the right edge, the files in it made up](https://raw.githubusercontent.com/ptrkhh/metro11/main/docs/media/search.png)

**This mod belongs to [metro11](https://github.com/ptrkhh/metro11)**, a free program that brings Windows 8.1's touch interface to
Windows 11: Start with live tiles, charms and edge swipes. The mod takes the colours of metro11's Start and the size of its
charms. **Without metro11 it changes nothing.**

- It is on while metro11's Windows 8 mode is on. Leave the mode, and Search looks as Windows made it again.
- It is off in high contrast.
- It was made and tried on Windows 11 build 26300 on ARM64, in December 2026. If it doesn't know the Search it finds, it leaves
  it as it is.
- There are no settings here: colours and sizes are chosen in metro11.
*/
// ==/WindhawkModReadme==

// How it works. SearchHost.exe shows one XAML page with the results in a WebView2. The page gets another place, size and
// parts (kRules), the results a style sheet (kCss) and a few lines of script (kPage). metro11 writes kFile into the only
// folder that both can use. The look is undone when Search closes: the same window also draws the search box in Windows'
// own Start menu. What the script has added stays until the page loads anew, and does nothing without the style sheet.
#define WINRT_LEAN_AND_MEAN
#include <windows.h>
#include <inspectable.h>
#include <commctrl.h>
#include <dwmapi.h>
#undef GetCurrentTime
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <functional>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include <winrt/Windows.ApplicationModel.Core.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.h>

namespace wf = winrt::Windows::Foundation;
namespace wuco = winrt::Windows::UI::Composition;
namespace wux = winrt::Windows::UI::Xaml;
using wux::Media::VisualTreeHelper;

// metro11 writes it (src/core/search_look.h): "1 #RRGGBB #RRGGBB <scale>", the background, the accent and the charms' size. No file: off.
constexpr wchar_t kFile[] = L"metro11-search-look.txt";

// In kRules and kCss, $40$ is a length at 100% in DIP, drawn at metro11's scale; $40-12$ has 12 DIP less, at any scale.
// Windows leaves 12 around the panel, for its shadow. The measures are those of real Windows 8.1 screenshots.
constexpr int kWidth = 346;

struct Rule {
    const wchar_t *parent, *type, *name;   // the element: ends of its parent's and its own class name, and its name. Empty: any
    const wchar_t *target, *property, *value;   // property "Children" adds an element
};
constexpr Rule kRules[] = {
    {L"", L"Grid", L"OuterBorderGrid", L"Grid", L"Margin", L"-12,-12,-12,-12"},
    {L"", L"Border", L"AppBorder", L"Border", L"Background", L"$back$"},
    {L"", L"Border", L"AppBorder", L"Border", L"BorderThickness", L"0"},
    {L"", L"Border", L"AppBorder", L"Border", L"CornerRadius", L"0"},
    {L"", L"Border", L"LayerBorder", L"Border", L"Visibility", L"Collapsed"},
    {L"", L"Border", L"dropshadow", L"Border", L"Visibility", L"Collapsed"},
    {L"", L"Border", L"TaskbarMargin", L"Border", L"Height", L"0"},
    // The title, and the white box under the search box. The accent square is the magnifier: the search box ends before it.
    {L"", L"Grid", L"OuterBorderGrid", L"", L"Children",
     L"<Grid xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' HorizontalAlignment='Stretch' VerticalAlignment='Top'>"
     L"<TextBlock Text='Search' FontFamily='Segoe UI' FontWeight='SemiLight' FontSize='$26.667$' Foreground='White' Margin='$40$,$30$,0,0'/>"
     L"<Border Background='White' Height='$32$' VerticalAlignment='Top' Margin='$40$,$83$,$40$,0'>"
     L"<Border Background='$accent$' Width='$28$' HorizontalAlignment='Right' Margin='$2$'>"
     L"<TextBlock Text='&#xE11A;' FontFamily='Segoe UI Symbol' FontSize='$15$' Foreground='White' HorizontalAlignment='Center' VerticalAlignment='Center'/>"
     L"</Border></Border></Grid>"},
    // Search's own animations change colours and visibility, but never the opacity.
    {L"", L"Border", L"TaskbarSearchBackground", L"Border", L"Opacity", L"0"},
    {L"", L"Border", L"GradientUnderlineBorder", L"Border", L"Opacity", L"0"},
    {L"", L"FontIcon", L"SearchBoxOnTaskbarSearchGlyph", L"FrameworkElement", L"Opacity", L"0"},
    {L"", L"Button", L"SearchGlyphContainer", L"FrameworkElement", L"Opacity", L"0"},
    {L"", L"Grid", L"SearchBoxOnTaskbarGleamContainer", L"FrameworkElement", L"Opacity", L"0"},
    {L"", L"AnimatedIcon", L"SearchIconPlayer", L"FrameworkElement", L"Opacity", L"0"},
    {L"", L"Border", L"TaskbarSearchBackground", L"Border", L"Margin", L"$40-12$,$83-12$,$72-12$,$20$"},
    {L"", L"Border", L"TaskbarSearchBackground", L"Border", L"Height", L"$32$"},
    {L"", L"RichSearchBoxControl", L"SearchBoxControl", L"FrameworkElement", L"Margin", L"$40-12$,$83-12$,$72-12$,$20$"},
    {L"", L"RichSearchBoxControl", L"SearchBoxControl", L"FrameworkElement", L"Height", L"$32$"},
    {L"", L"CortanaRichSearchBox", L"SearchTextBox", L"Control", L"RequestedTheme", L"Light"},
    {L"", L"CortanaRichSearchBox", L"SearchTextBox", L"Control", L"Foreground", L"Black"},
    {L"", L"CortanaRichSearchBox", L"SearchTextBox", L"Control", L"FontSize", L"$15$"},
    {L"", L"Border", L"BorderElement", L"Border", L"Background", L"Transparent"},
    {L"", L"Border", L"BorderElement", L"Border", L"BorderThickness", L"0"},
    {L"", L"ScrollContentPresenter", L"ScrollContentPresenter", L"FrameworkElement", L"Margin", L"$8$,0,$6$,0"},
    {L"Views.QueryFormulationControl", L"Grid", L"", L"Grid", L"BorderThickness", L"0"},
    {L"", L"Grid", L"QueryFormulationRoot", L"Grid", L"Margin", L"-12,0,-12,-12"},
};

// The selectors begin with @, which becomes #root three times: stronger than the page's own rules.
constexpr wchar_t kCss[] = LR"css(
@, @ * { font-family: "Segoe UI", "Segoe MDL2 Assets", "Segoe Fluent Icons" !important; }
@ { color: #fff !important; background: transparent !important; }
@ :is(#scopesHeader, .scopesListContainer, #qfPreviewPane, #dynamic-pane, #topHitHeader, .groupHeader, .openPreviewPaneBtn, .openPreviewPaneText,
  .rightHeaderButtons, #chatButtonRight, .secondaryText, .annotation, .removeIcon, .cshRightSide, #notificationBanner, .divider) { display: none !important; }
@ .leftPill::before { display: none !important; }
@, @ * { border-radius: 0 !important; scrollbar-width: none !important; }
@ ::-webkit-scrollbar { display: none !important; }
div:has(> @) { border: 0 !important; border-radius: 0 !important; }
@.zeroInput19H1 :is(#groups, #groups > div, .suggsList) { display: block !important; max-height: none !important; }   /* before typing: columns and tiles */
@.zeroInput19H1 .suggestion .details, @.zeroInput19H1 .suggestion .details * { text-align: start !important; }
@ #qfContainer { width: 100% !important; max-width: none !important; min-width: 0 !important; flex: 1 !important; margin: 0 !important; padding: 0 !important; }
@ :is(.resultsContainer, #horizontalScrollBar, #qfContainerScroll, #suggestionsList) { margin: 0 !important; padding: 0 !important; }
@ :is(#topResultsWrapper, #topResults, .topResults, #groups, #groups > div, .groupContainer, .group, .suggsListContainer, .suggsList, .suggContainer, .suggestion) {
  margin: 0 !important; padding: 0 !important; border: 0 !important; border-radius: 0 !important; background: transparent !important;
  box-shadow: none !important; outline: 0 !important; width: 100% !important; max-width: none !important; min-width: 0 !important; }
@ .suggDetailsContainer { box-sizing: border-box !important; width: 100% !important; height: auto !important; min-height: $60$px !important; margin: 0 !important;
  padding: $10$px $40$px !important; display: flex !important; align-items: center !important; border: 0 !important; border-radius: 0 !important; background: transparent !important; }
@ .suggDetailsContainer .iconContainer { position: static !important; flex: none !important; width: $40$px !important; height: $40$px !important; min-width: $40$px !important; max-width: none !important;
  min-height: $40$px !important; max-height: none !important; margin: 0 $10$px 0 0 !important;
  display: flex !important; align-items: center !important; justify-content: center !important; border-radius: 0 !important; background: $accent$ !important; }
@ .suggDetailsContainer .iconContainer :is(.icon, .icon img) { width: $30$px !important; height: $30$px !important; min-width: 0 !important; max-width: none !important;
  min-height: 0 !important; max-height: none !important; margin: 0 !important; padding: 0 !important; border: 0 !important; border-radius: 0 !important;
  background-color: transparent !important; font-size: $24$px !important; line-height: $30$px !important; text-align: center !important; color: #fff !important; }
@ .suggDetailsContainer .iconContent { font-size: $24$px !important; line-height: $30$px !important; }
@ .suggDetailsContainer .details { flex: 1 !important; padding: 0 !important; margin: 0 !important; min-width: 0 !important; }
@ .suggDetailsContainer .details :is(.primaryText, .primaryTextContent, .title, .title *) { font-size: $15$px !important; line-height: $20$px !important; font-weight: 400 !important;
  white-space: normal !important; color: #fff !important; padding: 0 !important; margin: 0 !important; }
@ .suggDetailsContainer .details :is(.primaryText, .primaryTextContent) { display: block !important; max-height: none !important; }
@ .suggDetailsContainer .details .title { display: -webkit-box !important; -webkit-box-orient: vertical !important; -webkit-line-clamp: 2 !important; overflow: hidden !important; }
@#root .suggestion.selectable:hover { background: rgba(255, 255, 255, .13) !important; }
@#root .suggestion.selectable:is(.sa_hv, [aria-selected="true"]) { background: $accent$ !important; }
@#root .suggestion.selectable:is(.sa_hv, [aria-selected="true"]) .iconContainer { background: rgba(255, 255, 255, .13) !important; }
)css";

// Gets the style sheet. Answers whether this is the page it knows. Up, down and Tab skip what the look hides (group titles,
// preview buttons, tabs); without the look's style element that changes nothing. search-look.test.js tests it.
constexpr wchar_t kPage[] = LR"js(
(css => {
  const model = typeof WSB == 'object' && WSB.RootViewModel && WSB.RootViewModel.prototype;
  if (!model || !document.getElementById('root')) return false;
  let style = document.getElementById('metro11');
  if (!style) {
    style = document.createElement('style');
    style.id = 'metro11';
    document.head.append(style);
  }
  if (style.textContent !== css) style.textContent = css;
  // A held finger would drag the row: Windows then waits for a mouse button to be let go, Search hangs and the menu doesn't
  // open. So only a mouse or pen drags, right after its press: once a drag has hung, the page isn't told of a finger's. Set
  // each time: the page stays loaded as the mod is updated.
  document.onpointerdown = e => { model.metro11Drag = e.pointerType != 'touch'; };
  document.onpointerup = () => { model.metro11Drag = false; };
  document.ondragstart = e => {
    if (!model.metro11Drag && document.getElementById('metro11')) e.preventDefault();
    model.metro11Drag = false;
  };
  if (model.metro11) return true;
  model.metro11 = true;
  const seen = item => {
    const e = item && item.id && document.getElementById(item.id);
    return !e || e.checkVisibility({ visibilityProperty: true });
  };
  const patch = (name, filter) => {
    const own = model[name];
    if (own) model[name] = function () { const all = own.apply(this, arguments); return document.getElementById('metro11') ? filter(all) : all; };
  };
  patch('getSelectableItems', all => all.filter(seen));
  for (const name of ['getSelectableItemsByGroup', 'getSelectableSuggestionsByGroup'])
    patch(name, all => all.map(group => group.filter(seen)).filter(group => group.length));
  return true;
}))js";

constexpr wchar_t kPlain[] = L"document.getElementById('metro11')?.remove()";
constexpr wchar_t kOpen[] = L"(e => e ? (e.click(), true) : false)(document.querySelector('.suggestion.selectable:is(.sa_hv, [aria-selected=\"true\"]) .suggDetailsContainer'))";

// From WebView2Standalone.winmd beside SearchHost.exe: IWebView2's id and its first methods.
constexpr winrt::guid kWebView2{0x59C47E46, 0xCC96, 0x525F, {0xA1, 0x7C, 0x2C, 0x21, 0x3F, 0x98, 0x84, 0x47}};
struct WebView2 : ::IInspectable {
    virtual HRESULT __stdcall get_CoreWebView2(void** value) = 0;
    virtual HRESULT __stdcall get_CoreWebView2Controller(void** value) = 0;
    virtual HRESULT __stdcall EnsureCoreWebView2Async(void** action) = 0;
    virtual HRESULT __stdcall ExecuteScriptAsync(void* script, void** operation) = 0;   // both strings are HSTRINGs
};

struct CoreWindowInterop : ::IUnknown {   // ICoreWindowInterop
    virtual HRESULT __stdcall get_WindowHandle(HWND*) = 0;
    virtual HRESULT __stdcall put_MessageHandled(boolean) = 0;
};
constexpr winrt::guid kCoreWindowInterop{0x45D64A29, 0xA63E, 0x4CB6, {0xB4, 0x98, 0x57, 0x81, 0xD2, 0x98, 0xCB, 0x4F}};

struct Look {
    bool on = false;
    std::wstring back, accent;   // "#RRGGBB"
    double scale = 1;
};
std::wstring g_dir;   // SearchHost's own temporary folder, with the backslash
Look g_look;          // UI thread, as all below
bool g_known, g_strange;   // the page has the parts the look needs; the results' page isn't the one it knows
bool g_entered, g_ours;    // Search began to slide in; the look is on
RECT g_windows{};          // where Windows had the window
HRGN g_region;             // what Windows cuts the window to: its own, while the look is off
// What holds parts of the page isn't released as the process ends: that would be on another thread, after XAML has gone. End does it.
[[clang::no_destroy]] std::optional<std::vector<std::function<void()>>> g_undo{std::in_place};
std::vector<std::pair<winrt::weak_ref<wux::DependencyObject>, size_t>> g_done;   // element, index in kRules or kClip
constexpr size_t kClip = size_t(-1);
[[clang::no_destroy]] wux::DispatcherTimer g_timer{nullptr};   // only runs while Search shows
winrt::event_token g_tick;
winrt::weak_ref<wux::FrameworkElement> g_web;
[[clang::no_destroy]] wf::IAsyncOperation<winrt::hstring> g_styled{nullptr};   // the last StylePage: Tick asks for its answer, so that nothing of ours is called later
int g_ticks, g_strangeTicks;
DWORD g_uiThread;                        // the one of the view with the timer
std::atomic<bool> g_started, g_stopping;   // there is a timer; the mod is on its way out
HANDLE g_stop, g_thread;

void Note(const std::wstring& text) {
    Wh_Log(L"%s", text.c_str());
#ifdef METRO11_TRACE   // for a test build: what the mod did, also in the folder of kFile. Never what was searched
    if (FILE* f = _wfopen((g_dir + L"metro11-search-look.log").c_str(), L"a")) {
        fprintf(f, "%llu %ls\n", GetTickCount64(), text.c_str());
        fclose(f);
    }
#endif
}

Look ReadLook() {
    HIGHCONTRASTW contrast{sizeof contrast};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof contrast, &contrast, 0) && (contrast.dwFlags & HCF_HIGHCONTRASTON)) return {};
    char text[64] = "";
    if (FILE* f = _wfopen((g_dir + kFile).c_str(), L"rb")) {
        text[fread(text, 1, sizeof text - 1, f)] = 0;
        fclose(f);
    }
    unsigned version = 0, back = 0, accent = 0;
    double scale = 0;
    if (sscanf(text, "%u #%6x #%6x %lf", &version, &back, &accent, &scale) != 4 || version != 1 || !(scale >= .5 && scale <= 4)) return {};
    wchar_t b[8], a[8];
    swprintf(b, 8, L"#%06X", back);
    swprintf(a, 8, L"#%06X", accent);
    return {true, b, a, scale};
}

std::wstring Fill(std::wstring_view text) {   // the $...$ of kRules and kCss
    std::wstring out;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != L'$') {
            out += text[i];
            continue;
        }
        const size_t end = text.find(L'$', i + 1);
        const std::wstring key{text.substr(i + 1, end - i - 1)};
        i = end;
        if (key == L"back") out += g_look.back;
        else if (key == L"accent") out += g_look.accent;
        else {
            wchar_t* rest = nullptr;
            const double length = wcstod(key.c_str(), &rest) * g_look.scale + wcstod(rest, nullptr);
            wchar_t b[32];
            swprintf(b, 32, L"%g", length);
            out += b;
        }
    }
    return out;
}

HWND Hwnd() {
    HWND w = nullptr;
    winrt::com_ptr<CoreWindowInterop> interop;
    if (const auto core = wux::Window::Current().CoreWindow())
        if (SUCCEEDED(reinterpret_cast<::IUnknown*>(winrt::get_abi(core))->QueryInterface(reinterpret_cast<const GUID&>(kCoreWindowInterop), interop.put_void())))
            interop->get_WindowHandle(&w);
    return w;
}

bool Showing() {
    const HWND w = Hwnd();
    DWORD cloaked = 0;
    DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof cloaked);
    return !cloaked && IsWindowVisible(w) && wux::Window::Current().Visible();
}

bool Wanted(HWND w, const RECT& at, RECT& want) {   // the pane's place for a window that is `at`: the right edge of that monitor
    MONITORINFO m{sizeof m};
    if (!GetMonitorInfoW(MonitorFromRect(&at, MONITOR_DEFAULTTONEAREST), &m)) return false;
    want = m.rcMonitor;
    want.left = want.right - std::lround(kWidth * g_look.scale * GetDpiForWindow(w) / 96);
    return true;
}

void Place() {   // Windows puts the panel in its own place, and cuts it to its own size, each time it opens
    const HWND w = Hwnd();
    if (const HRGN now = CreateRectRgn(0, 0, 0, 0); GetWindowRgn(w, now) == ERROR) {   // not cut
        DeleteObject(now);
    } else {
        if (g_region) DeleteObject(g_region);
        g_region = now;
        SetWindowRgn(w, nullptr, TRUE);
    }
    RECT r{}, want{};
    if (!GetWindowRect(w, &r) || !Wanted(w, r, want)) return;
    if (!EqualRect(&r, &want)) SetWindowPos(w, nullptr, want.left, want.top, want.right - want.left, want.bottom - want.top, SWP_NOZORDER | SWP_NOACTIVATE);
}

// Windows does so again as the touch keyboard comes or goes. Tick alone would be late: the pane would be seen in the middle.
// To another monitor it may go, and is at the right edge there: metro11 moves it to the one whose charms were used.
LRESULT CALLBACK Keep(HWND w, UINT message, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR) {
    static bool placing;   // Place makes these messages itself
    if (RECT to{}, want{}; message == WM_WINDOWPOSCHANGING && g_ours && GetWindowRect(w, &to)) {
        auto& p = *reinterpret_cast<WINDOWPOS*>(lp);
        if (!(p.flags & SWP_NOMOVE)) OffsetRect(&to, p.x - to.left, p.y - to.top);
        if (!(p.flags & SWP_NOSIZE)) to = {to.left, to.top, to.left + p.cx, to.top + p.cy};
        if (Wanted(w, to, want)) {
            p.x = want.left;   // these four count only if it is moved or sized
            p.y = want.top;
            p.cx = want.right - want.left;
            p.cy = want.bottom - want.top;
        }
    }
    const LRESULT result = DefSubclassProc(w, message, wp, lp);
    if (message == WM_WINDOWPOSCHANGED && g_ours && !std::exchange(placing, true)) {
        try { Place(); } catch (...) {}
        placing = false;
    }
    return result;
}

// A page exactly as large as the window lays its content out in the size Windows chose (800x750); any other size is used as it is.
void Fit(const wux::FrameworkElement& page) {
    const auto bounds = wux::Window::Current().Bounds();
    const double height = bounds.Height + 1;
    if (page.Width() == bounds.Width && page.Height() == height) return;
    page.Width(bounds.Width);
    page.Height(height);
}

bool Same(const wf::IInspectable& a, const wf::IInspectable& b) {   // boxed values of the kinds Search's code sets
    if (a == b) return true;
    if (!a || !b) return false;
    if (const auto x = a.try_as<wux::Thickness>(), y = b.try_as<wux::Thickness>(); x && y) return *x == *y;
    if (const auto x = a.try_as<double>(), y = b.try_as<double>(); x && y) return *x == *y || (std::isnan(*x) && std::isnan(*y));
    if (const auto x = a.try_as<wux::Visibility>(), y = b.try_as<wux::Visibility>(); x && y) return *x == *y;
    if (const auto x = a.try_as<wux::CornerRadius>(), y = b.try_as<wux::CornerRadius>(); x && y) return *x == *y;
    return false;
}

wf::IAsyncOperation<winrt::hstring> Script(const std::wstring& js) {   // null: there is no page
    const auto e = g_web.get();
    winrt::com_ptr<WebView2> web;
    if (!e || FAILED(reinterpret_cast<::IUnknown*>(winrt::get_abi(e))->QueryInterface(reinterpret_cast<const GUID&>(kWebView2), web.put_void()))) return nullptr;
    const winrt::hstring code{js};
    void* operation = nullptr;
    if (FAILED(web->ExecuteScriptAsync(winrt::get_abi(code), &operation)) || !operation) return nullptr;
    return {operation, winrt::take_ownership_from_abi};
}

void StylePage() {
    std::wstring css;
    for (const wchar_t c : Fill(kCss)) if (c == L'@') css += L"#root#root#root"; else css += c;
    g_styled = Script(kPage + (L"(`" + css + L"`)"));
}

void PageAnswer() {   // to StylePage: whether it is the page the look is for
    if (!g_styled || g_styled.Status() == wf::AsyncStatus::Started) return;   // the latter: the page is still loading
    const auto styled = std::exchange(g_styled, nullptr);
    if (styled.Status() != wf::AsyncStatus::Completed) return;
    const bool known = styled.GetResults() == L"true";
    g_strangeTicks = known ? 0 : g_strangeTicks + 1;
    if (known || g_strangeTicks < 6 || g_strange) return;   // 3 s: it isn't just loading
    g_strange = true;   // until SearchHost starts anew: else the look would come for 3 s each time Search opens
    Note(L"these results aren't the ones this mod knows: Search stays as Windows made it");
}

bool Marked(const wux::DependencyObject& e, size_t what) {   // done already; else it is now
    for (const auto& [element, done] : g_done) if (done == what && element.get() == e) return true;
    g_done.push_back({winrt::make_weak(e), what});
    return false;
}

void PutBack(const wux::DependencyObject& o, const wux::DependencyProperty& property, const wf::IInspectable& old) {   // old: from ReadLocalValue
    if (old == wux::DependencyProperty::UnsetValue()) o.ClearValue(property); else o.SetValue(property, old);
}

void Apply(const wux::FrameworkElement& e, const Rule& r) {
    const std::wstring value = Fill(r.value);
    if (!wcscmp(r.property, L"Children")) {
        const auto child = wux::Markup::XamlReader::Load(value).as<wux::Controls::Grid>();
        const auto magnifier = child.Children().GetAt(1).as<wux::Controls::Border>().Child();
        const auto tapped = magnifier.Tapped([](auto&&, auto&&) { Script(kOpen); });   // as Enter
        const auto all = e.as<wux::Controls::Panel>().Children();
        all.Append(child);
        g_undo->push_back([all, child, magnifier, tapped] {
            magnifier.Tapped(tapped);
            if (uint32_t k; all.IndexOf(child, k)) all.RemoveAt(k);
        });
        return;
    }
    const auto style = wux::Markup::XamlReader::Load(
        std::wstring(L"<Style xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' TargetType='") + r.target +
        L"'><Setter Property='" + r.property + L"' Value='" + value + L"'/></Style>").as<wux::Style>();
    const auto setter = style.Setters().GetAt(0).as<wux::Setter>();
    const auto property = setter.Property();
    const auto old = e.ReadLocalValue(property);
    e.SetValue(property, setter.Value());
    const auto wanted = e.GetValue(property);   // as the element keeps it
    const auto token = e.RegisterPropertyChangedCallback(property, [wanted](const wux::DependencyObject& o, const wux::DependencyProperty& p) {
        try { if (!Same(o.GetValue(p), wanted)) o.SetValue(p, wanted); } catch (...) {}   // Search's own code set it again
    });
    g_undo->push_back([element = winrt::make_weak(e.as<wux::DependencyObject>()), property, old, token] {
        const auto o = element.get();
        if (!o) return;
        o.UnregisterPropertyChangedCallback(property, token);
        PutBack(o, property, old);
    });
}

void Unclip(const wux::FrameworkElement& e) {   // Search's page cuts its parts to the size they had before the window was moved
    if (Marked(e, kClip)) return;
    const auto clear = [](const wux::DependencyObject& o, const wux::DependencyProperty& p) { try { if (o.GetValue(p)) o.ClearValue(p); } catch (...) {} };
    const auto property = wux::UIElement::ClipProperty();
    const auto old = e.ReadLocalValue(property);   // for the size Windows gives the window, which it gets back too
    clear(e, property);
    g_undo->push_back([element = winrt::make_weak(e.as<wux::DependencyObject>()), property, old, token = e.RegisterPropertyChangedCallback(property, clear)] {
        const auto o = element.get();
        if (!o) return;
        o.UnregisterPropertyChangedCallback(property, token);
        PutBack(o, property, old);
    });
}

// Calls `see` for every element under `o`, with its class name, its parent's, and its depth.
void Walk(const wux::DependencyObject& o, const std::function<void(const wux::FrameworkElement&, std::wstring_view, std::wstring_view, int)>& see,
          const std::wstring& parent = {}, int depth = 0) {
    const std::wstring type{winrt::get_class_name(o)};
    if (const auto e = o.try_as<wux::FrameworkElement>()) see(e, type, parent, depth);
    for (int i = 0, n = VisualTreeHelper::GetChildrenCount(o); i < n; ++i) Walk(VisualTreeHelper::GetChild(o, i), see, type, depth + 1);
}

bool Known() {   // the parts without which the look would be a mess
    if (g_known) return true;
    const auto root = wux::Window::Current().Content();
    int found = 0;
    if (root) Walk(root, [&](const wux::FrameworkElement& e, std::wstring_view, std::wstring_view, int) {
        const auto name = e.Name();
        if (name == L"OuterBorderGrid") found |= 1;
        if (name == L"AppBorder") found |= 2;
        if (name == L"SearchBoxControl") found |= 4;
    });
    if (found != 7) Note(L"this isn't the Search this mod knows (" + std::to_wstring(found) + L"): it stays as Windows made it");
    return g_known = found == 7;
}

void Leave() {
    if (!std::exchange(g_ours, false)) return;
    for (size_t i = g_undo->size(); i--;) try { (*g_undo)[i](); } catch (...) {}
    g_undo->clear();
    g_done.clear();
    const HWND w = Hwnd();
    RemoveWindowSubclass(w, Keep, 0);
    SetWindowPos(w, nullptr, g_windows.left, g_windows.top, g_windows.right - g_windows.left, g_windows.bottom - g_windows.top, SWP_NOZORDER | SWP_NOACTIVATE);
    if (g_region) SetWindowRgn(w, std::exchange(g_region, nullptr), TRUE);   // the window owns it now
    Note(L"off");
}

void Tick() try {
    static bool showed;
    PageAnswer();
    const bool showing = Showing(), went = std::exchange(showed, showing) && !showing;
    if (went || (!showing && ++g_ticks > 50)) {   // or it doesn't show within 5 s
        g_entered = false;
        g_timer.Stop();
    }
    const auto root = wux::Window::Current().Content().try_as<wux::FrameworkElement>();
    const auto content = root && VisualTreeHelper::GetChildrenCount(root) ? VisualTreeHelper::GetChild(root, 0).try_as<wux::UIElement>() : nullptr;
    const bool ours = g_entered && !g_strange && content && content.Opacity() > .5;   // else only the box is to be seen, in Windows' Start
    if (ours && !g_ours) {
        GetWindowRect(Hwnd(), &g_windows);
        g_ours = true;
        g_ticks = 0;
        for (const auto& size : {wux::FrameworkElement::WidthProperty(), wux::FrameworkElement::HeightProperty()})   // Fit changes them
            g_undo->push_back([page = winrt::make_weak(root), size, old = root.ReadLocalValue(size)] { if (const auto p = page.get()) PutBack(p, size, old); });
        SetWindowSubclass(Hwnd(), Keep, 0, 0);
        Note(L"on");
    }
    if (!ours) Leave();
    if (!g_ours) return;
    Place();
    Fit(root);
    Walk(root, [](const wux::FrameworkElement& e, std::wstring_view type, std::wstring_view parent, int depth) {
        const std::wstring name{e.Name()};
        if (depth <= 2) Unclip(e);
        if (type == L"WebView2Standalone.Controls.WebView2") g_web = winrt::make_weak(e);
        for (size_t i = 0; i < std::size(kRules); ++i) {
            const Rule& r = kRules[i];
            if (!parent.ends_with(r.parent) || !type.ends_with(r.type) || (*r.name && name != r.name) || Marked(e, i)) continue;
            try { Apply(e, r); } catch (const winrt::hresult_error& x) { Note(name + L" " + r.property + L": " + x.message().c_str()); }
        }
    });
    if (g_ticks++ % 5 == 0) StylePage();   // again and again: the page can load anew
} catch (const winrt::hresult_error& x) { Note(L"tick: " + std::wstring(x.message())); } catch (...) {}

using CreateExpression_t = int32_t(__stdcall*)(void*, void*, void**);
using PutTarget_t = int32_t(__stdcall*)(void*, void*);
CreateExpression_t g_createExpression;
PutTarget_t g_putTarget;

// Search's page slides by formulas it has for each edge a taskbar can be at. For ours it makes the ones of the bottom edge:
// here they become its own ones of the right edge. They are made anew each time it opens or closes, which tells when.
int32_t __stdcall CreateExpressionHook(void* self, void* text, void** result) {
    if (GetCurrentThreadId() != g_uiThread) return g_createExpression(self, text, result);
    winrt::hstring t;
    winrt::copy_from_abi(t, text);
    const wchar_t* to = t == L"AnimationProps.Height * (1 - AnimationProps.VisibilityProgress)" ? L"AnimationProps.Width * (1 - AnimationProps.VisibilityProgress)"
                      : t == L"Vector3(0, AnimationProps.Translation, 0)" ? L"Vector3(AnimationProps.Translation, 0, 0)" : nullptr;
    if (g_timer && std::wstring_view(t).find(L"AnimationProps.") != std::wstring_view::npos) try {
        if (!g_ours && std::exchange(g_look, ReadLook()).on && !g_look.on) Script(kPlain);
        if (g_look.on && !g_strange && Known() && to) {
            if (!g_entered) g_ticks = 0;
            g_entered = true;   // the page decides right after this whether it shows more than the box: look then
            g_timer.Start();
            wux::Window::Current().Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::High, [] { Tick(); });
            const winrt::hstring swapped{to};
            return g_createExpression(self, winrt::get_abi(swapped), result);
        }
    } catch (const winrt::hresult_error& x) { Note(L"slide: " + std::wstring(x.message())); } catch (...) {}
    return g_createExpression(self, text, result);
}

int32_t __stdcall PutTargetHook(void* self, void* text) {
    if (GetCurrentThreadId() != g_uiThread || !g_timer) return g_putTarget(self, text);
    winrt::hstring t;
    winrt::copy_from_abi(t, text);
    if (g_look.on && !g_strange && g_known && t == L"Translation.Y") try {
        wf::IInspectable any;
        winrt::copy_from_abi(any, self);
        if (any.as<wuco::ExpressionAnimation>().Expression() == L"AnimationProps.Translation") {
            const winrt::hstring x{L"Translation.X"};
            return g_putTarget(self, winrt::get_abi(x));
        }
    } catch (...) {}
    return g_putTarget(self, text);
}

template <class I> void* Method(const I& object, size_t slot) { return (*reinterpret_cast<void***>(winrt::get_abi(object)))[slot]; }

void HookSlide() {
    const auto compositor = wux::Window::Current().Compositor();
    const auto animation = compositor.CreateExpressionAnimation().as<wuco::ICompositionAnimation2>();
    // ICompositor's CreateExpressionAnimation with an expression, and ICompositionAnimation2's Target
    const bool ok = Wh_SetFunctionHook(Method(compositor.as<wuco::ICompositor>(), 14), reinterpret_cast<void*>(CreateExpressionHook), reinterpret_cast<void**>(&g_createExpression)) &&
                    Wh_SetFunctionHook(Method(animation, 8), reinterpret_cast<void*>(PutTargetHook), reinterpret_cast<void**>(&g_putTarget)) && Wh_ApplyHookOperations();
    Note(ok ? L"ready" : L"can't hook the slide: Search stays as Windows made it");
}

void Begin() try {   // on the UI thread of a view
    const auto window = wux::Window::Current();
    if (g_started || g_stopping || !window || !window.Content()) return;
    g_uiThread = GetCurrentThreadId();
    g_timer = wux::DispatcherTimer();
    g_timer.Interval(std::chrono::milliseconds(100));
    g_tick = g_timer.Tick([](auto&&, auto&&) { Tick(); });
    g_started = true;
    HookSlide();
} catch (const winrt::hresult_error& x) { Note(L"begin: " + std::wstring(x.message())); }

void End() try {
    if (!g_timer || GetCurrentThreadId() != g_uiThread) return;
    g_timer.Stop();
    g_timer.Tick(g_tick);
    g_timer = nullptr;
    g_styled = nullptr;
    Leave();
    g_undo.reset();
    Script(kPlain);
} catch (...) {}

void OnViews(void (*f)()) {   // on the UI thread of every view. Waits as long as it takes: nothing of ours may be left in a queue
    for (const auto& view : winrt::Windows::ApplicationModel::Core::CoreApplication::Views()) try {
        if (const auto d = view.Dispatcher()) d.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, f).get();
    } catch (...) {}
}

DWORD WINAPI Wait(void*) {   // SearchHost makes its view some time after it started
    winrt::init_apartment();
    do {
        try {
            if (g_dir.empty()) g_dir = std::wstring(winrt::Windows::Storage::ApplicationData::Current().TemporaryFolder().Path()) + L"\\";
            OnViews(Begin);
        } catch (...) {}
    } while (!g_started && WaitForSingleObject(g_stop, 500) == WAIT_TIMEOUT);
    WaitForSingleObject(g_stop, INFINITE);
    try { OnViews(End); } catch (...) {}
    winrt::uninit_apartment();
    return 0;
}

BOOL Wh_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    return TRUE;
}
void Wh_ModAfterInit() { g_thread = CreateThread(nullptr, 0, Wait, nullptr, 0, nullptr); }
void Wh_ModBeforeUninit() {   // no hook may be set after this: so all of it ends here
    g_stopping = true;
    SetEvent(g_stop);
    WaitForSingleObject(g_thread, INFINITE);
}
void Wh_ModUninit() {
    CloseHandle(g_thread);
    CloseHandle(g_stop);
}

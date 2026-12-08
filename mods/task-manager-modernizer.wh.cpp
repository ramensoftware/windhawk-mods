// ==WindhawkMod==
// @id              task-manager-modernizer
// @name            Task Manager Modernizer
// @name:pt         Modernizador do Gerenciador de Tarefas
// @name:es         Modernizador del Administrador de tareas
// @description     Gives Task Manager WinUI rows, chevrons, focus, charts and lists
// @description:pt  Moderniza as linhas, chevrons, foco, gráficos e listas do Gerenciador de Tarefas
// @description:es  Moderniza las filas, flechas, foco, gráficos y listas del Administrador de tareas
// @version         1.1
// @author          DanIsOnGit
// @github          https://github.com/DanIsOnGit
// @include         Taskmgr.exe
// @compilerOptions -ldwmapi -lgdi32 -lcomctl32 -ld2d1 -ldwrite -luxtheme -lmsimg32 -lole32 -loleaut32 -lruntimeobject -luuid -lgdiplus -ld3d11 -ldcomp
// @license         GPL-3.0
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Task Manager Modernizer

Modernizes Task Manager's own surfaces in the style of WinUI 3:

| ![Processes page, dark mode](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Processos%20Modo%20Escuro.png) | ![Performance page, dark mode](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Desempenho%20Modo%20Escuro.png) |
|:---:|:---:|
| ![Processes page, light mode](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Processos%20Modo%20Claro.png) | ![Performance page, light mode](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Desempenho%20Modo%20Claro.png) |
| Processes | Performance |

| ![Page transition](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Troca%20de%20P%C3%A1gina.gif) | ![Navigation pane animation](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Painel%20de%20Navega%C3%A7%C3%A3o.gif) | ![Device switch on the Performance page](https://raw.githubusercontent.com/DanIsOnGit/assets/main/Modernizer/Novas%20Imagens/Gerenciador%20de%20Tarefas%20Troca%20de%20Se%C3%A7%C3%A3o.gif) |
|:---:|:---:|:---:|
| Page transition | Navigation pane | Device switch |

- The sidebar and process rows: WinUI backplates and the selection indicator.
- Animated expand chevrons and rounded focus outlines.
- Rounded performance charts and memory bar.
- The Details and Services lists: WinUI rows, the accent selection pill and
  more compact metrics.
- Their scroll bars, in WinUI's thin style.
- Optionally, DirectWrite text with tabular figures.
- Experimental native transitions when expanding or collapsing the navigation pane.
- WinUI entrance and page transitions over the still Mica pane, also when switching devices on the Performance page.
- An adaptive navigation pane: expanded beside the content in wide windows,
  unless it was collapsed when Task Manager closed, and opening over the
  content and closing after a choice in narrower ones.
- A translucent Mica content pane for DirectUI pages and Win32 lists,
  following Task Manager's theme and Windows transparency/accessibility settings.
  Text uses DirectWrite when enabled, or composited native text otherwise.
  On the Performance page, the charts sit on a WinUI card. The summary
  views float on bare Mica, or optionally on acrylic that stays while the
  window is inactive.

It follows Task Manager's own app theme, set in its settings, which can
differ from Windows' mode. It does not require Win32 Modernizer; when both
are installed, Win32 Modernizer 1.0.5 or newer leaves these surfaces to this
mod and keeps styling the dialogs Task Manager opens (Run new task,
Properties, Open/Save). Older Win32 UI Modernizer versions paint Task Manager
themselves, so update it before using both.

The focus outline of keyboard navigation between rows and columns needs
Task Manager's symbols and is x64 only; elsewhere it stays native.

### Compatibility
- **[Task Manager Tab Slide Animation](https://windhawk.net/mods/taskmgr-tab-slide-animation)**
  animates the same page and device switches. Enable only one of the two, or
  turn off this mod's page transitions.
- The navigation pane, page transition and Mica pane features watch Task
  Manager's XAML through XAML Diagnostics. UWPSpy still works with them, but
  it may reset some of their styles for that Task Manager session; reopen
  Task Manager afterwards. A XAML styler mod for Task Manager could restyle
  the same elements.

### Recommended mods
For a complete modern, WinUI-style experience these mods are recommended,
though none of them is required:
- **[Win32 Modernizer](https://windhawk.net/mods/win32-ui-modernizer)** by DanIsOnGit
- **[Registry Editor Modernizer](https://windhawk.net/mods/registry-editor-modernizer)** by DanIsOnGit
- **[Smooth Scroll for Win32](https://windhawk.net/mods/smooth-scroll-win32)** by DanIsOnGit
- **[WinUI Context Menu Animation](https://windhawk.net/mods/winui-context-menu-animation)** by DanIsOnGit
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- MicaPane: true
  $name: Translucent Mica content pane
  $name:pt: Painel de conteúdo Mica semitransparente
  $name:es: Panel de contenido Mica semitransparente
  $description: Uses the same translucent layer as Win32 Modernizer's Mica pane, with the Performance charts on a WinUI card. Requires Windows 11 22H2 or newer and transparency effects enabled.
  $description:pt: Usa a mesma camada semitransparente do painel Mica do Win32 Modernizer, com os gráficos do Desempenho sobre um card WinUI. Requer Windows 11 22H2 ou superior e efeitos de transparência ativados.
  $description:es: Usa la misma capa semitransparente del panel Mica de Win32 Modernizer, con los gráficos de Rendimiento sobre una tarjeta WinUI. Requiere Windows 11 22H2 o posterior y efectos de transparencia activados.
- SummaryAcrylic: true
  $name: Acrylic in the summary views
  $name:pt: Acrílico nas exibições resumidas
  $name:es: Acrílico en las vistas resumidas
  $description: The summary views (only the device list, or only one chart) float on acrylic instead of Mica, also while the window is inactive. Needs the Mica content pane.
  $description:pt: As exibições resumidas (só a lista de dispositivos, ou só um gráfico) flutuam sobre acrílico em vez de Mica, mesmo com a janela inativa. Precisa do painel de conteúdo Mica.
  $description:es: Las vistas resumidas (solo la lista de dispositivos, o solo un gráfico) flotan sobre acrílico en lugar de Mica, incluso con la ventana inactiva. Necesita el panel de contenido Mica.
- RoundedVisuals: true
  $name: WinUI rows, lists, scroll bars and charts
  $name:pt: Linhas, listas, barras de rolagem e gráficos WinUI
  $name:es: Filas, listas, barras de desplazamiento y gráficos WinUI
- AnimatedChevrons: true
  $name: Animated expand chevrons
  $name:pt: Chevrons de expansão animados
  $name:es: Flechas de expansión animadas
- NavigationPaneAnimation: true
  $name: Native navigation pane animation (experimental)
  $name:pt: Animação nativa do painel de navegação (experimental)
  $name:es: Animación nativa del panel de navegación (experimental)
  $description: Opens the menu immediately while animating the content. Keeps the native closing transition.
  $description:pt: Abre o menu imediatamente e anima o conteúdo. Mantém a transição nativa ao recolher.
  $description:es: Abre el menú inmediatamente y anima el contenido. Mantiene la transición nativa al contraer.
- NavigationPaneAdaptive: true
  $name: Adaptive navigation pane
  $name:pt: Painel de navegação adaptável
  $name:es: Panel de navegación adaptable
  $description: Expands the menu in wide windows, unless it was collapsed when Task Manager closed. In narrower ones it opens over the content and closes after choosing a page.
  $description:pt: Expande o menu em janelas largas, a menos que ele estivesse recolhido ao fechar o Gerenciador. Nas mais estreitas, abre sobre o conteúdo e fecha ao escolher uma página.
  $description:es: Expande el menú en ventanas anchas, salvo que estuviera contraído al cerrar el Administrador. En las más estrechas, se abre sobre el contenido y se cierra al elegir una página.
- PageTransitions: true
  $name: Page transitions
  $name:pt: Transições de página
  $name:es: Transiciones de página
  $description: Animates the content entering when the window opens and when switching pages, including Settings and the devices of the Performance page. Native pages need the Mica content pane. Don't enable together with Task Manager Tab Slide Animation, which animates the same switches.
  $description:pt: Anima a entrada do conteúdo ao abrir a janela e ao trocar de página, incluindo as Configurações e os dispositivos da página Desempenho. As páginas nativas precisam do painel de conteúdo Mica. Não ative junto com o Task Manager Tab Slide Animation, que anima as mesmas trocas.
  $description:es: Anima la entrada del contenido al abrir la ventana y al cambiar de página, incluida la Configuración y los dispositivos de la página Rendimiento. Las páginas nativas necesitan el panel de contenido Mica. No lo actives junto con Task Manager Tab Slide Animation, que anima los mismos cambios.
- FocusIndicator: modern
  $name: Focus indicator
  $name:pt: Indicador de foco
  $name:es: Indicador de foco
  $options:
  - modern: Rounded outline
  - hidden: Hidden
  - native: Native
  $options:pt:
  - modern: Contorno arredondado
  - hidden: Oculto
  - native: Nativo
  $options:es:
  - modern: Contorno redondeado
  - hidden: Oculto
  - native: Nativo
- DirectWriteText: false
  $name: DirectWrite text (experimental)
  $name:pt: Texto DirectWrite (experimental)
  $name:es: Texto DirectWrite (experimental)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <vsstyle.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <dcomp.h>
#include <wrl.h>
#include <objidl.h>
#include <gdiplus.h>
#include <dwrite.h>
#include <dwrite_3.h>
#include <wincodec.h>
#include <string>
#include <string_view>
#include <cmath>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <list>
#include <algorithm>
#include <cfloat>
#include <cstdlib>
#include <vector>
#include <array>
#include <new>
#include <utility>
#include <memory>
#include <optional>
#include <ocidl.h>
#include <xamlOM.h>
#include <weakreference.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.Foundation.Numerics.h>

#ifdef _WIN64
#define DUI_STDCALL __cdecl
#else
#define DUI_STDCALL __thiscall
#endif

// Read from the mod's settings (LoadSettings).
struct Settings {
    bool RoundedButtons = true;
    bool AnimatedArrows = true;
    int ModernFocusRect = 0;  // 0 modern, 1 hidden, -1 native
    bool TaskManagerTextDirectWrite = false;
    bool NavigationPaneAnimation = true;
    bool NavigationPaneAdaptive = true;
    bool PageTransitions = true;
};
static Settings g_settings;

// ── Task Manager state ──────────────────────────────────────────────────

static std::atomic<bool> g_directUiUnloading{false};
static std::atomic<bool> g_roundedSelectionHighContrast{false};
static thread_local bool g_glowEntry = false;

static bool SysAnimationsEnabled()
{
    BOOL enabled = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
    return enabled != FALSE;
}

static bool SysHighContrastEnabled()
{
    HIGHCONTRASTW hc = {sizeof(hc)};
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
           (hc.dwFlags & HCF_HIGHCONTRASTON) != 0;
}

static bool RoundedSelectionVisualsEnabled()
{
    return g_settings.RoundedButtons &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

static UINT DpiForPaintHdc(HDC hdc);

// Task Manager has its own app theme and sets DWMWA_USE_IMMERSIVE_DARK_MODE
// on its window to match; DwmSetWindowAttribute_hook bumps the generation.
static std::atomic<uint32_t> g_darkGeneration{1};
static std::atomic<HWND> g_taskManagerWindow{nullptr};

static bool IsSystemDarkMode()
{
    DWORD light = 1, size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    return light == 0;
}

static bool IsHwndDarkMode(HWND hwnd)
{
    struct Entry { HWND root; uint32_t generation; bool dark; };
    static thread_local Entry cache[8];
    HWND root = hwnd ? GetAncestor(hwnd, GA_ROOT) : nullptr;
    if (!root)
        root = g_taskManagerWindow.load(std::memory_order_acquire);
    if (!root)
        return IsSystemDarkMode();
    const uint32_t generation = g_darkGeneration.load(std::memory_order_acquire);
    Entry& slot = cache[(reinterpret_cast<uintptr_t>(root) >> 4) % ARRAYSIZE(cache)];
    if (slot.root == root && slot.generation == generation)
        return slot.dark;
    BOOL dark = FALSE;
    if (FAILED(DwmGetWindowAttribute(root, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark))))
        dark = IsSystemDarkMode();
    slot = {root, generation, dark != FALSE};
    return dark != FALSE;
}

static bool IsWindowDarkMode(HDC hdc)
{
    return IsHwndDarkMode(hdc ? WindowFromDC(hdc) : nullptr);
}

// The shade Task Manager's DirectUI pages sit on in dark mode.
static constexpr COLORREF ExplorerDarkColor = RGB(0x19, 0x19, 0x19);

static COLORREF GetAccentFromPalette(int index);
static COLORREF GetAccentFillDefault(bool dark);

// The selection indicator's accent, in Task Manager's own app theme.
static COLORREF GetAccentIndicator()
{
    return GetAccentFillDefault(IsHwndDarkMode(nullptr));
}
static COLORREF SysLinkTextColor(HDC hdc = nullptr)
{
    return GetAccentFromPalette(IsWindowDarkMode(hdc) ? 0 : 20);
}

// The window painting on this thread (BeginPaint_hook), for list views that
// draw their items into buffered-paint memory DCs.
static thread_local HWND g_tlsPaintHwnd = nullptr;

// Task Manager's own window. Its dialogs (Run new task, Open/Save, file and
// program properties) are left to Win32 Modernizer, whole.
static bool InTaskManagerWindow(HWND hwnd)
{
    const HWND main = g_taskManagerWindow.load(std::memory_order_acquire);
    return hwnd && main && GetAncestor(hwnd, GA_ROOT) == main;
}

// A DirectUI paint of Task Manager's window: inside its BeginPaint, or, for
// the paints DirectUI makes outside one (animation frames, captures), on its
// thread while no other window of it is painting.
static bool TaskManagerPaintScope()
{
    if (g_tlsPaintHwnd)
        return InTaskManagerWindow(g_tlsPaintHwnd);
    const HWND main = g_taskManagerWindow.load(std::memory_order_acquire);
    return main && GetWindowThreadProcessId(main, nullptr) == GetCurrentThreadId();
}

// Whether `module` is among the first callers on the stack: another mod's
// hook of the same function sits between the real caller and this one.
static bool CalledFromModule(HMODULE module)
{
    if (!module)
        return false;
    void* frames[6] = {};
    const USHORT count = RtlCaptureStackBackTrace(1, ARRAYSIZE(frames), frames, nullptr);
    for (USHORT i = 0; i < count; ++i) {
        HMODULE caller = nullptr;
        if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                static_cast<LPCWSTR>(frames[i]), &caller) && caller == module)
            return true;
    }
    return false;
}

static decltype(&SendMessageW) SendMessageW_orig = nullptr;
static decltype(&FillRect) FillRect_orig = nullptr;
static decltype(&DrawTextW) DrawTextW_orig = nullptr;
static decltype(&ExtTextOutW) ExtTextOutW_orig = nullptr;
static decltype(&DrawThemeTextEx) DrawThemeTextEx_orig = nullptr;
static decltype(&DrawThemeText) DrawThemeText_orig = nullptr;
typedef HRESULT(WINAPI* GetThemeClass_t)(HTHEME, LPWSTR, INT);

// The list/header scope also identifies their buffered background paints.
static thread_local HWND t_listPaintHwnd = nullptr;
static thread_local void* t_micaBackgroundElement = nullptr;
static thread_local void* g_duiPaintElement = nullptr;

// A memory DC's LOGPIXELSX is the system DPI, not its window's monitor's:
// those take the DPI of the window being painted.
static UINT DpiForPaintHdc(HDC hdc)
{
    HWND hwnd = hdc ? WindowFromDC(hdc) : nullptr;
    if (!hwnd) hwnd = t_listPaintHwnd ? t_listPaintHwnd : g_tlsPaintHwnd;
    if (!hwnd) hwnd = g_taskManagerWindow.load(std::memory_order_acquire);
    if (hwnd) {
        if (const UINT dpi = GetDpiForWindow(hwnd))
            return dpi;
    }
    if (hdc) {
        const int dpi = GetDeviceCaps(hdc, LOGPIXELSX);
        if (dpi > 0)
            return static_cast<UINT>(dpi);
    }
    return USER_DEFAULT_SCREEN_DPI;
}
static std::atomic<bool> g_micaPaneRequested{true};
static std::atomic<bool> g_summaryAcrylic{true};
static std::atomic<bool> g_micaPaneActive{false};
static std::atomic<bool> g_micaHooksReady{false};
static UINT g_micaRefreshMsg = 0;
static UINT g_cardLayoutMsg = 0;
static UINT g_captionMsg = 0;
static UINT g_micaFrameMsg = 0;
static std::atomic<bool> g_micaFramePosted{false};
static decltype(&DwmSetWindowAttribute) DwmSetWindowAttribute_orig = nullptr;
static decltype(&DwmExtendFrameIntoClientArea) DwmExtendFrameIntoClientArea_orig = nullptr;
static decltype(&SetLayeredWindowAttributes) SetLayeredWindowAttributes_orig = nullptr;
static decltype(&AlphaBlend) AlphaBlend_orig = nullptr;
static decltype(&SetWindowPos) SetWindowPos_orig = nullptr;
static decltype(&DeferWindowPos) DeferWindowPos_orig = nullptr;
static decltype(&MoveWindow) MoveWindow_orig = nullptr;
static decltype(&SetWindowRgn) SetWindowRgn_orig = nullptr;
static std::atomic<bool> g_navigationMotionHooksReady{false};

namespace TaskManagerMicaSurface {
void Refresh(HWND root, bool enabled);
void Schedule(HWND painted = nullptr);
void Follow();
void Unregister();
bool BeginPageTransition();
bool EnterNextPresent();
void CancelTransition();
void SwitchContent(int left);
}
namespace TaskManagerPerformanceCard {
DWORD CardPixel(bool dark);
bool Covers();
bool CoversPoint(LONG x, LONG y);
void Repair(HWND content, DWORD* pixels, int width, int height, bool dark);
bool InnerArea(HWND host, RECT* area, float* radius, DWORD* background, bool dark);
}
namespace TaskManagerMicaXaml {
void Refresh(bool enabled);
void Clear(bool closing = false);
void Start();
void Stop();
bool NativePageActive();
bool PerformancePageActive();
bool NavigationMoving();
bool AdjustNavigationWindow(HWND window,int& x,int& y,int& width,int& height,UINT& flags);
bool AdjustNavigationRegion(HWND window,HRGN& region);
void ReleaseNavigationRegion(HRGN region);
void SummaryViewChanged(bool summary);
}
namespace TaskManagerCharts {
void CompositeMasks(HWND content,DWORD* pixels,int width,int height,bool dark);
}

namespace TaskManagerMica {
// Accessed on the main window's thread; refresh requests are marshalled by
// its existing subclass. Remember subsequent native requests for restoration.
static HWND window = nullptr;
static MARGINS nativeMargins{};
static DWORD nativeBackdrop = 0;
static bool applied = false;
static bool refreshing = false;

// The summary views (device list only, or one chart) drop the caption.
static bool SummaryView(HWND hwnd)
{
    return (GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CAPTION) != WS_CAPTION;
}

// When a summary view drops the caption, DWM keeps showing the caption's
// icon at the top left until the window's frame is rendered again; the
// solid native content hides it, the Mica one does not. A print of the
// window renders it.
static void RefreshCaption(HWND hwnd)
{
    if (!applied || hwnd != window || !SummaryView(hwnd)) return;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return;
    HBITMAP bitmap = CreateCompatibleBitmap(dc, 1, 1);
    if (bitmap) {
        HGDIOBJ old = SelectObject(dc, bitmap);
        PrintWindow(hwnd, dc, 0);
        SelectObject(dc, old);
        DeleteObject(bitmap);
    }
    DeleteDC(dc);
}

// The summary views can float on acrylic. The accent acrylic of Win32
// Modernizer's context menus is refused for a resizable frame, so this is
// DWM's transient window acrylic.
static bool acrylic = false;
// Premultiplied #202020 / #F3F3F3 at 50%, the tint of the desktop acrylic.
static constexpr DWORD AcrylicTintPixel(bool dark)
{
    return dark ? 0x80101010u : 0x807A7A7Au;
}

static void SyncBackdrop(HWND hwnd)
{
    const bool want = applied && hwnd == window && SummaryView(hwnd) &&
        g_summaryAcrylic.load(std::memory_order_acquire);
    if (want == acrylic) return;
    acrylic = want;
    // A restored window already has its native backdrop back.
    if (applied) {
        const DWORD type = want ? 3 : 2; // DWMSBT_TRANSIENTWINDOW, DWMSBT_MAINWINDOW
        DwmSetWindowAttribute_orig(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &type, sizeof(type));
    }
    // The client takes the top border back or gives it up, and the frame
    // shows its real activation again.
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE |
        SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    SendMessageW(hwnd, WM_NCACTIVATE, GetForegroundWindow() == hwnd, 0);
}
static bool Enabled()
{
    return g_micaPaneActive.load(std::memory_order_acquire) &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

static bool TransparencyEnabled()
{
    DWORD enabled = 1, bytes = sizeof(enabled);
    RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &enabled, &bytes);
    return enabled != 0;
}

static void Refresh(HWND hwnd, bool restore = false)
{
    if (refreshing || !DwmSetWindowAttribute_orig || !DwmExtendFrameIntoClientArea_orig)
        return;
    refreshing = true;
    struct RefreshGuard { ~RefreshGuard() { refreshing = false; } } guard;
    if (window != hwnd) {
        window = hwnd;
        nativeMargins = {};
        applied = false;
        acrylic = false;
    }
    const bool want = !restore && g_micaHooksReady.load(std::memory_order_acquire) &&
        g_micaPaneRequested.load(std::memory_order_acquire) &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !SysHighContrastEnabled() && TransparencyEnabled();
    if (want && !applied) {
        DWORD backdrop = 0;
        // This attribute is supported on Windows 11 22H2 and later.
        if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                &backdrop, sizeof(backdrop))))
            return;
        nativeBackdrop = backdrop;
        const DWORD mica = 2; // DWMSBT_MAINWINDOW
        const MARGINS full{-1, -1, -1, -1};
        const HRESULT material = DwmSetWindowAttribute_orig(hwnd,
            DWMWA_SYSTEMBACKDROP_TYPE, &mica, sizeof(mica));
        if (FAILED(material)) {
            Wh_Log(L"Mica pane: backdrop failed hr=0x%08lX", material);
            return;
        }
        const HRESULT frame = DwmExtendFrameIntoClientArea_orig(hwnd, &full);
        if (FAILED(frame)) {
            const HRESULT rollback = DwmSetWindowAttribute_orig(hwnd,
                DWMWA_SYSTEMBACKDROP_TYPE, &nativeBackdrop, sizeof(nativeBackdrop));
            Wh_Log(L"Mica pane: frame failed hr=0x%08lX rollback=0x%08lX", frame, rollback);
            return;
        }
        applied = true;
        g_micaPaneActive.store(true, std::memory_order_release);
    } else if (!want && applied) {
        g_micaPaneActive.store(false, std::memory_order_release);
        const HRESULT frame = DwmExtendFrameIntoClientArea_orig(hwnd, &nativeMargins);
        const HRESULT material = DwmSetWindowAttribute_orig(hwnd,
            DWMWA_SYSTEMBACKDROP_TYPE, &nativeBackdrop, sizeof(nativeBackdrop));
        if (FAILED(frame) || FAILED(material))
            Wh_Log(L"Mica pane: restore failed frame=0x%08lX backdrop=0x%08lX", frame, material);
        applied = false;
    }
    SyncBackdrop(hwnd);
    TaskManagerMicaXaml::Refresh(Enabled());
    if (Enabled() || g_settings.NavigationPaneAnimation || g_settings.NavigationPaneAdaptive)
        TaskManagerMicaXaml::Start();
    TaskManagerMicaSurface::Refresh(hwnd, Enabled());
    RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

static bool BaseColor(COLORREF color)
{
    return IsHwndDarkMode(nullptr) ? color == ExplorerDarkColor
        : color == RGB(255, 255, 255);
}

static bool PaintScope(HDC dc)
{
    if (!Enabled() || !dc)
        return false;
    HWND owner = WindowFromDC(dc);
    if (!owner)
        owner = t_listPaintHwnd ? t_listPaintHwnd : g_tlsPaintHwnd;
    if (!owner && (t_micaBackgroundElement || g_duiPaintElement) && TaskManagerPaintScope())
        return true;
    if (!InTaskManagerWindow(owner))
        return false;
    wchar_t cls[64]{};
    if (!GetClassNameW(owner, cls, ARRAYSIZE(cls)))
        return false;
    return !wcscmp(cls, L"DirectUIHWND") || !wcscmp(cls, L"CtrlNotifySink") ||
        !wcscmp(cls, WC_LISTVIEWW) || !wcscmp(cls, WC_HEADERW) ||
        !wcscmp(cls, L"ScrollBar");
}

// DOCUMENTED EXCEPTION: an exact BGRA replacement is required here. A
// source-over fill accumulates opacity, and ordinary GDI erases the alpha.
// These are Win32 Modernizer's premultiplied LayerFillColorDefault pixels.
static bool WritePixel(HDC dc, const RECT& rect, DWORD pixel)
{
    if (rect.right <= rect.left || rect.bottom <= rect.top)
        return true;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = info.bmiHeader.biHeight = 1;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    const int result = StretchDIBits(dc, rect.left, rect.top,
        rect.right - rect.left, rect.bottom - rect.top, 0, 0, 1, 1,
        &pixel, &info, DIB_RGB_COLORS, SRCCOPY);
    return result != 0 && result != GDI_ERROR;
}

static constexpr DWORD PanePixel(bool dark, bool secondary = false)
{
    return secondary ? (dark ? 0x731A1A1Au : 0xB3B3B3B3u)
                     : (dark ? 0x4C111111u : 0x80808080u);
}

static bool WritePane(HDC dc, const RECT& rect, bool secondary = false)
{
    const bool dark = IsWindowDarkMode(dc);
    // Inside the Performance charts card, the base is the card.
    return WritePixel(dc, rect, !secondary && TaskManagerPerformanceCard::Covers()
        ? TaskManagerPerformanceCard::CardPixel(dark) : PanePixel(dark,secondary));
}

static constexpr DWORD PremultipliedPixel(COLORREF color, BYTE alpha)
{
    const auto channel = [alpha](DWORD value) { return (value * alpha + 127) / 255; };
    return (DWORD(alpha) << 24) | (channel(GetRValue(color)) << 16) |
        (channel(GetGValue(color)) << 8) | channel(GetBValue(color));
}
static bool PaintFill(HDC dc, const RECT& rect, DWORD color, bool useAlpha);

static bool PaintBase(HDC dc, LPCRECT rect, COLORREF color)
{
    return rect && PaintScope(dc) && BaseColor(color) && WritePane(dc, *rect);
}

static bool PaintTextBackground(HDC dc, LPCRECT rect, COLORREF color)
{
    return PaintBase(dc,rect,color) || (rect && color != CLR_INVALID && PaintScope(dc) &&
        WritePixel(dc,*rect,PremultipliedPixel(color,255)));
}
}

namespace TaskManagerMicaSurface {
static constexpr wchar_t kClass[] = L"TaskManagerModernizer.MicaSurface";
static UINT presentMessage = 0;
static ATOM windowClass = 0;
static HMODULE module = nullptr;
static bool copying = false;

struct OpaqueBlendBuffer {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    ~OpaqueBlendBuffer() { Release(); }
    void Release()
    {
        if (dc) GdiFlush();
        if (previous) SelectObject(dc, previous);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr; bitmap = nullptr; previous = nullptr; pixels = nullptr;
        width = height = 0;
    }
    bool Ensure(int w, int h)
    {
        if (w == width && h == height && dc) return true;
        if (w <= 0 || h <= 0 || w > 16384 || h > 16384 ||
            static_cast<size_t>(w)*h > 32u*1024u*1024u) return false;
        Release();
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = w;
        info.bmiHeader.biHeight = -h;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* bits = nullptr;
        bitmap = CreateDIBSection(nullptr,&info,DIB_RGB_COLORS,&bits,nullptr,0);
        dc = bitmap ? CreateCompatibleDC(nullptr) : nullptr;
        if (!dc || !bits) { Release(); return false; }
        previous = SelectObject(dc,bitmap);
        if (!previous || previous == HGDI_ERROR) { previous = nullptr; Release(); return false; }
        pixels = static_cast<DWORD*>(bits);
        width = w; height = h;
        return true;
    }
    bool Blend(HDC target, int x, int y, int w, int h, HDC source,
        int sx, int sy, int sw, int sh, BLENDFUNCTION function)
    {
        if (!AlphaBlend_orig || !Ensure(sw,sh)) return false;
        if (!BitBlt(dc,0,0,sw,sh,source,sx,sy,SRCCOPY) || !GdiFlush()) return false;
        // Captured theme frames already have meaningful alpha. Preserve
        // their native RGBA interpolation; only color sources lack alpha.
        for (size_t i=0,count=static_cast<size_t>(sw)*sh;i<count;++i)
            if (pixels[i] >> 24) return false;
        for (size_t i=0,count=static_cast<size_t>(sw)*sh;i<count;++i) pixels[i] |= 0xFF000000u;
        function.AlphaFormat = AC_SRC_ALPHA;
        return AlphaBlend_orig(target,x,y,w,h,dc,0,0,sw,sh,function) != FALSE;
    }
};

// Signed distance from a point to a rounded rectangle's edge, negative inside.
static float RoundedDistance(float x, float y, const RECT& rect, float radius)
{
    const float halfWidth = (rect.right - rect.left) * .5f, halfHeight = (rect.bottom - rect.top) * .5f;
    const float r = (std::min)({radius, halfWidth, halfHeight});
    const float qx = std::fabs(x - (rect.left + halfWidth)) - (halfWidth - r);
    const float qy = std::fabs(y - (rect.top + halfHeight)) - (halfHeight - r);
    const float ox = (std::max)(qx, 0.f), oy = (std::max)(qy, 0.f);
    return std::sqrt(ox * ox + oy * oy) + (std::min)((std::max)(qx, qy), 0.f) - r;
}

// The renderer's content is a DirectComposition tree over its transparent
// layered window: a base layer with the frame and, during a page transition,
// the content layers above it. The base then shows only the pane, so the Mica
// pane stays still and only the content moves. Every visible change is one
// commit: the layered window and the tree reach the screen in separate frames.
struct PageTransition {
    Microsoft::WRL::ComPtr<ID3D11Device> d3d;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
    Microsoft::WRL::ComPtr<IDCompositionDevice> device;
    Microsoft::WRL::ComPtr<IDCompositionTarget> target;
    Microsoft::WRL::ComPtr<IDCompositionVisual> root, base, layers, oldVisual, newVisual;
    Microsoft::WRL::ComPtr<IDCompositionEffectGroup> oldEffect, newEffect;
    Microsoft::WRL::ComPtr<IDCompositionSurface> frameSurface, oldSurface, newSurface;
    int frameWidth = 0, frameHeight = 0;
    int width = 0, height = 0;
    bool layersShown = false;
    // The frame presented before the latest one: Task Manager can present
    // the new page just before the page change is reported.
    std::vector<DWORD> prior, scratch;
    // The page fading out: Task Manager may repaint it after the switch.
    std::vector<DWORD> old;
    ULONGLONG lastAt = 0;
    OpaqueBlendBuffer pane;
    bool active = false, revealed = false;
    ULONGLONG start = 0, revealAt = 0;
    float distance = 0;
    // Outside this area the frame stays native: a device switch on the
    // Performance page moves only the inside of its charts card, over the
    // card. Empty: the whole page moves over the pane.
    RECT area{};
    float radius = 0;
    DWORD background = 0;
};

struct Surface {
    HWND source = nullptr;
    HWND renderer = nullptr;
    HWND root = nullptr;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ previousBitmap = nullptr;
    DWORD* pixels = nullptr;
    int width = 0, height = 0;
    COLORREF nativeKey = 0;
    BYTE nativeAlpha = 255;
    DWORD nativeFlags = 0;
    bool dimmed = false;
    bool pending = false;
    bool presented = false;
    // Returning from a XAML page: the next frame enters like a new window.
    bool enterNext = false;
    // The content's left edge after a device switch seen while painting, or -1.
    int switchLeft = -1;
    std::unique_ptr<PageTransition> transition;
    // The size the layered window was cleared at, while the tree shows the frame.
    SIZE cleared{};
    ULONGLONG composeRetryAt = 0;
    // Taskmgr hides the host (alpha 0) while the navigation pane moves. Keep
    // it at alpha 1 then, so its relayout can still be captured.
    bool transitionHidden = false;
    ULONGLONG transitionHiddenAt = 0;
    RECT position{};
    HDC fillDC = nullptr;
    HBITMAP fillBitmap = nullptr;
    HGDIOBJ previousFillBitmap = nullptr;
    DWORD* fillPixel = nullptr;
    OpaqueBlendBuffer opaqueBlend;

    bool BlendFill(HDC target, const RECT& rect, DWORD pixel)
    {
        if (!fillDC) {
            BITMAPINFO info{};
            info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            info.bmiHeader.biWidth = info.bmiHeader.biHeight = 1;
            info.bmiHeader.biPlanes = 1;
            info.bmiHeader.biBitCount = 32;
            void* bits = nullptr;
            fillBitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
            fillDC = fillBitmap ? CreateCompatibleDC(nullptr) : nullptr;
            if (!fillDC || !bits) {
                if (fillDC) DeleteDC(fillDC);
                if (fillBitmap) DeleteObject(fillBitmap);
                fillDC = nullptr;
                fillBitmap = nullptr;
                return false;
            }
            previousFillBitmap = SelectObject(fillDC, fillBitmap);
            if (!previousFillBitmap || previousFillBitmap == HGDI_ERROR) {
                previousFillBitmap = nullptr;
                DeleteDC(fillDC);
                DeleteObject(fillBitmap);
                fillDC = nullptr;
                fillBitmap = nullptr;
                return false;
            }
            fillPixel = static_cast<DWORD*>(bits);
            *fillPixel = 0;
        }
        if (*fillPixel != pixel) {
            GdiFlush();
            *fillPixel = pixel;
        }
        const BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        return AlphaBlend_orig && AlphaBlend_orig(target, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, fillDC, 0, 0, 1, 1, blend) != FALSE;
    }

    void RestoreSource()
    {
        if (dimmed && IsWindow(source) && SetLayeredWindowAttributes_orig) {
            if (!SetLayeredWindowAttributes_orig(source, nativeKey, nativeAlpha, nativeFlags))
                Wh_Log(L"Mica pane: native host restore failed error=%lu", GetLastError());
        }
        dimmed = false;
    }
    void ReleaseBitmap()
    {
        if (previousBitmap) SelectObject(dc, previousBitmap);
        if (bitmap) DeleteObject(bitmap);
        if (dc) DeleteDC(dc);
        dc = nullptr;
        bitmap = nullptr;
        previousBitmap = nullptr;
        pixels = nullptr;
        width = height = 0;
    }
    ~Surface()
    {
        transition.reset(); // Before its target window.
        if (renderer) DestroyWindow(renderer);
        RestoreSource();
        ReleaseBitmap();
        if (fillDC) GdiFlush();
        if (previousFillBitmap) SelectObject(fillDC, previousFillBitmap);
        if (fillBitmap) DeleteObject(fillBitmap);
        if (fillDC) DeleteDC(fillDC);
    }
};
static Surface* surface = nullptr; // Owned by the main window's UI thread.

static DWORD RepairPixel(DWORD pixel)
{
    const DWORD alpha = pixel >> 24;
    // Legacy GDI erases alpha. Preserve its opaque ink/heatmaps; the pane
    // and composited text already carry valid premultiplied pixels.
    return !alpha || (pixel & 255) > alpha || ((pixel >> 8) & 255) > alpha ||
        ((pixel >> 16) & 255) > alpha ? pixel | 0xFF000000u : pixel;
}

static bool NativeHidden(Surface& state)
{
    if (!(state.nativeFlags & LWA_ALPHA) || state.nativeAlpha) return false;
    if (state.transitionHidden && TaskManagerMicaXaml::NativePageActive() &&
        GetTickCount64() - state.transitionHiddenAt < 2000)
        return false;
    // The transition hide outlived the pane motion: apply it natively.
    if (state.transitionHidden && state.dimmed && SetLayeredWindowAttributes_orig &&
        SetLayeredWindowAttributes_orig(state.source, state.nativeKey, 0, state.nativeFlags))
        state.dimmed = false;
    state.transitionHidden = false;
    return true;
}

// The copy sits directly above the native host, so XAML islands above the
// host (the navigation pane opening over the content) stay above it too.
static void PlaceRenderer(Surface& state, const RECT& position, bool force)
{
    const HWND above = GetWindow(state.source, GW_HWNDPREV);
    const bool ordered = above == state.renderer;
    if (ordered && !force && EqualRect(&state.position, &position)) return;
    SetWindowPos(state.renderer, ordered ? nullptr : above ? above : HWND_TOP,
        position.left, position.top, 0, 0,
        SWP_NOACTIVATE | SWP_NOSIZE | (ordered ? SWP_NOZORDER : 0));
    state.position = position;
}

static bool Resize(Surface& state, int width, int height)
{
    if (state.width == width && state.height == height && state.dc)
        return true;
    state.ReleaseBitmap();
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384 ||
        static_cast<size_t>(width) * height > 32u * 1024u * 1024u)
        return false;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    state.bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    state.dc = state.bitmap ? CreateCompatibleDC(nullptr) : nullptr;
    if (!state.dc || !bits) { state.ReleaseBitmap(); return false; }
    state.previousBitmap = SelectObject(state.dc, state.bitmap);
    if (!state.previousBitmap || state.previousBitmap == HGDI_ERROR) {
        state.previousBitmap = nullptr;
        state.ReleaseBitmap();
        return false;
    }
    state.pixels = static_cast<DWORD*>(bits);
    state.width = width;
    state.height = height;
    return true;
}

static constexpr UINT_PTR kTransitionTimer = 1;
// EntranceNavigationTransitionInfo (microsoft-ui-xaml ThemeTransitions.cpp):
// the old page fades out in 150 ms, then the new one rises 140 px in 300 ms.
static constexpr ULONGLONG kFadeMs = 150, kSlideMs = 300, kRevealTimeoutMs = 1000;
// The old page fades to this, not to 0: a visual whose effect opacity
// reaches ~0 is shown at full opacity for one frame before it is culled.
static constexpr float kFaded = 0.01f;

static bool TransitionsEnabled()
{
    return g_settings.PageTransitions && TaskManagerMica::Enabled() && SysAnimationsEnabled();
}

static bool UpdateRenderer(Surface& state, HDC dc)
{
    state.cleared = {};
    SIZE size{state.width, state.height};
    POINT origin{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    return UpdateLayeredWindow(state.renderer, nullptr, nullptr, &size, dc,
        &origin, 0, &blend, ULW_ALPHA) != FALSE;
}

// Sizes the layered window to the frame with transparent pixels: the
// composition tree above it shows the frame.
static bool ClearRenderer(Surface& state)
{
    if (state.cleared.cx == state.width && state.cleared.cy == state.height) return true;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = state.width;
    info.bmiHeader.biHeight = -state.height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    const HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    const HDC dc = bitmap ? CreateCompatibleDC(nullptr) : nullptr;
    HGDIOBJ previous = dc ? SelectObject(dc, bitmap) : nullptr;
    if (previous == HGDI_ERROR) previous = nullptr;
    const bool ok = previous && UpdateRenderer(state, dc);
    if (previous) SelectObject(dc, previous);
    if (dc) DeleteDC(dc);
    if (bitmap) DeleteObject(bitmap);
    if (ok) state.cleared = {state.width, state.height};
    return ok;
}

// Premultiplied source-over.
static DWORD OverPixel(DWORD top, DWORD bottom)
{
    const DWORD keep = 255 - (top >> 24);
    DWORD out = 0;
    for (int shift = 0; shift < 32; shift += 8)
        out |= (std::min<DWORD>)(255, ((top >> shift) & 255) + (((bottom >> shift) & 255) * keep + 127) / 255) << shift;
    return out;
}

// Recovers the content drawn over the uniform pane P: A = C + P(1 - Ca).
static void Uncomposite(const DWORD* frame, DWORD* content, size_t count, DWORD pane)
{
    const int pa = pane >> 24;
    const int pc[3] = {int(pane & 255), int((pane >> 8) & 255), int((pane >> 16) & 255)};
    for (size_t i = 0; i < count; ++i) {
        const DWORD pixel = frame[i];
        const int alpha = pixel >> 24;
        if (pixel == pane) { content[i] = 0; continue; }
        if (alpha <= pa) { content[i] = pixel; continue; }
        const int ca = std::min(255, ((alpha - pa) * 255 + (255 - pa) / 2) / (255 - pa));
        DWORD out = DWORD(ca) << 24;
        for (int c = 0; c < 3; ++c) {
            const int value = int((pixel >> (8 * c)) & 255) - (pc[c] * (255 - ca) + 127) / 255;
            out |= DWORD(std::clamp(value, 0, ca)) << (8 * c);
        }
        content[i] = out;
    }
}

// The y value of a CSS-style cubic bezier easing at x.
static double Ease(double x1, double y1, double x2, double y2, double x)
{
    const auto curve = [](double a, double b, double s) {
        return 3 * (1 - s) * (1 - s) * s * a + 3 * (1 - s) * s * s * b + s * s * s;
    };
    double low = 0, high = 1, s = x;
    for (int i = 0; i < 40; ++i) {
        s = (low + high) / 2;
        if (curve(x1, x2, s) < x) low = s; else high = s;
    }
    return curve(y1, y2, s);
}

// Hermite segments of an eased ramp, in seconds.
static void AddEase(IDCompositionAnimation* animation, double begin, double duration,
    float from, float to, double x1, double y1, double x2, double y2)
{
    constexpr int kSegments = 16;
    const double step = duration / kSegments, epsilon = 1e-4;
    const auto value = [&](double t) {
        return from + (to - from) * Ease(x1, y1, x2, y2, std::clamp(t / duration, 0.0, 1.0));
    };
    const auto slope = [&](double t) {
        const double a = std::max(0.0, t - epsilon * duration), b = std::min(duration, t + epsilon * duration);
        return (value(b) - value(a)) / (b - a);
    };
    for (int i = 0; i < kSegments; ++i) {
        const double t0 = i * step, t1 = t0 + step;
        const double v0 = value(t0), v1 = value(t1), m0 = slope(t0), m1 = slope(t1);
        const double c = (3 * (v1 - v0) / step - 2 * m0 - m1) / step;
        const double d = (2 * (v0 - v1) / step + m0 + m1) / (step * step);
        animation->AddCubic(begin + t0, float(v0), float(m0), float(c), float(d));
    }
}

static bool EnsureComposition(Surface& state, PageTransition& t)
{
    using Microsoft::WRL::ComPtr;
    if (!t.device) {
        if (GetTickCount64() < state.composeRetryAt) return false;
        const UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0,
            D3D11_SDK_VERSION, &t.d3d, nullptr, &t.context);
        if (FAILED(hr))
            hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, nullptr, 0,
                D3D11_SDK_VERSION, &t.d3d, nullptr, &t.context);
        ComPtr<IDXGIDevice> dxgi;
        if (SUCCEEDED(hr)) hr = t.d3d.As(&dxgi);
        if (SUCCEEDED(hr)) hr = DCompositionCreateDevice(dxgi.Get(), __uuidof(IDCompositionDevice),
            reinterpret_cast<void**>(t.device.GetAddressOf()));
        if (SUCCEEDED(hr)) hr = t.device->CreateTargetForHwnd(state.renderer, TRUE, &t.target);
        if (SUCCEEDED(hr)) hr = t.device->CreateVisual(&t.root);
        if (SUCCEEDED(hr)) hr = t.device->CreateVisual(&t.base);
        if (SUCCEEDED(hr)) hr = t.device->CreateVisual(&t.layers);
        if (SUCCEEDED(hr)) hr = t.device->CreateVisual(&t.oldVisual);
        if (SUCCEEDED(hr)) hr = t.device->CreateVisual(&t.newVisual);
        if (SUCCEEDED(hr)) hr = t.device->CreateEffectGroup(&t.oldEffect);
        if (SUCCEEDED(hr)) hr = t.device->CreateEffectGroup(&t.newEffect);
        if (SUCCEEDED(hr)) hr = t.oldVisual->SetEffect(t.oldEffect.Get());
        if (SUCCEEDED(hr)) hr = t.newVisual->SetEffect(t.newEffect.Get());
        if (SUCCEEDED(hr)) hr = t.root->AddVisual(t.base.Get(), FALSE, nullptr);
        if (SUCCEEDED(hr)) hr = t.layers->AddVisual(t.oldVisual.Get(), FALSE, nullptr);
        if (SUCCEEDED(hr)) hr = t.layers->AddVisual(t.newVisual.Get(), TRUE, t.oldVisual.Get());
        if (SUCCEEDED(hr)) hr = t.target->SetRoot(t.root.Get());
        if (FAILED(hr)) {
            Wh_Log(L"Page transition: composition hr=0x%08lX", hr);
            t.target.Reset(); t.device.Reset(); t.context.Reset(); t.d3d.Reset();
            t.root.Reset(); t.base.Reset(); t.layers.Reset(); t.oldVisual.Reset(); t.newVisual.Reset();
            t.oldEffect.Reset(); t.newEffect.Reset();
            state.composeRetryAt = GetTickCount64() + 5000;
            return false;
        }
    }
    if (t.frameWidth != state.width || t.frameHeight != state.height || !t.frameSurface) {
        t.frameSurface.Reset();
        t.frameWidth = t.frameHeight = 0;
        HRESULT hr = t.device->CreateSurface(state.width, state.height, DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_PREMULTIPLIED, &t.frameSurface);
        if (SUCCEEDED(hr)) hr = t.base->SetContent(t.frameSurface.Get());
        if (FAILED(hr)) {
            Wh_Log(L"Mica pane: frame surface hr=0x%08lX", hr);
            t.frameSurface.Reset();
            return false;
        }
        t.frameWidth = state.width;
        t.frameHeight = state.height;
    }
    return true;
}

// The content layers' surfaces, kept at the frame's size once used.
static bool EnsureLayers(Surface& state, PageTransition& t)
{
    if (!EnsureComposition(state, t)) return false;
    if (t.width != state.width || t.height != state.height || !t.oldSurface) {
        t.oldSurface.Reset(); t.newSurface.Reset();
        t.width = t.height = 0;
        HRESULT hr = t.device->CreateSurface(state.width, state.height, DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_PREMULTIPLIED, &t.oldSurface);
        if (SUCCEEDED(hr)) hr = t.device->CreateSurface(state.width, state.height, DXGI_FORMAT_B8G8R8A8_UNORM,
            DXGI_ALPHA_MODE_PREMULTIPLIED, &t.newSurface);
        if (FAILED(hr)) {
            Wh_Log(L"Page transition: surface hr=0x%08lX", hr);
            t.oldSurface.Reset(); t.newSurface.Reset();
            return false;
        }
        t.width = state.width;
        t.height = state.height;
    }
    return true;
}

// Replaces a surface's pixels; they reach the screen with the next commit.
static bool Draw(Surface& state, PageTransition& t, IDCompositionSurface* target, const DWORD* pixels)
{
    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    POINT offset{};
    HRESULT hr = target->BeginDraw(nullptr, __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(texture.GetAddressOf()), &offset);
    if (FAILED(hr)) { Wh_Log(L"Page transition: draw hr=0x%08lX", hr); return false; }
    const D3D11_BOX box{UINT(offset.x), UINT(offset.y), 0,
        UINT(offset.x + state.width), UINT(offset.y + state.height), 1};
    t.context->UpdateSubresource(texture.Get(), 0, &box, pixels, state.width * 4, 0);
    hr = target->EndDraw();
    return SUCCEEDED(hr);
}

// A content layer: the frame without the pane under it.
static bool Upload(Surface& state, PageTransition& t, IDCompositionSurface* target, const DWORD* frame)
{
    const size_t count = static_cast<size_t>(state.width) * state.height;
    if (t.scratch.size() != count) t.scratch.assign(count, 0);
    Uncomposite(frame, t.scratch.data(), count, t.background);
    // Only the area's content moves: what surrounds it in the frame, such as
    // the card's stroke, stays in the pane buffer.
    if (!IsRectEmpty(&t.area)) {
        const LONG r = static_cast<LONG>(std::ceil(t.radius));
        for (LONG y = 0; y < state.height; ++y) {
            DWORD* row = t.scratch.data() + static_cast<size_t>(y) * state.width;
            if (y < t.area.top || y >= t.area.bottom) { std::fill_n(row, state.width, 0); continue; }
            std::fill(row, row + t.area.left, 0);
            std::fill(row + t.area.right, row + state.width, 0);
            if (y >= t.area.top + r && y < t.area.bottom - r) continue;
            for (LONG x = t.area.left; x < t.area.right; ++x)
                if ((x < t.area.left + r || x >= t.area.right - r) &&
                    RoundedDistance(x + .5f, y + .5f, t.area, t.radius) > -.5f)
                    row[x] = 0;
        }
    }
    return Draw(state, t, target, t.scratch.data());
}

// Remembers the frame about to be replaced, so a switch reported just after
// the new page was presented still fades the old page out.
static void SaveFrame(Surface& state, int width, int height)
{
    if (!TransitionsEnabled() || !state.presented || !state.pixels ||
        width != state.width || height != state.height) {
        if (state.transition && !state.transition->active) {
            std::vector<DWORD>().swap(state.transition->prior);
            std::vector<DWORD>().swap(state.transition->scratch);
        }
        return;
    }
    if (!state.transition) state.transition = std::make_unique<PageTransition>();
    auto& prior = state.transition->prior;
    prior.assign(state.pixels, state.pixels + static_cast<size_t>(width) * height);
}

static bool ShowLayers(PageTransition& t, bool show)
{
    if (t.layersShown == show) return true;
    const HRESULT hr = show ? t.root->AddVisual(t.layers.Get(), TRUE, t.base.Get()) :
        t.root->RemoveVisual(t.layers.Get());
    if (SUCCEEDED(hr)) t.layersShown = show;
    return SUCCEEDED(hr);
}

// The window takes the frame's size after the commit, so a larger frame is
// already in place when the window grows.
static bool Commit(Surface& state, PageTransition& t)
{
    return SUCCEEDED(t.device->Commit()) && ClearRenderer(state);
}

// Back to the layered window alone, after a composition failure. The device
// may be lost: it is recreated with the next frame.
static bool DropComposition(Surface& state)
{
    auto* t = state.transition.get();
    if (!t) return false;
    t->active = false;
    KillTimer(state.renderer, kTransitionTimer);
    const bool shown = state.dc && IsWindow(state.renderer) && UpdateRenderer(state, state.dc);
    if (t->target) t->target->SetRoot(nullptr);
    if (t->device) t->device->Commit();
    state.composeRetryAt = GetTickCount64() + 5000;
    auto prior = std::move(t->prior);
    const ULONGLONG lastAt = t->lastAt;
    state.transition = std::make_unique<PageTransition>();
    state.transition->prior = std::move(prior);
    state.transition->lastAt = lastAt;
    return shown;
}

static PageTransition* Composition(Surface& state)
{
    if (!state.transition) state.transition = std::make_unique<PageTransition>();
    auto& t = *state.transition;
    if (EnsureComposition(state, t)) return &t;
    if (t.device) DropComposition(state);
    return nullptr;
}

// The latest frame alone, without content layers.
static bool ShowFrame(Surface& state)
{
    auto* t = Composition(state);
    if (!t) return UpdateRenderer(state, state.dc);
    if (Draw(state, *t, t->frameSurface.Get(), state.pixels) && ShowLayers(*t, false) && Commit(state, *t))
        return true;
    return DropComposition(state);
}

// `show`: the latest frame replaces the transition in one commit. Otherwise
// the caller presents next, and its commit removes the transition.
static void FinishTransition(Surface& state, bool show)
{
    auto* t = state.transition.get();
    if (!t || !t->active) return;
    t->active = false;
    KillTimer(state.renderer, kTransitionTimer);
    std::vector<DWORD>().swap(t->old);
    if (show && state.pixels && IsWindow(state.renderer)) ShowFrame(state);
}

void CancelTransition()
{
    if (surface) FinishTransition(*surface, true);
}

static bool Reveal(Surface& state, PageTransition& t, ULONGLONG delay, bool commit = true)
{
    using Microsoft::WRL::ComPtr;
    const double begin = delay / 1000.0;
    ComPtr<IDCompositionAnimation> opacity, offset;
    if (FAILED(t.device->CreateAnimation(&offset))) return false;
    if (delay) {
        if (FAILED(t.device->CreateAnimation(&opacity))) return false;
        opacity->AddCubic(0, 0, 0, 0, 0);
        opacity->End(begin, 1);
        offset->AddCubic(0, t.distance, 0, 0, 0);
    }
    AddEase(offset.Get(), begin, kSlideMs / 1000.0, t.distance, 0, 0.1, 0.9, 0.2, 1.0);
    offset->End(begin + kSlideMs / 1000.0, 0);
    const HRESULT hr = opacity ? t.newEffect->SetOpacity(opacity.Get()) : t.newEffect->SetOpacity(1.0f);
    if (FAILED(hr) || FAILED(t.newVisual->SetOffsetY(offset.Get())) || (commit && !Commit(state, t)))
        return false;
    t.revealed = true;
    t.revealAt = GetTickCount64() + delay;
    return true;
}

// What the moving content shows over: its background in its area, and the
// latest frame around it.
static void FillPane(Surface& state, PageTransition& t)
{
    const size_t width = static_cast<size_t>(state.width);
    if (IsRectEmpty(&t.area)) { std::fill_n(t.pane.pixels, width * state.height, t.background); return; }
    std::copy_n(state.pixels, width * state.height, t.pane.pixels);
    const LONG r = static_cast<LONG>(std::ceil(t.radius));
    for (LONG y = t.area.top; y < t.area.bottom; ++y) {
        DWORD* row = t.pane.pixels + y * width;
        const bool band = y < t.area.top + r || y >= t.area.bottom - r;
        for (LONG x = t.area.left; x < t.area.right; ++x) {
            const bool corner = band && (x < t.area.left + r || x >= t.area.right - r);
            if (!corner || RoundedDistance(x + .5f, y + .5f, t.area, t.radius) <= -.5f)
                row[x] = t.background;
        }
    }
}

static PageTransition* StartTransition(Surface& state, const RECT* area = nullptr,
    float radius = 0, DWORD background = 0)
{
    if (!state.transition) state.transition = std::make_unique<PageTransition>();
    auto& t = *state.transition;
    if (!EnsureLayers(state, t) || !t.pane.Ensure(state.width, state.height)) return nullptr;
    const RECT frame{0, 0, state.width, state.height};
    t.area = {};
    t.radius = 0;
    t.background = TaskManagerMica::PanePixel(IsHwndDarkMode(state.root));
    if (area && IntersectRect(&t.area, area, &frame)) {
        t.radius = radius;
        t.background = background;
    }
    FillPane(state, t);
    HRESULT clip = S_OK;
    if (IsRectEmpty(&t.area)) {
        clip = t.layers->SetClip(static_cast<IDCompositionClip*>(nullptr));
    } else {
        Microsoft::WRL::ComPtr<IDCompositionRectangleClip> rounded;
        clip = t.device->CreateRectangleClip(&rounded);
        if (SUCCEEDED(clip)) {
            rounded->SetLeft(float(t.area.left));
            rounded->SetTop(float(t.area.top));
            rounded->SetRight(float(t.area.right));
            rounded->SetBottom(float(t.area.bottom));
            rounded->SetTopLeftRadiusX(t.radius); rounded->SetTopLeftRadiusY(t.radius);
            rounded->SetTopRightRadiusX(t.radius); rounded->SetTopRightRadiusY(t.radius);
            rounded->SetBottomLeftRadiusX(t.radius); rounded->SetBottomLeftRadiusY(t.radius);
            rounded->SetBottomRightRadiusX(t.radius); rounded->SetBottomRightRadiusY(t.radius);
            clip = t.layers->SetClip(rounded.Get());
        }
    }
    if (FAILED(clip)) return nullptr;
    const UINT dpi = GetDpiForWindow(state.root);
    t.distance = 140.0f * (dpi ? dpi : 96) / 96.0f;
    t.revealed = false;
    t.start = GetTickCount64();
    return &t;
}

static void FailTransition(Surface& state)
{
    DropComposition(state);
}

// Window opening, or returning from a XAML page: only the new page enters.
static bool BeginEntrance(Surface& state)
{
    auto* t = StartTransition(state);
    if (!t) return false;
    t->active = true;
    if (!Upload(state, *t, t->newSurface.Get(), state.pixels) ||
        FAILED(t->oldVisual->SetContent(nullptr)) ||
        FAILED(t->newVisual->SetContent(t->newSurface.Get())) ||
        FAILED(t->newEffect->SetOpacity(0.0f)) ||
        FAILED(t->newVisual->SetOffsetY(t->distance)) ||
        !Draw(state, *t, t->frameSurface.Get(), t->pane.pixels) || !ShowLayers(*t, true) ||
        !Reveal(state, *t, 0)) {
        FailTransition(state);
        return true;
    }
    SetTimer(state.renderer, kTransitionTimer, 16, nullptr);
    return true;
}

// The old page fades out, then the new one enters. `early`: the new page
// is already the latest frame, and the old one is the frame before it.
static bool Crossfade(Surface& state, bool early, const RECT* area = nullptr,
    float radius = 0, DWORD background = 0)
{
    auto* t = StartTransition(state, area, radius, background);
    if (!t) return false;
    t->active = true;
    Microsoft::WRL::ComPtr<IDCompositionAnimation> fade;
    bool ok = Upload(state, *t, t->oldSurface.Get(), early ? t->prior.data() : state.pixels) &&
        (!early || Upload(state, *t, t->newSurface.Get(), state.pixels)) &&
        SUCCEEDED(t->device->CreateAnimation(&fade));
    if (ok) {
        AddEase(fade.Get(), 0, kFadeMs / 1000.0, 1, kFaded, 0.7, 0, 1, 0.5);
        fade->End(kFadeMs / 1000.0, kFaded);
        ok = SUCCEEDED(t->oldVisual->SetContent(t->oldSurface.Get())) &&
            SUCCEEDED(t->oldEffect->SetOpacity(fade.Get())) &&
            SUCCEEDED(t->newVisual->SetContent(t->newSurface.Get())) &&
            SUCCEEDED(t->newEffect->SetOpacity(0.0f)) &&
            SUCCEEDED(t->newVisual->SetOffsetY(t->distance)) &&
            Draw(state, *t, t->frameSurface.Get(), t->pane.pixels) && ShowLayers(*t, true) &&
            // The new page was already presented: it enters once the fade ends.
            (!early || Reveal(state, *t, kFadeMs, false)) && Commit(state, *t);
    }
    if (!ok) { FailTransition(state); return true; }
    if (!early && IsRectEmpty(&t->area)) {
        t->old.assign(state.pixels, state.pixels + static_cast<size_t>(state.width) * state.height);
    } else {
        std::vector<DWORD>().swap(t->old);
    }
    SetTimer(state.renderer, kTransitionTimer, 16, nullptr);
    return true;
}

// Whether the latest frame shows other content than the one before it: a
// repaint of the old page just before the switch is not the new page.
static bool NewContent(Surface& state, const std::vector<DWORD>& prior)
{
    const DWORD pane = TaskManagerMica::PanePixel(IsHwndDarkMode(state.root));
    size_t ink = 0, changed = 0;
    for (size_t i = 0, count = prior.size(); i < count; i += 7) {
        const DWORD before = prior[i], after = state.pixels[i];
        if (before == pane && after == pane) continue;
        ++ink;
        if (before != after) ++changed;
    }
    return ink && changed * 4 > ink;
}

static bool CanCrossfade(Surface& state)
{
    return !copying && state.presented && state.dc && IsWindowVisible(state.renderer) &&
        TransitionsEnabled() && !TaskManagerMicaXaml::NavigationMoving();
}

bool BeginPageTransition()
{
    // Returning from Settings: the next frame enters instead.
    if (surface && surface->enterNext) return true;
    if (!surface || !CanCrossfade(*surface)) return false;
    auto& state = *surface;
    FinishTransition(state, true);
    state.switchLeft = -1;
    const size_t count = static_cast<size_t>(state.width) * state.height;
    const bool early = state.transition && state.transition->prior.size() == count &&
        GetTickCount64() - state.transition->lastAt < 25 && NewContent(state, state.transition->prior);
    return Crossfade(state, early);
}

// Called from a paint: the frame that shows the switch is captured next.
void SwitchContent(int left)
{
    if (!surface || left <= 0 || surface->enterNext ||
        GetWindowThreadProcessId(surface->root, nullptr) != GetCurrentThreadId()) return;
    surface->switchLeft = left;
    Schedule();
}

static bool BeginSwitch(Surface& state, int left)
{
    if (!CanCrossfade(state) || left >= state.width || !state.transition ||
        state.transition->prior.size() != static_cast<size_t>(state.width) * state.height)
        return false;
    // Inside the charts card when it is shown, else beside the device list.
    const bool dark = IsHwndDarkMode(state.root);
    RECT area{left, 0, state.width, state.height};
    float radius = 0;
    DWORD background = TaskManagerMica::PanePixel(dark);
    TaskManagerPerformanceCard::InnerArea(FindWindowExW(state.source, nullptr, L"DirectUIHWND", nullptr),
        &area, &radius, &background, dark);
    FinishTransition(state, false);
    return Crossfade(state, true, &area, radius, background);
}

bool EnterNextPresent()
{
    if (!surface || !TransitionsEnabled()) return false;
    surface->enterNext = true;
    return true;
}

// Called with each captured frame. True when the frame went to the
// content layer instead of the renderer.
static bool PresentTransition(Surface& state, bool entrance)
{
    if (entrance) {
        FinishTransition(state, false);
        if (TransitionsEnabled() && BeginEntrance(state)) return true;
        return false;
    }
    auto* t = state.transition.get();
    if (!t || !t->active) return false;
    // A repaint of the old page is not the new one: the new layer waits.
    if (!t->revealed && t->old.size() == static_cast<size_t>(state.width) * state.height &&
        !NewContent(state, t->old))
        return true;
    if (t->width != state.width || t->height != state.height ||
        !Upload(state, *t, t->newSurface.Get(), state.pixels)) {
        FailTransition(state);
        return true;
    }
    if (!IsRectEmpty(&t->area)) {
        FillPane(state, *t);
        if (!Draw(state, *t, t->frameSurface.Get(), t->pane.pixels)) { FailTransition(state); return true; }
    }
    if (!t->revealed) {
        const ULONGLONG now = GetTickCount64(), due = t->start + kFadeMs;
        if (!Reveal(state, *t, due > now ? due - now : 0)) FailTransition(state);
    } else if (!Commit(state, *t)) {
        FailTransition(state);
    }
    return true;
}

static void TickTransition(Surface& state)
{
    auto* t = state.transition.get();
    if (!t || !t->active) { KillTimer(state.renderer, kTransitionTimer); return; }
    const ULONGLONG now = GetTickCount64();
    if (t->revealed ? now >= t->revealAt + kSlideMs + 16 : now - t->start >= kRevealTimeoutMs)
        FinishTransition(state, true);
}

static void Present(Surface& state)
{
    state.pending = false;
    if (copying) return;
    if (TaskManagerMica::Enabled() && TaskManagerMicaXaml::NativePageActive() &&
        !IsIconic(state.root) && IsWindow(state.source) && TaskManagerMicaXaml::NavigationMoving() &&
        (NativeHidden(state) || !IsWindowVisible(state.source))) {
        FinishTransition(state, true);
        Follow(); // Keep the last complete frame through Taskmgr's temporary hide/resize.
        return;
    }
    if (!TaskManagerMica::Enabled() || !IsWindow(state.source) ||
        NativeHidden(state) || !TaskManagerMicaXaml::NativePageActive() ||
        IsIconic(state.root) || !IsWindowVisible(state.source)) {
        FinishTransition(state, false);
        ShowWindow(state.renderer, SW_HIDE);
        return;
    }
    HWND content = FindWindowExW(state.source, nullptr, L"DirectUIHWND", nullptr);
    RECT rect{};
    const bool gotRect=GetClientRect(state.source,&rect)!=FALSE;
    const bool resized=gotRect && (state.width!=rect.right || state.height!=rect.bottom);
    if (resized || TaskManagerMicaXaml::NavigationMoving()) FinishTransition(state, true);
    if (content && gotRect) SaveFrame(state, rect.right, rect.bottom);
    if (!content || !gotRect ||
        !Resize(state, rect.right, rect.bottom)) {
        if (TaskManagerMicaXaml::NavigationMoving()) return;
        ShowWindow(state.renderer, SW_HIDE);
        return;
    }
    copying = true;
    RedrawWindow(content, nullptr, nullptr, RDW_UPDATENOW | RDW_ALLCHILDREN | (resized?RDW_INVALIDATE:0));
    HDC sourceDC = GetDC(content);
    const bool copied = sourceDC && BitBlt(state.dc, 0, 0, state.width, state.height,
        sourceDC, 0, 0, SRCCOPY);
    if (sourceDC) ReleaseDC(content, sourceDC);
    const bool flushed = GdiFlush() != FALSE;
    copying = false;
    if (!TaskManagerMica::Enabled() || !TaskManagerMicaXaml::NativePageActive() ||
        NativeHidden(state)) {
        FinishTransition(state, false);
        ShowWindow(state.renderer, SW_HIDE);
        return;
    }
    if (!copied || !flushed) {
        // Keep the last complete frame during a transient capture failure.
        return;
    }
    for (size_t i = 0, count = static_cast<size_t>(state.width) * state.height; i < count; ++i)
        state.pixels[i] = RepairPixel(state.pixels[i]);
    TaskManagerCharts::CompositeMasks(content,state.pixels,state.width,state.height,IsHwndDarkMode(state.root));
    TaskManagerPerformanceCard::Repair(content,state.pixels,state.width,state.height,IsHwndDarkMode(state.root));
    // The summary views float on bare Mica, without the pane's layer, or on
    // acrylic under its tint.
    if (TaskManagerMica::SummaryView(state.root)) {
        const bool dark = IsHwndDarkMode(state.root);
        const size_t count = static_cast<size_t>(state.width) * state.height;
        Uncomposite(state.pixels, state.pixels, count, TaskManagerMica::PanePixel(dark));
        if (TaskManagerMica::acrylic) {
            const DWORD tint = TaskManagerMica::AcrylicTintPixel(dark);
            for (size_t i = 0; i < count; ++i) state.pixels[i] = OverPixel(state.pixels[i], tint);
        }
    }
    if (state.transition) state.transition->lastAt = GetTickCount64();
    RECT position{};
    if (!GetWindowRect(state.source, &position)) return;
    MapWindowPoints(nullptr, state.root, reinterpret_cast<POINT*>(&position), 2);
    PlaceRenderer(state, position, !IsWindowVisible(state.renderer));
    const bool entrance = !state.presented || std::exchange(state.enterNext, false);
    const int switchLeft = std::exchange(state.switchLeft, -1);
    if (!(!entrance && switchLeft > 0 && BeginSwitch(state, switchLeft)) &&
        !PresentTransition(state, entrance) && !ShowFrame(state))
        return;
    state.presented = true;
    if (!IsWindowVisible(state.renderer)) ShowWindow(state.renderer, SW_SHOWNOACTIVATE);
    if (!state.dimmed && SetLayeredWindowAttributes_orig) {
        // Like Task Manager's own GlassWindow proxies, alpha 1 keeps native
        // painting active. Alpha 0 makes Windows stop producing those pixels.
        state.dimmed = SetLayeredWindowAttributes_orig(state.source, 0, 1, LWA_ALPHA) != FALSE;
        if (!state.dimmed) ShowWindow(state.renderer, SW_HIDE);
    }
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (presentMessage && msg == presentMessage) {
        if (surface && surface->renderer == hwnd) Present(*surface);
        return 0;
    }
    if (msg == WM_TIMER && wp == kTransitionTimer) {
        if (surface && surface->renderer == hwnd) TickTransition(*surface);
        else KillTimer(hwnd, kTransitionTimer);
        return 0;
    }
    if (msg == WM_NCHITTEST) return HTTRANSPARENT;
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (msg == WM_ERASEBKGND) return 1;
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void Schedule(HWND painted)
{
    const HWND root = g_taskManagerWindow.load(std::memory_order_acquire);
    if (!root || !TaskManagerMica::Enabled()) return;
    if (GetWindowThreadProcessId(root, nullptr) != GetCurrentThreadId()) {
        if (g_micaFrameMsg && (!painted || InTaskManagerWindow(painted)) &&
            !g_micaFramePosted.exchange(true,std::memory_order_acq_rel)) {
            if (!PostMessageW(root,g_micaFrameMsg,0,0)) g_micaFramePosted.store(false,std::memory_order_release);
        }
        return;
    }
    if (copying || !surface || surface->pending)
        return;
    if (painted && painted != surface->source &&
        !IsChild(surface->source, painted)) return;
    surface->pending = PostMessageW(surface->renderer, presentMessage, 0, 0) != FALSE;
}

// While the navigation pane moves, Taskmgr hides the native host (alpha 0)
// and Windows produces no new pixels. Slide the last frame with the host.
void Follow()
{
    if (!surface || copying || !surface->presented || !TaskManagerMica::Enabled() ||
        !TaskManagerMicaXaml::NativePageActive() || !TaskManagerMicaXaml::NavigationMoving() ||
        !IsWindow(surface->source) || IsIconic(surface->root)) return;
    RECT position{};
    if (!GetWindowRect(surface->source, &position)) return;
    MapWindowPoints(nullptr, surface->root, reinterpret_cast<POINT*>(&position), 2);
    PlaceRenderer(*surface, position, false);
    if (!IsWindowVisible(surface->renderer)) ShowWindow(surface->renderer, SW_SHOWNOACTIVATE);
}

void Refresh(HWND root, bool enabled)
{
    if (GetWindowThreadProcessId(root, nullptr) != GetCurrentThreadId()) return;
    HWND host = enabled ? FindWindowExW(root, nullptr, L"NativeHWNDHost", nullptr) : nullptr;
    if (surface && (!enabled || host != surface->source || !IsWindow(surface->renderer))) {
        delete std::exchange(surface, nullptr);
    }
    if (!enabled || !host) return;
    if (!surface) {
        auto next = std::make_unique<Surface>();
        next->root = root;
        next->source = host;
        if (!GetLayeredWindowAttributes(host, &next->nativeKey, &next->nativeAlpha, &next->nativeFlags))
            return;
        if (!windowClass) {
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCWSTR>(&WindowProc), &module);
            WNDCLASSW cls{};
            cls.lpfnWndProc = WindowProc;
            cls.hInstance = module;
            cls.lpszClassName = kClass;
            windowClass = RegisterClassW(&cls);
            presentMessage = RegisterWindowMessageW(L"TaskManagerModernizer.MicaPresent");
        }
        if (!windowClass || !presentMessage) return;
        next->renderer = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
            kClass, L"", WS_CHILD, 0, 0, 0, 0, root, nullptr, module, nullptr);
        if (!next->renderer) return;
        surface = next.release();
        // Never expose an opaque native frame while awaiting the first copy.
        if (SetLayeredWindowAttributes_orig)
            surface->dimmed = SetLayeredWindowAttributes_orig(host, 0, 1, LWA_ALPHA) != FALSE;
    }
    Schedule();
}

void Unregister()
{
    if (windowClass) {
        if (!UnregisterClassW(kClass, module))
            Wh_Log(L"Mica pane: surface class cleanup failed error=%lu", GetLastError());
        else windowClass = 0;
    }
}
}

bool TaskManagerMica::PaintFill(HDC dc, const RECT& rect, DWORD color, bool useAlpha)
{
    if (!PaintScope(dc)) return false;
    if (rect.right <= rect.left || rect.bottom <= rect.top) return true;
    const BYTE alpha = useAlpha ? static_cast<BYTE>(color >> 24) : 255;
    const DWORD pixel = PremultipliedPixel(color & 0xFFFFFF, alpha);
    if (!alpha) return true;
    if (alpha == 255) return WritePixel(dc, rect, pixel);
    // DirectUI's legacy fill can overwrite destination alpha even though it
    // blends RGB. Compose both channels together before text is drawn.
    return TaskManagerMicaSurface::surface &&
        TaskManagerMicaSurface::surface->BlendFill(dc, rect, pixel);
}


namespace TaskManagerMicaXaml {
namespace xaml = winrt::Windows::UI::Xaml;
using Inspectable = winrt::Windows::Foundation::IInspectable;
static std::atomic<bool> stopping{false};
static std::atomic<bool> started{false};
static HANDLE initializationThread = nullptr;
static std::mutex initializationMutex;

struct Entry {
    winrt::weak_ref<xaml::Controls::Grid> grid;
    Inspectable original{nullptr};
    int64_t callback = 0;
    bool applied = false;
    bool changing = false;
    bool filledPane = false;
    winrt::event_token themeChanged{};
};
using Entries = std::unordered_map<InstanceHandle, std::unique_ptr<Entry>>;
static Entries* entries = nullptr; // Used only on Task Manager's UI thread.
struct SearchPart {
    winrt::weak_ref<xaml::FrameworkElement> element;
    xaml::DependencyProperty property{nullptr};
    Inspectable original{nullptr};
    int64_t callback = 0;
    xaml::DependencyProperty strokeProperty{nullptr};
    Inspectable originalStroke{nullptr};
    int64_t strokeCallback = 0;
    winrt::weak_ref<xaml::Controls::TextBox> focusOwner;
    int64_t focusCallback = 0;
    winrt::event_token resized{};
    bool changing = false, applied = false;
    bool focusUnderline = false;
};
using SearchParts = std::unordered_map<InstanceHandle,std::unique_ptr<SearchPart>>;
static SearchParts* searchParts = nullptr;
static HWINEVENTHOOK searchObjectFocus = nullptr, searchForeground = nullptr;
struct NavigationPane {
    InstanceHandle handle=0;
    struct Window {
        HWND hwnd=nullptr;
        RECT requested{};
        double inset=0;
        // Native right edge and widest size at the motion's start: the host
        // keeps one size while it moves, so its content is laid out once.
        LONG motionRight=0,motionWidth=0;
    };
    winrt::weak_ref<xaml::Controls::SplitView> control;
    xaml::Controls::SplitView reference{nullptr};
    xaml::VisualStateGroup group{nullptr};
    xaml::Media::Animation::Storyboard openingCompact{nullptr},openingFull{nullptr},openingActive{nullptr};
    winrt::event_token openingCompleted{};
    uint64_t openingGeneration=0;
    std::vector<xaml::VisualTransition> added;
    int64_t callback=0;
    winrt::event_token layout{};
    // Storyboard.SetTarget and the template name scope do not guarantee a
    // strong lifetime for resource targets while visual states replace them.
    // Retain every borrowed target until its transitions are removed.
    xaml::Media::CompositeTransform contentTransform{nullptr};
    xaml::FrameworkElement paneRoot{nullptr};
    xaml::Media::RectangleGeometry originalPaneClip{nullptr};
    xaml::Media::RectangleGeometry paneClip{nullptr};
    std::vector<xaml::DependencyObject> animationTargets;
    std::vector<Window> windows;
    HWND island=nullptr;
    // The island sits above the content hosts. While they move the hosts go
    // above it, then back after hostsAbove. The island itself never moves in
    // z-order: raising it again stops pointer input to the title island.
    HWND hostsAbove=nullptr;
    // The windows that went above it. Task Manager may stop tracking one as
    // a host meanwhile (it hides the page host while Settings is shown), and
    // it must still go back below the island.
    std::vector<HWND> lowered;
    bool islandLowered=false;
    winrt::event_token changingState{},changedState{},rendering{};
    ULONGLONG motionStart=0;
    ULONGLONG presentationUntil=0;
    bool moving=false,placing=false,storySeen=false;
    // Task Manager limits the island to the pane with a window region, and
    // only widens it once the overlay pane has opened. While the overlay
    // transition runs the region stays at the open pane's width; the region
    // Task Manager asks for meanwhile waits in pendingRegion.
    bool overlayTransition=false;
    HRGN pendingRegion=nullptr;
    bool applied=false,changing=false,attempted=false;
};
using NavigationPanes=std::unordered_map<InstanceHandle,std::unique_ptr<NavigationPane>>;
static NavigationPanes* navigationPanes=nullptr;
// Pane state changes made while the adaptive layout is applied snap without
// the borrowed transitions or the content motion.
static bool navigationSnapping=false;
bool NavigationMoving()
{
    if (stopping || !navigationPanes) return false;
    const auto now=GetTickCount64();
    for (const auto& [handle,state]:*navigationPanes)
        if (state->moving || now<state->presentationUntil) return true;
    return false;
}
enum class PageKind { Unknown, Native, Xaml };
struct PageFrame {
    winrt::weak_ref<xaml::Controls::Frame> frame;
    int64_t callback = 0;
    bool appFrame = false;
    // Identity only, never dereferenced.
    void* content = nullptr;
    PageKind kind = PageKind::Unknown;
};
using PageFrames = std::unordered_map<InstanceHandle, std::unique_ptr<PageFrame>>;
static PageFrames* pageFrames = nullptr;
static bool xamlPageActive = false;
static bool frameXamlPageActive = false;
struct XamlContent {
    winrt::weak_ref<xaml::FrameworkElement> element;
    winrt::weak_ref<xaml::XamlRoot> root;
    winrt::event_token layout{}, loaded{}, unloaded{}, rootChanged{};
    int64_t visibility = 0, opacity = 0, content = 0;
    bool visible = false;
    bool settings = false;
};
using XamlContents = std::unordered_map<InstanceHandle, std::unique_ptr<XamlContent>>;
static XamlContents* xamlContents = nullptr;

static bool settingsShown = false;

// Settings lives in the title's XAML island, a composition bridge whose
// pixels never pass through GDI. It enters on its own Composition visual:
// started while laid out, the animation commits with its first frame.
struct SettingsEntrance {
    winrt::weak_ref<xaml::UIElement> element;
    winrt::Windows::UI::Composition::Visual visual{nullptr};
    winrt::Windows::UI::Composition::CompositionScopedBatch batch{nullptr};
    winrt::event_token completed{};
};
static SettingsEntrance* settingsEntrance = nullptr;

static void StopSettingsEntrance(bool restore)
{
    std::unique_ptr<SettingsEntrance> state{std::exchange(settingsEntrance, nullptr)};
    if (!state) return;
    try {
        // Always detached: the handler must not outlive the module.
        if (state->batch && state->completed.value) state->batch.Completed(state->completed);
        if (!restore) return;
        if (state->visual) {
            state->visual.StopAnimation(L"Translation");
            state->visual.Properties().InsertVector3(L"Translation", {0, 0, 0});
        }
        if (auto element = state->element.get())
            xaml::Hosting::ElementCompositionPreview::SetIsTranslationEnabled(element, false);
    } catch (...) {
        // RO_E_CLOSED: the window closed and took its compositor along.
        if (const HRESULT hr = winrt::to_hresult(); hr != static_cast<HRESULT>(0x80000013))
            Wh_Log(L"Page transition: Settings restore hr=0x%08lX", hr);
    }
}

static void EnterSettings(const xaml::UIElement& element)
{
    namespace composition = winrt::Windows::UI::Composition;
    StopSettingsEntrance(true);
    if (stopping || !g_settings.PageTransitions || !SysAnimationsEnabled() || SysHighContrastEnabled())
        return;
    try {
        // Registered first, so a failure below is restored.
        settingsEntrance = new SettingsEntrance();
        auto* state = settingsEntrance;
        state->element = winrt::make_weak(element);
        state->visual = xaml::Hosting::ElementCompositionPreview::GetElementVisual(element);
        const auto compositor = state->visual.Compositor();
        xaml::Hosting::ElementCompositionPreview::SetIsTranslationEnabled(element, true);
        // EntranceNavigationTransitionInfo's NavigatingTo, without the old
        // page's fade: 140 DIPs, 300 ms, spline (0.1,0.9)-(0.2,1.0).
        const auto easing = compositor.CreateCubicBezierEasingFunction({0.1f, 0.9f}, {0.2f, 1.0f});
        auto slide = compositor.CreateVector3KeyFrameAnimation();
        slide.InsertKeyFrame(0.0f, {0, 140, 0});
        slide.InsertKeyFrame(1.0f, {0, 0, 0}, easing);
        slide.Duration(std::chrono::milliseconds(300));
        state->batch = compositor.CreateScopedBatch(composition::CompositionBatchTypes::Animation);
        state->visual.StartAnimation(L"Translation", slide);
        state->batch.End();
        state->completed = state->batch.Completed([state](auto&&, auto&&) {
            if (!stopping && settingsEntrance == state) StopSettingsEntrance(true);
        });
    } catch (...) {
        Wh_Log(L"Page transition: Settings hr=0x%08lX", winrt::to_hresult());
        StopSettingsEntrance(true);
    }
}

static void UpdatePresentationGate()
{
    bool xamlOnly = frameXamlPageActive, settings = false;
    if (xamlContents && !xamlContents->empty()) {
        // Settings can live in a cached, independent island: its frame may
        // retain SettingsPage as Content even after that island is hidden.
        xamlOnly = false;
        for (const auto& [handle, page] : *xamlContents) {
            xamlOnly |= page->visible;
            settings |= page->settings && page->visible;
        }
    }
    // Only the Settings page is a page switch; the empty-list island is not.
    const bool settingsChanged = settings != std::exchange(settingsShown, settings);
    if (xamlPageActive == xamlOnly) return;
    xamlPageActive = xamlOnly;
    if (xamlOnly) {
        TaskManagerMicaSurface::CancelTransition();
        if (auto* surface = TaskManagerMicaSurface::surface) ShowWindow(surface->renderer, SW_HIDE);
        return;
    }
    // Back from Settings: the native page enters like a new window.
    if (settingsChanged) TaskManagerMicaSurface::EnterNextPresent();
    TaskManagerMicaSurface::Schedule();
}

static bool IsActuallyVisible(const xaml::FrameworkElement& element)
{
    if (!element || !element.IsLoaded() || element.ActualWidth() <= 0 || element.ActualHeight() <= 0)
        return false;
    const auto root = element.XamlRoot();
    if (!root || !root.IsHostVisible()) return false;
    xaml::DependencyObject current = element;
    for (unsigned depth=0; current && depth<32; ++depth) {
        if (auto ui = current.try_as<xaml::UIElement>(); ui &&
            (ui.Visibility() != xaml::Visibility::Visible || ui.Opacity() <= 0)) return false;
        current = xaml::Media::VisualTreeHelper::GetParent(current);
    }
    return true;
}

static void UpdateXamlContent(InstanceHandle handle, bool unloaded = false)
{
    if (stopping || !xamlContents) return;
    const auto it = xamlContents->find(handle);
    if (it == xamlContents->end()) return;
    try {
        auto& state = *it->second;
        const auto element = state.element.get();
        if (element && !state.rootChanged.value) {
            const auto root = element.XamlRoot();
            if (root && root.try_as<::IWeakReferenceSource>()) {
                state.root = winrt::make_weak(root);
                state.rootChanged = root.Changed([handle](auto&&, auto&&) { UpdateXamlContent(handle); });
            }
        }
        const auto presenter=element.try_as<xaml::Controls::ContentPresenter>();
        // The empty-list island renders a DataTemplate with Content == null.
        // Its realized visual children, not Content alone, indicate that the
        // XAML body is presenting something over the native page.
        const bool wasVisible = state.visible;
        state.visible = !unloaded && IsActuallyVisible(element) &&
            (!presenter || presenter.Content() || xaml::Media::VisualTreeHelper::GetChildrenCount(presenter)>0);
        UpdatePresentationGate();
        if (state.settings && state.visible != wasVisible) {
            if (state.visible) EnterSettings(element);
            else StopSettingsEntrance(true);
        }
    } catch (...) { Wh_Log(L"Mica pane: XAML content visibility hr=0x%08lX", winrt::to_hresult()); }
}

static void ObserveXamlContent(InstanceHandle handle, const xaml::FrameworkElement& element, bool settings = false)
{
    if (!xamlContents) xamlContents = std::make_unique<XamlContents>().release();
    if (xamlContents->contains(handle)) return;
    auto state = std::make_unique<XamlContent>();
    state->element = winrt::make_weak(element);
    state->settings = settings;
    auto* saved = state.get();
    xamlContents->emplace(handle, std::move(state));
    saved->layout = element.LayoutUpdated([handle](auto&&, auto&&) { UpdateXamlContent(handle); });
    saved->loaded = element.Loaded([handle](auto&&, auto&&) { UpdateXamlContent(handle); });
    saved->unloaded = element.Unloaded([handle](auto&&, auto&&) { UpdateXamlContent(handle, true); });
    saved->visibility = element.RegisterPropertyChangedCallback(xaml::UIElement::VisibilityProperty(),
        [handle](auto&&, auto&&) { UpdateXamlContent(handle); });
    saved->opacity = element.RegisterPropertyChangedCallback(xaml::UIElement::OpacityProperty(),
        [handle](auto&&, auto&&) { UpdateXamlContent(handle); });
    if (element.try_as<xaml::Controls::ContentPresenter>())
        saved->content=element.RegisterPropertyChangedCallback(xaml::Controls::ContentPresenter::ContentProperty(),
            [handle](auto&&,auto&&) { UpdateXamlContent(handle); });
    UpdateXamlContent(handle);
}

// The native pages' empty-list template is hosted in its own XAML island:
// Border -> ContentPresenter -> template Grid. It has no app Page class.
// Match that root chain, rather than every presenter inside the command bar,
// navigation view, dialogs, or text controls.
static bool IsStandaloneContent(const xaml::Controls::ContentPresenter& presenter)
{
    if (!presenter) return false;
    const auto border=xaml::Media::VisualTreeHelper::GetParent(presenter).try_as<xaml::Controls::Border>();
    if (!border || !border.Name().empty()) return false;
    const auto scroll=xaml::Media::VisualTreeHelper::GetParent(border).try_as<xaml::Controls::ScrollContentPresenter>();
    if (!scroll) return false;
    const auto root=xaml::Media::VisualTreeHelper::GetParent(scroll);
    // Diagnostics calls this Internal.RootScrollViewer, while the public
    // runtime class name is Controls.ScrollViewer. Match the root interface
    // and tree boundary instead of comparing those different names.
    return root && root.try_as<xaml::Controls::ScrollViewer>() &&
        !xaml::Media::VisualTreeHelper::GetParent(root);
}

static PageKind ClassifyPage(std::wstring_view type)
{
    if (!type.starts_with(L"TaskManagerApp.")) return PageKind::Unknown;
    if (type.find(L"Settings") != type.npos) return PageKind::Xaml;
    if (type.ends_with(L"Page") && type.find(L"Dialogs") == type.npos) return PageKind::Native;
    return PageKind::Unknown;
}

bool NativePageActive() { return !xamlPageActive; }

static bool performancePageActive = false;
bool PerformancePageActive() { return performancePageActive && !xamlPageActive; }

static bool OnUiThread();

static void UpdatePage(PageFrame& state)
{
    const auto frame = state.frame.get();
    if (!frame) return;
    const auto content = frame.Content();
    const auto kind = content ? ClassifyPage(std::wstring_view{winrt::get_class_name(content)}) : PageKind::Unknown;
    if (kind == PageKind::Unknown && !state.appFrame) return;
    if (kind != PageKind::Unknown) state.appFrame = true;
    performancePageActive = content &&
        std::wstring_view{winrt::get_class_name(content)}.find(L"Performance") != std::wstring_view::npos;
    frameXamlPageActive = kind != PageKind::Native;
    UpdatePresentationGate();
    const auto previous = std::exchange(state.kind, kind);
    void* const previousContent = std::exchange(state.content, winrt::get_abi(content));
    if (kind != PageKind::Native || !previousContent || previousContent == state.content || !OnUiThread()) return;
    if (previous == PageKind::Native) TaskManagerMicaSurface::BeginPageTransition();
    else TaskManagerMicaSurface::EnterNextPresent();
}

static void ObserveFrame(InstanceHandle handle, const xaml::Controls::Frame& frame)
{
    if (!pageFrames) pageFrames = std::make_unique<PageFrames>().release();
    if (pageFrames->contains(handle)) return;
    auto state = std::make_unique<PageFrame>();
    state->frame = winrt::make_weak(frame);
    auto* saved = state.get();
    pageFrames->emplace(handle, std::move(state));
    saved->callback = frame.RegisterPropertyChangedCallback(xaml::Controls::ContentControl::ContentProperty(),
        [handle](const xaml::DependencyObject&, const xaml::DependencyProperty&) {
            if (stopping || !pageFrames) return;
            const auto it = pageFrames->find(handle);
            if (it == pageFrames->end()) return;
            try { UpdatePage(*it->second); }
            catch (...) { Wh_Log(L"Mica pane: page transition hr=0x%08lX", winrt::to_hresult()); }
        });
    UpdatePage(*saved);
}

static bool OnUiThread()
{
    const HWND root = g_taskManagerWindow.load(std::memory_order_acquire);
    return root && GetWindowThreadProcessId(root, nullptr) == GetCurrentThreadId();
}

static bool IsPane(const xaml::Controls::Grid& grid)
{
    if (!grid.Name().empty()) return false;
    const auto brush = grid.Background().try_as<xaml::Media::SolidColorBrush>();
    if (!brush) return false;
    const auto c = brush.Color();
    if (c.A != 255 || c.R != c.G || c.G != c.B || (c.R != 0x19 && c.R != 255))
        return false;
    // The page background, command-bar page and settings root are unnamed
    // grids near an island root. Dialogs/flyouts keep their own materials.
    auto parent = xaml::Media::VisualTreeHelper::GetParent(grid);
    for (unsigned depth = 0; parent && depth < 12; ++depth) {
        const auto type = winrt::get_class_name(parent);
        const std::wstring_view name{type};
        if (name.find(L"ContentDialog") != name.npos || name.find(L"DialogsPage") != name.npos ||
            name.find(L"Flyout") != name.npos || name.find(L"ToolTip") != name.npos)
            return false;
        parent = xaml::Media::VisualTreeHelper::GetParent(parent);
    }
    return !parent;
}

static void Apply(Entry& state)
{
    const auto grid = state.grid.get();
    if (!grid) return;
    const auto property = xaml::Controls::Panel::BackgroundProperty();
    if (!state.applied) state.original = grid.ReadLocalValue(property);
    state.changing = true;
    struct Guard { Entry& state; ~Guard() { state.changing = false; } } guard{state};
    if (state.filledPane) {
        const DWORD pixel=TaskManagerMica::PanePixel(grid.ActualTheme()==xaml::ElementTheme::Dark);
        const BYTE alpha=static_cast<BYTE>(pixel>>24);
        const auto straight=[alpha](DWORD channel) { return static_cast<BYTE>((channel*255+alpha/2)/alpha); };
        grid.Background(xaml::Media::SolidColorBrush(winrt::Windows::UI::Color{
            alpha,straight((pixel>>16)&255),straight((pixel>>8)&255),straight(pixel&255)}));
    } else grid.Background(nullptr);
    state.applied = true;
}

static void Restore(Entry& state)
{
    if (!state.applied) return;
    if (const auto grid = state.grid.get()) {
        state.changing = true;
        struct Guard { Entry& state; ~Guard() { state.changing = false; } } guard{state};
        const auto property = xaml::Controls::Panel::BackgroundProperty();
        if (state.original == xaml::DependencyProperty::UnsetValue()) grid.ClearValue(property);
        else grid.SetValue(property, state.original);
    }
    state.applied = false;
    state.original = nullptr;
}

static bool SearchIslandHasFocus()
{
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    const HWND focus=GetFocus();
    if (!root || !focus || GetAncestor(GetForegroundWindow(),GA_ROOT)!=root) return false;
    const HWND proxy=FindWindowExW(root,nullptr,L"FilterControlGlassWindow",nullptr);
    RECT search{};
    if (!proxy || !GetWindowRect(proxy,&search) || search.right<=search.left || search.bottom<=search.top)
        return false;
    if (focus==proxy || IsChild(proxy,focus)) return true;
    // XAML retains FocusState in an island after Win32 focuses a different
    // island. The search's shared input bridge contains its glass proxy;
    // command-bar/content bridges occupy different rows of the window.
    for (HWND window=focus;window && window!=root;window=GetParent(window)) {
        wchar_t cls[96]{};
        RECT bounds{};
        if (GetClassNameW(window,cls,ARRAYSIZE(cls)) &&
            !wcscmp(cls,L"Windows.UI.Composition.DesktopWindowContentBridge") &&
            GetWindowRect(window,&bounds) && bounds.left<=search.left && bounds.right>=search.right &&
            std::abs(bounds.top-search.top)<=2 && std::abs(bounds.bottom-search.bottom)<=2)
            return true;
    }
    return false;
}

static void ApplySearch(SearchPart& state,bool enabled)
{
    const auto element=state.element.get();
    if (!element) return;
    state.changing=true;
    struct Guard { SearchPart& state; ~Guard() { state.changing=false; } } guard{state};
    if (enabled) {
        if (!state.applied) {
            state.original=element.ReadLocalValue(state.property);
            if (state.strokeProperty) state.originalStroke=element.ReadLocalValue(state.strokeProperty);
        }
        const double height=element.ActualHeight();
        // BorderElement2 is the native focus underline inside BorderElement.
        // Keep it straight; rounding it like the outer container turns that
        // underline into a thick curved stroke around the lower half.
        const double radius=state.focusUnderline?0.0:(height>0?height:32.0)*0.5;
        element.SetValue(state.property,winrt::box_value(xaml::CornerRadius{radius,radius,radius,radius}));
        if (const auto border=element.try_as<xaml::Controls::Border>(); state.strokeProperty && border) {
            auto thickness=border.BorderThickness();
            const auto owner=state.focusOwner.get();
            // The main BorderElement also receives a neutral bottom stroke
            // after native visual-state transitions. Only BorderElement2 owns
            // our focus indicator; the outer border must not reintroduce it.
            thickness.Bottom=state.focusUnderline && owner &&
                owner.FocusState()!=xaml::FocusState::Unfocused && SearchIslandHasFocus()?2.0:0.0;
            border.BorderThickness(thickness);
        }
        state.applied=true;
    } else if (state.applied) {
        if (state.original==xaml::DependencyProperty::UnsetValue()) element.ClearValue(state.property);
        else element.SetValue(state.property,state.original);
        if (state.strokeProperty) {
            if (state.originalStroke==xaml::DependencyProperty::UnsetValue()) element.ClearValue(state.strokeProperty);
            else element.SetValue(state.strokeProperty,state.originalStroke);
            state.originalStroke=nullptr;
        }
        state.original=nullptr;
        state.applied=false;
    }
}

static void CALLBACK SearchFocusChanged(HWINEVENTHOOK,DWORD,HWND,LONG,LONG,DWORD,DWORD)
{
    if (stopping || !OnUiThread() || !searchParts) return;
    for (auto& [handle,state] : *searchParts) if (state->strokeProperty) {
        try { ApplySearch(*state,g_settings.RoundedButtons); }
        catch (...) { Wh_Log(L"Search pill: island focus hr=0x%08lX",winrt::to_hresult()); }
    }
}

static void ObserveSearch(InstanceHandle handle,const Inspectable& object)
{
    const auto element=object.try_as<xaml::FrameworkElement>();
    if (!element) return;
    const auto name=element.Name();
    const bool outer=name==L"FilterControl_AutoSuggestBox";
    if (!outer && name!=L"TextBox" && name!=L"QueryButton" && name!=L"DeleteButton" &&
        name!=L"BorderElement" && name!=L"BorderElement2") return;
    bool search=outer;
    auto parent=xaml::Media::VisualTreeHelper::GetParent(element);
    for (unsigned depth=0;!search && parent && depth<16;++depth) {
        if (auto box=parent.try_as<xaml::Controls::AutoSuggestBox>(); box &&
            box.Name()==L"FilterControl_AutoSuggestBox") search=true;
        parent=xaml::Media::VisualTreeHelper::GetParent(parent);
    }
    if (!search) return;
    xaml::DependencyProperty property{nullptr};
    if (element.try_as<xaml::Controls::Control>()) property=xaml::Controls::Control::CornerRadiusProperty();
    else if (element.try_as<xaml::Controls::Border>()) property=xaml::Controls::Border::CornerRadiusProperty();
    if (!property) return;
    if (!searchParts) {
        searchParts=std::make_unique<SearchParts>().release();
        // Installed on the XAML UI thread, whose message loop dispatches
        // out-of-context events after native focus/visual-state transitions.
        searchObjectFocus=SetWinEventHook(EVENT_OBJECT_FOCUS,EVENT_OBJECT_FOCUS,nullptr,
            SearchFocusChanged,GetCurrentProcessId(),0,WINEVENT_OUTOFCONTEXT);
        searchForeground=SetWinEventHook(EVENT_SYSTEM_FOREGROUND,EVENT_SYSTEM_FOREGROUND,nullptr,
            SearchFocusChanged,0,0,WINEVENT_OUTOFCONTEXT);
        if (!searchObjectFocus || !searchForeground)
            Wh_Log(L"Search pill: focus event subscription failed error=%lu",GetLastError());
    }
    if (searchParts->contains(handle)) return;
    auto state=std::make_unique<SearchPart>();
    state->element=winrt::make_weak(element);
    state->property=property;
    if ((name==L"BorderElement" || name==L"BorderElement2") && element.try_as<xaml::Controls::Border>()) {
        state->focusUnderline=name==L"BorderElement2";
        state->strokeProperty=xaml::Controls::Border::BorderThicknessProperty();
        auto ancestor=xaml::Media::VisualTreeHelper::GetParent(element);
        for (unsigned depth=0;ancestor && depth<16;++depth) {
            if (const auto box=ancestor.try_as<xaml::Controls::TextBox>()) {
                state->focusOwner=winrt::make_weak(box);
                break;
            }
            ancestor=xaml::Media::VisualTreeHelper::GetParent(ancestor);
        }
    }
    auto* saved=state.get();
    searchParts->emplace(handle,std::move(state));
    saved->callback=element.RegisterPropertyChangedCallback(property,[handle](auto&&,auto&&) {
        if (stopping || !searchParts) return;
        const auto it=searchParts->find(handle);
        if (it==searchParts->end() || it->second->changing || !it->second->applied) return;
        try {
            if (auto target=it->second->element.get()) {
                it->second->original=target.ReadLocalValue(it->second->property);
                ApplySearch(*it->second,g_settings.RoundedButtons);
            }
        } catch (...) { Wh_Log(L"Search pill: corner radius hr=0x%08lX",winrt::to_hresult()); }
    });
    saved->resized=element.SizeChanged([handle](auto&&,auto&&) {
        if (stopping || !searchParts) return;
        const auto it=searchParts->find(handle);
        if (it==searchParts->end()) return;
        try { ApplySearch(*it->second,g_settings.RoundedButtons); }
        catch (...) { Wh_Log(L"Search pill: resize hr=0x%08lX",winrt::to_hresult()); }
    });
    if (saved->strokeProperty) saved->strokeCallback=element.RegisterPropertyChangedCallback(saved->strokeProperty,
        [handle](auto&&,auto&&) {
            if (stopping || !searchParts) return;
            const auto it=searchParts->find(handle);
            if (it==searchParts->end() || it->second->changing || !it->second->applied) return;
            try {
                if (const auto target=it->second->element.get()) {
                    it->second->originalStroke=target.ReadLocalValue(it->second->strokeProperty);
                    ApplySearch(*it->second,g_settings.RoundedButtons);
                }
            } catch (...) { Wh_Log(L"Search pill: focus stroke hr=0x%08lX",winrt::to_hresult()); }
        });
    if (const auto owner=saved->focusOwner.get()) saved->focusCallback=owner.RegisterPropertyChangedCallback(
        xaml::Controls::Control::FocusStateProperty(),[handle](auto&&,auto&&) {
            if (stopping || !searchParts) return;
            const auto it=searchParts->find(handle);
            if (it==searchParts->end()) return;
            try { ApplySearch(*it->second,g_settings.RoundedButtons); }
            catch (...) { Wh_Log(L"Search pill: focus state hr=0x%08lX",winrt::to_hresult()); }
        });
    ApplySearch(*saved,g_settings.RoundedButtons);
}

static xaml::VisualStateGroup FindPaneStates(const xaml::DependencyObject& node,
    xaml::FrameworkElement* owner,unsigned depth=0)
{
    if (!node || depth>3) return nullptr;
    if (const auto element=node.try_as<xaml::FrameworkElement>())
        for (const auto group:xaml::VisualStateManager::GetVisualStateGroups(element))
            if (group.Name()==L"DisplayModeStates") {*owner=element;return group;}
    const int count=xaml::Media::VisualTreeHelper::GetChildrenCount(node);
    for (int i=0;i<count;++i)
        if (auto group=FindPaneStates(xaml::Media::VisualTreeHelper::GetChild(node,i),owner,depth+1)) return group;
    return nullptr;
}

static bool RetargetNavigation(const xaml::Media::Animation::Storyboard& story,
    const xaml::FrameworkElement& owner,std::vector<xaml::DependencyObject>& targets)
{
    using xaml::Media::Animation::Storyboard;
    if (!story) return true;
    for (const auto timeline:story.Children()) {
        const auto name=Storyboard::GetTargetName(timeline);
        if (!name.empty()) {
            const auto target=owner.FindName(name).try_as<xaml::DependencyObject>();
            if (!target) {
                Wh_Log(L"Navigation pane: native animation target %s unavailable",name.c_str());
                return false;
            }
            Storyboard::SetTarget(timeline,target);
            targets.push_back(target);
        }
        if (const auto nested=timeline.try_as<Storyboard>(); nested && !RetargetNavigation(nested,owner,targets)) return false;
    }
    return true;
}

static void RefreshNavigationClip(NavigationPane& state)
{
    const auto control=state.control.get();
    if (!control || !state.paneRoot || !state.paneClip) return;
    const winrt::Windows::Foundation::Rect bounds{0,0,static_cast<float>(control.OpenPaneLength()),
        static_cast<float>(state.paneRoot.ActualHeight())};
    if (state.paneClip.Rect()!=bounds) state.paneClip.Rect(bounds);
    if (state.paneRoot.Clip()!=state.paneClip) state.paneRoot.Clip(state.paneClip);
}

// Only direct child hosts below the title bar participate. The navigation
// island itself stays fixed while its ContentTransform drives the other hosts.
static bool NavigationWindowRect(HWND window,HWND root,RECT* rect)
{
    if (!window || GetParent(window)!=root || !GetWindowRect(window,rect)) return false;
    SetLastError(0);
    return MapWindowPoints(nullptr,root,reinterpret_cast<POINT*>(rect),2)!=0 || !GetLastError();
}

static HWND NavigationIsland(const xaml::Controls::SplitView& control)
{
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    const auto xamlRoot=control.XamlRoot();
    if (!root || !xamlRoot) return nullptr;
    const auto size=xamlRoot.Size();
    const double scale=xamlRoot.RasterizationScale();
    HWND found=nullptr;
    for (HWND window=GetWindow(root,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT)) {
        wchar_t cls[96]{};RECT rect{};
        if (!IsWindowVisible(window) || !GetClassNameW(window,cls,ARRAYSIZE(cls)) ||
            wcscmp(cls,L"Windows.UI.Composition.DesktopWindowContentBridge") || !GetWindowRect(window,&rect)) continue;
        if (std::abs((rect.right-rect.left)-size.Width*scale)>4 ||
            std::abs((rect.bottom-rect.top)-size.Height*scale)>4) continue;
        if (found) return nullptr;
        found=window;
    }
    return found;
}

static bool IsNavigationBodyWindow(const NavigationPane& state,HWND window,const RECT& rect)
{
    const auto control=state.control.get();
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    if (!control || !state.island || window==state.island || GetParent(window)!=root ||
        rect.right<=rect.left || rect.bottom<=rect.top) return false;
    wchar_t cls[96]{};RECT island{};
    if (!GetClassNameW(window,cls,ARRAYSIZE(cls)) ||
        (wcscmp(cls,L"NativeHWNDHost") && wcscmp(cls,L"Windows.UI.Composition.DesktopWindowContentBridge")) ||
        !NavigationWindowRect(state.island,root,&island)) return false;
    const double scale=control.XamlRoot().RasterizationScale();
    return rect.top>=island.top-2 &&
        rect.left>=island.left+control.CompactPaneLength()*scale*.5;
}

static NavigationPane::Window MakeNavigationWindow(const NavigationPane& state,HWND window,const RECT& rect)
{
    const auto control=state.control.get();
    RECT island{};
    NavigationWindowRect(state.island,g_taskManagerWindow.load(std::memory_order_acquire),&island);
    const double scale=control.XamlRoot().RasterizationScale();
    const auto mode=control.DisplayMode();
    const bool compact=mode==xaml::Controls::SplitViewDisplayMode::CompactInline ||
        mode==xaml::Controls::SplitViewDisplayMode::CompactOverlay;
    const double pane=control.IsPaneOpen()?control.OpenPaneLength():(compact?control.CompactPaneLength():0);
    return {window,rect,(rect.left-island.left)/scale-pane};
}

static void CaptureNavigationWindows(NavigationPane& state)
{
    const auto control=state.control.get();
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    if (!control || !root) return;
    if (!state.island || !IsWindow(state.island)) state.island=NavigationIsland(control);
    std::erase_if(state.windows,[root](const auto& window) {return !IsWindow(window.hwnd) || GetParent(window.hwnd)!=root;});
    if (!state.island) return;
    for (HWND window=GetWindow(root,GW_CHILD);window;window=GetWindow(window,GW_HWNDNEXT)) {
        if (std::any_of(state.windows.begin(),state.windows.end(),[window](const auto& item){return item.hwnd==window;})) continue;
        RECT rect{};
        if (NavigationWindowRect(window,root,&rect) && IsNavigationBodyWindow(state,window,rect))
            state.windows.push_back(MakeNavigationWindow(state,window,rect));
    }
}

static bool NavigationInline(const xaml::Controls::SplitView& control)
{
    const auto mode=control.DisplayMode();
    return control.FlowDirection()==xaml::FlowDirection::LeftToRight &&
        (mode==xaml::Controls::SplitViewDisplayMode::Inline || mode==xaml::Controls::SplitViewDisplayMode::CompactInline);
}

// Native layout requests can arrive before or after IsPaneOpen changes, and
// can contain an already animated rectangle. Keep the closed-state anchor
// independent of those requests; anchorRight (when set) replaces their right
// edge. The host moves at the wider of its final and motionWidth sizes, so
// it is translated rather than resized; past the window, the parent clips it.
static bool NavigationMotionRect(const RECT& requested,LONG closedLeft,bool open,
    int paneDelta,int animationOffset,LONG anchorRight,LONG motionWidth,RECT* result)
{
    const LONGLONG right=anchorRight?anchorRight:requested.right;
    if (right<=closedLeft || requested.bottom<=requested.top || motionWidth<0) return false;
    const LONGLONG finalLeft=static_cast<LONGLONG>(closedLeft)+(open?paneDelta:0);
    const LONGLONG left=finalLeft+animationOffset;
    if (left<LONG_MIN || left>LONG_MAX || finalLeft>=right) return false;
    const LONGLONG width=(std::max)(right-finalLeft,static_cast<LONGLONG>(motionWidth));
    if (left+width>LONG_MAX) return false;
    *result=requested;
    result->left=static_cast<LONG>(left);
    result->right=static_cast<LONG>(left+width);
    return true;
}

static bool NavigationOffsets(const NavigationPane& state,int* delta,int* offset)
{
    const auto control=state.control.get();
    const auto transform=state.contentTransform;
    if (!control || !transform || !NavigationInline(control)) return false;
    const double scale=control.XamlRoot().RasterizationScale();
    const bool compact=control.DisplayMode()==xaml::Controls::SplitViewDisplayMode::CompactInline;
    const double distance=(control.OpenPaneLength()-(compact?control.CompactPaneLength():0))*scale;
    const double translation=transform.TranslateX()*scale;
    if (!std::isfinite(distance) || !std::isfinite(translation) || distance<0 || distance>32768 ||
        std::abs(translation)>32768) return false;
    *delta=static_cast<int>(std::lround(distance));
    *offset=static_cast<int>(std::lround(translation));
    return true;
}

static bool NavigationHostRect(const NavigationPane& state,const NavigationPane::Window& window,
    int delta,int offset,RECT* result,bool finish=false)
{
    const auto control=state.control.get();
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    RECT island{};
    if (!control || !NavigationWindowRect(state.island,root,&island)) return false;
    const double scale=control.XamlRoot().RasterizationScale();
    const bool compact=control.DisplayMode()==xaml::Controls::SplitViewDisplayMode::CompactInline;
    const double closedLeft=island.left+((compact?control.CompactPaneLength():0)+window.inset)*scale;
    if (!std::isfinite(closedLeft) || closedLeft<LONG_MIN || closedLeft>LONG_MAX) return false;
    // The finishing placement keeps the native right edge from the motion's
    // start, since requests during the motion can echo an animated rectangle.
    const bool moving=state.moving && !finish;
    return NavigationMotionRect(window.requested,static_cast<LONG>(std::lround(closedLeft)),
        control.IsPaneOpen(),delta,offset,window.motionRight,moving?window.motionWidth:0,result);
}

static xaml::Media::Animation::Storyboard ActiveNavigationStory(const NavigationPane& state)
{
    using xaml::Media::Animation::ClockState;
    try {
        if (state.openingActive && state.openingActive.GetCurrentState()==ClockState::Active) return state.openingActive;
        for (const auto& transition:state.added)
            if (const auto story=transition.Storyboard(); story && story.GetCurrentState()==ClockState::Active) return story;
    } catch (...) {}
    return nullptr;
}

static void PlaceNavigationWindows(NavigationPane& state,bool finish)
{
    const auto control=state.control.get();
    if (!control || !SetWindowPos_orig) return;
    int delta=0,offset=0;
    if (!NavigationOffsets(state,&delta,&offset)) return;
    if (finish) offset=0;
    state.placing=true;
    struct Guard {NavigationPane& state;~Guard(){state.placing=false;}} guard{state};
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    bool changed=false;
    for (auto& window:state.windows) {
        if (!IsWindow(window.hwnd) || GetParent(window.hwnd)!=root) continue;
        RECT target{};
        if (!NavigationHostRect(state,window,delta,offset,&target,finish)) continue;
        RECT current{};
        if (!NavigationWindowRect(window.hwnd,root,&current)) continue;
        if (!EqualRect(&current,&target)) {
            if (!SetWindowPos_orig(window.hwnd,nullptr,target.left,target.top,
                    target.right-target.left,target.bottom-target.top,
                    SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_NOSENDCHANGING))
                continue;
            changed=true;
        }
        if (finish) {window.requested=target;window.motionRight=window.motionWidth=0;}
    }
    if (changed || finish) TaskManagerMicaSurface::Schedule();
}

static void CancelNavigationOpening(NavigationPane& state)
{
    ++state.openingGeneration;
    if (!state.openingActive) return;
    if (state.openingCompleted.value) state.openingActive.Completed(state.openingCompleted);
    state.openingCompleted={};
    state.openingActive.Stop();state.openingActive=nullptr;
}

static bool NavigationEnabled();

// The content hosts and the Mica renderer, which sits directly above the
// native host and moves with it.
static bool IsNavigationHost(const NavigationPane& state,HWND window)
{
    if (window==state.island) return false;
    if (std::any_of(state.windows.begin(),state.windows.end(),[window](const auto& item){return item.hwnd==window;}))
        return true;
    wchar_t cls[64]{};
    return GetClassNameW(window,cls,ARRAYSIZE(cls)) && !wcscmp(cls,TaskManagerMicaSurface::kClass);
}

static void LowerNavigationIsland(NavigationPane& state)
{
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    if (state.islandLowered || !state.island || !IsWindow(state.island) || !SetWindowPos_orig) return;
    std::vector<HWND> hosts;
    for (HWND window=GetWindow(state.island,GW_HWNDNEXT);window;window=GetWindow(window,GW_HWNDNEXT))
        if (IsNavigationHost(state,window) && GetParent(window)==root) hosts.push_back(window);
    if (hosts.empty()) return;
    const HWND hostsAbove=GetWindow(hosts.front(),GW_HWNDPREV);
    HWND after=GetWindow(state.island,GW_HWNDPREV);
    if (!after) after=HWND_TOP;
    state.hostsAbove=hostsAbove;state.islandLowered=true;
    state.lowered.clear();
    for (const HWND window:hosts) {
        if (!SetWindowPos_orig(window,after,0,0,0,0,
                SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_NOSENDCHANGING)) break;
        state.lowered.push_back(window);
        after=window;
    }
}

static void RaiseNavigationIsland(NavigationPane& state)
{
    if (!std::exchange(state.islandLowered,false)) return;
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    const HWND above=std::exchange(state.hostsAbove,nullptr);
    const std::vector<HWND> lowered=std::exchange(state.lowered,{});
    if (!state.island || !IsWindow(state.island) || !SetWindowPos_orig) return;
    std::vector<HWND> hosts;
    for (HWND window=GetWindow(root,GW_CHILD);window && window!=state.island;window=GetWindow(window,GW_HWNDNEXT))
        if (IsNavigationHost(state,window) || std::find(lowered.begin(),lowered.end(),window)!=lowered.end())
            hosts.push_back(window);
    // Back after the window above them before, while it is still below the island.
    HWND after=state.island;
    if (above && above!=state.island && GetParent(above)==root && !IsNavigationHost(state,above))
        for (HWND window=GetWindow(state.island,GW_HWNDNEXT);window;window=GetWindow(window,GW_HWNDNEXT))
            if (window==above) {after=above;break;}
    for (const HWND window:hosts) {
        if (!SetWindowPos_orig(window,after,0,0,0,0,
                SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOOWNERZORDER|SWP_NOSENDCHANGING)) {
            Wh_Log(L"Navigation pane: host z-order restore failed error=%lu",GetLastError());
            break;
        }
        after=window;
    }
}

static void StopNavigationMotion(NavigationPane& state,bool finish)
{
    CancelNavigationOpening(state);
    if (state.rendering.value) {
        xaml::Media::CompositionTarget::Rendering(state.rendering);
        state.rendering={};
    }
    const bool moving=std::exchange(state.moving,false);
    if (moving && finish) state.presentationUntil=GetTickCount64()+150;
    if (moving && finish) PlaceNavigationWindows(state,true);
    RaiseNavigationIsland(state);
}

static void StartNavigationMotion(InstanceHandle handle)
{
    if (stopping || !navigationPanes) return;
    const auto it=navigationPanes->find(handle);
    if (it==navigationPanes->end()) return;
    auto& state=*it->second;
    const auto control=state.control.get();
    if (state.changing || !state.applied || !control || !NavigationInline(control)) return;
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    // Hosts are at their native place before a motion. A window that no
    // longer qualifies, such as a reused handle, must not move with them.
    if (!state.island || !IsWindow(state.island)) state.island=NavigationIsland(control);
    std::erase_if(state.windows,[&state,root](const auto& window) {
        RECT current{};
        return !NavigationWindowRect(window.hwnd,root,&current) ||
            !IsNavigationBodyWindow(state,window.hwnd,current);
    });
    CaptureNavigationWindows(state);
    if (!state.island || state.windows.empty()) return;
    for (auto& window:state.windows) {
        RECT current{};
        if (!NavigationWindowRect(window.hwnd,root,&current)) continue;
        window.motionRight=window.requested.right;
        window.motionWidth=current.right-current.left;
    }
    state.storySeen=false;
    state.moving=true;state.motionStart=GetTickCount64();
    LowerNavigationIsland(state);
    if (state.rendering.value) return;
    state.rendering=xaml::Media::CompositionTarget::Rendering([handle](auto&&,auto&&) {
        if (stopping || !navigationPanes) return;
        const auto it=navigationPanes->find(handle);
        if (it==navigationPanes->end() || !it->second->moving) return;
        auto& state=*it->second;
        try {
            const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
            if (!root || IsIconic(root) || GetTickCount64()-state.motionStart>2000) {
                StopNavigationMotion(state,true);return;
            }
            // The native transition can report its state change long after
            // the content timeline ends. Finish with the timeline instead.
            const auto story=ActiveNavigationStory(state);
            if (story) state.storySeen=true;
            else if (state.storySeen) {StopNavigationMotion(state,true);return;}
            CaptureNavigationWindows(state);
            PlaceNavigationWindows(state,false);
            TaskManagerMicaSurface::Follow();
        } catch (...) {
            const auto error=winrt::to_hresult();
            try {StopNavigationMotion(state,true);} catch (...) {}
            Wh_Log(L"Navigation pane: host animation hr=0x%08lX",error);
        }
    });
}

static void BeginNavigationOpening(InstanceHandle handle)
{
    if (stopping || !navigationPanes) return;
    const auto it=navigationPanes->find(handle);
    if (it==navigationPanes->end()) return;
    auto& state=*it->second;
    const auto control=state.control.get();
    if (!control || !NavigationInline(control) || !control.IsPaneOpen() || state.changing) {
        if (!state.moving) RaiseNavigationIsland(state);
        return;
    }
    CancelNavigationOpening(state);
    state.openingActive=control.DisplayMode()==xaml::Controls::SplitViewDisplayMode::CompactInline?
        state.openingCompact:state.openingFull;
    if (!state.openingActive) {StopNavigationMotion(state,true);return;}
    const auto generation=state.openingGeneration;
    state.openingCompleted=state.openingActive.Completed([handle,generation](auto&&,auto&&) {
        if(stopping || !navigationPanes) return;
        const auto it=navigationPanes->find(handle);
        if(it==navigationPanes->end() || it->second->openingGeneration!=generation || !it->second->openingActive) return;
        try {StopNavigationMotion(*it->second,true);}
        catch (...) {Wh_Log(L"Navigation pane: content opening finish hr=0x%08lX",winrt::to_hresult());}
    });
    // The SplitView has already committed its expanded state without a pane
    // transition. Only the original content timeline runs on this storyboard.
    state.openingActive.Begin();
    StartNavigationMotion(handle);
    PlaceNavigationWindows(state,false);
}

static bool AdaptivePaneApplied();

// In the compact display mode the pane opens over the content, but Task
// Manager still lays its hosts out beside the open pane. Keep them beside
// the compact strip instead.
static bool AdjustOverlayWindow(HWND window,HWND root,int& x,int& y,int& width,int& height,UINT& flags)
{
    if ((flags&SWP_NOMOVE) || !AdaptivePaneApplied()) return false;
    for (auto& [handle,owned]:*navigationPanes) {
        auto& state=*owned;
        const auto control=state.control.get();
        if (!control || control.DisplayMode()!=xaml::Controls::SplitViewDisplayMode::CompactOverlay ||
            control.FlowDirection()!=xaml::FlowDirection::LeftToRight) continue;
        if (!state.island || !IsWindow(state.island)) state.island=NavigationIsland(control);
        RECT island{},current{};
        if (!NavigationWindowRect(state.island,root,&island) || !NavigationWindowRect(window,root,&current)) continue;
        const RECT requested{x,y,x+((flags&SWP_NOSIZE)?current.right-current.left:width),
            y+((flags&SWP_NOSIZE)?current.bottom-current.top:height)};
        if (!IsNavigationBodyWindow(state,window,requested)) continue;
        const double scale=control.XamlRoot().RasterizationScale();
        const double open=control.OpenPaneLength()*scale,compact=control.CompactPaneLength()*scale;
        if (!std::isfinite(open) || !std::isfinite(compact) || open<=compact || open>32768 ||
            requested.left-island.left<open-2) continue;
        const int shift=static_cast<int>(std::lround(open-compact));
        x-=shift;
        width=requested.right-requested.left+shift;
        height=requested.bottom-requested.top;
        flags&=~SWP_NOSIZE;
        return true;
    }
    return false;
}

static HRGN OpenPaneRegion(const NavigationPane& state,HRGN like)
{
    const auto control=state.control.get();
    RECT box{};
    if (!control || !like || GetRgnBox(like,&box)==ERROR) return nullptr;
    const double open=control.OpenPaneLength()*control.XamlRoot().RasterizationScale();
    if (!std::isfinite(open) || open<=0 || open>32768) return nullptr;
    const LONG right=box.left+static_cast<LONG>(std::lround(open));
    return right>box.right?CreateRectRgn(box.left,box.top,right,box.bottom):nullptr;
}

static void ApplyPendingRegion(NavigationPane& state)
{
    state.overlayTransition=false;
    const HRGN pending=std::exchange(state.pendingRegion,nullptr);
    if (!pending) return;
    if (!state.island || !IsWindow(state.island) || !SetWindowRgn_orig ||
        !SetWindowRgn_orig(state.island,pending,TRUE))
        DeleteObject(pending);
}

static void BeginOverlayRegion(NavigationPane& state)
{
    const auto control=state.control.get();
    if (!control || !SetWindowRgn_orig) return;
    if (!state.island || !IsWindow(state.island)) state.island=NavigationIsland(control);
    if (!state.island) return;
    state.overlayTransition=true;
    if (state.pendingRegion) return;
    HRGN current=CreateRectRgn(0,0,0,0);
    if (!current) return;
    if (GetWindowRgn(state.island,current)==ERROR) {DeleteObject(current);return;}
    const HRGN open=OpenPaneRegion(state,current);
    if (!open) {DeleteObject(current);return;}
    if (!SetWindowRgn_orig(state.island,open,TRUE)) {DeleteObject(open);DeleteObject(current);return;}
    state.pendingRegion=current;
}

bool AdjustNavigationRegion(HWND window,HRGN& region)
{
    if (stopping || !OnUiThread() || !navigationPanes) return false;
    for (auto& [handle,owned]:*navigationPanes) {
        auto& state=*owned;
        if (!state.overlayTransition || window!=state.island) continue;
        if (GetTickCount64()>=state.presentationUntil) {
            // The transition never reported its end.
            ApplyPendingRegion(state);
            return false;
        }
        const HRGN open=region?OpenPaneRegion(state,region):nullptr;
        if (!open) {
            // Already as wide as the open pane: it supersedes the saved one.
            if (state.pendingRegion) DeleteObject(std::exchange(state.pendingRegion,nullptr));
            return false;
        }
        if (state.pendingRegion) DeleteObject(state.pendingRegion);
        state.pendingRegion=region;
        region=open;
        return true;
    }
    return false;
}

// The caller keeps a region that SetWindowRgn did not take.
void ReleaseNavigationRegion(HRGN region)
{
    if (!navigationPanes) return;
    for (auto& [handle,owned]:*navigationPanes)
        if (owned->pendingRegion==region) owned->pendingRegion=nullptr;
}

bool AdjustNavigationWindow(HWND window,int& x,int& y,int& width,int& height,UINT& flags)
{
    if (stopping || !OnUiThread() || !navigationPanes) return false;
    const HWND root=g_taskManagerWindow.load(std::memory_order_acquire);
    if (!window || GetParent(window)!=root) return false;
    if (AdjustOverlayWindow(window,root,x,y,width,height,flags)) return true;
    if (!g_settings.NavigationPaneAnimation) return false;
    for (auto& [handle,owned]:*navigationPanes) {
        auto& state=*owned;
        const auto control=state.control.get();
        if (!state.applied || state.placing || !control) continue;
        auto it=std::find_if(state.windows.begin(),state.windows.end(),[window](const auto& item){return item.hwnd==window;});
        RECT requested{};
        if (it!=state.windows.end()) requested=it->requested;
        else if (!NavigationWindowRect(window,root,&requested)) continue;
        if (!(flags&SWP_NOMOVE)) {
            const LONG oldWidth=requested.right-requested.left,oldHeight=requested.bottom-requested.top;
            requested={x,y,x+oldWidth,y+oldHeight};
        }
        if (!(flags&SWP_NOSIZE)) {requested.right=requested.left+width;requested.bottom=requested.top+height;}
        if (it==state.windows.end()) {
            if (!IsNavigationBodyWindow(state,window,requested)) continue;
            state.windows.push_back(MakeNavigationWindow(state,window,requested));it=std::prev(state.windows.end());
        } else {
            it->requested=requested;
        }
        if (!state.moving || (flags&(SWP_NOMOVE|SWP_NOSIZE))==(SWP_NOMOVE|SWP_NOSIZE)) return false;
        int delta=0,offset=0;RECT target{};
        if (!NavigationOffsets(state,&delta,&offset) ||
            !NavigationHostRect(state,*it,delta,offset,&target)) return false;
        x=target.left;y=target.top;width=target.right-target.left;height=target.bottom-target.top;
        flags&=~(SWP_NOMOVE|SWP_NOSIZE);
        return true;
    }
    return false;
}
static void RestoreNavigation(NavigationPane& state,bool settle)
{
    ApplyPendingRegion(state);
    const auto control=state.control.get();
    if (state.group) {
        if (state.changingState.value) state.group.CurrentStateChanging(state.changingState);
        if (state.changedState.value) state.group.CurrentStateChanged(state.changedState);
    }
    state.changingState={};state.changedState={};
    StopNavigationMotion(state,settle || (control && control.IsLoaded()));
    if (state.applied && settle && control && control.IsLoaded()) {
        // Finish at the logical pane state before detaching a running transition.
        const bool right=control.FlowDirection()==xaml::FlowDirection::RightToLeft;
        const auto mode=control.DisplayMode();
        const wchar_t* target=L"Closed";
        if (control.IsPaneOpen()) {
            if (mode==xaml::Controls::SplitViewDisplayMode::Overlay) target=right?L"OpenOverlayRight":L"OpenOverlayLeft";
            else if (mode==xaml::Controls::SplitViewDisplayMode::CompactOverlay) target=right?L"OpenCompactOverlayRight":L"OpenCompactOverlayLeft";
            else target=right?L"OpenInlineRight":L"OpenInlineLeft";
        } else if (mode==xaml::Controls::SplitViewDisplayMode::CompactOverlay || mode==xaml::Controls::SplitViewDisplayMode::CompactInline)
            target=right?L"ClosedCompactRight":L"ClosedCompactLeft";
        // The state manager keeps tracking a removed transition it still runs
        // and stops it on the next state change. A running one already leads
        // to the target state, where a new request does not stop it, and one
        // just begun still reports a stopped clock: always leave through
        // another state first.
        xaml::VisualStateManager::GoToState(control,wcscmp(target,L"Closed")?L"Closed":L"ClosedCompactLeft",false);
        xaml::VisualStateManager::GoToState(control,target,false);
    }
    if (state.group) for (const auto transition:state.added) {
        unsigned index=0;
        if (state.group.Transitions().IndexOf(transition,index)) state.group.Transitions().RemoveAt(index);
    }
    state.added.clear();state.reference=nullptr;state.group=nullptr;
    state.openingCompact=nullptr;state.openingFull=nullptr;
    if (state.paneRoot && state.paneRoot.Clip()==state.paneClip) state.paneRoot.Clip(state.originalPaneClip);
    state.paneRoot=nullptr;state.originalPaneClip=nullptr;state.paneClip=nullptr;
    state.windows.clear();state.island=nullptr;state.contentTransform=nullptr;state.animationTargets.clear();
    state.applied=false;state.attempted=false;
}

static void ApplyNavigation(NavigationPane& state,bool enabled)
{
    if (state.changing) return;
    const auto control=state.control.get();
    if (!control) return;
    state.changing=true;
    struct Guard { NavigationPane& state; ~Guard() {state.changing=false;} } guard{state};
    if (!enabled) {RestoreNavigation(state,true);return;}
    if (state.applied) {
        state.reference.CompactPaneLength(control.CompactPaneLength());
        state.reference.OpenPaneLength(control.OpenPaneLength());
        return;
    }
    if (state.attempted) return;
    xaml::FrameworkElement owner{nullptr};
    const auto group=FindPaneStates(control,&owner);
    if (!group) return; // The template can still be realizing its children.
    if (group.Transitions().Size()) {state.attempted=true;return;}
    const auto contentTransform=owner.FindName(L"ContentTransform").try_as<xaml::Media::CompositeTransform>();
    if (!contentTransform) {
        state.attempted=true;
        Wh_Log(L"Navigation pane: content animation transform unavailable");
        return;
    }
    const auto parent=xaml::Media::VisualTreeHelper::GetParent(control).try_as<xaml::Controls::Panel>();
    if (!parent) return;
    state.attempted=true;
    xaml::Controls::SplitView reference;
    reference.Name(L"ModernizerNavigationReference");
    reference.RequestedTheme(control.ActualTheme());
    reference.CompactPaneLength(control.CompactPaneLength());
    reference.OpenPaneLength(control.OpenPaneLength());
    reference.DisplayMode(control.DisplayMode());
    reference.Width(0);reference.Height(0);reference.Opacity(0);
    reference.IsHitTestVisible(false);reference.IsTabStop(false);
    struct ReferenceHost {
        xaml::Controls::Panel parent;
        xaml::Controls::SplitView control;
        ~ReferenceHost() {
            try {unsigned index=0;if(parent.Children().IndexOf(control,index)) parent.Children().RemoveAt(index);}
            catch (...) {Wh_Log(L"Navigation pane: reference cleanup hr=0x%08lX",winrt::to_hresult());}
        }
    } host{parent,reference};
    parent.Children().Append(reference);
    reference.ApplyTemplate();
    xaml::FrameworkElement referenceOwner{nullptr};
    const auto native=FindPaneStates(reference,&referenceOwner);
    if (!native || !native.Transitions().Size()) {
        Wh_Log(L"Navigation pane: native transitions unavailable; app states retained");
        return;
    }
    // Keep the app's complete template and state setters. Borrow Windows'
    // native timelines, resolving their named targets in the existing tree.
    // The retained reference keeps TemplateSettings length bindings alive.
    std::vector<xaml::DependencyObject> targets;
    for (const auto transition:native.Transitions())
        if (!RetargetNavigation(transition.Storyboard(),owner,targets)) return;
    state.reference=reference;state.group=group;
    state.animationTargets=std::move(targets);
    try {
        while (native.Transitions().Size()) {
            const auto transition=native.Transitions().GetAt(0);
            if (transition.To()==L"OpenInlineLeft" &&
                (transition.From()==L"ClosedCompactLeft" || transition.From()==L"Closed")) {
                const auto story=transition.Storyboard();
                xaml::Media::Animation::Storyboard content;
                if (story) for (unsigned index=story.Children().Size();index>0;--index) {
                    const auto timeline=story.Children().GetAt(index-1);
                    if (xaml::Media::Animation::Storyboard::GetTargetName(timeline)!=L"ContentTransform") continue;
                    story.Children().RemoveAt(index-1);
                    xaml::Media::Animation::Storyboard::SetTargetName(timeline,L"");
                    xaml::Media::Animation::Storyboard::SetTarget(timeline,contentTransform);
                    content.Children().Append(timeline);
                }
                if (!content.Children().Size()) winrt::throw_hresult(E_UNEXPECTED);
                if (transition.From()==L"ClosedCompactLeft") state.openingCompact=content;
                else state.openingFull=content;
                native.Transitions().RemoveAt(0);
                continue; // No opening pane transition: NavigationView expands immediately.
            }
            // The pane clip lives outside the native template here, so its
            // slide counts as a dependent animation and would not run.
            if (const auto story=transition.Storyboard()) for (const auto timeline:story.Children())
                if (xaml::Media::Animation::Storyboard::GetTargetName(timeline)==L"PaneClipRectangleTransform")
                    if (const auto clip=timeline.try_as<xaml::Media::Animation::DoubleAnimationUsingKeyFrames>())
                        clip.EnableDependentAnimation(true);
            state.added.push_back(transition);
            native.Transitions().RemoveAt(0);
            group.Transitions().Append(transition);
        }
        state.applied=true;
        state.contentTransform=contentTransform;
        state.paneRoot=owner.FindName(L"PaneRoot").try_as<xaml::FrameworkElement>();
        const auto clipTransform=owner.FindName(L"PaneClipRectangleTransform").try_as<xaml::Media::CompositeTransform>();
        if (state.paneRoot && clipTransform) {
            state.originalPaneClip=state.paneRoot.Clip();
            state.paneClip=xaml::Media::RectangleGeometry();
            state.paneClip.Transform(clipTransform);
            RefreshNavigationClip(state);
        }
        CaptureNavigationWindows(state);
        const InstanceHandle handle=state.handle;
        state.changingState=group.CurrentStateChanging([handle](auto&&,auto&&) {
            try {
                if (stopping || !navigationPanes || navigationSnapping) return;
                const auto it=navigationPanes->find(handle);
                if (it==navigationPanes->end()) return;
                auto& state=*it->second;
                CancelNavigationOpening(state);
                const auto control=state.control.get();
                // Task Manager hides the content hosts while the overlay pane
                // changes, although they stay in place: keep their copy shown.
                if (control && control.DisplayMode()==xaml::Controls::SplitViewDisplayMode::CompactOverlay) {
                    state.presentationUntil=GetTickCount64()+1000;
                    BeginOverlayRegion(state);
                }
                // Before the pane's new state is drawn: a slow first frame
                // must not show the pane over content that has not moved yet.
                if (control && NavigationInline(control) && NavigationEnabled()) {
                    CaptureNavigationWindows(state);
                    LowerNavigationIsland(state);
                }
                if (control && control.IsPaneOpen() && NavigationInline(control)) return;
                StartNavigationMotion(handle);
            }
            catch (...) {
                const auto error=winrt::to_hresult();
                if (navigationPanes) {
                    const auto it=navigationPanes->find(handle);
                    if(it!=navigationPanes->end()) try {StopNavigationMotion(*it->second,true);} catch (...) {}
                }
                Wh_Log(L"Navigation pane: animation start hr=0x%08lX",error);
            }
        });
        state.changedState=group.CurrentStateChanged([handle](auto&&,auto&&) {
            if (stopping || !navigationPanes || navigationSnapping) return;
            const auto it=navigationPanes->find(handle);
            if (it==navigationPanes->end()) return;
            try {
                const auto control=it->second->control.get();
                if (control && control.IsPaneOpen() && NavigationInline(control)) BeginNavigationOpening(handle);
                else StopNavigationMotion(*it->second,true);
                if (control && control.DisplayMode()==xaml::Controls::SplitViewDisplayMode::CompactOverlay)
                    it->second->presentationUntil=GetTickCount64()+300;
                ApplyPendingRegion(*it->second);
            }
            catch (...) {
                const auto error=winrt::to_hresult();
                try {StopNavigationMotion(*it->second,true);} catch (...) {}
                Wh_Log(L"Navigation pane: animation finish hr=0x%08lX",error);
            }
        });
    } catch (...) {
        const auto error=winrt::to_hresult();
        RestoreNavigation(state,false);state.attempted=true;
        Wh_Log(L"Navigation pane: transition restore failed hr=0x%08lX",error);
    }
}

static bool NavigationEnabled()
{
    return !stopping && g_settings.NavigationPaneAnimation && SysAnimationsEnabled() &&
        g_navigationMotionHooksReady.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

static void ObserveNavigation(InstanceHandle handle,const Inspectable& object)
{
    const auto control=object.try_as<xaml::Controls::SplitView>();
    if (!control || control.Name()!=L"RootSplitView") return;
    if (!navigationPanes) navigationPanes=std::make_unique<NavigationPanes>().release();
    if (navigationPanes->contains(handle)) return;
    auto state=std::make_unique<NavigationPane>();state->control=winrt::make_weak(control);state->handle=handle;
    auto* saved=state.get();navigationPanes->emplace(handle,std::move(state));
    saved->callback=control.RegisterPropertyChangedCallback(xaml::Controls::Control::TemplateProperty(),
        [handle](auto&&,auto&&) {
            if(stopping || !navigationPanes) return;
            const auto it=navigationPanes->find(handle);
            if(it==navigationPanes->end() || it->second->changing) return;
            try {RestoreNavigation(*it->second,false);}
            catch (...) {Wh_Log(L"Navigation pane: template change hr=0x%08lX",winrt::to_hresult());}
        });
    saved->layout=control.LayoutUpdated([handle](auto&&,auto&&) {
        if(stopping || !navigationPanes) return;
        const auto it=navigationPanes->find(handle);
        if(it==navigationPanes->end() || it->second->changing) return;
        try {
            if (it->second->applied) RefreshNavigationClip(*it->second);
            else if (!it->second->attempted) ApplyNavigation(*it->second,NavigationEnabled());
        }
        catch (...) {Wh_Log(L"Navigation pane: realization hr=0x%08lX",winrt::to_hresult());}
    });
    ApplyNavigation(*saved,NavigationEnabled());
}
// NavigationView's own adaptive layout. Auto keeps the pane expanded beside
// the content in wide windows (a pane restored closed stays closed), and in narrower ones opens it over the content
// and closes it after a choice. A zero compact threshold keeps the compact
// strip instead of the minimal mode, which has no toggle in Task Manager.
// The control is WinUI 2, compiled into Taskmgr and without a projection
// here, so its properties go through the XAML diagnostics service.
struct AdaptivePane {
    InstanceHandle handle=0;
    winrt::weak_ref<xaml::FrameworkElement> element;
    winrt::event_token layout{},keepClosed{};
    winrt::com_ptr<IVisualTreeService3> service;
    struct Saved { unsigned index; bool local; std::wstring type,value; };
    std::vector<Saved> saved;
    bool applied=false,attempted=false;
    // The summary views size the navigation island to nothing, which leaves
    // the expanded mode and forgets a pane the app closed: Auto reopens it
    // when the view ends. A pane closed at the start stays closed.
    bool closedForSummary=false;
    ULONGLONG keepClosedUntil=0;
};
static AdaptivePane* adaptivePane=nullptr;
static winrt::com_ptr<IVisualTreeService3> TreeService();

static constexpr struct { const wchar_t* name; const wchar_t* value; } kAdaptiveValues[]={
    {L"PaneDisplayMode",L"Auto"},
    {L"CompactModeThresholdWidth",L"0"},
};

class PropertyChain {
public:
    unsigned sourceCount=0,valueCount=0;
    PropertyChainSource* sources=nullptr;
    PropertyChainValue* values=nullptr;
    PropertyChain()=default;
    PropertyChain(const PropertyChain&)=delete;
    PropertyChain& operator=(const PropertyChain&)=delete;
    ~PropertyChain()
    {
        for (unsigned i=0;sources && i<sourceCount;++i) {
            SysFreeString(sources[i].TargetType);SysFreeString(sources[i].Name);
            SysFreeString(sources[i].SrcInfo.FileName);SysFreeString(sources[i].SrcInfo.Hash);
        }
        for (unsigned i=0;values && i<valueCount;++i) {
            SysFreeString(values[i].Type);SysFreeString(values[i].DeclaringType);
            SysFreeString(values[i].ValueType);SysFreeString(values[i].ItemType);
            SysFreeString(values[i].Value);SysFreeString(values[i].PropertyName);
        }
        CoTaskMemFree(sources);CoTaskMemFree(values);
    }
};

static const PropertyChainValue* FindChainValue(const PropertyChain& chain,const wchar_t* name)
{
    for (unsigned i=0;i<chain.valueCount;++i) {
        const auto& value=chain.values[i];
        if (value.PropertyName && !wcscmp(value.PropertyName,name) && !value.Overridden) return &value;
    }
    return nullptr;
}

static bool ChainValueTrue(const PropertyChainValue* value)
{
    return value && value->Value && (!wcscmp(value->Value,L"1") || !_wcsicmp(value->Value,L"True"));
}

static HRESULT SetAdaptiveProperty(AdaptivePane& state,unsigned index,const std::wstring& type,const wchar_t* value)
{
    InstanceHandle created=0;
    BSTR typeText=SysAllocString(type.c_str()),valueText=SysAllocString(value);
    HRESULT hr=typeText && valueText?state.service->CreateInstance(typeText,valueText,&created):E_OUTOFMEMORY;
    SysFreeString(typeText);SysFreeString(valueText);
    if (SUCCEEDED(hr)) hr=state.service->SetProperty(state.handle,created,index);
    return hr;
}

class NavigationSnap {
public:
    NavigationSnap()
    {
        if (!navigationPanes) return;
        for (const auto& [handle,owned]:*navigationPanes) {
            const auto& state=*owned;
            // A running transition must not be removed from its group.
            if (state.moving || (state.group && ActiveNavigationStory(state))) return;
        }
        navigationSnapping=true;
        for (const auto& [handle,owned]:*navigationPanes) {
            const auto& state=*owned;
            if (!state.group) continue;
            for (const auto& transition:state.added) {
                unsigned index=0;
                if (!state.group.Transitions().IndexOf(transition,index)) continue;
                state.group.Transitions().RemoveAt(index);
                removed.push_back({state.group,transition});
            }
        }
    }
    ~NavigationSnap()
    {
        navigationSnapping=false;
        for (const auto& [group,transition]:removed)
            try {group.Transitions().Append(transition);}
            catch (...) {Wh_Log(L"Adaptive pane: transition restore hr=0x%08lX",winrt::to_hresult());}
    }
    NavigationSnap(const NavigationSnap&)=delete;
    NavigationSnap& operator=(const NavigationSnap&)=delete;
private:
    std::vector<std::pair<xaml::VisualStateGroup,xaml::VisualTransition>> removed;
};

static void ApplyAdaptivePane(AdaptivePane& state,bool enabled)
{
    if (enabled && !state.applied) {
        if (!state.service) state.service=TreeService();
        if (!state.service) return;
        PropertyChain chain;
        HRESULT hr=state.service->GetPropertyValuesChain(state.handle,&chain.sourceCount,&chain.sources,
            &chain.valueCount,&chain.values);
        if (FAILED(hr)) {Wh_Log(L"Adaptive pane: properties hr=0x%08lX",hr);return;}
        state.saved.clear();
        // Task Manager restores the pane state it saved at close; Auto would
        // open the pane in a wide window regardless.
        const auto paneOpen=FindChainValue(chain,L"IsPaneOpen");
        const bool keepClosed=paneOpen && !ChainValueTrue(paneOpen);
        std::optional<NavigationSnap> snap;
        if (keepClosed) snap.emplace();
        for (const auto& wanted:kAdaptiveValues) {
            const auto found=FindChainValue(chain,wanted.name);
            if (!found) {Wh_Log(L"Adaptive pane: %s unavailable",wanted.name);continue;}
            const bool local=found->PropertyChainIndex<chain.sourceCount &&
                chain.sources[found->PropertyChainIndex].Source==BaseValueSourceLocal;
            const std::wstring type=found->ValueType && *found->ValueType?found->ValueType:
                (found->Type?found->Type:L"");
            const std::wstring original=found->Value?found->Value:L"";
            Wh_Log(L"Adaptive pane: %s=%s (%s, %s)",wanted.name,original.c_str(),type.c_str(),local?L"local":L"default");
            hr=SetAdaptiveProperty(state,found->Index,type,wanted.value);
            if (FAILED(hr)) {Wh_Log(L"Adaptive pane: set %s hr=0x%08lX",wanted.name,hr);continue;}
            state.saved.push_back({found->Index,local,type,original});
        }
        state.applied=!state.saved.empty();
        // Closing an open pane through the property marks it closed by the
        // app, so NavigationView keeps it closed while the window resizes.
        PropertyChain after;
        if (state.applied && keepClosed && SUCCEEDED(state.service->GetPropertyValuesChain(state.handle,
                &after.sourceCount,&after.sources,&after.valueCount,&after.values))) {
            const auto open=FindChainValue(after,L"IsPaneOpen");
            if (ChainValueTrue(open)) {
                const std::wstring type=open->ValueType && *open->ValueType?open->ValueType:(open->Type?open->Type:L"");
                hr=SetAdaptiveProperty(state,open->Index,type,L"False");
                if (FAILED(hr)) Wh_Log(L"Adaptive pane: keep closed hr=0x%08lX",hr);
            }
        }
    } else if (!enabled && state.applied) {
        state.applied=false;
        if (!state.service) return;
        for (const auto& saved:state.saved) {
            const HRESULT hr=saved.local?SetAdaptiveProperty(state,saved.index,saved.type,saved.value.c_str()):
                state.service->ClearProperty(state.handle,saved.index);
            if (FAILED(hr)) Wh_Log(L"Adaptive pane: restore hr=0x%08lX",hr);
        }
        state.saved.clear();
    }
}

static bool AdaptivePaneOpen(AdaptivePane& state,PropertyChain& chain,const PropertyChainValue** value)
{
    if (!state.service || FAILED(state.service->GetPropertyValuesChain(state.handle,&chain.sourceCount,
            &chain.sources,&chain.valueCount,&chain.values)))
        return false;
    *value=FindChainValue(chain,L"IsPaneOpen");
    return *value && ChainValueTrue(*value);
}

static void StopKeepingClosed(AdaptivePane& state)
{
    state.keepClosedUntil=0;
    if (!state.keepClosed.value) return;
    if (const auto element=state.element.get()) element.LayoutUpdated(state.keepClosed);
    state.keepClosed={};
}

// Before the frame that would show it: closing through the property marks
// the pane closed by the app again.
static void KeepPaneClosed()
{
    if (!adaptivePane) return;
    auto& state=*adaptivePane;
    if (stopping || !state.applied || GetTickCount64()>=state.keepClosedUntil) {StopKeepingClosed(state);return;}
    PropertyChain chain;
    const PropertyChainValue* open=nullptr;
    if (!AdaptivePaneOpen(state,chain,&open)) return;
    StopKeepingClosed(state);
    const std::wstring type=open->ValueType && *open->ValueType?open->ValueType:(open->Type?open->Type:L"");
    NavigationSnap snap;
    const HRESULT hr=SetAdaptiveProperty(state,open->Index,type,L"False");
    if (FAILED(hr)) Wh_Log(L"Adaptive pane: summary close hr=0x%08lX",hr);
}

void SummaryViewChanged(bool summary)
{
    if (!OnUiThread() || !adaptivePane || !adaptivePane->applied) return;
    auto& state=*adaptivePane;
    try {
        if (summary) {
            StopKeepingClosed(state);
            PropertyChain chain;
            const PropertyChainValue* open=nullptr;
            state.closedForSummary=!AdaptivePaneOpen(state,chain,&open) && open;
            return;
        }
        if (!std::exchange(state.closedForSummary,false)) return;
        const auto element=state.element.get();
        if (!element) return;
        state.keepClosedUntil=GetTickCount64()+2000;
        if (!state.keepClosed.value) state.keepClosed=element.LayoutUpdated([](auto&&,auto&&) {
            try {KeepPaneClosed();}
            catch (...) {Wh_Log(L"Adaptive pane: summary close hr=0x%08lX",winrt::to_hresult());}
        });
    } catch (...) {Wh_Log(L"Adaptive pane: summary view hr=0x%08lX",winrt::to_hresult());}
}

static bool AdaptiveEnabled() {return !stopping && g_settings.NavigationPaneAdaptive;}
static bool AdaptivePaneApplied() {return adaptivePane && adaptivePane->applied;}

static void ObserveAdaptivePane(InstanceHandle handle,const Inspectable& object,LPCWSTR type)
{
    if (adaptivePane || !type || wcscmp(type,L"Microsoft.UI.Xaml.Controls.NavigationView")) return;
    const auto element=object.try_as<xaml::FrameworkElement>();
    if (!element) return;
    adaptivePane=new AdaptivePane{};
    adaptivePane->handle=handle;
    adaptivePane->element=winrt::make_weak(element);
    // Outside the tree-change callback, once Task Manager has set it up.
    adaptivePane->layout=element.LayoutUpdated([](auto&&,auto&&) {
        if (stopping || !adaptivePane || adaptivePane->attempted) return;
        adaptivePane->attempted=true;
        try {
            if (const auto element=adaptivePane->element.get()) element.LayoutUpdated(std::exchange(adaptivePane->layout,{}));
            ApplyAdaptivePane(*adaptivePane,AdaptiveEnabled());
        } catch (...) {Wh_Log(L"Adaptive pane: apply hr=0x%08lX",winrt::to_hresult());}
    });
}

// While Task Manager closes, its pane event handlers are released before the
// XAML tree. A restored property or state now would raise pane events into
// them, so a closing window only loses the mod's handlers.
static void ForgetAdaptivePane(bool closing=false)
{
    if (!adaptivePane) return;
    std::unique_ptr<AdaptivePane> state(std::exchange(adaptivePane,nullptr));
    try {
        if (const auto element=state->element.get(); element && state->layout.value) element.LayoutUpdated(state->layout);
        StopKeepingClosed(*state);
        if (!closing) ApplyAdaptivePane(*state,false);
    } catch (...) {Wh_Log(L"Adaptive pane: restore hr=0x%08lX",winrt::to_hresult());}
}

static void AbandonNavigation(NavigationPane& state)
{
    ApplyPendingRegion(state);
    if (state.group) {
        if (state.changingState.value) state.group.CurrentStateChanging(state.changingState);
        if (state.changedState.value) state.group.CurrentStateChanged(state.changedState);
    }
    state.changingState={};state.changedState={};
    CancelNavigationOpening(state);
    if (state.rendering.value) xaml::Media::CompositionTarget::Rendering(std::exchange(state.rendering,{}));
    state.moving=false;
}

static void Forget(InstanceHandle handle,bool closing=false)
{
    if (adaptivePane && adaptivePane->handle==handle) ForgetAdaptivePane(closing);
    if (navigationPanes) {
        const auto it=navigationPanes->find(handle);
        if (it!=navigationPanes->end()) {
            try {
                if (const auto control=it->second->control.get()) {
                    control.UnregisterPropertyChangedCallback(xaml::Controls::Control::TemplateProperty(),it->second->callback);
                    control.LayoutUpdated(it->second->layout);
                    if (!closing) ApplyNavigation(*it->second,false);
                }
                if (closing) AbandonNavigation(*it->second);
            } catch (...) {Wh_Log(L"Navigation pane: restore hr=0x%08lX",winrt::to_hresult());}
            navigationPanes->erase(it);
        }
    }
    if (searchParts) {
        const auto it=searchParts->find(handle);
        if (it!=searchParts->end()) {
            try {
                if (const auto owner=it->second->focusOwner.get(); owner && it->second->focusCallback)
                    owner.UnregisterPropertyChangedCallback(xaml::Controls::Control::FocusStateProperty(),it->second->focusCallback);
                if (const auto element=it->second->element.get()) {
                    element.UnregisterPropertyChangedCallback(it->second->property,it->second->callback);
                    if (it->second->strokeProperty)
                        element.UnregisterPropertyChangedCallback(it->second->strokeProperty,it->second->strokeCallback);
                    element.SizeChanged(it->second->resized);
                    ApplySearch(*it->second,false);
                }
            } catch (...) { Wh_Log(L"Search pill: restore hr=0x%08lX",winrt::to_hresult()); }
            searchParts->erase(it);
        }
    }
    if (xamlContents) {
        const auto it = xamlContents->find(handle);
        if (it != xamlContents->end()) {
            auto& state = *it->second;
            try {
                if (auto element = state.element.get()) {
                    if (state.layout.value) element.LayoutUpdated(state.layout);
                    if (state.loaded.value) element.Loaded(state.loaded);
                    if (state.unloaded.value) element.Unloaded(state.unloaded);
                    if (state.visibility) element.UnregisterPropertyChangedCallback(xaml::UIElement::VisibilityProperty(), state.visibility);
                    if (state.opacity) element.UnregisterPropertyChangedCallback(xaml::UIElement::OpacityProperty(), state.opacity);
                    if (state.content) element.UnregisterPropertyChangedCallback(xaml::Controls::ContentPresenter::ContentProperty(),state.content);
                }
                if (auto root = state.root.get(); root && state.rootChanged.value) root.Changed(state.rootChanged);
            } catch (...) { Wh_Log(L"Mica pane: XAML content subscription cleanup hr=0x%08lX", winrt::to_hresult()); }
            xamlContents->erase(it);
            UpdatePresentationGate();
        }
    }
    if (pageFrames) {
        const auto frame = pageFrames->find(handle);
        if (frame != pageFrames->end()) {
            try {
                if (auto target = frame->second->frame.get(); target && frame->second->callback)
                    target.UnregisterPropertyChangedCallback(xaml::Controls::ContentControl::ContentProperty(), frame->second->callback);
            } catch (...) { Wh_Log(L"Mica pane: page subscription cleanup hr=0x%08lX", winrt::to_hresult()); }
            pageFrames->erase(frame);
        }
    }
    if (!entries) return;
    const auto it = entries->find(handle);
    if (it == entries->end()) return;
    try {
        if (auto grid = it->second->grid.get()) {
            grid.UnregisterPropertyChangedCallback(xaml::Controls::Panel::BackgroundProperty(), it->second->callback);
            if (it->second->themeChanged.value) grid.ActualThemeChanged(it->second->themeChanged);
        }
        Restore(*it->second);
    } catch (...) { Wh_Log(L"Mica pane: XAML restore hr=0x%08lX", winrt::to_hresult()); }
    entries->erase(it);
}

static void Observe(InstanceHandle handle, const Inspectable& object, LPCWSTR type)
{
    if (!OnUiThread() || stopping) return;
    ObserveAdaptivePane(handle,object,type);
    ObserveNavigation(handle,object);
    ObserveSearch(handle,object);
    if (const auto presenter=object.try_as<xaml::Controls::ContentPresenter>(); IsStandaloneContent(presenter))
        ObserveXamlContent(handle,presenter);
    if (type && !wcscmp(type,L"TaskManagerApp.SettingsPage")) {
        if (const auto element = object.try_as<xaml::FrameworkElement>()) ObserveXamlContent(handle,element,true);
    }
    if (const auto frame = object.try_as<xaml::Controls::Frame>()) ObserveFrame(handle, frame);
    const auto grid = object.try_as<xaml::Controls::Grid>();
    if (!grid) return;
    const auto parent=xaml::Media::VisualTreeHelper::GetParent(grid);
    const bool standalone=IsStandaloneContent(parent.try_as<xaml::Controls::ContentPresenter>());
    if (!standalone && !IsPane(grid)) return;
    if (!entries) entries = std::make_unique<Entries>().release();
    if (entries->contains(handle)) return;
    auto state = std::make_unique<Entry>();
    state->grid = winrt::make_weak(grid);
    state->filledPane=standalone || (parent &&
        ClassifyPage(std::wstring_view{winrt::get_class_name(parent)})==PageKind::Native);
    auto* saved = state.get();
    entries->emplace(handle, std::move(state));
    if (saved->filledPane) saved->themeChanged=grid.ActualThemeChanged([handle](auto&&,auto&&) {
        if (stopping || !entries) return;
        const auto it=entries->find(handle);
        if (it==entries->end() || !it->second->applied) return;
        try { Apply(*it->second); }
        catch (...) { Wh_Log(L"Mica pane: XAML theme hr=0x%08lX",winrt::to_hresult()); }
    });
    saved->callback = grid.RegisterPropertyChangedCallback(xaml::Controls::Panel::BackgroundProperty(),
        [handle](const xaml::DependencyObject&, const xaml::DependencyProperty& property) {
            if (stopping || !entries || !OnUiThread()) return;
            const auto it = entries->find(handle);
            if (it == entries->end() || it->second->changing || !it->second->applied) return;
            try {
                if (const auto grid = it->second->grid.get()) {
                    // Keep the latest value Task Manager requests, including
                    // app-theme changes, so disabling restores its own brush.
                    it->second->original = grid.ReadLocalValue(property);
                    if (TaskManagerMica::Enabled()) Apply(*it->second);
                }
            } catch (...) { Wh_Log(L"Mica pane: XAML background hr=0x%08lX", winrt::to_hresult()); }
        });
    if (TaskManagerMica::Enabled()) Apply(*saved);
}

void Clear(bool closing)
{
    if (!OnUiThread()) return;
    ForgetAdaptivePane(closing);
    if (navigationPanes) {
        while (!navigationPanes->empty()) Forget(navigationPanes->begin()->first,closing);
        delete std::exchange(navigationPanes,nullptr);
    }
    if (searchObjectFocus) UnhookWinEvent(std::exchange(searchObjectFocus,nullptr));
    if (searchForeground) UnhookWinEvent(std::exchange(searchForeground,nullptr));
    if (searchParts) {
        while (!searchParts->empty()) Forget(searchParts->begin()->first);
        delete std::exchange(searchParts,nullptr);
    }
    if (entries) {
        while (!entries->empty()) Forget(entries->begin()->first);
        delete std::exchange(entries, nullptr);
    }
    if (pageFrames) {
        while (!pageFrames->empty()) Forget(pageFrames->begin()->first);
        delete std::exchange(pageFrames, nullptr);
    }
    // A closing window keeps its tree as it is: detach only.
    StopSettingsEntrance(!closing);
    settingsShown = false;
    if (xamlContents) {
        while (!xamlContents->empty()) Forget(xamlContents->begin()->first);
        delete std::exchange(xamlContents, nullptr);
    }
    xamlPageActive = frameXamlPageActive = false;
}

void Refresh(bool enabled)
{
    if (!OnUiThread()) return;
    if (adaptivePane && adaptivePane->attempted) {
        try {ApplyAdaptivePane(*adaptivePane,AdaptiveEnabled());}
        catch (...) {Wh_Log(L"Adaptive pane: refresh hr=0x%08lX",winrt::to_hresult());}
    }
    if (navigationPanes) for (auto& [handle,state] : *navigationPanes) {
        try {ApplyNavigation(*state,NavigationEnabled());}
        catch (...) {Wh_Log(L"Navigation pane: refresh hr=0x%08lX",winrt::to_hresult());}
    }
    if (searchParts) for (auto& [handle,state] : *searchParts) {
        try { ApplySearch(*state,!stopping && g_settings.RoundedButtons); }
        catch (...) { Wh_Log(L"Search pill: refresh hr=0x%08lX",winrt::to_hresult()); }
    }
    if (entries) {
        for (auto& [handle, state] : *entries) {
            try { if (enabled) Apply(*state); else Restore(*state); }
            catch (...) { Wh_Log(L"Mica pane: XAML refresh hr=0x%08lX", winrt::to_hresult()); }
        }
    }
    if (stopping) Clear();
}

static HMODULE ThisModule()
{
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
        GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&stopping), &module);
    return module;
}

class Watcher : public winrt::implements<Watcher, IVisualTreeServiceCallback2, winrt::non_agile> {
    winrt::com_ptr<IXamlDiagnostics> diagnostics;
    winrt::com_ptr<IVisualTreeService3> service;
    enum class State { Pending, Active, Stopped };
    std::atomic<State> state{State::Pending};
    winrt::handle worker;
public:
    explicit Watcher(winrt::com_ptr<IUnknown> site) :
        diagnostics(site.as<IXamlDiagnostics>()), service(site.as<IVisualTreeService3>()) {}
    winrt::com_ptr<IVisualTreeService3> Service() const { return service; }
    void Start()
    {
        // Stop waits for the worker, so it needs no reference on the mod.
        AddRef();
        HANDLE thread = CreateThread(nullptr, 0, [](void* param) WINAPI -> DWORD {
            auto* self = static_cast<Watcher*>(param);
            if (self->state == State::Pending) {
                // Advise can synchronously enter the UI thread; keeping it
                // off that thread avoids the diagnostics subscription hang.
                const HRESULT hr = self->service->AdviseVisualTreeChange(self);
                if (SUCCEEDED(hr)) {
                    auto expected = State::Pending;
                    if (!self->state.compare_exchange_strong(expected, State::Active)) {
                        const HRESULT unadvise = self->service->UnadviseVisualTreeChange(self);
                        if (FAILED(unadvise)) Wh_Log(L"Mica pane: XAML unadvise hr=0x%08lX", unadvise);
                    }
                } else Wh_Log(L"Mica pane: XAML advise hr=0x%08lX", hr);
            }
            self->Release();
            return 0;
        }, this, 0, nullptr);
        if (!thread) {
            const DWORD error = GetLastError();
            Release();
            winrt::throw_hresult(HRESULT_FROM_WIN32(error));
        }
        worker.attach(thread);
    }
    void Stop()
    {
        if (state.exchange(State::Stopped) == State::Active) {
            const HRESULT hr = service->UnadviseVisualTreeChange(this);
            if (FAILED(hr)) Wh_Log(L"Mica pane: XAML unadvise hr=0x%08lX", hr);
        }
        if (worker) WaitForSingleObject(worker.get(), INFINITE);
    }
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation,
        VisualElement element, VisualMutationType mutation) noexcept override
    {
        if (stopping || !OnUiThread()) return S_OK;
        try {
            if (mutation == Remove) Forget(element.Handle);
            else if (mutation == Add) {
                Inspectable object{nullptr};
                winrt::check_hresult(diagnostics->GetIInspectableFromHandle(element.Handle,
                    reinterpret_cast<::IInspectable**>(winrt::put_abi(object))));
                Observe(element.Handle, object, element.Type);
            }
        } catch (...) { Wh_Log(L"Mica pane: XAML element hr=0x%08lX", winrt::to_hresult()); }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle, VisualElementState, LPCWSTR) noexcept override { return S_OK; }
};
[[clang::no_destroy]] static winrt::com_ptr<Watcher> watcher;
static SRWLOCK watcherLock = SRWLOCK_INIT;

static winrt::com_ptr<IVisualTreeService3> TreeService()
{
    AcquireSRWLockShared(&watcherLock);
    winrt::com_ptr<IVisualTreeService3> service=watcher?watcher->Service():nullptr;
    ReleaseSRWLockShared(&watcherLock);
    return service;
}
static constexpr CLSID TapClsid{0x09b99c6c, 0x3859, 0x490a, {0x86,0xa9,0xbb,0x4a,0x2f,0xcc,0x1a,0x78}};

class Tap : public winrt::implements<Tap, IObjectWithSite, winrt::non_agile> {
    winrt::com_ptr<IUnknown> site;
public:
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* value) noexcept override
    {
        try {
            site.copy_from(value);
            if (value) {
                // Balance the reference taken by InitializeXamlDiagnosticsEx.
                FreeLibrary(ThisModule());
                // Checked and stored under the lock: Stop then always finds
                // the started watcher and joins it on its own thread.
                winrt::com_ptr<Watcher> previous;
                AcquireSRWLockExclusive(&watcherLock);
                try {
                    if (!stopping) {
                        auto next = winrt::make_self<Watcher>(site);
                        next->Start();
                        previous = std::exchange(watcher, next);
                    }
                } catch (...) { ReleaseSRWLockExclusive(&watcherLock); throw; }
                ReleaseSRWLockExclusive(&watcherLock);
                if (previous) previous->Stop();
            }
            return S_OK;
        } catch (...) { return winrt::to_hresult(); }
    }
    HRESULT STDMETHODCALLTYPE GetSite(REFIID iid, void** value) noexcept override { return site.as(iid, value); }
};

class Factory : public winrt::implements<Factory, IClassFactory, winrt::non_agile> {
public:
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID iid, void** value) noexcept override
    {
        *value = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        try { return winrt::make<Tap>().as(iid, value); } catch (...) { return winrt::to_hresult(); }
    }
    HRESULT STDMETHODCALLTYPE LockServer(BOOL) noexcept override { return S_OK; }
};

void Start()
{
    // AfterInit and the first UI refresh can both reach Start. Serialize the
    // thread handle with Stop, rather than relying on an atomic read/set pair.
    std::lock_guard initializationLock(initializationMutex);
    if (stopping || started ||
        (!g_settings.NavigationPaneAnimation && !g_settings.NavigationPaneAdaptive &&
        (!g_micaPaneRequested.load(std::memory_order_acquire) ||
        !g_micaHooksReady.load(std::memory_order_acquire))) ||
        !g_taskManagerWindow.load(std::memory_order_acquire) ||
        !GetModuleHandleW(L"Windows.UI.Xaml.dll")) return;
    if (initializationThread) {
        if (WaitForSingleObject(initializationThread, 0) != WAIT_OBJECT_0) return;
        CloseHandle(std::exchange(initializationThread, nullptr));
    }
    // Stop waits for this thread, so it needs no reference on the mod.
    const HMODULE module = ThisModule();
    if (!module) return;
    started = true;
    initializationThread = CreateThread(nullptr, 0, [](void* param) WINAPI -> DWORD {
        const HMODULE module = static_cast<HMODULE>(param);
        const HMODULE xamlModule = GetModuleHandleW(L"Windows.UI.Xaml.dll");
        const auto initialize = xamlModule ? reinterpret_cast<decltype(&InitializeXamlDiagnosticsEx)>(
            GetProcAddress(xamlModule, "InitializeXamlDiagnosticsEx")) : nullptr;
        HRESULT result = E_NOINTERFACE;
        wchar_t path[MAX_PATH]{};
        const DWORD chars = GetModuleFileNameW(module, path, ARRAYSIZE(path));
        if (initialize && chars && chars < ARRAYSIZE(path)) {
            for (unsigned i = 1; i <= 10000 && !stopping; ++i) {
                wchar_t connection[80]{};
                swprintf_s(connection, L"VisualDiagConnection%u", i);
                result = initialize(connection, GetCurrentProcessId(), L"", path, TapClsid, nullptr);
                if (result != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) break;
            }
        }
        if (FAILED(result)) {
            Wh_Log(L"Mica pane: XAML initialization hr=0x%08lX", result);
            started = false;
        }
        return 0;
    }, module, 0, nullptr);
    if (!initializationThread) started = false;
}

void Stop()
{
    stopping = true;
    HANDLE initialization=nullptr;
    {
        std::lock_guard initializationLock(initializationMutex);
        initialization=std::exchange(initializationThread,nullptr);
    }
    if (initialization) {
        WaitForSingleObject(initialization, INFINITE);
        CloseHandle(initialization);
    }
    winrt::com_ptr<Watcher> previous;
    AcquireSRWLockExclusive(&watcherLock);
    std::swap(watcher, previous);
    ReleaseSRWLockExclusive(&watcherLock);
    if (previous) previous->Stop();
}
}

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdll-attribute-on-redeclaration"
__declspec(dllexport) STDAPI DllGetClassObject(REFCLSID clsid, REFIID iid, void** value)
{
    *value = nullptr;
    if (clsid != TaskManagerMicaXaml::TapClsid) return CLASS_E_CLASSNOTAVAILABLE;
    try { return winrt::make<TaskManagerMicaXaml::Factory>().as(iid, value); }
    catch (...) { return winrt::to_hresult(); }
}
__declspec(dllexport) STDAPI DllCanUnloadNow() { return winrt::get_module_lock() ? S_FALSE : S_OK; }
#pragma clang diagnostic pop

// ── DirectUI types ──────────────────────────────────────────────────────

typedef unsigned short(DUI_STDCALL *DuiElement_GetID_t)(void*);
typedef bool(DUI_STDCALL *DuiElement_GetState_t)(void*);
typedef VOID(DUI_STDCALL *DuiElement_PaintBg_t)(void*, HDC, void*, LPRECT, LPRECT, LPRECT, LPRECT);
typedef VOID(DUI_STDCALL *DuiElement_PaintBorder_t)(void*, HDC, void*, LPRECT, LPCRECT);
typedef VOID(DUI_STDCALL *DuiElement_Fill_t)(void*, HDC, unsigned long, int, int, int, int, bool);
typedef VOID(DUI_STDCALL *DuiElement_Paint_t)(void*, HDC, LPCRECT, LPCRECT, LPRECT, LPRECT);
typedef void*(DUI_STDCALL *DuiElement_GetParent_t)(void*);
typedef const wchar_t*(DUI_STDCALL *DuiElement_GetClass_t)(void*, void**);
using DuiValueRelease_t = void(DUI_STDCALL*)(void*);
typedef VOID(DUI_STDCALL *DuiElement_OnDestroy_t)(void*);
using DUserDeleteHandle_t = BOOL(WINAPI*)(HANDLE);
typedef VOID(DUI_STDCALL *DuiElement_PaintStringContent_t)(void*, HDC, LPCRECT, void*, int);

static DuiElement_GetID_t DuiElement_GetID_orig = nullptr;
static DuiElement_GetState_t DuiElement_GetMouseFocused_orig = nullptr;
static DuiElement_GetState_t DuiButton_GetPressed_orig = nullptr;
static DuiElement_GetState_t DuiElement_GetSelected_orig = nullptr;
static DuiElement_GetState_t DuiElement_GetEnabled_orig = nullptr;
static DuiElement_PaintBg_t DuiElement_PaintBg_orig = nullptr;
static DuiElement_PaintBorder_t DuiElement_PaintBorder_orig = nullptr;
static DuiElement_Fill_t DuiElement_Fill_orig = nullptr;
static DuiElement_Paint_t DuiElement_Paint_orig = nullptr;
static DuiElement_GetParent_t DuiElement_GetParent_orig = nullptr;
static DuiElement_GetClass_t DuiElement_GetClass_orig = nullptr;
static DuiValueRelease_t DuiValue_Release_orig = nullptr;
static DuiElement_OnDestroy_t DuiElement_OnDestroy_orig = nullptr;
static DUserDeleteHandle_t DUser_DeleteHandle_orig = nullptr;
static DuiElement_PaintStringContent_t DuiElement_PaintStringContent_orig = nullptr;
static std::atomic<bool> g_duiElementLifetimeLive{false};
static std::atomic<bool> g_duserDeleteHandleLive{false};


struct FPUGuard {
    unsigned int prev;
    FPUGuard()  { _controlfp_s(&prev, 0, 0); }
    ~FPUGuard() { _controlfp_s(nullptr, prev, _MCW_EM | _MCW_PC | _MCW_RC | _MCW_DN); }
};

namespace WinUI {
inline constexpr float ControlCornerRadius = 4.f;
inline constexpr float OverlayCornerRadius = 8.f;
}

static ID2D1Factory1* g_d2dFactory = nullptr;

static DOUBLE g_recipCyclesPerSecond = 0.0;

static void TimerInitialize()
{
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    g_recipCyclesPerSecond = 1.0 / static_cast<DOUBLE>(freq.QuadPart);
}

static DOUBLE TimerGetSeconds()
{
    LARGE_INTEGER T1;
    QueryPerformanceCounter(&T1);
    return static_cast<DOUBLE>(T1.QuadPart) * g_recipCyclesPerSecond;
}

static GetThemeClass_t pGetThemeClass = nullptr;

static std::unordered_map<HTHEME, const std::wstring*> g_themeClassCache;
static std::unordered_set<std::wstring> g_themeClassNames;
static std::mutex g_themeClassCacheMutex; // protects both containers
static std::atomic<uint32_t> g_themeClassCacheGen{ 1 };
static void ThemeClassCacheBump()
{
    g_themeClassCacheGen.fetch_add(1, std::memory_order_release);
}

struct ThemeClassFrontEntry { HTHEME theme; uint32_t generation; const std::wstring* cls; };
static thread_local ThemeClassFrontEntry g_themeClassFront[64];

static const std::wstring* InternThemeClassLocked(const wchar_t* name)
{
    constexpr size_t kThemeClassNamesMax = 256;
    auto it = g_themeClassNames.find(name);
    if (it != g_themeClassNames.end()) return &*it;
    if (g_themeClassNames.size() >= kThemeClassNamesMax) return nullptr;
    return &*g_themeClassNames.emplace(name).first;
}

static std::wstring* ThreadThemeClassScratch();

static const std::wstring& GetCachedThemeClass(HTHEME hTheme)
{
    static const std::wstring kNoClass;
    if (!pGetThemeClass) {
        HMODULE hUx = GetModuleHandleW(L"uxtheme.dll");
        if (hUx) {
            pGetThemeClass = (GetThemeClass_t)GetProcAddress(hUx, "GetThemeClass");
            if (!pGetThemeClass)
                pGetThemeClass = (GetThemeClass_t)GetProcAddress(hUx, MAKEINTRESOURCEA(74));
        }
        if (!pGetThemeClass) return kNoClass;
    }

    const uint32_t generation = g_themeClassCacheGen.load(std::memory_order_acquire);
    ThemeClassFrontEntry& slot =
        g_themeClassFront[(reinterpret_cast<uintptr_t>(hTheme) >> 4) & 63];
    if (slot.theme == hTheme && slot.generation == generation && slot.cls)
        return *slot.cls;

    const std::wstring* cls = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_themeClassCacheMutex);
        auto it = g_themeClassCache.find(hTheme);
        if (it != g_themeClassCache.end()) {
            cls = it->second;
        } else {
            // Bulk-cleared on theme change and per handle in CloseThemeData;
            // the cap only guards against handles closed behind our back.
            constexpr size_t kThemeClassCacheMax = 256;
            if (g_themeClassCache.size() >= kThemeClassCacheMax)
                g_themeClassCache.clear();
            WCHAR buf[256] = {};
            if (SUCCEEDED(pGetThemeClass(hTheme, buf, 256))) {
                cls = InternThemeClassLocked(buf);
                if (!cls) {
                    std::wstring* scratch = ThreadThemeClassScratch();
                    if (!scratch)
                        return kNoClass;
                    *scratch = buf;
                    return *scratch;
                }
            } else {
                cls = &kNoClass;
            }
            g_themeClassCache[hTheme] = cls;
        }
    }
    slot = { hTheme, generation, cls };
    return *cls;
}

static bool ReadAccentPalette(BYTE* palette, DWORD paletteSize)
{
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Accent",
        0, KEY_READ, &hKey) == ERROR_SUCCESS)
    {
        DWORD size = paletteSize;
        bool ok = (RegQueryValueExW(hKey, L"AccentPalette", nullptr, nullptr,
                                    palette, &size) == ERROR_SUCCESS);
        RegCloseKey(hKey);
        return ok;
    }
    return false;
}

static std::mutex               g_accentPaletteMutex;
static std::atomic<bool>        g_accentPaletteDirty{ true };
static std::atomic<bool>        g_accentPaletteValid{ false };
static std::atomic<COLORREF>    g_accentPaletteColors[8] = {};

static void AccentPaletteRefresh()
{
    std::lock_guard<std::mutex> lk(g_accentPaletteMutex);
    if (!g_accentPaletteDirty.load(std::memory_order_relaxed)) return;
    BYTE palette[32] = {};
    bool valid = true;
    valid = ReadAccentPalette(palette, sizeof(palette));
    if (valid) {
        for (int i = 0; i < 8; i++) {
            g_accentPaletteColors[i].store(
                RGB(palette[i * 4], palette[i * 4 + 1], palette[i * 4 + 2]),
                std::memory_order_relaxed);
        }
    }
    g_accentPaletteValid.store(valid, std::memory_order_relaxed);
    g_accentPaletteDirty.store(false, std::memory_order_release);
}

static COLORREF GetAccentFromPalette(int offset)
{
    if (g_accentPaletteDirty.load(std::memory_order_acquire))
        AccentPaletteRefresh();
    if (g_accentPaletteValid.load(std::memory_order_acquire) &&
        offset >= 0 && offset < 32 && (offset & 3) == 0) {
        return g_accentPaletteColors[offset / 4].load(
            std::memory_order_relaxed);
    }
    DWORD color = 0; BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque)))
        return RGB((color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
    return GetSysColor(COLOR_HOTLIGHT);
}

static COLORREF GetAccentFillDefault(bool dark)
{
    return GetAccentFromPalette(dark ? 4 : 16);
}

namespace WinUI {
struct Color {
    COLORREF rgb;
    BYTE alpha;

    constexpr operator COLORREF() const noexcept { return rgb; }
};

#define WINUI_THEME_COLORS(X) \
    X(TextFillColorPrimary,                       RGB(0xFF, 0xFF, 0xFF), 0xFF,  RGB(0x00, 0x00, 0x00), 0xE4) \
    X(TextFillColorSecondary,                     RGB(0xFF, 0xFF, 0xFF), 0xC5,  RGB(0x00, 0x00, 0x00), 0x9E) \
    X(SubtleFillColorTransparent,                 RGB(0xFF, 0xFF, 0xFF), 0x00,  RGB(0xFF, 0xFF, 0xFF), 0x00) \
    X(SubtleFillColorSecondary,                   RGB(0xFF, 0xFF, 0xFF), 0x0F,  RGB(0x00, 0x00, 0x00), 0x09) \
    X(SubtleFillColorTertiary,                    RGB(0xFF, 0xFF, 0xFF), 0x0A,  RGB(0x00, 0x00, 0x00), 0x06) \
    X(ControlStrokeColorDefault,                  RGB(0xFF, 0xFF, 0xFF), 0x12,  RGB(0x00, 0x00, 0x00), 0x0F) \
    X(FocusStrokeColorOuter,                      RGB(0xFF, 0xFF, 0xFF), 0xFF,  RGB(0x00, 0x00, 0x00), 0xE4) \
    X(FocusStrokeColorInner,                      RGB(0x00, 0x00, 0x00), 0xB3,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(SolidBackgroundFillColorBase,               RGB(0x20, 0x20, 0x20), 0xFF,  RGB(0xF3, 0xF3, 0xF3), 0xFF) \
    X(CardBackgroundFillColorDefault,             RGB(0xFF, 0xFF, 0xFF), 0x0D,  RGB(0xFF, 0xFF, 0xFF), 0xB3) \
    X(CardStrokeColorDefault,                     RGB(0x00, 0x00, 0x00), 0x19,  RGB(0x00, 0x00, 0x00), 0x0F)

// A token carrying both theme variants: `WinUI::TextFillColorPrimary(dark)`.
struct ThemeColor {
    Color dark;
    Color light;

    constexpr const Color& operator()(bool isDark) const noexcept {
        return isDark ? dark : light;
    }
};

#define X(name, darkRgb, darkAlpha, lightRgb, lightAlpha) \
    inline constexpr ThemeColor name{{darkRgb, darkAlpha}, {lightRgb, lightAlpha}};
WINUI_THEME_COLORS(X)
#undef X

// A translucent token flattened over an opaque one, the way XAML composes
// it on a solid surface (per channel, rounded).
constexpr COLORREF FlattenOver(Color fg, COLORREF bg)
{
    const auto mix = [](int f, int b, int a) constexpr {
        return (f * a + b * (0xFF - a) + 0x7F) / 0xFF;
    };
    return RGB(mix(GetRValue(fg.rgb), GetRValue(bg), fg.alpha),
               mix(GetGValue(fg.rgb), GetGValue(bg), fg.alpha),
               mix(GetBValue(fg.rgb), GetBValue(bg), fg.alpha));
}

}  // namespace WinUI

static WinUI::Color NavigationItemFillColor(bool dark,
    COLORREF accent, bool selected, bool hot, bool pressed)
{
    WinUI::Color fill = WinUI::SubtleFillColorTransparent(dark);
    if (selected || hot || pressed) {
        const bool tertiary = selected ? (hot && !pressed) : pressed;
        fill = tertiary ? WinUI::SubtleFillColorTertiary(dark)
                        : WinUI::SubtleFillColorSecondary(dark);
    }
    fill.rgb = accent;
    return fill;
}

static bool IsClassName(HWND hwnd, LPCWSTR className);

static std::mutex g_staticBrushCacheMutex;
static std::unordered_map<COLORREF, HBRUSH> g_staticBrushCache;

static std::vector<HBRUSH> g_retiredStaticBrushes;

static HBRUSH GetCachedSolidBrush(COLORREF color)
{
    std::lock_guard<std::mutex> lk(g_staticBrushCacheMutex);
    auto it = g_staticBrushCache.find(color);
    if (it != g_staticBrushCache.end())
        return it->second;

    // Some callers pass sampled or app-provided colors, so the set is
    // effectively unbounded -- cap the real GDI brush count (two generations)
    // instead of growing towards the per-process GDI object quota.
    constexpr size_t kStaticBrushCacheMax = 64;
    if (g_staticBrushCache.size() >= kStaticBrushCacheMax) {
        for (HBRUSH retired : g_retiredStaticBrushes)
            DeleteObject(retired);
        g_retiredStaticBrushes.clear();
        for (auto& kv : g_staticBrushCache)
            if (kv.second)
                g_retiredStaticBrushes.push_back(kv.second);
        g_staticBrushCache.clear();
    }

    HBRUSH brush = CreateSolidBrush(color);
    if (brush)
        g_staticBrushCache.emplace(color, brush);
    return brush;
}

// At unload, once the hooks that paint with them are gone.
static void StaticBrushCacheClear()
{
    std::lock_guard<std::mutex> lk(g_staticBrushCacheMutex);
    for (HBRUSH retired : g_retiredStaticBrushes)
        DeleteObject(retired);
    g_retiredStaticBrushes.clear();
    for (auto& kv : g_staticBrushCache)
        if (kv.second)
            DeleteObject(kv.second);
    g_staticBrushCache.clear();
}

static std::atomic<bool> g_gdipUnloading{false};

struct RoundedHdcGdipRuntime {
    ULONG_PTR token = 0;
    bool startupAttempted = false;
    bool ready = false;
};
static RoundedHdcGdipRuntime g_roundedHdcGdip;

static std::shared_mutex g_roundedHdcGdipMutex;
static bool RoundedHdcEnsureGdipLocked();

class RoundedHdcGdipDrawLock {
public:
    RoundedHdcGdipDrawLock() : lock_(g_roundedHdcGdipMutex)
    {
        ready_ = g_roundedHdcGdip.ready;
        if (!ready_) {
            lock_.unlock();
            {
                std::unique_lock<std::shared_mutex> startup(g_roundedHdcGdipMutex);
                RoundedHdcEnsureGdipLocked();
            }
            lock_.lock();
            ready_ = g_roundedHdcGdip.ready;
        }
    }
    explicit operator bool() const { return ready_; }

private:
    std::shared_lock<std::shared_mutex> lock_;
    bool ready_ = false;
};
static bool RoundedHdcAddPath(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& bounds, float radius,
    bool roundTopLeft, bool roundTopRight,
    bool roundBottomRight, bool roundBottomLeft);

static Gdiplus::Color GdipColor(COLORREF c, BYTE alpha = 255)
{
    return Gdiplus::Color(alpha, GetRValue(c), GetGValue(c), GetBValue(c));
}

static bool FillRoundedRectGdip(HDC hdc, const Gdiplus::RectF& bounds,
    float radius, Gdiplus::Color color)
{
    if (!hdc || bounds.Width <= 0.f || bounds.Height <= 0.f)
        return false;
    RoundedHdcGdipDrawLock gdipLock;
    if (!gdipLock)
        return false;
    Gdiplus::Graphics graphics(hdc);
    if (graphics.GetLastStatus() != Gdiplus::Ok ||
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) != Gdiplus::Ok ||
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) != Gdiplus::Ok)
        return false;
    Gdiplus::GraphicsPath path;
    if (!RoundedHdcAddPath(path, bounds, radius, true, true, true, true))
        return false;
    Gdiplus::SolidBrush brush(color);
    return graphics.FillPath(&brush, &path) == Gdiplus::Ok;
}

template <typename Draw>
static bool PaintAlphaSceneGdip(HDC hdc, LPCRECT pRect, Draw&& draw)
{
    if (!hdc || !pRect)
        return false;
    const int w = pRect->right - pRect->left;
    const int h = pRect->bottom - pRect->top;
    if (w <= 0 || h <= 0)
        return false;
    RoundedHdcGdipDrawLock gdipLock;
    if (!gdipLock)
        return false;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP dib = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        return false;
    }
    bool drawn = false;
    {
        Gdiplus::Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        Gdiplus::Graphics graphics(&bitmap);
        if (bitmap.GetLastStatus() == Gdiplus::Ok &&
            graphics.GetLastStatus() == Gdiplus::Ok &&
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) == Gdiplus::Ok &&
            graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) == Gdiplus::Ok) {
            draw(graphics);
            graphics.Flush(Gdiplus::FlushIntentionSync);
            drawn = true;
        }
    }
    if (drawn) {
        if (HDC mem = CreateCompatibleDC(hdc)) {
            HGDIOBJ old = SelectObject(mem, dib);
            const BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
            drawn = AlphaBlend(hdc, pRect->left, pRect->top, w, h, mem, 0, 0, w, h, bf) != FALSE;
            SelectObject(mem, old);
            DeleteDC(mem);
        } else {
            drawn = false;
        }
    }
    DeleteObject(dib);
    return drawn;
}

static ID2D1Factory1* EnsureD2DFactory()
{
    // g_d2dFactory is normally already set by Wh_ModInit's eager, single-
    // threaded creation, so this fast path is the common case and needs no
    // lock. The lock only guards the fallback path for the (unexpected)
    // case where that eager creation failed -- without it, two threads
    // racing here for the first time could both call D2D1CreateFactory and
    // clobber each other's write to this raw pointer.
    if (g_d2dFactory) return g_d2dFactory;
    static std::mutex s_factoryMutex;
    std::lock_guard<std::mutex> lk(s_factoryMutex);
    if (!g_d2dFactory)
    {
        FPUGuard fpu; // D2D1CreateFactory may change FPU control word
        D2D1_FACTORY_OPTIONS options = {};
        // MULTI_THREADED required: pill animation thread uses D2D from background thread
        D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, options, &g_d2dFactory);
    }
    return g_d2dFactory;
}

static const CLSID kClsidWicImagingFactory = {
    0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
static const GUID kWicPixelFormat32bppPBGRA = {
    0x6fddc324, 0x4e03, 0x4bfe, {0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x10}};

struct ShellTextRaster {
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    BYTE* pixels = nullptr;
    UINT width = 0, height = 0;

    Microsoft::WRL::ComPtr<IWICImagingFactory> wic;
    Microsoft::WRL::ComPtr<IWICBitmap> wicBitmap;
    Microsoft::WRL::ComPtr<ID2D1RenderTarget> target;
    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    Microsoft::WRL::ComPtr<IDWriteGdiInterop> editInterop;
    std::vector<float> editAdvances;
    std::vector<DWRITE_GLYPH_OFFSET> editOffsets;
    UINT targetWidth = 0, targetHeight = 0;
    // A thread without COM can't create the WIC factory; it isn't retried.
    HRESULT wicError = S_OK;

    void Reset()
    {
        ResetTarget();
        wic.Reset();
        editInterop.Reset();
        editAdvances.clear();
        editOffsets.clear();
        wicError = S_OK;
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        dc = nullptr;
        bitmap = nullptr;
        pixels = nullptr;
        width = height = 0;
    }
    void ResetTarget()
    {
        brush.Reset();
        target.Reset();
        wicBitmap.Reset();
        targetWidth = targetHeight = 0;
    }
    // Grows both sides to the largest label seen, so one thread alternating
    // between wide and tall labels doesn't recreate its surfaces on every
    // draw. Beyond 1 MB it keeps just the requested size.
    static void GrowSize(UINT currentWidth, UINT currentHeight,
        UINT requestedWidth, UINT requestedHeight, UINT* nextWidth,
        UINT* nextHeight)
    {
        UINT grownWidth = std::max(currentWidth, requestedWidth);
        UINT grownHeight = std::max(currentHeight, requestedHeight);
        if (static_cast<size_t>(grownWidth) * grownHeight * 4 > 1024 * 1024) {
            grownWidth = requestedWidth;
            grownHeight = requestedHeight;
        }
        *nextWidth = grownWidth;
        *nextHeight = grownHeight;
    }
    HRESULT EnsureTarget(ID2D1Factory1* factory, UINT requestedWidth,
        UINT requestedHeight)
    {
        if (target && targetWidth >= requestedWidth &&
            targetHeight >= requestedHeight)
            return S_OK;
        if (!factory) return E_POINTER;
        HRESULT hr = S_OK;
        if (!wic) {
            if (FAILED(wicError)) return wicError;
            hr = CoCreateInstance(kClsidWicImagingFactory, nullptr,
                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic));
            if (FAILED(hr)) {
                wicError = hr;
                return hr;
            }
        }
        UINT nextWidth = 0, nextHeight = 0;
        GrowSize(std::max(targetWidth, 64u), std::max(targetHeight, 32u),
            requestedWidth, requestedHeight, &nextWidth, &nextHeight);
        ResetTarget();
        hr = wic->CreateBitmap(nextWidth, nextHeight, kWicPixelFormat32bppPBGRA,
            WICBitmapCacheOnDemand, &wicBitmap);
        const auto properties = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
        if (SUCCEEDED(hr))
            hr = factory->CreateWicBitmapRenderTarget(wicBitmap.Get(),
                &properties, &target);
        if (SUCCEEDED(hr))
            hr = target->CreateSolidColorBrush(
                D2D1::ColorF(D2D1::ColorF::Black), &brush);
        if (FAILED(hr)) {
            ResetTarget();
            return hr;
        }
        target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        targetWidth = nextWidth;
        targetHeight = nextHeight;
        return S_OK;
    }
    HRESULT EnsureDib(UINT requestedWidth, UINT requestedHeight)
    {
        if (dc && width >= requestedWidth && height >= requestedHeight)
            return S_OK;
        UINT nextWidth = 0, nextHeight = 0;
        GrowSize(width, height, requestedWidth, requestedHeight,
            &nextWidth, &nextHeight);
        HDC nextDc = CreateCompatibleDC(nullptr);
        if (!nextDc) return E_OUTOFMEMORY;
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = nextWidth;
        info.bmiHeader.biHeight = -static_cast<LONG>(nextHeight);
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* nextPixels = nullptr;
        HBITMAP nextBitmap = CreateDIBSection(nextDc, &info, DIB_RGB_COLORS,
            &nextPixels, nullptr, 0);
        HGDIOBJ old = nextBitmap ? SelectObject(nextDc, nextBitmap) : nullptr;
        if (!nextBitmap || !nextPixels || !old || old == HGDI_ERROR) {
            DeleteDC(nextDc);
            if (nextBitmap) DeleteObject(nextBitmap);
            return E_OUTOFMEMORY;
        }
        SetLayout(nextDc, LAYOUT_BITMAPORIENTATIONPRESERVED);
        if (dc) DeleteDC(dc);
        if (bitmap) DeleteObject(bitmap);
        dc = nextDc;
        bitmap = nextBitmap;
        pixels = static_cast<BYTE*>(nextPixels);
        width = nextWidth;
        height = nextHeight;
        return S_OK;
    }
    ~ShellTextRaster() { Reset(); }
};


struct D2DThreadCache
{
    ID2D1DCRenderTarget* renderTarget = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    ID2D1RenderTarget* brushTarget = nullptr;
    // Thread-affine raster target and DIB; no HWND or paint coordinates.
    ShellTextRaster shellTextRaster;

    // Heap state that would otherwise sit in a thread_local past unload.
    // Not part of Reset(): unrelated to the render target.
    std::wstring themeClassScratch;              // GetCachedThemeClass

    // The chevron glyph's render target. Per thread, since a DC render
    // target can't be bound by one thread while another draws through it.
    // Not part of Reset(): a paint that holds it may reach
    // CreateBoundD2DRenderTarget midway.
    ID2D1DCRenderTarget* glyphRT = nullptr;

    void Reset()
    {
        if (brush) { brush->Release(); brush = nullptr; }
        brushTarget = nullptr;
        if (renderTarget) { renderTarget->Release(); renderTarget = nullptr; }
    }

    ~D2DThreadCache()
    {
        Reset();
        if (glyphRT) { glyphRT->Release(); glyphRT = nullptr; }
    }
};

static std::atomic<DWORD> g_d2dThreadCacheFls{FLS_OUT_OF_INDEXES};
static std::atomic<bool> g_d2dThreadCacheDisabled{false};
static INIT_ONCE g_d2dThreadCacheInitOnce = INIT_ONCE_STATIC_INIT;

// True while the process is exiting (LdrShutdownProcess), when FLS callbacks
// run after the thread pool is gone.
static bool ProcessShutdownInProgress()
{
    using RtlDllShutdownInProgress_t = BOOLEAN(NTAPI*)();
    static const auto shutdownInProgress = reinterpret_cast<RtlDllShutdownInProgress_t>(
        GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlDllShutdownInProgress"));
    return shutdownInProgress && shutdownInProgress();
}

static void CALLBACK D2DThreadCacheCleanup(void* value)
{
    // At process exit the cache is left to the system: releasing the WIC
    // bitmap target makes WARP flush through the thread pool, which fails
    // fast once the pool is torn down. FlsFree on mod unload still releases
    // everything here.
    if (ProcessShutdownInProgress())
        return;
    delete static_cast<D2DThreadCache*>(value);
}

static BOOL CALLBACK D2DThreadCachesInitOnce(PINIT_ONCE, PVOID, PVOID*)
{
    DWORD index = FlsAlloc(D2DThreadCacheCleanup);
    if (index != FLS_OUT_OF_INDEXES)
        g_d2dThreadCacheFls.store(index, std::memory_order_release);
    return TRUE;
}

static bool D2DThreadCachesInit()
{
    if (g_d2dThreadCacheDisabled.load(std::memory_order_acquire))
        return false;
    InitOnceExecuteOnce(&g_d2dThreadCacheInitOnce,
        D2DThreadCachesInitOnce, nullptr, nullptr);
    return g_d2dThreadCacheFls.load(std::memory_order_acquire) !=
        FLS_OUT_OF_INDEXES;
}

static D2DThreadCache* D2DGetThreadCache(bool create = true)
{
    if (g_d2dThreadCacheDisabled.load(std::memory_order_acquire))
        return nullptr;
    if (!D2DThreadCachesInit())
        return nullptr;
    DWORD index = g_d2dThreadCacheFls.load(std::memory_order_acquire);
    if (index == FLS_OUT_OF_INDEXES)
        return nullptr;
    auto* cache = static_cast<D2DThreadCache*>(FlsGetValue(index));
    if (!cache && create) {
        cache = new (std::nothrow) D2DThreadCache{};
        if (!cache || !FlsSetValue(index, cache)) {
            delete cache;
            return nullptr;
        }
    }
    return cache;
}

static std::wstring* ThreadThemeClassScratch()
{
    D2DThreadCache* cache = D2DGetThreadCache();
    return cache ? &cache->themeClassScratch : nullptr;
}

static bool D2DThreadCachesClear()
{
    g_d2dThreadCacheDisabled.store(true, std::memory_order_release);
    const DWORD index = g_d2dThreadCacheFls.load(std::memory_order_acquire);
    if (index == FLS_OUT_OF_INDEXES)
        return true;

    // FlsFree only documents failure for an invalid index -- ours is a
    // private static written once by a successful FlsAlloc and never touched
    // elsewhere, so a failure here means real process-state corruption, not a
    // transient condition a retry (bounded or not) would clear. Deliberately
    // does not hold a module reference or pin the module on failure either:
    // Windhawk expects the module to actually unload once Wh_ModUninit
    // returns, and both a leaked LoadLibrary/
    // GetModuleHandleEx reference and an explicit pin equally violate that --
    // the module never truly unloading is the same problem either way, just
    // via a "supported" mechanism instead of an unsupported one. If this ever
    // fires, the log below is the honest signal: something is already wrong
    // with the process, and artificially keeping this DLL resident doesn't
    // fix that.
    DWORD error = ERROR_SUCCESS;
    for (int attempt = 0; attempt < 3; ++attempt) {
        if (FlsFree(index)) {
            g_d2dThreadCacheFls.store(
                FLS_OUT_OF_INDEXES, std::memory_order_release);
            return true;
        }
        error = GetLastError();
        SwitchToThread();
    }

    Wh_Log(L"D2D FLS cleanup failed error=%lu", error);
    return false;
}

static void CachedRTRecreate(ID2D1DCRenderTarget*& rt)
{
    if (rt) { rt->Release(); rt = nullptr; }
}

static void CachedTlsRTRecreate()
{
    if (D2DThreadCache* cache = D2DGetThreadCache(false))
        cache->Reset();
}

static HRESULT CreateBoundD2DRenderTarget(HDC hdc, LPCRECT pRect,
    ID2D1Factory1* pFactory, ID2D1DCRenderTarget** ppRT)
{
    if (!pFactory || !ppRT) return E_INVALIDARG;

    D2DThreadCache* cache = D2DGetThreadCache();

    // Try to reuse cached RT
    if (cache && cache->renderTarget) {
        RECT rc = *pRect;
        HRESULT hr = cache->renderTarget->BindDC(hdc, &rc);
        if (SUCCEEDED(hr)) {
            cache->renderTarget->AddRef(); // caller's ComPtr will Release
            *ppRT = cache->renderTarget;
            return S_OK;
        }
        // BindDC failed (stale RT) — recreate
        cache->Reset();
    }

    // Create new RT
    FPUGuard fpu;
    D2D1_RENDER_TARGET_PROPERTIES rtP = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_SOFTWARE,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.f, 96.f,
        D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE, D2D1_FEATURE_LEVEL_DEFAULT);
    ID2D1DCRenderTarget* pRT = nullptr;
    HRESULT hr = pFactory->CreateDCRenderTarget(&rtP, &pRT);
    if (FAILED(hr)) return hr;
    RECT rc = *pRect;
    hr = pRT->BindDC(hdc, &rc);
    if (FAILED(hr)) { pRT->Release(); return hr; }

    // Cache for future calls (AddRef for cache). If the per-thread allocation
    // failed, the caller still owns and can use this one-shot render target.
    if (cache) {
        cache->renderTarget = pRT;
        cache->renderTarget->AddRef();
    }
    // Caller gets ownership of one ref
    *ppRT = pRT;
    return S_OK;
}

static ID2D1SolidColorBrush* GetCachedSolidBrush(ID2D1RenderTarget* rt, const D2D1_COLOR_F& clr)
{
    D2DThreadCache* cache = D2DGetThreadCache();
    if (!cache)
        return nullptr;
    if (cache->brush && cache->brushTarget == rt) {
        cache->brush->SetColor(clr);
        return cache->brush;
    }
    if (cache->brush) {
        cache->brush->Release();
        cache->brush = nullptr;
        cache->brushTarget = nullptr;
    }
    ID2D1SolidColorBrush* raw = nullptr;
    if (FAILED(rt->CreateSolidColorBrush(clr, &raw)) || !raw) return nullptr;
    cache->brush = raw;
    cache->brushTarget = rt;
    return raw;
}

static const FLOAT  NAV_PILL_WIDTH_DIP  = 3.0f;
static const FLOAT  NAV_PILL_HEIGHT_DIP = 16.0f;

static const DOUBLE PILL_LISTVIEW_SCALE_DUR   = 0.167;
static const DOUBLE PILL_LISTVIEW_OPACITY_DUR = 0.083;

static float NavPillWidth(float scale)
{
    return NAV_PILL_WIDTH_DIP * scale;
}

// The start of a list pill transition (PillSampleListViewIndicator).
struct PillTransitionSnapshot {
    DOUBLE holdDuration = 0.0;
    float outgoingScale = 1.0f;
    float outgoingStartOpacity = 1.0f;
    float incomingStartScale = 0.0f;
    float incomingStartOpacity = 0.0f;
};

static FLOAT EaseOutCubic(DOUBLE t)
{
    if (t <= 0.0) return 0.0f;
    if (t >= 1.0) return 1.0f;
    DOUBLE inv = 1.0 - t;
    return (FLOAT)(1.0 - inv * inv * inv);
}

static FLOAT PillCubicBezierEase(
    DOUBLE t, FLOAT x1, FLOAT y1, FLOAT x2, FLOAT y2)
{
    t = std::clamp(t, 0.0, 1.0);
    auto sample = [](DOUBLE u, DOUBLE p1, DOUBLE p2) {
        DOUBLE inv = 1.0 - u;
        return 3.0 * inv * inv * u * p1 +
               3.0 * inv * u * u * p2 + u * u * u;
    };

    DOUBLE lo = 0.0;
    DOUBLE hi = 1.0;
    for (int i = 0; i < 14; ++i) {
        DOUBLE u = (lo + hi) * 0.5;
        if (sample(u, x1, x2) < t)
            lo = u;
        else
            hi = u;
    }
    return (FLOAT)sample((lo + hi) * 0.5, y1, y2);
}

struct PillListViewIndicatorState {
    float outgoingScale = 1.0f;
    float outgoingOpacity = 1.0f;
    float incomingScale = 0.0f;
    float incomingOpacity = 0.0f;
};

static PillListViewIndicatorState PillSampleListViewIndicator(
    const PillTransitionSnapshot& snap, DOUBLE motionElapsed)
{
    const DOUBLE opacityDuration = (std::max)(
        0.001, PILL_LISTVIEW_OPACITY_DUR - snap.holdDuration);
    const DOUBLE scaleDuration = (std::max)(
        0.001, PILL_LISTVIEW_SCALE_DUR - snap.holdDuration);
    const DOUBLE opacityT = std::clamp(
        motionElapsed / opacityDuration, 0.0, 1.0);
    const DOUBLE scaleT = std::clamp(
        motionElapsed / scaleDuration, 0.0, 1.0);
    const float scaleEase = snap.incomingStartScale > 0.001f
        ? PillCubicBezierEase(scaleT, 0.0f, 0.0f, 0.0f, 1.0f)
        : PillCubicBezierEase(scaleT, 0.167f, 0.167f, 0.0f, 1.0f);

    PillListViewIndicatorState state;
    state.outgoingScale = snap.outgoingScale;
    state.outgoingOpacity = snap.outgoingStartOpacity *
        (1.0f - (float)opacityT);
    state.incomingScale = snap.incomingStartScale +
        (1.0f - snap.incomingStartScale) * scaleEase;
    state.incomingOpacity = snap.incomingStartOpacity +
        (1.0f - snap.incomingStartOpacity) * (float)opacityT;
    return state;
}

static constexpr float kCheckAnimDuration = 19.f * 1000.f / 60.f; // ms

static constexpr DWORD kGlyphAnimDurationMs = 160;

static float GlyphChevronAngleAt(
    float startAngle, float targetAngle, DWORD startTick, DWORD now)
{
    if (!startTick || startAngle == targetAngle)
        return targetAngle;

    DOUBLE t = (DOUBLE)(now - startTick) / (DOUBLE)kGlyphAnimDurationMs;
    if (t >= 1.0)
        return targetAngle;
    return startAngle + (targetAngle - startAngle) * EaseOutCubic(t);
}

struct GlyphAnim {
    float current   = 0.f;  // current rotation angle (0=right/closed, 90=down/open)
    float startAngle = 0.f;
    float target    = 0.f;
    DWORD startTick = 0;
    int   lastState = -1;
    RECT  rect      = {};   // last known pRect for precise invalidation
};

static const wchar_t* g_glyphFontName = L"Segoe Fluent Icons";

static int CALLBACK FontFamilyExistsEnumProc(const LOGFONTW*, const TEXTMETRICW*,
    DWORD, LPARAM lp) { *(bool*)lp = true; return 0; }

static bool FontFamilyExists(LPCWSTR faceName)
{
    if (!faceName || !*faceName)
        return false;

    HDC hdc = GetDC(nullptr);
    if (!hdc)
        return false;

    LOGFONTW lf = {};
    lf.lfCharSet = DEFAULT_CHARSET;
    wcsncpy_s(lf.lfFaceName, faceName, _TRUNCATE);
    bool found = false;
    EnumFontFamiliesExW(hdc, &lf, FontFamilyExistsEnumProc, (LPARAM)&found, 0);
    ReleaseDC(nullptr, hdc);
    return found;
}

static LPCWSTR GetIconFontFaceWithFallback()
{
    if (FontFamilyExists(L"Segoe Fluent Icons"))
        return L"Segoe Fluent Icons";
    if (FontFamilyExists(L"Segoe MDL2 Assets"))
        return L"Segoe MDL2 Assets";
    if (FontFamilyExists(L"Segoe UI Symbol"))
        return L"Segoe UI Symbol";
    return nullptr;
}

static bool DrawGlyphDW(HDC hdc, const RECT& rc, COLORREF cr, const wchar_t* glyph, int size, float extraScale = 1.0f, float rotationDegrees = 0.0f);


static bool IsClassName(HWND hwnd, LPCWSTR className)
{
    if (!hwnd || !className)
        return false;

    wchar_t cls[64] = {};
    return GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) &&
           _wcsicmp(cls, className) == 0;
}

static bool DrawChevronGlyphOnRT(ID2D1RenderTarget* pRT, const wchar_t* glyph,
    float fw, float fh, float cx, float cy, float angleDeg,
    ID2D1SolidColorBrush* brush, int fontSizePx);

static thread_local HWND t_taskManagerChartPaint = nullptr;


static BOOL DrawModernFocusRect(HDC hdc, const RECT* rect); // defined later in the file

static ID2D1DCRenderTarget* GlyphGetCachedRT(HDC hdc, LPCRECT pRect)
{
    D2DThreadCache* cache = D2DGetThreadCache();
    if (!cache)
        return nullptr;
    if (!cache->glyphRT && g_d2dFactory)
    {
        FPUGuard fpu;
        D2D1_RENDER_TARGET_PROPERTIES rtP = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_SOFTWARE,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
            0, 0, D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE, D2D1_FEATURE_LEVEL_DEFAULT);
        if (FAILED(g_d2dFactory->CreateDCRenderTarget(&rtP, &cache->glyphRT)))
            cache->glyphRT = nullptr;
        // Icon-font glyphs render grayscale, as in WinUI; on this
        // premultiplied target that is also what the default resolves to.
        else
            cache->glyphRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    }
    if (cache->glyphRT && FAILED(cache->glyphRT->BindDC(hdc, pRect))) return nullptr;
    return cache->glyphRT;
}

static Microsoft::WRL::ComPtr<IDWriteTextFormat> GlyphDWFormatEnsure(int size);

static constexpr const wchar_t* kChevronGlyphRight      = L"";
static constexpr const wchar_t* kChevronGlyphDown       = L"";

static constexpr int kTreeViewChevronGlyphDip = 9;

static bool DrawChevronGlyphOnRT(ID2D1RenderTarget* pRT, const wchar_t* glyph,
    float fw, float fh, float cx, float cy, float angleDeg,
    ID2D1SolidColorBrush* brush, int fontSizePx)
{
    auto fmt = GlyphDWFormatEnsure(fontSizePx);
    if (!fmt)
        return false;
    if (angleDeg != 0.f)
        pRT->SetTransform(D2D1::Matrix3x2F::Rotation(angleDeg, D2D1::Point2F(cx, cy)));
    // Centered on (cx,cy) rather than the fixed [0,0,fw,fh]: with cx==fw/2
    // and cy==fh/2 this is identical to centering on the cell, but it also
    // lets a caller-supplied cy offset actually move the glyph, instead of
    // (cx,cy) only ever acting as a rotation pivot at rest.
    const float halfW = fw * 0.5f, halfH = fh * 0.5f;
    pRT->DrawTextW(glyph, (UINT32)wcslen(glyph), fmt.Get(),
        D2D1::RectF(cx - halfW, cy - halfH, cx + halfW, cy + halfH), brush);
    if (angleDeg != 0.f)
        pRT->SetTransform(D2D1::Matrix3x2F::Identity());
    return true;
}

static void DrawChevronGlyph(ID2D1RenderTarget* pRT, FLOAT w, FLOAT h,
                              INT iPartId, INT iStateId, FLOAT scale, bool dark,
                              bool pressed = false)
{
    const WinUI::Color fg = pressed ? WinUI::TextFillColorSecondary(dark)
                                   : WinUI::TextFillColorPrimary(dark);
    D2D1_COLOR_F arrowColor = D2D1::ColorF(GetRValue(fg.rgb) / 255.f,
        GetGValue(fg.rgb) / 255.f, GetBValue(fg.rgb) / 255.f, fg.alpha / 255.f);

    Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> brush;
    pRT->CreateSolidColorBrush(arrowColor, &brush);

    const bool opened = (iStateId == GLPS_OPENED || iStateId == HGLPS_OPENED);

    // WinUI TreeViewItem glyphs. Callers driving the open/close animation
    // always pass the "closed" state here and rotate the render target
    // externally (see PaintTreeViewGlyph), so the fixed ChevronRight glyph
    // carried by that outer rotation reaches the interpolated angle.
    // Hand-drawn lines only if no icon font is installed at all.
    const int fontSizePx = std::max(1, (int)std::lround(kTreeViewChevronGlyphDip * scale));
    if (DrawChevronGlyphOnRT(pRT, opened ? kChevronGlyphDown : kChevronGlyphRight,
            w, h, w * 0.5f, h * 0.5f, 0.f, brush.Get(), fontSizePx))
        return;

    FLOAT cx = w / 2.f, cy = h / 2.f;
    FLOAT arrowLength = fminf(w, h) * 0.25f;
    FLOAT dx = arrowLength * 0.866f, dy = arrowLength * 0.5f;
    FLOAT strokeW = 1.6f * scale;

    D2D1_POINT_2F ptTip, ptLeft, ptRight;
    if (opened)
    {
        ptTip   = {cx, cy + dy};
        ptLeft  = {cx - dx, cy - dy};
        ptRight = {cx + dx, cy - dy};
    }
    else // closed: pointing right
    {
        ptTip   = {cx + dy, cy};
        ptLeft  = {cx - dy, cy - dx};
        ptRight = {cx - dy, cy + dx};
    }
    pRT->DrawLine(ptLeft,  ptTip, brush.Get(), strokeW);
    pRT->DrawLine(ptRight, ptTip, brush.Get(), strokeW);
}

static bool PaintTreeViewGlyphCached(HDC hdc, const RECT& rc, const wchar_t* glyph,
    float angle, float scale, bool dark, bool pressed);

static Microsoft::WRL::ComPtr<IDWriteTextFormat> CreateSegoeVariableAwareTextFormat(
    IDWriteFactory* factory, const wchar_t* const* names, size_t nameCount,
    DWRITE_FONT_WEIGHT weight, float size, UINT dpi, bool italic = false)
{
    if (!factory || !names || nameCount == 0) return {};

    // Segoe UI Variable has no italic axis -- the axis path below only
    // applies to upright text; italic falls through to the legacy loop.
    if (!italic && names[0] && wcsstr(names[0], L"Segoe UI Variable") == names[0]) {
        Microsoft::WRL::ComPtr<IDWriteFactory6> factory6;
        if (SUCCEEDED(factory->QueryInterface(IID_PPV_ARGS(&factory6)))) {
            // opsz is in points, a DPI-independent unit -- `size` is a
            // device-pixel value at the CURRENT monitor DPI (this file's
            // render targets are declared at a fixed 96 DPI, so DIP==pixel
            // for them, but that's a render-target convention, not a claim
            // that `size` itself is DPI-independent). Converting with a
            // hardcoded /96 only produces the true nominal point size at
            // exactly 100% DPI; at any other DPI it scales `size` by the
            // DPI factor first, so the conversion needs to divide that back
            // out again with the real, current `dpi` -- otherwise opsz comes
            // out inflated at higher DPIs (selecting a more compact optical
            // style than the nominal size actually calls for) and the same
            // font ends up a different width per character at different
            // DPIs for the same nominal size. Clamped to Segoe UI Variable's
            // own documented optical-size range (8-36pt).
            const float opsz = std::clamp(size * 72.0f / (float)(dpi ? dpi : 96), 8.0f, 36.0f);
            DWRITE_FONT_AXIS_VALUE axisValues[] = {
                { DWRITE_FONT_AXIS_TAG_WEIGHT, (float)weight },
                { DWRITE_FONT_AXIS_TAG_OPTICAL_SIZE, opsz },
            };
            Microsoft::WRL::ComPtr<IDWriteTextFormat3> fmt3;
            if (SUCCEEDED(factory6->CreateTextFormat(L"Segoe UI Variable", nullptr,
                    axisValues, ARRAYSIZE(axisValues), size, L"", &fmt3)) && fmt3)
                return fmt3;
        }
    }

    const DWRITE_FONT_STYLE style = italic ? DWRITE_FONT_STYLE_ITALIC : DWRITE_FONT_STYLE_NORMAL;
    Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    for (size_t i = 0; i < nameCount; ++i) {
        if (names[i] && SUCCEEDED(factory->CreateTextFormat(names[i], nullptr, weight,
                style, DWRITE_FONT_STRETCH_NORMAL, size, L"", &fmt)) && fmt)
            break;
    }
    return fmt;
}

class DWriteTextFormatCache {
public:
    // dpi is the actual current monitor DPI for whatever hdc this format
    // will be drawn on -- needed by CreateSegoeVariableAwareTextFormat's
    // optical-size axis calculation (see its own comment), and part of the
    // cache key since the same lf/dtFlags at a different DPI now resolves to
    // a genuinely different format (different opsz for the same nominal size).
    Microsoft::WRL::ComPtr<IDWriteTextFormat> Ensure(IDWriteFactory* factory,
        const LOGFONTW& lf, UINT dtFlags, UINT dpi, float sizeOverride = 0.0f)
    {
        if (!factory) return {};
        const float size = sizeOverride > 0.0f
            ? sizeOverride : static_cast<float>(std::abs(lf.lfHeight));
        if (size <= 0.f) return {};

        std::lock_guard<std::mutex> lock(mutex_);
        for (const auto& e : entries_) {
            if (e.size == size && e.weight == lf.lfWeight &&
                e.italic == (lf.lfItalic != 0) && e.flags == dtFlags &&
                e.dpi == dpi && wcscmp(e.face, lf.lfFaceName) == 0)
                return e.fmt;
        }

        const wchar_t* names[] = { lf.lfFaceName };
        Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt = CreateSegoeVariableAwareTextFormat(
            factory, names, 1, (DWRITE_FONT_WEIGHT)lf.lfWeight, size, dpi, lf.lfItalic != 0);
        if (!fmt)
            return {};
        fmt->SetTextAlignment((dtFlags & DT_CENTER) ? DWRITE_TEXT_ALIGNMENT_CENTER :
            (dtFlags & DT_RIGHT) ? DWRITE_TEXT_ALIGNMENT_TRAILING : DWRITE_TEXT_ALIGNMENT_LEADING);
        fmt->SetParagraphAlignment((dtFlags & DT_VCENTER) ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER :
            (dtFlags & DT_BOTTOM) ? DWRITE_PARAGRAPH_ALIGNMENT_FAR : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        // GDI's DrawText wraps by default and only goes single-line when the
        // caller explicitly asks for it (DT_SINGLELINE) -- a hardcoded
        // NO_WRAP here forced multi-line captions (e.g. a checkbox label
        // that legitimately wraps in native GDI) onto one line instead,
        // overflowing/clipping at the right edge no matter how wide the
        // rect was grown, since the real fix is height (more lines), not
        // width.
        fmt->SetWordWrapping((dtFlags & DT_SINGLELINE)
            ? DWRITE_WORD_WRAPPING_NO_WRAP : DWRITE_WORD_WRAPPING_WRAP);
        if (dtFlags & DT_END_ELLIPSIS) {
            Microsoft::WRL::ComPtr<IDWriteInlineObject> ellipsis;
            if (SUCCEEDED(factory->CreateEllipsisTrimmingSign(fmt.Get(), &ellipsis))) {
                DWRITE_TRIMMING trimming = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                fmt->SetTrimming(&trimming, ellipsis.Get());
            }
        }

        if (entries_.size() >= kMaxEntries)
            entries_.erase(entries_.begin());
        Entry e;
        wcsncpy_s(e.face, lf.lfFaceName, _TRUNCATE);
        e.size = size;
        e.weight = lf.lfWeight;
        e.italic = (lf.lfItalic != 0);
        e.flags = dtFlags;
        e.dpi = dpi;
        e.fmt = fmt;
        entries_.push_back(std::move(e));
        return fmt;
    }

    void Clear()
    {
        std::lock_guard<std::mutex> lock(mutex_);
        entries_.clear();
    }

private:
    struct Entry {
        wchar_t face[LF_FACESIZE] = {};
        float size = 0;
        LONG weight = 0;
        bool italic = false;
        UINT flags = 0;
        UINT dpi = 0;
        Microsoft::WRL::ComPtr<IDWriteTextFormat> fmt;
    };
    static constexpr size_t kMaxEntries = 8;
    std::mutex mutex_;
    std::vector<Entry> entries_;
};

static std::mutex g_winUiTextDwMutex;
static Microsoft::WRL::ComPtr<IDWriteFactory> g_winUiTextDwFactory;
static Microsoft::WRL::ComPtr<IDWriteTypography> g_taskManagerTabularTypography;
static DWriteTextFormatCache g_winUiTextDwFormatCache;

struct DesktopTextFontMetrics {
    wchar_t family[LF_FACESIZE] = {};
    UINT16 unitsPerEm = 0;
    INT16 averageWidth = 0;
    bool attempted = false;
};

static DesktopTextFontMetrics g_desktopTextFontMetrics;

static IDWriteFactory* WinUiTextEnsureDWriteFactoryLocked()
{
    if (g_winUiTextDwFactory)
        return g_winUiTextDwFactory.Get();
    IDWriteFactory* raw = nullptr;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
            __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&raw))) || !raw)
        return nullptr;
    g_winUiTextDwFactory.Attach(raw);
    return g_winUiTextDwFactory.Get();
}

static Microsoft::WRL::ComPtr<IDWriteTypography> TaskManagerTabularTypographyLocked(
    IDWriteFactory* factory)
{
    if (!g_taskManagerTabularTypography && factory) {
        Microsoft::WRL::ComPtr<IDWriteTypography> typography;
        if (FAILED(factory->CreateTypography(&typography)) || !typography ||
            FAILED(typography->AddFontFeature({DWRITE_FONT_FEATURE_TAG_TABULAR_FIGURES, 1})))
            return {};
        g_taskManagerTabularTypography = typography;
    }
    return g_taskManagerTabularTypography;
}

static std::wstring StripMnemonicPrefix(LPCWSTR text, int cch, UINT dtFlags, size_t* outAccelPos)
{
    *outAccelPos = SIZE_MAX;
    std::wstring out;
    if (!text || cch <= 0)
        return out;
    if (dtFlags & DT_NOPREFIX) {
        out.assign(text, (size_t)cch);
        return out;
    }
    out.reserve((size_t)cch);
    bool foundAccel = false;
    for (int i = 0; i < cch; ++i) {
        if (text[i] == L'&' && i + 1 < cch) {
            if (text[i + 1] == L'&') {
                out.push_back(L'&');
                ++i;
                continue;
            }
            if (!foundAccel) {
                *outAccelPos = out.size();
                foundAccel = true;
            }
            continue;
        }
        out.push_back(text[i]);
    }
    return out;
}

static bool ResolveDesktopTextFontMetricsLocked(IDWriteFactory* factory)
{
    if (g_desktopTextFontMetrics.attempted)
        return g_desktopTextFontMetrics.unitsPerEm != 0;
    g_desktopTextFontMetrics.attempted = true;
    if (!factory)
        return false;

    Microsoft::WRL::ComPtr<IDWriteFontCollection> collection;
    if (FAILED(factory->GetSystemFontCollection(&collection)) || !collection)
        return false;

    constexpr LPCWSTR families[] = {L"Segoe UI Variable Text", L"Segoe UI"};
    for (LPCWSTR familyName : families) {
        UINT32 familyIndex = 0;
        BOOL familyExists = FALSE;
        if (FAILED(collection->FindFamilyName(
                familyName, &familyIndex, &familyExists)) || !familyExists)
            continue;

        Microsoft::WRL::ComPtr<IDWriteFontFamily> family;
        Microsoft::WRL::ComPtr<IDWriteFont> font;
        Microsoft::WRL::ComPtr<IDWriteFontFace> face;
        if (FAILED(collection->GetFontFamily(familyIndex, &family)) || !family ||
            FAILED(family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL, DWRITE_FONT_STYLE_NORMAL, &font)) || !font ||
            FAILED(font->CreateFontFace(&face)) || !face)
            continue;

        const void* tableData = nullptr;
        UINT32 tableSize = 0;
        void* tableContext = nullptr;
        BOOL tableExists = FALSE;
        HRESULT hr = face->TryGetFontTable(
            DWRITE_MAKE_OPENTYPE_TAG('O', 'S', '/', '2'), &tableData,
            &tableSize, &tableContext, &tableExists);
        if (FAILED(hr) || !tableExists || !tableData)
            continue;

        DWRITE_FONT_METRICS metrics = {};
        face->GetMetrics(&metrics);
        INT16 averageWidth = 0;
        if (tableSize >= 4) {
            const auto* bytes = static_cast<const BYTE*>(tableData);
            averageWidth = static_cast<INT16>(
                (static_cast<UINT16>(bytes[2]) << 8) | bytes[3]);
        }
        face->ReleaseFontTable(tableContext);
        if (!metrics.designUnitsPerEm || averageWidth <= 0)
            continue;

        wcscpy_s(g_desktopTextFontMetrics.family, familyName);
        g_desktopTextFontMetrics.unitsPerEm = metrics.designUnitsPerEm;
        g_desktopTextFontMetrics.averageWidth = averageWidth;
        return true;
    }

    return false;
}

enum class LegacyRebarTextKind : unsigned {
    None, TaskManagerDirectUi, TaskManagerList, TaskManagerHeader
};
struct LegacyRebarTextPaint {
    HWND hwnd = nullptr;
    LegacyRebarTextKind kind = LegacyRebarTextKind::None;
};

static thread_local LegacyRebarTextPaint g_legacyRebarTextPaints[8];
static thread_local unsigned g_legacyRebarTextPaintDepth = 0;
static bool TaskManagerWin32TextKind(LegacyRebarTextKind kind)
{
    return kind == LegacyRebarTextKind::TaskManagerList ||
        kind == LegacyRebarTextKind::TaskManagerHeader;
}
static bool TaskManagerWin32TextPaint()
{
    return g_legacyRebarTextPaintDepth &&
        g_legacyRebarTextPaintDepth <= ARRAYSIZE(g_legacyRebarTextPaints) &&
        TaskManagerWin32TextKind(g_legacyRebarTextPaints[g_legacyRebarTextPaintDepth - 1].kind);
}
static thread_local bool g_legacyRebarTextNative = false;

static thread_local HDC g_taskManagerDuiTextDC = nullptr;

struct ShellTextExtPlacement {
    int x;
    int y;
    UINT textAlign;
};

struct ShellTextRasterKey {
    std::wstring_view text, face;
    std::array<uint32_t, 28> values = {};
    COLORREF color = 0;
    uint32_t rendererKind = 0;
    uint64_t Hash() const
    {
        uint64_t hash = std::hash<std::wstring_view>{}(text);
        auto combine = [&](uint64_t value) {
            hash ^= value + 0x9e3779b97f4a7c15ULL + (hash << 6) + (hash >> 2);
        };
        combine(std::hash<std::wstring_view>{}(face));
        for (uint32_t value : values) combine(value);
        combine(color);
        combine(rendererKind);
        return hash;
    }
};
static uint32_t ShellTextFloatBits(float value)
{
    uint32_t result;
    memcpy(&result, &value, sizeof(result));
    return result;
}

static ShellTextRasterKey ShellTextMakeItemKey(LPCWSTR text, int length,
    const LOGFONTW& source, const TEXTMETRICW& metrics, UINT dpi, UINT flags,
    LONG width, LONG height, LONG weightBoost, float heightReduction,
    const ShellTextExtPlacement* placement, const RECT& rect, COLORREF color)
{
    ShellTextRasterKey key;
    key.text = std::wstring_view(text, length);
    key.face = std::wstring_view(source.lfFaceName,
        wcsnlen(source.lfFaceName, LF_FACESIZE));
    key.values = {static_cast<uint32_t>(source.lfHeight),
        static_cast<uint32_t>(source.lfWidth),
        static_cast<uint32_t>(source.lfEscapement),
        static_cast<uint32_t>(source.lfOrientation),
        static_cast<uint32_t>(source.lfWeight), source.lfItalic,
        source.lfUnderline, source.lfStrikeOut, source.lfCharSet,
        source.lfOutPrecision, source.lfClipPrecision, source.lfQuality,
        source.lfPitchAndFamily, static_cast<uint32_t>(metrics.tmHeight),
        static_cast<uint32_t>(metrics.tmInternalLeading),
        static_cast<uint32_t>(metrics.tmAveCharWidth),
        static_cast<uint32_t>(width), static_cast<uint32_t>(height), dpi, flags,
        static_cast<uint32_t>(weightBoost), ShellTextFloatBits(heightReduction),
        placement ? 1u : 0u,
        placement ? static_cast<uint32_t>(placement->x - rect.left) : 0u,
        placement ? static_cast<uint32_t>(placement->y - rect.top) : 0u,
        placement ? placement->textAlign : 0u};
    key.color = color;
    return key;
}

class ShellTextRasterCache {
public:
    static constexpr size_t kMaxEntries = 512;
    static constexpr size_t kMaxBytes = 8 * 1024 * 1024;
    static constexpr size_t kMaxEntryBytes = 256 * 1024;
    struct Entry {
        std::wstring text, face;
        std::array<uint32_t, 28> values;
        COLORREF color;
        uint32_t rendererKind;
        int result;
        std::vector<BYTE> pixels;
        size_t bytes;
        std::list<uint64_t>::iterator recent;
    };
    void Clear()
    {
        entries_.clear();
        recent_.clear();
        bytes_ = 0;
    }
    bool Eligible(const ShellTextRasterKey& key, size_t pixelBytes) const
    {
        return key.text.size() <= 1024 &&
            pixelBytes <= kMaxEntryBytes;
    }
    const Entry* Find(const ShellTextRasterKey& key, uint64_t hash)
    {
        auto found = entries_.find(hash);
        if (found == entries_.end()) return nullptr;
        auto& entry = found->second;
        // Hash collisions never reuse another label's image.
        if (entry.values != key.values || entry.color != key.color ||
            entry.rendererKind != key.rendererKind ||
            entry.text != key.text || entry.face != key.face) return nullptr;
        recent_.splice(recent_.begin(), recent_, entry.recent);
        return &entry;
    }
    bool Store(const ShellTextRasterKey& key, uint64_t hash,
        const ShellTextRaster& source, UINT width, UINT height, int result)
    {
        try {
            Entry entry;
            entry.text = key.text;
            entry.face = key.face;
            entry.values = key.values;
            entry.color = key.color;
            entry.rendererKind = key.rendererKind;
            entry.result = result;
            const size_t rowBytes = static_cast<size_t>(width) * 4;
            entry.pixels.resize(rowBytes * height);
            for (UINT y = 0; y < height; ++y)
                memcpy(entry.pixels.data() + y * rowBytes,
                    source.pixels + static_cast<size_t>(y) * source.width * 4, rowBytes);
            entry.bytes = sizeof(Entry) + 6 * sizeof(void*) + entry.pixels.capacity() +
                (entry.text.capacity() + entry.face.capacity() + 2) * sizeof(wchar_t);
            auto erase = [&](auto found) {
                bytes_ -= found->second.bytes;
                recent_.erase(found->second.recent);
                entries_.erase(found);
            };
            if (auto found = entries_.find(hash); found != entries_.end()) erase(found);
            while (!recent_.empty() && (entries_.size() >= kMaxEntries || bytes_ + entry.bytes > kMaxBytes))
                erase(entries_.find(recent_.back()));
            recent_.push_front(hash);
            entry.recent = recent_.begin();
            const size_t bytes = entry.bytes;
            try {
                entries_.emplace(hash, std::move(entry));
            } catch (...) {
                recent_.pop_front();
                throw;
            }
            bytes_ += bytes;
            return true;
        } catch (const std::bad_alloc&) {
            return false;
        }
    }
private:
    std::unordered_map<uint64_t, Entry> entries_;
    std::list<uint64_t> recent_;
    size_t bytes_ = 0;
};
static std::mutex g_shellTextRasterMutex;
static ShellTextRasterCache g_shellTextRasterCache;
static std::atomic<bool> g_shellTextRasterUnloading{false};
static std::atomic<unsigned> g_shellTextRasterErrorLogs{0};

static void ShellTextRasterLogError(LPCWSTR stage, HRESULT error)
{
    const unsigned index = g_shellTextRasterErrorLogs.fetch_add(1, std::memory_order_relaxed);
    if (index < 8)
        Wh_Log(L"[SHELLTEXT] error stage=%s hr=0x%08lX fallback=software-DirectWrite",
            stage, static_cast<unsigned long>(error));
    else if (index == 8)
        Wh_Log(L"[SHELLTEXT] further errors suppressed");
}
static void ShellTextRasterConfigure()
{
    std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
    g_shellTextRasterCache.Clear();
}

static bool ShellTextRasterUsable(HDC hdc, LONG width, LONG height)
{
    if (g_shellTextRasterUnloading.load(std::memory_order_acquire) ||
        width <= 0 || height <= 0 || width > 2048 || height > 512 ||
        static_cast<size_t>(width) * height * 4 > ShellTextRasterCache::kMaxEntryBytes ||
        (GetLayout(hdc) & LAYOUT_RTL))
        return false;
    XFORM world = {};
    return GetGraphicsMode(hdc) != GM_ADVANCED ||
        (GetWorldTransform(hdc, &world) && world.eM11 == 1 && world.eM22 == 1 &&
            world.eM12 == 0 && world.eM21 == 0 && world.eDx == 0 && world.eDy == 0);
}
static bool ShellTextRasterBlend(HDC hdc, const RECT& rect, ShellTextRaster& raster)
{
    const BLENDFUNCTION function = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (AlphaBlend(hdc, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, raster.dc, 0, 0, rect.right - rect.left,
            rect.bottom - rect.top, function))
        return true;
    const DWORD error = GetLastError();
    ShellTextRasterLogError(L"AlphaBlend", error ? HRESULT_FROM_WIN32(error) : E_FAIL);
    return false;
}

static ShellTextRaster* ShellTextRasterLoad(UINT width, UINT height,
    const ShellTextRasterKey& key, uint64_t hash, int* result)
{
    D2DThreadCache* thread = D2DGetThreadCache();
    if (!thread)
        return nullptr;
    auto& raster = thread->shellTextRaster;
    GdiFlush(); // Finish reads of the previous DIB before overwriting its pixels.
    if (FAILED(raster.EnsureDib(width, height)))
        return nullptr;
    std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
    auto& cache = g_shellTextRasterCache;
    const auto* entry = cache.Find(key, hash);
    if (!entry)
        return nullptr;
    const size_t rowBytes = static_cast<size_t>(width) * 4;
    for (UINT y = 0; y < height; ++y)
        memcpy(raster.pixels + static_cast<size_t>(y) * raster.width * 4,
            entry->pixels.data() + y * rowBytes, rowBytes);
    if (result)
        *result = entry->result;
    return &raster;
}
static bool ShellTextRasterDrawCached(HDC hdc, const RECT& rect,
    const ShellTextRasterKey& key, uint64_t hash, int* result)
{
    ShellTextRaster* raster = ShellTextRasterLoad(rect.right - rect.left,
        rect.bottom - rect.top, key, hash, result);
    return raster && ShellTextRasterBlend(hdc, rect, *raster);
}

template <typename Draw>
static ShellTextRaster* ShellTextRasterRender(UINT width, UINT height,
    COLORREF color, const ShellTextRasterKey& key, uint64_t hash, int result,
    Draw&& draw, bool cacheResult = true)
{
    D2DThreadCache* thread = D2DGetThreadCache();
    if (!thread)
        return nullptr;
    auto& raster = thread->shellTextRaster;
    GdiFlush();
    FPUGuard fpu;
    HRESULT hr = raster.EnsureTarget(g_d2dFactory, width, height);
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-target", hr);
        return nullptr;
    }
    hr = raster.EnsureDib(width, height);
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-DIB", hr);
        return nullptr;
    }

    auto* target = raster.target.Get();
    raster.brush->SetColor(D2D1::ColorF(GetRValue(color) / 255.0f,
        GetGValue(color) / 255.0f, GetBValue(color) / 255.0f, 1.0f));
    target->BeginDraw();
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->PushAxisAlignedClip(D2D1::RectF(0, 0, width, height),
        D2D1_ANTIALIAS_MODE_ALIASED);
    target->Clear(D2D1::ColorF(0, 0.0f));
    const bool drawn = draw(target, raster.brush.Get());
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->PopAxisAlignedClip();
    hr = target->EndDraw();
    if (FAILED(hr)) {
        raster.ResetTarget();
        ShellTextRasterLogError(L"EndDraw", hr);
        return nullptr;
    }
    if (!drawn)
        return nullptr;

    const WICRect lockRect = {0, 0, static_cast<INT>(width), static_cast<INT>(height)};
    Microsoft::WRL::ComPtr<IWICBitmapLock> bitmapLock;
    UINT stride = 0, size = 0;
    BYTE* data = nullptr;
    hr = raster.wicBitmap->Lock(&lockRect, WICBitmapLockRead, &bitmapLock);
    if (SUCCEEDED(hr)) hr = bitmapLock->GetStride(&stride);
    if (SUCCEEDED(hr)) hr = bitmapLock->GetDataPointer(&size, &data);
    if (SUCCEEDED(hr) && (!data || stride < width * 4))
        hr = E_UNEXPECTED;
    if (FAILED(hr)) {
        ShellTextRasterLogError(L"raster-lock", hr);
        return nullptr;
    }
    for (UINT y = 0; y < height; ++y)
        memcpy(raster.pixels + static_cast<size_t>(y) * raster.width * 4,
            data + static_cast<size_t>(y) * stride, static_cast<size_t>(width) * 4);
    bitmapLock.Reset();

    if (cacheResult) {
        std::lock_guard<std::mutex> lock(g_shellTextRasterMutex);
        auto& cache = g_shellTextRasterCache;
        if (cache.Eligible(key, static_cast<size_t>(width) * height * 4))
            cache.Store(key, hash, raster, width, height, result);
    }
    return &raster;
}
static bool ShellTextRasterDrawLayout(HDC hdc, const RECT& rect,
    IDWriteTextLayout* layout, D2D1_POINT_2F origin, float scale, COLORREF color,
    const ShellTextRasterKey& key, uint64_t hash, int result, float opacity = 1.f,
    D2D1_DRAW_TEXT_OPTIONS options = D2D1_DRAW_TEXT_OPTIONS_CLIP)
{
    if (!layout)
        return false;
    ShellTextRaster* raster = ShellTextRasterRender(rect.right - rect.left,
        rect.bottom - rect.top, color, key, hash, result,
        [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush* brush) {
            target->SetTransform(D2D1::Matrix3x2F::Scale(scale, 1.0f));
            brush->SetOpacity(opacity);
            target->DrawTextLayout(origin, layout, brush, options);
            brush->SetOpacity(1.f);
            return true;
        });
    return raster && ShellTextRasterBlend(hdc, rect, *raster);
}

static bool DrawChevronGlyphCached(HDC hdc, const RECT& rc, const wchar_t* glyph,
    float angle, int fontSizePx, bool dark, bool pressed = false,
    const WinUI::Color* foreground = nullptr)
{
    const LONG width = rc.right - rc.left, height = rc.bottom - rc.top;
    if (GetMapMode(hdc) != MM_TEXT || !ShellTextRasterUsable(hdc, width, height))
        return false;
    const WinUI::Color fg = foreground ? *foreground
        : pressed ? WinUI::TextFillColorSecondary(dark)
                  : WinUI::TextFillColorPrimary(dark);
    ShellTextRasterKey key;
    key.text = std::wstring_view(glyph, 1);
    key.face = L"chevron";
    key.values = {static_cast<uint32_t>(fontSizePx), static_cast<uint32_t>(width),
        static_cast<uint32_t>(height), ShellTextFloatBits(angle), fg.alpha};
    key.color = fg.rgb;
    key.rendererKind = 3;
    const uint64_t hash = key.Hash();
    ShellTextRaster* raster = ShellTextRasterLoad(width, height, key, hash, nullptr);
    if (!raster) {
        auto format = GlyphDWFormatEnsure(fontSizePx);
        if (!format)
            return false;
        raster = ShellTextRasterRender(width, height, fg.rgb, key, hash, 0,
            [&](ID2D1RenderTarget* target, ID2D1SolidColorBrush* brush) {
                const float w = static_cast<float>(width), h = static_cast<float>(height);
                if (angle != 0.f)
                    target->SetTransform(D2D1::Matrix3x2F::Rotation(angle,
                        D2D1::Point2F(w * 0.5f, h * 0.5f)));
                brush->SetOpacity(fg.alpha / 255.f);
                target->DrawTextW(glyph, 1, format.Get(), D2D1::RectF(0, 0, w, h), brush);
                brush->SetOpacity(1.f);
                return true;
            });
    }
    return raster && ShellTextRasterBlend(hdc, rc, *raster);
}
static bool PaintTreeViewGlyphCached(HDC hdc, const RECT& rc, const wchar_t* glyph,
    float angle, float scale, bool dark, bool pressed)
{
    return DrawChevronGlyphCached(hdc, rc, glyph, angle,
        std::max(1, (int)std::lround(kTreeViewChevronGlyphDip * scale)),
        dark, pressed);
}

static bool ShellTextNoClipBounds(const RECT& rect,
    const DWRITE_OVERHANG_METRICS& ink, float widthScale,
    RECT* bounds, D2D1_POINT_2F* origin)
{
    if (!bounds || !origin || !std::isfinite(widthScale) || widthScale <= 0.0f ||
        rect.right <= rect.left || rect.bottom <= rect.top)
        return false;
    const float overhangs[] = {
        ink.left * widthScale, ink.top, ink.right * widthScale, ink.bottom};
    LONG padding[4] = {};
    for (unsigned i = 0; i < ARRAYSIZE(padding); ++i) {
        if (!std::isfinite(overhangs[i]) || overhangs[i] > 2048.0f)
            return false;
        // Pixel snapping can extend the measured ink by a pixel.
        padding[i] = static_cast<LONG>(std::ceil(std::max(0.0f, overhangs[i]))) + 1;
    }
    const int64_t left = static_cast<int64_t>(rect.left) - padding[0];
    const int64_t top = static_cast<int64_t>(rect.top) - padding[1];
    const int64_t right = static_cast<int64_t>(rect.right) + padding[2];
    const int64_t bottom = static_cast<int64_t>(rect.bottom) + padding[3];
    if (left < LONG_MIN || top < LONG_MIN || right > LONG_MAX ||
        bottom > LONG_MAX || right - left > 2048 || bottom - top > 512)
        return false;
    *bounds = {static_cast<LONG>(left), static_cast<LONG>(top),
        static_cast<LONG>(right), static_cast<LONG>(bottom)};
    *origin = D2D1::Point2F(padding[0] / widthScale, static_cast<float>(padding[1]));
    return true;
}

static LONG NativeDrawTextWidth(HDC hdc, LPCWSTR text, int length);

static bool DrawShellItemTextDWrite(HDC hdc, LPCWSTR text, int cch,
    LPCRECT rc, UINT dtFlags, unsigned pass, INT* result,
    LONG weightBoost = 50, float heightReduction = 0.5f,
    const ShellTextExtPlacement* extPlacement = nullptr,
    bool allowRasterCache = false, bool noLayoutClip = false,
    bool preserveNativeAdvance = false, bool nativeDialogLayout = false,
    int preservedVerticalInkPaddingPx = 0)
{
    if (!g_d2dFactory || !hdc || !text || !rc || !result ||
        GetMapMode(hdc) != MM_TEXT || (dtFlags & (DT_CALCRECT | DT_MODIFYSTRING)))
        return false;

    const int textLen = cch >= 0 ? cch : static_cast<int>(wcslen(text));
    const LONG width = rc->right - rc->left;
    const LONG height = rc->bottom - rc->top;
    if (textLen <= 0 || width <= 0 || height <= 0)
        return false;
    // ExtTextOut supplies one positioned run; DirectWrite still interprets
    // hard line breaks even with wrapping disabled.
    if (extPlacement && std::wstring_view(text, textLen).find_first_of(L"\r\n") !=
            std::wstring_view::npos)
        return false;
    // Extend only the ink surface. Layout, horizontal clipping and the HDC's
    // control/update/selection clip remain native, unlike popup-menu padding.
    const int verticalInkPad = noLayoutClip ? 0 : preservedVerticalInkPaddingPx;
    if (verticalInkPad < 0 || verticalInkPad > 32 ||
        rc->top < LONG_MIN + verticalInkPad ||
        rc->bottom > LONG_MAX - verticalInkPad ||
        height > LONG_MAX - verticalInkPad * 2)
        return false;
    RECT bindRect = *rc;
    bindRect.top -= verticalInkPad;
    bindRect.bottom += verticalInkPad;
    if (preserveNativeAdvance &&
        (!(dtFlags & DT_SINGLELINE) ||
         (dtFlags & (DT_END_ELLIPSIS | DT_WORD_ELLIPSIS | DT_PATH_ELLIPSIS))))
        return false;
    if (noLayoutClip && (extPlacement || !(dtFlags & DT_NOCLIP) ||
        (!nativeDialogLayout &&
            (!(dtFlags & DT_SINGLELINE) || !(dtFlags & DT_NOPREFIX))) ||
        GetGraphicsMode(hdc) != GM_COMPATIBLE || GetLayout(hdc) != 0 ||
        GetTextCharacterExtra(hdc) != 0))
        return false;

    LOGFONTW targetFont = {};
    TEXTMETRICW originalMetrics = {};
    HFONT selectedFont = static_cast<HFONT>(GetCurrentObject(hdc, OBJ_FONT));
    if (!selectedFont ||
        GetObjectW(selectedFont, sizeof(targetFont), &targetFont) != sizeof(targetFont) ||
        !GetTextMetricsW(hdc, &originalMetrics))
        return false;
    const LOGFONTW sourceFont = targetFont;
    if (noLayoutClip && (sourceFont.lfEscapement || sourceFont.lfOrientation))
        return false;

    const LONG emHeight = targetFont.lfHeight < 0
        ? -targetFont.lfHeight
        : originalMetrics.tmHeight - originalMetrics.tmInternalLeading;
    if (emHeight <= 0)
        return false;
    const float targetEmHeight = std::max(
        1.0f, static_cast<float>(emHeight) - heightReduction);
    const UINT dpi = DpiForPaintHdc(hdc);
    // Task Manager's GDI counters use tabular digits. The variable face's
    // proportional "1" otherwise changes the fit policy as the value updates.
    const bool tabularFigures = (hdc == g_taskManagerDuiTextDC || TaskManagerWin32TextPaint()) &&
        std::any_of(text, text + textLen, [](wchar_t ch) { return ch >= L'0' && ch <= L'9'; });

    // A cache hit for an eligible caption returns before creating its layout.
    const COLORREF textColor = GetTextColor(hdc);
    const bool rasterCached = !noLayoutClip && pass == 2 && textColor != CLR_INVALID &&
        allowRasterCache &&
        ShellTextRasterUsable(hdc, width, height + verticalInkPad * 2);
    ShellTextRasterKey rasterKey;
    uint64_t rasterHash = 0;
    if (rasterCached) {
        rasterKey = ShellTextMakeItemKey(text, textLen, sourceFont,
            originalMetrics, dpi, dtFlags, width, height, weightBoost,
            heightReduction, extPlacement, *rc, textColor);
        if (preserveNativeAdvance)
            rasterKey.rendererKind = 4;
        else if (nativeDialogLayout)
            rasterKey.rendererKind = 5;
        // Item keys use slots 0..25; ink padding and numeric typography follow.
        rasterKey.values[26] = static_cast<uint32_t>(verticalInkPad);
        rasterKey.values[27] = tabularFigures ? 1u : 0u;
        rasterHash = rasterKey.Hash();
        if (ShellTextRasterDrawCached(hdc, bindRect, rasterKey, rasterHash, result))
            return true;
    }

    Microsoft::WRL::ComPtr<IDWriteFactory> dwFactory;
    Microsoft::WRL::ComPtr<IDWriteTextFormat> format;
    Microsoft::WRL::ComPtr<IDWriteTypography> typography;
    float widthScale = 1.0f;
    {
        std::lock_guard<std::mutex> lock(g_winUiTextDwMutex);
        IDWriteFactory* rawFactory = WinUiTextEnsureDWriteFactoryLocked();
        if (!rawFactory || !ResolveDesktopTextFontMetricsLocked(rawFactory))
            return false;

        wcscpy_s(targetFont.lfFaceName, g_desktopTextFontMetrics.family);
        targetFont.lfHeight = -emHeight;
        targetFont.lfWidth = 0;
        targetFont.lfWeight = std::clamp<LONG>(
            targetFont.lfWeight + weightBoost, 1, 999);
        dwFactory = rawFactory;
        format = g_winUiTextDwFormatCache.Ensure(
            rawFactory, targetFont, dtFlags, dpi, targetEmHeight);
        if (tabularFigures) {
            typography = TaskManagerTabularTypographyLocked(rawFactory);
            if (!typography)
                return false;
        }

        // Only the variable font differs from the GDI face. A replaced Segoe UI
        // (FontWizard) is the same font on both sides, and its rounded GDI
        // average would only widen the text past the native rect.
        const float targetAverageWidth = targetEmHeight *
            g_desktopTextFontMetrics.averageWidth /
            g_desktopTextFontMetrics.unitsPerEm;
        const bool variableFace =
            _wcsicmp(g_desktopTextFontMetrics.family, L"Segoe UI Variable Text") == 0 &&
            _wcsicmp(sourceFont.lfFaceName, g_desktopTextFontMetrics.family) != 0;
        if (variableFace && !preserveNativeAdvance && !nativeDialogLayout &&
            originalMetrics.tmAveCharWidth > 0 && targetAverageWidth > 0.0f) {
            widthScale = std::clamp(
                originalMetrics.tmAveCharWidth / targetAverageWidth, 0.75f, 1.25f);
        }
    }
    if (!format)
        return false;

    const bool nativeMultilineLayout = nativeDialogLayout && !extPlacement &&
        !preserveNativeAdvance && !(dtFlags & DT_SINGLELINE);
    const bool nativeExplicitLines = nativeMultilineLayout &&
        std::wstring_view(text, textLen).find_first_of(L"\r\n") != std::wstring_view::npos;
    const LONG nativeLineHeight = originalMetrics.tmHeight +
        ((dtFlags & DT_EXTERNALLEADING) ? originalMetrics.tmExternalLeading : 0);
    const float layoutWidth = extPlacement
        ? 32768.0f : static_cast<float>(width) / widthScale;
    const float layoutHeight = extPlacement
        ? std::max(static_cast<float>(height), targetEmHeight * 4.0f)
        : static_cast<float>(height);
    Microsoft::WRL::ComPtr<IDWriteTextLayout> layout;
    if (FAILED(dwFactory->CreateTextLayout(text, static_cast<UINT32>(textLen),
            format.Get(), layoutWidth, layoutHeight, &layout)) || !layout)
        return false;
    if (typography && FAILED(layout->SetTypography(typography.Get(),
            {0, static_cast<UINT32>(textLen)})))
        return false;
    if ((dtFlags & DT_WORDBREAK) && !(dtFlags & DT_SINGLELINE)) {
        // DrawTextW breaks inside a word only with DT_EDITCONTROL.
        if (FAILED(layout->SetWordWrapping((dtFlags & DT_EDITCONTROL)
                ? DWRITE_WORD_WRAPPING_EMERGENCY_BREAK : DWRITE_WORD_WRAPPING_WRAP)))
            return false;

        Microsoft::WRL::ComPtr<IDWriteTextLayout2> layout2;
        if (SUCCEEDED(layout.As(&layout2)) && layout2 &&
            FAILED(layout2->SetLastLineWrapping(TRUE)))
            return false;
    }
    if ((dtFlags & DT_RTLREADING) && FAILED(layout->SetReadingDirection(
            DWRITE_READING_DIRECTION_RIGHT_TO_LEFT)))
        return false;
    if (nativeMultilineLayout) {
        // The dialog sized its multiline block with GDI. DT_VCENTER/BOTTOM
        // apply only to single-line text, not this already-positioned block.
        if (nativeLineHeight <= 0 || originalMetrics.tmAscent <= 0 ||
            FAILED(layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR)) ||
            FAILED(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,
                static_cast<float>(nativeLineHeight), static_cast<float>(originalMetrics.tmAscent))))
            return false;
    }
    if (preserveNativeAdvance) {
        // SysLink already splits and positions each line/link using GDI.
        // Match this run's advance, not the font's average character width.
        SIZE native = {};
        DWRITE_TEXT_METRICS natural = {};
        if (!GetTextExtentPoint32W(hdc, text, textLen, &native) || native.cx <= 0 ||
            FAILED(layout->GetMetrics(&natural)) ||
            natural.widthIncludingTrailingWhitespace <= 0.0f)
            return false;
        const float exactScale = native.cx / natural.widthIncludingTrailingWhitespace;
        if (!std::isfinite(exactScale) || exactScale < 0.9f || exactScale > 1.1f)
            return false;
        widthScale = exactScale;
        if (FAILED(layout->SetMaxWidth(static_cast<float>(width) / widthScale)))
            return false;
    }
    if ((dtFlags & DT_WORD_ELLIPSIS) && !(dtFlags & DT_END_ELLIPSIS)) {
        Microsoft::WRL::ComPtr<IDWriteInlineObject> ellipsis;
        if (SUCCEEDED(dwFactory->CreateEllipsisTrimmingSign(
                format.Get(), &ellipsis)) && ellipsis) {
            DWRITE_TRIMMING trimming = {
                DWRITE_TRIMMING_GRANULARITY_WORD, 0, 0};
            if (FAILED(layout->SetTrimming(&trimming, ellipsis.Get())))
                return false;
        }
    }

    // The average-width compensation above preserves the footprint of the
    // original GDI font well, but a particular word can still end up a
    // fraction wider in Segoe UI Variable. Explorer often gives a label an
    // exact, pre-measured rect, so that per-word differences can make even a
    // short name such as "Pastas" trim. Only pay for exact measurements after
    // the already-created layout confirms that it really trimmed such a
    // name. GDI tolerates its integer extent ending one pixel beyond this
    // exclusive-edge rect; accept the same one-pixel near-fit and compress
    // only that word enough to stay inside Direct2D's strict clip. The render
    // target remains bound to the original rect, and genuine overflow keeps
    // its normal ellipsis.
    bool singleWord = true;
    for (int i = 0; i < textLen; ++i) {
        const wchar_t ch = text[i];
        if (ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n') {
            singleWord = false;
            break;
        }
    }

    if (!extPlacement && (!noLayoutClip || nativeDialogLayout) &&
        !preserveNativeAdvance && singleWord &&
        (dtFlags & (DT_END_ELLIPSIS | DT_WORD_ELLIPSIS))) {
        DWRITE_LINE_METRICS lineMetrics[4] = {};
        UINT32 lineCount = 0;
        if (SUCCEEDED(layout->GetLineMetrics(
                lineMetrics, ARRAYSIZE(lineMetrics), &lineCount))) {
            bool isTrimmed = false;
            for (UINT32 i = 0; i < lineCount; ++i)
                isTrimmed = isTrimmed || lineMetrics[i].isTrimmed;

            if (isTrimmed) {
                Microsoft::WRL::ComPtr<IDWriteTextLayout> probeLayout;
                const float probeHeight = std::max(
                    layoutHeight, targetEmHeight * 4.0f);
                if (SUCCEEDED(dwFactory->CreateTextLayout(text,
                        static_cast<UINT32>(textLen), format.Get(), 32768.0f,
                        probeHeight, &probeLayout)) && probeLayout &&
                    (!typography || SUCCEEDED(probeLayout->SetTypography(typography.Get(),
                        {0, static_cast<UINT32>(textLen)})))) {
                    DWRITE_TEXT_METRICS probeMetrics = {};
                    if (SUCCEEDED(probeLayout->GetMetrics(&probeMetrics))) {
                        const float naturalWidth =
                            probeMetrics.widthIncludingTrailingWhitespace;
                        const float physicalWidth = naturalWidth * widthScale;
                        SIZE gdiExtent = {NativeDrawTextWidth(hdc, text, textLen), 0};
                        if (naturalWidth > 0.0f &&
                            gdiExtent.cx > 0 && gdiExtent.cx <= width + 1 &&
                            physicalWidth > static_cast<float>(width) &&
                            physicalWidth <= static_cast<float>(width) + 1.0f) {
                            const float oldMaxWidth = layout->GetMaxWidth();
                            const float fittedPhysicalWidth = std::min(
                                static_cast<float>(gdiExtent.cx),
                                std::max(0.75f,
                                    static_cast<float>(width) - 0.25f));
                            const float fittedScale =
                                std::max(0.01f,
                                    fittedPhysicalWidth / naturalWidth);
                            if (fittedScale < widthScale &&
                                SUCCEEDED(layout->SetMaxWidth(
                                    static_cast<float>(width) / fittedScale))) {
                                DWRITE_LINE_METRICS fittedLines[4] = {};
                                UINT32 fittedLineCount = 0;
                                bool stillTrimmed = true;
                                if (SUCCEEDED(layout->GetLineMetrics(fittedLines,
                                        ARRAYSIZE(fittedLines),
                                        &fittedLineCount))) {
                                    stillTrimmed = false;
                                    for (UINT32 i = 0; i < fittedLineCount; ++i)
                                        stillTrimmed = stillTrimmed ||
                                            fittedLines[i].isTrimmed;
                                }
                                if (!stillTrimmed)
                                    widthScale = fittedScale;
                                else
                                    layout->SetMaxWidth(oldMaxWidth);
                            }
                        }
                    }
                }
            }
        }
    }

    // DirectUI sizes a label's rect with the GDI font. The layout above lets
    // DirectWrite break lines on its own, so a text a few pixels wider in
    // Segoe UI Variable wraps early and loses its last line to the rect
    // ("System and" for "System and Security" in Control Panel). Where GDI
    // fits the text, its line breaks are kept instead: the same lines,
    // without automatic wrapping, compressed just enough for the widest one
    // to fit. Beyond kMaxFitCompression the native GDI text is used; 8% still
    // keeps a kerned short name ("Tasks", 35.16 in GDI's 33 px) in DirectWrite.
    if (!extPlacement && (!noLayoutClip || nativeDialogLayout) && !preserveNativeAdvance) {
        constexpr float kMaxFitCompression = 0.92f;
        bool plainText = true;
        for (int i = 0; i < textLen && plainText; ++i) {
            const wchar_t ch = text[i];
            plainText = ch != L'\t' &&
                (nativeExplicitLines || (ch != L'\r' && ch != L'\n'));
        }
        // Only a layout that wraps, trims or overflows can differ from GDI;
        // a single fitting line (most labels) skips the GDI measuring.
        DWRITE_TEXT_METRICS dwMetrics = {};
        DWRITE_LINE_METRICS dwLines[8] = {};
        UINT32 dwLineCount = 0;
        bool dwSuspect = false;
        if (plainText && SUCCEEDED(layout->GetMetrics(&dwMetrics))) {
            const HRESULT lineHr = layout->GetLineMetrics(
                dwLines, ARRAYSIZE(dwLines), &dwLineCount);
            // More lines than the buffer holds (dwLineCount then is the
            // real count): the native text.
            if (FAILED(lineHr))
                return false;
            dwSuspect = dwLineCount != 1 ||
                dwMetrics.widthIncludingTrailingWhitespace * widthScale >
                    static_cast<float>(width);
            for (UINT32 i = 0; !dwSuspect && i < dwLineCount; ++i)
                dwSuspect = dwLines[i].isTrimmed;
        }
        std::vector<std::pair<int, int>> gdiLines;   // start, length
        bool gdiFits = dwSuspect;
        auto gdiWidth = [&](int start, int length) -> LONG {
            return NativeDrawTextWidth(hdc, text + start, length);
        };
        if (gdiFits) {
            if (!nativeExplicitLines &&
                ((dtFlags & DT_SINGLELINE) || !(dtFlags & DT_WORDBREAK))) {
                gdiFits = gdiWidth(0, textLen) <= width + 1;
                gdiLines.emplace_back(0, textLen);
            } else {
                // DrawTextW's greedy word wrap: as many words per line as fit,
                // the breaking space dropped. A word wider than the rect is
                // broken between characters with DT_EDITCONTROL (Explorer's
                // item labels, e.g. a long file name). Without it the word
                // keeps a line of its own, clipped ("Teclado" 72 px in a
                // 70 px Control Panel rect, its ink still inside), unless an
                // end ellipsis trims it.
                int start = 0;
                while (gdiFits && start < textLen) {
                    int paragraphEnd = textLen;
                    if (nativeExplicitLines) {
                        paragraphEnd = start;
                        while (paragraphEnd < textLen &&
                            text[paragraphEnd] != L'\r' && text[paragraphEnd] != L'\n')
                            ++paragraphEnd;
                    }
                    int lineEnd = -1;
                    int scan = start;
                    if (paragraphEnd == start)
                        lineEnd = start; // Preserve an explicit empty line.
                    else if (!(dtFlags & DT_WORDBREAK)) {
                        gdiFits = gdiWidth(start, paragraphEnd - start) <= width + 1;
                        lineEnd = paragraphEnd;
                    }
                    while ((dtFlags & DT_WORDBREAK) && scan < paragraphEnd) {
                        int wordEnd = scan;
                        while (wordEnd < paragraphEnd && text[wordEnd] != L' ')
                            ++wordEnd;
                        if (gdiWidth(start, wordEnd - start) > width + 1)
                            break;
                        lineEnd = wordEnd;
                        scan = wordEnd;
                        while (scan < paragraphEnd && text[scan] == L' ')
                            ++scan;
                    }
                    if (lineEnd < 0) {
                        int wordEnd = start;
                        while (wordEnd < paragraphEnd && text[wordEnd] != L' ')
                            ++wordEnd;
                        INT fit = 0;
                        SIZE extent = {};
                        if (!(dtFlags & (DT_EDITCONTROL | DT_END_ELLIPSIS))) {
                            lineEnd = wordEnd;
                        } else if (!(dtFlags & DT_EDITCONTROL) ||
                            !GetTextExtentExPointW(hdc, text + start,
                                wordEnd - start, width + 1, &fit, nullptr,
                                &extent) || fit <= 0) {
                            gdiFits = false;   // a word wider than the rect
                            break;
                        } else {
                            lineEnd = start + fit;
                        }
                    }
                    gdiLines.emplace_back(start, lineEnd - start);
                    start = lineEnd;
                    while (start < paragraphEnd && text[start] == L' ')
                        ++start;
                    if (nativeExplicitLines && start == paragraphEnd && start < textLen) {
                        const wchar_t separator = text[start++];
                        if (separator == L'\r' && start < textLen && text[start] == L'\n')
                            ++start;
                    }
                }
                // More lines than the rect holds (rounded, as a rect a few
                // pixels short of a line still shows it): GDI trims too, and
                // so does the DirectWrite layout, with its ellipsis.
                const LONG lineHeight = nativeMultilineLayout
                    ? nativeLineHeight : originalMetrics.tmHeight;
                if (gdiFits && lineHeight > 0 &&
                    static_cast<LONG>(gdiLines.size()) > std::max<LONG>(1,
                        (height + lineHeight / 2) / lineHeight))
                    gdiFits = false;
            }
        }

        bool dwDiffers = false;
        if (gdiFits && !gdiLines.empty()) {
            dwDiffers = dwLineCount != gdiLines.size() ||
                dwMetrics.widthIncludingTrailingWhitespace * widthScale >
                    static_cast<float>(width);
            for (UINT32 i = 0; !dwDiffers && i < dwLineCount; ++i) {
                dwDiffers = dwLines[i].isTrimmed;
                // Equal line counts can still hide an early word break.
                int nativeLength = gdiLines[i].second;
                while (nativeLength > 0 &&
                    text[gdiLines[i].first + nativeLength - 1] == L' ')
                    --nativeLength;
                dwDiffers = dwDiffers || dwLines[i].length -
                    dwLines[i].trailingWhitespaceLength !=
                        static_cast<UINT32>(nativeLength);
            }
        }

        if (dwDiffers) {
            std::wstring broken;
            broken.reserve(static_cast<size_t>(textLen) + gdiLines.size());
            for (size_t i = 0; i < gdiLines.size(); ++i) {
                if (i)
                    broken.push_back(L'\n');
                broken.append(text + gdiLines[i].first, gdiLines[i].second);
            }
            // Measured unbounded: the format's end ellipsis would otherwise
            // report the already trimmed width, and the trim would stay.
            Microsoft::WRL::ComPtr<IDWriteTextLayout> fixed;
            DWRITE_TEXT_METRICS fixedMetrics = {};
            if (FAILED(dwFactory->CreateTextLayout(broken.c_str(),
                    static_cast<UINT32>(broken.size()), format.Get(),
                    32768.0f, std::max(layoutHeight,
                        targetEmHeight * 2.0f * gdiLines.size()), &fixed)) ||
                !fixed ||
                (typography && FAILED(fixed->SetTypography(typography.Get(),
                    {0, static_cast<UINT32>(broken.size())}))) ||
                FAILED(fixed->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP)) ||
                ((dtFlags & DT_RTLREADING) && FAILED(fixed->SetReadingDirection(
                    DWRITE_READING_DIRECTION_RIGHT_TO_LEFT)))) {
                return false;
            }
            if (nativeMultilineLayout) {
                if (FAILED(fixed->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR)) ||
                    FAILED(fixed->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM,
                        static_cast<float>(nativeLineHeight), static_cast<float>(originalMetrics.tmAscent))))
                    return false;
            }
            if (FAILED(fixed->GetMetrics(&fixedMetrics)))
                return false;
            const float widest = fixedMetrics.widthIncludingTrailingWhitespace;
            if (widest * widthScale > static_cast<float>(width) && widest > 0.0f) {
                const float fitted = std::max(0.25f,
                    static_cast<float>(width) - 0.25f) / widest;
                if (fitted < widthScale * kMaxFitCompression)
                    return false;
                widthScale = fitted;
            }
            // The rect holds GDI's lines (counted above), but a taller
            // DirectWrite line can push the last one past layoutHeight
            // ("Winhance.Instal" / "ler", 2 x 20.66 in 41 px), where it
            // would vanish without an ellipsis. Keep every line; the bound
            // render target clips the fraction of ink below the rect.
            if (FAILED(fixed->SetMaxWidth(static_cast<float>(width) / widthScale)) ||
                FAILED(fixed->SetMaxHeight(std::max(layoutHeight, fixedMetrics.height))))
                return false;
            layout = fixed;
        }
    }

    DWRITE_TEXT_METRICS metrics = {};
    if (FAILED(layout->GetMetrics(&metrics)))
        return false;

    D2D1_POINT_2F drawOrigin = D2D1::Point2F(0.0f,
        static_cast<float>(verticalInkPad));
    if (noLayoutClip) {
        // Ribbon's DT_NOCLIP removes only the layout-box clip, not the HDC
        // update region. Bind enough pixels for the ink without moving the
        // layout/alignment box or clearing the control's native clip.
        DWRITE_OVERHANG_METRICS ink = {};
        if (FAILED(layout->GetOverhangMetrics(&ink)) ||
            !ShellTextNoClipBounds(*rc, ink, widthScale, &bindRect, &drawOrigin))
            return false;
    }
    if (extPlacement) {
        const float naturalLayoutWidth = std::max(
            1.0f, std::ceil(metrics.widthIncludingTrailingWhitespace) + 1.0f);
        if (FAILED(layout->SetMaxWidth(naturalLayoutWidth)) ||
            FAILED(layout->GetMetrics(&metrics))) {
            return false;
        }

        const float textWidth = metrics.widthIncludingTrailingWhitespace * widthScale;
        const float textHeight = metrics.height;
        float originX = static_cast<float>(extPlacement->x);
        if ((extPlacement->textAlign & TA_CENTER) == TA_CENTER)
            originX -= textWidth * 0.5f;
        else if ((extPlacement->textAlign & TA_RIGHT) == TA_RIGHT)
            originX -= textWidth;

        float originY = static_cast<float>(extPlacement->y);
        if ((extPlacement->textAlign & TA_BASELINE) == TA_BASELINE) {
            DWRITE_LINE_METRICS lineMetrics = {};
            UINT32 lineCount = 0;
            if (FAILED(layout->GetLineMetrics(&lineMetrics, 1, &lineCount)) ||
                lineCount == 0) {
                return false;
            }
            originY -= lineMetrics.baseline;
        } else if ((extPlacement->textAlign & TA_BOTTOM) == TA_BOTTOM) {
            originY -= textHeight;
        }

        drawOrigin.x = (originX - bindRect.left) / widthScale;
        drawOrigin.y = originY - bindRect.top;
    }

    if (rasterCached) {
        const int drawnResult = std::max(1, static_cast<int>(std::ceil(metrics.height)));
        if (ShellTextRasterDrawLayout(hdc, bindRect, layout.Get(), drawOrigin,
                widthScale, textColor, rasterKey, rasterHash, drawnResult, 1.f,
                verticalInkPad ? D2D1_DRAW_TEXT_OPTIONS_NONE
                               : D2D1_DRAW_TEXT_OPTIONS_CLIP)) {
            *result = drawnResult;
            return true;
        }
    }
    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
    if (FAILED(CreateBoundD2DRenderTarget(
            hdc, &bindRect, g_d2dFactory, &rt)) || !rt)
        return false;

    COLORREF color = GetTextColor(hdc);
    if (color == CLR_INVALID)
        return false;
    ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(),
        D2D1::ColorF(GetRValue(color) / 255.0f, GetGValue(color) / 255.0f,
            GetBValue(color) / 255.0f, 1.0f));
    if (!brush)
        return false;

    FPUGuard fpu;
    D2D1_MATRIX_3X2_F oldTransform = {};
    rt->GetTransform(&oldTransform);
    const D2D1_TEXT_ANTIALIAS_MODE oldTextAntialiasMode =
        rt->GetTextAntialiasMode();
    rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    rt->BeginDraw();
    rt->SetTransform(D2D1::Matrix3x2F::Scale(widthScale, 1.0f));
    rt->DrawTextLayout(drawOrigin, layout.Get(), brush,
        (noLayoutClip || verticalInkPad) ? D2D1_DRAW_TEXT_OPTIONS_NONE
                                       : D2D1_DRAW_TEXT_OPTIONS_CLIP);
    rt->SetTransform(oldTransform);
    rt->SetTextAntialiasMode(oldTextAntialiasMode);
    const HRESULT hr = rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET)
        CachedTlsRTRecreate();
    if (FAILED(hr))
        return false;

    *result = std::max(1, static_cast<int>(std::ceil(metrics.height)));
    return true;
}

static bool LegacyRebarAllowsNoClip(LegacyRebarTextKind kind, UINT flags)
{
    constexpr UINT supported = DT_NOCLIP | DT_SINGLELINE | DT_NOPREFIX |
        DT_CENTER | DT_RIGHT | DT_VCENTER | DT_BOTTOM | DT_RTLREADING |
        DT_WORDBREAK | DT_EDITCONTROL | DT_END_ELLIPSIS | DT_WORD_ELLIPSIS |
        DT_PATH_ELLIPSIS | DT_HIDEPREFIX | DT_EXTERNALLEADING;
    return kind != LegacyRebarTextKind::None && (flags & DT_NOCLIP) &&
        !(flags & ~supported);
}

struct LegacyDialogTextDcScope {
    HDC hdc;
    int saved = 0;
    bool ready = true;
    LegacyDialogTextDcScope(HDC dc, LegacyRebarTextKind kind) : hdc(dc) {
        if (kind != LegacyRebarTextKind::TaskManagerDirectUi ||
            GetGraphicsMode(hdc) == GM_COMPATIBLE)
            return;
        ready = false;
        XFORM world = {};
        POINT viewport = {};
        if (GetGraphicsMode(hdc) != GM_ADVANCED || GetMapMode(hdc) != MM_TEXT ||
            GetLayout(hdc) != 0 || !GetWorldTransform(hdc, &world) ||
            world.eM11 != 1 || world.eM22 != 1 || world.eM12 != 0 || world.eM21 != 0 ||
            !std::isfinite(world.eDx) || !std::isfinite(world.eDy) ||
            std::trunc(world.eDx) != world.eDx || std::trunc(world.eDy) != world.eDy ||
            !GetViewportOrgEx(hdc, &viewport))
            return;
        const double x = static_cast<double>(viewport.x) + world.eDx;
        const double y = static_cast<double>(viewport.y) + world.eDy;
        if (x < LONG_MIN || x > LONG_MAX || y < LONG_MIN || y > LONG_MAX)
            return;
        saved = SaveDC(hdc);
        if (!saved)
            return;
        const XFORM identity = {1, 0, 0, 1, 0, 0};
        ready = SetWorldTransform(hdc, &identity) &&
            SetGraphicsMode(hdc, GM_COMPATIBLE) &&
            SetViewportOrgEx(hdc, static_cast<int>(x), static_cast<int>(y), nullptr);
    }
    ~LegacyDialogTextDcScope() {
        if (saved) RestoreDC(hdc, saved);
    }
    LegacyDialogTextDcScope(const LegacyDialogTextDcScope&) = delete;
    LegacyDialogTextDcScope& operator=(const LegacyDialogTextDcScope&) = delete;
};

static void* DuiExport(HMODULE dui70, const char* name64, const char* name32)
{
    if (!dui70)
        return nullptr;
#ifdef _WIN64
    static_cast<void>(name32);
    return reinterpret_cast<void*>(GetProcAddress(dui70, name64));
#else
    static_cast<void>(name64);
    return reinterpret_cast<void*>(GetProcAddress(dui70, name32));
#endif
}

static bool BeginPartGraphicsGdip(Gdiplus::Graphics& graphics, LPCRECT pRect)
{
    if (graphics.GetLastStatus() != Gdiplus::Ok ||
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias) != Gdiplus::Ok ||
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf) != Gdiplus::Ok)
        return false;
    return graphics.TranslateTransform(static_cast<float>(pRect->left),
        static_cast<float>(pRect->top)) == Gdiplus::Ok;
}

static std::atomic<bool> g_lazyFeatureHooksUnloading{false};

static bool TaskManagerListVisualMessage(LegacyRebarTextKind kind, UINT msg)
{
    if (msg == WM_STYLECHANGED || msg == WM_SETREDRAW || msg == WM_THEMECHANGED ||
        msg == WM_SYSCOLORCHANGE || msg == WM_DPICHANGED_AFTERPARENT || msg == WM_MOUSEHWHEEL)
        return TaskManagerWin32TextKind(kind);
    if (kind == LegacyRebarTextKind::TaskManagerList) {
        switch (msg) {
        case LVM_SETITEMA: case LVM_SETITEMW:
        case LVM_SETITEMTEXTA: case LVM_SETITEMTEXTW:
        case LVM_SETITEMSTATE: case LVM_SETITEMCOUNT:
        case LVM_INSERTITEMA: case LVM_INSERTITEMW:
        case LVM_DELETEITEM: case LVM_DELETEALLITEMS:
        case LVM_REDRAWITEMS: case LVM_UPDATE: case LVM_SCROLL:
        case LVM_ENSUREVISIBLE: case LVM_ARRANGE:
        case LVM_SORTITEMS: case LVM_SORTITEMSEX: case LVM_SETCOLUMNWIDTH:
        case LVM_SETCOLUMNA: case LVM_SETCOLUMNW:
        case LVM_INSERTCOLUMNA: case LVM_INSERTCOLUMNW: case LVM_DELETECOLUMN:
        case LVM_SETCOLUMNORDERARRAY: case LVM_SETSELECTEDCOLUMN:
        case LVM_SETTEXTCOLOR: case LVM_SETTEXTBKCOLOR: case LVM_SETBKCOLOR:
            return true;
        }
    } else if (kind == LegacyRebarTextKind::TaskManagerHeader) {
        switch (msg) {
        case HDM_SETITEMA: case HDM_SETITEMW:
        case HDM_INSERTITEMA: case HDM_INSERTITEMW:
        case HDM_DELETEITEM: case HDM_SETHOTDIVIDER:
        case HDM_SETORDERARRAY: case HDM_SETIMAGELIST:
            return true;
        }
    }
    return false;
}

struct FocusRectGdipCache {
    ULONG_PTR token = 0;
    bool startupAttempted = false;
    bool ready = false;
};
static FocusRectGdipCache g_focusRectGdip;
static std::mutex g_focusRectGdipMutex;

static bool FocusRectEnsureGdipLocked()
{
    if (g_focusRectGdip.ready)
        return true;
    if (g_focusRectGdip.startupAttempted ||
        g_gdipUnloading.load(std::memory_order_acquire))
        return false;
    g_focusRectGdip.startupAttempted = true;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_focusRectGdip.token, &input, nullptr) !=
        Gdiplus::Ok) {
        g_focusRectGdip.token = 0;
        return false;
    }
    g_focusRectGdip.ready = true;
    return true;
}

static void FocusRectGdipShutdown()
{
    std::lock_guard<std::mutex> lk(g_focusRectGdipMutex);
    if (g_focusRectGdip.token) {
        Gdiplus::GdiplusShutdown(g_focusRectGdip.token);
        g_focusRectGdip.token = 0;
    }
    g_focusRectGdip.ready = false;
    g_focusRectGdip.startupAttempted = false;
}

static void FocusRectAddRoundedPath(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& rect, float radius)
{
    const float diameter = radius * 2.0f;
    if (diameter <= 0.0f) {
        path.AddRectangle(rect);
        return;
    }
    path.AddArc(rect.X, rect.Y, diameter, diameter, 180.0f, 90.0f);
    path.AddArc(rect.GetRight() - diameter, rect.Y, diameter, diameter,
        270.0f, 90.0f);
    path.AddArc(rect.GetRight() - diameter, rect.GetBottom() - diameter,
        diameter, diameter, 0.0f, 90.0f);
    path.AddArc(rect.X, rect.GetBottom() - diameter, diameter, diameter,
        90.0f, 90.0f);
    path.CloseFigure();
}

// WinUI's system focus visual: a 2 DIP FocusStrokeColorOuter stroke with a
// 1 DIP FocusStrokeColorInner one inside it, at ControlCornerRadius, in whole
// device pixels.
static constexpr float kModernFocusOuterDip = 2.f;
static constexpr float kModernFocusInnerDip = 1.f;

struct ModernFocusMetrics {
    float outer;
    float inner;
    float radius;
};

static ModernFocusMetrics ModernFocusMetricsForDc(HDC hdc)
{
    // The window's DPI: LOGPIXELSX is the system DPI on every monitor.
    const float scale = std::max<UINT>(DpiForPaintHdc(hdc), USER_DEFAULT_SCREEN_DPI) /
        static_cast<float>(USER_DEFAULT_SCREEN_DPI);
    return {std::max(1.f, std::round(kModernFocusOuterDip * scale)),
        std::max(1.f, std::round(kModernFocusInnerDip * scale)),
        WinUI::ControlCornerRadius * scale};
}

// The band the two strokes cover, for clipping what paints under them.
static HRGN ModernFocusInkRegion(HDC hdc, const RECT& rect)
{
    if (!hdc || GetMapMode(hdc) != MM_TEXT) return nullptr;
    std::lock_guard<std::mutex> lk(g_focusRectGdipMutex);
    if (!FocusRectEnsureGdipLocked()) return nullptr;
    const ModernFocusMetrics metrics = ModernFocusMetricsForDc(hdc);
    const float stroke = metrics.outer + metrics.inner;
    const float half = stroke * .5f;
    const Gdiplus::RectF bounds(rect.left + half, rect.top + half,
        rect.right - rect.left - stroke, rect.bottom - rect.top - stroke);
    if (bounds.Width <= 0 || bounds.Height <= 0) return nullptr;
    Gdiplus::GraphicsPath path;
    FocusRectAddRoundedPath(path, bounds, std::clamp(metrics.radius - half, 0.f,
        std::min(bounds.Width, bounds.Height) * 0.5f));
    // HRGN is pixel-quantized; cover the fringe on both sides of curved ink.
    Gdiplus::Pen coverage(Gdiplus::Color(255,255,255,255), stroke + 4.f);
    if (path.Widen(&coverage) != Gdiplus::Ok) return nullptr;
    Gdiplus::Region ink(&path);
    Gdiplus::Graphics graphics(hdc);
    return ink.GetHRGN(&graphics);
}

static BOOL DrawModernFocusRect(HDC hdc, const RECT* rect)
{
    if (!hdc || !rect)
        return FALSE;
    const int w = rect->right - rect->left;
    const int h = rect->bottom - rect->top;
    if (w <= 0 || h <= 0)
        return FALSE;

    std::lock_guard<std::mutex> lk(g_focusRectGdipMutex);
    if (!FocusRectEnsureGdipLocked())
        return FALSE;
    const ModernFocusMetrics metrics = ModernFocusMetricsForDc(hdc);

    // Inset within the given rect (never outside it), matching the button/
    // combo border convention -- DrawFocusRect is commonly called more than
    // once per paint (XOR erase-then-redraw idiom; see DrawFocusRect_hook),
    // and this hook draws with no erase. A ring extending outside the rect
    // sits partly beyond whatever area the control's own repaint naturally
    // covers, so double-composited pixels there can accumulate instead of
    // being washed clean by the next normal repaint -- most visible at the
    // corners, which bulge outward in two dimensions versus a straight
    // edge's one. For the same reason the tokens' alpha is flattened over
    // the theme's base background: translucent strokes would darken on each
    // pass.
    const bool dark = IsWindowDarkMode(hdc);
    const COLORREF base = WinUI::SolidBackgroundFillColorBase(dark).rgb;
    const COLORREF outerColor = WinUI::FlattenOver(WinUI::FocusStrokeColorOuter(dark), base);
    const COLORREF innerColor = WinUI::FlattenOver(WinUI::FocusStrokeColorInner(dark), base);

    Gdiplus::Graphics graphics(hdc);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    const auto stroke = [&](float offset, float width, COLORREF color) {
        const float d = offset + width * 0.5f;
        const Gdiplus::RectF rc((float)rect->left + d, (float)rect->top + d,
            (float)w - 2.f * d, (float)h - 2.f * d);
        if (rc.Width <= 0.f || rc.Height <= 0.f)
            return false;
        Gdiplus::Pen pen(Gdiplus::Color(255, GetRValue(color), GetGValue(color),
            GetBValue(color)), width);
        if (pen.GetLastStatus() != Gdiplus::Ok)
            return false;
        Gdiplus::GraphicsPath path;
        FocusRectAddRoundedPath(path, rc, std::clamp(metrics.radius - d, 0.f,
            std::min(rc.Width, rc.Height) * 0.5f));
        return graphics.DrawPath(&pen, &path) == Gdiplus::Ok;
    };
    if (!stroke(0.f, metrics.outer, outerColor))
        return FALSE;
    stroke(metrics.outer, metrics.inner, innerColor);
    return TRUE;
}

static constexpr float kListSelectionIndicatorRadiusDip = 1.5f;

static void DrawListSelectionIndicator(HDC hdc, LPCRECT item, UINT dpi,
    float growth, float opacity, float maxHeightDip = NAV_PILL_HEIGHT_DIP)
{
    const float scale = static_cast<float>(dpi) / USER_DEFAULT_SCREEN_DPI;
    const float itemH = static_cast<float>(item->bottom - item->top);
    const float fullH = (std::min)(maxHeightDip * scale, itemH * 0.5f);
    const float h = fullH * std::clamp(growth, 0.f, 1.f);
    const float w = NavPillWidth(scale);
    if (h <= 0.f || opacity <= 0.f)
        return;
    const COLORREF accent = GetAccentIndicator();
    const BYTE alpha = static_cast<BYTE>(std::lround(std::clamp(opacity, 0.f, 1.f) * 255.f));
    FillRoundedRectGdip(hdc,
        Gdiplus::RectF(static_cast<float>(item->left),
            static_cast<float>(item->top) + (itemH - h) * 0.5f, w, h),
        (std::min)({ kListSelectionIndicatorRadiusDip * scale, w * 0.5f, h * 0.5f }),
        Gdiplus::Color(alpha, GetRValue(accent), GetGValue(accent), GetBValue(accent)));
}

static void ListSelectionIndicatorSample(DOUBLE elapsed, float* growth, float* opacity)
{
    if (elapsed < 0.0) {
        *growth = 1.f;
        *opacity = 1.f;
        return;
    }
    *opacity = static_cast<float>(std::clamp(elapsed / PILL_LISTVIEW_OPACITY_DUR, 0.0, 1.0));
    *growth = PillCubicBezierEase(
        std::clamp(elapsed / PILL_LISTVIEW_SCALE_DUR, 0.0, 1.0),
        0.167f, 0.167f, 0.0f, 1.0f);
}

static bool IsListViewThemeClass(const std::wstring& cls)
{
    return cls == L"ItemsView" || cls == L"ListView" ||
           cls == L"Explorer::ListView" || cls == L"ItemsView::ListView";
}


static COLORREF BlendOverColor(COLORREF bg, COLORREF fg, float alpha)
{
    alpha = std::clamp(alpha, 0.f, 1.f);
    auto ch = [alpha](BYTE f, BYTE b) {
        return (BYTE)std::lround(f * alpha + b * (1.f - alpha));
    };
    return RGB(ch(GetRValue(fg), GetRValue(bg)),
               ch(GetGValue(fg), GetGValue(bg)),
               ch(GetBValue(fg), GetBValue(bg)));
}

static D2D1_RECT_F ScrollbarHoverStripRect(bool isVert, FLOAT fw, FLOAT fh, FLOAT scale)
{
    // Near side (away from the thumb) trims the empty margin without
    // shrinking to the thumb's own width; far side gets a smaller trim too,
    // since the thumb itself never reaches the true edge. Insets are a
    // fraction of the control's own measured cross-width/height, not a fixed
    // scale-derived pixel count -- some windows (certain native file-picker
    // dialogs) aren't fully per-monitor-v2 aware and render the scrollbar
    // narrower than the DPI standard this was tuned against, and a fixed
    // pixel inset would undershoot there. `scale` only sets the floor so a
    // near-zero rect can't collapse the inset.
    FLOAT crossDim  = isVert ? fw : fh;
    FLOAT nearInset = std::max(crossDim * (4.f / 17.f), 1.f * scale);
    FLOAT farInset  = std::max(crossDim * (1.f / 17.f), 0.5f * scale);
    return isVert
        ? D2D1::RectF(nearInset, 0.f, fw - farInset, fh)
        : D2D1::RectF(0.f, nearInset, fw, fh - farInset);
}

static bool FillScrollbarHoverStrip(Gdiplus::Graphics& graphics, bool isVert,
    FLOAT fw, FLOAT fh, FLOAT scale, COLORREF color)
{
    const D2D1_RECT_F rect = ScrollbarHoverStripRect(isVert, fw, fh, scale);
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillRectangle(&brush, Gdiplus::RectF(
            rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top)) == Gdiplus::Ok;
}

enum class ScrollbarCapEdge { Top, Bottom, Left, Right };

class AtomicThemePaintBuffer
{
public:
    AtomicThemePaintBuffer(HDC target, LPCRECT rect, bool enabled)
        : m_paint(target)
    {
        if (!enabled || !target || !rect)
            return;
        BP_PAINTPARAMS params = {sizeof(params)};
        m_buffer = BeginBufferedPaint(
            target, rect, BPBF_TOPDOWNDIB, &params, &m_paint);
        if (!m_buffer || !m_paint) {
            m_buffer = nullptr;
            m_paint = target;
        }
    }

    ~AtomicThemePaintBuffer()
    {
        if (m_buffer)
            EndBufferedPaint(m_buffer, m_commit);
    }

    AtomicThemePaintBuffer(const AtomicThemePaintBuffer&) = delete;
    AtomicThemePaintBuffer& operator=(const AtomicThemePaintBuffer&) = delete;

    HDC GetDC() const { return m_paint; }
    void Commit() { m_commit = TRUE; }

private:
    HDC m_paint = nullptr;
    HPAINTBUFFER m_buffer = nullptr;
    BOOL m_commit = FALSE;
};

static bool FillScrollbarRoundedRect(Gdiplus::Graphics& graphics,
    const Gdiplus::RectF& bounds, FLOAT radius, COLORREF color)
{
    Gdiplus::GraphicsPath path;
    if (!RoundedHdcAddPath(path, bounds, radius, true, true, true, true))
        return false;
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillPath(&brush, &path) == Gdiplus::Ok;
}

static bool FillScrollbarHoverCap(Gdiplus::Graphics& graphics, bool isVert,
    FLOAT fw, FLOAT fh, FLOAT scale, ScrollbarCapEdge cap, COLORREF color)
{
    D2D1_RECT_F rect = ScrollbarHoverStripRect(isVert, fw, fh, scale);

    // Extra inset on just the outer/rounded edge — pulls the cap in from
    // the control's true edge so the curve sits closer to the arrow glyph
    // instead of reaching all the way out. Doesn't touch the cross-width
    // (left/right for vertical caps, top/bottom for horizontal), so the
    // radius below is unaffected.
    FLOAT capInset = 1.f * scale;
    switch (cap) {
    case ScrollbarCapEdge::Top:    rect.top    += capInset; break;
    case ScrollbarCapEdge::Bottom: rect.bottom -= capInset; break;
    case ScrollbarCapEdge::Left:   rect.left   += capInset; break;
    case ScrollbarCapEdge::Right:  rect.right  -= capInset; break;
    }

    FLOAT r = isVert ? (rect.right - rect.left) / 2.f : (rect.bottom - rect.top) / 2.f;
    if (r <= 0.f) return false;

    const bool top = cap == ScrollbarCapEdge::Top;
    const bool bottom = cap == ScrollbarCapEdge::Bottom;
    const bool left = cap == ScrollbarCapEdge::Left;
    const bool right = cap == ScrollbarCapEdge::Right;
    Gdiplus::GraphicsPath path;
    if (!RoundedHdcAddPath(path, Gdiplus::RectF(
            rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top), r,
            top || left, top || right, bottom || right, bottom || left))
        return false;
    Gdiplus::SolidBrush brush(GdipColor(color));
    return brush.GetLastStatus() == Gdiplus::Ok &&
        graphics.FillPath(&brush, &path) == Gdiplus::Ok;
}

static bool PaintScrollbarArrowFallbackGdip(Gdiplus::Graphics& graphics,
    ScrollbarCapEdge edge, FLOAT cx, FLOAT cy, FLOAT scale,
    bool pressed, COLORREF color)
{
    const FLOAT pressScale = pressed ? 0.875f : 1.0f;
    const FLOAT halfW = 3.0f * scale * pressScale;
    const FLOAT halfH = 2.0f * scale * pressScale;
    Gdiplus::PointF points[3] = {};
    switch (edge) {
    case ScrollbarCapEdge::Top:
        points[0] = {cx - halfW, cy + halfH};
        points[1] = {cx, cy - halfH};
        points[2] = {cx + halfW, cy + halfH};
        break;
    case ScrollbarCapEdge::Bottom:
        points[0] = {cx - halfW, cy - halfH};
        points[1] = {cx, cy + halfH};
        points[2] = {cx + halfW, cy - halfH};
        break;
    case ScrollbarCapEdge::Left:
        points[0] = {cx + halfH, cy - halfW};
        points[1] = {cx - halfH, cy};
        points[2] = {cx + halfH, cy + halfW};
        break;
    case ScrollbarCapEdge::Right:
        points[0] = {cx - halfH, cy - halfW};
        points[1] = {cx + halfH, cy};
        points[2] = {cx - halfH, cy + halfW};
        break;
    }
    Gdiplus::Pen pen(GdipColor(color), std::max(1.0f, 1.35f * scale));
    if (pen.GetLastStatus() != Gdiplus::Ok)
        return false;
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    return graphics.DrawLines(&pen, points, ARRAYSIZE(points)) == Gdiplus::Ok;
}

static bool RoundedHdcEnsureGdipLocked()
{
    if (g_roundedHdcGdip.ready)
        return true;
    if (g_roundedHdcGdip.startupAttempted ||
        g_gdipUnloading.load(std::memory_order_acquire))
        return false;

    g_roundedHdcGdip.startupAttempted = true;
    Gdiplus::GdiplusStartupInput input;
    if (Gdiplus::GdiplusStartup(&g_roundedHdcGdip.token, &input, nullptr) !=
        Gdiplus::Ok) {
        g_roundedHdcGdip.token = 0;
        return false;
    }
    g_roundedHdcGdip.ready = true;
    return true;
}

static void RoundedHdcGdipShutdown()
{
    std::unique_lock<std::shared_mutex> lock(g_roundedHdcGdipMutex);
    if (g_roundedHdcGdip.token) {
        Gdiplus::GdiplusShutdown(g_roundedHdcGdip.token);
        g_roundedHdcGdip.token = 0;
    }
    g_roundedHdcGdip.ready = false;
    g_roundedHdcGdip.startupAttempted = false;
}

static bool RoundedHdcAddPath(Gdiplus::GraphicsPath& path,
    const Gdiplus::RectF& bounds, float radius,
    bool roundTopLeft = true, bool roundTopRight = true,
    bool roundBottomRight = true, bool roundBottomLeft = true)
{
    radius = std::min(radius, std::min(bounds.Width, bounds.Height) * 0.5f);
    if (radius <= 0.0f ||
        !(roundTopLeft || roundTopRight || roundBottomRight || roundBottomLeft)) {
        path.AddRectangle(bounds);
        return path.GetLastStatus() == Gdiplus::Ok;
    }

    const float left = bounds.X, top = bounds.Y;
    const float right = bounds.GetRight(), bottom = bounds.GetBottom();
    const float tl = roundTopLeft ? radius : 0.0f;
    const float tr = roundTopRight ? radius : 0.0f;
    const float br = roundBottomRight ? radius : 0.0f;
    const float bl = roundBottomLeft ? radius : 0.0f;

    path.AddLine(left + tl, top, right - tr, top);
    if (tr > 0.0f)
        path.AddArc(right - tr * 2, top, tr * 2, tr * 2, 270.0f, 90.0f);

    path.AddLine(right, top + tr, right, bottom - br);
    if (br > 0.0f)
        path.AddArc(right - br * 2, bottom - br * 2, br * 2, br * 2, 0.0f, 90.0f);

    path.AddLine(right - br, bottom, left + bl, bottom);
    if (bl > 0.0f)
        path.AddArc(left, bottom - bl * 2, bl * 2, bl * 2, 90.0f, 90.0f);

    path.AddLine(left, bottom - bl, left, top + tl);
    if (tl > 0.0f)
        path.AddArc(left, top, tl * 2, tl * 2, 180.0f, 90.0f);

    path.CloseFigure();
    return path.GetLastStatus() == Gdiplus::Ok;
}

static LONG NativeDrawTextWidth(HDC hdc, LPCWSTR text, int length)
{
    if (length <= 0)
        return 0;
    RECT rc = {};
    const auto drawText = DrawTextW_orig ? DrawTextW_orig : DrawTextW;
    if (!drawText(hdc, text, length, &rc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX))
        return LONG_MAX;
    return rc.right - rc.left;
}

namespace TaskManagerCharts {
// chartv owns these GpGraphics/brush/pen objects. Borrow through the flat API
// rather than constructing C++ wrappers that would destroy native objects.
using namespace Gdiplus;
using namespace Gdiplus::DllExports;
static std::atomic<bool> hooksReady{false};
struct Frame {
    void* graphics = nullptr;
    HWND hwnd = nullptr;
    Rect plot{};
    ARGB canvas = 0;
    bool hasCanvas = false;
    ARGB backdrop = 0;
    bool hasBackdrop = false;
    bool dark = false;
    REAL borderWidth = 0;
    ARGB borderColor = 0;
    ARGB maskCanvas = 0;
    UINT dpi = 96;
};
static thread_local Frame frames[16];
struct MaskState {
    HWND hwnd=nullptr;
    HANDLE cookie=nullptr;
    RECT client{};
    Rect plot{};
    UINT dpi=96;
    ARGB canvas=0,border=0;
    REAL stroke=0;
    bool ready=false;
};
static constexpr wchar_t kMaskCookie[]=L"TaskManagerModernizer.ChartMask";
static std::mutex maskMutex;
static MaskState masks[64];
static UINT_PTR nextCookie=0;
static unsigned nextMask=0;
static bool Enabled() {
    return g_settings.RoundedButtons &&
        hooksReady.load(std::memory_order_acquire) &&
        !g_lazyFeatureHooksUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}
// Only numeric snapshots survive a paint. The OS removes the cookie with
// the HWND, so a recycled handle cannot inherit another chart's geometry.
static void PublishMask(const Frame& frame,bool ready) {
    RECT client{};
    if (!Enabled() || !GetClientRect(frame.hwnd,&client)) return;
    std::lock_guard<std::mutex> lock(maskMutex);
    if (!Enabled()) return;
    MaskState* slot=nullptr;
    for (auto& mask:masks) if(mask.hwnd==frame.hwnd) {slot=&mask;break;}
    if (!slot) {
        for (auto& mask:masks) if(!mask.hwnd || GetPropW(mask.hwnd,kMaskCookie)!=mask.cookie) {
            slot=&mask;break;
        }
    }
    if (!slot) slot=&masks[nextMask++%ARRAYSIZE(masks)];
    if (slot->hwnd!=frame.hwnd || GetPropW(frame.hwnd,kMaskCookie)!=slot->cookie) {
        if (slot->hwnd && GetPropW(slot->hwnd,kMaskCookie)==slot->cookie)
            RemovePropW(slot->hwnd,kMaskCookie);
        *slot={};
        if (!++nextCookie) ++nextCookie;
        const HANDLE cookie=reinterpret_cast<HANDLE>(nextCookie);
        if (!SetPropW(frame.hwnd,kMaskCookie,cookie)) return;
        slot->cookie=cookie;
    }
    const HANDLE cookie=slot->cookie;
    *slot={frame.hwnd,cookie,client,frame.plot,frame.dpi,frame.maskCanvas,
        frame.borderColor,frame.borderWidth,ready};
}
void Remove(HWND hwnd) {
    std::lock_guard<std::mutex> lock(maskMutex);
    for (auto& mask:masks) if(mask.hwnd==hwnd) {
        if (GetPropW(hwnd,kMaskCookie)==mask.cookie) RemovePropW(hwnd,kMaskCookie);
        mask={};
    }
}
static bool ReadMask(HWND hwnd,MaskState* result) {
    RECT client{};
    if (!Enabled() || !GetClientRect(hwnd,&client)) return false;
    std::lock_guard<std::mutex> lock(maskMutex);
    for (const auto& mask:masks) if(mask.hwnd==hwnd) {
        if (!mask.ready || GetPropW(hwnd,kMaskCookie)!=mask.cookie ||
            !EqualRect(&client,&mask.client) || GetDpiForWindow(hwnd)!=mask.dpi)
            return false;
        *result=mask;
        return true;
    }
    return false;
}
static Frame* Find(void* graphics) {
    if (!Enabled()) return nullptr;
    for (auto& frame : frames) if (frame.graphics == graphics && graphics) return &frame;
    return nullptr;
}
static void Forget(void* graphics) {
    for (auto& frame : frames) if (frame.graphics == graphics) frame = {};
}
static void Bind(void* graphics, HWND hwnd) {
    Forget(graphics);
    if (!graphics || !hwnd) return;
    for (auto& frame : frames) if (!frame.graphics) {
        frame.graphics = graphics; frame.hwnd = hwnd;
        frame.dpi = GetDpiForWindow(hwnd);
        if (!frame.dpi) frame.dpi = USER_DEFAULT_SCREEN_DPI;
        HWND parent=GetParent(hwnd);
        if (IsClassName(parent,L"DirectUIHWND") || IsClassName(parent,L"CtrlNotifySink")) {
            const bool dark=IsHwndDarkMode(parent);
            const COLORREF color=dark?ExplorerDarkColor:GetSysColor(COLOR_WINDOW);
            frame.backdrop=0xFF000000u | (GetRValue(color)<<16) | (GetGValue(color)<<8) | GetBValue(color);
            frame.hasBackdrop=true;
        }
        return;
    }
}
static GpPath* RoundedPath(const Rect& rect, UINT dpi) {
    if (rect.Width <= 1 || rect.Height <= 1) return nullptr;
    const float radius = (std::min)({WinUI::OverlayCornerRadius * dpi / 96.f,
        rect.Width*.5f,rect.Height*.5f});
    GpPath* path = nullptr;
    if (GdipCreatePath(FillModeWinding,&path)!=Ok) return nullptr;
    const float d=radius*2, x=static_cast<float>(rect.X), y=static_cast<float>(rect.Y);
    const float right=x+rect.Width, bottom=y+rect.Height;
    if (GdipAddPathArc(path,x,y,d,d,180,90)!=Ok ||
        GdipAddPathArc(path,right-d,y,d,d,270,90)!=Ok ||
        GdipAddPathArc(path,right-d,bottom-d,d,d,0,90)!=Ok ||
        GdipAddPathArc(path,x,bottom-d,d,d,90,90)!=Ok || GdipClosePathFigure(path)!=Ok) {
        GdipDeletePath(path); return nullptr;
    }
    return path;
}
static bool MaskGeometry(const MaskState& mask,RectF* visual,float* radius,float* pad) {
    if (!mask.ready || mask.plot.Width<8 || mask.plot.Height<8 ||
        !std::isfinite(mask.stroke) || mask.stroke<=0 || mask.stroke>16.f ||
        mask.plot.X<0 || mask.plot.Y<0 ||
        static_cast<LONGLONG>(mask.plot.X)+mask.plot.Width>mask.client.right ||
        static_cast<LONGLONG>(mask.plot.Y)+mask.plot.Height>mask.client.bottom) return false;
    const float inset=(std::max)(1.f,std::ceil(mask.stroke));
    *visual=RectF(mask.plot.X+inset,mask.plot.Y+inset,
        mask.plot.Width+1.f-inset*2,mask.plot.Height+1.f-inset*2);
    if (visual->Width<=mask.stroke || visual->Height<=mask.stroke) return false;
    *radius=(std::min)({WinUI::OverlayCornerRadius*mask.dpi/96.f,visual->Width*.5f,visual->Height*.5f});
    *pad=std::ceil(mask.stroke*.5f)+1.f;
    return true;
}

// chartv's native history and its opaque plot remain untouched. Only the
// final captured frame replaces the old rectangular surround with the same
// premultiplied pane pixels as DirectUI. Coverage also preserves smooth
// corners when the native GDI+ mask was flattened against an opaque canvas.
static void CompositePlot(DWORD* pixels,int width,int height,const MaskState& mask,POINT offset,DWORD pane) {
    RectF visual;float radius=0,pad=0;
    if (!pixels || width<=0 || height<=0 || !MaskGeometry(mask,&visual,&radius,&pad)) return;
    const float left=visual.X,top=visual.Y,right=left+visual.Width,bottom=top+visual.Height;
    const int ox=static_cast<int>(offset.x),oy=static_cast<int>(offset.y);
    const int x0=(std::max)({0,static_cast<int>(mask.client.left),static_cast<int>(std::floor(mask.plot.X-pad)),-ox});
    const int y0=(std::max)({0,static_cast<int>(mask.client.top),static_cast<int>(std::floor(mask.plot.Y-pad)),-oy});
    const int x1=(std::min)({static_cast<int>(mask.client.right),static_cast<int>(std::ceil(mask.plot.X+mask.plot.Width+1.f+pad)),width-ox});
    const int y1=(std::min)({static_cast<int>(mask.client.bottom),static_cast<int>(std::ceil(mask.plot.Y+mask.plot.Height+1.f+pad)),height-oy});
    const auto paint=[&](int x,int y) {
        unsigned coverage=0;
        if (x+1>left && x<right && y+1>top && y<bottom) {
            if (x>=left && x+1<=right && y>=top && y+1<=bottom &&
                ((x>=left+radius && x+1<=right-radius) || (y>=top+radius && y+1<=bottom-radius)))
                return;
            for (int sy=0;sy<8;++sy) for (int sx=0;sx<8;++sx) {
                const float px=x+(sx+.5f)/8.f,py=y+(sy+.5f)/8.f;
                if (px<left || px>=right || py<top || py>=bottom) continue;
                const float dx=px-std::clamp(px,left+radius,right-radius);
                const float dy=py-std::clamp(py,top+radius,bottom-radius);
                coverage+=dx*dx+dy*dy<=radius*radius;
            }
        }
        DWORD& target=pixels[static_cast<size_t>(y+offset.y)*width+x+offset.x];
        if (coverage==64) return;
        if (!coverage) {target=pane;return;}
        DWORD result=0;
        for (int shift : {0,8,16,24}) {
            const unsigned channel=(((target>>shift)&255)*coverage+((pane>>shift)&255)*(64-coverage)+32)/64;
            result|=channel<<shift;
        }
        target=result;
    };
    for (int y=y0;y<y1;++y) {
        if (y<top || y+1>bottom) {
            for (int x=x0;x<x1;++x) paint(x,y);
        } else {
            // Skip the interior, including chart history, grid, and series.
            const bool middle=y>=top+radius && y+1<=bottom-radius;
            const int safeLeft=static_cast<int>(std::ceil(middle?left:left+radius));
            const int safeRight=static_cast<int>(std::floor(middle?right:right-radius));
            for (int x=x0;x<(std::min)(x1,safeLeft);++x) paint(x,y);
            for (int x=(std::max)({x0,safeLeft,safeRight});x<x1;++x) paint(x,y);
        }
    }
}

void CompositeMasks(HWND content,DWORD* pixels,int width,int height,bool dark) {
    if (!Enabled() || !TaskManagerMica::Enabled()) return;
    std::array<MaskState,ARRAYSIZE(masks)> snapshot;
    {
        std::lock_guard lock(maskMutex);
        std::copy(std::begin(masks),std::end(masks),snapshot.begin());
    }
    for (const auto& mask:snapshot) {
        if (!mask.hwnd || !mask.ready || !IsChild(content,mask.hwnd) || !IsWindowVisible(mask.hwnd)) continue;
        MaskState current;
        if (!ReadMask(mask.hwnd,&current) || current.cookie!=mask.cookie) continue;
        POINT offset{};
        SetLastError(0);
        if (!MapWindowPoints(mask.hwnd,content,&offset,1) && GetLastError()) continue;
        CompositePlot(pixels,width,height,current,offset,TaskManagerPerformanceCard::CoversPoint(offset.x,offset.y)
            ? TaskManagerPerformanceCard::CardPixel(dark) : TaskManagerMica::PanePixel(dark));
    }
}

static bool ApplyMask(HDC dc,const MaskState& mask,LPCRECT dirty) {
    RectF visual;float radius=0,pad=0;
    if (!dc || !MaskGeometry(mask,&visual,&radius,&pad)) return false;
    // GdipDrawRectangleI's far edge is inclusive; the mask uses pixel cells.
    const float half=mask.stroke*.5f;
    std::lock_guard<std::mutex> lock(g_focusRectGdipMutex);
    if (!FocusRectEnsureGdipLocked()) return false;
    GraphicsPath outside(FillModeAlternate),outline;
    outside.AddRectangle(RectF(mask.plot.X-pad,mask.plot.Y-pad,
        mask.plot.Width+1.f+pad*2,mask.plot.Height+1.f+pad*2));
    FocusRectAddRoundedPath(outside,visual,radius);
    FocusRectAddRoundedPath(outline,
        RectF(visual.X+half,visual.Y+half,visual.Width-mask.stroke,visual.Height-mask.stroke),
        (std::max)(.5f,radius-half));
    SolidBrush canvas(Color(mask.canvas|0xFF000000u));
    Pen border(Color(mask.border),mask.stroke);
    if (outside.GetLastStatus()!=Ok || outline.GetLastStatus()!=Ok ||
        canvas.GetLastStatus()!=Ok || border.GetLastStatus()!=Ok) return false;
    const int saved=SaveDC(dc);
    if (!saved) return false;
    IntersectClipRect(dc,mask.client.left,mask.client.top,mask.client.right,mask.client.bottom);
    if (dirty) IntersectClipRect(dc,dirty->left,dirty->top,dirty->right,dirty->bottom);
    bool painted=false;
    {
        Graphics graphics(dc);
        // This is the destination after chartv has copied its native buffer.
        // Never mask the reusable history bitmap: its corners move on scroll.
        painted=graphics.GetLastStatus()==Ok &&
            graphics.SetSmoothingMode(SmoothingModeAntiAlias8x8)==Ok &&
            graphics.SetPixelOffsetMode(PixelOffsetModeHalf)==Ok &&
            graphics.FillPath(&canvas,&outside)==Ok && graphics.DrawPath(&border,&outline)==Ok;
    }
    RestoreDC(dc,saved);
    return painted;
}
void EndPaint(HWND hwnd,const PAINTSTRUCT* paint) {
    if (!Enabled() || (hwnd!=t_taskManagerChartPaint && !GetPropW(hwnd,kMaskCookie))) return;
    MaskState mask;
    if (!paint || !paint->hdc || !ReadMask(hwnd,&mask)) return;
    ApplyMask(paint->hdc,mask,&paint->rcPaint);
}
class PaintState {
    GpGraphics* graphics_;
    GraphicsState state_{};
    bool saved_ = false;
public:
    PaintState(void* graphics,GpPath* clip,bool antialias) : graphics_(static_cast<GpGraphics*>(graphics)) {
        saved_ = GdipSaveGraphics(graphics_,&state_)==Ok;
        if (saved_ && ((clip && GdipSetClipPath(graphics_,clip,CombineModeIntersect)!=Ok) ||
            (antialias && GdipSetSmoothingMode(graphics_,SmoothingModeAntiAlias)!=Ok))) {
            GdipRestoreGraphics(graphics_,state_); saved_=false;
        }
    }
    explicit operator bool() const { return saved_; }
    ~PaintState() { if(saved_) GdipRestoreGraphics(graphics_,state_); }
};
using CreateGraphicsFn=int(WINAPI*)(HDC,void**);
using DeleteGraphicsFn=int(WINAPI*)(void*);
static CreateGraphicsFn createOriginal=nullptr;
static DeleteGraphicsFn deleteOriginal=nullptr;
static int WINAPI CreateGraphicsHook(HDC dc,void** graphics) {
    const int result=createOriginal(dc,graphics);
    if (result || !graphics || !Enabled()) return result;
    // Other mods hook this export too, so chartv may be a frame further up.
    if (t_taskManagerChartPaint && CalledFromModule(GetModuleHandleW(L"chartv.dll")))
        Bind(*graphics,t_taskManagerChartPaint);
    return result;
}
static int WINAPI DeleteGraphicsHook(void* graphics) {
    Forget(graphics);
    return deleteOriginal(graphics);
}
using RectFn=int(WINAPI*)(void*,void*,int,int,int,int);
using PolygonFn=int(WINAPI*)(void*,void*,const POINT*,int,int);
static bool DarkBackground(ARGB color) {
    const unsigned luminance=((color>>16)&255)*299+((color>>8)&255)*587+(color&255)*114;
    return luminance<128000;
}
static ARGB CornerColor(const Frame& frame,ARGB background,bool first) {
    ARGB color=first?frame.backdrop:frame.canvas;
    // The native chart can be dark while the HWND theme cache still says
    // light. Never expose that cached white behind a dark rounded plot.
    if (DarkBackground(background) && !DarkBackground(color))
        color=frame.hasBackdrop && DarkBackground(frame.backdrop)?frame.backdrop:background;
    return color;
}
static bool FillRectangle(void* graphics,void* brush,int x,int y,int width,int height,
    RectFn original,int* result) {
    auto* frame=Find(graphics);
    if (!frame || width<8 || height<8) return false;
    RECT client{};
    if (!GetClientRect(frame->hwnd,&client) || width<(client.right-client.left)/2 ||
        height<(client.bottom-client.top)/2) return false;
    BrushType type;
    ARGB color=0;
    if (GdipGetBrushType(static_cast<GpBrush*>(brush),&type)!=Ok || type!=BrushTypeSolidColor ||
        GdipGetSolidFillColor(static_cast<GpSolidFill*>(brush),&color)!=Ok) return false;
    // Task Manager gives dark plots #191919, not from its theme; they take
    // WinUI's solid base, #202020, like the rest of the page.
    GpSolidFill* solid=nullptr;
    if (color==(0xFF000000u|ExplorerDarkColor)) {
        const COLORREF base=WinUI::SolidBackgroundFillColorBase(true).rgb;
        color=0xFF000000u|(GetRValue(base)<<16)|(GetGValue(base)<<8)|GetBValue(base);
        if (GdipCreateSolidFill(color,&solid)!=Ok) return false;
        brush=solid;
    }
    const struct SolidGuard {GpSolidFill* fill; ~SolidGuard(){if (fill) GdipDeleteBrush(fill);}} guard{solid};
    const Rect rect{x,y,width,height};
    GpPath* path=RoundedPath(rect,frame->dpi);
    if (!path) return false;
    PaintState state(graphics,nullptr,false);
    if (!state) {GdipDeletePath(path); return false;}
    if (GdipSetSmoothingMode(static_cast<GpGraphics*>(graphics),SmoothingModeNone)!=Ok) {
        GdipDeletePath(path);return false;
    }
    const bool first=!frame->hasCanvas;
    if (first && !frame->hasBackdrop) {
        *result=original(graphics,brush,x,y,width,height);
    } else {
        GpSolidFill* canvas=nullptr;
        const ARGB clear=CornerColor(*frame,color,first);
        if (GdipCreateSolidFill(clear|0xFF000000u,&canvas)!=Ok) {GdipDeletePath(path); return false;}
        *result=original(graphics,canvas,x,y,width,height);
        GdipDeleteBrush(canvas);
        if (!*result) {
            *result=GdipSetSmoothingMode(static_cast<GpGraphics*>(graphics),SmoothingModeAntiAlias);
            if (!*result) *result=GdipFillPath(static_cast<GpGraphics*>(graphics),static_cast<GpBrush*>(brush),path);
        }
    }
    GdipDeletePath(path);
    if (!*result) {
        if (first) {frame->canvas=color;frame->hasCanvas=true;}
        frame->dark=DarkBackground(color);
        frame->borderWidth=0;
        frame->borderColor=0;
        frame->maskCanvas=(first && !frame->hasBackdrop?color:CornerColor(*frame,color,first))|0xFF000000u;
        frame->plot=rect;
        PublishMask(*frame,false);
    }
    return true;
}
static bool DrawRectangle(void* graphics,void* pen,int x,int y,int width,int height,RectFn original,int* result) {
    auto* frame=Find(graphics);
    if (!frame || !frame->hasCanvas) return false;
    if (frame->plot.X!=x || frame->plot.Y!=y || frame->plot.Width!=width || frame->plot.Height!=height)
        return false;
    *result=original(graphics,pen,x,y,width,height);
    REAL stroke=0;Unit unit=UnitWorld;
    const Status widthStatus=GdipGetPenWidth(static_cast<GpPen*>(pen),&stroke);
    const Status unitStatus=GdipGetPenUnit(static_cast<GpPen*>(pen),&unit);
    const bool accepted=*result==Ok && widthStatus==Ok && unitStatus==Ok &&
        (unit==UnitPixel || unit==UnitWorld) && std::isfinite(stroke) && stroke>=0 && stroke<=16.f;
    // ControlStrokeColorDefault, alpha and all: CardStrokeColorDefault
    // vanishes in dark mode, where the plot and the page share one shade.
    const WinUI::Color strokeColor=WinUI::ControlStrokeColorDefault(frame->dark);
    frame->borderColor=(static_cast<ARGB>(strokeColor.alpha)<<24) |
        (GetRValue(strokeColor.rgb)<<16) | (GetGValue(strokeColor.rgb)<<8) | GetBValue(strokeColor.rgb);
    // A zero-width GDI+ pen is a valid one-device-pixel hairline.
    frame->borderWidth=accepted?(stroke==0?1.f:stroke):0.f;
    PublishMask(*frame,accepted);
    return true;
}
static bool FillPolygon(void* graphics,void* brush,const POINT* points,int count,int mode,
    PolygonFn original,int* result) {
    auto* frame=Find(graphics);
    if (!frame || !frame->hasCanvas || !points || count<4 || count>65536) return false;
    LONG minX=points[0].x,maxX=minX,top=points[0].y,bottom=top;
    for(int i=1;i<count;++i) {minX=(std::min)(minX,points[i].x);
        maxX=(std::max)(maxX,points[i].x); top=(std::min)(top,points[i].y);
        bottom=(std::max)(bottom,points[i].y);}
    bool leftBase=false,rightBase=false;
    for(int i=0;i<count;++i) if(points[i].y==bottom) {
        leftBase|=points[i].x==minX; rightBase|=points[i].x==maxX;
    }
    if (!leftBase || !rightBase || maxX<=minX || bottom<=frame->plot.Y) return false;
    BrushType type;
    ARGB color=0;
    if (GdipGetBrushType(static_cast<GpBrush*>(brush),&type)!=Ok || type!=BrushTypeSolidColor ||
        GdipGetSolidFillColor(static_cast<GpSolidFill*>(brush),&color)!=Ok) return false;
    GpLineGradient* gradient=nullptr;
    top=(std::max)(top,static_cast<LONG>(frame->plot.Y));
    const LONGLONG end=(std::min)(static_cast<LONGLONG>(bottom),
        static_cast<LONGLONG>(frame->plot.Y)+frame->plot.Height);
    if (end<=top) return false;
    const unsigned nativeAlpha=color>>24;
    const unsigned alpha=frame->dark && nativeAlpha?(std::max)(nativeAlpha,180u):nativeAlpha;
    const ARGB start=(color&0xFFFFFF)|(alpha<<24);
    // Normalize to the actual series height: low utilization must not land
    // entirely in the almost-transparent tail of a full-height gradient.
    const RectF bounds(static_cast<REAL>(frame->plot.X),static_cast<REAL>(top),
        static_cast<REAL>(frame->plot.Width),static_cast<REAL>(end-top));
    if (GdipCreateLineBrushFromRect(&bounds,start,color&0xFFFFFF,LinearGradientModeVertical,
        WrapModeTileFlipY,&gradient)!=Ok) return false;
    GpPath* clip=RoundedPath(frame->plot,frame->dpi);
    if (!clip) {GdipDeleteBrush(gradient);return false;}
    {
        PaintState state(graphics,clip,false);
        if (!state) {GdipDeletePath(clip);GdipDeleteBrush(gradient);return false;}
        *result=original(graphics,gradient,points,count,mode);
    }
    GdipDeletePath(clip); GdipDeleteBrush(gradient);
    return true;
}
} // namespace TaskManagerCharts

static bool ExtTextOutTextBounds(HDC hdc, int x, int y, UINT options,
    LPCWSTR text, UINT count, const INT* dx, RECT* bounds, bool padded = true)
{
    RECT clip = {};
    const int clipKind = GetClipBox(hdc, &clip);
    if (clipKind == ERROR || clipKind == NULLREGION || !text || !count)
        return false;

    LOGFONTW font = {};
    TEXTMETRICW metrics = {};
    if ((options & ETO_PDY) || GetMapMode(hdc) != MM_TEXT ||
        GetGraphicsMode(hdc) == GM_ADVANCED ||
        (GetLayout(hdc) & LAYOUT_RTL) ||
        !GetObjectW(GetCurrentObject(hdc, OBJ_FONT), sizeof(font), &font) ||
        font.lfEscapement != 0 || !GetTextMetricsW(hdc, &metrics)) {
        *bounds = clip;
        return true;
    }

    LONG advance = 0;
    if (dx) {
        for (UINT i = 0; i < count; ++i) {
            if (dx[i] < 0) {
                *bounds = clip;
                return true;
            }
            advance += dx[i];
        }
    } else {
        SIZE size = {};
        const BOOL measured = (options & ETO_GLYPH_INDEX)
            ? GetTextExtentPointI(hdc, const_cast<LPWORD>(
                  reinterpret_cast<const WORD*>(text)), count, &size)
            : GetTextExtentPoint32W(hdc, text, count, &size);
        if (!measured)
            return false;
        advance = size.cx;
    }

    const UINT align = GetTextAlign(hdc);
    if (align & TA_UPDATECP) {
        POINT current = {};
        if (GetCurrentPositionEx(hdc, &current)) {
            x = current.x;
            y = current.y;
        }
    }
    LONG left = x;
    if ((align & TA_CENTER) == TA_CENTER)
        left = x - advance / 2;
    else if (align & TA_RIGHT)
        left = x - advance;
    LONG top = y;
    if ((align & TA_BASELINE) == TA_BASELINE)
        top = y - metrics.tmAscent;
    else if (align & TA_BOTTOM)
        top = y - metrics.tmHeight;

    // Italic and ClearType glyphs reach past the advance, accents past the
    // cell.
    const LONG padX = padded ? metrics.tmAveCharWidth + metrics.tmOverhang : 0;
    const LONG padY = padded ? metrics.tmHeight / 2 : 0;
    const RECT textBounds = {
        left - padX, top - padY,
        left + advance + padX, top + metrics.tmHeight + padY };
    return IntersectRect(bounds, &textBounds, &clip) != FALSE;
}

static bool TaskManagerNavigationBorderActive(void* element);
static bool PaintTaskManagerFocus(void* element, HDC hdc, LPCRECT rect, LPCRECT clip,
    LPCRECT thickness = nullptr);
static int BeginTaskManagerFocusBackgroundClip(void* element, HDC hdc, LPCRECT rect);
struct TaskManagerBorderPaint {
    void* element;
    RECT rect;
    int mode;
    RECT thickness{};
    bool hasThickness = false;
};
static thread_local TaskManagerBorderPaint* t_taskManagerBorderPaint = nullptr;
class TaskManagerDeferredFocus;
static thread_local TaskManagerDeferredFocus* t_taskManagerDeferredFocus = nullptr;
// PaintBorder precedes PaintBackground. Keep its layout pass, but paint the
// focus after the element's native contents; retain native ink for fallback.
class TaskManagerDeferredFocus {
    struct Ink { unsigned long color; int left,top,right,bottom; bool alpha; };
    void* element_;
    HDC dc_;
    TaskManagerDeferredFocus* previous_;
    RECT rect_{};
    RECT thickness_{};
    bool hasThickness_ = false;
    HRGN clip_ = nullptr;
    POINT viewport_{}, window_{};
    int clipKind_ = -1;
    unsigned count_ = 0;
    bool disabled_ = false, overflow_ = false, finished_ = false, painted_ = false;
    Ink ink_[16];
public:
    TaskManagerDeferredFocus(void* element,HDC dc,bool enabled)
        : element_(element),dc_(dc),previous_(t_taskManagerDeferredFocus) {
        t_taskManagerDeferredFocus = enabled ? this : nullptr;
    }
    bool Record(void* element,HDC dc,const RECT& rect,unsigned long color,
        int left,int top,int right,int bottom,bool alpha,LPCRECT thickness) {
        if (finished_ || disabled_ || element!=element_ || !dc || dc!=dc_) return false;
        if (!count_) {
            clip_ = CreateRectRgn(0,0,0,0);
            clipKind_ = clip_ ? GetClipRgn(dc_,clip_) : -1;
            if (!clip_ || clipKind_<0 || GetMapMode(dc_)!=MM_TEXT) {
                disabled_ = true;
                return false;
            }
            GetViewportOrgEx(dc_,&viewport_); GetWindowOrgEx(dc_,&window_);
            rect_ = rect;
            if (thickness) { thickness_ = *thickness; hasThickness_ = true; }
        }
        if (count_==ARRAYSIZE(ink_)) { overflow_=true; return false; }
        ink_[count_++] = {color,left,top,right,bottom,alpha};
        return true;
    }
    void Finish() {
        if (finished_) return;
        finished_ = true;
        if (!count_) return;
        const int saved = SaveDC(dc_);
        if (saved) {
            SetViewportOrgEx(dc_,viewport_.x,viewport_.y,nullptr);
            SetWindowOrgEx(dc_,window_.x,window_.y,nullptr);
            SelectClipRgn(dc_,clipKind_==1?clip_:nullptr);
            painted_ = !overflow_ && PaintTaskManagerFocus(element_,dc_,&rect_,nullptr,
                hasThickness_?&thickness_:nullptr);
        }
        if (!painted_) {
            for (unsigned i=0;i<count_;++i) {
                const auto& ink=ink_[i];
                DuiElement_Fill_orig(element_,dc_,ink.color,ink.left,ink.top,ink.right,ink.bottom,ink.alpha);
            }
        }
        if (saved) RestoreDC(dc_,saved);
    }
    ~TaskManagerDeferredFocus() {
        Finish();
        if (clip_) DeleteObject(clip_);
        t_taskManagerDeferredFocus = previous_;
    }
    TaskManagerDeferredFocus(const TaskManagerDeferredFocus&) = delete;
    TaskManagerDeferredFocus& operator=(const TaskManagerDeferredFocus&) = delete;
};
class TaskManagerBorderScope {
    TaskManagerBorderPaint state_;
    TaskManagerBorderPaint* previous_;
public:
    TaskManagerBorderScope(void* element, LPCRECT rect, bool active,LPCRECT thickness=nullptr)
        : state_{element,rect?*rect:RECT{},g_settings.ModernFocusRect},
          previous_(t_taskManagerBorderPaint) {
        if (thickness) { state_.thickness = *thickness; state_.hasThickness = true; }
        const bool hasInk = !thickness || thickness->left>0 || thickness->top>0 ||
            thickness->right>0 || thickness->bottom>0;
        t_taskManagerBorderPaint = active && rect && hasInk ? &state_ : nullptr;
    }
    ~TaskManagerBorderScope() { t_taskManagerBorderPaint = previous_; }
    TaskManagerBorderScope(const TaskManagerBorderScope&) = delete;
    TaskManagerBorderScope& operator=(const TaskManagerBorderScope&) = delete;
};

namespace TaskManagerMemoryChart {
static bool IsHolder(void* element);
class Border;
static thread_local Border* borderPaint = nullptr;
class Border {
    struct Ink { unsigned long color; RECT rect; bool alpha; };
    void* element_;
    HDC dc_;
    RECT outer_{}, *inner_;
    Ink ink_[16]{};
    unsigned count_ = 0;
    bool active_;
    Border* previous_;
    void Replay();
    bool Paint();
public:
    Border(void* element,HDC dc,LPRECT rect,LPCRECT thickness)
        : element_(element),dc_(dc),outer_(rect?*rect:RECT{}),inner_(rect),
          active_(rect && thickness && dc && IsHolder(element)),previous_(borderPaint) {
        if (active_) borderPaint=this;
    }
    bool Record(void* element,unsigned long color,const RECT& rect,bool alpha) {
        if (!active_ || element!=element_) return false;
        if (count_==ARRAYSIZE(ink_)) {Replay();active_=false;return false;}
        ink_[count_++]={color,rect,alpha};return true;
    }
    ~Border() {
        borderPaint=previous_;
        if (active_ && count_ && !Paint()) Replay();
    }
    Border(const Border&)=delete;
    Border& operator=(const Border&)=delete;
};
} // namespace TaskManagerMemoryChart

namespace ShellCheckAnim {
struct GmaAction {
    DWORD cbSize;
    float flDelay;
    float flDuration;
    float flPeriod;
    int cRepeat;
    DWORD dwPause;
    void (WINAPI* pfnProc)(void*);
    void* pvData;
};
static_assert(sizeof(GmaAction) == (sizeof(void*) == 8 ? 0x28 : 0x20));
// GMA_ACTIONINFO: pvData follows the action handle; fFinished sits at
// 0x20 (x64) / 0x18 (x86).
constexpr size_t kInfoDataOffset = sizeof(void*);
constexpr size_t kInfoFinishedOffset = sizeof(void*) == 8 ? 0x20 : 0x18;
constexpr DWORD kFramePauseMs = 8;

// Reveals starting within this window share one action and its frames, so a
// multiple selection repaints its items in one pass per frame. Each item
// keeps its own start time; the action outlives the window by one duration.
constexpr DWORD kJoinWindowMs = 100;
constexpr int kGroupMembers = 32;

using CreateActionFn = HANDLE(WINAPI*)(const GmaAction*);
using InvalidateGadgetFn = BOOL(WINAPI*)(HANDLE);
using GetDisplayNodeFn = HANDLE(DUI_STDCALL*)(void*);

enum : int { kFree = 0, kReserved = 1, kBusy = 2 };

struct Member {
    void* item = nullptr;
    void* checkbox = nullptr;
    HANDLE node = nullptr;
    LONGLONG start = 0;
    float progress = 0.f;
    bool done = false;
};

struct Slot {
    std::atomic<int> state{kFree};
    std::atomic<DWORD> ownerThread{0};
    // A SYNCHRONIZE handle, so a reused thread ID can't pass for the owner.
    // Closed under ownerLock.
    HANDLE ownerHandle = nullptr;
    // Owner thread only: the paint, the action callback and OnDestroy all run
    // on the thread that owns the items.
    bool oneShot = false;
    bool fired = false;
    // Selection indicators of compact rows, grouped apart from checkmarks.
    bool selection = false;
    float memberTicks = 0.f;
    LONGLONG start = 0;
    int count = 0;
    Member members[kGroupMembers];
};

static std::once_flag resolveOnce;
static CreateActionFn createAction = nullptr;
static InvalidateGadgetFn invalidateGadget = nullptr;
static GetDisplayNodeFn getDisplayNode = nullptr;
static float durationTicks = 0.f;
static LONGLONG joinTicks = 0;
static Slot slots[16];
static std::atomic<int> busySlots{0};
static std::atomic<bool> stopping{false};
// Serializes closing a slot's owner handle with the threads that wait on it.
static SRWLOCK ownerLock = SRWLOCK_INIT;
// Last painted state per checkbox element: the reveal starts only on a real
// unchecked-to-checked change. Entries are dropped with their element. A
// hidden checkbox paints nothing, so its item's paints reset the state.
static thread_local void* t_stateKeys[64];
static thread_local void* t_stateItems[64];

static thread_local unsigned t_stateNext = 0;
static thread_local void* t_lastRepaintItem = nullptr;


static LONGLONG Now()
{
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return now.QuadPart;
}

static bool Resolve()
{
    std::call_once(resolveOnce, [] {
        LARGE_INTEGER frequency = {};
        if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0)
            return;
        durationTicks = static_cast<float>(frequency.QuadPart) * kCheckAnimDuration / 1000.f;
        joinTicks = frequency.QuadPart * kJoinWindowMs / 1000;
        if (HMODULE duser = GetModuleHandleW(L"duser.dll")) {
            createAction = reinterpret_cast<CreateActionFn>(
                GetProcAddress(duser, "CreateAction"));
            invalidateGadget = reinterpret_cast<InvalidateGadgetFn>(
                GetProcAddress(duser, "InvalidateGadget"));
        }
        if (HMODULE dui = GetModuleHandleW(L"dui70.dll")) {
            getDisplayNode = reinterpret_cast<GetDisplayNodeFn>(DuiExport(dui,
                "?GetDisplayNode@Element@DirectUI@@QEAAPEAUHGADGET__@@XZ",
                "?GetDisplayNode@Element@DirectUI@@QAEPAUHGADGET__@@XZ"));
        }
    });
    return createAction && invalidateGadget && getDisplayNode && durationTicks > 0.f;
}

static bool Enabled()
{
    return g_settings.RoundedButtons &&
        !stopping.load(std::memory_order_acquire) &&
        g_duiElementLifetimeLive.load(std::memory_order_acquire) &&
        g_duserDeleteHandleLive.load(std::memory_order_acquire) &&
        DuiElement_GetParent_orig && Resolve();
}

// ownerLock held exclusively.
static void ReleaseLocked(Slot& slot)
{
    if (slot.ownerHandle)
        CloseHandle(slot.ownerHandle);
    slot.ownerHandle = nullptr;
    slot.count = 0;
    slot.ownerThread.store(0, std::memory_order_relaxed);
    slot.state.store(kFree, std::memory_order_seq_cst);
    busySlots.fetch_sub(1, std::memory_order_acq_rel);
}

// The caller holds the slot as kReserved.
static void Release(Slot& slot)
{
    AcquireSRWLockExclusive(&ownerLock);
    ReleaseLocked(slot);
    ReleaseSRWLockExclusive(&ownerLock);
}

// ownerLock held exclusively. A slot whose thread exited gets no more
// callbacks.
static bool ReleaseIfOwnerExited(Slot& slot)
{
    if (slot.state.load(std::memory_order_acquire) != kBusy ||
        WaitForSingleObject(slot.ownerHandle, 0) != WAIT_OBJECT_0)
        return false;
    int expected = kBusy;
    if (!slot.state.compare_exchange_strong(expected, kReserved,
            std::memory_order_seq_cst))
        return false;
    ReleaseLocked(slot);
    return true;
}

static bool ReclaimDeadOwners()
{
    bool reclaimed = false;
    AcquireSRWLockExclusive(&ownerLock);
    for (Slot& slot : slots)
        reclaimed = ReleaseIfOwnerExited(slot) || reclaimed;
    ReleaseSRWLockExclusive(&ownerLock);
    return reclaimed;
}

// Reserves a slot for the calling thread, which becomes its owner.
static Slot* Acquire()
{
    for (int pass = 0; pass < 2; ++pass) {
        for (Slot& slot : slots) {
            int expected = kFree;
            if (!slot.state.compare_exchange_strong(expected, kReserved,
                    std::memory_order_seq_cst))
                continue;
            busySlots.fetch_add(1, std::memory_order_acq_rel);
            // BeforeUninit raises stopping before it scans the slots: either
            // it sees this reservation and waits, or this sees stopping.
            slot.ownerHandle = stopping.load(std::memory_order_seq_cst)
                ? nullptr : OpenThread(SYNCHRONIZE, FALSE, GetCurrentThreadId());
            if (!slot.ownerHandle) {
                Release(slot);
                return nullptr;
            }
            slot.ownerThread.store(GetCurrentThreadId(), std::memory_order_relaxed);
            return &slot;
        }
        if (pass == 0 && !ReclaimDeadOwners())
            break;
    }
    return nullptr;
}

// DirectUser drops a destroyed context's actions without a final callback
// (MotionSC::xwPreDestroyNL), and dui70's last UnInitThread destroys the
// context through DeleteHandle with the thread still running. Without a
// context, CreateAction fails before reading its argument.
static void OnDUserHandleDeleted()
{
    if (!busySlots.load(std::memory_order_acquire))
        return;
    const DWORD self = GetCurrentThreadId();
    bool owned = false;
    for (Slot& slot : slots) {
        owned = owned || (slot.state.load(std::memory_order_acquire) == kBusy &&
            slot.ownerThread.load(std::memory_order_relaxed) == self);
    }
    if (!owned)
        return;
    const DWORD lastError = GetLastError();
    SetLastError(ERROR_SUCCESS);
    createAction(nullptr);
    constexpr DWORD kNoContext = 0x80040014;  // DU_E_NOCONTEXT
    const bool contextGone = GetLastError() == kNoContext;
    SetLastError(lastError);
    if (!contextGone)
        return;
    for (Slot& slot : slots) {
        int expected = kBusy;
        if (slot.ownerThread.load(std::memory_order_relaxed) == self &&
            slot.state.compare_exchange_strong(expected, kReserved,
                std::memory_order_seq_cst))
            Release(slot);
    }
}

static void WINAPI ActionProc(void* info)
{
    BYTE* bytes = static_cast<BYTE*>(info);
    Slot* slot = *reinterpret_cast<Slot**>(bytes + kInfoDataOffset);
    const bool finished = *reinterpret_cast<BOOL*>(bytes + kInfoFinishedOffset) != 0;
    if (!slot || slot->state.load(std::memory_order_acquire) != kBusy ||
        slot->ownerThread.load(std::memory_order_relaxed) != GetCurrentThreadId())
        return;
    const bool repaint = !stopping.load(std::memory_order_acquire);
    if (slot->oneShot) {
        if (repaint && !slot->fired && slot->members[0].node)
            invalidateGadget(slot->members[0].node);
        slot->fired = true;
    } else {
        const LONGLONG now = Now();
        for (int i = 0; i < slot->count; ++i) {
            Member& member = slot->members[i];
            if (!member.node || member.done)
                continue;
            member.progress = finished ? 1.f :
                std::clamp((now - member.start) / slot->memberTicks, 0.f, 1.f);
            member.done = member.progress >= 1.f;
            if (repaint)
                invalidateGadget(member.node);
        }
    }
    int expected = kBusy;
    if (finished && slot->state.compare_exchange_strong(expected, kReserved,
            std::memory_order_seq_cst))
        Release(*slot);
}

static bool Launch(Slot& slot, DWORD durationMs, DWORD pauseMs)
{
    slot.state.store(kBusy, std::memory_order_release);
    const GmaAction action = {sizeof(GmaAction), 0.f, durationMs / 1000.f, 0.f, 0,
        pauseMs, ActionProc, &slot};
    if (createAction(&action))
        return true;
    int expected = kBusy;
    if (slot.state.compare_exchange_strong(expected, kReserved, std::memory_order_acq_rel))
        Release(slot);
    return false;
}

// Joins this thread's group of the same kind started within the join window,
// or starts one. Each member runs for durationMs from its own start.
static bool StartGroupMember(void* item, void* checkbox, HANDLE node,
    bool selection, float durationMs)
{
    const DWORD self = GetCurrentThreadId();
    const LONGLONG now = Now();
    const float memberTicks = durationTicks * durationMs / kCheckAnimDuration;
    Slot* group = nullptr;
    if (busySlots.load(std::memory_order_acquire)) {
        for (Slot& slot : slots) {
            if (slot.state.load(std::memory_order_acquire) == kBusy &&
                slot.ownerThread.load(std::memory_order_relaxed) == self &&
                !slot.oneShot && slot.selection == selection &&
                slot.memberTicks == memberTicks &&
                slot.count < kGroupMembers && now - slot.start <= joinTicks) {
                group = &slot;
                break;
            }
        }
    }
    const bool created = !group;
    if (created) {
        group = Acquire();
        if (!group)
            return false;
        group->oneShot = false;
        group->fired = false;
        group->selection = selection;
        group->memberTicks = memberTicks;
        group->start = now;
        group->count = 0;
    }
    Member& member = group->members[group->count++];
    member.item = item;
    member.checkbox = checkbox;
    member.node = node;
    member.start = now;
    member.progress = 0.f;
    member.done = false;
    if (!created)
        return true;
    return Launch(*group, static_cast<DWORD>(durationMs) + kJoinWindowMs,
        kFramePauseMs);
}


static bool StartRepaint(void* item, HANDLE node)
{
    Slot* slot = Acquire();
    if (!slot)
        return false;
    slot->oneShot = true;
    slot->fired = false;
    slot->selection = false;
    slot->start = 0;
    slot->count = 1;
    slot->members[0] = {item, nullptr, node, 0, 0.f, false};
    return Launch(*slot, 0, 0);
}

// Input that selects items: a marquee drag, Ctrl/Shift clicks or Space.
static bool Selecting()
{
    const HWND paintHwnd = g_tlsPaintHwnd;
    return (paintHwnd && GetCapture() == paintHwnd &&
            (GetKeyState(VK_LBUTTON) & 0x8000)) ||
        (GetKeyState(VK_CONTROL) & 0x8000) || (GetKeyState(VK_SHIFT) & 0x8000) ||
        (GetKeyState(VK_SPACE) & 0x8000);
}


static void SelectionForget(void* element);

static void OnElementDestroyed(void* element)
{
    SelectionForget(element);
    if (t_stateNext) {
        for (unsigned i = 0; i < ARRAYSIZE(t_stateKeys); ++i) {
            if (t_stateKeys[i] == element) {
                t_stateKeys[i] = nullptr;
                t_stateItems[i] = nullptr;
            }
            if (t_stateItems[i] == element)
                t_stateItems[i] = nullptr;
        }
    }
    if (t_lastRepaintItem == element)
        t_lastRepaintItem = nullptr;
    if (!busySlots.load(std::memory_order_acquire))
        return;
    const DWORD self = GetCurrentThreadId();
    for (Slot& slot : slots) {
        if (slot.state.load(std::memory_order_acquire) != kBusy ||
            slot.ownerThread.load(std::memory_order_relaxed) != self)
            continue;
        for (int i = 0; i < slot.count; ++i) {
            Member& member = slot.members[i];
            if (member.node && (member.item == element || member.checkbox == element))
                member.node = nullptr;
        }
    }
}


// Selection indicators of compact rows (DrawRoundedItemBg). A row paints its
// themed background only while hot or selected, so each item's last selected
// paint is remembered: becoming selected reveals the indicator, and the first
// later paint of the row's place without that background starts the exit
// fade, drawn over the item after its own paint. Entries are dropped with
// their element.
struct SelectionEntry {
    void* item = nullptr;
    bool known = false;           // painted hot or selected before
    bool selected = false;
    bool paintedSelected = false; // during the item's paint in progress
    LONGLONG revealStart = 0;
    LONGLONG exitStart = 0;
    float exitGrowth = 1.f;
    float exitOpacity = 1.f;
    RECT offsets = {};            // the row's rect against the item's bounds
    UINT dpi = USER_DEFAULT_SCREEN_DPI;
    float maxHeightDip = NAV_PILL_HEIGHT_DIP;
};
static thread_local SelectionEntry t_selection[64];
static thread_local unsigned t_selectionNext = 0;
// The bounds of the element whose Paint is on the stack.
static thread_local LPCRECT t_paintBounds = nullptr;

static SelectionEntry* SelectionFind(void* item, bool create)
{
    if (!t_selectionNext && !create)
        return nullptr;
    for (SelectionEntry& entry : t_selection) {
        if (entry.item == item)
            return &entry;
    }
    if (!create)
        return nullptr;
    SelectionEntry& entry = t_selection[t_selectionNext++ % ARRAYSIZE(t_selection)];
    entry = SelectionEntry{};
    entry.item = item;
    return &entry;
}

static void SelectionForget(void* element)
{
    if (!t_selectionNext)
        return;
    for (SelectionEntry& entry : t_selection) {
        if (entry.item == element)
            entry = SelectionEntry{};
    }
}

static DOUBLE SecondsSince(LONGLONG start, LONGLONG now)
{
    return (now - start) / static_cast<DOUBLE>(durationTicks) * kCheckAnimDuration / 1000.0;
}

// Keyboard navigation moves the selection onto rows never painted before.
static bool Navigating()
{
    for (int key : {VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT, VK_HOME, VK_END, VK_PRIOR, VK_NEXT}) {
        if (GetKeyState(key) & 0x8000)
            return true;
    }
    return false;
}

static bool StartSelectionMember(void* item)
{
    HANDLE node = getDisplayNode(item);
    return node && StartGroupMember(item, nullptr, node, true,
        static_cast<float>(PILL_LISTVIEW_SCALE_DUR * 1000.0));
}

// Repaints an element's display node every frame for durationMs, for a
// feature that keeps its own timeline. The element must be dropped through
// the shared OnDestroy hook, which ends its frames.
static bool StartFramePump(void* element, float durationMs)
{
    if (stopping.load(std::memory_order_acquire) ||
        !g_duiElementLifetimeLive.load(std::memory_order_acquire) ||
        !g_duserDeleteHandleLive.load(std::memory_order_acquire) || !Resolve())
        return false;
    HANDLE node = getDisplayNode(element);
    return node && StartGroupMember(element, nullptr, node, true, durationMs);
}

// A compact row's hot or selected background paint. Returns the selection
// indicator's reveal time in seconds, or -1 once it has settled.
static DOUBLE SelectionOnRowPaint(LPCRECT row, UINT dpi, bool selected,
    float maxHeightDip = NAV_PILL_HEIGHT_DIP)
{
    void* item = g_duiPaintElement;
    const LPCRECT bounds = t_paintBounds;
    if (!item || !bounds || !Enabled())
        return -1.0;
    SelectionEntry* entry = SelectionFind(item, true);
    const bool wasKnown = entry->known;
    entry->known = true;
    if (!selected)
        return -1.0;
    entry->paintedSelected = true;
    entry->offsets = { row->left - bounds->left, row->top - bounds->top,
        row->right - bounds->right, row->bottom - bounds->bottom };
    entry->dpi = dpi;
    entry->maxHeightDip = maxHeightDip;
    const LONGLONG now = Now();
    if (!entry->selected) {
        // A row first painted selected was selected now rather than scrolled
        // into view.
        entry->selected = true;
        entry->exitStart = 0;
        entry->revealStart = SysAnimationsEnabled() &&
            (wasKnown || Selecting() || Navigating()) &&
            StartSelectionMember(item) ? now : 0;
    }
    if (!entry->revealStart)
        return -1.0;
    const DOUBLE elapsed = SecondsSince(entry->revealStart, now);
    if (elapsed < PILL_LISTVIEW_SCALE_DUR)
        return elapsed;
    entry->revealStart = 0;
    return -1.0;
}

static LPCRECT SelectionBeginPaint(void* element, LPCRECT bounds)
{
    const LPCRECT previous = t_paintBounds;
    t_paintBounds = bounds;
    if (SelectionEntry* entry = SelectionFind(element, false))
        entry->paintedSelected = false;
    return previous;
}

// ListViewBaseItemPresenter's dismissal: the indicator fades from its current
// opacity to 0 in 83 ms, keeping its scale.
static void SelectionEndPaint(void* element, HDC hdc, LPCRECT previousBounds)
{
    const LPCRECT bounds = t_paintBounds;
    t_paintBounds = previousBounds;
    SelectionEntry* entry = bounds ? SelectionFind(element, false) : nullptr;
    if (!entry || entry->paintedSelected || (!entry->selected && !entry->exitStart))
        return;
    const RECT row = { bounds->left + entry->offsets.left, bounds->top + entry->offsets.top,
        bounds->right + entry->offsets.right, bounds->bottom + entry->offsets.bottom };
    const LONGLONG now = Now();
    if (entry->selected) {
        RECT clip = {}, overlap = {};
        const int clipType = GetClipBox(hdc, &clip);
        if (clipType == ERROR || clipType == NULLREGION || !IntersectRect(&overlap, &clip, &row))
            return;
        entry->selected = false;
        float growth = 1.f, opacity = 1.f;
        if (entry->revealStart)
            ListSelectionIndicatorSample(SecondsSince(entry->revealStart, now), &growth, &opacity);
        entry->revealStart = 0;
        entry->exitGrowth = growth;
        entry->exitOpacity = opacity;
        entry->exitStart = SysAnimationsEnabled() && !stopping.load(std::memory_order_acquire) &&
            StartSelectionMember(element) ? now : 0;
        if (!entry->exitStart)
            return;
    }
    const DOUBLE elapsed = SecondsSince(entry->exitStart, now);
    if (elapsed >= PILL_LISTVIEW_OPACITY_DUR) {
        entry->exitStart = 0;
        return;
    }
    DrawListSelectionIndicator(hdc, &row, entry->dpi, entry->exitGrowth,
        entry->exitOpacity * static_cast<float>(1.0 - elapsed / PILL_LISTVIEW_OPACITY_DUR),
        entry->maxHeightDip);
}

// A busy slot's action still calls back while its thread and context live:
// with stopping set, its last frame arrives within one duration of the thread
// pumping messages again. A context destroyed meanwhile frees its slots in
// OnDUserHandleDeleted, and an exited thread's are freed here.
static void BeforeUninit()
{
    stopping.store(true, std::memory_order_seq_cst);
    for (;;) {
        bool waiting = false;
        AcquireSRWLockExclusive(&ownerLock);
        for (Slot& slot : slots) {
            if (slot.state.load(std::memory_order_seq_cst) != kFree &&
                !ReleaseIfOwnerExited(slot))
                waiting = true;
        }
        ReleaseSRWLockExclusive(&ownerLock);
        if (!waiting)
            break;
        Sleep(10);
    }
}
}


static DOUBLE DuiSelectionIndicatorOnRowPaint(LPCRECT row, UINT dpi, bool selected,
    float maxHeightDip)
{
    return ShellCheckAnim::SelectionOnRowPaint(row, dpi, selected, maxHeightDip);
}

// The charts side of the Performance page sits on a WinUI card, the content
// layer split into cards, with the device list beside it on the pane.
namespace TaskManagerPerformanceCard {
static DWORD Over(DWORD top, DWORD bottom)
{
    const DWORD keep = 255 - (top >> 24);
    DWORD out = 0;
    for (int shift = 0; shift < 32; shift += 8)
        out |= std::min<DWORD>(255, ((top >> shift) & 255) + (((bottom >> shift) & 255) * keep + 127) / 255) << shift;
    return out;
}

static DWORD Scale(DWORD pixel, float amount)
{
    if (amount >= 1.f) return pixel;
    if (amount <= 0.f) return 0;
    DWORD out = 0;
    for (int shift = 0; shift < 32; shift += 8)
        out |= static_cast<DWORD>(((pixel >> shift) & 255) * amount + .5f) << shift;
    return out;
}

static DWORD Token(WinUI::Color color)
{
    return TaskManagerMica::PremultipliedPixel(color.rgb, color.alpha);
}

DWORD CardPixel(bool dark)
{
    return Over(Token(WinUI::CardBackgroundFillColorDefault(dark)), TaskManagerMica::PanePixel(dark));
}

static bool Enabled()
{
    return TaskManagerMica::Enabled() && !g_directUiUnloading.load(std::memory_order_acquire);
}

using GetRectFn = const RECT*(DUI_STDCALL*)(void*, void**);
using SetRectFn = HRESULT(DUI_STDCALL*)(void*, int, int, int, int);
static GetRectFn getPadding = nullptr;
static SetRectFn setPadding = nullptr;

static bool IsGraphsSide(void* element)
{
    const ATOM id = FindAtomW(L"performancetab_tables");
    return id && element && DuiElement_GetID_orig && DuiElement_GetID_orig(element) == id;
}

// The charts side, its window, bounds and DPI from its latest paint. Owned by
// the main window's UI thread, like the Mica surface.
static void* graphsSide = nullptr;
static HWND graphsWindow = nullptr;
static RECT graphsBounds{};
static UINT graphsDpi = USER_DEFAULT_SCREEN_DPI;

// WinUI spacing: 12 epx between content areas, 16 epx between a surface and
// its edge text. On the left, the native sizer already separates the card
// from the device list. The side's padding moves its scroll viewer, with its
// scroll bar and what scrolls, into the card. Task Manager's content already
// keeps space of its own above its title and on the right, where its scroll
// bar goes.
static constexpr RECT kMarginDip{0, 0, 12, 12};
static constexpr RECT kPaddingDip{kMarginDip.left + 16, 0, kMarginDip.right + 4, kMarginDip.bottom + 4};

// The card's top lines up with the device buttons' backplates: the list's
// own top space, then the backplate's inset (TaskManagerSidebar).
static constexpr int kListTopDip = 8;
static constexpr int kBackplateInsetDip = 2;

static LONG TopMargin(UINT dpi)
{
    return MulDiv(kListTopDip, dpi, USER_DEFAULT_SCREEN_DPI) +
        MulDiv(kBackplateInsetDip, dpi, USER_DEFAULT_SCREEN_DPI);
}

// The side whose padding is ours, with its own padding and the DPI it had.
static void* paddedSide = nullptr;
static RECT paddedOriginal{};
static UINT paddedOriginalDpi = USER_DEFAULT_SCREEN_DPI;
static RECT paddedApplied{};

// Task Manager sizes the page content and its chart windows when their host
// window changes size, not on a layout change. Outside the paint, the host
// is narrowed by a pixel and given its size back.
static void Relayout()
{
    const HWND window = g_taskManagerWindow.load(std::memory_order_acquire);
    if (window && g_cardLayoutMsg) PostMessageW(window, g_cardLayoutMsg, 0, 0);
}

void ResizeHost()
{
    const HWND host = graphsWindow ? GetParent(graphsWindow) : nullptr;
    RECT rect{};
    if (!host || !IsClassName(host, L"NativeHWNDHost") || !GetWindowRect(host, &rect)) return;
    const int width = rect.right - rect.left, height = rect.bottom - rect.top;
    if (width < 2) return;
    constexpr UINT flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER;
    SetWindowPos(host, nullptr, 0, 0, width - 1, height, flags);
    SetWindowPos(host, nullptr, 0, 0, width, height, flags);
}

static void ApplyPadding(void* element, UINT dpi)
{
    if (!getPadding || !setPadding || !element) return;
    if (element != paddedSide) {
        void* value = nullptr;
        const RECT* padding = getPadding(element, &value);
        paddedOriginal = padding ? *padding : RECT{};
        if (value && DuiValue_Release_orig) DuiValue_Release_orig(value);
        paddedSide = element;
        paddedOriginalDpi = dpi;
        paddedApplied = {-1, -1, -1, -1};
    }
    const auto scale = [dpi](LONG value) { return MulDiv(value, dpi, USER_DEFAULT_SCREEN_DPI); };
    const RECT wanted{scale(kPaddingDip.left), TopMargin(dpi) + scale(kPaddingDip.top),
        scale(kPaddingDip.right), scale(kPaddingDip.bottom)};
    if (EqualRect(&wanted, &paddedApplied)) return;
    if (SUCCEEDED(setPadding(element, wanted.left, wanted.top, wanted.right, wanted.bottom))) {
        paddedApplied = wanted;
        Relayout();
    }
}

// From a paint or a present, the host is resized after it; at unload or a
// settings change, on the window's thread now, as a posted request would not
// outlive an unload.
static void RestorePadding(bool post = false)
{
    if (!paddedSide) return;
    if (setPadding) {
        const UINT dpi = graphsSide == paddedSide && graphsDpi ? graphsDpi : paddedOriginalDpi;
        const auto scale = [dpi](LONG value) {
            return MulDiv(value, dpi, paddedOriginalDpi ? paddedOriginalDpi : USER_DEFAULT_SCREEN_DPI);
        };
        setPadding(paddedSide, scale(paddedOriginal.left), scale(paddedOriginal.top),
            scale(paddedOriginal.right), scale(paddedOriginal.bottom));
    }
    paddedSide = nullptr;
    if (post) Relayout();
    else ResizeHost();
}

void Forget(void* element)
{
    if (element == graphsSide) graphsSide = nullptr;
    if (element == paddedSide) paddedSide = nullptr;
}

// On the main window's thread, when settings change or the mod unloads.
void Refresh(bool unloading)
{
    if (unloading || !TaskManagerMica::Enabled()) RestorePadding();
}

// Only while the Performance page shows it: other pages share its window.
// Task Manager's summary views show the Performance page alone, without its
// command bar: the host then starts at the top of the window. They keep the
// native layout, without the card.
static bool summaryView = false;

static void UpdateSummaryView(HWND content)
{
    const HWND host = content ? GetParent(content) : nullptr;
    const HWND root = g_taskManagerWindow.load(std::memory_order_acquire);
    RECT rect{};
    if (!host || !root || GetWindowThreadProcessId(content, nullptr) != GetCurrentThreadId() ||
        !GetWindowRect(host, &rect))
        return;
    MapWindowPoints(nullptr, root, reinterpret_cast<POINT*>(&rect), 2);
    const bool summary = rect.top <= 0;
    if (summary == summaryView) return;
    summaryView = summary;
    if (summary) RestorePadding(true);
}

static bool Live()
{
    return graphsSide && !summaryView && Enabled() && TaskManagerMicaXaml::PerformancePageActive();
}

struct Shape {
    RECT outer;
    float radius;
    float stroke;
};

static bool CardShape(Shape* shape)
{
    if (!Live()) return false;
    const UINT dpi = graphsDpi ? graphsDpi : USER_DEFAULT_SCREEN_DPI;
    const auto scale = [dpi](LONG value) { return MulDiv(value, dpi, USER_DEFAULT_SCREEN_DPI); };
    shape->outer = graphsBounds;
    shape->outer.left += scale(kMarginDip.left);
    shape->outer.top += TopMargin(dpi);
    shape->outer.right -= scale(kMarginDip.right);
    shape->outer.bottom -= scale(kMarginDip.bottom);
    shape->radius = WinUI::OverlayCornerRadius * dpi / USER_DEFAULT_SCREEN_DPI;
    shape->stroke = static_cast<float>((std::max)(1, MulDiv(1, dpi, USER_DEFAULT_SCREEN_DPI)));
    return shape->outer.right - shape->outer.left > 4 * shape->radius &&
        shape->outer.bottom - shape->outer.top > 4 * shape->radius;
}

static bool Descends(void* element)
{
    if (!Live() || !DuiElement_GetParent_orig) return false;
    for (int depth = 0; element && depth < 32; ++depth) {
        void* parent = DuiElement_GetParent_orig(element);
        if (parent == graphsSide) return true;
        if (parent == element) break;
        element = parent;
    }
    return false;
}

// Whether a DirectUI base fill lies on the card: the charts side's content.
bool Covers()
{
    void* element = t_micaBackgroundElement ? t_micaBackgroundElement : g_duiPaintElement;
    return element && Descends(element);
}

// A chart child window at this point of the Performance content.
bool CoversPoint(LONG x, LONG y)
{
    Shape shape{};
    const POINT point{x, y};
    return CardShape(&shape) && PtInRect(&shape.outer, point);
}

// The card is drawn into the captured frame: bare pane and card base pixels
// take the card's shape, with its stroke. Child windows such as the charts
// fill outside any DirectUI paint, so a paint-time fill could not reach them.
void Repair(HWND content, DWORD* pixels, int width, int height, bool dark)
{
    if (content != graphsWindow) return;
    UpdateSummaryView(content);
    Shape shape{};
    if (!CardShape(&shape)) return;
    const DWORD pane = TaskManagerMica::PanePixel(dark);
    const DWORD cardToken = Token(WinUI::CardBackgroundFillColorDefault(dark));
    const DWORD strokeToken = Token(WinUI::CardStrokeColorDefault(dark));
    const DWORD card = Over(cardToken, pane);
    RECT area{};
    const RECT frame{0, 0, width, height};
    if (!IntersectRect(&area, &graphsBounds, &frame)) return;
    // Pixels inside this box are past the corners and the stroke.
    const LONG inset = static_cast<LONG>(std::ceil((std::max)(shape.radius, shape.stroke + 1.f)));
    RECT interior = shape.outer;
    InflateRect(&interior, -inset, -inset);
    for (LONG y = area.top; y < area.bottom; ++y) {
        DWORD* row = pixels + static_cast<size_t>(y) * width;
        const bool outsideRow = y < shape.outer.top || y >= shape.outer.bottom;
        const bool interiorRow = y >= interior.top && y < interior.bottom;
        for (LONG x = area.left; x < area.right; ++x) {
            DWORD& pixel = row[x];
            if (pixel != pane && pixel != card) continue;
            if (outsideRow || x < shape.outer.left || x >= shape.outer.right) { pixel = pane; continue; }
            if (interiorRow && x >= interior.left && x < interior.right) { pixel = card; continue; }
            const float distance = TaskManagerMicaSurface::RoundedDistance(x + .5f, y + .5f, shape.outer, shape.radius);
            const float outer = std::clamp(.5f - distance, 0.f, 1.f);
            const float inner = std::clamp(.5f - (distance + shape.stroke), 0.f, 1.f);
            pixel = Over(Scale(strokeToken, outer - inner), Over(Scale(cardToken, inner), pane));
        }
    }
}

// Where a device switch moves: inside the card's stroke, over the card.
bool InnerArea(HWND host, RECT* area, float* radius, DWORD* background, bool dark)
{
    Shape shape{};
    if (host != graphsWindow || !CardShape(&shape)) return false;
    const LONG stroke = static_cast<LONG>(shape.stroke);
    *area = shape.outer;
    InflateRect(area, -stroke, -stroke);
    *radius = (std::max)(0.f, shape.radius - shape.stroke);
    *background = CardPixel(dark);
    return true;
}

// Remembers the charts side after its own paint, and gives it the card's
// padding.
void Observe(void* element, HDC hdc, LPCRECT bounds)
{
    if (!bounds || bounds->right <= bounds->left || bounds->bottom <= bounds->top || !Enabled() ||
        !IsGraphsSide(element) || !TaskManagerMica::PaintScope(hdc))
        return;
    graphsSide = element;
    graphsBounds = *bounds;
    graphsDpi = DpiForPaintHdc(hdc);
    HWND window = WindowFromDC(hdc);
    graphsWindow = window ? window : g_tlsPaintHwnd;
    UpdateSummaryView(graphsWindow);
    if (!summaryView) ApplyPadding(element, graphsDpi);
}
}

namespace TaskManagerSidebar {
static constexpr float kIndicatorMaxHeightDip = 32.f;
using FindDescendentFn = void*(DUI_STDCALL*)(void*, unsigned short);
using GetSizeFn = const SIZE*(DUI_STDCALL*)(void*, void**);
using GetPointFn = const POINT*(DUI_STDCALL*)(void*, void**);
static FindDescendentFn findDescendent = nullptr;
static GetSizeFn getExtent = nullptr;
static GetPointFn getLocation = nullptr;
static DuiElement_GetState_t mouseWithin = nullptr;
enum class RowKind { None, Sidebar, List };

struct ChevronEntry { void* element = nullptr; GlyphAnim anim; };
static thread_local ChevronEntry chevrons[64];
static thread_local unsigned nextChevron = 0;
static thread_local void* hotChevrons[16]{};
static thread_local unsigned nextHotChevron = 0;

static ChevronEntry* ChevronFor(void* element, bool create)
{
    for (auto& entry : chevrons)
        if (entry.element == element) return &entry;
    if (!create) return nullptr;
    auto& entry = chevrons[nextChevron++ % ARRAYSIZE(chevrons)];
    entry = {};
    entry.element = element;
    return &entry;
}

static void ForgetChevron(void* element)
{
    if (auto* entry = ChevronFor(element, false)) *entry = {};
    for (auto& hot : hotChevrons) if (hot == element) hot = nullptr;
}

static float ChevronAngle(void* element, bool opened, DWORD now)
{
    auto& anim = ChevronFor(element, true)->anim;
    const float target = opened ? 90.f : 0.f;
    if (anim.lastState == -1) {
        anim.current = anim.startAngle = anim.target = target;
        anim.lastState = opened;
    } else if (anim.target != target) {
        anim.current = GlyphChevronAngleAt(anim.startAngle, anim.target, anim.startTick, now);
        anim.startAngle = anim.current;
        anim.target = target;
        anim.lastState = opened;
        anim.startTick = now;
        if (!SysAnimationsEnabled() || !now ||
            !ShellCheckAnim::StartFramePump(element, kGlyphAnimDurationMs)) {
            anim.current = anim.startAngle = target;
            anim.startTick = 0;
        }
    }
    anim.current = SysAnimationsEnabled()
        ? GlyphChevronAngleAt(anim.startAngle, anim.target, anim.startTick, now) : target;
    if (anim.current == anim.target) anim.startTick = 0;
    return anim.current;
}

static bool PaintChevron(void* element, HDC hdc, INT part, INT state, LPCRECT rect)
{
    if (!g_settings.AnimatedArrows || !g_d2dFactory || !element || !hdc || !rect ||
        rect->right <= rect->left || rect->bottom <= rect->top ||
        (part != TVP_GLYPH && part != TVP_HOTGLYPH) ||
        (state != GLPS_CLOSED && state != GLPS_OPENED) ||
        g_directUiUnloading.load(std::memory_order_acquire) ||
        g_roundedSelectionHighContrast.load(std::memory_order_acquire) ||
        !g_duiElementLifetimeLive.load(std::memory_order_acquire) ||
        !g_duserDeleteHandleLive.load(std::memory_order_acquire) ||
        !DuiElement_GetID_orig || !DuiElement_GetEnabled_orig ||
        !DuiElement_GetEnabled_orig(element))
        return false;
    const ATOM id = FindAtomW(L"ViewExpandoButtonImage");
    if (!id || DuiElement_GetID_orig(element) != id)
        return false;
    const float angle = ChevronAngle(element, state == GLPS_OPENED, GetTickCount());
    const bool dark = IsWindowDarkMode(hdc);
    const float scale = DpiForPaintHdc(hdc) / 96.f;
    auto* entry = ChevronFor(element, false);
    if (entry && angle == entry->anim.target &&
        PaintTreeViewGlyphCached(hdc, *rect, kChevronGlyphRight, angle, scale, dark, false))
        return true;
    // Turning frames use the shared render target, not the resting raster cache.
    auto* target = GlyphGetCachedRT(hdc, rect);
    if (!target) return false;
    const float w = static_cast<float>(rect->right - rect->left);
    const float h = static_cast<float>(rect->bottom - rect->top);
    target->BeginDraw();
    target->PushAxisAlignedClip(D2D1::RectF(0,0,w,h), D2D1_ANTIALIAS_MODE_ALIASED);
    target->SetTransform(D2D1::Matrix3x2F::Rotation(angle,D2D1::Point2F(w*.5f,h*.5f)));
    DrawChevronGlyph(target, w, h, part, GLPS_CLOSED, scale, dark, false);
    target->SetTransform(D2D1::Matrix3x2F::Identity());
    target->PopAxisAlignedClip();
    const HRESULT hr = target->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        if (auto* cache = D2DGetThreadCache(false)) CachedRTRecreate(cache->glyphRT);
    }
    return SUCCEEDED(hr);
}

static bool LinkColor(void* element, HDC hdc, COLORREF* color)
{
    if (!element || !hdc || !color || g_glowEntry ||
        g_directUiUnloading.load(std::memory_order_acquire) ||
        g_roundedSelectionHighContrast.load(std::memory_order_acquire) ||
        !DuiElement_GetID_orig || !DuiElement_GetParent_orig || !DuiElement_GetEnabled_orig)
        return false;
    const ATOM id = FindAtomW(L"ResetUsageData");
    if (!id) return false;
    for (int depth=0; element && depth<4; ++depth) {
        if (DuiElement_GetID_orig(element) == id) {
            if (!DuiElement_GetEnabled_orig(element)) return false;
            *color = SysLinkTextColor(hdc);
            return true;
        }
        void* parent = DuiElement_GetParent_orig(element);
        if (parent == element) break;
        element = parent;
    }
    return false;
}

// Engine selector buttons of the GPU charts share the sidebar button class.
// They are known from their chevron child and take the backplate over their
// whole bounds, without the selection indicator.
static thread_local void* t_engineSelectors[8]{};
static thread_local unsigned t_nextEngineSelector = 0;

static void RememberEngineSelector(void* button)
{
    if (!button) return;
    for (void* known : t_engineSelectors) if (known == button) return;
    t_engineSelectors[t_nextEngineSelector++ % ARRAYSIZE(t_engineSelectors)] = button;
}

static void ForgetEngineSelector(void* button)
{
    for (void*& known : t_engineSelectors) if (known == button) known = nullptr;
}

static bool IsEngineSelector(void* button)
{
    return button && std::find(std::begin(t_engineSelectors), std::end(t_engineSelectors), button) !=
        std::end(t_engineSelectors);
}

// The selected device of the Performance page. A different sibling painting
// selected is a device switch: its content transitions like a page.
static thread_local void* t_selectedDevice = nullptr;

static void ForgetDevice(void* button)
{
    if (t_selectedDevice == button) t_selectedDevice = nullptr;
}

// The right edge of an element in its window, from the realized layout.
static bool WindowRight(void* element, LONG* right)
{
    if (!getExtent || !getLocation || !DuiValue_Release_orig || !DuiElement_GetParent_orig)
        return false;
    void* value = nullptr;
    const SIZE* extent = getExtent(element, &value);
    LONGLONG x = extent ? extent->cx : 0;
    if (value) DuiValue_Release_orig(value);
    if (x <= 0) return false;
    for (int depth = 0; element; ++depth) {
        if (depth == 64) return false;
        value = nullptr;
        const POINT* location = getLocation(element, &value);
        const LONG offset = location ? location->x : LONG_MIN;
        if (value) DuiValue_Release_orig(value);
        if (offset == LONG_MIN) return false;
        x += offset;
        void* parent = DuiElement_GetParent_orig(element);
        if (parent == element) break;
        element = parent;
    }
    if (x <= 0 || x > LONG_MAX) return false;
    *right = static_cast<LONG>(x);
    return true;
}

static void* DeviceList(void* button)
{
    const ATOM id = FindAtomW(L"dashSidebarScrollViewer");
    if (!id || !DuiElement_GetParent_orig || !DuiElement_GetID_orig) return nullptr;
    void* element = button;
    for (int depth = 0; element && depth < 16; ++depth) {
        if (DuiElement_GetID_orig(element) == id) return element;
        void* parent = DuiElement_GetParent_orig(element);
        if (parent == element) break;
        element = parent;
    }
    return nullptr;
}

static void SwitchFrom(void* list)
{
    // The content starts beyond the device list, its scroll bar and sizer.
    const ATOM id = FindAtomW(L"performancetab_graphs");
    void* column = id ? list : nullptr;
    for (int depth = 0; column && DuiElement_GetID_orig(column) != id; ++depth) {
        void* parent = DuiElement_GetParent_orig(column);
        column = parent == column || depth == 16 ? nullptr : parent;
    }
    LONG right = 0;
    if (WindowRight(column ? column : list, &right)) TaskManagerMicaSurface::SwitchContent(right);
}

// Either side of a switch may be scrolled out of view: the new device
// painting selected or the old one painting deselected reports it. A
// deselected button paints no background, so that side is seen in Paint.
static void ObserveDevice(void* button, bool selected)
{
    void* const previous = t_selectedDevice;
    if (!selected) {
        if (button != previous) return;
        t_selectedDevice = nullptr;
        if (void* list = DeviceList(button)) SwitchFrom(list);
        return;
    }
    if (previous == button) return;
    void* const list = DeviceList(button);
    if (!list) return;
    t_selectedDevice = button;
    if (previous && !DuiElement_GetSelected_orig(previous) && DeviceList(previous) == list)
        SwitchFrom(list);
}

static void ObservePaint(void* element)
{
    if (element == t_selectedDevice && DuiElement_GetSelected_orig &&
        !DuiElement_GetSelected_orig(element))
        ObserveDevice(element, false);
}

static RECT BackplateRect(const RECT& row, UINT dpi, int insetDip = 2)
{
    RECT visual = row;
    const int inset = (std::min)(MulDiv(insetDip, dpi, USER_DEFAULT_SCREEN_DPI),
        static_cast<int>((std::max)(0L, (row.bottom - row.top - 1) / 2)));
    const int insetX = (std::min)(MulDiv(4, dpi, USER_DEFAULT_SCREEN_DPI),
        static_cast<int>((std::max)(0L, (row.right - row.left - 1) / 2)));
    visual.left += insetX;
    visual.right -= insetX;
    visual.top += inset;
    visual.bottom -= inset;
    return visual;
}

static bool Enabled()
{
    return RoundedSelectionVisualsEnabled() &&
        !g_directUiUnloading.load(std::memory_order_acquire);
}

static RowKind Classify(void* element)
{
    if (!element || !DuiElement_GetClass_orig || !DuiValue_Release_orig)
        return RowKind::None;
    void* value = nullptr;
    const wchar_t* style = DuiElement_GetClass_orig(element, &value);
    RowKind kind = RowKind::None;
    if (style) {
        if (wcscmp(style, L"dashSidebarActionButton") == 0)
            kind = RowKind::Sidebar;
        else if (wcscmp(style, L"TmParentViewItemSelectorClass") == 0 ||
                 wcscmp(style, L"TmChildViewItemSelectorClass") == 0)
            kind = RowKind::List;
    }
    if (value)
        DuiValue_Release_orig(value);
    return kind;
}

static bool IsButton(void* element)
{
    return Classify(element) == RowKind::Sidebar;
}

static void* ListRowBounds(void* element, RECT* bounds)
{
    if (!findDescendent || !getExtent || !getLocation || !mouseWithin || !DuiValue_Release_orig ||
        !DuiElement_GetParent_orig)
        return nullptr;
    const ATOM rowId = FindAtomW(L"TmViewRow");
    void* content = rowId ? findDescendent(element, rowId) : nullptr;
    // Do not accidentally use a nested process's row if this selector has no
    // direct row. Expanded groups include their children in the native bounds.
    if (!content || DuiElement_GetParent_orig(content) != element)
        return nullptr;
    // Extent/Location are the realized layout, unlike requested Height/Y.
    void* value = nullptr;
    const SIZE* extent = getExtent(content, &value);
    const int height = extent ? extent->cy : 0;
    if (value) DuiValue_Release_orig(value);
    value = nullptr;
    const POINT* location = getLocation(content, &value);
    const int top = location ? location->y : -1;
    if (value) DuiValue_Release_orig(value);
    const LONGLONG available = static_cast<LONGLONG>(bounds->bottom) - bounds->top;
    if (top < 0 || height <= 0 || static_cast<LONGLONG>(top) + height > available)
        return nullptr;
    bounds->top += top;
    bounds->bottom = bounds->top + height;
    return content;
}

static bool ListRowHot(void* selector, void* content)
{
    if (DuiElement_GetMouseFocused_orig(selector) || mouseWithin(content))
        return true;
    const ATOM id = FindAtomW(L"ViewExpandoButtonImage");
    void* image = id ? findDescendent(selector, id) : nullptr;
    void* wrapper = image ? DuiElement_GetParent_orig(image) : nullptr;
    // The selector may contain an expanded subtree. Only its own image,
    // directly under its expando wrapper, contributes to this row's hover.
    const bool hot = wrapper && DuiElement_GetParent_orig(wrapper) == selector &&
        (DuiElement_GetMouseFocused_orig(image) || mouseWithin(image));
    return hot;
}

static void ObserveChevronHot(void* image)
{
    if (!Enabled() || !image || !DuiElement_GetID_orig || !DuiElement_GetParent_orig ||
        !DuiElement_GetMouseFocused_orig || !mouseWithin ||
        !g_duiElementLifetimeLive.load(std::memory_order_acquire) ||
        !g_duserDeleteHandleLive.load(std::memory_order_acquire))
        return;
    const ATOM id = FindAtomW(L"ViewExpandoButtonImage");
    if (!id || DuiElement_GetID_orig(image) != id) return;
    void* wrapper = DuiElement_GetParent_orig(image);
    void* selector = wrapper ? DuiElement_GetParent_orig(wrapper) : nullptr;
    if (Classify(selector) != RowKind::List) return;
    const bool hot = DuiElement_GetMouseFocused_orig(image) || mouseWithin(image);
    void** tracked = nullptr;
    void** empty = nullptr;
    for (auto& entry : hotChevrons) {
        if (entry == image) tracked = &entry;
        if (!entry && !empty) empty = &entry;
    }
    if (tracked) {
        if (hot) return;
        *tracked = nullptr;
    } else {
        if (!hot) return;
        if (!empty) empty = &hotChevrons[nextHotChevron++ % ARRAYSIZE(hotChevrons)];
        *empty = image;
    }
    // An image-only hover does not dirty the selector. Request its native
    // display node after this paint, just like the shared checkbox repair.
    HANDLE node = ShellCheckAnim::Resolve() ? ShellCheckAnim::getDisplayNode(selector) : nullptr;
    if (node) ShellCheckAnim::StartRepaint(selector, node);
}

static bool CellBackgroundBounds(void* element, LPCRECT rect, UINT dpi, RECT* visual)
{
    if (!element || !Enabled() || !rect || !getExtent || !getLocation ||
        !DuiElement_GetParent_orig || !DuiElement_GetID_orig || !DuiValue_Release_orig)
        return false;
    void* row = DuiElement_GetParent_orig(element);
    const ATOM rowId = FindAtomW(L"TmViewRow");
    if (!row || !rowId || DuiElement_GetID_orig(row) != rowId ||
        Classify(DuiElement_GetParent_orig(row)) != RowKind::List)
        return false;
    wchar_t id[64]{};
    if (!GetAtomNameW(DuiElement_GetID_orig(element), id, ARRAYSIZE(id)) ||
        wcsncmp(id, L"TmCol", 5) != 0)
        return false;
    void* value = nullptr;
    const SIZE* extent = getExtent(row, &value);
    const SIZE size = extent ? *extent : SIZE{};
    if (value) DuiValue_Release_orig(value);
    value = nullptr;
    const POINT* location = getLocation(element, &value);
    const POINT offset = location ? *location : POINT{-1,-1};
    if (value) DuiValue_Release_orig(value);
    if (size.cx <= 0 || size.cy <= 0 || offset.x < 0 || offset.y < 0)
        return false;
    const LONGLONG left = static_cast<LONGLONG>(rect->left) - offset.x;
    const LONGLONG top = static_cast<LONGLONG>(rect->top) - offset.y;
    if (left < LONG_MIN || top < LONG_MIN || left + size.cx > LONG_MAX ||
        top + size.cy > LONG_MAX)
        return false;
    const RECT bounds{static_cast<LONG>(left), static_cast<LONG>(top),
        static_cast<LONG>(left + size.cx), static_cast<LONG>(top + size.cy)};
    *visual = BackplateRect(bounds, dpi, 1);
    return true;
}

// Restrict only background painting. Text, cell layout, and native heatmap
// colors remain untouched, including paints independent of the selector.
class CellBackgroundClip {
    HDC dc_;
    int saved_ = 0;
public:
    CellBackgroundClip(void* element, HDC dc, LPCRECT rect) : dc_(dc) {
        RECT visual;
        if (element && dc && CellBackgroundBounds(element, rect, DpiForPaintHdc(dc), &visual)) {
            saved_ = SaveDC(dc);
            if (saved_)
                IntersectClipRect(dc, visual.left, visual.top, visual.right, visual.bottom);
        }
    }
    ~CellBackgroundClip() { if (saved_) RestoreDC(dc_, saved_); }
    CellBackgroundClip(const CellBackgroundClip&) = delete;
    CellBackgroundClip& operator=(const CellBackgroundClip&) = delete;
};

// Only called in Taskmgr.exe. Replace the sidebar/selector backplate, never
// a cell, label, chart, expander or outer container.
static bool Paint(void* element, HDC hdc, LPCRECT row, LPCRECT clip)
{
    if (!Enabled() || !hdc || !row || row->right <= row->left ||
        row->bottom <= row->top || !DuiElement_GetSelected_orig ||
        !DuiElement_GetMouseFocused_orig || !DuiElement_GetEnabled_orig)
        return false;
    const RowKind kind = Classify(element);
    if (kind == RowKind::None ||
        (kind == RowKind::Sidebar && !DuiButton_GetPressed_orig))
        return false;
    if (!DuiElement_GetEnabled_orig(element))
        return false;

    RECT bounds = *row;
    void* content = kind == RowKind::List ? ListRowBounds(element, &bounds) : nullptr;
    if (kind == RowKind::List && !content)
        return false;
    const UINT dpi = DpiForPaintHdc(hdc);
    const bool selector = kind == RowKind::Sidebar && IsEngineSelector(element);
    if (kind == RowKind::Sidebar && !selector && DuiElement_GetSelected_orig(element))
        ObserveDevice(element, true);
    const RECT visual = selector ? bounds : BackplateRect(bounds, dpi, kind == RowKind::List ? 1 : 2);
    const int saved = SaveDC(hdc);
    if (!saved)
        return false;
    IntersectClipRect(hdc, visual.left, visual.top, visual.right, visual.bottom);
    if (clip)
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);

    const float scale = static_cast<float>(dpi) / USER_DEFAULT_SCREEN_DPI;
    const bool selected = DuiElement_GetSelected_orig(element);
    const bool hot = content ? ListRowHot(element, content)
                             : DuiElement_GetMouseFocused_orig(element);
    // Selectors are not assumed to be Button instances. Preserve their native
    // selection/input handling instead of calling Button getters on them.
    const bool pressed = kind == RowKind::Sidebar && DuiButton_GetPressed_orig(element);
    bool painted = true;
    const int focusBackgroundClip = BeginTaskManagerFocusBackgroundClip(element,hdc,row);
    if (selected || hot || pressed) {
        const bool dark = IsWindowDarkMode(hdc);
        const WinUI::Color color = pressed
            ? WinUI::SubtleFillColorTertiary(dark)
            : WinUI::SubtleFillColorSecondary(dark);
        painted = FillRoundedRectGdip(hdc,
            Gdiplus::RectF(static_cast<float>(visual.left), static_cast<float>(visual.top),
                static_cast<float>(visual.right - visual.left),
                static_cast<float>(visual.bottom - visual.top)),
            WinUI::ControlCornerRadius * scale, GdipColor(color.rgb, color.alpha));
    }
    if (focusBackgroundClip) RestoreDC(hdc,focusBackgroundClip);

    if (painted && !selector) {
        // The shared row timeline and DirectUser frames, including dismissal
        // in SelectionEndPaint. No per-window timer.
        const DOUBLE elapsed = g_duiPaintElement == element
            ? DuiSelectionIndicatorOnRowPaint(&visual, dpi, selected, kIndicatorMaxHeightDip) : -1.0;
        if (selected) {
            float growth, opacity;
            ListSelectionIndicatorSample(elapsed, &growth, &opacity);
            DrawListSelectionIndicator(hdc, &visual, dpi, growth, opacity, kIndicatorMaxHeightDip);
        }
    }
    RestoreDC(hdc, saved);
    return painted;
}

} // namespace TaskManagerSidebar

namespace TaskManagerMemoryChart {
static bool Enabled() {
    return g_settings.RoundedButtons &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        DuiElement_GetID_orig && DuiElement_GetParent_orig && DuiValue_Release_orig &&
        TaskManagerSidebar::getExtent && TaskManagerSidebar::getLocation;
}
static bool IsHolder(void* element) {
    if (!element || !Enabled()) return false;
    const ATOM id=FindAtomW(L"BarchartMemoryHolder");
    return id && DuiElement_GetID_orig(element)==id;
}
void Border::Replay() {
    for (unsigned i=0;i<count_;++i) {
        const auto& ink=ink_[i];
        DuiElement_Fill_orig(element_,dc_,ink.color,ink.rect.left,ink.rect.top,
            ink.rect.right,ink.rect.bottom,ink.alpha);
    }
    count_=0;
}
bool Border::Paint() {
    // Keep native layout and colors; replace only a uniform opaque frame.
    for (unsigned i=0;i<count_;++i)
        if (ink_[i].color!=ink_[0].color || (!ink_[i].alpha && (ink_[i].color>>24)!=255))
            return false;
    std::lock_guard<std::mutex> lock(g_focusRectGdipMutex);
    if (!FocusRectEnsureGdipLocked()) return false;
    using namespace Gdiplus;
    const UINT dpi=DpiForPaintHdc(dc_);
    const int thickness=inner_->left-outer_.left;
    if (thickness<=0 || inner_->top-outer_.top!=thickness ||
        outer_.right-inner_->right!=thickness || outer_.bottom-inner_->bottom!=thickness)
        return false;
    const float stroke=static_cast<float>(thickness),half=stroke*.5f;
    const RectF bounds(outer_.left+half,outer_.top+half,
        outer_.right-outer_.left-stroke,outer_.bottom-outer_.top-stroke);
    if (bounds.Width<=0 || bounds.Height<=0) return false;
    Graphics graphics(dc_);
    GraphicsPath path;
    FocusRectAddRoundedPath(path,bounds,(std::max)(.5f,WinUI::OverlayCornerRadius*dpi/96.f-half));
    const COLORREF native=ink_[0].color&0xFFFFFF;
    Pen pen(Color(255,GetRValue(native),GetGValue(native),GetBValue(native)),stroke);
    return graphics.SetSmoothingMode(SmoothingModeAntiAlias8x8)==Ok &&
        graphics.SetPixelOffsetMode(PixelOffsetModeHalf)==Ok &&
        graphics.DrawPath(&pen,&path)==Ok;
}
// DirectUser repaints each segment independently. Recompute the holder in
// that segment's coordinates instead of relying on a parent's paint stack.
static bool HolderRect(void* element,LPCRECT rect,RECT* holder,bool* descendant) {
    if (!element || !rect || !Enabled()) return false;
    const ATOM id=FindAtomW(L"BarchartMemoryHolder");
    if (!id) return false;
    const ATOM ownId=DuiElement_GetID_orig(element);
    if (!ownId) return false;
    if (ownId!=id && ownId!=FindAtomW(L"BarchartInuse") &&
        ownId!=FindAtomW(L"BarchartModified") && ownId!=FindAtomW(L"BarchartStandby") &&
        ownId!=FindAtomW(L"BarchartFree")) return false;
    // PaintBackground receives the already-inset content rectangle.
    if (g_duiPaintElement==element && ShellCheckAnim::t_paintBounds)
        rect=ShellCheckAnim::t_paintBounds;
    LONGLONG x=0,y=0;
    for (int depth=0;element && depth<8;++depth) {
        if (DuiElement_GetID_orig(element)==id) {
            void* value=nullptr;
            const SIZE* extent=TaskManagerSidebar::getExtent(element,&value);
            const SIZE size=extent?*extent:SIZE{};
            if (value) DuiValue_Release_orig(value);
            const LONGLONG left=static_cast<LONGLONG>(rect->left)-x;
            const LONGLONG top=static_cast<LONGLONG>(rect->top)-y;
            if (size.cx<=0 || size.cy<=0 || left<LONG_MIN || top<LONG_MIN ||
                left+size.cx>LONG_MAX || top+size.cy>LONG_MAX) return false;
            *holder={static_cast<LONG>(left),static_cast<LONG>(top),
                static_cast<LONG>(left+size.cx),static_cast<LONG>(top+size.cy)};
            *descendant=depth!=0;return true;
        }
        void* value=nullptr;
        const POINT* location=TaskManagerSidebar::getLocation(element,&value);
        const bool valid=location!=nullptr;
        if (location) {x+=location->x;y+=location->y;}
        if (value) DuiValue_Release_orig(value);
        if (!valid) return false;
        void* parent=DuiElement_GetParent_orig(element);
        if (parent==element) return false;
        element=parent;
    }
    return false;
}
class Clip {
    HDC dc_;
    int saved_=0;
public:
    Clip(void* element,HDC dc,LPCRECT rect,bool backgroundOnly=false) : dc_(dc) {
        RECT holder;bool descendant=false;
        if (!dc || GetMapMode(dc)!=MM_TEXT || !HolderRect(element,rect,&holder,&descendant) ||
            (!descendant && !backgroundOnly)) return;
        const UINT dpi=DpiForPaintHdc(dc);
        const int inset=(std::max)(1,MulDiv(1,dpi,96));
        InflateRect(&holder,-inset,-inset);
        std::lock_guard<std::mutex> lock(g_focusRectGdipMutex);
        if (!FocusRectEnsureGdipLocked()) return;
        using namespace Gdiplus;
        using namespace Gdiplus::DllExports;
        // HRGN has binary coverage. Keep its corner inside the stroke's
        // antialias fringe instead of letting a fill erase partially lit pixels.
        GpPath* path=TaskManagerCharts::RoundedPath(
            {holder.left,holder.top,holder.right-holder.left,holder.bottom-holder.top},dpi);
        GpRegion* region=nullptr;GpGraphics* graphics=nullptr;HRGN clip=nullptr;
        if (path && GdipCreateRegionPath(path,&region)==Ok && GdipCreateFromHDC(dc,&graphics)==Ok &&
            GdipGetRegionHRgn(region,graphics,&clip)==Ok && clip) {
            saved_=SaveDC(dc);
            if (saved_ && ExtSelectClipRgn(dc,clip,RGN_AND)==ERROR) {
                RestoreDC(dc,saved_);saved_=0;
            }
        }
        if (clip) DeleteObject(clip);
        if (graphics) GdipDeleteGraphics(graphics);
        if (region) GdipDeleteRegion(region);
        if (path) GdipDeletePath(path);
    }
    ~Clip() {if(saved_) RestoreDC(dc_,saved_);}
    Clip(const Clip&)=delete;
    Clip& operator=(const Clip&)=delete;
};
} // namespace TaskManagerMemoryChart

static bool PaintTaskManagerChevron(HDC hdc, INT part, INT state, LPCRECT rect)
{
    return TaskManagerSidebar::PaintChevron(g_duiPaintElement, hdc, part, state, rect);
}

static bool TaskManagerLinkTextColor(HDC hdc, COLORREF* color)
{
    return TaskManagerSidebar::LinkColor(g_duiPaintElement, hdc, color);
}

namespace TaskManagerFocus {
struct SetupRange { ULONG_PTR begin = 0, end = 0; };
static SetupRange setupRanges[4];
static std::atomic<bool> ready{false};
struct Target { void* element = nullptr; RECT thickness{}; };
static thread_local Target targets[64]{};
static thread_local unsigned targetCount = 0;
static thread_local unsigned nextTarget = 0;
using SetThicknessFn = HRESULT(DUI_STDCALL*)(void*, int, int, int, int);
static SetThicknessFn setThicknessOriginal = nullptr;

static bool IsSetupCaller(ULONG_PTR address)
{
    for (const auto& range : setupRanges)
        if (address >= range.begin && address < range.end) return true;
    return false;
}

static const Target* FindTarget(void* element)
{
    if (!element || !targetCount) return nullptr;
    for (const auto& target : targets) if (target.element == element) return &target;
    return nullptr;
}

static bool HasTarget(void* element)
{
    return FindTarget(element) != nullptr;
}

static void Forget(void* element)
{
    if (!element || !targetCount) return;
    for (auto& target : targets) if (target.element == element) {
        target = {};
        --targetCount;
    }
}

static void ObserveThickness(void* element, ULONG_PTR caller, HRESULT result,
    int left, int top, int right, int bottom)
{
    if (!element || FAILED(result)) return;
    if (!IsSetupCaller(caller) || left < 0 || top < 0 || right < 0 || bottom < 0 ||
        !(left || top || right || bottom)) {
        Forget(element);
        return;
    }
    const Target updated{element,{left,top,right,bottom}};
    for (auto& target : targets) if (target.element == element) { target = updated; return; }
    for (auto& target : targets) if (!target.element) {
        target = updated;
        ++targetCount;
        return;
    }
    targets[nextTarget++ % ARRAYSIZE(targets)] = updated;
}

static HRESULT DUI_STDCALL SetThicknessHook(void* self, int left, int top, int right, int bottom)
{
    const ULONG_PTR caller = reinterpret_cast<ULONG_PTR>(__builtin_return_address(0));
    const HRESULT result = setThicknessOriginal(self, left, top, right, bottom);
    if (ready.load(std::memory_order_acquire) &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        g_duiElementLifetimeLive.load(std::memory_order_acquire) &&
        g_duserDeleteHandleLive.load(std::memory_order_acquire))
        ObserveThickness(self, caller, result, left, top, right, bottom);
    return result;
}

#if defined(_M_X64)
static bool TrySetupRange(HMODULE module, ULONG_PTR address, SetupRange* result)
{
    if (!module || !address || !result) return false;
    DWORD64 base = 0;
    const auto* unwind = RtlLookupFunctionEntry(address, &base, nullptr);
    if (!unwind || base != reinterpret_cast<DWORD64>(module) ||
        base + unwind->BeginAddress != address || unwind->EndAddress <= unwind->BeginAddress)
        return false;
    *result = {address,static_cast<ULONG_PTR>(base + unwind->EndAddress)};
    return true;
}
#endif

static bool ResolveSetupRanges()
{
#if defined(_M_X64)
    using SetupFn = void(__cdecl*)(void*);
    SetupFn functions[4]{};
    // taskmgr.exe
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{L"void __cdecl SetBorderUponNavigatingIntoElement(class DirectUI::Element *)"},
            &functions[0], nullptr, true},
        {{L"private: void __cdecl AtmView::SetBorderUponNavigationForColumnHeader(void)"},
            &functions[1], nullptr, true},
        {{L"private: void __cdecl AtmView::SetBorderUponNavigationForListRow(void)"},
            &functions[2], nullptr, true},
        {{L"private: void __cdecl AtmView::SetBorderUponNavigationForListRowWithColumnTraversal(void)"},
            &functions[3], nullptr, true},
    };
    const HMODULE module = GetModuleHandleW(nullptr);
    if (!module || !WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks))) return false;
    SetupRange resolved[4]{};
    for (unsigned i=0; i<ARRAYSIZE(functions); ++i) {
        if (!functions[i]) return false;
        // Validate each actual function's unwind range, never a guessed byte
        // window or Windows-version-specific offset around its symbol.
        if (!TrySetupRange(module,reinterpret_cast<ULONG_PTR>(functions[i]),&resolved[i]))
            return false;
    }
    std::copy(std::begin(resolved), std::end(resolved), std::begin(setupRanges));
    return true;
#else
    // The Taskmgr methods and unwind-range validation above are verified for
    // x64. Other architectures retain native navigation borders.
    return false;
#endif
}

static bool OwnRowRect(void* element, RECT* rect, RECT* selectorBounds = nullptr)
{
    if (!TaskManagerSidebar::findDescendent || !TaskManagerSidebar::getExtent ||
        !TaskManagerSidebar::getLocation || !DuiElement_GetParent_orig ||
        !DuiElement_GetClass_orig || !DuiValue_Release_orig)
        return false;
    void* value = nullptr;
    const wchar_t* style = DuiElement_GetClass_orig(element, &value);
    const bool row = style && (wcscmp(style,L"TmViewItemClass")==0 ||
        wcscmp(style,L"TmChildViewItemClass")==0 ||
        wcscmp(style,L"TmParentViewItemSelectorClass")==0 ||
        wcscmp(style,L"TmChildViewItemSelectorClass")==0);
    if (value) DuiValue_Release_orig(value);
    if (!row) return false;
    const ATOM id = FindAtomW(L"TmViewRow");
    void* content = id ? TaskManagerSidebar::findDescendent(element,id) : nullptr;
    if (!content) return false;
    value = nullptr;
    const SIZE* extent = TaskManagerSidebar::getExtent(content,&value);
    const int height = extent ? extent->cy : 0;
    if (value) DuiValue_Release_orig(value);
    if (height <= 0) return false;
    void* selector = DuiElement_GetParent_orig(content);
    int selectorWidth = 0;
    if (selectorBounds && TaskManagerSidebar::Classify(selector) == TaskManagerSidebar::RowKind::List) {
        value = nullptr;
        const SIZE* size = TaskManagerSidebar::getExtent(selector,&value);
        selectorWidth = size ? size->cx : 0;
        if (value) DuiValue_Release_orig(value);
    }
    const RECT original = *rect;
    LONGLONG top = 0, left = 0;
    void* current = content;
    for (int depth=0; current && current!=element && depth<3; ++depth) {
        value = nullptr;
        const POINT* location = TaskManagerSidebar::getLocation(current,&value);
        const int y = location ? location->y : -1;
        const int x = location ? location->x : 0;
        if (value) DuiValue_Release_orig(value);
        if (y < 0) return false;
        top += y;
        if (current != content) left += x;
        current = DuiElement_GetParent_orig(current);
    }
    if (current != element || top + height > static_cast<LONGLONG>(rect->bottom)-rect->top)
        return false;
    rect->top += static_cast<LONG>(top);
    rect->bottom = rect->top + height;
    if (selectorBounds) {
        *selectorBounds = *rect;
        if (selectorWidth > 0 && left >= 0 &&
            left + selectorWidth <= static_cast<LONGLONG>(original.right)-original.left) {
            selectorBounds->left = original.left + static_cast<LONG>(left);
            selectorBounds->right = selectorBounds->left + selectorWidth;
        }
    }
    return true;
}

static RECT VisualRect(void* element, HDC hdc, const RECT& rect, LPCRECT thickness)
{
    RECT visual = rect;
    RECT selector = rect;
    const bool listRow = OwnRowRect(element, &visual, &selector);
    if (listRow && TaskManagerSidebar::Enabled()) {
        const UINT dpi = DpiForPaintHdc(hdc);
        visual = TaskManagerSidebar::BackplateRect(selector,dpi,1);
        // The outline uses the actual selector, not the wider native owner.
        // Leave only its strokes' width outside the leading selection pill.
        const ModernFocusMetrics metrics = ModernFocusMetricsForDc(hdc);
        const LONG gap = static_cast<LONG>(metrics.outer + metrics.inner);
        visual.left = (std::max)(rect.left,visual.left-gap);
        visual.right = (std::min)(rect.right,visual.right+gap);
    } else if (thickness && listRow) {
        visual.top = (std::max)(rect.top,visual.top-(std::max)(0L,thickness->top));
        visual.bottom = (std::min)(rect.bottom,visual.bottom+(std::max)(0L,thickness->bottom));
    } else if (!thickness && TaskManagerSidebar::Enabled() &&
        TaskManagerSidebar::IsButton(element)) {
        visual = TaskManagerSidebar::BackplateRect(visual, DpiForPaintHdc(hdc),2);
        visual.left = rect.left;
        visual.right = rect.right;
    }
    return visual;
}

static bool AncestorVisualRect(void* element, HDC dc, LPCRECT rect, RECT* visual)
{
    if (!element || !dc || !rect || !targetCount || g_settings.ModernFocusRect != 0 ||
        !ready.load(std::memory_order_acquire) ||
        g_directUiUnloading.load(std::memory_order_acquire) ||
        g_roundedSelectionHighContrast.load(std::memory_order_acquire) ||
        !g_duiElementLifetimeLive.load(std::memory_order_acquire) ||
        !g_duserDeleteHandleLive.load(std::memory_order_acquire) ||
        !DuiElement_GetParent_orig || !DuiValue_Release_orig ||
        !TaskManagerSidebar::getLocation || !TaskManagerSidebar::getExtent)
        return false;
    LONGLONG x = 0, y = 0;
    for (int depth = 0; element && depth < 12; ++depth) {
        void* value = nullptr;
        const POINT* location = TaskManagerSidebar::getLocation(element,&value);
        const bool valid = location != nullptr;
        if (location) { x += location->x; y += location->y; }
        if (value) DuiValue_Release_orig(value);
        if (!valid) return false;
        void* parent = DuiElement_GetParent_orig(element);
        if (parent == element) return false;
        element = parent;
        if (const auto* target = FindTarget(element)) {
            value = nullptr;
            const SIZE* extent = TaskManagerSidebar::getExtent(element,&value);
            const SIZE size = extent ? *extent : SIZE{};
            if (value) DuiValue_Release_orig(value);
            const LONGLONG left = static_cast<LONGLONG>(rect->left)-x;
            const LONGLONG top = static_cast<LONGLONG>(rect->top)-y;
            if (size.cx <= 0 || size.cy <= 0 || left < LONG_MIN || top < LONG_MIN ||
                left + size.cx > LONG_MAX || top + size.cy > LONG_MAX)
                return false;
            *visual = VisualRect(element,dc,
                {static_cast<LONG>(left),static_cast<LONG>(top),
                 static_cast<LONG>(left+size.cx),static_cast<LONG>(top+size.cy)},
                &target->thickness);
            RECT overlap;
            return IntersectRect(&overlap,rect,visual) != FALSE;
        }
    }
    return false;
}

// DirectUser paints sibling display nodes after their parent's Element::Paint.
// Reserve only the existing focus ink while a descendant fills its background;
// no repeated alpha blending and no changes to text, hit testing or layout.
class ChildBackgroundClip {
    HDC dc_;
    int saved_ = 0;
public:
    static int Begin(void* element, HDC dc, LPCRECT rect) {
        RECT visual;
        if (!AncestorVisualRect(element,dc,rect,&visual)) return 0;
        int saved = 0;
        if (HRGN ink = ModernFocusInkRegion(dc,visual)) {
            saved = SaveDC(dc);
            if (saved && ExtSelectClipRgn(dc,ink,RGN_DIFF) == ERROR) {
                RestoreDC(dc,saved);
                saved = 0;
            }
            DeleteObject(ink);
        }
        return saved;
    }
    ChildBackgroundClip(void* element, HDC dc, LPCRECT rect) : dc_(dc),saved_(Begin(element,dc,rect)) {}
    ~ChildBackgroundClip() { if (saved_) RestoreDC(dc_,saved_); }
    ChildBackgroundClip(const ChildBackgroundClip&) = delete;
    ChildBackgroundClip& operator=(const ChildBackgroundClip&) = delete;
};

} // namespace TaskManagerFocus

static int BeginTaskManagerFocusBackgroundClip(void* element, HDC hdc, LPCRECT rect)
{
    return TaskManagerFocus::ChildBackgroundClip::Begin(element,hdc,rect);
}

static bool TaskManagerNavigationBorderActive(void* element)
{
    return g_settings.ModernFocusRect >= 0 &&
        TaskManagerFocus::ready.load(std::memory_order_acquire) &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        g_duiElementLifetimeLive.load(std::memory_order_acquire) &&
        g_duserDeleteHandleLive.load(std::memory_order_acquire) &&
        TaskManagerFocus::HasTarget(element);
}

using DuiElementPaintFocusRect_t = void(DUI_STDCALL*)(void*, HDC, LPCRECT, LPCRECT);
static DuiElementPaintFocusRect_t DuiElement_PaintFocusRect_orig = nullptr;

// The ordinary DirectUI focus path and navigation's property-based borders
// share the modern/hidden policy, independently of rounded buttons.
static bool PaintTaskManagerFocus(void* element, HDC hdc, LPCRECT rect, LPCRECT clip,LPCRECT thickness)
{
    if (!hdc || !rect || g_settings.ModernFocusRect < 0 ||
        g_roundedSelectionHighContrast.load(std::memory_order_acquire))
        return false;
    if (g_settings.ModernFocusRect == 1)
        return true;
    const RECT visual = TaskManagerFocus::VisualRect(element,hdc,*rect,thickness);
    const int saved = SaveDC(hdc);
    if (!saved)
        return false;
    IntersectClipRect(hdc, visual.left, visual.top, visual.right, visual.bottom);
    if (clip)
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);
    const bool painted = DrawModernFocusRect(hdc, &visual);
    RestoreDC(hdc, saved);
    return painted;
}

static void DUI_STDCALL DuiElement_PaintFocusRect_hook(
    void* self, HDC hdc, LPCRECT rect, LPCRECT clip)
{
    if (TaskManagerPaintScope() && PaintTaskManagerFocus(self, hdc, rect, clip))
        return;
    DuiElement_PaintFocusRect_orig(self, hdc, rect, clip);
}

static Microsoft::WRL::ComPtr<IDWriteFactory> g_glyphDwFactory;
static Microsoft::WRL::ComPtr<IDWriteTextFormat> g_glyphDwFmt;
static int g_glyphDwFmtSize = 0;
static std::mutex g_glyphDwMutex;

static IDWriteFactory* EnsureGlyphDWFactoryLocked() {
    if (g_glyphDwFactory) return g_glyphDwFactory.Get();
    IDWriteFactory* raw = nullptr;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&raw))) || !raw)
        return nullptr;
    g_glyphDwFactory.Attach(raw);
    return g_glyphDwFactory.Get();
}

static Microsoft::WRL::ComPtr<IDWriteTextFormat> GlyphDWFormatEnsure(int size) {
    std::lock_guard<std::mutex> lock(g_glyphDwMutex);
    if (g_glyphDwFmt && g_glyphDwFmtSize == size) return g_glyphDwFmt;
    // No Segoe icon font installed at all (see GlyphDetectFont) -- fail
    // cleanly instead of rendering tofu with a hardcoded name we already
    // know doesn't exist on this system.
    if (!g_glyphFontName || !*g_glyphFontName)
        return {};
    IDWriteFactory* dw = EnsureGlyphDWFactoryLocked();
    if (!dw) return {};
    Microsoft::WRL::ComPtr<IDWriteTextFormat> format;
    if (FAILED(dw->CreateTextFormat(g_glyphFontName, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, float(size), L"", &format)) || !format)
        return {};
    format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_glyphDwFmt = format;
    g_glyphDwFmtSize = size;
    return format;
}

static bool DrawGlyphDW(HDC hdc, const RECT& rc, COLORREF cr, const wchar_t* glyph, int size, float extraScale, float rotationDegrees) {
    if (!g_d2dFactory || !glyph || !*glyph) return false;
    auto fmt = GlyphDWFormatEnsure(size);
    if (!fmt) return false;

    Microsoft::WRL::ComPtr<ID2D1DCRenderTarget> rt;
    {
        ID2D1DCRenderTarget* raw = nullptr;
        RECT rcCopy = rc;
        if (FAILED(CreateBoundD2DRenderTarget(hdc, &rcCopy, g_d2dFactory, &raw)) || !raw) return false;
        rt.Attach(raw);
    }
    const float w = float(rc.right - rc.left);
    const float h = float(rc.bottom - rc.top);
    const D2D1_COLOR_F clr = {
        GetRValue(cr) / 255.f, GetGValue(cr) / 255.f, GetBValue(cr) / 255.f, 1.0f };
    rt->BeginDraw();
    D2D1::Matrix3x2F transform = D2D1::Matrix3x2F::Identity();
    bool hasTransform = false;
    if (extraScale != 1.0f) {
        transform = transform * D2D1::Matrix3x2F::Scale(
            D2D1::SizeF(extraScale, extraScale), D2D1::Point2F(w / 2.0f, h / 2.0f));
        hasTransform = true;
    }
    if (rotationDegrees != 0.0f) {
        transform = transform * D2D1::Matrix3x2F::Rotation(
            rotationDegrees, D2D1::Point2F(w / 2.0f, h / 2.0f));
        hasTransform = true;
    }
    if (hasTransform) rt->SetTransform(transform);
    if (ID2D1SolidColorBrush* brush = GetCachedSolidBrush(rt.Get(), clr)) {
        rt->DrawTextW(glyph, (UINT32)wcslen(glyph), fmt.Get(),
            D2D1::RectF(0, 0, w, h), brush);
    } else {
        rt->EndDraw();
        return false;
    }
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    HRESULT hr = rt->EndDraw();
    if (hr == D2DERR_RECREATE_TARGET) {
        rt.Reset();
        CachedTlsRTRecreate();
        return false;
    }
    return SUCCEEDED(hr);
}

static void GlyphDetectFont() {
    LPCWSTR face = GetIconFontFaceWithFallback();
    g_glyphFontName = face ? face : L"";
}

// ── DirectWrite text (DirectWriteText setting) ──────────────────────────
// DirectUI pages draw their strings with DrawTextW inside
// Element::PaintStringContent; the lists' cells with DrawTextW and the
// headers' labels with DrawThemeTextEx while they paint. Each is drawn with
// the shell text renderer in native dialog layout, with
// tabular figures.

static bool TaskManagerTextEnabled()
{
    return (g_settings.TaskManagerTextDirectWrite || TaskManagerMica::Enabled()) &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire);
}

// A list's or header's messages that can repaint it synchronously.
static bool TaskManagerTextScopeMessage(LegacyRebarTextKind kind, UINT msg)
{
    switch (msg) {
    case WM_PAINT: case WM_PRINT: case WM_PRINTCLIENT: case WM_ERASEBKGND:
    case WM_SIZE: case WM_WINDOWPOSCHANGED:
    case WM_MOUSEMOVE: case WM_MOUSELEAVE:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
    case WM_KEYDOWN: case WM_KEYUP: case WM_CHAR:
    case WM_SETFOCUS: case WM_KILLFOCUS: case WM_ENABLE: case WM_SETFONT:
    case WM_UPDATEUISTATE: case WM_CHANGEUISTATE: case WM_TIMER:
    case WM_CAPTURECHANGED: case WM_CANCELMODE:
    case WM_VSCROLL: case WM_HSCROLL: case WM_MOUSEWHEEL:
        return true;
    }
    return TaskManagerListVisualMessage(kind, msg);
}

class TaskManagerTextScope {
public:
    TaskManagerTextScope(HWND hwnd, LegacyRebarTextKind kind, UINT msg)
    {
        if (kind == LegacyRebarTextKind::None || !TaskManagerTextEnabled() ||
            !TaskManagerTextScopeMessage(kind, msg))
            return;
        const unsigned depth = g_legacyRebarTextPaintDepth++;
        if (depth < ARRAYSIZE(g_legacyRebarTextPaints))
            g_legacyRebarTextPaints[depth] = {hwnd, kind};
        pushed_ = true;
    }
    ~TaskManagerTextScope()
    {
        if (!pushed_ || !g_legacyRebarTextPaintDepth)
            return;
        if (--g_legacyRebarTextPaintDepth < ARRAYSIZE(g_legacyRebarTextPaints))
            g_legacyRebarTextPaints[g_legacyRebarTextPaintDepth] = {};
    }
    TaskManagerTextScope(const TaskManagerTextScope&) = delete;
    TaskManagerTextScope& operator=(const TaskManagerTextScope&) = delete;
private:
    bool pushed_ = false;
};

// The kind of text a DC paints now: the DirectUI string DC, or the
// innermost list or header scope when the DC is that window's or a memory DC.
static LegacyRebarTextKind TaskManagerTextForDc(HDC hdc)
{
    if (!hdc || g_legacyRebarTextNative || g_glowEntry || !TaskManagerTextEnabled())
        return LegacyRebarTextKind::None;
    if (hdc == g_taskManagerDuiTextDC)
        return LegacyRebarTextKind::TaskManagerDirectUi;
    if (TaskManagerMica::Enabled() && g_duiPaintElement && TaskManagerPaintScope() &&
        TaskManagerMica::PaintScope(hdc))
        return LegacyRebarTextKind::TaskManagerDirectUi;
    const unsigned depth = g_legacyRebarTextPaintDepth;
    if (!depth || depth > ARRAYSIZE(g_legacyRebarTextPaints))
        return LegacyRebarTextKind::None;
    const auto paint = g_legacyRebarTextPaints[depth - 1];
    const HWND dcWindow = WindowFromDC(hdc);
    return !dcWindow || dcWindow == paint.hwnd ? paint.kind : LegacyRebarTextKind::None;
}

// Render the selected native font as coverage. DTT_COMPOSITED with a
// callback can give the entire layout rectangle foreground-colored alpha;
// white-on-black coverage keeps its padding fully transparent instead.
static bool TryDrawTaskManagerCompositedText(HDC dc, LPCWSTR text, int count,
    LPCRECT rect, UINT flags, INT* result, COLORREF color,
    const ShellTextExtPlacement* placement)
{
    if (!TaskManagerMica::Enabled() || !DrawTextW_orig || !ExtTextOutW_orig ||
        GetGraphicsMode(dc) != GM_COMPATIBLE || GetLayout(dc) != 0 ||
        (GetTextAlign(dc) & TA_UPDATECP))
        return false;
    RECT output = *rect;
    if (flags & DT_NOCLIP) {
        RECT measure = *rect;
        if (!DrawTextW_orig(dc, text, count, &measure, flags | DT_CALCRECT))
            return false;
        const LONG width = std::max(rect->right - rect->left, measure.right - measure.left);
        if (flags & DT_RIGHT)
            output.left = output.right - width;
        else if (flags & DT_CENTER) {
            output.left = (rect->left + rect->right - width) / 2;
            output.right = output.left + width;
        } else
            output.right = output.left + width;
        output.bottom = std::max(output.bottom, measure.bottom);
        InflateRect(&output, 3, 2);
    }
    const int width = output.right - output.left, height = output.bottom - output.top;
    if (width <= 0 || height <= 0 || width > 4096 || height > 512)
        return false;
    const HFONT font = static_cast<HFONT>(GetCurrentObject(dc, OBJ_FONT));
    if (!font || color==CLR_INVALID) return false;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    struct Surface {
        HDC dc = nullptr;
        HBITMAP bitmap = nullptr;
        HGDIOBJ oldBitmap = nullptr;
        HGDIOBJ oldFont = nullptr;
        ~Surface() {
            if (oldFont && oldFont != HGDI_ERROR) SelectObject(dc, oldFont);
            if (oldBitmap && oldBitmap != HGDI_ERROR) SelectObject(dc, oldBitmap);
            if (dc) DeleteDC(dc);
            if (bitmap) DeleteObject(bitmap);
        }
    } surface;
    void* bits = nullptr;
    surface.bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    surface.dc = surface.bitmap ? CreateCompatibleDC(dc) : nullptr;
    if (!surface.dc || !bits) return false;
    surface.oldBitmap = SelectObject(surface.dc, surface.bitmap);
    surface.oldFont = SelectObject(surface.dc, font);
    if (!surface.oldBitmap || surface.oldBitmap == HGDI_ERROR ||
        !surface.oldFont || surface.oldFont == HGDI_ERROR) return false;
    std::fill_n(static_cast<DWORD*>(bits), static_cast<size_t>(width) * height, 0u);
    SetTextAlign(surface.dc, placement ? placement->textAlign : GetTextAlign(dc));
    SetTextCharacterExtra(surface.dc, GetTextCharacterExtra(dc));
    SetBkMode(surface.dc, TRANSPARENT);
    SetTextColor(surface.dc, RGB(255,255,255));
    SetBkColor(surface.dc, RGB(0,0,0));
    RECT local = *rect;
    OffsetRect(&local, -output.left, -output.top);
    const bool previousNative = g_legacyRebarTextNative;
    const bool previousGlow = g_glowEntry;
    g_legacyRebarTextNative = g_glowEntry = true;
    BOOL drawn=FALSE;
    INT nativeResult=0;
    if (placement) {
        drawn=ExtTextOutW_orig(surface.dc,placement->x-output.left,placement->y-output.top,
            (flags & DT_RTLREADING)?ETO_RTLREADING:0,nullptr,text,count,nullptr);
        nativeResult=rect->bottom-rect->top;
    } else {
        nativeResult=DrawTextW_orig(surface.dc,text,count,&local,flags);
        drawn=nativeResult!=0;
    }
    g_legacyRebarTextNative = previousNative;
    g_glowEntry = previousGlow;
    if (!drawn || !GdiFlush()) return false;
    auto* pixels=static_cast<DWORD*>(bits);
    for (size_t i=0,n=static_cast<size_t>(width)*height;i<n;++i) {
        const DWORD p=pixels[i];
        const BYTE coverage=static_cast<BYTE>((((p>>16)&255)+((p>>8)&255)+(p&255)+1)/3);
        pixels[i]=TaskManagerMica::PremultipliedPixel(color,coverage);
    }
    const BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
    if (!AlphaBlend_orig(dc,output.left,output.top,width,height,surface.dc,0,0,width,height,blend))
        return false;
    *result = nativeResult;
    return true;
}

static bool TryDrawTaskManagerText(HDC hdc, LegacyRebarTextKind kind, LPCWSTR text, int count,
    LPCRECT rect, UINT flags, INT* result, COLORREF themedColor = CLR_INVALID,
    const ShellTextExtPlacement* placement = nullptr, bool nativeRectClip = false)
{
    const bool preserveNativeAdvance = placement != nullptr;
    if (preserveNativeAdvance && !(flags & DT_SINGLELINE))
        return false;
    if (kind == LegacyRebarTextKind::None || !text || !rect || !result ||
        (flags & (DT_CALCRECT | DT_MODIFYSTRING | DT_PREFIXONLY | DT_TABSTOP |
                  DT_INTERNAL | DT_PATH_ELLIPSIS)))
        return false;
    // DirectUI draws its Fluent/MDL2 runs with GM_ADVANCED too. Normalize
    // its integer translation before either native composition or DWrite;
    // the former used to reject these runs before reaching this scope.
    LegacyDialogTextDcScope dcScope(hdc, kind);
    if (!dcScope.ready)
        return false;
    if (!g_settings.TaskManagerTextDirectWrite)
        return TryDrawTaskManagerCompositedText(hdc, text, count, rect, flags, result,
            themedColor != CLR_INVALID ? themedColor : GetTextColor(hdc), placement);
    if (TaskManagerMica::Enabled()) {
        LOGFONTW nativeFont{};
        bool nativeGlyph = GetObjectW(GetCurrentObject(hdc,OBJ_FONT),sizeof(nativeFont),&nativeFont) == sizeof(nativeFont) &&
            (nativeFont.lfCharSet == SYMBOL_CHARSET || wcsstr(nativeFont.lfFaceName,L"MDL2") ||
             wcsstr(nativeFont.lfFaceName,L"Fluent Icons") || !_wcsicmp(nativeFont.lfFaceName,L"Marlett") ||
             !_wcsicmp(nativeFont.lfFaceName,L"Wingdings") || !_wcsicmp(nativeFont.lfFaceName,L"Webdings"));
        const int length = count >= 0 ? count : static_cast<int>(wcslen(text));
        for (int i=0; !nativeGlyph && i<length; ++i)
            nativeGlyph = text[i] >= 0xE000 && text[i] <= 0xF8FF;
        // Symbols retain their selected native font, even when prose uses
        // DirectWrite. Composite their coverage instead of baking a solid
        // background into the leaf/pause/theme-glyph antialiasing.
        if (nativeGlyph)
            return TryDrawTaskManagerCompositedText(hdc,text,count,rect,flags,result,
                themedColor != CLR_INVALID ? themedColor : GetTextColor(hdc),placement);
    }
    // DrawText expands caption tabs; native dialog layout keeps them native.
    if (flags & DT_EXPANDTABS)
        flags &= ~DT_EXPANDTABS;
    const bool noLayoutClip = (flags & DT_NOCLIP) && LegacyRebarAllowsNoClip(kind, flags);
    if ((flags & DT_NOCLIP) && !noLayoutClip)
        return false;
    int length = count >= 0 ? count : static_cast<int>(wcslen(text));
    if (length <= 0)
        return false;
    LOGFONTW font = {};
    if (GetObjectW(GetCurrentObject(hdc, OBJ_FONT), sizeof(font), &font) != sizeof(font) ||
        font.lfCharSet == SYMBOL_CHARSET ||
        wcsstr(font.lfFaceName, L"MDL2") || wcsstr(font.lfFaceName, L"Fluent Icons") ||
        !_wcsicmp(font.lfFaceName, L"Marlett") ||
        !_wcsicmp(font.lfFaceName, L"Wingdings") ||
        !_wcsicmp(font.lfFaceName, L"Webdings") ||
        font.lfEscapement || font.lfOrientation ||
        GetGraphicsMode(hdc) != GM_COMPATIBLE || GetLayout(hdc) != 0 ||
        GetTextCharacterExtra(hdc) != 0)
        return false;
    bool mnemonic = false;
    for (int i = 0; i < length; ++i) {
        // Private-use glyphs and tabs keep the native path.
        if ((text[i] >= 0xE000 && text[i] <= 0xF8FF) || text[i] == L'\t' ||
            (preserveNativeAdvance && (text[i] == L'\r' || text[i] == L'\n')))
            return false;
        mnemonic |= text[i] == L'&' && !(flags & DT_NOPREFIX);
    }
    std::wstring caption;
    if (mnemonic) {
        // Hidden prefixes are stripped; visible underlines stay native.
        if (!(flags & DT_HIDEPREFIX) || placement)
            return false;
        size_t accelerator = SIZE_MAX;
        caption = StripMnemonicPrefix(text, length, flags, &accelerator);
        if (caption.empty())
            return false;
        text = caption.c_str();
        length = static_cast<int>(caption.size());
        flags |= DT_NOPREFIX;
    }
    const COLORREF originalColor = GetTextColor(hdc);
    const COLORREF color = themedColor != CLR_INVALID ? themedColor : originalColor;
    if (color == CLR_INVALID || !EnsureD2DFactory())
        return false;
    // ETO_CLIPPED is an explicit native rectangle, not just a glyph cell.
    const int verticalInkPad = nativeRectClip ? 0 : (std::max)(1, static_cast<int>(std::floor(
        1.5f * DpiForPaintHdc(hdc) / USER_DEFAULT_SCREEN_DPI)));
    const bool previousNative = g_legacyRebarTextNative;
    g_legacyRebarTextNative = true;
    if (color != originalColor)
        SetTextColor(hdc, color);
    bool drawn = false;
    if (noLayoutClip) {
        RECT measure = *rect;
        const INT nativeHeight = DrawTextW(hdc, text, length, &measure, flags | DT_CALCRECT);
        if (nativeHeight > 0) {
            INT drawnHeight = 0;
            drawn = DrawShellItemTextDWrite(hdc, text, length, rect, flags, 2, &drawnHeight,
                0, 0.0f, nullptr, false, true, false, true);
            if (drawn)
                *result = nativeHeight;
        }
    } else {
        drawn = DrawShellItemTextDWrite(hdc, text, length, rect, flags, 2, result,
            0, 0.0f, placement, true, false, preserveNativeAdvance, true, verticalInkPad);
    }
    if (color != originalColor)
        SetTextColor(hdc, originalColor);
    g_legacyRebarTextNative = previousNative;
    return drawn;
}

// Preserve native glyph indices, advances and alignment for symbol runs
// which cannot be laid out by DrawText/DirectWrite. White-on-black coverage
// becomes premultiplied text instead of carrying an assumed solid background.
static bool TryDrawTaskManagerNativeExtText(HDC dc, int x, int y, UINT options,
    LPCRECT clip, LPCWSTR text, UINT count, const INT* advances, COLORREF color)
{
    LegacyDialogTextDcScope dcScope(dc,LegacyRebarTextKind::TaskManagerDirectUi);
    if (!dcScope.ready) return false;
    if (!TaskManagerMica::Enabled() || !dc || !text || !count || count > 32768 ||
        color == CLR_INVALID || GetMapMode(dc) != MM_TEXT || GetGraphicsMode(dc) != GM_COMPATIBLE ||
        GetLayout(dc) != 0 || ((options & (ETO_CLIPPED | ETO_OPAQUE)) && !clip)) return false;
    RECT bounds{};
    if (!ExtTextOutTextBounds(dc,x,y,options,text,count,advances,&bounds) ||
        ((options & ETO_CLIPPED) && !IntersectRect(&bounds,&bounds,clip))) return false;
    const int width=bounds.right-bounds.left,height=bounds.bottom-bounds.top;
    if (width<=0 || height<=0 || width>4096 || height>512) return false;
    BITMAPINFO info{};
    info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=width;
    info.bmiHeader.biHeight=-height;
    info.bmiHeader.biPlanes=1;
    info.bmiHeader.biBitCount=32;
    struct Mask {
        HDC dc=nullptr;
        HBITMAP bitmap=nullptr;
        HGDIOBJ previousBitmap=nullptr,previousFont=nullptr;
        ~Mask() {
            if (previousFont && previousFont!=HGDI_ERROR) SelectObject(dc,previousFont);
            if (previousBitmap && previousBitmap!=HGDI_ERROR) SelectObject(dc,previousBitmap);
            if (dc) DeleteDC(dc);
            if (bitmap) DeleteObject(bitmap);
        }
    } mask;
    void* bits=nullptr;
    mask.bitmap=CreateDIBSection(nullptr,&info,DIB_RGB_COLORS,&bits,nullptr,0);
    mask.dc=mask.bitmap?CreateCompatibleDC(dc):nullptr;
    if (!mask.dc || !bits) return false;
    mask.previousBitmap=SelectObject(mask.dc,mask.bitmap);
    mask.previousFont=SelectObject(mask.dc,GetCurrentObject(dc,OBJ_FONT));
    if (!mask.previousBitmap || mask.previousBitmap==HGDI_ERROR ||
        !mask.previousFont || mask.previousFont==HGDI_ERROR) return false;
    auto* pixels=static_cast<DWORD*>(bits);
    std::fill_n(pixels,static_cast<size_t>(width)*height,0u);
    SetViewportOrgEx(mask.dc,-bounds.left,-bounds.top,nullptr);
    const UINT align=GetTextAlign(dc);
    SetTextAlign(mask.dc,align);
    SetTextCharacterExtra(mask.dc,GetTextCharacterExtra(dc));
    SetBkMode(mask.dc,TRANSPARENT);
    SetBkColor(mask.dc,RGB(0,0,0));
    SetTextColor(mask.dc,RGB(255,255,255));
    POINT current{};
    if ((align & TA_UPDATECP) && GetCurrentPositionEx(dc,&current))
        MoveToEx(mask.dc,current.x,current.y,nullptr);
    if ((options & ETO_OPAQUE) && !TaskManagerMica::PaintTextBackground(dc,clip,GetBkColor(dc)))
        return false;
    const bool previousNative=g_legacyRebarTextNative,previousGlow=g_glowEntry;
    g_legacyRebarTextNative=g_glowEntry=true;
    const BOOL drawn=ExtTextOutW_orig(mask.dc,x,y,options & ~ETO_OPAQUE,clip,text,count,advances);
    g_legacyRebarTextNative=previousNative;
    g_glowEntry=previousGlow;
    if (!drawn || !GdiFlush()) return false;
    if ((align & TA_UPDATECP) && GetCurrentPositionEx(mask.dc,&current))
        MoveToEx(dc,current.x,current.y,nullptr);
    for (size_t i=0,n=static_cast<size_t>(width)*height;i<n;++i) {
        const DWORD p=pixels[i];
        const BYTE coverage=static_cast<BYTE>((((p>>16)&255)+((p>>8)&255)+(p&255)+1)/3);
        pixels[i]=TaskManagerMica::PremultipliedPixel(color,coverage);
    }
    const BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
    return AlphaBlend_orig && AlphaBlend_orig(dc,bounds.left,bounds.top,width,height,mask.dc,
        bounds.left,bounds.top,width,height,blend)!=FALSE;
}

// Text a DirectUI page draws straight with ExtTextOutW (Performance's
// figures and their labels): laid out as DrawText would at its origin.
static bool TryDrawTaskManagerExtText(HDC hdc, LegacyRebarTextKind kind, int x, int y,
    UINT options, const RECT* clip, LPCWSTR text, UINT count, const INT* dx,
    COLORREF themedColor)
{
    if (kind == LegacyRebarTextKind::None || dx || (options & ETO_GLYPH_INDEX))
        return false;
    LegacyDialogTextDcScope dcScope(hdc, kind);
    if (!dcScope.ready)
        return false;
    const bool opaque = GetBkMode(hdc) == OPAQUE;
    constexpr UINT supported = ETO_CLIPPED | ETO_RTLREADING | ETO_IGNORELANGUAGE | ETO_OPAQUE;
    if (!text || !count || count > INT_MAX || (options & ~supported) ||
        (GetTextAlign(hdc) & TA_UPDATECP) || (!opaque && GetBkMode(hdc) != TRANSPARENT) ||
        ((options & ETO_CLIPPED) && !clip))
        return false;
    const UINT align = GetTextAlign(hdc);
    UINT format = DT_SINGLELINE | DT_TOP | DT_LEFT | DT_NOPREFIX;
    if ((options & ETO_RTLREADING) || (align & TA_RTLREADING))
        format |= DT_RTLREADING;
    const ShellTextExtPlacement placement = {x, y, align};
    RECT bounds = {};
    const RECT* nativeRect = clip;
    if (!(options & ETO_CLIPPED))
        clip = ExtTextOutTextBounds(hdc, x, y, options, text, count, nullptr, &bounds)
            ? &bounds : nullptr;
    if (!clip)
        return false;
    if ((options & ETO_OPAQUE) && nativeRect &&
        !TaskManagerMica::PaintTextBackground(hdc, nativeRect, GetBkColor(hdc)) &&
        !ExtTextOutW_orig(hdc, 0, 0, ETO_OPAQUE, nativeRect, nullptr, 0, nullptr))
        return false;
    if (opaque) {
        // The cell keeps its own solid color under the text.
        RECT background = {};
        if (!ExtTextOutTextBounds(hdc, x, y, options, text, count, nullptr, &background, false) ||
            ((options & ETO_CLIPPED) && !IntersectRect(&background, &background, clip)) ||
            (!TaskManagerMica::PaintTextBackground(hdc, &background, GetBkColor(hdc)) &&
             !ExtTextOutW_orig(hdc, 0, 0, ETO_OPAQUE, &background, nullptr, 0, nullptr)))
            return false;
    }
    INT result = 0;
    return TryDrawTaskManagerText(hdc, kind, text, static_cast<int>(count), clip, format,
        &result, themedColor, &placement, (options & ETO_CLIPPED) != 0);
}

// A header label: the theme's color and font, as DrawThemeTextEx would use.
static bool TryDrawTaskManagerThemeText(HTHEME theme, HDC hdc, LegacyRebarTextKind kind,
    int part, int state, LPCWSTR text, int count, LPCRECT rect, DWORD flags,
    const DTTOPTS* options)
{
    if (kind == LegacyRebarTextKind::None || (flags & DT_CALCRECT) ||
        (options && (options->dwSize != sizeof(DTTOPTS) ||
            (options->dwFlags & ~(DTT_TEXTCOLOR | DTT_COMPOSITED)))))
        return false;
    COLORREF color = CLR_INVALID;
    if (options && (options->dwFlags & DTT_TEXTCOLOR)) {
        color = options->crText;
    } else {
        const HRESULT hr = GetThemeColor(theme, part, state, TMT_TEXTCOLOR, &color);
        if (FAILED(hr)) {
            // A state without TextColor keeps the color already on the DC.
            if (hr != HRESULT_FROM_WIN32(ERROR_NOT_FOUND))
                return false;
            color = GetTextColor(hdc);
        }
    }
    INT result = 0;
    LOGFONTW font = {};
    const HRESULT fontHr = GetThemeFont(theme, hdc, part, state, TMT_FONT, &font);
    if (FAILED(fontHr)) {
        // A missing theme font means DrawThemeText uses the DC's own font.
        return fontHr == HRESULT_FROM_WIN32(ERROR_NOT_FOUND) &&
            TryDrawTaskManagerText(hdc, kind, text, count, rect, flags, &result, color);
    }
    LOGFONTW selected = {};
    if (GetObjectW(GetCurrentObject(hdc, OBJ_FONT), sizeof(selected), &selected) ==
            sizeof(selected) && memcmp(&font, &selected, sizeof(font)) == 0)
        return TryDrawTaskManagerText(hdc, kind, text, count, rect, flags, &result, color);
    HFONT themed = CreateFontIndirectW(&font);
    if (!themed)
        return false;
    const HGDIOBJ previous = SelectObject(hdc, themed);
    const bool drawn = previous && previous != HGDI_ERROR &&
        TryDrawTaskManagerText(hdc, kind, text, count, rect, flags, &result, color);
    if (previous && previous != HGDI_ERROR)
        SelectObject(hdc, previous);
    DeleteObject(themed);
    return drawn;
}

static VOID DUI_STDCALL DuiElement_PaintStringContent_hook(
    void* self, HDC hdc, LPCRECT rect, void* value, int flags)
{
    const HDC previous = g_taskManagerDuiTextDC;
    g_taskManagerDuiTextDC = self && hdc && TaskManagerTextEnabled() &&
        TaskManagerPaintScope() ? hdc : nullptr;
    DuiElement_PaintStringContent_orig(self, hdc, rect, value, flags);
    g_taskManagerDuiTextDC = previous;
}

static BOOL CALLBACK TaskManagerTextRedrawTop(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId())
        RedrawWindow(hwnd, nullptr, nullptr,
            RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    return TRUE;
}
// ── Ownership markers ───────────────────────────────────────────────────
// Win32 Modernizer leaves what carries these to this mod: Owner on the
// main window, CustomDraw on each list this mod paints.

static constexpr wchar_t kOwnerProp[] = L"TaskManagerModernizer.Owner";
static constexpr wchar_t kCustomDrawProp[] = L"TaskManagerModernizer.CustomDraw";

// Task Manager's light page and list surface.
static constexpr COLORREF kTaskManagerPageLight = RGB(0xFF, 0xFF, 0xFF);

static bool IsListViewWindow(HWND hwnd)
{
    wchar_t name[32];
    return hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) && !wcscmp(name, WC_LISTVIEWW);
}

// ── Scroll bars ─────────────────────────────────────────────────────────
// The Details and Services lists' own bars, and the ScrollBar controls
// DirectUI's pages host in CtrlNotifySink, take WinUI's thin bar.

static thread_local HWND t_scrollbarOwner = nullptr;

// The list or header painting on this thread (its WM_PAINT, or a WM_PRINT/
// WM_PRINTCLIENT capture such as smooth scrolling's), for its memory DCs.
class ScrollbarOwnerScope {
public:
    explicit ScrollbarOwnerScope(HWND owner) : previous_(t_scrollbarOwner)
    {
        if (owner)
            t_scrollbarOwner = owner;
    }
    ~ScrollbarOwnerScope() { t_scrollbarOwner = previous_; }
    ScrollbarOwnerScope(const ScrollbarOwnerScope&) = delete;
    ScrollbarOwnerScope& operator=(const ScrollbarOwnerScope&) = delete;
private:
    HWND previous_;
};

static bool IsPageScrollBar(HWND hwnd)
{
    wchar_t name[32];
    if (!hwnd || !GetClassNameW(hwnd, name, ARRAYSIZE(name)) || wcscmp(name, L"ScrollBar"))
        return false;
    HWND parent = GetParent(hwnd);
    return parent && GetClassNameW(parent, name, ARRAYSIZE(name)) &&
        !wcscmp(name, L"CtrlNotifySink") && InTaskManagerWindow(hwnd);
}

static void ObserveOwned(HWND hwnd);

static bool IsScrollbarOwner(HWND hwnd)
{
    return hwnd && g_settings.RoundedButtons &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        (GetPropW(hwnd, kCustomDrawProp) || IsPageScrollBar(hwnd));
}

static HWND ScrollbarOwnerFromDC(HDC dc)
{
    if (HWND hwnd = WindowFromDC(dc))
        return hwnd;
    return t_scrollbarOwner;
}

static bool IsScrollbarTheme(HTHEME theme)
{
    const std::wstring& cls = GetCachedThemeClass(theme);
    const size_t colon = cls.rfind(L':');
    return std::wstring_view(cls).substr(colon == std::wstring::npos ? 0 : colon + 1) ==
        L"ScrollBar";
}

// The surface every bar continues: Task Manager's pages and lists share it.
static COLORREF ScrollbarBackground(HWND, bool dark)
{
    return dark ? ExplorerDarkColor : kTaskManagerPageLight;
}

static bool PaintScrollbarPart(HWND owner, HDC hdc, int iPartId, int iStateId, LPCRECT pRect)
{
    const bool darkScrollbar = IsHwndDarkMode(owner);
    const COLORREF bg = ScrollbarBackground(owner, darkScrollbar);
    const UINT dpi = GetDpiForWindow(owner);
    const float scale = dpi ? static_cast<float>(dpi) / USER_DEFAULT_SCREEN_DPI : 1.f;
    // Opaque equivalents of WinUI's current scrollbar resources. WinUI
    // overlays translucent brushes; Win32 scrollbars consume layout, so
    // using their resolved solid colors avoids exposing the host surface.
    const COLORREF scrollbarForeground = darkScrollbar
        ? RGB(0x9D, 0x9D, 0x9D)  // SystemFillColorSolidNeutral
        : RGB(0x8A, 0x8A, 0x8A);
    const COLORREF scrollbarHover = darkScrollbar
        ? RGB(0x2E, 0x2E, 0x2E)  // solid AcrylicInApp approximation
        : RGB(0xF7, 0xF7, 0xF7);
    const COLORREF scrollbarActiveArrow = darkScrollbar
        ? RGB(0xCF, 0xCF, 0xCF)  // TextFillColorSecondary over hover
        : RGB(0x5E, 0x5E, 0x5E);
    const COLORREF scrollbarDisabled = darkScrollbar
        ? RGB(0x57, 0x57, 0x57)  // ControlStrongFillColorDisabled
        : RGB(0xAE, 0xAE, 0xAE);

    if (iPartId == SBP_GRIPPERVERT || iPartId == SBP_GRIPPERHORZ)
        return true;

    if (iPartId == SBP_SIZEBOX) {
        HBRUSH br = GetCachedSolidBrush(bg);
        if (!br) return false;
        return (TaskManagerMica::Enabled() && TaskManagerMica::WritePane(hdc, *pRect)) ||
            FillRect_orig(hdc, pRect, br) != 0;
    }

    const int w = pRect->right - pRect->left;
    const int h = pRect->bottom - pRect->top;
    if (w <= 0 || h <= 0) return true;

    // Track: the host surface. Whole-bar hover (SCRBS_HOT, sent here too
    // even though the cursor is over an arrow/thumb elsewhere) draws a pill
    // in the column the thumb occupies.
    if (iPartId == SBP_UPPERTRACKVERT || iPartId == SBP_LOWERTRACKVERT
     || iPartId == SBP_UPPERTRACKHORZ || iPartId == SBP_LOWERTRACKHORZ) {
        const bool isHot = (iStateId != SCRBS_NORMAL && iStateId != SCRBS_DISABLED);
        AtomicThemePaintBuffer paintBuffer(hdc, pRect, isHot);
        HDC paintDC = paintBuffer.GetDC();
        HBRUSH br = GetCachedSolidBrush(bg);
        if (!br) return false;
        if (!TaskManagerMica::Enabled() || !TaskManagerMica::WritePane(paintDC, *pRect))
            FillRect_orig(paintDC, pRect, br);
        if (isHot) {
            const bool isVert = iPartId == SBP_UPPERTRACKVERT || iPartId == SBP_LOWERTRACKVERT;
            RoundedHdcGdipDrawLock gdipLock;
            if (!gdipLock)
                return false;
            Gdiplus::Graphics graphics(paintDC);
            if (!BeginPartGraphicsGdip(graphics, pRect) ||
                !FillScrollbarHoverStrip(graphics, isVert, (FLOAT)w, (FLOAT)h, scale, scrollbarHover))
                return false;
        }
        paintBuffer.Commit();
        return true;
    }

    // Thumb: GDI+ rounded pill. The visible 2/6-DIP widths are what
    // WinUI's 8/12-DIP thumb produces after its transparent stroke.
    if (iPartId == SBP_THUMBBTNVERT || iPartId == SBP_THUMBBTNHORZ) {
        const bool isDisabled = iStateId == SCRBS_DISABLED;
        const bool isHot = iStateId != SCRBS_NORMAL && !isDisabled;
        AtomicThemePaintBuffer paintBuffer(hdc, pRect, isHot);
        HDC paintDC = paintBuffer.GetDC();
        HBRUSH br = GetCachedSolidBrush(bg);
        if (!br) return false;
        if (!TaskManagerMica::Enabled() || !TaskManagerMica::WritePane(paintDC, *pRect))
            FillRect_orig(paintDC, pRect, br);
        const bool isVert = iPartId == SBP_THUMBBTNVERT;
        const FLOAT thumbW = (isHot ? 6.f : 2.f) * scale;
        const COLORREF color = isDisabled ? scrollbarDisabled :
            (isHot
                ? BlendOverColor(scrollbarHover,
                    darkScrollbar ? RGB(255, 255, 255) : RGB(0, 0, 0),
                    darkScrollbar ? 0x8B / 255.f : 0x72 / 255.f)
                : scrollbarForeground);
        const FLOAT fw = (FLOAT)w;
        const FLOAT fh = (FLOAT)h;
        const FLOAT pad = 2.f * scale;
        const FLOAT edgeGap = 4.f * scale;
        const Gdiplus::RectF thumbRect = isVert
            ? Gdiplus::RectF(fw - thumbW - edgeGap, pad, thumbW, fh - 2.f * pad)
            : Gdiplus::RectF(pad, fh - thumbW - edgeGap, fw - 2.f * pad, thumbW);
        RoundedHdcGdipDrawLock gdipLock;
        if (!gdipLock)
            return false;
        Gdiplus::Graphics graphics(paintDC);
        if (!BeginPartGraphicsGdip(graphics, pRect))
            return false;
        const bool contentOK =
            (!isHot || FillScrollbarHoverStrip(graphics, isVert, fw, fh, scale, scrollbarHover)) &&
            FillScrollbarRoundedRect(graphics, thumbRect, thumbW * 0.5f, color);
        if (!contentOK)
            return false;
        paintBuffer.Commit();
        return true;
    }

    // Arrows: invisible in normal/disabled, chevron on hover/pressed.
    // States 17-20 are undocumented Windows 11 extras: the whole scrollbar
    // widens and reveals arrows together when the cursor is anywhere over it.
    if (iPartId == SBP_ARROWBTN) {
        const bool isDirectHot =
            iStateId == ABS_UPHOT || iStateId == ABS_DOWNHOT ||
            iStateId == ABS_LEFTHOT || iStateId == ABS_RIGHTHOT;
        const bool isInactive =
            iStateId == ABS_UPNORMAL || iStateId == ABS_DOWNNORMAL ||
            iStateId == ABS_LEFTNORMAL || iStateId == ABS_RIGHTNORMAL ||
            iStateId == ABS_UPDISABLED || iStateId == ABS_DOWNDISABLED ||
            iStateId == ABS_LEFTDISABLED || iStateId == ABS_RIGHTDISABLED;
        AtomicThemePaintBuffer paintBuffer(hdc, pRect, !isInactive);
        HDC paintDC = paintBuffer.GetDC();
        HBRUSH bgBr = GetCachedSolidBrush(bg);
        if (!bgBr) return false;
        if (!TaskManagerMica::Enabled() || !TaskManagerMica::WritePane(paintDC, *pRect))
            FillRect_orig(paintDC, pRect, bgBr);
        if (isInactive) {
            paintBuffer.Commit();
            return true;
        }
        const FLOAT fw = (FLOAT)w;
        const FLOAT fh = (FLOAT)h;
        const FLOAT hotThumbW = 6.f * scale;
        const FLOAT edgeGap = 4.f * scale;
        const bool isVertDir =
            (iStateId >= ABS_UPNORMAL && iStateId <= ABS_DOWNDISABLED) ||
            iStateId == 17 || iStateId == 18;
        // +0.4 logical px: measured against the thumb's actual position.
        const FLOAT cx = isVertDir ? fw - hotThumbW / 2.f - edgeGap + 0.4f * scale : fw / 2.f;
        const FLOAT cy = isVertDir ? fh / 2.f : fh - hotThumbW / 2.f - edgeGap;
        const bool isPressed =
            iStateId == ABS_UPPRESSED || iStateId == ABS_DOWNPRESSED ||
            iStateId == ABS_LEFTPRESSED || iStateId == ABS_RIGHTPRESSED;
        ScrollbarCapEdge capEdge;
        if ((iStateId >= ABS_UPNORMAL && iStateId <= ABS_UPDISABLED) || iStateId == 17)
            capEdge = ScrollbarCapEdge::Top;
        else if ((iStateId >= ABS_DOWNNORMAL && iStateId <= ABS_DOWNDISABLED) || iStateId == 18)
            capEdge = ScrollbarCapEdge::Bottom;
        else if ((iStateId >= ABS_LEFTNORMAL && iStateId <= ABS_LEFTDISABLED) || iStateId == 19)
            capEdge = ScrollbarCapEdge::Left;
        else
            capEdge = ScrollbarCapEdge::Right;
        // The cap keeps its hover color while pressed; only the glyph
        // changes, matching WinUI's arrow-button feedback.
        const COLORREF capColor = scrollbarHover;
        const COLORREF arrowClr = isPressed
            ? BlendOverColor(capColor, darkScrollbar ? RGB(255, 255, 255) : RGB(0, 0, 0),
                darkScrollbar ? 0xC5 / 255.f : 0x9E / 255.f)
            : (isDirectHot ? scrollbarActiveArrow : scrollbarForeground);
        {
            RoundedHdcGdipDrawLock gdipLock;
            if (!gdipLock)
                return false;
            Gdiplus::Graphics graphics(paintDC);
            if (!BeginPartGraphicsGdip(graphics, pRect) ||
                !FillScrollbarHoverCap(graphics, isVertDir, fw, fh, scale, capEdge, capColor))
                return false;
        }
        const wchar_t* glyph = nullptr;
        switch (capEdge) {
        case ScrollbarCapEdge::Top: glyph = L""; break;
        case ScrollbarCapEdge::Bottom: glyph = L""; break;
        case ScrollbarCapEdge::Left: glyph = L""; break;
        case ScrollbarCapEdge::Right: glyph = L""; break;
        }
        RECT glyphRect = *pRect;
        OffsetRect(&glyphRect, (int)std::lround(cx - fw * 0.5f), (int)std::lround(cy - fh * 0.5f));
        const int glyphSize = std::max(1, (int)std::lround(8.f * scale));
        if (!DrawGlyphDW(paintDC, glyphRect, arrowClr, glyph, glyphSize,
                isPressed ? 0.875f : 1.f, 0.f)) {
            RoundedHdcGdipDrawLock gdipLock;
            if (!gdipLock)
                return false;
            Gdiplus::Graphics graphics(paintDC);
            if (!BeginPartGraphicsGdip(graphics, pRect) ||
                !PaintScrollbarArrowFallbackGdip(graphics, capEdge, cx, cy, scale, isPressed, arrowClr))
                return false;
        }
        paintBuffer.Commit();
        return true;
    }
    return false;
}

static bool PaintScrollbarForTheme(HTHEME theme, HDC dc, int part, int state,
    LPCRECT rect, LPCRECT clip)
{
    if (!dc || !rect || part < SBP_ARROWBTN || part > SBP_SIZEBOX)
        return false;
    const HWND owner = ScrollbarOwnerFromDC(dc);
    if (!IsScrollbarOwner(owner) || !IsScrollbarTheme(theme))
        return false;
    ObserveOwned(owner);
    const int saved = SaveDC(dc);
    if (!saved)
        return false;
    int region = IntersectClipRect(dc, rect->left, rect->top, rect->right, rect->bottom);
    if (clip && region != ERROR && region != NULLREGION)
        region = IntersectClipRect(dc, clip->left, clip->top, clip->right, clip->bottom);
    const bool painted = region == NULLREGION || (region != ERROR &&
        PaintScrollbarPart(owner, dc, part, state, rect));
    RestoreDC(dc, saved);
    return painted;
}

// user32 sometimes fills the corner between the two bars without asking
// for SBP_SIZEBOX. Match only that exact non-client rectangle.
static bool IsScrollbarSizeBox(HWND owner, const RECT& rect)
{
    const LONG style = GetWindowLongW(owner, GWL_STYLE);
    if ((style & (WS_VSCROLL | WS_HSCROLL)) != (WS_VSCROLL | WS_HSCROLL))
        return false;
    const UINT dpi = GetDpiForWindow(owner);
    if (rect.right - rect.left != GetSystemMetricsForDpi(SM_CXVSCROLL, dpi) ||
        rect.bottom - rect.top != GetSystemMetricsForDpi(SM_CYHSCROLL, dpi))
        return false;
    SCROLLBARINFO vert{sizeof(vert)}, horz{sizeof(horz)};
    RECT win{};
    if (!GetWindowRect(owner, &win) ||
        !GetScrollBarInfo(owner, OBJID_VSCROLL, &vert) ||
        !GetScrollBarInfo(owner, OBJID_HSCROLL, &horz) ||
        ((vert.rgstate[0] | horz.rgstate[0]) & (STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN)))
        return false;
    const RECT corner{vert.rcScrollBar.left - win.left, horz.rcScrollBar.top - win.top,
                      vert.rcScrollBar.right - win.left, horz.rcScrollBar.bottom - win.top};
    return EqualRect(&rect, &corner);
}

static int WINAPI FillRect_hook(HDC dc, LPCRECT rect, HBRUSH brush)
{
    if (rect && TaskManagerMica::PaintScope(dc)) {
        COLORREF color = CLR_INVALID;
        const ULONG_PTR value = reinterpret_cast<ULONG_PTR>(brush);
        if (value && value <= COLOR_MENUBAR + 1)
            color = GetSysColor(static_cast<int>(value - 1));
        else {
            LOGBRUSH info{};
            if (GetObjectW(brush, sizeof(info), &info) == sizeof(info) && info.lbStyle == BS_SOLID)
                color = brush == GetStockObject(DC_BRUSH) ? GetDCBrushColor(dc) : info.lbColor;
        }
        if (TaskManagerMica::PaintBase(dc, rect, color))
            return TRUE;
    }
    if (rect && t_scrollbarOwner) {
        const HWND owner = ScrollbarOwnerFromDC(dc);
        if (IsScrollbarOwner(owner) && IsScrollbarSizeBox(owner, *rect)) {
            if (HBRUSH background = GetCachedSolidBrush(
                    ScrollbarBackground(owner, IsHwndDarkMode(owner))))
                brush = background;
        }
    }
    return FillRect_orig(dc, rect, brush);
}

static decltype(&BitBlt) BitBlt_orig = nullptr;
static BOOL WINAPI BitBlt_hook(HDC dc, int x, int y, int width, int height,
    HDC source, int sourceX, int sourceY, DWORD operation)
{
    const BOOL result = BitBlt_orig(dc, x, y, width, height, source, sourceX, sourceY, operation);
    if (result && TaskManagerMica::Enabled()) {
        if (HWND window = WindowFromDC(dc); window && InTaskManagerWindow(window))
            TaskManagerMicaSurface::Schedule(window);
    }
    return result;
}

static BOOL WINAPI AlphaBlend_hook(HDC dc, int x, int y, int w, int h,
    HDC source, int sx, int sy, int sw, int sh, BLENDFUNCTION function)
{
    BOOL result = FALSE;
    bool handled = false;
    if (!function.AlphaFormat && function.SourceConstantAlpha < 255 &&
        function.BlendOp == AC_SRC_OVER && !function.BlendFlags &&
        TaskManagerMica::PaintScope(dc) && TaskManagerPaintScope() &&
        GetMapMode(source) == MM_TEXT && GetGraphicsMode(source) == GM_COMPATIBLE &&
        GetLayout(source) == 0 && w > 0 && h > 0 && sw > 0 && sh > 0) {
        // Color-only sources often contain alpha 0. GDI blends their RGB but
        // can attenuate destination alpha: heatmaps and strokes then disappear
        // or get forced opaque by the later repair. Treat the source as opaque
        // before applying its requested SourceConstantAlpha to both channels.
        if (!function.SourceConstantAlpha) return TRUE;
        auto* state = TaskManagerMicaSurface::surface;
        handled = state && state->opaqueBlend.Blend(dc,x,y,w,h,source,sx,sy,sw,sh,function);
        if (handled) result = TRUE;
    }
    if (!handled) result = AlphaBlend_orig(dc,x,y,w,h,source,sx,sy,sw,sh,function);
    if (result && TaskManagerMica::Enabled()) {
        if (HWND owner = WindowFromDC(dc); owner && InTaskManagerWindow(owner))
            TaskManagerMicaSurface::Schedule(owner);
        else if (TaskManagerPaintScope() && TaskManagerMica::PaintScope(dc))
            TaskManagerMicaSurface::Schedule(g_tlsPaintHwnd);
    }
    return result;
}

// user32 paints a window's bars from these calls as well as from its
// messages: each runs as that window's scroll bar paint. A page's ScrollBar
// control is set up through them before it first paints (its thin bar can
// first appear in a fade on a memory DC), so it becomes this mod's here.
template <auto Api, typename Result, typename... Args>
struct ScrollbarApi {
    static inline Result (WINAPI* original)(HWND, Args...);
    static Result WINAPI Hook(HWND hwnd, Args... args)
    {
        if (hwnd && !GetPropW(hwnd, kCustomDrawProp) && IsPageScrollBar(hwnd))
            ObserveOwned(hwnd);
        ScrollbarOwnerScope scope(IsScrollbarOwner(hwnd) ? hwnd : nullptr);
        return original(hwnd, args...);
    }
};

template <auto Api, typename Result, typename... Args>
static void HookScrollbarApi(Result (WINAPI*)(HWND, Args...))
{
    // APIs can share a signature but each needs its own trampoline.
    using Hook = ScrollbarApi<Api, Result, Args...>;
    WindhawkUtils::SetFunctionHook(Api, Hook::Hook, &Hook::original);
}

static decltype(&GetThemeTransitionDuration) GetThemeTransitionDuration_orig = nullptr;
static HRESULT WINAPI GetThemeTransitionDuration_hook(
    HTHEME theme, int part, int from, int to, int property, DWORD* duration)
{
    if (duration && property == TMT_TRANSITIONDURATIONS &&
        part >= SBP_ARROWBTN && part <= SBP_UPPERTRACKVERT &&
        IsScrollbarOwner(t_scrollbarOwner) && IsScrollbarTheme(theme)) {
        *duration = 200;
        return S_OK;
    }
    return GetThemeTransitionDuration_orig(theme, part, from, to, property, duration);
}

// ── List metrics ────────────────────────────────────────────────────────
// After Registry Editor Modernizer's values list, a little more compact:
// 28-DIP rows with an 8-DIP gutter before the icon (a padded copy of the
// small image list, which the list keeps seeing as its own), and a 24-DIP
// column header.

static constexpr int kItemHeightDip = 28;
static constexpr int kListGutterDip = 8;
static constexpr int kListHeaderHeightDip = 24;

struct ListPadding {
    HWND list = nullptr;
    HIMAGELIST padded = nullptr;
    HIMAGELIST original = nullptr;
};
// Task Manager has two lists; a slot is freed when its list is released.
static ListPadding g_listPadding[4];
static std::mutex g_listPaddingMutex;
static thread_local bool t_listChangingPadding = false;
// Asks a list's own thread to set its padding (RequestListRowPadding):
// wParam enable, lParam refreshImages.
static UINT g_listPaddingMsg = 0;

static ListPadding* ListPaddingFor(HWND list, bool create)
{
    for (auto& slot : g_listPadding)
        if (slot.list == list)
            return &slot;
    if (create) {
        for (auto& slot : g_listPadding) {
            if (!slot.list) {
                slot.list = list;
                return &slot;
            }
        }
    }
    return nullptr;
}

// Copies the source's images [first, count) into the padded list, moved
// right by the gutter and centered in its row height.
static bool AppendPaddedImages(HIMAGELIST source, HIMAGELIST output, int first, int gutter)
{
    int cx = 0, cy = 0, width = 0, height = 0;
    const int count = ImageList_GetImageCount(source);
    if (count <= first)
        return true;
    if (count > 1024 || !ImageList_GetIconSize(source, &cx, &cy) ||
        !ImageList_GetIconSize(output, &width, &height) ||
        cx <= 0 || cy <= 0 || cx > 128 || cy > 128 || width < cx + gutter || height < cy)
        return false;
    const size_t size = static_cast<size_t>(width) * height;
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), width, -height, 1, 32, BI_RGB};
    void* bits = nullptr;
    HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    struct {
        BITMAPINFOHEADER header;
        RGBQUAD colors[2];
    } maskInfo{{sizeof(BITMAPINFOHEADER), width, -height, 1, 1, BI_RGB},
               {{0, 0, 0, 0}, {255, 255, 255, 0}}};
    void* maskBits = nullptr;
    HBITMAP mask = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&maskInfo),
                                   DIB_RGB_COLORS, &maskBits, nullptr, 0);
    const size_t maskStride = (static_cast<size_t>(width) + 31) / 32 * 4;
    HDC dc = CreateCompatibleDC(nullptr);
    const HGDIOBJ previous = dc && bitmap ? SelectObject(dc, bitmap) : nullptr;
    bool ok = previous && bits && mask && maskBits;
    if (ok) {
        // Two opaque draws recover alpha for legacy masked and 32-bit icons.
        auto* pixels = static_cast<DWORD*>(bits);
        std::vector<DWORD> black(size);
        for (int i = first; i < count && ok; ++i) {
            const int y = (height - cy) / 2;
            std::fill_n(pixels, size, 0xFF000000);
            ok = ImageList_Draw(source, i, dc, gutter, y, ILD_TRANSPARENT) != FALSE;
            GdiFlush();
            std::copy_n(pixels, size, black.begin());
            std::fill_n(pixels, size, 0xFFFFFFFF);
            ok = ok && ImageList_Draw(source, i, dc, gutter, y, ILD_TRANSPARENT) != FALSE;
            GdiFlush();
            auto* maskPixels = static_cast<BYTE*>(maskBits);
            std::fill_n(maskPixels, maskStride * height, BYTE{0});
            for (size_t px = 0; px < size; ++px) {
                const int alpha = 255 - std::clamp(
                    static_cast<int>(GetRValue(pixels[px])) - GetRValue(black[px]), 0, 255);
                pixels[px] = (static_cast<DWORD>(alpha) << 24) | (black[px] & 0xFFFFFF);
                if (!alpha) {
                    const size_t x = px % width;
                    maskPixels[px / width * maskStride + x / 8] |= 0x80 >> (x % 8);
                }
            }
            SelectObject(dc, previous);
            ok = ok && ImageList_Add(output, bitmap, mask) == i;
            SelectObject(dc, bitmap);
        }
    }
    if (previous)
        SelectObject(dc, previous);
    if (dc)
        DeleteDC(dc);
    if (bitmap)
        DeleteObject(bitmap);
    if (mask)
        DeleteObject(mask);
    return ok;
}

// The padded copy of `source`; with no source, an empty list of that size
// still sets the row height and the gutter.
static HIMAGELIST CreatePaddedListImages(HIMAGELIST source, int gutter, int minHeight)
{
    int cx = 0, cy = 0;
    if (source && (!ImageList_GetIconSize(source, &cx, &cy) ||
        cx <= 0 || cy <= 0 || cx > 128 || cy > 128))
        return nullptr;
    const int count = source ? ImageList_GetImageCount(source) : 0;
    HIMAGELIST output = ImageList_Create(cx + gutter, std::max(cy, minHeight),
        ILC_COLOR32 | ILC_MASK, std::max(count, 1), 8);
    if (output && source && !AppendPaddedImages(source, output, 0, gutter)) {
        ImageList_Destroy(output);
        return nullptr;
    }
    return output;
}

// Task Manager adds icons to its image list as it meets new processes,
// straight into the HIMAGELIST: the copy catches up before each paint.
static void SyncListPadding(HWND hwnd)
{
    if (t_listChangingPadding)
        return;
    std::lock_guard<std::mutex> lock(g_listPaddingMutex);
    ListPadding* state = ListPaddingFor(hwnd, false);
    if (!state || !state->padded || !state->original)
        return;
    const int have = ImageList_GetImageCount(state->padded);
    const int want = ImageList_GetImageCount(state->original);
    if (want < have) {
        for (int i = have - 1; i >= want; --i)
            ImageList_Remove(state->padded, i);
    } else if (want > have) {
        const int gutter = std::max(1, MulDiv(kListGutterDip, GetDpiForWindow(hwnd), 96));
        if (!AppendPaddedImages(state->original, state->padded, have, gutter)) {
            // Out of sync: the next paint retries from the first missing one.
            for (int i = ImageList_GetImageCount(state->padded) - 1; i >= have; --i)
                ImageList_Remove(state->padded, i);
        }
    }
}

// Gives the list its padded images (enable) or its own back.
static void SetListRowPadding(HWND hwnd, bool enable, bool refreshImages = false)
{
    if (t_listChangingPadding)
        return;
    t_listChangingPadding = true;
    struct ResetGuard {
        ~ResetGuard() { t_listChangingPadding = false; }
    } resetGuard;
    const bool usePadding = enable && g_settings.RoundedButtons &&
        !g_directUiUnloading.load(std::memory_order_acquire) &&
        !g_roundedSelectionHighContrast.load(std::memory_order_acquire) &&
        ListView_GetView(hwnd) == LV_VIEW_DETAILS &&
        !ListView_GetImageList(hwnd, LVSIL_STATE) &&
        !(GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_LAYOUTRTL);
    // Read before the lock: no ListView message is sent while it is held.
    const HIMAGELIST current = ListView_GetImageList(hwnd, LVSIL_SMALL);
    std::unique_lock<std::mutex> lock(g_listPaddingMutex);
    ListPadding* state = ListPaddingFor(hwnd, usePadding);
    if (!state)
        return;
    const HIMAGELIST source = state->padded ? state->original : current;
    HIMAGELIST next = nullptr;
    if (usePadding) {
        const int dpi = GetDpiForWindow(hwnd);
        const int gutter = std::max(1, MulDiv(kListGutterDip, dpi, 96));
        const int height = std::max(1, MulDiv(kItemHeightDip, dpi, 96) - 1);
        int srcWidth = 0, srcHeight = 0, oldWidth = 0, oldHeight = 0;
        if (!refreshImages && state->padded &&
            (!source || (ImageList_GetImageCount(source) == ImageList_GetImageCount(state->padded) &&
             ImageList_GetIconSize(source, &srcWidth, &srcHeight))) &&
            ImageList_GetIconSize(state->padded, &oldWidth, &oldHeight) &&
            oldWidth == srcWidth + gutter && oldHeight == std::max(height, srcHeight))
            return;
        next = CreatePaddedListImages(source, gutter, height);
        if (!next)
            return;
    } else if (!state->padded) {
        state->list = nullptr;
        return;
    }
    lock.unlock();

    const HIMAGELIST desired = next ? next : source;
    ListView_SetImageList(hwnd, desired, LVSIL_SMALL);
    const bool applied = ListView_GetImageList(hwnd, LVSIL_SMALL) == desired;
    lock.lock();
    if (applied) {
        if (state->padded)
            ImageList_Destroy(state->padded);
        state->padded = next;
        state->original = next ? source : nullptr;
    } else if (next) {
        ImageList_Destroy(next);
    }
    if (!state->padded) {
        state->list = nullptr;
        state->original = nullptr;
    }
    lock.unlock();
    InvalidateRect(hwnd, nullptr, TRUE);
}

// SetListRowPadding on the list's own thread, where its image list messages
// come back through the subclass with t_listChangingPadding set. From another
// thread (Wh_ModAfterInit, Wh_ModSettingsChanged, Wh_ModBeforeUninit) those
// messages would be cross-thread sends that re-enter the padding code on the
// list's thread. Needs OwnedSubclassProc on the list.
static void RequestListRowPadding(HWND hwnd, bool enable, bool refreshImages = false)
{
    if (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId())
        SetListRowPadding(hwnd, enable, refreshImages);
    else if (g_listPaddingMsg)
        SendMessageW(hwnd, g_listPaddingMsg, enable, refreshImages);
}

// The images the list's owner set, while the padded copy is in place.
static bool ListOriginalImages(HWND hwnd, HIMAGELIST* images)
{
    if (t_listChangingPadding)
        return false;
    std::lock_guard<std::mutex> lock(g_listPaddingMutex);
    const ListPadding* state = ListPaddingFor(hwnd, false);
    if (!state || !state->padded)
        return false;
    *images = state->original;
    return true;
}

static void RelayoutList(HWND list)
{
    RECT client{};
    if (!list || !GetClientRect(list, &client))
        return;
    SendMessageTimeoutW(list, WM_SIZE, SIZE_RESTORED,
        MAKELPARAM(client.right, client.bottom), SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, nullptr);
    RedrawWindow(list, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
}

static LRESULT CALLBACK HeaderSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR)
{
    TaskManagerTextScope textScope(hwnd, LegacyRebarTextKind::TaskManagerHeader, msg);
    if (msg == HDM_LAYOUT) {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        auto* layout = reinterpret_cast<HDLAYOUT*>(lp);
        if (result && layout && layout->prc && layout->pwpos && layout->pwpos->cy > 0 &&
            !g_directUiUnloading.load(std::memory_order_acquire)) {
            const int height = MulDiv(kListHeaderHeightDip, GetDpiForWindow(hwnd), 96);
            const int extra = std::max(0, height - layout->pwpos->cy);
            layout->pwpos->cy += extra;
            layout->prc->top += extra;
        }
        return result;
    }
    if (msg == WM_NCDESTROY) {
        RemovePropW(hwnd, kCustomDrawProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, HeaderSubclassProc);
    }
    if (msg == WM_PAINT || msg == WM_PRINT || msg == WM_PRINTCLIENT) {
        const HWND previous = t_listPaintHwnd;
        t_listPaintHwnd = hwnd;
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        if (TaskManagerMica::Enabled()) {
            const bool ownsDC=msg==WM_PAINT;
            const HDC dc=ownsDC?GetDC(hwnd):reinterpret_cast<HDC>(wp);
            RECT client{};
            if (dc && GetClientRect(hwnd,&client) && client.bottom>client.top) {
                const LONG thickness=(std::max)(1,MulDiv(1,GetDpiForWindow(hwnd),96));
                // Past the last column the header fills a solid color of its own.
                LONG end=client.left;
                for (int column=0,items=Header_GetItemCount(hwnd);column<items;++column) {
                    RECT item{};
                    if (Header_GetItemRect(hwnd,column,&item)) end=(std::max)(end,item.right);
                }
                if (end<client.right)
                    TaskManagerMica::WritePane(dc,RECT{end,client.top,client.right,client.bottom-thickness});
                const RECT stroke{client.left,client.bottom-thickness,client.right,client.bottom};
                // Reset the strip first so repainting never accumulates alpha.
                TaskManagerMica::WritePane(dc,stroke);
                const auto color=WinUI::ControlStrokeColorDefault(IsHwndDarkMode(hwnd));
                TaskManagerMica::PaintFill(dc,stroke,(DWORD(color.alpha)<<24)|color.rgb,true);
                const int count=Header_GetItemCount(hwnd);
                for (int column=0;column+1<count;++column) {
                    RECT item{};
                    if (!Header_GetItemRect(hwnd,column,&item) || item.right<=client.left || item.right>=client.right)
                        continue;
                    const RECT divider{item.right-thickness,client.top,item.right,client.bottom};
                    TaskManagerMica::WritePane(dc,divider);
                    TaskManagerMica::PaintFill(dc,divider,(DWORD(color.alpha)<<24)|color.rgb,true);
                }
                TaskManagerMicaSurface::Schedule(hwnd);
            }
            if (ownsDC && dc) ReleaseDC(hwnd,dc);
        }
        t_listPaintHwnd = previous;
        return result;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// ── Owned windows ───────────────────────────────────────────────────────

static void ClearListPillMotions(HWND hwnd, bool invalidate);
static void TickListPills(HWND hwnd);
static constexpr UINT_PTR kListPillTimerId = 0x544D504C;

// Every message of an owned window runs as its scroll bars' paint too: the
// list's non-client bars and every bar's buffered transitions paint into DCs
// that don't name the window.
static LRESULT CALLBACK OwnedSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR)
{
    if (msg == WM_NCDESTROY) {
        ClearListPillMotions(hwnd, false);
        SetListRowPadding(hwnd, false);
        RemovePropW(hwnd, kCustomDrawProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, OwnedSubclassProc);
        return DefSubclassProc(hwnd, msg, wp, lp);
    }
    if (g_listPaddingMsg && msg == g_listPaddingMsg) {
        if (IsListViewWindow(hwnd))
            SetListRowPadding(hwnd, wp != 0, lp != 0);
        return 0;
    }
    if (msg == WM_TIMER && wp == kListPillTimerId) {
        TickListPills(hwnd);
        return 0;
    }
    ScrollbarOwnerScope scope(hwnd);
    TaskManagerTextScope textScope(hwnd, IsListViewWindow(hwnd)
        ? LegacyRebarTextKind::TaskManagerList : LegacyRebarTextKind::None, msg);
    switch (msg) {
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
    case WM_CHANGEUISTATE:
    case WM_UPDATEUISTATE: {
        // The focus outline is the row overlay's.
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        if (IsListViewWindow(hwnd))
            InvalidateRect(hwnd, nullptr, TRUE);
        return result;
    }
    case LVM_INSERTITEMW:
    case LVM_INSERTITEMA:
    case LVM_DELETEITEM:
    case LVM_DELETEALLITEMS:
    case LVM_SORTITEMS:
    case LVM_SORTITEMSEX:
    case LVM_SETITEMCOUNT:
        // Item indices shift.
        ClearListPillMotions(hwnd, true);
        break;
    case LVM_GETIMAGELIST: {
        HIMAGELIST images;
        if (wp == LVSIL_SMALL && ListOriginalImages(hwnd, &images))
            return reinterpret_cast<LRESULT>(images);
        break;
    }
    case LVM_SETIMAGELIST:
        if ((wp == LVSIL_SMALL || wp == LVSIL_STATE) && !t_listChangingPadding) {
            // The owner's list is never handed the private padded copy.
            SetListRowPadding(hwnd, false);
            const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            SetListRowPadding(hwnd, true);
            return result;
        }
        break;
    case LVM_SETVIEW:
    case WM_DPICHANGED_AFTERPARENT:
    case WM_THEMECHANGED: {
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        if (IsListViewWindow(hwnd))
            SetListRowPadding(hwnd, true, msg == WM_THEMECHANGED);
        return result;
    }
    }
    if (msg == WM_PAINT || msg == WM_PRINT || msg == WM_PRINTCLIENT) {
        if (IsListViewWindow(hwnd))
            SyncListPadding(hwnd);
        const HWND previous = t_listPaintHwnd;
        t_listPaintHwnd = hwnd;
        const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
        t_listPaintHwnd = previous;
        return result;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

// A list (when it first talks to its parent) or a page's ScrollBar control
// (when it first paints or scrolls) becomes this mod's to paint.
static void ObserveOwned(HWND hwnd)
{
    if (!hwnd || GetPropW(hwnd, kCustomDrawProp) ||
        g_directUiUnloading.load(std::memory_order_acquire) || !InTaskManagerWindow(hwnd))
        return;
    const bool list = IsListViewWindow(hwnd);
    if (!list && !IsPageScrollBar(hwnd))
        return;
    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, OwnedSubclassProc, 0))
        return;
    SetPropW(hwnd, kCustomDrawProp, reinterpret_cast<HANDLE>(1));
    if (HWND root = GetAncestor(hwnd, GA_ROOT))
        SetPropW(root, kOwnerProp, reinterpret_cast<HANDLE>(1));
    if (!list) {
        InvalidateRect(hwnd, nullptr, TRUE);
        return;
    }
    RequestListRowPadding(hwnd, true);
    if (HWND header = ListView_GetHeader(hwnd)) {
        if (WindhawkUtils::SetWindowSubclassFromAnyThread(header, HeaderSubclassProc, 0))
            SetPropW(header, kCustomDrawProp, reinterpret_cast<HANDLE>(1));
    }
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    RelayoutList(hwnd);
}

static void ObserveList(HWND hwnd)
{
    ObserveOwned(hwnd);
}

static BOOL CALLBACK ObserveListChild(HWND hwnd, LPARAM)
{
    ObserveOwned(hwnd);
    return TRUE;
}

// A settings change: the lists take or drop the row metrics at once.
static BOOL CALLBACK ReapplyListChild(HWND hwnd, LPARAM)
{
    if (GetPropW(hwnd, kCustomDrawProp) && IsListViewWindow(hwnd)) {
        RequestListRowPadding(hwnd, true);
        ClearListPillMotions(hwnd, false);
        RelayoutList(hwnd);
    }
    return TRUE;
}

static BOOL CALLBACK ReapplyListsTop(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId())
        EnumChildWindows(hwnd, ReapplyListChild, 0);
    return TRUE;
}

static BOOL CALLBACK ReleaseListChild(HWND hwnd, LPARAM)
{
    if (!GetPropW(hwnd, kCustomDrawProp))
        return TRUE;
    wchar_t name[32];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) && !wcscmp(name, WC_HEADERW)) {
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, HeaderSubclassProc);
        RemovePropW(hwnd, kCustomDrawProp);
        return TRUE;
    }
    const bool list = IsListViewWindow(hwnd);
    if (list) {
        // The header goes back first, so the relayout below takes its height.
        if (HWND header = ListView_GetHeader(hwnd); header && GetPropW(header, kCustomDrawProp)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(header, HeaderSubclassProc);
            RemovePropW(header, kCustomDrawProp);
        }
        // Before the subclass goes: it carries the request to the list's thread.
        RequestListRowPadding(hwnd, false);
    }
    WindhawkUtils::RemoveWindowSubclassFromAnyThread(hwnd, OwnedSubclassProc);
    ClearListPillMotions(hwnd, false);
    RemovePropW(hwnd, kCustomDrawProp);
    if (list)
        RelayoutList(hwnd);
    else
        RedrawWindow(hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
    return TRUE;
}

static BOOL CALLBACK ReleaseListsTop(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId()) {
        EnumChildWindows(hwnd, ReleaseListChild, 0);
        RemovePropW(hwnd, kOwnerProp);
    }
    return TRUE;
}
// ── List rows ───────────────────────────────────────────────────────────
// WinUI's ListView row, as Registry Editor Modernizer's values list: a
// rounded backplate (DrawThemeBackground), the accent selection pill and the
// focus outline (the item's post-paint), the pill growing in and out on
// selection changes.

static constexpr float kItemBackplateInsetX = 4.f;
static constexpr float kItemBackplateInsetY = 2.f;
static constexpr float kItemPillWidthDip = 3.f;
// Sized to the 28-DIP rows (List metrics).
static constexpr float kItemPillHeightDip = 12.f;

struct ListPillMotion {
    double start;
    float scale;
    float opacity;
    bool incoming;
};
// Per list, touched on the list's own thread; bounded to 32 items a list.
static std::mutex g_listPillMutex;
static std::unordered_map<HWND, std::unordered_map<int, ListPillMotion>> g_listPillMotions;

static void ClearListPillMotions(HWND hwnd, bool invalidate)
{
    bool had = false;
    {
        std::lock_guard<std::mutex> lock(g_listPillMutex);
        had = g_listPillMotions.erase(hwnd) != 0;
    }
    if (!had)
        return;
    KillTimer(hwnd, kListPillTimerId);
    if (invalidate)
        InvalidateRect(hwnd, nullptr, TRUE);
}

static std::pair<float, float> SampleListPill(const ListPillMotion& motion, double now)
{
    PillTransitionSnapshot snap;
    snap.incomingStartScale = snap.outgoingScale = motion.scale;
    snap.incomingStartOpacity = snap.outgoingStartOpacity = motion.opacity;
    const auto state = PillSampleListViewIndicator(snap, std::max(0.0, now - motion.start));
    return motion.incoming
        ? std::pair{state.incomingScale, state.incomingOpacity}
        : std::pair{state.outgoingScale, state.outgoingOpacity};
}

static void ListSelectionChanged(HWND hwnd, const NMLISTVIEW& change)
{
    if (!(change.uChanged & LVIF_STATE) || !((change.uOldState ^ change.uNewState) & LVIS_SELECTED))
        return;
    bool clear = !SysAnimationsEnabled() || change.iItem < 0;
    bool startTimer = false;
    if (!clear) {
        std::lock_guard<std::mutex> lock(g_listPillMutex);
        auto& motions = g_listPillMotions[hwnd];
        if (motions.size() >= 32) {
            clear = true;
        } else {
            const bool selected = (change.uNewState & LVIS_SELECTED) != 0;
            startTimer = motions.empty();
            const double now = TimerGetSeconds();
            const auto previous = motions.find(change.iItem);
            const float start = selected ? 0.f : 1.f;
            const auto [scale, opacity] = previous == motions.end()
                ? std::pair{start, start} : SampleListPill(previous->second, now);
            motions[change.iItem] = {now, scale, opacity, selected};
        }
    }
    if (clear)
        ClearListPillMotions(hwnd, true);
    else if (startTimer && !SetTimer(hwnd, kListPillTimerId, 16, nullptr))
        ClearListPillMotions(hwnd, true);
}

static void TickListPills(HWND hwnd)
{
    const double now = TimerGetSeconds();
    std::vector<int> items;
    bool empty = false;
    {
        std::lock_guard<std::mutex> lock(g_listPillMutex);
        auto it = g_listPillMotions.find(hwnd);
        if (it != g_listPillMotions.end()) {
            auto& motions = it->second;
            for (auto m = motions.begin(); m != motions.end();) {
                items.push_back(m->first);
                const double duration = m->second.incoming
                    ? PILL_LISTVIEW_SCALE_DUR : PILL_LISTVIEW_OPACITY_DUR;
                if (now - m->second.start >= duration)
                    m = motions.erase(m);
                else
                    ++m;
            }
            if (motions.empty()) {
                g_listPillMotions.erase(it);
                empty = true;
            }
        } else {
            empty = true;
        }
    }
    for (int item : items) {
        RECT rect{};
        if (ListView_GetItemRect(hwnd, item, &rect, LVIR_BOUNDS))
            InvalidateRect(hwnd, &rect, TRUE);
    }
    if (empty)
        KillTimer(hwnd, kListPillTimerId);
}

static Gdiplus::RectF ListBackplate(const RECT& row, const RECT& output, float scale)
{
    return {
        static_cast<float>(row.left - output.left) + kItemBackplateInsetX * scale,
        static_cast<float>(row.top - output.top) + kItemBackplateInsetY * scale,
        static_cast<float>(row.right - row.left) - 2.f * kItemBackplateInsetX * scale,
        static_cast<float>(row.bottom - row.top) - 2.f * kItemBackplateInsetY * scale,
    };
}

static void PaintListItemOverlay(HWND hwnd, const NMCUSTOMDRAW& cd, bool listHasFocus)
{
    const int item = static_cast<int>(cd.dwItemSpec);
    const UINT state = ListView_GetItemState(hwnd, item, LVIS_SELECTED | LVIS_FOCUSED);
    const bool selected = (state & LVIS_SELECTED) != 0;
    std::pair<float, float> sample{1.f, selected ? 1.f : 0.f};
    {
        std::lock_guard<std::mutex> lock(g_listPillMutex);
        auto list = g_listPillMotions.find(hwnd);
        if (list != g_listPillMotions.end()) {
            auto motion = list->second.find(item);
            if (motion != list->second.end())
                sample = SampleListPill(motion->second, TimerGetSeconds());
        }
    }
    const auto [expansion, opacity] = sample;
    const bool focused = (state & LVIS_FOCUSED) && g_settings.ModernFocusRect == 0 &&
        listHasFocus && !(SendMessageW(hwnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
    if (opacity <= 0.001f && !focused)
        return;
    RECT row{}, client{}, output{}, clip{};
    if (!ListView_GetItemRect(hwnd, item, &row, LVIR_BOUNDS) ||
        !GetClientRect(hwnd, &client) || !GetClipBox(cd.hdc, &clip) ||
        !IntersectRect(&output, &row, &client) || !IntersectRect(&output, &output, &clip))
        return;
    const float scale = GetDpiForWindow(hwnd) / 96.f;
    if (!focused) {
        const LONG x = row.left + static_cast<LONG>(std::floor(kItemBackplateInsetX * scale));
        const LONG right = row.left + static_cast<LONG>(std::ceil(
            (kItemBackplateInsetX + kItemPillWidthDip) * scale));
        const RECT gutter{x, row.top, right, row.bottom};
        if (!IntersectRect(&output, &output, &gutter))
            return;
    }
    const auto backplate = ListBackplate(row, output, scale);
    if (backplate.Width <= 0 || backplate.Height <= 0)
        return;
    const bool dark = IsHwndDarkMode(hwnd);
    PaintAlphaSceneGdip(cd.hdc, &output, [&](Gdiplus::Graphics& graphics) {
        const float pillWidth = kItemPillWidthDip * scale;
        const float height = std::min(kItemPillHeightDip * scale, backplate.Height) * expansion;
        if (opacity > 0.001f && height > 0.5f) {
            const float y = backplate.Y + (backplate.Height - height) * 0.5f;
            const Gdiplus::RectF pill(backplate.X, y, pillWidth, height);
            Gdiplus::GraphicsPath path;
            if (RoundedHdcAddPath(path, pill, pillWidth * 0.5f, true, true, true, true)) {
                const COLORREF accent = GetAccentFillDefault(dark);
                const BYTE alpha = static_cast<BYTE>(std::lround(255.f * opacity));
                Gdiplus::SolidBrush brush(GdipColor(accent, alpha));
                graphics.FillPath(&brush, &path);
            }
        }
        if (focused) {
            const float stroke = 2.f * scale;
            const float half = stroke * 0.5f;
            const Gdiplus::RectF border(backplate.X + half, backplate.Y + half,
                backplate.Width - stroke, backplate.Height - stroke);
            Gdiplus::GraphicsPath path;
            if (RoundedHdcAddPath(path, border, WinUI::ControlCornerRadius * scale - half,
                                  true, true, true, true)) {
                Gdiplus::Pen pen(GdipColor(dark ? RGB(255, 255, 255) : RGB(0, 0, 0)), stroke);
                graphics.DrawPath(&pen, &path);
            }
        }
    });
}

// The list a paint belongs to, when it is one this mod owns.
static HWND OwnedListForDC(HDC dc)
{
    HWND hwnd = WindowFromDC(dc);
    if (!hwnd && GetObjectType(dc) == OBJ_MEMDC)
        hwnd = t_listPaintHwnd;
    return hwnd && GetPropW(hwnd, kCustomDrawProp) && IsListViewWindow(hwnd) ? hwnd : nullptr;
}

static bool PaintListItemForTheme(HTHEME theme, HDC dc, int part, int state,
    LPCRECT rect, LPCRECT clip)
{
    const bool selected = state == LISS_SELECTED || state == LISS_SELECTEDNOTFOCUS ||
        state == LISS_HOTSELECTED;
    const bool hot = state == LISS_HOT || state == LISS_HOTSELECTED;
    if (part != LVP_LISTITEM || (!selected && !hot) || !dc || !rect ||
        !RoundedSelectionVisualsEnabled() || g_directUiUnloading.load(std::memory_order_acquire))
        return false;
    const HWND lv = OwnedListForDC(dc);
    if (!lv || !IsListViewThemeClass(GetCachedThemeClass(theme)))
        return false;

    RECT client{}, output{}, dcClip{};
    if (!GetClientRect(lv, &client) || !GetClipBox(dc, &dcClip))
        return false;
    if (!IntersectRect(&output, &client, rect) ||
        !IntersectRect(&output, &output, &dcClip) ||
        (clip && !IntersectRect(&output, &output, clip)))
        return true;

    const float scale = GetDpiForWindow(lv) / 96.f;
    const auto backplate = ListBackplate(*rect, output, scale);
    if (backplate.Width <= 0 || backplate.Height <= 0)
        return false;

    const bool dark = IsHwndDarkMode(lv);
    const auto fill = NavigationItemFillColor(dark,
                                              GetAccentFillDefault(dark), selected, hot, false);
    return PaintAlphaSceneGdip(dc, &output, [&](Gdiplus::Graphics& graphics) {
        Gdiplus::GraphicsPath path;
        if (RoundedHdcAddPath(path, backplate,
                             WinUI::ControlCornerRadius * scale, true, true, true, true)) {
            Gdiplus::SolidBrush brush(GdipColor(fill.rgb, fill.alpha));
            graphics.FillPath(&brush, &path);
        }
    });
}

// The row's overlay replaces the native focus rectangle, in both of the
// list's focus paths.
static decltype(&DrawFocusRect) DrawFocusRect_orig = nullptr;
static BOOL WINAPI DrawFocusRect_hook(HDC dc, LPCRECT rect)
{
    if (dc && rect && g_settings.ModernFocusRect >= 0 && RoundedSelectionVisualsEnabled()) {
        if (HWND lv = OwnedListForDC(dc)) {
            // Focus can also be toggled with XOR outside NM_CUSTOMDRAW.
            if (t_listPaintHwnd != lv)
                InvalidateRect(lv, rect, TRUE);
            return TRUE;
        }
    }
    return DrawFocusRect_orig(dc, rect);
}

// The custom draw stages the overlay needs, around the native answer.
static LRESULT ListCustomDraw(HWND list, const NMLVCUSTOMDRAW& draw, LRESULT native)
{
    if (native & CDRF_SKIPDEFAULT)
        return native;
    const auto& cd = draw.nmcd;
    if (cd.dwDrawStage == CDDS_PREPAINT)
        return native | CDRF_NOTIFYITEMDRAW;
    if (cd.dwDrawStage == CDDS_ITEMPREPAINT) {
        const LRESULT extra = g_settings.ModernFocusRect >= 0
            ? CDRF_NOTIFYPOSTPAINT | CDRF_SKIPPOSTPAINT : CDRF_NOTIFYPOSTPAINT;
        return native | extra;
    }
    if (cd.dwDrawStage == CDDS_ITEMPOSTPAINT)
        PaintListItemOverlay(list, cd, GetFocus() == list);
    return native;
}
// ── DirectUI hooks ──────────────────────────────────────────────────────

static VOID DUI_STDCALL DuiElement_Paint_hook(void* self, HDC hdc,
    LPCRECT updateRect, LPCRECT clipRect, LPRECT contentRect, LPRECT childrenRect)
{
    if (!TaskManagerPaintScope()) {
        DuiElement_Paint_orig(self, hdc, updateRect, clipRect, contentRect, childrenRect);
        return;
    }
    void* previous = g_duiPaintElement;
    TaskManagerSidebar::ObserveChevronHot(self);
    if (!TaskManagerSidebar::Enabled())
        ShellCheckAnim::SelectionForget(self);
    const LPCRECT previousBounds = ShellCheckAnim::SelectionBeginPaint(self, updateRect);
    g_duiPaintElement = self;
    TaskManagerSidebar::ObservePaint(self);
    TaskManagerDeferredFocus focusPaint(self, hdc, true);
    TaskManagerMemoryChart::Clip memoryChartClip(self, hdc, updateRect);
    DuiElement_Paint_orig(self, hdc, updateRect, clipRect, contentRect, childrenRect);
    TaskManagerPerformanceCard::Observe(self, hdc, updateRect);
    focusPaint.Finish();
    ShellCheckAnim::SelectionEndPaint(self, hdc, previousBounds);
    g_duiPaintElement = previous;
    if (!previous) TaskManagerMicaSurface::Schedule(g_tlsPaintHwnd);
}

static VOID DUI_STDCALL DuiElement_PaintBg_hook(void* self, HDC hdc, void* value,
    LPRECT rect, LPRECT clipRect, LPRECT excludeRect, LPRECT targetRect)
{
    if (!TaskManagerPaintScope()) {
        DuiElement_PaintBg_orig(self, hdc, value, rect, clipRect, excludeRect, targetRect);
        return;
    }
    if (TaskManagerSidebar::Paint(self, hdc, rect, clipRect))
        return;
    TaskManagerMemoryChart::Clip memoryChartClip(self, hdc, rect, true);
    TaskManagerFocus::ChildBackgroundClip focusClip(self, hdc, rect);
    TaskManagerSidebar::CellBackgroundClip cellClip(self, hdc, rect);
    const auto previous = t_micaBackgroundElement;
    t_micaBackgroundElement = self;
    DuiElement_PaintBg_orig(self, hdc, value, rect, clipRect, excludeRect, targetRect);
    t_micaBackgroundElement = previous;
}

static VOID DUI_STDCALL DuiElement_PaintBorder_hook(
    void* self, HDC hdc, void* value, LPRECT rect, LPCRECT thickness)
{
    if (!TaskManagerPaintScope()) {
        DuiElement_PaintBorder_orig(self, hdc, value, rect, thickness);
        return;
    }
    TaskManagerMemoryChart::Border memoryBorder(self, hdc, rect, thickness);
    TaskManagerBorderScope focus(self, rect, TaskManagerNavigationBorderActive(self), thickness);
    DuiElement_PaintBorder_orig(self, hdc, value, rect, thickness);
}

static VOID DUI_STDCALL DuiElement_Fill_hook(void* self, HDC hdc, unsigned long color,
    int left, int top, int right, int bottom, bool useAlpha)
{
    if (TaskManagerMemoryChart::borderPaint &&
        TaskManagerMemoryChart::borderPaint->Record(self, color, {left, top, right, bottom}, useAlpha))
        return;
    if (auto* focus = t_taskManagerBorderPaint; focus && focus->element == self) {
        if (focus->mode == 1)
            return;
        if (t_taskManagerDeferredFocus &&
            t_taskManagerDeferredFocus->Record(self, hdc, focus->rect, color, left, top, right,
                bottom, useAlpha, focus->hasThickness ? &focus->thickness : nullptr))
            return;
    }
    if (t_micaBackgroundElement == self && (!useAlpha || (color >> 24) == 255)) {
        const RECT rect{left, top, right, bottom};
        if (TaskManagerMica::PaintBase(hdc, &rect, color & 0xFFFFFF))
            return;
    }
    if (TaskManagerMica::Enabled() && TaskManagerPaintScope()) {
        const RECT rect{left, top, right, bottom};
        if (TaskManagerMica::PaintFill(hdc, rect, color, useAlpha)) return;
    }
    DuiElement_Fill_orig(self, hdc, color, left, top, right, bottom, useAlpha);
}

static VOID DUI_STDCALL DuiElement_OnDestroy_hook(void* self)
{
    TaskManagerSidebar::ForgetChevron(self);
    TaskManagerSidebar::ForgetEngineSelector(self);
    TaskManagerSidebar::ForgetDevice(self);
    TaskManagerPerformanceCard::Forget(self);
    TaskManagerFocus::Forget(self);
    ShellCheckAnim::OnElementDestroyed(self);
    DuiElement_OnDestroy_orig(self);
}

static BOOL WINAPI DUser_DeleteHandle_hook(HANDLE handle)
{
    const BOOL result = DUser_DeleteHandle_orig(handle);
    ShellCheckAnim::OnDUserHandleDeleted();
    return result;
}


// ── Theme and text hooks ────────────────────────────────────────────────

static bool PaintNativeHeaderBackground(HTHEME theme,HDC dc,int part,int state,LPCRECT rect,LPCRECT clip)
{
    if (!rect || (part!=HP_HEADERITEM && part!=HP_HEADERITEMLEFT && part!=HP_HEADERITEMRIGHT) ||
        !TaskManagerMica::PaintScope(dc)) return false;
    const auto& cls=GetCachedThemeClass(theme);
    const size_t colon=cls.rfind(L':');
    if (std::wstring_view(cls).substr(colon==std::wstring::npos?0:colon+1)!=L"Header") return false;
    HWND header=WindowFromDC(dc);
    if (!header) header=t_listPaintHwnd;
    if (!header || !GetPropW(header,kCustomDrawProp) || !IsClassName(header,WC_HEADERW)) return false;
    const int saved=SaveDC(dc);
    if (!saved) return false;
    if (clip) IntersectClipRect(dc,clip->left,clip->top,clip->right,clip->bottom);
    bool painted=TaskManagerMica::WritePane(dc,*rect);
    const bool hot=state==HIS_HOT || state==HIS_SORTEDHOT || state==HIS_ICONHOT || state==HIS_ICONSORTEDHOT;
    const bool pressed=state==HIS_PRESSED || state==HIS_SORTEDPRESSED || state==HIS_ICONPRESSED || state==HIS_ICONSORTEDPRESSED;
    if (painted && (hot || pressed)) {
        const bool dark=IsHwndDarkMode(header);
        const auto color=pressed?WinUI::SubtleFillColorTertiary(dark):WinUI::SubtleFillColorSecondary(dark);
        painted=TaskManagerMica::PaintFill(dc,*rect,(DWORD(color.alpha)<<24)|color.rgb,true);
    }
    RestoreDC(dc,saved);
    return painted;
}

// The expand chevron of a row is the TreeView glyph its element paints.
static bool PaintChevronForTheme(HTHEME theme, HDC hdc, int part, int state, LPCRECT rect, LPCRECT clip)
{
    const std::wstring& cls=GetCachedThemeClass(theme);
    const size_t colon=cls.rfind(L':');
    if (!g_duiPaintElement || !rect ||
        std::wstring_view(cls).substr(colon==std::wstring::npos?0:colon+1)!=L"TreeView")
        return false;
    const int saved = clip ? SaveDC(hdc) : 0;
    if (saved)
        IntersectClipRect(hdc, clip->left, clip->top, clip->right, clip->bottom);
    const bool painted = PaintTaskManagerChevron(hdc, part, state, rect);
    if (saved)
        RestoreDC(hdc, saved);
    return painted;
}

// The GPU charts' engine selector chevron: a CommandModule button, drawn as a
// selected ListView item while its menu is open. Its parent button paints the
// backplate (TaskManagerSidebar), so the chevron's own native frame is skipped.
static bool PaintEngineSelector(HTHEME theme, HDC hdc, int part, int state, LPCRECT rect, LPCRECT)
{
    void* const element = g_duiPaintElement;
    if (!element || !hdc || !rect || !DuiElement_GetParent_orig || !TaskManagerSidebar::Enabled())
        return false;
    const std::wstring& cls = GetCachedThemeClass(theme);
    const size_t colon = cls.rfind(L':');
    const std::wstring_view name = std::wstring_view(cls).substr(colon == std::wstring::npos ? 0 : colon + 1);
    void* const button = DuiElement_GetParent_orig(element);
    if (name == L"CommandModule" && part == 3) {
        if (TaskManagerSidebar::Classify(button) != TaskManagerSidebar::RowKind::Sidebar) return false;
        TaskManagerSidebar::RememberEngineSelector(button);
        return true;
    }
    return name == L"ListView" && part == LVP_LISTITEM && state == LISS_SELECTED &&
        TaskManagerSidebar::IsEngineSelector(button);
}

static decltype(&DrawThemeBackground) DrawThemeBackground_orig = nullptr;
static HRESULT WINAPI DrawThemeBackground_hook(HTHEME theme, HDC hdc, int part,
    int state, LPCRECT rect, LPCRECT clip)
{
    if (PaintNativeHeaderBackground(theme,hdc,part,state,rect,clip) ||
        PaintChevronForTheme(theme, hdc, part, state, rect, clip) ||
        PaintEngineSelector(theme, hdc, part, state, rect, clip) ||
        PaintListItemForTheme(theme, hdc, part, state, rect, clip) ||
        PaintScrollbarForTheme(theme, hdc, part, state, rect, clip))
        return S_OK;
    return DrawThemeBackground_orig(theme, hdc, part, state, rect, clip);
}

static decltype(&DrawThemeBackgroundEx) DrawThemeBackgroundEx_orig = nullptr;
static HRESULT WINAPI DrawThemeBackgroundEx_hook(HTHEME theme, HDC hdc, int part,
    int state, LPCRECT rect, const DTBGOPTS* options)
{
    const LPCRECT clip = options && (options->dwFlags & DTBG_CLIPRECT)
        ? &options->rcClip : nullptr;
    if (!(options && (options->dwFlags & ~DTBG_CLIPRECT)) &&
        (PaintNativeHeaderBackground(theme,hdc,part,state,rect,clip) ||
         PaintChevronForTheme(theme, hdc, part, state, rect, clip) ||
         PaintEngineSelector(theme, hdc, part, state, rect, clip) ||
         PaintListItemForTheme(theme, hdc, part, state, rect, clip) ||
         PaintScrollbarForTheme(theme, hdc, part, state, rect, clip)))
        return S_OK;
    return DrawThemeBackgroundEx_orig(theme, hdc, part, state, rect, options);
}


static HRESULT DrawLinkThemeText(HTHEME theme, HDC dc, int part, int state,
    LPCWSTR text, int count, DWORD flags, LPCRECT rect, const DTTOPTS* options, COLORREF color)
{
    DTTOPTS fixed = options ? *options : DTTOPTS{sizeof(DTTOPTS)};
    fixed.dwFlags |= DTT_TEXTCOLOR;
    fixed.crText = color;
    RECT bounds = *rect;
    if (TryDrawTaskManagerThemeText(theme,dc,TaskManagerTextForDc(dc),part,state,
            text,count,&bounds,flags,&fixed)) return S_OK;
    return DrawThemeTextEx_orig(theme, dc, part, state, text, count, flags, &bounds, &fixed);
}

static HRESULT WINAPI DrawThemeText_hook(HTHEME theme, HDC hdc, int part, int state,
    LPCWSTR text, int count, DWORD flags, DWORD flags2, LPCRECT rect)
{
    COLORREF color;
    if (rect && !flags2 && !(flags & DT_CALCRECT) && TaskManagerLinkTextColor(hdc, &color))
        return DrawLinkThemeText(theme, hdc, part, state, text, count, flags, rect, nullptr, color);
    if (rect && !flags2 &&
        TryDrawTaskManagerThemeText(theme, hdc, TaskManagerTextForDc(hdc), part, state,
            text, count, rect, flags, nullptr))
        return S_OK;
    return DrawThemeText_orig(theme, hdc, part, state, text, count, flags, flags2, rect);
}

static HRESULT WINAPI DrawThemeTextEx_hook(HTHEME theme, HDC hdc, int part, int state,
    LPCWSTR text, int count, DWORD flags, LPRECT rect, const DTTOPTS* options)
{
    COLORREF color;
    if (rect && !(flags & DT_CALCRECT) &&
        !(options && (options->dwFlags & DTT_CALCRECT)) &&
        (!options || options->dwSize == sizeof(DTTOPTS)) &&
        TaskManagerLinkTextColor(hdc, &color))
        return DrawLinkThemeText(theme, hdc, part, state, text, count, flags, rect, options, color);
    if (rect && !(options && (options->dwFlags & DTT_CALCRECT)) &&
        TryDrawTaskManagerThemeText(theme, hdc, TaskManagerTextForDc(hdc), part, state,
            text, count, rect, flags, options))
        return S_OK;
    return DrawThemeTextEx_orig(theme, hdc, part, state, text, count, flags, rect, options);
}

static int WINAPI DrawTextW_hook(HDC hdc, LPCWSTR text, int count, LPRECT rect, UINT format)
{
    COLORREF color;
    const bool link = !(format & DT_CALCRECT) && TaskManagerLinkTextColor(hdc, &color);
    if (const auto kind = TaskManagerTextForDc(hdc); kind != LegacyRebarTextKind::None) {
        INT drawn = 0;
        if (TryDrawTaskManagerText(hdc, kind, text, count, rect, format, &drawn,
                link ? color : CLR_INVALID)) {
            return drawn;
        }
    }
    if (link) {
        const COLORREF previous = SetTextColor(hdc, color);
        const int result = DrawTextW_orig(hdc, text, count, rect, format);
        const DWORD error = GetLastError();
        SetTextColor(hdc, previous);
        SetLastError(error);
        return result;
    }
    return DrawTextW_orig(hdc, text, count, rect, format);
}

static BOOL WINAPI ExtTextOutW_hook(HDC hdc, int x, int y, UINT options, const RECT* rect,
    LPCWSTR text, UINT count, const INT* dx)
{
    if (!g_legacyRebarTextNative && (options & ETO_OPAQUE) &&
        TaskManagerMica::PaintTextBackground(hdc, rect, GetBkColor(hdc))) {
        options &= ~ETO_OPAQUE;
        if (!count)
            return TRUE;
    }
    COLORREF color;
    const bool link = count && TaskManagerLinkTextColor(hdc, &color);
    if (const auto kind = TaskManagerTextForDc(hdc); kind != LegacyRebarTextKind::None) {
        if (TryDrawTaskManagerExtText(hdc, kind, x, y, options, rect, text, count, dx,
                link ? color : CLR_INVALID)) {
            return TRUE;
        }
        if (TryDrawTaskManagerNativeExtText(hdc,x,y,options,rect,text,count,dx,
                link ? color : GetTextColor(hdc))) return TRUE;
    }
    if (link) {
        const COLORREF previous = SetTextColor(hdc, color);
        const BOOL result = ExtTextOutW_orig(hdc, x, y, options, rect, text, count, dx);
        const DWORD error = GetLastError();
        SetTextColor(hdc, previous);
        SetLastError(error);
        return result;
    }
    return ExtTextOutW_orig(hdc, x, y, options, rect, text, count, dx);
}

// A theme handle can be reused once closed: its cached class goes with it.
static decltype(&CloseThemeData) CloseThemeData_orig = nullptr;
static HRESULT WINAPI CloseThemeData_hook(HTHEME theme)
{
    const HRESULT result = CloseThemeData_orig(theme);
    if (theme) {
        {
            std::lock_guard<std::mutex> lock(g_themeClassCacheMutex);
            g_themeClassCache.erase(theme);
        }
        ThemeClassCacheBump();
    }
    return result;
}

// The Details and Services lists tell their parent of selection changes and
// custom draw stages, which drive the row overlay and its pill motions.
static LRESULT WINAPI SendMessageW_hook(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg != WM_NOTIFY || !lp ||
        (!g_settings.RoundedButtons && !TaskManagerTextEnabled()))
        return SendMessageW_orig(hwnd, msg, wp, lp);
    NMHDR* nm = reinterpret_cast<NMHDR*>(lp);
    if (!IsListViewWindow(nm->hwndFrom))
        return SendMessageW_orig(hwnd, msg, wp, lp);
    ObserveList(nm->hwndFrom);
    if (!GetPropW(nm->hwndFrom, kCustomDrawProp) || !RoundedSelectionVisualsEnabled())
        return SendMessageW_orig(hwnd, msg, wp, lp);
    switch (nm->code) {
    case LVN_ITEMCHANGED:
        ListSelectionChanged(nm->hwndFrom, *reinterpret_cast<const NMLISTVIEW*>(lp));
        break;
    case LVN_ODSTATECHANGED:
    case LVN_DELETEITEM:
    case LVN_DELETEALLITEMS:
        // Bulk changes and deletions (which shift every later index).
        ClearListPillMotions(nm->hwndFrom, true);
        break;
    case NM_CUSTOMDRAW:
        return ListCustomDraw(nm->hwndFrom, *reinterpret_cast<const NMLVCUSTOMDRAW*>(lp),
            SendMessageW_orig(hwnd, msg, wp, lp));
    }
    return SendMessageW_orig(hwnd, msg, wp, lp);
}

static void ObserveTaskManagerWindow(HWND window);

// Task Manager switches its app theme by setting the attribute again.
static HRESULT WINAPI DwmSetWindowAttribute_hook(HWND hwnd, DWORD attribute,
    LPCVOID value, DWORD size)
{
    if (GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId() &&
        hwnd == TaskManagerMica::window && TaskManagerMica::applied &&
        TaskManagerMica::Enabled() &&
        attribute == DWMWA_SYSTEMBACKDROP_TYPE && value && size == sizeof(DWORD)) {
        TaskManagerMica::nativeBackdrop = *static_cast<const DWORD*>(value);
        // Mica, or the summary views' acrylic while it is applied.
        const DWORD type = TaskManagerMica::acrylic ? 3 : 2;
        return DwmSetWindowAttribute_orig(hwnd, attribute, &type, sizeof(type));
    }
    const HRESULT result = DwmSetWindowAttribute_orig(hwnd, attribute, value, size);
    if (attribute == DWMWA_USE_IMMERSIVE_DARK_MODE || attribute == 19) {
        wchar_t name[32];
        if (hwnd && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
            !wcscmp(name, L"TaskManagerWindow"))
            ObserveTaskManagerWindow(hwnd);
        g_darkGeneration.fetch_add(1, std::memory_order_acq_rel);
        g_accentPaletteDirty.store(true, std::memory_order_release);
        g_roundedSelectionHighContrast.store(SysHighContrastEnabled(), std::memory_order_release);
    }
    return result;
}

static HRESULT WINAPI DwmExtendFrameIntoClientArea_hook(HWND hwnd, const MARGINS* margins)
{
    if (hwnd == g_taskManagerWindow.load(std::memory_order_acquire) && margins &&
        GetWindowThreadProcessId(hwnd, nullptr) == GetCurrentThreadId()) {
        if (TaskManagerMica::window != hwnd) {
            TaskManagerMica::window = hwnd;
            TaskManagerMica::applied = false;
        }
        TaskManagerMica::nativeMargins = *margins;
        if (TaskManagerMica::applied && TaskManagerMica::Enabled()) {
            const MARGINS full{-1, -1, -1, -1};
            return DwmExtendFrameIntoClientArea_orig(hwnd, &full);
        }
    }
    return DwmExtendFrameIntoClientArea_orig(hwnd, margins);
}

static BOOL WINAPI SetLayeredWindowAttributes_hook(HWND hwnd, COLORREF key, BYTE alpha, DWORD flags)
{
    HWND root = g_taskManagerWindow.load(std::memory_order_acquire);
    if (!root && !g_directUiUnloading.load(std::memory_order_acquire)) {
        const HWND candidate = GetAncestor(hwnd,GA_ROOT);
        wchar_t name[64]{};
        if (candidate && GetWindowThreadProcessId(candidate,nullptr)==GetCurrentThreadId() &&
            GetClassNameW(candidate,name,ARRAYSIZE(name)) && !wcscmp(name,L"TaskManagerWindow")) {
            ObserveTaskManagerWindow(candidate);
            root = candidate;
        }
    }
    auto* state = root && GetWindowThreadProcessId(root, nullptr) == GetCurrentThreadId()
        ? TaskManagerMicaSurface::surface : nullptr;
    if (!state && root && GetWindowThreadProcessId(root,nullptr)==GetCurrentThreadId() &&
        g_micaPaneRequested.load(std::memory_order_acquire) &&
        g_micaHooksReady.load(std::memory_order_acquire) &&
        !g_directUiUnloading.load(std::memory_order_acquire)) {
        wchar_t name[64]{};
        if (GetClassNameW(hwnd,name,ARRAYSIZE(name)) && !wcscmp(name,L"NativeHWNDHost")) {
            if (!TaskManagerMica::Enabled()) TaskManagerMica::Refresh(root);
            if (TaskManagerMica::Enabled() && !((flags & LWA_ALPHA) && !alpha)) {
                // Establish the proxy before the first native visible frame,
                // rather than waiting for a later BeginPaint to discover it.
                const BOOL result = SetLayeredWindowAttributes_orig(hwnd,0,1,LWA_ALPHA);
                if (!result) return result;
                TaskManagerMicaSurface::Refresh(root,true);
                state = TaskManagerMicaSurface::surface;
                if (!state || state->source!=hwnd)
                    return SetLayeredWindowAttributes_orig(hwnd,key,alpha,flags);
                state->dimmed = true;
            }
        }
    }
    if (TaskManagerMica::Enabled() && state && state->source == hwnd) {
        if (flags & LWA_COLORKEY) state->nativeKey = key;
        if (flags & LWA_ALPHA) state->nativeAlpha = alpha;
        state->nativeFlags = flags;
        if ((flags & LWA_ALPHA) && !alpha) {
            if (TaskManagerMicaXaml::NavigationMoving() && TaskManagerMicaXaml::NativePageActive()) {
                const BOOL result = SetLayeredWindowAttributes_orig(hwnd, 0, 1, LWA_ALPHA);
                if (result) {
                    state->dimmed = true;
                    state->transitionHidden = true;
                    state->transitionHiddenAt = GetTickCount64();
                    TaskManagerMicaSurface::Schedule();
                    return result;
                }
            }
            state->dimmed = false;
            state->transitionHidden = false;
            ShowWindow(state->renderer, SW_HIDE);
            return SetLayeredWindowAttributes_orig(hwnd, key, alpha, flags);
        }
        state->transitionHidden = false;
        // A page can hide the host with alpha 0 and show it again with 255.
        // Intercept that first visible frame too, before Present runs.
        const BOOL result = SetLayeredWindowAttributes_orig(hwnd, 0, 1, LWA_ALPHA);
        state->dimmed = result != FALSE;
        if (result) TaskManagerMicaSurface::Schedule();
        return result;
    }
    return SetLayeredWindowAttributes_orig(hwnd, key, alpha, flags);
}

// ── Charts ──────────────────────────────────────────────────────────────

// Windows painting on this thread, innermost last; a nested paint of
// another window restores the outer one at its EndPaint.
static thread_local HWND t_paintStack[8];
static thread_local unsigned t_paintDepth = 0;

static decltype(&BeginPaint) BeginPaint_orig = nullptr;
static HDC WINAPI BeginPaint_hook(HWND hwnd, LPPAINTSTRUCT paint)
{
    wchar_t name[32];
    if (GetClassNameW(hwnd, name, ARRAYSIZE(name)) && !_wcsicmp(name, L"CvChartWindow"))
        t_taskManagerChartPaint = hwnd;
    // In the light app theme Task Manager opens without setting the dark
    // attribute, so its window is first seen here.
    if (!g_taskManagerWindow.load(std::memory_order_acquire)) {
        const HWND root = GetAncestor(hwnd, GA_ROOT);
        if (root && GetClassNameW(root, name, ARRAYSIZE(name)) &&
            !wcscmp(name, L"TaskManagerWindow"))
            ObserveTaskManagerWindow(root);
    }
    if (TaskManagerMica::Enabled() && !TaskManagerMicaSurface::surface && InTaskManagerWindow(hwnd))
        TaskManagerMicaSurface::Refresh(g_taskManagerWindow.load(std::memory_order_acquire), true);
    const HDC dc = BeginPaint_orig(hwnd, paint);
    if (dc) {
        if (t_paintDepth < ARRAYSIZE(t_paintStack))
            t_paintStack[t_paintDepth] = hwnd;
        ++t_paintDepth;
        g_tlsPaintHwnd = hwnd;
    }
    return dc;
}

static decltype(&EndPaint) EndPaint_orig = nullptr;
static BOOL WINAPI EndPaint_hook(HWND hwnd, const PAINTSTRUCT* paint)
{
    // Nested paints can clear the transient HWND before this chart finishes.
    // EndPaint validates the cached window cookie independently of that TLS.
    TaskManagerCharts::EndPaint(hwnd, paint);
    if (t_taskManagerChartPaint == hwnd)
        t_taskManagerChartPaint = nullptr;
    const BOOL result = EndPaint_orig(hwnd, paint);
    TaskManagerMicaSurface::Schedule(hwnd);
    if (t_paintDepth) {
        --t_paintDepth;
        g_tlsPaintHwnd = t_paintDepth && t_paintDepth <= ARRAYSIZE(t_paintStack)
            ? t_paintStack[t_paintDepth - 1] : nullptr;
    }
    return result;
}

using GdipFillRectangleI_t = int(WINAPI*)(void*, void*, int, int, int, int);
static GdipFillRectangleI_t GdipFillRectangleI_orig = nullptr;
static int WINAPI GdipFillRectangleI_hook(void* graphics, void* brush,
    int x, int y, int width, int height)
{
    int result;
    if (TaskManagerCharts::FillRectangle(graphics, brush, x, y, width, height,
            GdipFillRectangleI_orig, &result))
        return result;
    return GdipFillRectangleI_orig(graphics, brush, x, y, width, height);
}

using GdipDrawRectangleI_t = int(WINAPI*)(void*, void*, int, int, int, int);
static GdipDrawRectangleI_t GdipDrawRectangleI_orig = nullptr;
static int WINAPI GdipDrawRectangleI_hook(void* graphics, void* pen,
    int x, int y, int width, int height)
{
    int result;
    if (TaskManagerCharts::DrawRectangle(graphics, pen, x, y, width, height,
            GdipDrawRectangleI_orig, &result))
        return result;
    return GdipDrawRectangleI_orig(graphics, pen, x, y, width, height);
}

using GdipFillPolygonI_t = int(WINAPI*)(void*, void*, const POINT*, int, int);
static GdipFillPolygonI_t GdipFillPolygonI_orig = nullptr;
static int WINAPI GdipFillPolygonI_hook(void* graphics, void* brush,
    const POINT* points, int count, int fillMode)
{
    int result;
    if (TaskManagerCharts::FillPolygon(graphics, brush, points, count, fillMode,
            GdipFillPolygonI_orig, &result))
        return result;
    return GdipFillPolygonI_orig(graphics, brush, points, count, fillMode);
}

// Held for the mod's lifetime: chartv.dll loads GDI+ only when a chart
// first paints, after the hooks must already be in place.
static HMODULE g_gdiplusModule = nullptr;

static void ChartHooksInit()
{
    g_gdiplusModule = LoadLibraryExW(L"gdiplus.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_gdiplusModule) {
        Wh_Log(L"Charts: gdiplus.dll unavailable");
        return;
    }
    const auto proc = [](const char* name) {
        return reinterpret_cast<void*>(GetProcAddress(g_gdiplusModule, name));
    };
    bool ok = true;
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<decltype(TaskManagerCharts::createOriginal)>(
        proc("GdipCreateFromHDC")), TaskManagerCharts::CreateGraphicsHook, &TaskManagerCharts::createOriginal);
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<decltype(TaskManagerCharts::deleteOriginal)>(
        proc("GdipDeleteGraphics")), TaskManagerCharts::DeleteGraphicsHook, &TaskManagerCharts::deleteOriginal);
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<GdipFillRectangleI_t>(
        proc("GdipFillRectangleI")), GdipFillRectangleI_hook, &GdipFillRectangleI_orig);
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<GdipDrawRectangleI_t>(
        proc("GdipDrawRectangleI")), GdipDrawRectangleI_hook, &GdipDrawRectangleI_orig);
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<GdipFillPolygonI_t>(
        proc("GdipFillPolygonI")), GdipFillPolygonI_hook, &GdipFillPolygonI_orig);
    TaskManagerCharts::hooksReady.store(ok, std::memory_order_release);
    if (!ok)
        Wh_Log(L"Charts: GDI+ hooks unavailable; native painting retained");
}

static BOOL CALLBACK ChartMaskRemoveChild(HWND hwnd, LPARAM)
{
    TaskManagerCharts::Remove(hwnd);
    return TRUE;
}

static BOOL CALLBACK ChartMaskRemoveTop(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == GetCurrentProcessId())
        EnumChildWindows(hwnd, ChartMaskRemoveChild, 0);
    return TRUE;
}

// Task Manager sizes its summary views without leaving the maximized state:
// a maximized window that doesn't fill its monitor, square and without a
// shadow. The window is restored in place, and maximized again on the way
// back.
namespace TaskManagerSummaryPlacement {

static HWND window = nullptr;
static bool unzoomed = false;
static RECT normal{};

// Placements are in workspace coordinates.
static POINT WorkspaceOffset(HWND hwnd)
{
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &info)) return {};
    return {info.rcWork.left - info.rcMonitor.left, info.rcWork.top - info.rcMonitor.top};
}

static bool FillsWorkArea(HWND hwnd)
{
    RECT frame{};
    MONITORINFO info{sizeof(info)};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame, sizeof(frame))) ||
        !GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &info))
        return true;
    // An auto-hidden taskbar can leave a few pixels uncovered.
    const int slack = MulDiv(4, GetDpiForWindow(hwnd), USER_DEFAULT_SCREEN_DPI);
    return frame.left <= info.rcWork.left + slack && frame.top <= info.rcWork.top + slack &&
        frame.right >= info.rcWork.right - slack && frame.bottom >= info.rcWork.bottom - slack;
}

// After a view switch.
static void Sync(HWND hwnd)
{
    if (hwnd != window) {
        window = hwnd;
        unzoomed = false;
    }
    const bool summary = TaskManagerMica::SummaryView(hwnd);
    WINDOWPLACEMENT placement{sizeof(placement)};
    if (IsIconic(hwnd) || !GetWindowPlacement(hwnd, &placement)) return;
    if (IsZoomed(hwnd) && !FillsWorkArea(hwnd)) {
        RECT rect;
        if (!GetWindowRect(hwnd, &rect)) return;
        if (summary && !unzoomed) {
            normal = placement.rcNormalPosition;
            unzoomed = true;
        }
        const POINT offset = WorkspaceOffset(hwnd);
        OffsetRect(&rect, -offset.x, -offset.y);
        placement.flags = 0;
        placement.showCmd = SW_SHOWNOACTIVATE;
        placement.rcNormalPosition = rect;
        SetWindowPlacement(hwnd, &placement);
        // The maximized position hides the resize borders off the monitor;
        // the visible frame comes back onto the work area.
        RECT frame{};
        MONITORINFO info{sizeof(info)};
        if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &frame, sizeof(frame))) &&
            GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &info) &&
            GetWindowRect(hwnd, &rect)) {
            const LONG dx = (std::max)(0L, info.rcWork.left - frame.left);
            const LONG dy = (std::max)(0L, info.rcWork.top - frame.top);
            if (dx || dy)
                SetWindowPos(hwnd, nullptr, rect.left + dx, rect.top + dy, 0, 0, SWP_NOSIZE |
                    SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
        }
    } else if (!summary && unzoomed) {
        unzoomed = false;
        if (IsZoomed(hwnd)) return;
        placement.flags = 0;
        placement.showCmd = SW_SHOWMAXIMIZED;
        placement.rcNormalPosition = normal;
        SetWindowPlacement(hwnd, &placement);
    }
    if (!summary) unzoomed = false;
}

// At unload or close, the summary view goes back to Task Manager's own
// state: maximized at its summary size.
static void Restore(HWND hwnd)
{
    if (hwnd != window || !unzoomed) return;
    unzoomed = false;
    RECT rect;
    WINDOWPLACEMENT placement{sizeof(placement)};
    if (!GetWindowRect(hwnd, &rect) || !GetWindowPlacement(hwnd, &placement) || IsZoomed(hwnd))
        return;
    placement.rcNormalPosition = normal;
    // A minimized window stays minimized, and restores maximized.
    if (IsIconic(hwnd)) {
        placement.flags = WPF_RESTORETOMAXIMIZED;
        placement.showCmd = SW_SHOWMINNOACTIVE;
        SetWindowPlacement(hwnd, &placement);
        return;
    }
    placement.flags = 0;
    placement.showCmd = SW_SHOWMAXIMIZED;
    SetWindowPlacement(hwnd, &placement);
    SetWindowPos(hwnd, nullptr, rect.left, rect.top, rect.right - rect.left,
        rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);
}

} // namespace TaskManagerSummaryPlacement

// Windows' accent and high contrast can change without Task Manager
// changing its app theme: its window hears them and repaints.
static LRESULT CALLBACK TaskManagerWindowSubclassProc(HWND hwnd, UINT msg, WPARAM wp,
    LPARAM lp, DWORD_PTR)
{
    if (g_micaFrameMsg && msg == g_micaFrameMsg) {
        g_micaFramePosted.store(false,std::memory_order_release);
        TaskManagerMicaSurface::Schedule();
        return 0;
    }
    if (TaskManagerMica::acrylic) {
        // DWM shows the backdrop of active frames only: the window still
        // deactivates, with its frame active. The frame is DWM's, and a
        // painted one covers the client's top edge (-1: no repaint).
        if (msg == WM_NCACTIVATE) {
            DefSubclassProc(hwnd, msg, TRUE, -1);
            return TRUE;
        }
        // The acrylic's tint covers the top resize border too: the client
        // keeps it, as the window has no caption.
        if (msg == WM_NCCALCSIZE && wp && !IsZoomed(hwnd)) {
            auto* params = reinterpret_cast<NCCALCSIZE_PARAMS*>(lp);
            const LONG top = params->rgrc[0].top;
            const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
            params->rgrc[0].top = top;
            return result;
        }
        // A frame redraw paints over the top edge as well.
        if (msg == WM_NCPAINT) return 0;
    }
    if (g_captionMsg && msg == g_captionMsg) {
        TaskManagerSummaryPlacement::Sync(hwnd);
        TaskManagerMica::RefreshCaption(hwnd);
        return 0;
    }
    if (g_cardLayoutMsg && msg == g_cardLayoutMsg) {
        TaskManagerPerformanceCard::ResizeHost();
        return 0;
    }
    if (g_micaRefreshMsg && msg == g_micaRefreshMsg) {
        if (wp) TaskManagerSummaryPlacement::Restore(hwnd);
        TaskManagerPerformanceCard::Refresh(wp != 0);
        TaskManagerMica::Refresh(hwnd, wp != 0);
        return 0;
    }
    // Task Manager saves its placement as it closes.
    if (msg == WM_CLOSE) TaskManagerSummaryPlacement::Restore(hwnd);
    if (msg == WM_NCDESTROY) {
        TaskManagerSummaryPlacement::window = nullptr;
        TaskManagerMicaSurface::Refresh(hwnd, false);
        TaskManagerMicaXaml::Refresh(false);
        TaskManagerMicaXaml::Clear(true);
        g_micaPaneActive.store(false, std::memory_order_release);
        TaskManagerMica::applied = false;
        TaskManagerMica::acrylic = false;
        TaskManagerMica::window = nullptr;
        g_taskManagerWindow.store(nullptr, std::memory_order_release);
    }
    const bool accent = msg == WM_DWMCOLORIZATIONCOLORCHANGED || msg == WM_SYSCOLORCHANGE ||
        (msg == WM_SETTINGCHANGE && lp &&
         (!lstrcmpW(reinterpret_cast<LPCWSTR>(lp), L"ImmersiveColorSet") ||
          wp == SPI_SETHIGHCONTRAST));
    const LRESULT result = DefSubclassProc(hwnd, msg, wp, lp);
    if (accent) {
        g_accentPaletteDirty.store(true, std::memory_order_release);
        g_darkGeneration.fetch_add(1, std::memory_order_acq_rel);
        g_roundedSelectionHighContrast.store(SysHighContrastEnabled(), std::memory_order_release);
        RedrawWindow(hwnd, nullptr, nullptr,
            RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    if (msg == WM_SETTINGCHANGE || msg == WM_THEMECHANGED || msg == WM_DWMCOMPOSITIONCHANGED)
        TaskManagerMica::Refresh(hwnd);
    if (msg == WM_STYLECHANGED && static_cast<int>(wp) == GWL_STYLE) {
        const auto* change = reinterpret_cast<const STYLESTRUCT*>(lp);
        const bool was = (change->styleOld & WS_CAPTION) != WS_CAPTION;
        const bool summary = TaskManagerMica::SummaryView(hwnd);
        if (was != summary) {
            TaskManagerMicaXaml::SummaryViewChanged(summary);
            TaskManagerMica::SyncBackdrop(hwnd);
        }
        // After the view switch is done: a print during it changes nothing,
        // and Task Manager sizes the window after the style.
        if (g_captionMsg && (was != summary || (summary && TaskManagerMica::applied)))
            PostMessageW(hwnd, g_captionMsg, 0, 0);
    }
    if (msg == WM_SIZE || msg == WM_WINDOWPOSCHANGED || msg == WM_SHOWWINDOW || msg == WM_DPICHANGED)
        TaskManagerMicaSurface::Refresh(hwnd, TaskManagerMica::Enabled());
    return result;
}

// The window the accent subclass is on, removed at unload. Recorded when
// Task Manager sets its theme attribute or, for a window that predates the
// mod, from Wh_ModAfterInit.
static std::atomic<HWND> g_subclassedTaskManagerWindow{nullptr};

static void ObserveTaskManagerWindow(HWND window)
{
    g_taskManagerWindow.store(window, std::memory_order_release);
    if (g_directUiUnloading.load(std::memory_order_acquire) ||
        g_subclassedTaskManagerWindow.load(std::memory_order_acquire) == window)
        return;
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(window, TaskManagerWindowSubclassProc, 0)) {
        g_subclassedTaskManagerWindow.store(window, std::memory_order_release);
        PostMessageW(window, g_micaRefreshMsg, 0, 0);
        if (g_captionMsg) PostMessageW(window, g_captionMsg, 0, 0);
    }
}

// DirectUI paints into memory DCs, whose window can't be told from the DC:
// those take the main window's mode.
static BOOL CALLBACK FindTaskManagerWindow(HWND hwnd, LPARAM)
{
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    wchar_t name[32];
    if (pid == GetCurrentProcessId() && GetClassNameW(hwnd, name, ARRAYSIZE(name)) &&
        !wcscmp(name, L"TaskManagerWindow")) {
        g_taskManagerWindow.store(hwnd, std::memory_order_release);
        return FALSE;
    }
    return TRUE;
}

// ── DirectUI symbols ────────────────────────────────────────────────────

template <class T>
static bool DuiHook(HMODULE dui70, const char* name64, const char* name32, void* hook, T* original)
{
    void* target = DuiExport(dui70, name64, name32);
    return target && WindhawkUtils::SetFunctionHook(reinterpret_cast<T>(target),
        reinterpret_cast<T>(hook), original);
}

template <class T>
static void DuiGetter(HMODULE dui70, const char* name64, const char* name32, T* getter)
{
    *getter = reinterpret_cast<T>(DuiExport(dui70, name64, name32));
}

// dui70.dll and duser.dll are static imports of Taskmgr.exe.
static bool DirectUiInit()
{
    HMODULE dui70 = GetModuleHandleW(L"dui70.dll");
    HMODULE duser = GetModuleHandleW(L"duser.dll");
    if (!dui70 || !duser) {
        Wh_Log(L"DirectUI: dui70.dll or duser.dll not loaded");
        return false;
    }
    DuiGetter(dui70, "?GetID@Element@DirectUI@@QEAAGXZ", "?GetID@Element@DirectUI@@QAEGXZ",
        &DuiElement_GetID_orig);
    DuiGetter(dui70, "?GetMouseFocused@Element@DirectUI@@QEAA_NXZ",
        "?GetMouseFocused@Element@DirectUI@@QAE_NXZ", &DuiElement_GetMouseFocused_orig);
    DuiGetter(dui70, "?GetPressed@Button@DirectUI@@QEAA_NXZ",
        "?GetPressed@Button@DirectUI@@QAE_NXZ", &DuiButton_GetPressed_orig);
    DuiGetter(dui70, "?GetSelected@Element@DirectUI@@QEAA_NXZ",
        "?GetSelected@Element@DirectUI@@QAE_NXZ", &DuiElement_GetSelected_orig);
    DuiGetter(dui70, "?GetEnabled@Element@DirectUI@@QEAA_NXZ",
        "?GetEnabled@Element@DirectUI@@QAE_NXZ", &DuiElement_GetEnabled_orig);
    DuiGetter(dui70, "?GetParent@Element@DirectUI@@QEAAPEAV12@XZ",
        "?GetParent@Element@DirectUI@@QAEPAV12@XZ", &DuiElement_GetParent_orig);
    DuiGetter(dui70, "?GetClass@Element@DirectUI@@QEAAPEBGPEAPEAVValue@2@@Z",
        "?GetClass@Element@DirectUI@@QAEPBGPAPAVValue@2@@Z", &DuiElement_GetClass_orig);
    DuiGetter(dui70, "?Release@Value@DirectUI@@QEAAXXZ", "?Release@Value@DirectUI@@QAEXXZ",
        &DuiValue_Release_orig);
    DuiGetter(dui70, "?FindDescendent@Element@DirectUI@@QEAAPEAV12@G@Z",
        "?FindDescendent@Element@DirectUI@@QAEPAV12@G@Z", &TaskManagerSidebar::findDescendent);
    DuiGetter(dui70, "?GetExtent@Element@DirectUI@@QEAAPEBUtagSIZE@@PEAPEAVValue@2@@Z",
        "?GetExtent@Element@DirectUI@@QAEPBUtagSIZE@@PAPAVValue@2@@Z", &TaskManagerSidebar::getExtent);
    DuiGetter(dui70, "?GetLocation@Element@DirectUI@@QEAAPEBUtagPOINT@@PEAPEAVValue@2@@Z",
        "?GetLocation@Element@DirectUI@@QAEPBUtagPOINT@@PAPAVValue@2@@Z", &TaskManagerSidebar::getLocation);
    DuiGetter(dui70, "?GetPadding@Element@DirectUI@@QEAAPEBUtagRECT@@PEAPEAVValue@2@@Z",
        "?GetPadding@Element@DirectUI@@QAEPBUtagRECT@@PAPAVValue@2@@Z", &TaskManagerPerformanceCard::getPadding);
    DuiGetter(dui70, "?SetPadding@Element@DirectUI@@QEAAJHHHH@Z",
        "?SetPadding@Element@DirectUI@@QAEJHHHH@Z", &TaskManagerPerformanceCard::setPadding);
    DuiGetter(dui70, "?GetMouseWithin@Element@DirectUI@@QEAA_NXZ",
        "?GetMouseWithin@Element@DirectUI@@QAE_NXZ", &TaskManagerSidebar::mouseWithin);
    if (!DuiElement_GetID_orig || !DuiElement_GetParent_orig || !DuiElement_GetClass_orig) {
        Wh_Log(L"DirectUI: element getters unavailable");
        return false;
    }

    bool ok = true;
    ok &= DuiHook(dui70,
        "?Paint@Element@DirectUI@@UEAAXPEAUHDC__@@PEBUtagRECT@@1PEAU4@2@Z",
        "?Paint@Element@DirectUI@@UAEXPAUHDC__@@PBUtagRECT@@1PAU4@2@Z",
        reinterpret_cast<void*>(DuiElement_Paint_hook), &DuiElement_Paint_orig);
    ok &= DuiHook(dui70,
        "?PaintBackground@Element@DirectUI@@QEAAXPEAUHDC__@@PEAVValue@2@AEBUtagRECT@@222@Z",
        "?PaintBackground@Element@DirectUI@@QAEXPAUHDC__@@PAVValue@2@ABUtagRECT@@222@Z",
        reinterpret_cast<void*>(DuiElement_PaintBg_hook), &DuiElement_PaintBg_orig);
    const bool border = DuiHook(dui70,
        "?PaintBorder@Element@DirectUI@@QEAAXPEAUHDC__@@PEAVValue@2@PEAUtagRECT@@AEBU5@@Z",
        "?PaintBorder@Element@DirectUI@@QAEXPAUHDC__@@PAVValue@2@PAUtagRECT@@ABU5@@Z",
        reinterpret_cast<void*>(DuiElement_PaintBorder_hook), &DuiElement_PaintBorder_orig);
    const bool fill = DuiHook(dui70,
        "?_Fill@Element@DirectUI@@IEAAXPEAUHDC__@@KHHHH_N@Z",
        "?_Fill@Element@DirectUI@@IAEXPAUHDC__@@KHHHH_N@Z",
        reinterpret_cast<void*>(DuiElement_Fill_hook), &DuiElement_Fill_orig);
    DuiHook(dui70,
        "?PaintFocusRect@Element@DirectUI@@QEAAXPEAUHDC__@@PEBUtagRECT@@1@Z",
        "?PaintFocusRect@Element@DirectUI@@QAEXPAUHDC__@@PBUtagRECT@@1@Z",
        reinterpret_cast<void*>(DuiElement_PaintFocusRect_hook), &DuiElement_PaintFocusRect_orig);
    ok &= DuiHook(dui70, "?OnDestroy@Element@DirectUI@@UEAAXXZ", "?OnDestroy@Element@DirectUI@@UAEXXZ",
        reinterpret_cast<void*>(DuiElement_OnDestroy_hook), &DuiElement_OnDestroy_orig);
    ok &= WindhawkUtils::SetFunctionHook(reinterpret_cast<DUserDeleteHandle_t>(
        GetProcAddress(duser, "DeleteHandle")), DUser_DeleteHandle_hook, &DUser_DeleteHandle_orig);

    const bool ranges = TaskManagerFocus::ResolveSetupRanges();
    bool thickness = false;
    if (ranges) {
        thickness = DuiHook(dui70, "?SetBorderThickness@Element@DirectUI@@QEAAJHHHH@Z",
            "?SetBorderThickness@Element@DirectUI@@QAEJHHHH@Z",
            reinterpret_cast<void*>(TaskManagerFocus::SetThicknessHook),
            &TaskManagerFocus::setThicknessOriginal);
    }
    TaskManagerFocus::ready.store(ranges && thickness && border && fill, std::memory_order_release);
    if (!TaskManagerFocus::ready.load(std::memory_order_acquire))
        Wh_Log(L"Task Manager: native navigation focus border retained (symbols/ABI unavailable)");
    if (!ok)
        Wh_Log(L"DirectUI: some element hooks unavailable");
    return ok;
}

// ── Lifecycle ───────────────────────────────────────────────────────────

static void LoadSettings()
{
    g_micaPaneRequested.store(Wh_GetIntSetting(L"MicaPane") != 0, std::memory_order_release);
    g_summaryAcrylic.store(Wh_GetIntSetting(L"SummaryAcrylic") != 0, std::memory_order_release);
    g_settings.RoundedButtons = Wh_GetIntSetting(L"RoundedVisuals") != 0;
    g_settings.AnimatedArrows = Wh_GetIntSetting(L"AnimatedChevrons") != 0;
    const auto focus = WindhawkUtils::StringSetting::make(L"FocusIndicator");
    g_settings.ModernFocusRect = !wcscmp(focus, L"modern") ? 0
        : !wcscmp(focus, L"hidden") ? 1 : -1;
    g_settings.TaskManagerTextDirectWrite = Wh_GetIntSetting(L"DirectWriteText") != 0;
    g_settings.NavigationPaneAnimation = Wh_GetIntSetting(L"NavigationPaneAnimation") != 0;
    g_settings.NavigationPaneAdaptive = Wh_GetIntSetting(L"NavigationPaneAdaptive") != 0;
    g_settings.PageTransitions = Wh_GetIntSetting(L"PageTransitions") != 0;
}

static thread_local bool g_navigationPositionCall=false;
struct NavigationPositionCall {
    bool nested=std::exchange(g_navigationPositionCall,true);
    ~NavigationPositionCall(){g_navigationPositionCall=nested;}
};
static BOOL WINAPI SetWindowPos_hook(HWND window,HWND after,int x,int y,int width,int height,UINT flags)
{
    NavigationPositionCall call;
    try {if (!call.nested) TaskManagerMicaXaml::AdjustNavigationWindow(window,x,y,width,height,flags);}
    catch (...) {Wh_Log(L"Navigation pane: SetWindowPos adjustment failed");}
    return SetWindowPos_orig(window,after,x,y,width,height,flags);
}

static HDWP WINAPI DeferWindowPos_hook(HDWP batch,HWND window,HWND after,int x,int y,int width,int height,UINT flags)
{
    NavigationPositionCall call;
    try {if (!call.nested) TaskManagerMicaXaml::AdjustNavigationWindow(window,x,y,width,height,flags);}
    catch (...) {Wh_Log(L"Navigation pane: DeferWindowPos adjustment failed");}
    return DeferWindowPos_orig(batch,window,after,x,y,width,height,flags);
}

static int WINAPI SetWindowRgn_hook(HWND window,HRGN region,BOOL redraw)
{
    const HRGN requested=region;
    try {
        if (TaskManagerMicaXaml::AdjustNavigationRegion(window,region)) {
            // The requested region now waits in the pane state.
            const int result=SetWindowRgn_orig(window,region,redraw);
            if (result) return result;
            DeleteObject(region);
            TaskManagerMicaXaml::ReleaseNavigationRegion(requested);
        }
    } catch (...) {Wh_Log(L"Navigation pane: SetWindowRgn adjustment failed");}
    return SetWindowRgn_orig(window,requested,redraw);
}

static BOOL WINAPI MoveWindow_hook(HWND window,int x,int y,int width,int height,BOOL repaint)
{
    UINT flags=0;
    NavigationPositionCall call;
    try {if (!call.nested) TaskManagerMicaXaml::AdjustNavigationWindow(window,x,y,width,height,flags);}
    catch (...) {Wh_Log(L"Navigation pane: MoveWindow adjustment failed");}
    return MoveWindow_orig(window,x,y,width,height,repaint);
}

template <class T>
static bool HookExport(T target, T hook, T* original, const wchar_t* name)
{
    const bool ok = WindhawkUtils::SetFunctionHook(target, hook, original);
    if (!ok)
        Wh_Log(L"Failed to hook %s", name);
    return ok;
}

BOOL Wh_ModInit()
{
    LoadSettings();
    g_micaRefreshMsg = RegisterWindowMessageW(L"TaskManagerModernizer.MicaRefresh");
    g_cardLayoutMsg = RegisterWindowMessageW(L"TaskManagerModernizer.CardLayout");
    g_captionMsg = RegisterWindowMessageW(L"TaskManagerModernizer.Caption");
    g_micaFrameMsg = RegisterWindowMessageW(L"TaskManagerModernizer.MicaFrame");
    g_listPaddingMsg = RegisterWindowMessageW(L"TaskManagerModernizer.ListPadding");
    TimerInitialize();

    g_roundedSelectionHighContrast.store(SysHighContrastEnabled(), std::memory_order_release);
    EnsureD2DFactory();
    GlyphDetectFont();
    if (!DirectUiInit())
        return FALSE;
    if (HMODULE dui70 = GetModuleHandleW(L"dui70.dll"); !DuiHook(dui70,
            "?PaintStringContent@Element@DirectUI@@QEAAXPEAUHDC__@@PEBUtagRECT@@PEAVValue@2@H@Z",
            "?PaintStringContent@Element@DirectUI@@QAEXPAUHDC__@@PBUtagRECT@@PAVValue@2@H@Z",
            reinterpret_cast<void*>(DuiElement_PaintStringContent_hook),
            &DuiElement_PaintStringContent_orig))
        Wh_Log(L"DirectUI: string content hook unavailable; DirectUI text stays native");
    ChartHooksInit();
    const bool positionHook=HookExport(SetWindowPos,SetWindowPos_hook,&SetWindowPos_orig,L"SetWindowPos");
    const bool deferHook=HookExport(DeferWindowPos,DeferWindowPos_hook,&DeferWindowPos_orig,L"DeferWindowPos");
    const bool moveHook=HookExport(MoveWindow,MoveWindow_hook,&MoveWindow_orig,L"MoveWindow");
    HookExport(SetWindowRgn,SetWindowRgn_hook,&SetWindowRgn_orig,L"SetWindowRgn");
    g_navigationMotionHooksReady.store(positionHook && deferHook && moveHook,std::memory_order_release);
    HookExport(DrawThemeBackground, DrawThemeBackground_hook, &DrawThemeBackground_orig,
        L"DrawThemeBackground");
    HookExport(DrawThemeBackgroundEx, DrawThemeBackgroundEx_hook, &DrawThemeBackgroundEx_orig,
        L"DrawThemeBackgroundEx");
    HookExport(DrawThemeText, DrawThemeText_hook, &DrawThemeText_orig, L"DrawThemeText");
    HookExport(DrawThemeTextEx, DrawThemeTextEx_hook, &DrawThemeTextEx_orig, L"DrawThemeTextEx");
    HookExport(DrawTextW, DrawTextW_hook, &DrawTextW_orig, L"DrawTextW");
    HookExport(ExtTextOutW, ExtTextOutW_hook, &ExtTextOutW_orig, L"ExtTextOutW");
    HookExport(BeginPaint, BeginPaint_hook, &BeginPaint_orig, L"BeginPaint");
    HookExport(EndPaint, EndPaint_hook, &EndPaint_orig, L"EndPaint");
    HookExport(DwmSetWindowAttribute, DwmSetWindowAttribute_hook, &DwmSetWindowAttribute_orig,
        L"DwmSetWindowAttribute");
    const bool frameHook = HookExport(DwmExtendFrameIntoClientArea, DwmExtendFrameIntoClientArea_hook,
        &DwmExtendFrameIntoClientArea_orig, L"DwmExtendFrameIntoClientArea");
    const bool layeredHook = HookExport(SetLayeredWindowAttributes, SetLayeredWindowAttributes_hook,
        &SetLayeredWindowAttributes_orig, L"SetLayeredWindowAttributes");
    const bool blitHook = HookExport(BitBlt, BitBlt_hook, &BitBlt_orig, L"BitBlt");
    // Taskmgr, dui70 and duser import GdiAlphaBlend directly. Hook its shared
    // implementation so calls through msimg32's AlphaBlend wrapper also pass here.
    const HMODULE gdi = GetModuleHandleW(L"gdi32.dll");
    const auto alphaBlend = gdi ? reinterpret_cast<decltype(AlphaBlend_orig)>(
        GetProcAddress(gdi,"GdiAlphaBlend")) : nullptr;
    const bool alphaHook = alphaBlend && HookExport(alphaBlend, AlphaBlend_hook, &AlphaBlend_orig, L"GdiAlphaBlend");
    HookExport(CloseThemeData, CloseThemeData_hook, &CloseThemeData_orig, L"CloseThemeData");
    HookExport(SendMessageW, SendMessageW_hook, &SendMessageW_orig, L"SendMessageW");
    HookExport(FillRect, FillRect_hook, &FillRect_orig, L"FillRect");
    HookExport(DrawFocusRect, DrawFocusRect_hook, &DrawFocusRect_orig, L"DrawFocusRect");
    HookExport(GetThemeTransitionDuration, GetThemeTransitionDuration_hook,
        &GetThemeTransitionDuration_orig, L"GetThemeTransitionDuration");
    HookScrollbarApi<SetScrollInfo>(SetScrollInfo);
    HookScrollbarApi<SetScrollPos>(SetScrollPos);
    HookScrollbarApi<SetScrollRange>(SetScrollRange);
    HookScrollbarApi<ShowScrollBar>(ShowScrollBar);
    HookScrollbarApi<EnableScrollBar>(EnableScrollBar);
    g_micaHooksReady.store(frameHook && layeredHook && blitHook && alphaHook &&
        DwmSetWindowAttribute_orig && FillRect_orig, std::memory_order_release);
    return TRUE;
}

void Wh_ModAfterInit()
{
    EnumWindows(FindTaskManagerWindow, 0);
    if (HWND window = g_taskManagerWindow.load(std::memory_order_acquire)) {
        ObserveTaskManagerWindow(window);
        // Lists that predate the mod.
        EnumChildWindows(window, ObserveListChild, 0);
    }
    // Element pointers are kept only once OnDestroy and DeleteHandle report.
    if (DuiElement_OnDestroy_orig)
        g_duiElementLifetimeLive.store(true, std::memory_order_release);
    if (DUser_DeleteHandle_orig)
        g_duserDeleteHandleLive.store(true, std::memory_order_release);
    TaskManagerMicaXaml::Start();
}

void Wh_ModSettingsChanged()
{
    LoadSettings();
    if (HWND window = g_subclassedTaskManagerWindow.load(std::memory_order_acquire))
        SendMessageTimeoutW(window, g_micaRefreshMsg, 0, 0, SMTO_ABORTIFHUNG, 2000, nullptr);
    EnumWindows(ReapplyListsTop, 0);
    // Text drawn before the change is in the raster cache.
    ShellTextRasterConfigure();
    EnumWindows(TaskManagerTextRedrawTop, 0);
}

void Wh_ModBeforeUninit()
{
    g_directUiUnloading.store(true, std::memory_order_release);
    TaskManagerMicaXaml::Stop();
    g_lazyFeatureHooksUnloading.store(true, std::memory_order_release);
    g_shellTextRasterUnloading.store(true, std::memory_order_release);
    ShellCheckAnim::BeforeUninit();
    if (HWND window = g_subclassedTaskManagerWindow.exchange(nullptr); window && IsWindow(window)) {
        // No timeout: the renderer window's procedure lives in this module.
        SendMessageW(window, g_micaRefreshMsg, 1, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(window, TaskManagerWindowSubclassProc);
    }
    // The lists go back to their native paint, with Win32 Modernizer's
    // markers gone.
    EnumWindows(ReleaseListsTop, 0);
}

void Wh_ModUninit()
{
    TaskManagerMicaSurface::Unregister();
    // GDI+ doesn't start again once the shutdowns below ran.
    g_gdipUnloading.store(true, std::memory_order_release);
    EnumWindows(ChartMaskRemoveTop, 0);
    D2DThreadCachesClear();
    ShellTextRasterConfigure();
    FocusRectGdipShutdown();
    RoundedHdcGdipShutdown();
    StaticBrushCacheClear();
    if (g_d2dFactory) {
        g_d2dFactory->Release();
        g_d2dFactory = nullptr;
    }
    if (g_gdiplusModule) {
        FreeLibrary(g_gdiplusModule);
        g_gdiplusModule = nullptr;
    }
}


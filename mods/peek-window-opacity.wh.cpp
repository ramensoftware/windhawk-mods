// ==WindhawkMod==
// @id                peek-window-opacity
// @name              Peek Window Opacity
// @description       Makes windows under the cursor transparent while holding a modifier key, lets you peel through stacked windows with the mouse wheel, focus revealed windows on middle-click or key release, or open an interactive Desktop replica
// @description:pt-BR Torna a janela sob o cursor transparente enquanto uma tecla modificadora estiver pressionada, permitindo descascar janelas com a roda do mouse, focar a janela revelada ao clicar com o botão do meio ou ao soltar a tecla, ou abrir uma réplica idêntica do Desktop
// @version           1.1.1
// @author            mrebello
// @github            https://github.com/mrebello
// @include           *
// @compilerOptions   -ladvapi32 -lcomctl32 -ldwmapi -lgdi32 -lole32 -loleaut32 -lshell32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Peek Window Opacity

Hold a configurable modifier key (Right Ctrl by default, with presets including Context Menu/Apps and AltGr plus a custom key field) to make the window beneath your cursor semi-transparent, allowing you to inspect windows behind it without minimizing or rearranging your workspace.

## Features

- **Window Peeking:** Hold the modifier key to make the window under the cursor transparent while blocking keyboard/mouse inputs (such as `Ctrl+Wheel` zoom) from reaching the focused window; release to restore its original state.
- **Z-Order Layer Peeling (Mouse Wheel):** While holding the modifier key, scroll the mouse wheel to peel through stacked windows one layer at a time—or scroll back to layer `0` (all windows opaque) to keep the current window active.
- **Focus Revealed Window (Key Release or Middle-Click):** Releasing the modifier key without scrolling leaves focus unchanged. After scrolling the wheel to select another layer, releasing the key (enabled by default) or middle-clicking brings the revealed window to the foreground.
- **Customizable Trigger Key:** Choose from common modifier/navigation keys (including **Context Menu / Apps**, **AltGr / Right Alt**, **Caps Lock**, **Scroll Lock**, and **Pause**) or specify any virtual key via the **Custom** setting. AltGr's synthetic `VK_LCONTROL` (`0x21D`) event is handled so `Ctrl`/`Alt` states stay balanced on layouts like ABNT2.
- **Live Target Tooltip:** Displays a compact, non-intrusive tooltip near the cursor indicating the layer depth (`[peeled/total]`) and title of the window that will be focused.
- **Interactive Desktop Replica:** Scroll past the bottom-most window and release the modifier key or middle-click (or use `Win+D` / the taskbar Show Desktop button when enabled) to open a bordered, scaled, interactive replica of your real Desktop—complete with wallpaper, icon positions, and context menus—that closes automatically after launching an item.
- **Elevated Process Support:** Uses shared-memory IPC between `explorer.exe` and elevated processes so Task Manager and administrator windows can also be made transparent.

## Compatibility Notes

- Standard Win32, UWP/WinUI, and elevated windows are supported.
- Hardware-accelerated Direct3D/WPF windows that reject `WS_EX_LAYERED` at the OS level (such as Visual Studio or SSMS) cannot be made transparent via layered window attributes.
*/
// ==/WindhawkModReadme==

// ==WindhawkModReadme:pt-BR==
/*
# Peek Window Opacity

Segure uma tecla modificadora configurável (`Ctrl Direito` por padrão, com opções como `Menu de Contexto (Apps)`, `AltGr` e campo personalizado) para tornar semitransparente a janela sob o cursor do mouse, permitindo visualizar o que está atrás sem minimizar ou reorganizar suas janelas.

## Recursos

- **Espiar janelas:** Segure a tecla modificadora para deixar transparente a janela sob o cursor, bloqueando eventos de teclado e mouse (como zoom via `Ctrl+Roda`) para a janela focada até a tecla ser solta.
- **Descascar camadas na ordem Z (roda do mouse):** Enquanto segura a tecla modificadora, gire a roda do mouse para tornar transparentes, uma a uma, as janelas empilhadas atrás do cursor — ou role de volta até a camada `0` (nenhuma transparente) para manter a janela atual ativa.
- **Focar janela revelada (ao soltar a tecla ou botão do meio):** Apenas apertar e soltar a tecla sem girar a roda do mouse mantém o foco atual. Após girar a roda para escolher outra camada, soltar a tecla (ativado por padrão) ou clicar com o botão do meio traz para a frente a janela revelada.
- **Tecla configurável e tratamento de AltGr:** Inclui presets como **Menu de Contexto (Apps)**, **Alt Direito (AltGr)**, **Caps Lock**, **Scroll Lock**, **Pause** e modo **Personalizado**. O `VK_LCONTROL` sintético (`0x21D`) emitido pelo Windows junto com o `AltGr` é tratado para evitar conflitos com `Ctrl`/`Alt` em layouts como o ABNT2.
- **Tooltip dinâmico:** Exibe um pequeno balão próximo ao cursor indicando a camada atual (`[camada/total]`) e o título da janela que será focada.
- **Réplica interativa da Área de Trabalho:** Role além da última janela e solte a tecla ou clique com o botão do meio (ou use `Win+D` / o botão Mostrar Área de Trabalho na barra de tarefas, quando habilitados) para abrir uma cópia proporcional, com borda de alto contraste e interativa do Desktop real — com papel de parede, posição exata dos ícones e menu de contexto — que se fecha automaticamente após abrir um atalho ou pasta.
- **Suporte a processos elevados:** Utiliza IPC via memória compartilhada entre o `explorer.exe` e processos elevados para que o Gerenciador de Tarefas e janelas de administrador também fiquem transparentes.

## Notas de compatibilidade

- Suporta janelas Win32 padrão, UWP/WinUI e processos elevados.
- Janelas WPF/Direct3D aceleradas por hardware que rejeitam `WS_EX_LAYERED` no kernel do Windows (como Visual Studio e SSMS) não suportam transparência por atributos de camada.
*/
// ==/WindhawkModReadme:pt-BR==

// ==WindhawkModSettings==
/*
- modifierKey: rctrl
  $name: Modifier key (window peek)
  $name:pt-BR: Tecla modificadora (espiar janelas)
  $description: Key held down to make windows transparent (select Custom to configure any key below)
  $description:pt-BR: Tecla mantida pressionada para deixar janelas transparentes (selecione Personalizado para configurar qualquer tecla abaixo)
  $options:
    - rctrl: Right Ctrl
    - lctrl: Left Ctrl
    - ralt: Right Alt (AltGr)
    - lalt: Left Alt
    - rshift: Right Shift
    - lshift: Left Shift
    - apps: Context Menu (Apps)
    - capslock: Caps Lock
    - scroll: Scroll Lock
    - pause: Pause / Break
    - custom: Custom
- modifierKeyCustom: "apps"
  $name: Custom modifier key
  $name:pt-BR: Tecla modificadora personalizada
  $description: "Used when 'Custom' is selected above. Examples: apps, rctrl, ralt, f8, f9, insert, 0x5D"
  $description:pt-BR: "Usado quando 'Custom' está selecionado acima. Exemplos: apps, rctrl, ralt, f8, f9, insert, 0x5D"
- opacity: 30
  $name: Opacity (0 = invisible, 255 = opaque)
  $name:pt-BR: Opacidade (0 = invisível, 255 = opaco)
- trackCursor: false
  $name: Follow mouse cursor
  $name:pt-BR: Acompanhar o cursor do mouse
  $description: Updates the transparent window stack as you move the cursor while holding the modifier key
  $description:pt-BR: Atualiza a pilha de janelas transparentes ao mover o mouse enquanto segura a tecla
- invertWheel: false
  $name: Invert mouse wheel direction
  $name:pt-BR: Inverter direção da roda do mouse
  $description: "Default: scroll down peels deeper (+1 window), scroll up steps back (-1 window)"
  $description:pt-BR: "Padrão: rolar para baixo aprofunda (+1 janela), rolar para cima recua (-1 janela)"
- allowScrollToCurrentWindow: true
  $name: Allow scrolling back to current window (no transparency)
  $name:pt-BR: Permitir rolar de volta até a janela atual (nenhuma transparente)
  $description: Allows scrolling the mouse wheel back to layer 0 (all windows opaque) so releasing the modifier key keeps the current window active
  $description:pt-BR: Permite girar a roda do mouse de volta até a camada 0 (nenhuma janela transparente), mantendo a janela atual ativa ao soltar a tecla modificadora
- middleClickFocus: false
  $name: Middle-click focuses revealed window
  $name:pt-BR: Botão do meio foca a janela revelada
  $description: Middle-clicking while holding the modifier key brings the window behind the last transparent layer to the front
  $description:pt-BR: Ao clicar com o botão do meio segurando a tecla modificadora, traz para a frente a janela logo atrás da última camada transparente
- focusOnRelease: true
  $name: Focus revealed window on modifier key release
  $name:pt-BR: Focar janela revelada ao soltar a tecla modificadora
  $description: Automatically brings the window behind the last transparent layer to the front (or opens the Desktop replica) when releasing the modifier key after scrolling the mouse wheel
  $description:pt-BR: Traz automaticamente para a frente a janela logo atrás da última camada transparente (ou abre a réplica do Desktop) ao soltar a tecla modificadora, se houve rotação da roda do mouse
- showTooltip: true
  $name: Show target window tooltip
  $name:pt-BR: Mostrar tooltip com o título da janela
  $description: Displays a compact tooltip near the cursor showing the target that will be activated
  $description:pt-BR: Exibe um pequeno balão próximo ao cursor mostrando o alvo que será acionado
- desktopPeelPopup: true
  $name: Open interactive Desktop replica past the last window
  $name:pt-BR: Abrir cópia interativa do Desktop ao ultrapassar a última janela
  $description: Scrolling past the bottom window and releasing the modifier key or middle-clicking opens an interactive Desktop replica that closes automatically after launching an item
  $description:pt-BR: Ao chegar ao Desktop com a roda do mouse e soltar a tecla modificadora ou clicar com o botão do meio, abre uma réplica da Área de Trabalho que se fecha automaticamente após disparar um atalho ou pasta
- desktopPopupSizePercent: 99
  $name: Desktop window size (%)
  $name:pt-BR: Tamanho da janela do Desktop (%)
  $description: Percentage of the work area occupied by the Desktop window (20 to 100)
  $description:pt-BR: Percentual da área útil ocupado pela janela do Desktop (entre 20 e 100)
- desktopPopupMultiMonitor: cursor
  $name: Monitors shown in the Desktop window
  $name:pt-BR: Monitores exibidos na janela do Desktop
  $options:
    - cursor: Monitor under the mouse cursor
    - all: All monitors
- desktopPopupSingleClick: false
  $name: Single-click to open items in the Desktop window
  $name:pt-BR: Abrir itens do Desktop com clique simples
  $description: Opens shortcuts and folders with a single click inside the Desktop popup window instead of double-clicking
  $description:pt-BR: Quando ativo, abre atalhos e pastas com um único clique dentro da janela popup do Desktop (em vez de duplo clique)
- desktopShortcut: wind
  $name: Shortcut to toggle the Desktop window
  $name:pt-BR: Atalho para abrir/fechar a janela do Desktop
  $description: Key or shortcut that directly toggles the Desktop replica (Windows+D by default)
  $description:pt-BR: Tecla ou combinação que abre a cópia da Área de Trabalho diretamente (Windows+D por padrão)
  $options:
    - wind: Windows + D (Default)
    - disabled: Disabled
    - winz: Windows + Z
    - winq: Windows + Q
    - winesc: Windows + Esc
    - f8: F8
    - f9: F9
    - f10: F10
    - f11: F11
    - f12: F12
    - pause: Pause / Break
    - scroll: Scroll Lock
    - custom: Custom
- desktopShortcutCustom: "win+d"
  $name: Custom Desktop shortcut
  $name:pt-BR: Atalho personalizado do Desktop
  $description: "Used when 'Custom' is selected above. Examples: win+d, ctrl+alt+d, shift+f9, f8"
  $description:pt-BR: "Usado quando 'Custom' está selecionado acima. Exemplos: win+d, ctrl+alt+d, shift+f9, f8"
- interceptShowDesktopButton: false
  $name: Intercept taskbar Show Desktop button
  $name:pt-BR: Interceptar botão Mostrar Área de Trabalho na barra de tarefas
  $description: Intercepts clicks on the far-right Show Desktop area of the taskbar to toggle the Desktop replica instead of minimizing all windows
  $description:pt-BR: Intercepta o clique no canto direito da barra de tarefas para abrir esta cópia da Área de Trabalho em vez de minimizar todas as janelas
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objidl.h>
#include <oleauto.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <exdisp.h>
#include <shellapi.h>
#include <shlguid.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <string>
#include <vector>

namespace {

constexpr UINT WM_APP_APPLY            = WM_APP + 1;
constexpr UINT WM_APP_RESTORE          = WM_APP + 2;
constexpr UINT WM_APP_WHEEL            = WM_APP + 3;
constexpr UINT WM_APP_MIDDLE_CLICK     = WM_APP + 4;
constexpr UINT WM_APP_DESKTOP_SHORTCUT = WM_APP + 5;
constexpr UINT WM_APP_SHOW_DESKTOP_BTN = WM_APP + 6;

constexpr int      kDesktopListViewId       = 1001;
constexpr UINT     kPollIntervalMs          = 40;
constexpr size_t   kMaxPeelDepth            = 16;
constexpr UINT_PTR kDesktopListSubclassId   = 0x4445534B; // "DESK"
constexpr PCWSTR   kTooltipClassName        = L"PeekWindowOpacityTooltipClass";
constexpr PCWSTR   kDesktopPopupClassName   = L"PeekWindowOpacityDesktopPopupClass";

constexpr PCWSTR kSharedMapName = L"Local\\PeekWindowOpacity_Map_v4";
constexpr PCWSTR kSharedEvtName = L"Local\\PeekWindowOpacity_Evt_v4";

struct SharedState {
    volatile LONG seq;
    DWORD         targetVk;
    BYTE          opacity;
    BYTE          active;
    uint32_t      targetCount;
    uint64_t      targetHwnds[kMaxPeelDepth];
};

struct DesktopShortcutConfig {
    bool  enabled = true;
    DWORD vk = 'D';
    bool  needWin = true;
    bool  needCtrl = false;
    bool  needAlt = false;
    bool  needShift = false;
};

constexpr uint64_t kShortcutFlagEnabled   = 1ULL << 32;
constexpr uint64_t kShortcutFlagNeedWin   = 1ULL << 33;
constexpr uint64_t kShortcutFlagNeedCtrl  = 1ULL << 34;
constexpr uint64_t kShortcutFlagNeedAlt   = 1ULL << 35;
constexpr uint64_t kShortcutFlagNeedShift = 1ULL << 36;

uint64_t PackDesktopShortcut(const DesktopShortcutConfig& cfg) {
    uint64_t packed = static_cast<uint64_t>(cfg.vk);
    if (cfg.enabled)   packed |= kShortcutFlagEnabled;
    if (cfg.needWin)   packed |= kShortcutFlagNeedWin;
    if (cfg.needCtrl)  packed |= kShortcutFlagNeedCtrl;
    if (cfg.needAlt)   packed |= kShortcutFlagNeedAlt;
    if (cfg.needShift) packed |= kShortcutFlagNeedShift;
    return packed;
}

DesktopShortcutConfig UnpackDesktopShortcut(uint64_t packed) {
    DesktopShortcutConfig cfg;
    cfg.vk        = static_cast<DWORD>(packed & 0xFFFFFFFFULL);
    cfg.enabled   = (packed & kShortcutFlagEnabled) != 0;
    cfg.needWin   = (packed & kShortcutFlagNeedWin) != 0;
    cfg.needCtrl  = (packed & kShortcutFlagNeedCtrl) != 0;
    cfg.needAlt   = (packed & kShortcutFlagNeedAlt) != 0;
    cfg.needShift = (packed & kShortcutFlagNeedShift) != 0;
    return cfg;
}

struct Settings {
    std::atomic<DWORD> targetVk{VK_RCONTROL};
    std::atomic<BYTE>  opacity{179};
    std::atomic<bool>  trackCursor{false};
    std::atomic<bool>  invertWheel{false};
    std::atomic<bool>  allowScrollToCurrentWindow{true};
    std::atomic<bool>  middleClickFocus{false};
    std::atomic<bool>  focusOnRelease{true};
    std::atomic<bool>  showTooltip{true};
    std::atomic<bool>  desktopPeelPopup{true};
    std::atomic<int>   desktopPopupSizePercent{99};
    std::atomic<bool>  desktopPopupAllMonitors{false};
    std::atomic<bool>  desktopPopupSingleClick{false};
    std::atomic<bool>  interceptShowDesktopButton{false};
};

struct SavedWindowState {
    HWND     hwnd = nullptr;
    bool     hadLayered = false;
    bool     hadValidLwa = false;
    COLORREF origKey = 0;
    BYTE     origAlpha = 255;
    DWORD    origFlags = LWA_ALPHA;
};

struct PopupDesktopItem {
    PITEMID_CHILD pidl = nullptr;
    POINT         screenPt = {};
};

// Dynamically loaded GDI+ Flat API (loaded only inside explorer.exe)
struct GdiPlusApi {
    HMODULE   hModule = nullptr;
    ULONG_PTR token = 0;

    static constexpr int kInterpolationHighQualityBicubic = 7;
    static constexpr int kCombineModeReplace = 0;

    struct StartupInput {
        UINT32 GdiplusVersion;
        void*  DebugEventCallback;
        BOOL   SuppressBackgroundThread;
        BOOL   SuppressExternalCodecs;
    };

    using GdiplusStartup_t            = int(WINAPI*)(ULONG_PTR*, const StartupInput*, void*);
    using GdiplusShutdown_t           = void(WINAPI*)(ULONG_PTR);
    using GdipCreateFromHDC_t         = int(WINAPI*)(HDC, void**);
    using GdipDeleteGraphics_t        = int(WINAPI*)(void*);
    using GdipSetInterpolationMode_t  = int(WINAPI*)(void*, int);
    using GdipSetClipRect_t           = int(WINAPI*)(void*, float, float, float, float, int);
    using GdipResetClip_t             = int(WINAPI*)(void*);
    using GdipLoadImageFromFile_t     = int(WINAPI*)(const WCHAR*, void**);
    using GdipDisposeImage_t          = int(WINAPI*)(void*);
    using GdipGetImageWidth_t         = int(WINAPI*)(void*, UINT*);
    using GdipGetImageHeight_t        = int(WINAPI*)(void*, UINT*);
    using GdipDrawImageRect_t         = int(WINAPI*)(void*, void*, float, float, float, float);

    GdiplusStartup_t           pStartup = nullptr;
    GdiplusShutdown_t          pShutdown = nullptr;
    GdipCreateFromHDC_t        pCreateFromHDC = nullptr;
    GdipDeleteGraphics_t       pDeleteGraphics = nullptr;
    GdipSetInterpolationMode_t pSetInterpolationMode = nullptr;
    GdipSetClipRect_t          pSetClipRect = nullptr;
    GdipResetClip_t            pResetClip = nullptr;
    GdipLoadImageFromFile_t    pLoadImageFromFile = nullptr;
    GdipDisposeImage_t         pDisposeImage = nullptr;
    GdipGetImageWidth_t        pGetImageWidth = nullptr;
    GdipGetImageHeight_t       pGetImageHeight = nullptr;
    GdipDrawImageRect_t        pDrawImageRect = nullptr;

    template <typename T>
    bool LoadFn(T& fn, const char* name) {
        fn = reinterpret_cast<T>(reinterpret_cast<void*>(GetProcAddress(hModule, name)));
        return fn != nullptr;
    }

    bool Init() {
        if (token != 0) {
            return true;
        }
        hModule = LoadLibraryW(L"gdiplus.dll");
        if (!hModule) {
            return false;
        }
        if (!LoadFn(pStartup, "GdiplusStartup") ||
            !LoadFn(pShutdown, "GdiplusShutdown") ||
            !LoadFn(pCreateFromHDC, "GdipCreateFromHDC") ||
            !LoadFn(pDeleteGraphics, "GdipDeleteGraphics") ||
            !LoadFn(pSetInterpolationMode, "GdipSetInterpolationMode") ||
            !LoadFn(pSetClipRect, "GdipSetClipRect") ||
            !LoadFn(pResetClip, "GdipResetClip") ||
            !LoadFn(pLoadImageFromFile, "GdipLoadImageFromFile") ||
            !LoadFn(pDisposeImage, "GdipDisposeImage") ||
            !LoadFn(pGetImageWidth, "GdipGetImageWidth") ||
            !LoadFn(pGetImageHeight, "GdipGetImageHeight") ||
            !LoadFn(pDrawImageRect, "GdipDrawImageRect")) {
            FreeLibrary(hModule);
            hModule = nullptr;
            return false;
        }
        StartupInput input = { 1, nullptr, FALSE, FALSE };
        if (pStartup(&token, &input, nullptr) != 0) {
            token = 0;
            FreeLibrary(hModule);
            hModule = nullptr;
            return false;
        }
        return true;
    }

    void Shutdown() {
        if (token != 0 && pShutdown) {
            pShutdown(token);
            token = 0;
        }
        if (hModule) {
            FreeLibrary(hModule);
            hModule = nullptr;
        }
    }
};

bool                          g_isExplorer = false;
Settings                      g_settings;
std::atomic<uint64_t>         g_desktopShortcutPacked{
    static_cast<uint64_t>('D') | kShortcutFlagEnabled | kShortcutFlagNeedWin
};
std::vector<SavedWindowState> g_savedList;
std::vector<HWND>             g_remoteHwnds;

// Low-level hook synchronous input-suppression state (accessed only on explorer.exe hook thread except atomics)
std::atomic<bool>             g_keyHeld{false};
std::atomic<bool>             g_suppressUntilRelease{false};
std::atomic<bool>             g_swallowTargetKeyUp{false};
std::atomic<bool>             g_swallowAltGrFakeCtrlUp{false};
std::atomic<bool>             g_swallowLButtonUp{false};
std::atomic<bool>             g_swallowRButtonUp{false};
std::atomic<bool>             g_swallowMiddleUp{false};
std::atomic<bool>             g_swallowXButtonUp{false};
std::atomic<bool>             g_swallowShowDesktopUp{false};
std::atomic<DWORD>            g_swallowShortcutUpVk{0};
uint64_t                      g_swallowedKeysMask[4] = {};

// Explorer thread peek session state
bool                          g_sessionActive = false;
bool                          g_wheelRotated = false;
size_t                        g_peelDepth = 1;
UINT_PTR                      g_timerId = 0;

// Tooltip state (accessed only on the explorer.exe hook thread)
HWND    g_tooltipHwnd = nullptr;
HFONT   g_tooltipFont = nullptr;
wchar_t g_tooltipText[160] = {};
SIZE    g_tooltipSize = {0, 0};

// Desktop popup state (g_desktopPopupHwnd is atomic for safe cancellation in Wh_ModUninit)
GdiPlusApi                    g_gdip;
std::atomic<HWND>             g_desktopPopupHwnd{nullptr};
HWND                          g_desktopListHwnd = nullptr;
HIMAGELIST                    g_desktopPopupImgList = nullptr;
IShellFolder*                 g_deskShellFolder = nullptr;
std::vector<PopupDesktopItem> g_popupItems;
HBITMAP                       g_desktopBgBmp = nullptr;
int                           g_desktopBgW = 0;
int                           g_desktopBgH = 0;
int                           g_desktopBorderPx = 4;
HFONT                         g_desktopPopupFont = nullptr;
RECT                          g_desktopSourceRect = {};
ULONGLONG                     g_desktopPopupCreatedTick = 0;
bool                          g_inContextMenu = false;

using ShellExecuteExW_t = decltype(&ShellExecuteExW);
ShellExecuteExW_t g_origShellExecuteExW = nullptr;

HANDLE       g_thread = nullptr;
DWORD        g_threadId = 0;
HHOOK        g_kbHook = nullptr;
HHOOK        g_mouseHook = nullptr;
HANDLE       g_stopEvent = nullptr;

HANDLE       g_sharedMap = nullptr;
SharedState* g_sharedState = nullptr;
HANDLE       g_sharedEvent = nullptr;

bool IsPortugueseUI() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_PORTUGUESE;
}

void GetCurrentProcessName(wchar_t* outName, size_t count) {
    wchar_t path[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        wcsncpy_s(outName, count, L"unknown", _TRUNCATE);
        return;
    }
    const wchar_t* name = wcsrchr(path, L'\\');
    name = name ? (name + 1) : path;
    wcsncpy_s(outName, count, name, _TRUNCATE);
}

bool IsCurrentProcessElevated() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }
    TOKEN_ELEVATION elev = {};
    DWORD size = 0;
    bool elevated = GetTokenInformation(token, TokenElevation, &elev, sizeof(elev), &size) &&
                    elev.TokenIsElevated != 0;
    CloseHandle(token);
    return elevated;
}

std::wstring TrimWhitespace(PCWSTR str) {
    if (!str) {
        return {};
    }
    std::wstring s(str);
    size_t first = s.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos) {
        return {};
    }
    size_t last = s.find_last_not_of(L" \t\r\n");
    return s.substr(first, last - first + 1);
}

DWORD ParseSingleKeyToken(const std::wstring& tok) {
    if (tok.empty()) return 0;

    if (tok.size() == 1) {
        wchar_t ch = static_cast<wchar_t>(towupper(tok[0]));
        if ((ch >= L'A' && ch <= L'Z') || (ch >= L'0' && ch <= L'9')) {
            return static_cast<DWORD>(ch);
        }
    }

    if ((tok[0] == L'f' || tok[0] == L'F') && tok.size() >= 2 && tok.size() <= 3) {
        wchar_t* end = nullptr;
        long fn = wcstol(tok.c_str() + 1, &end, 10);
        if (end && *end == L'\0' && fn >= 1 && fn <= 24) {
            return static_cast<DWORD>(VK_F1 + (fn - 1));
        }
    }

    if (tok.size() > 2 && tok[0] == L'0' && (tok[1] == L'x' || tok[1] == L'X')) {
        wchar_t* end = nullptr;
        unsigned long code = wcstoul(tok.c_str() + 2, &end, 16);
        if (end && *end == L'\0' && code > 0 && code < 256) {
            return static_cast<DWORD>(code);
        }
    }

    if (_wcsicmp(tok.c_str(), L"esc") == 0 || _wcsicmp(tok.c_str(), L"escape") == 0) return VK_ESCAPE;
    if (_wcsicmp(tok.c_str(), L"tab") == 0) return VK_TAB;
    if (_wcsicmp(tok.c_str(), L"space") == 0) return VK_SPACE;
    if (_wcsicmp(tok.c_str(), L"enter") == 0 || _wcsicmp(tok.c_str(), L"return") == 0) return VK_RETURN;
    if (_wcsicmp(tok.c_str(), L"backspace") == 0 || _wcsicmp(tok.c_str(), L"back") == 0) return VK_BACK;
    if (_wcsicmp(tok.c_str(), L"insert") == 0 || _wcsicmp(tok.c_str(), L"ins") == 0) return VK_INSERT;
    if (_wcsicmp(tok.c_str(), L"delete") == 0 || _wcsicmp(tok.c_str(), L"del") == 0) return VK_DELETE;
    if (_wcsicmp(tok.c_str(), L"home") == 0) return VK_HOME;
    if (_wcsicmp(tok.c_str(), L"end") == 0) return VK_END;
    if (_wcsicmp(tok.c_str(), L"pgup") == 0 || _wcsicmp(tok.c_str(), L"pageup") == 0) return VK_PRIOR;
    if (_wcsicmp(tok.c_str(), L"pgdn") == 0 || _wcsicmp(tok.c_str(), L"pagedown") == 0) return VK_NEXT;
    if (_wcsicmp(tok.c_str(), L"up") == 0) return VK_UP;
    if (_wcsicmp(tok.c_str(), L"down") == 0) return VK_DOWN;
    if (_wcsicmp(tok.c_str(), L"left") == 0) return VK_LEFT;
    if (_wcsicmp(tok.c_str(), L"right") == 0) return VK_RIGHT;
    if (_wcsicmp(tok.c_str(), L"pause") == 0 || _wcsicmp(tok.c_str(), L"break") == 0) return VK_PAUSE;
    if (_wcsicmp(tok.c_str(), L"scroll") == 0 || _wcsicmp(tok.c_str(), L"scrolllock") == 0) return VK_SCROLL;
    if (_wcsicmp(tok.c_str(), L"capslock") == 0) return VK_CAPITAL;
    if (_wcsicmp(tok.c_str(), L"numlock") == 0) return VK_NUMLOCK;
    if (_wcsicmp(tok.c_str(), L"apps") == 0 || _wcsicmp(tok.c_str(), L"menu") == 0 ||
        _wcsicmp(tok.c_str(), L"context") == 0 || _wcsicmp(tok.c_str(), L"contextmenu") == 0) {
        return VK_APPS;
    }
    if (_wcsicmp(tok.c_str(), L"prtsc") == 0 || _wcsicmp(tok.c_str(), L"printscreen") == 0 ||
        _wcsicmp(tok.c_str(), L"snapshot") == 0) {
        return VK_SNAPSHOT;
    }
    if (_wcsicmp(tok.c_str(), L"tilde") == 0 || _wcsicmp(tok.c_str(), L"grave") == 0) return VK_OEM_3;
    if (_wcsicmp(tok.c_str(), L"minus") == 0) return VK_OEM_MINUS;
    if (_wcsicmp(tok.c_str(), L"plus") == 0 || _wcsicmp(tok.c_str(), L"equals") == 0) return VK_OEM_PLUS;

    return 0;
}

DWORD ParseModifierKeyToken(const std::wstring& tok) {
    if (tok.empty()) return 0;

    if (_wcsicmp(tok.c_str(), L"rctrl") == 0 || _wcsicmp(tok.c_str(), L"rcontrol") == 0) return VK_RCONTROL;
    if (_wcsicmp(tok.c_str(), L"lctrl") == 0 || _wcsicmp(tok.c_str(), L"lcontrol") == 0 ||
        _wcsicmp(tok.c_str(), L"ctrl") == 0) {
        return VK_LCONTROL;
    }
    if (_wcsicmp(tok.c_str(), L"ralt") == 0 || _wcsicmp(tok.c_str(), L"altgr") == 0 ||
        _wcsicmp(tok.c_str(), L"rmenu") == 0) {
        return VK_RMENU;
    }
    if (_wcsicmp(tok.c_str(), L"lalt") == 0 || _wcsicmp(tok.c_str(), L"lmenu") == 0 ||
        _wcsicmp(tok.c_str(), L"alt") == 0) {
        return VK_LMENU;
    }
    if (_wcsicmp(tok.c_str(), L"rshift") == 0) return VK_RSHIFT;
    if (_wcsicmp(tok.c_str(), L"lshift") == 0 || _wcsicmp(tok.c_str(), L"shift") == 0) return VK_LSHIFT;
    if (_wcsicmp(tok.c_str(), L"rwin") == 0) return VK_RWIN;
    if (_wcsicmp(tok.c_str(), L"lwin") == 0 || _wcsicmp(tok.c_str(), L"win") == 0) return VK_LWIN;

    return ParseSingleKeyToken(tok);
}

DWORD ParseModifierKey(PCWSTR preset, PCWSTR customStr) {
    if (!preset || wcscmp(preset, L"rctrl") == 0) return VK_RCONTROL;
    if (wcscmp(preset, L"lctrl") == 0)    return VK_LCONTROL;
    if (wcscmp(preset, L"ralt") == 0)     return VK_RMENU;
    if (wcscmp(preset, L"lalt") == 0)     return VK_LMENU;
    if (wcscmp(preset, L"rshift") == 0)   return VK_RSHIFT;
    if (wcscmp(preset, L"lshift") == 0)   return VK_LSHIFT;
    if (wcscmp(preset, L"apps") == 0)     return VK_APPS;
    if (wcscmp(preset, L"capslock") == 0) return VK_CAPITAL;
    if (wcscmp(preset, L"scroll") == 0)   return VK_SCROLL;
    if (wcscmp(preset, L"pause") == 0)    return VK_PAUSE;
    if (wcscmp(preset, L"custom") == 0) {
        DWORD vk = ParseModifierKeyToken(TrimWhitespace(customStr));
        if (vk == 0) {
            Wh_Log(L"Invalid custom modifierKey: '%s'", customStr ? customStr : L"");
        }
        return vk;
    }
    return VK_RCONTROL;
}

DesktopShortcutConfig ParseCustomShortcutString(PCWSTR str) {
    DesktopShortcutConfig cfg;
    cfg.enabled = false;
    cfg.vk = 0;
    cfg.needWin = false;
    cfg.needCtrl = false;
    cfg.needAlt = false;
    cfg.needShift = false;

    if (!str || !*str) {
        return cfg;
    }

    std::wstring input(str);
    size_t start = 0;
    while (start <= input.size()) {
        size_t sep = input.find_first_of(L"+ ", start);
        std::wstring tok = (sep == std::wstring::npos)
            ? input.substr(start)
            : input.substr(start, sep - start);

        if (!tok.empty()) {
            if (_wcsicmp(tok.c_str(), L"win") == 0 ||
                _wcsicmp(tok.c_str(), L"lwin") == 0 ||
                _wcsicmp(tok.c_str(), L"rwin") == 0 ||
                _wcsicmp(tok.c_str(), L"super") == 0) {
                cfg.needWin = true;
            } else if (_wcsicmp(tok.c_str(), L"ctrl") == 0 ||
                       _wcsicmp(tok.c_str(), L"control") == 0 ||
                       _wcsicmp(tok.c_str(), L"lctrl") == 0 ||
                       _wcsicmp(tok.c_str(), L"rctrl") == 0) {
                cfg.needCtrl = true;
            } else if (_wcsicmp(tok.c_str(), L"alt") == 0 ||
                       _wcsicmp(tok.c_str(), L"lalt") == 0 ||
                       _wcsicmp(tok.c_str(), L"ralt") == 0) {
                cfg.needAlt = true;
            } else if (_wcsicmp(tok.c_str(), L"shift") == 0 ||
                       _wcsicmp(tok.c_str(), L"lshift") == 0 ||
                       _wcsicmp(tok.c_str(), L"rshift") == 0) {
                cfg.needShift = true;
            } else {
                DWORD vk = ParseSingleKeyToken(tok);
                if (vk != 0) {
                    cfg.vk = vk;
                }
            }
        }

        if (sep == std::wstring::npos) {
            break;
        }
        start = sep + 1;
    }

    if (cfg.vk != 0) {
        cfg.enabled = true;
    }
    return cfg;
}

DesktopShortcutConfig BuildDesktopShortcutConfig(PCWSTR preset, PCWSTR customStr) {
    if (!preset || wcscmp(preset, L"wind") == 0) {
        return { true, 'D', true, false, false, false };
    }
    if (wcscmp(preset, L"disabled") == 0) {
        return { false, 0, false, false, false, false };
    }
    if (wcscmp(preset, L"winz") == 0) {
        return { true, 'Z', true, false, false, false };
    }
    if (wcscmp(preset, L"winq") == 0) {
        return { true, 'Q', true, false, false, false };
    }
    if (wcscmp(preset, L"winesc") == 0) {
        return { true, VK_ESCAPE, true, false, false, false };
    }
    if (wcscmp(preset, L"f8") == 0)  return { true, VK_F8, false, false, false, false };
    if (wcscmp(preset, L"f9") == 0)  return { true, VK_F9, false, false, false, false };
    if (wcscmp(preset, L"f10") == 0) return { true, VK_F10, false, false, false, false };
    if (wcscmp(preset, L"f11") == 0) return { true, VK_F11, false, false, false, false };
    if (wcscmp(preset, L"f12") == 0) return { true, VK_F12, false, false, false, false };
    if (wcscmp(preset, L"pause") == 0)  return { true, VK_PAUSE, false, false, false, false };
    if (wcscmp(preset, L"scroll") == 0) return { true, VK_SCROLL, false, false, false, false };
    if (wcscmp(preset, L"custom") == 0) {
        return ParseCustomShortcutString(customStr);
    }
    return { true, 'D', true, false, false, false };
}

void SyncSharedSettings() {
    if (!g_sharedState) {
        return;
    }
    g_sharedState->targetVk = g_settings.targetVk.load(std::memory_order_relaxed);
    g_sharedState->opacity = g_settings.opacity.load(std::memory_order_relaxed);
}

void LoadSettings() {
    PCWSTR keyName = Wh_GetStringSetting(L"modifierKey");
    PCWSTR keyCustom = Wh_GetStringSetting(L"modifierKeyCustom");
    g_settings.targetVk.store(ParseModifierKey(keyName, keyCustom), std::memory_order_relaxed);
    Wh_FreeStringSetting(keyName);
    Wh_FreeStringSetting(keyCustom);

    int op = Wh_GetIntSetting(L"opacity");
    if (op < 0) op = 0;
    if (op > 255) op = 255;
    g_settings.opacity.store(static_cast<BYTE>(op), std::memory_order_relaxed);

    g_settings.trackCursor.store(Wh_GetIntSetting(L"trackCursor") != 0, std::memory_order_relaxed);
    g_settings.invertWheel.store(Wh_GetIntSetting(L"invertWheel") != 0, std::memory_order_relaxed);
    g_settings.allowScrollToCurrentWindow.store(Wh_GetIntSetting(L"allowScrollToCurrentWindow") != 0, std::memory_order_relaxed);
    g_settings.middleClickFocus.store(Wh_GetIntSetting(L"middleClickFocus") != 0, std::memory_order_relaxed);
    g_settings.focusOnRelease.store(Wh_GetIntSetting(L"focusOnRelease") != 0, std::memory_order_relaxed);
    g_settings.showTooltip.store(Wh_GetIntSetting(L"showTooltip") != 0, std::memory_order_relaxed);
    g_settings.desktopPeelPopup.store(Wh_GetIntSetting(L"desktopPeelPopup") != 0, std::memory_order_relaxed);

    int pct = Wh_GetIntSetting(L"desktopPopupSizePercent");
    if (pct < 20) pct = 20;
    if (pct > 100) pct = 100;
    g_settings.desktopPopupSizePercent.store(pct, std::memory_order_relaxed);

    PCWSTR monMode = Wh_GetStringSetting(L"desktopPopupMultiMonitor");
    g_settings.desktopPopupAllMonitors.store(wcscmp(monMode, L"all") == 0, std::memory_order_relaxed);
    Wh_FreeStringSetting(monMode);

    g_settings.desktopPopupSingleClick.store(Wh_GetIntSetting(L"desktopPopupSingleClick") != 0, std::memory_order_relaxed);
    g_settings.interceptShowDesktopButton.store(Wh_GetIntSetting(L"interceptShowDesktopButton") != 0, std::memory_order_relaxed);

    PCWSTR preset = Wh_GetStringSetting(L"desktopShortcut");
    PCWSTR customStr = Wh_GetStringSetting(L"desktopShortcutCustom");
    DesktopShortcutConfig sc = BuildDesktopShortcutConfig(preset, customStr);
    Wh_FreeStringSetting(preset);
    Wh_FreeStringSetting(customStr);

    g_desktopShortcutPacked.store(PackDesktopShortcut(sc), std::memory_order_relaxed);

    if (g_isExplorer) {
        SyncSharedSettings();
    }
}

BOOL WINAPI ShellExecuteExW_Hook(SHELLEXECUTEINFOW* pExecInfo) {
    BOOL result = g_origShellExecuteExW(pExecInfo);
    HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
    if (result &&
        !g_inContextMenu &&
        GetCurrentThreadId() == g_threadId &&
        popup != nullptr &&
        IsWindow(popup)) {
        bool isProperties = pExecInfo && pExecInfo->lpVerb &&
                            (_wcsicmp(pExecInfo->lpVerb, L"properties") == 0);
        if (!isProperties) {
            PostMessageW(popup, WM_CLOSE, 0, 0);
        }
    }
    return result;
}

LRESULT CALLBACK TooltipWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rc;
            GetClientRect(hwnd, &rc);

            HBRUSH bgBrush = CreateSolidBrush(RGB(28, 28, 32));
            FillRect(hdc, &rc, bgBrush);
            DeleteObject(bgBrush);

            HBRUSH borderBrush = CreateSolidBrush(RGB(88, 88, 96));
            FrameRect(hdc, &rc, borderBrush);
            DeleteObject(borderBrush);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(244, 244, 248));

            HGDIOBJ oldFont = g_tooltipFont ? SelectObject(hdc, g_tooltipFont) : nullptr;
            RECT rcText = { rc.left + 10, rc.top + 6, rc.right - 10, rc.bottom - 6 };
            DrawTextW(hdc, g_tooltipText, -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
            if (oldFont) {
                SelectObject(hdc, oldFont);
            }

            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

HMODULE GetCurrentModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&TooltipWndProc),
        &hMod);
    return hMod ? hMod : GetModuleHandleW(nullptr);
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow")));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) {
            return dpi;
        }
    }
    HDC hdc = GetDC(hwnd);
    UINT dpi = 96;
    if (hdc) {
        int px = GetDeviceCaps(hdc, LOGPIXELSX);
        if (px > 0) {
            dpi = static_cast<UINT>(px);
        }
        ReleaseDC(hwnd, hdc);
    }
    return dpi;
}

int GetDesktopBorderThickness(HWND hwnd) {
    UINT dpi = GetWindowDpiSafe(hwnd);
    return std::max(4, MulDiv(4, static_cast<int>(dpi), 96));
}

COLORREF GetDesktopPopupBorderAccentColor() {
    DWORD color = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&color, &opaque))) {
        BYTE r = static_cast<BYTE>((color >> 16) & 0xFF);
        BYTE g = static_cast<BYTE>((color >> 8) & 0xFF);
        BYTE b = static_cast<BYTE>(color & 0xFF);
        int lum = (299 * static_cast<int>(r) + 587 * static_cast<int>(g) + 114 * static_cast<int>(b)) / 1000;
        if (lum >= 55) {
            return RGB(r, g, b);
        }
    }
    return RGB(0, 130, 240);
}

void DrawDesktopPopupBorder(HWND hwnd, HDC hdc) {
    RECT rc = {};
    GetClientRect(hwnd, &rc);
    int b = std::max(3, g_desktopBorderPx);

    COLORREF accent = GetDesktopPopupBorderAccentColor();
    HBRUSH outerBrush = CreateSolidBrush(RGB(18, 18, 22));
    HBRUSH accentBrush = CreateSolidBrush(accent);
    HBRUSH innerBrush = CreateSolidBrush(RGB(235, 240, 248));

    // Outermost 1px dark line for contrast against light wallpapers
    FrameRect(hdc, &rc, outerBrush);
    InflateRect(&rc, -1, -1);

    // Middle accent frame for high visibility even over the real desktop
    int accentThickness = std::max(1, b - 2);
    for (int i = 0; i < accentThickness; i++) {
        if (rc.right <= rc.left || rc.bottom <= rc.top) break;
        FrameRect(hdc, &rc, accentBrush);
        InflateRect(&rc, -1, -1);
    }

    // Innermost 1px crisp highlight line for contrast against dark wallpapers
    if (rc.right > rc.left && rc.bottom > rc.top) {
        FrameRect(hdc, &rc, innerBrush);
    }

    DeleteObject(innerBrush);
    DeleteObject(accentBrush);
    DeleteObject(outerBrush);
}

void FocusWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return;
    }

    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    } else if (GetForegroundWindow() == hwnd) {
        return;
    }

    if (SetForegroundWindow(hwnd)) {
        return;
    }

    HWND fg = GetForegroundWindow();
    DWORD fgTid = fg ? GetWindowThreadProcessId(fg, nullptr) : 0;
    DWORD curTid = GetCurrentThreadId();
    bool attached = false;

    if (fgTid != 0 && fgTid != curTid) {
        attached = AttachThreadInput(curTid, fgTid, TRUE) != FALSE;
    }

    BringWindowToTop(hwnd);
    SetForegroundWindow(hwnd);

    if (attached) {
        AttachThreadInput(curTid, fgTid, FALSE);
    }
}

void DrawWallpaperImageInRect(
    void* graphics,
    LPCWSTR imgPath,
    RECT rcMonSrc,
    RECT rcSourceDesktop,
    int dstW,
    int dstH,
    DESKTOP_WALLPAPER_POSITION pos) {
    if (!graphics || !imgPath || !*imgPath || g_gdip.token == 0) {
        return;
    }

    void* img = nullptr;
    if (g_gdip.pLoadImageFromFile(imgPath, &img) != 0 || !img) {
        return;
    }

    UINT rawW = 0;
    UINT rawH = 0;
    g_gdip.pGetImageWidth(img, &rawW);
    g_gdip.pGetImageHeight(img, &rawH);
    if (rawW == 0 || rawH == 0) {
        g_gdip.pDisposeImage(img);
        return;
    }

    double srcTotalW = std::max<LONG>(1, rcSourceDesktop.right - rcSourceDesktop.left);
    double srcTotalH = std::max<LONG>(1, rcSourceDesktop.bottom - rcSourceDesktop.top);
    double scaleX = static_cast<double>(dstW) / srcTotalW;
    double scaleY = static_cast<double>(dstH) / srcTotalH;

    float monX = static_cast<float>((rcMonSrc.left - rcSourceDesktop.left) * scaleX);
    float monY = static_cast<float>((rcMonSrc.top - rcSourceDesktop.top) * scaleY);
    float monW = static_cast<float>((rcMonSrc.right - rcMonSrc.left) * scaleX);
    float monH = static_cast<float>((rcMonSrc.bottom - rcMonSrc.top) * scaleY);

    if (monW <= 0.0f || monH <= 0.0f) {
        g_gdip.pDisposeImage(img);
        return;
    }

    g_gdip.pSetClipRect(graphics, monX, monY, monW, monH, GdiPlusApi::kCombineModeReplace);

    double imgW = static_cast<double>(rawW);
    double imgH = static_cast<double>(rawH);

    if (pos == DWPOS_STRETCH) {
        g_gdip.pDrawImageRect(graphics, img, monX, monY, monW, monH);
    } else if (pos == DWPOS_FIT) {
        double s = std::min(monW / imgW, monH / imgH);
        float drawW = static_cast<float>(imgW * s);
        float drawH = static_cast<float>(imgH * s);
        float drawX = monX + (monW - drawW) * 0.5f;
        float drawY = monY + (monH - drawH) * 0.5f;
        g_gdip.pDrawImageRect(graphics, img, drawX, drawY, drawW, drawH);
    } else if (pos == DWPOS_CENTER) {
        float drawW = static_cast<float>(imgW * scaleX);
        float drawH = static_cast<float>(imgH * scaleY);
        float drawX = monX + (monW - drawW) * 0.5f;
        float drawY = monY + (monH - drawH) * 0.5f;
        g_gdip.pDrawImageRect(graphics, img, drawX, drawY, drawW, drawH);
    } else if (pos == DWPOS_TILE) {
        float tileW = std::max(1.0f, static_cast<float>(imgW * scaleX));
        float tileH = std::max(1.0f, static_cast<float>(imgH * scaleY));
        for (float ty = monY; ty < monY + monH; ty += tileH) {
            for (float tx = monX; tx < monX + monW; tx += tileW) {
                g_gdip.pDrawImageRect(graphics, img, tx, ty, tileW, tileH);
            }
        }
    } else {
        double s = std::max(monW / imgW, monH / imgH);
        float drawW = static_cast<float>(imgW * s);
        float drawH = static_cast<float>(imgH * s);
        float drawX = monX + (monW - drawW) * 0.5f;
        float drawY = monY + (monH - drawH) * 0.5f;
        g_gdip.pDrawImageRect(graphics, img, drawX, drawY, drawW, drawH);
    }

    g_gdip.pResetClip(graphics);
    g_gdip.pDisposeImage(img);
}

void ReleaseDesktopBgBitmap() {
    if (g_desktopBgBmp) {
        DeleteObject(g_desktopBgBmp);
        g_desktopBgBmp = nullptr;
    }
    g_desktopBgW = 0;
    g_desktopBgH = 0;
}

HBITMAP CreateDesktopWallpaperBitmap(RECT rcSourceDesktop, int dstW, int dstH) {
    if (dstW <= 0 || dstH <= 0) {
        return nullptr;
    }

    HDC screenDC = GetDC(nullptr);
    HDC memDC = CreateCompatibleDC(screenDC);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = dstW;
    bmi.bmiHeader.biHeight = -dstH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screenDC);

    if (!hBmp) {
        DeleteDC(memDC);
        return nullptr;
    }

    HGDIOBJ oldBmp = SelectObject(memDC, hBmp);

    COLORREF bgColor = GetSysColor(COLOR_DESKTOP);
    IDesktopWallpaper* pWallpaper = nullptr;
    HRESULT hrWp = CoCreateInstance(
        CLSID_DesktopWallpaper,
        nullptr,
        CLSCTX_ALL,
        IID_PPV_ARGS(&pWallpaper));

    if (SUCCEEDED(hrWp) && pWallpaper) {
        pWallpaper->GetBackgroundColor(&bgColor);
    }

    RECT rcFull = {0, 0, dstW, dstH};
    HBRUSH bgBrush = CreateSolidBrush(bgColor);
    FillRect(memDC, &rcFull, bgBrush);
    DeleteObject(bgBrush);

    if (g_gdip.token != 0) {
        void* graphics = nullptr;
        if (g_gdip.pCreateFromHDC(memDC, &graphics) == 0 && graphics) {
            g_gdip.pSetInterpolationMode(graphics, GdiPlusApi::kInterpolationHighQualityBicubic);

            if (SUCCEEDED(hrWp) && pWallpaper) {
                DESKTOP_WALLPAPER_POSITION pos = DWPOS_FILL;
                pWallpaper->GetPosition(&pos);

                UINT monCount = 0;
                pWallpaper->GetMonitorDevicePathCount(&monCount);

                if (pos == DWPOS_SPAN) {
                    RECT rcVirt = {
                        GetSystemMetrics(SM_XVIRTUALSCREEN),
                        GetSystemMetrics(SM_YVIRTUALSCREEN),
                        GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN),
                        GetSystemMetrics(SM_YVIRTUALSCREEN) + GetSystemMetrics(SM_CYVIRTUALSCREEN)
                    };

                    LPWSTR wpPath = nullptr;
                    if (monCount > 0) {
                        LPWSTR monId = nullptr;
                        if (SUCCEEDED(pWallpaper->GetMonitorDevicePathAt(0, &monId)) && monId) {
                            pWallpaper->GetWallpaper(monId, &wpPath);
                            CoTaskMemFree(monId);
                        }
                    }

                    if (wpPath && *wpPath) {
                        DrawWallpaperImageInRect(graphics, wpPath, rcVirt, rcSourceDesktop, dstW, dstH, DWPOS_SPAN);
                    }
                    if (wpPath) {
                        CoTaskMemFree(wpPath);
                    }
                } else {
                    for (UINT i = 0; i < monCount; i++) {
                        LPWSTR monId = nullptr;
                        if (FAILED(pWallpaper->GetMonitorDevicePathAt(i, &monId)) || !monId) {
                            continue;
                        }

                        RECT rcMon = {};
                        RECT rcIntersect = {};
                        if (SUCCEEDED(pWallpaper->GetMonitorRECT(monId, &rcMon)) &&
                            IntersectRect(&rcIntersect, &rcMon, &rcSourceDesktop)) {
                            LPWSTR wpPath = nullptr;
                            if (SUCCEEDED(pWallpaper->GetWallpaper(monId, &wpPath)) && wpPath) {
                                if (*wpPath) {
                                    DrawWallpaperImageInRect(graphics, wpPath, rcMon, rcSourceDesktop, dstW, dstH, pos);
                                }
                                CoTaskMemFree(wpPath);
                            }
                        }
                        CoTaskMemFree(monId);
                    }
                }
            } else {
                wchar_t fallbackPath[MAX_PATH] = {};
                if (SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(fallbackPath), fallbackPath, 0) &&
                    *fallbackPath) {
                    DrawWallpaperImageInRect(graphics, fallbackPath, rcSourceDesktop, rcSourceDesktop, dstW, dstH, DWPOS_FILL);
                } else {
                    PaintDesktop(memDC);
                }
            }

            g_gdip.pDeleteGraphics(graphics);
        }
    } else if (FAILED(hrWp) || !pWallpaper) {
        PaintDesktop(memDC);
    }

    if (pWallpaper) {
        pWallpaper->Release();
    }

    SelectObject(memDC, oldBmp);
    DeleteDC(memDC);
    return hBmp;
}

void PaintDesktopBackgroundToDC(HDC hdc, RECT rcTarget) {
    int w = rcTarget.right - rcTarget.left;
    int h = rcTarget.bottom - rcTarget.top;
    if (w <= 0 || h <= 0) {
        return;
    }

    if (g_desktopBgBmp) {
        HDC memDC = CreateCompatibleDC(hdc);
        HGDIOBJ oldBmp = SelectObject(memDC, g_desktopBgBmp);
        BitBlt(
            hdc,
            rcTarget.left,
            rcTarget.top,
            w,
            h,
            memDC,
            rcTarget.left,
            rcTarget.top,
            SRCCOPY);
        SelectObject(memDC, oldBmp);
        DeleteDC(memDC);
    } else {
        HBRUSH br = CreateSolidBrush(GetSysColor(COLOR_DESKTOP));
        FillRect(hdc, &rcTarget, br);
        DeleteObject(br);
    }
}

HWND FindDescendantByClass(HWND parent, PCWSTR className) {
    HWND child = nullptr;
    while ((child = FindWindowExW(parent, child, nullptr, nullptr)) != nullptr) {
        wchar_t cls[64] = {};
        if (GetClassNameW(child, cls, ARRAYSIZE(cls)) && wcscmp(cls, className) == 0) {
            return child;
        }
        HWND found = FindDescendantByClass(child, className);
        if (found) {
            return found;
        }
    }
    return nullptr;
}

HWND FindListViewChild(HWND parent) {
    return FindDescendantByClass(parent, WC_LISTVIEWW);
}

bool IsShowDesktopButtonAtPoint(POINT pt) {
    HWND hTray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!hTray || !IsWindowVisible(hTray)) {
        return false;
    }

    RECT rcTray = {};
    if (!GetWindowRect(hTray, &rcTray) || !PtInRect(&rcTray, pt)) {
        return false;
    }

    HWND hAtPt = WindowFromPoint(pt);
    if (!hAtPt) {
        return false;
    }
    HWND hRoot = GetAncestor(hAtPt, GA_ROOT);
    if (hRoot != hTray) {
        return false;
    }

    // 1. Classic Win32 Show Desktop button (Windows 10 / ExplorerPatcher / StartAllBack)
    HWND hClassicBtn = FindDescendantByClass(hTray, L"TrayShowDesktopButtonWClass");
    if (hClassicBtn && IsWindowVisible(hClassicBtn)) {
        RECT rcBtn = {};
        if (GetWindowRect(hClassicBtn, &rcBtn) && !IsRectEmpty(&rcBtn)) {
            return PtInRect(&rcBtn, pt) != FALSE;
        }
    }

    // 2. Windows 11 XAML taskbar right-edge strip inside Shell_TrayWnd
    UINT dpi = GetWindowDpiSafe(hTray);
    int stripWidth = std::max(10, MulDiv(12, static_cast<int>(dpi), 96));

    bool isRtl = (GetWindowLongPtrW(hTray, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    if (isRtl) {
        return pt.x >= rcTray.left && pt.x < rcTray.left + stripWidth;
    }
    return pt.x >= rcTray.right - stripWidth && pt.x <= rcTray.right;
}

bool GetRealDesktopFolderView(IFolderView** ppFolderView, HWND* phViewWnd) {
    if (!ppFolderView) {
        return false;
    }
    *ppFolderView = nullptr;
    if (phViewWnd) {
        *phViewWnd = nullptr;
    }

    IShellWindows* pShellWindows = nullptr;
    HRESULT hr = CoCreateInstance(
        CLSID_ShellWindows,
        nullptr,
        CLSCTX_LOCAL_SERVER | CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pShellWindows));
    if (FAILED(hr) || !pShellWindows) {
        return false;
    }

    VARIANT vtEmpty;
    VariantInit(&vtEmpty);
    long hwndDesktop = 0;
    IDispatch* pDisp = nullptr;
    hr = pShellWindows->FindWindowSW(
        &vtEmpty,
        &vtEmpty,
        SWC_DESKTOP,
        &hwndDesktop,
        SWFO_NEEDDISPATCH,
        &pDisp);
    pShellWindows->Release();

    if (FAILED(hr) || !pDisp) {
        return false;
    }

    IServiceProvider* pSp = nullptr;
    hr = pDisp->QueryInterface(IID_PPV_ARGS(&pSp));
    pDisp->Release();
    if (FAILED(hr) || !pSp) {
        return false;
    }

    IShellBrowser* pShellBrowser = nullptr;
    hr = pSp->QueryService(SID_STopLevelBrowser, IID_PPV_ARGS(&pShellBrowser));
    pSp->Release();
    if (FAILED(hr) || !pShellBrowser) {
        return false;
    }

    IShellView* pShellView = nullptr;
    hr = pShellBrowser->QueryActiveShellView(&pShellView);
    pShellBrowser->Release();
    if (FAILED(hr) || !pShellView) {
        return false;
    }

    if (phViewWnd) {
        pShellView->GetWindow(phViewWnd);
    }

    hr = pShellView->QueryInterface(IID_PPV_ARGS(ppFolderView));
    pShellView->Release();
    return SUCCEEDED(hr) && (*ppFolderView != nullptr);
}

void ClearPopupDesktopItems() {
    for (auto& item : g_popupItems) {
        if (item.pidl) {
            ILFree(item.pidl);
            item.pidl = nullptr;
        }
    }
    g_popupItems.clear();

    if (g_deskShellFolder) {
        g_deskShellFolder->Release();
        g_deskShellFolder = nullptr;
    }
}

void LaunchPopupItem(int itemIdx) {
    HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
    if (itemIdx < 0 || static_cast<size_t>(itemIdx) >= g_popupItems.size() || !g_deskShellFolder) {
        return;
    }

    PITEMID_CHILD pidl = g_popupItems[itemIdx].pidl;
    if (!pidl) {
        return;
    }

    IContextMenu* pCtxMenu = nullptr;
    LPCITEMIDLIST apidl[1] = { pidl };
    HRESULT hr = g_deskShellFolder->GetUIObjectOf(
        popup,
        1,
        apidl,
        IID_IContextMenu,
        nullptr,
        reinterpret_cast<void**>(&pCtxMenu));

    if (SUCCEEDED(hr) && pCtxMenu) {
        HMENU hMenu = CreatePopupMenu();
        if (hMenu) {
            if (SUCCEEDED(pCtxMenu->QueryContextMenu(hMenu, 0, 1, 0x7FFF, CMF_DEFAULTONLY))) {
                UINT defCmd = GetMenuDefaultItem(hMenu, FALSE, 0);
                CMINVOKECOMMANDINFOEX ici = {};
                ici.cbSize = sizeof(ici);
                ici.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
                ici.hwnd = popup;
                if (defCmd != static_cast<UINT>(-1) && defCmd >= 1) {
                    ici.lpVerb = MAKEINTRESOURCEA(defCmd - 1);
                    ici.lpVerbW = MAKEINTRESOURCEW(defCmd - 1);
                }
                ici.nShow = SW_SHOWNORMAL;
                GetCursorPos(&ici.ptInvoke);
                pCtxMenu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&ici));
            }
            DestroyMenu(hMenu);
        }
        pCtxMenu->Release();
    }

    if (popup && IsWindow(popup)) {
        PostMessageW(popup, WM_CLOSE, 0, 0);
    }
}

void ShowPopupItemContextMenu(int itemIdx, POINT screenPt) {
    HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
    if (itemIdx < 0 || static_cast<size_t>(itemIdx) >= g_popupItems.size() || !g_deskShellFolder) {
        return;
    }

    PITEMID_CHILD pidl = g_popupItems[itemIdx].pidl;
    if (!pidl) {
        return;
    }

    IContextMenu* pCtxMenu = nullptr;
    LPCITEMIDLIST apidl[1] = { pidl };
    HRESULT hr = g_deskShellFolder->GetUIObjectOf(
        popup,
        1,
        apidl,
        IID_IContextMenu,
        nullptr,
        reinterpret_cast<void**>(&pCtxMenu));

    if (SUCCEEDED(hr) && pCtxMenu) {
        HMENU hMenu = CreatePopupMenu();
        if (hMenu) {
            if (SUCCEEDED(pCtxMenu->QueryContextMenu(hMenu, 0, 1, 0x7FFF, CMF_NORMAL))) {
                g_inContextMenu = true;
                UINT cmd = TrackPopupMenuEx(
                    hMenu,
                    TPM_RETURNCMD | TPM_RIGHTBUTTON,
                    screenPt.x,
                    screenPt.y,
                    popup,
                    nullptr);
                if (cmd >= 1) {
                    CMINVOKECOMMANDINFOEX ici = {};
                    ici.cbSize = sizeof(ici);
                    ici.fMask = CMIC_MASK_UNICODE | CMIC_MASK_PTINVOKE;
                    ici.hwnd = popup;
                    ici.lpVerb = MAKEINTRESOURCEA(cmd - 1);
                    ici.lpVerbW = MAKEINTRESOURCEW(cmd - 1);
                    ici.nShow = SW_SHOWNORMAL;
                    ici.ptInvoke = screenPt;
                    pCtxMenu->InvokeCommand(reinterpret_cast<CMINVOKECOMMANDINFO*>(&ici));
                }
                g_inContextMenu = false;
                if (cmd >= 1 && popup && IsWindow(popup)) {
                    PostMessageW(popup, WM_CLOSE, 0, 0);
                }
            }
            DestroyMenu(hMenu);
        }
        pCtxMenu->Release();
    }
}

HICON CreateScaledIconFromSource(HIMAGELIST hSrcIml, int imageIdx, int targetW, int targetH) {
    if (!hSrcIml || imageIdx < 0 || targetW <= 0 || targetH <= 0) {
        return nullptr;
    }

    HICON hSrcIcon = ImageList_GetIcon(hSrcIml, imageIdx, ILD_TRANSPARENT);
    if (!hSrcIcon) {
        return nullptr;
    }

    int srcW = 0;
    int srcH = 0;
    ImageList_GetIconSize(hSrcIml, &srcW, &srcH);
    if (srcW == targetW && srcH == targetH) {
        return hSrcIcon;
    }

    HDC screenDC = GetDC(nullptr);
    HDC colorDC = CreateCompatibleDC(screenDC);
    HDC maskDC = CreateCompatibleDC(screenDC);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = targetW;
    bmi.bmiHeader.biHeight = -targetH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* colorBits = nullptr;
    HBITMAP hColorBmp = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &colorBits, nullptr, 0);
    HBITMAP hMaskBmp = CreateBitmap(targetW, targetH, 1, 1, nullptr);
    ReleaseDC(nullptr, screenDC);

    HICON hScaledIcon = nullptr;
    if (hColorBmp && hMaskBmp) {
        ZeroMemory(colorBits, static_cast<size_t>(targetW) * static_cast<size_t>(targetH) * 4);
        HGDIOBJ oldColor = SelectObject(colorDC, hColorBmp);
        HGDIOBJ oldMask = SelectObject(maskDC, hMaskBmp);

        PatBlt(maskDC, 0, 0, targetW, targetH, BLACKNESS);
        DrawIconEx(colorDC, 0, 0, hSrcIcon, targetW, targetH, 0, nullptr, DI_NORMAL);

        SelectObject(colorDC, oldColor);
        SelectObject(maskDC, oldMask);

        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmColor = hColorBmp;
        ii.hbmMask = hMaskBmp;
        hScaledIcon = CreateIconIndirect(&ii);
    }

    if (hColorBmp) DeleteObject(hColorBmp);
    if (hMaskBmp) DeleteObject(hMaskBmp);
    DeleteDC(colorDC);
    DeleteDC(maskDC);
    DestroyIcon(hSrcIcon);

    return hScaledIcon;
}

void RepositionPopupListViewItems(HWND hLv) {
    if (!hLv || !IsWindow(hLv) || g_popupItems.empty()) {
        return;
    }

    RECT rcClient = {};
    GetClientRect(hLv, &rcClient);
    int dstW = rcClient.right - rcClient.left;
    int dstH = rcClient.bottom - rcClient.top;
    if (dstW <= 0 || dstH <= 0) {
        return;
    }

    double srcW = std::max<LONG>(1, g_desktopSourceRect.right - g_desktopSourceRect.left);
    double srcH = std::max<LONG>(1, g_desktopSourceRect.bottom - g_desktopSourceRect.top);
    double scaleX = static_cast<double>(dstW) / srcW;
    double scaleY = static_cast<double>(dstH) / srcH;

    int marginX = std::max(24, static_cast<int>(std::lround(48 * scaleX)));
    int marginY = std::max(24, static_cast<int>(std::lround(48 * scaleY)));
    int maxX = std::max(0, dstW - marginX);
    int maxY = std::max(0, dstH - marginY);

    SendMessageW(hLv, WM_SETREDRAW, FALSE, 0);
    for (size_t i = 0; i < g_popupItems.size(); i++) {
        int px = static_cast<int>(std::lround((g_popupItems[i].screenPt.x - g_desktopSourceRect.left) * scaleX));
        int py = static_cast<int>(std::lround((g_popupItems[i].screenPt.y - g_desktopSourceRect.top) * scaleY));
        px = std::clamp(px, 0, maxX);
        py = std::clamp(py, 0, maxY);
        ListView_SetItemPosition(hLv, static_cast<int>(i), px, py);
    }
    SendMessageW(hLv, WM_SETREDRAW, TRUE, 0);
}

void PopulatePopupDesktopListView(HWND hLv) {
    ClearPopupDesktopItems();
    ListView_DeleteAllItems(hLv);

    if (g_desktopPopupImgList) {
        ImageList_Destroy(g_desktopPopupImgList);
        g_desktopPopupImgList = nullptr;
    }

    RECT rcClient = {};
    GetClientRect(hLv, &rcClient);
    int dstW = rcClient.right - rcClient.left;
    int dstH = rcClient.bottom - rcClient.top;
    if (dstW <= 0 || dstH <= 0) {
        return;
    }

    double srcW = std::max<LONG>(1, g_desktopSourceRect.right - g_desktopSourceRect.left);
    double srcH = std::max<LONG>(1, g_desktopSourceRect.bottom - g_desktopSourceRect.top);
    double scaleX = static_cast<double>(dstW) / srcW;
    double scaleY = static_cast<double>(dstH) / srcH;

    IFolderView* pDeskFv = nullptr;
    HWND hDeskViewWnd = nullptr;
    if (!GetRealDesktopFolderView(&pDeskFv, &hDeskViewWnd) || !pDeskFv) {
        return;
    }

    if (FAILED(pDeskFv->GetFolder(IID_PPV_ARGS(&g_deskShellFolder))) || !g_deskShellFolder) {
        pDeskFv->Release();
        return;
    }

    HWND hDeskLv = hDeskViewWnd ? FindListViewChild(hDeskViewWnd) : nullptr;
    if (!hDeskLv) {
        pDeskFv->Release();
        return;
    }

    HIMAGELIST hDeskImgList = ListView_GetImageList(hDeskLv, LVSIL_NORMAL);
    int deskIconW = 48;
    int deskIconH = 48;
    if (hDeskImgList) {
        ImageList_GetIconSize(hDeskImgList, &deskIconW, &deskIconH);
    }

    int scaledIconW = std::max(16, static_cast<int>(std::lround(deskIconW * scaleX)));
    int scaledIconH = std::max(16, static_cast<int>(std::lround(deskIconH * scaleY)));

    int deskItemCount = ListView_GetItemCount(hDeskLv);
    g_desktopPopupImgList = ImageList_Create(
        scaledIconW,
        scaledIconH,
        ILC_COLOR32 | ILC_MASK,
        std::max(8, deskItemCount),
        8);
    if (g_desktopPopupImgList) {
        ListView_SetImageList(hLv, g_desktopPopupImgList, LVSIL_NORMAL);
    }

    COLORREF textColor = ListView_GetTextColor(hDeskLv);
    if (textColor == CLR_NONE || textColor == CLR_DEFAULT) {
        textColor = RGB(255, 255, 255);
    }
    ListView_SetBkColor(hLv, CLR_NONE);
    ListView_SetTextBkColor(hLv, CLR_NONE);
    ListView_SetTextColor(hLv, textColor);

    DWORD deskEx = ListView_GetExtendedListViewStyle(hDeskLv);
    DWORD shadowFlag = (deskEx & LVS_EX_TRANSPARENTSHADOWTEXT) ? LVS_EX_TRANSPARENTSHADOWTEXT : 0;
    bool singleClick = g_settings.desktopPopupSingleClick.load(std::memory_order_relaxed);
    DWORD exMask = LVS_EX_TRANSPARENTBKGND | LVS_EX_TRANSPARENTSHADOWTEXT | LVS_EX_DOUBLEBUFFER | LVS_EX_ONECLICKACTIVATE;
    DWORD exLv = LVS_EX_TRANSPARENTBKGND | shadowFlag | LVS_EX_DOUBLEBUFFER |
                 (singleClick ? LVS_EX_ONECLICKACTIVATE : 0);
    ListView_SetExtendedListViewStyleEx(hLv, exMask, exLv);

    if (singleClick) {
        ListView_SetHoverTime(hLv, 40);
    }

    DWORD spacing = static_cast<DWORD>(SendMessageW(hDeskLv, LVM_GETITEMSPACING, FALSE, 0));
    int cxSpace = LOWORD(spacing);
    int cySpace = HIWORD(spacing);
    if (cxSpace > 0 && cySpace > 0) {
        int scaledCx = std::max(32, static_cast<int>(std::lround(cxSpace * scaleX)));
        int scaledCy = std::max(32, static_cast<int>(std::lround(cySpace * scaleY)));
        ListView_SetIconSpacing(hLv, scaledCx, scaledCy);
    }

    HFONT hDeskFont = reinterpret_cast<HFONT>(SendMessageW(hDeskLv, WM_GETFONT, 0, 0));
    if (hDeskFont) {
        LOGFONTW lf = {};
        if (GetObjectW(hDeskFont, sizeof(lf), &lf) == sizeof(lf)) {
            if (lf.lfHeight != 0) {
                int scaledH = static_cast<int>(std::lround(lf.lfHeight * scaleY));
                if (scaledH == 0) {
                    scaledH = (lf.lfHeight < 0) ? -1 : 1;
                }
                lf.lfHeight = scaledH;
            }
            if (g_desktopPopupFont) {
                DeleteObject(g_desktopPopupFont);
                g_desktopPopupFont = nullptr;
            }
            g_desktopPopupFont = CreateFontIndirectW(&lf);
            if (g_desktopPopupFont) {
                SendMessageW(hLv, WM_SETFONT, reinterpret_cast<WPARAM>(g_desktopPopupFont), FALSE);
            }
        }
    }

    SendMessageW(hLv, WM_SETREDRAW, FALSE, 0);

    for (int i = 0; i < deskItemCount; i++) {
        PITEMID_CHILD pidlRaw = nullptr;
        if (FAILED(pDeskFv->Item(i, &pidlRaw)) || !pidlRaw) {
            continue;
        }

        POINT ptScreen = {};
        if (!ListView_GetItemPosition(hDeskLv, i, &ptScreen)) {
            ILFree(pidlRaw);
            continue;
        }
        MapWindowPoints(hDeskLv, nullptr, &ptScreen, 1);

        POINT ptCenter = { ptScreen.x + deskIconW / 2, ptScreen.y + deskIconH / 2 };
        if (!PtInRect(&g_desktopSourceRect, ptCenter)) {
            ILFree(pidlRaw);
            continue;
        }

        wchar_t label[MAX_PATH] = {};
        LVITEMW lviGet = {};
        lviGet.mask = LVIF_TEXT | LVIF_IMAGE;
        lviGet.iItem = i;
        lviGet.pszText = label;
        lviGet.cchTextMax = ARRAYSIZE(label);
        if (!ListView_GetItem(hDeskLv, &lviGet)) {
            ILFree(pidlRaw);
            continue;
        }

        int popupImgIdx = -1;
        if (g_desktopPopupImgList && hDeskImgList) {
            HICON hIcon = CreateScaledIconFromSource(hDeskImgList, lviGet.iImage, scaledIconW, scaledIconH);
            if (hIcon) {
                popupImgIdx = ImageList_ReplaceIcon(g_desktopPopupImgList, -1, hIcon);
                DestroyIcon(hIcon);
            }
        }

        int newIdx = static_cast<int>(g_popupItems.size());
        LVITEMW lviSet = {};
        lviSet.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
        lviSet.iItem = newIdx;
        lviSet.pszText = label;
        lviSet.iImage = popupImgIdx;
        lviSet.lParam = static_cast<LPARAM>(newIdx);

        if (ListView_InsertItem(hLv, &lviSet) >= 0) {
            PopupDesktopItem item;
            item.pidl = reinterpret_cast<PITEMID_CHILD>(ILCloneFirst(pidlRaw));
            item.screenPt = ptScreen;
            g_popupItems.push_back(item);
        }

        ILFree(pidlRaw);
    }

    SendMessageW(hLv, WM_SETREDRAW, TRUE, 0);
    pDeskFv->Release();

    RepositionPopupListViewItems(hLv);
    ShowScrollBar(hLv, SB_BOTH, FALSE);
}

LRESULT CALLBACK DesktopListViewSubclassProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam,
    UINT_PTR uIdSubclass,
    DWORD_PTR /*dwRefData*/) {
    switch (msg) {
        case WM_ERASEBKGND: {
            RECT rcClient = {};
            GetClientRect(hwnd, &rcClient);
            PaintDesktopBackgroundToDC(reinterpret_cast<HDC>(wParam), rcClient);
            return 1;
        }

        case WM_VSCROLL:
        case WM_HSCROLL:
        case WM_MOUSEWHEEL:
        case WM_MOUSEHWHEEL:
            return 0;

        case WM_KEYDOWN: {
            HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
            if (wParam == VK_ESCAPE && popup && IsWindow(popup)) {
                PostMessageW(popup, WM_CLOSE, 0, 0);
                return 0;
            }
            if (wParam == VK_RETURN) {
                int sel = ListView_GetNextItem(hwnd, -1, LVNI_SELECTED);
                if (sel >= 0) {
                    LaunchPopupItem(sel);
                    return 0;
                }
            }
            break;
        }

        case WM_NCDESTROY:
            RemoveWindowSubclass(hwnd, DesktopListViewSubclassProc, uIdSubclass);
            break;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK DesktopPopupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            INITCOMMONCONTROLSEX icex = {};
            icex.dwSize = sizeof(icex);
            icex.dwICC = ICC_LISTVIEW_CLASSES;
            InitCommonControlsEx(&icex);

            RECT rcClient = {};
            GetClientRect(hwnd, &rcClient);
            g_desktopBorderPx = GetDesktopBorderThickness(hwnd);
            int innerW = std::max<int>(1, (rcClient.right - rcClient.left) - 2 * g_desktopBorderPx);
            int innerH = std::max<int>(1, (rcClient.bottom - rcClient.top) - 2 * g_desktopBorderPx);

            ReleaseDesktopBgBitmap();
            g_desktopBgBmp = CreateDesktopWallpaperBitmap(g_desktopSourceRect, innerW, innerH);
            g_desktopBgW = innerW;
            g_desktopBgH = innerH;

            g_desktopListHwnd = CreateWindowExW(
                0,
                WC_LISTVIEWW,
                L"",
                WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS |
                LVS_ICON | LVS_SHAREIMAGELISTS | LVS_SINGLESEL | LVS_ALIGNTOP,
                g_desktopBorderPx,
                g_desktopBorderPx,
                innerW,
                innerH,
                hwnd,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(kDesktopListViewId)),
                GetCurrentModuleHandle(),
                nullptr);

            if (g_desktopListHwnd) {
                SetWindowSubclass(g_desktopListHwnd, DesktopListViewSubclassProc, kDesktopListSubclassId, 0);
                PopulatePopupDesktopListView(g_desktopListHwnd);
                SetFocus(g_desktopListHwnd);
            }
            return 0;
        }

        case WM_ERASEBKGND: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            DrawDesktopPopupBorder(hwnd, hdc);
            return 1;
        }

        case WM_PRINTCLIENT: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            DrawDesktopPopupBorder(hwnd, hdc);
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            DrawDesktopPopupBorder(hwnd, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_NOTIFY: {
            auto* nmhdr = reinterpret_cast<NMHDR*>(lParam);
            if (nmhdr && nmhdr->idFrom == static_cast<UINT_PTR>(kDesktopListViewId)) {
                if (nmhdr->code == NM_DBLCLK) {
                    if (!g_settings.desktopPopupSingleClick.load(std::memory_order_relaxed)) {
                        auto* pnmia = reinterpret_cast<NMITEMACTIVATE*>(lParam);
                        if (pnmia->iItem >= 0) {
                            LaunchPopupItem(pnmia->iItem);
                        }
                    }
                    return 0;
                }
                if (nmhdr->code == NM_CLICK) {
                    if (g_settings.desktopPopupSingleClick.load(std::memory_order_relaxed)) {
                        auto* pnmia = reinterpret_cast<NMITEMACTIVATE*>(lParam);
                        if (pnmia->iItem >= 0) {
                            LaunchPopupItem(pnmia->iItem);
                        }
                    }
                    return 0;
                }
                if (nmhdr->code == NM_RETURN) {
                    int sel = ListView_GetNextItem(g_desktopListHwnd, -1, LVNI_SELECTED);
                    if (sel >= 0) {
                        LaunchPopupItem(sel);
                    }
                    return 0;
                }
                if (nmhdr->code == NM_RCLICK) {
                    auto* pnmia = reinterpret_cast<NMITEMACTIVATE*>(lParam);
                    if (pnmia->iItem >= 0) {
                        POINT ptScreen = pnmia->ptAction;
                        MapWindowPoints(g_desktopListHwnd, nullptr, &ptScreen, 1);
                        ShowPopupItemContextMenu(pnmia->iItem, ptScreen);
                    }
                    return 1;
                }
            }
            break;
        }

        case WM_SIZE: {
            RECT rcClient = {};
            GetClientRect(hwnd, &rcClient);
            int w = rcClient.right - rcClient.left;
            int h = rcClient.bottom - rcClient.top;
            if (w > 0 && h > 0) {
                g_desktopBorderPx = GetDesktopBorderThickness(hwnd);
                int innerW = std::max<int>(1, w - 2 * g_desktopBorderPx);
                int innerH = std::max<int>(1, h - 2 * g_desktopBorderPx);
                if (innerW != g_desktopBgW || innerH != g_desktopBgH || !g_desktopBgBmp) {
                    ReleaseDesktopBgBitmap();
                    g_desktopBgBmp = CreateDesktopWallpaperBitmap(g_desktopSourceRect, innerW, innerH);
                    g_desktopBgW = innerW;
                    g_desktopBgH = innerH;
                    if (g_desktopListHwnd) {
                        MoveWindow(g_desktopListHwnd, g_desktopBorderPx, g_desktopBorderPx, innerW, innerH, TRUE);
                        PopulatePopupDesktopListView(g_desktopListHwnd);
                    }
                }
                InvalidateRect(hwnd, nullptr, TRUE);
            }
            return 0;
        }

        case WM_ACTIVATE: {
            if (LOWORD(wParam) == WA_INACTIVE &&
                !g_inContextMenu &&
                (GetTickCount64() - g_desktopPopupCreatedTick > 250)) {
                PostMessageW(hwnd, WM_CLOSE, 0, 0);
            }
            return 0;
        }

        case WM_DESTROY: {
            ClearPopupDesktopItems();
            if (g_desktopListHwnd) {
                DestroyWindow(g_desktopListHwnd);
                g_desktopListHwnd = nullptr;
            }
            if (g_desktopPopupImgList) {
                ImageList_Destroy(g_desktopPopupImgList);
                g_desktopPopupImgList = nullptr;
            }
            if (g_desktopPopupFont) {
                DeleteObject(g_desktopPopupFont);
                g_desktopPopupFont = nullptr;
            }
            ReleaseDesktopBgBitmap();
            HWND expected = hwnd;
            g_desktopPopupHwnd.compare_exchange_strong(expected, nullptr, std::memory_order_relaxed);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void OpenDesktopPopup(POINT pt) {
    HWND existing = g_desktopPopupHwnd.exchange(nullptr, std::memory_order_relaxed);
    if (existing && IsWindow(existing)) {
        DestroyWindow(existing);
    }

    HINSTANCE hInst = GetCurrentModuleHandle();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DesktopPopupWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kDesktopPopupClassName;
    RegisterClassExW(&wc);

    bool allMonitors = g_settings.desktopPopupAllMonitors.load(std::memory_order_relaxed);
    RECT rcTargetArea = { 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN) };
    g_desktopSourceRect = rcTargetArea;

    if (allMonitors) {
        int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
        int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
        int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (vw > 0 && vh > 0) {
            rcTargetArea = { vx, vy, vx + vw, vy + vh };
            g_desktopSourceRect = rcTargetArea;
        }
    } else {
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        if (mon) {
            MONITORINFO mi = {};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(mon, &mi)) {
                rcTargetArea = mi.rcWork;
                g_desktopSourceRect = mi.rcMonitor;
            }
        }
    }

    int areaW = rcTargetArea.right - rcTargetArea.left;
    int areaH = rcTargetArea.bottom - rcTargetArea.top;
    int pct = g_settings.desktopPopupSizePercent.load(std::memory_order_relaxed);
    double scale = static_cast<double>(pct) / 100.0;

    int width = static_cast<int>(areaW * scale);
    int height = static_cast<int>(areaH * scale);
    int x = rcTargetArea.left + (areaW - width) / 2;
    int y = rcTargetArea.top + (areaH - height) / 2;

    ReleaseDesktopBgBitmap();
    g_desktopPopupCreatedTick = GetTickCount64();
    HWND popup = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kDesktopPopupClassName,
        IsPortugueseUI() ? L"Área de Trabalho" : L"Desktop",
        WS_POPUP | WS_CLIPCHILDREN,
        x, y, width, height,
        nullptr,
        nullptr,
        hInst,
        nullptr);

    g_desktopPopupHwnd.store(popup, std::memory_order_relaxed);

    if (popup) {
        // Keep square corners on Windows 11 so the custom multi-layer border renders cleanly
        DWORD cornerPref = 1; // DWMWCP_DONOTROUND
        DwmSetWindowAttribute(
            popup,
            static_cast<DWMWINDOWATTRIBUTE>(33), // DWMWA_WINDOW_CORNER_PREFERENCE
            &cornerPref,
            sizeof(cornerPref));

        MARGINS margins = { 1, 1, 1, 1 };
        DwmExtendFrameIntoClientArea(popup, &margins);

        ShowWindow(popup, SW_SHOW);
        UpdateWindow(popup);
        FocusWindow(popup);
        if (g_desktopListHwnd) {
            SetFocus(g_desktopListHwnd);
        }
    }
}

void DestroyDesktopPopup() {
    HWND popup = g_desktopPopupHwnd.exchange(nullptr, std::memory_order_relaxed);
    if (popup && IsWindow(popup)) {
        DestroyWindow(popup);
    }
    ClearPopupDesktopItems();
    if (g_desktopPopupImgList) {
        ImageList_Destroy(g_desktopPopupImgList);
        g_desktopPopupImgList = nullptr;
    }
    if (g_desktopPopupFont) {
        DeleteObject(g_desktopPopupFont);
        g_desktopPopupFont = nullptr;
    }
    ReleaseDesktopBgBitmap();
    UnregisterClassW(kDesktopPopupClassName, GetCurrentModuleHandle());
}

void CreateTooltipWindow() {
    if (g_tooltipHwnd) {
        return;
    }

    HINSTANCE hInst = GetCurrentModuleHandle();

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = TooltipWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kTooltipClassName;
    RegisterClassExW(&wc);

    NONCLIENTMETRICSW ncm = {};
    ncm.cbSize = sizeof(ncm);
    if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0)) {
        g_tooltipFont = CreateFontIndirectW(&ncm.lfMessageFont);
    }
    if (!g_tooltipFont) {
        g_tooltipFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    }

    g_tooltipHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_LAYERED,
        kTooltipClassName,
        L"",
        WS_POPUP,
        0, 0, 10, 10,
        nullptr,
        nullptr,
        hInst,
        nullptr);

    if (g_tooltipHwnd) {
        SetLayeredWindowAttributes(g_tooltipHwnd, 0, 238, LWA_ALPHA);
    }
}

void DestroyTooltipWindow() {
    if (g_tooltipHwnd) {
        DestroyWindow(g_tooltipHwnd);
        g_tooltipHwnd = nullptr;
    }
    if (g_tooltipFont && g_tooltipFont != GetStockObject(DEFAULT_GUI_FONT)) {
        DeleteObject(g_tooltipFont);
    }
    g_tooltipFont = nullptr;
    g_tooltipText[0] = L'\0';
    g_tooltipSize = {0, 0};

    UnregisterClassW(kTooltipClassName, GetCurrentModuleHandle());
}

void HideTooltip() {
    if (g_tooltipHwnd && IsWindowVisible(g_tooltipHwnd)) {
        ShowWindow(g_tooltipHwnd, SW_HIDE);
    }
}

void FormatTargetLabel(HWND target, bool isDesktop, bool keepCurrent, size_t peeledCount, size_t totalStack, wchar_t* outBuf, size_t outCount) {
    wchar_t title[128] = {};
    int len = 0;
    bool ptBR = IsPortugueseUI();

    if (keepCurrent) {
        wcsncpy_s(title, ARRAYSIZE(title), ptBR ? L"Manter janela atual" : L"Keep current window", _TRUNCATE);
        len = static_cast<int>(wcslen(title));
    } else if (isDesktop) {
        wcsncpy_s(title, ARRAYSIZE(title), ptBR ? L"Área de Trabalho" : L"Desktop", _TRUNCATE);
        len = static_cast<int>(wcslen(title));
    } else {
        len = GetWindowTextW(target, title, ARRAYSIZE(title));

        while (len > 0 && (title[len - 1] == L' ' || title[len - 1] == L'\t')) {
            title[--len] = L'\0';
        }

        if (len == 0) {
            DWORD pid = 0;
            GetWindowThreadProcessId(target, &pid);
            if (pid != 0) {
                HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
                if (proc) {
                    wchar_t path[MAX_PATH] = {};
                    DWORD pathLen = ARRAYSIZE(path);
                    if (QueryFullProcessImageNameW(proc, 0, path, &pathLen)) {
                        const wchar_t* exe = wcsrchr(path, L'\\');
                        exe = exe ? (exe + 1) : path;
                        wcsncpy_s(title, ARRAYSIZE(title), exe, _TRUNCATE);
                        len = static_cast<int>(wcslen(title));
                    }
                    CloseHandle(proc);
                }
            }
        }

        if (len == 0) {
            wcsncpy_s(title, ARRAYSIZE(title), ptBR ? L"(Sem título)" : L"(Untitled)", _TRUNCATE);
            len = static_cast<int>(wcslen(title));
        }

        constexpr int kMaxTitleChars = 48;
        if (len > kMaxTitleChars) {
            title[kMaxTitleChars - 1] = L'…';
            title[kMaxTitleChars] = L'\0';
        }
    }

    if (totalStack > 1 || (totalStack == 1 && (isDesktop || keepCurrent))) {
        swprintf_s(outBuf, outCount, L"[%zu/%zu] %s", peeledCount, totalStack, title);
    } else {
        wcsncpy_s(outBuf, outCount, title, _TRUNCATE);
    }
}

void UpdateTooltip(POINT pt, HWND target, bool isDesktop, bool keepCurrent, size_t peeledCount, size_t totalStack) {
    if (!g_tooltipHwnd ||
        (!isDesktop && !keepCurrent && (!target || !IsWindow(target))) ||
        !g_settings.showTooltip.load(std::memory_order_relaxed)) {
        HideTooltip();
        return;
    }

    wchar_t newText[160] = {};
    FormatTargetLabel(target, isDesktop, keepCurrent, peeledCount, totalStack, newText, ARRAYSIZE(newText));

    if (wcscmp(newText, g_tooltipText) != 0) {
        wcsncpy_s(g_tooltipText, ARRAYSIZE(g_tooltipText), newText, _TRUNCATE);

        HDC hdc = GetDC(g_tooltipHwnd);
        if (hdc) {
            HGDIOBJ oldFont = g_tooltipFont ? SelectObject(hdc, g_tooltipFont) : nullptr;
            RECT rcCalc = {0, 0, 0, 0};
            DrawTextW(hdc, g_tooltipText, -1, &rcCalc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            if (oldFont) {
                SelectObject(hdc, oldFont);
            }
            ReleaseDC(g_tooltipHwnd, hdc);

            g_tooltipSize.cx = std::max<LONG>(40, rcCalc.right - rcCalc.left + 20);
            g_tooltipSize.cy = std::max<LONG>(22, rcCalc.bottom - rcCalc.top + 12);
        }

        InvalidateRect(g_tooltipHwnd, nullptr, TRUE);
    }

    int x = pt.x + 16;
    int y = pt.y + 20;

    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    if (mon) {
        MONITORINFO mi = {};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            if (x + g_tooltipSize.cx > mi.rcMonitor.right - 8) {
                x = pt.x - g_tooltipSize.cx - 12;
            }
            if (x < mi.rcMonitor.left + 8) {
                x = mi.rcMonitor.left + 8;
            }
            if (y + g_tooltipSize.cy > mi.rcMonitor.bottom - 8) {
                y = pt.y - g_tooltipSize.cy - 12;
            }
            if (y < mi.rcMonitor.top + 8) {
                y = mi.rcMonitor.top + 8;
            }
        }
    }

    SetWindowPos(
        g_tooltipHwnd,
        HWND_TOPMOST,
        x, y,
        g_tooltipSize.cx, g_tooltipSize.cy,
        SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

bool IsIgnoredWindow(HWND hwnd) {
    if (hwnd == g_tooltipHwnd || hwnd == g_desktopPopupHwnd.load(std::memory_order_relaxed)) {
        return true;
    }
    wchar_t cls[64] = {};
    if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) {
        return true;
    }
    return wcscmp(cls, L"Progman") == 0 ||
           wcscmp(cls, L"WorkerW") == 0 ||
           wcscmp(cls, L"Shell_TrayWnd") == 0 ||
           wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
           wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0 ||
           wcscmp(cls, kTooltipClassName) == 0 ||
           wcscmp(cls, kDesktopPopupClassName) == 0;
}

bool IsWindowAlreadyManaged(HWND hwnd) {
    for (const auto& s : g_savedList) {
        if (s.hwnd == hwnd) return true;
    }
    for (HWND r : g_remoteHwnds) {
        if (r == hwnd) return true;
    }
    return false;
}

struct EnumStackContext {
    POINT             pt;
    std::vector<HWND> windows;
};

BOOL CALLBACK EnumWindowsAtPointProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<EnumStackContext*>(lParam);
    if (ctx->windows.size() >= kMaxPeelDepth) {
        return FALSE;
    }

    if (!IsWindowVisible(hwnd) || IsIconic(hwnd) || IsIgnoredWindow(hwnd)) {
        return TRUE;
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) {
        return TRUE;
    }

    RECT rc = {};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rc, sizeof(rc)))) {
        if (!GetWindowRect(hwnd, &rc)) {
            return TRUE;
        }
    }
    if (IsRectEmpty(&rc) || !PtInRect(&rc, ctx->pt)) {
        return TRUE;
    }

    if (!IsWindowAlreadyManaged(hwnd)) {
        LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (exStyle & WS_EX_LAYERED) {
            BYTE alpha = 255;
            DWORD flags = 0;
            if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) &&
                (flags & LWA_ALPHA) && alpha == 0) {
                return TRUE;
            }
        }
    }

    ctx->windows.push_back(hwnd);
    return TRUE;
}

std::vector<HWND> GetWindowStackAtPoint(POINT pt) {
    EnumStackContext ctx;
    ctx.pt = pt;
    EnumWindows(EnumWindowsAtPointProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.windows;
}

struct FocusTarget {
    HWND hwnd = nullptr;
    bool isDesktop = false;
    bool keepCurrent = false;
};

FocusTarget ResolveFocusTarget(const std::vector<HWND>& stack, size_t peeledCount) {
    if (peeledCount == 0) {
        return { nullptr, false, true };
    }
    bool allowDesktop = g_settings.desktopPeelPopup.load(std::memory_order_relaxed);
    if (stack.empty()) {
        return { nullptr, allowDesktop, !allowDesktop };
    }
    if (peeledCount < stack.size()) {
        return { stack[peeledCount], false, false };
    }
    if (allowDesktop) {
        return { nullptr, true, false };
    }
    return { stack.back(), false, false };
}

void RestoreWindowState(const SavedWindowState& st) {
    if (!st.hwnd || !IsWindow(st.hwnd)) {
        return;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(st.hwnd, GWL_EXSTYLE);
    LONG_PTR newExStyle = exStyle;

    if (st.hadLayered) {
        if (st.hadValidLwa) {
            SetLayeredWindowAttributes(st.hwnd, st.origKey, st.origAlpha, st.origFlags);
        } else {
            SetLayeredWindowAttributes(st.hwnd, 0, 255, LWA_ALPHA);
        }
    } else {
        newExStyle &= ~WS_EX_LAYERED;
    }

    if (newExStyle != exStyle) {
        SetWindowLongPtrW(st.hwnd, GWL_EXSTYLE, newExStyle);
    }
}

void RestoreAllLocalWindows() {
    for (const auto& st : g_savedList) {
        RestoreWindowState(st);
    }
    g_savedList.clear();
}

bool ApplyLocalWindow(HWND hwnd, BYTE alpha) {
    for (const auto& st : g_savedList) {
        if (st.hwnd == hwnd) {
            return true;
        }
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    bool hadLayered = (exStyle & WS_EX_LAYERED) != 0;

    COLORREF origKey = 0;
    BYTE origAlpha = 255;
    DWORD origFlags = LWA_ALPHA;
    bool hadValidLwa = false;

    if (hadLayered) {
        hadValidLwa = GetLayeredWindowAttributes(hwnd, &origKey, &origAlpha, &origFlags) != FALSE;
    }

    LONG_PTR newExStyle = exStyle | WS_EX_LAYERED;

    if (newExStyle != exStyle) {
        SetLastError(0);
        LONG_PTR prev = SetWindowLongPtrW(hwnd, GWL_EXSTYLE, newExStyle);
        DWORD err = GetLastError();
        if (prev == 0 && err != 0) {
            return false;
        }

        LONG_PTR afterStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if ((afterStyle & WS_EX_LAYERED) == 0) {
            return false;
        }
    }

    if (SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA)) {
        SavedWindowState st;
        st.hwnd = hwnd;
        st.hadLayered = hadLayered;
        st.hadValidLwa = hadValidLwa;
        st.origKey = origKey;
        st.origAlpha = origAlpha;
        st.origFlags = origFlags;
        g_savedList.push_back(st);
        return true;
    }

    if (newExStyle != exStyle) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);
    }
    return false;
}

void SignalRemoteList(SharedState* state, HANDLE evt, const std::vector<HWND>& hwnds, BYTE alpha, bool active) {
    if (!state || !evt) {
        return;
    }

    uint32_t count = static_cast<uint32_t>(std::min(hwnds.size(), kMaxPeelDepth));
    state->targetCount = count;
    for (uint32_t i = 0; i < count; i++) {
        state->targetHwnds[i] = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(hwnds[i]));
    }
    state->opacity = alpha;
    state->active = active ? 1 : 0;
    InterlockedIncrement(&state->seq);

    SetEvent(evt);
    ResetEvent(evt);
}

void RestoreAll() {
    HideTooltip();
    RestoreAllLocalWindows();
    if (!g_remoteHwnds.empty()) {
        g_remoteHwnds.clear();
        SignalRemoteList(g_sharedState, g_sharedEvent, {}, 255, false);
    }
}

void UpdateStackTransparency(bool updatePeeledWindows) {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return;
    }

    std::vector<HWND> stack = GetWindowStackAtPoint(pt);
    if (stack.empty()) {
        if (updatePeeledWindows) {
            RestoreAll();
        }
        if (g_peelDepth == 0) {
            UpdateTooltip(pt, nullptr, false, true, 0, 0);
        } else if (g_settings.desktopPeelPopup.load(std::memory_order_relaxed)) {
            UpdateTooltip(pt, nullptr, true, false, 0, 0);
        } else {
            HideTooltip();
        }
        return;
    }

    size_t count = std::min(g_peelDepth, stack.size());
    FocusTarget target = ResolveFocusTarget(stack, count);
    UpdateTooltip(pt, target.hwnd, target.isDesktop, target.keepCurrent, count, stack.size());

    if (!updatePeeledWindows) {
        return;
    }

    std::vector<HWND> desired(stack.begin(), stack.begin() + count);

    for (auto it = g_savedList.begin(); it != g_savedList.end(); ) {
        if (std::find(desired.begin(), desired.end(), it->hwnd) == desired.end()) {
            RestoreWindowState(*it);
            it = g_savedList.erase(it);
        } else {
            ++it;
        }
    }

    BYTE alpha = g_settings.opacity.load(std::memory_order_relaxed);
    std::vector<HWND> newRemote;

    for (HWND hwnd : desired) {
        if (!ApplyLocalWindow(hwnd, alpha)) {
            newRemote.push_back(hwnd);
        }
    }

    if (newRemote != g_remoteHwnds) {
        g_remoteHwnds = newRemote;
        SignalRemoteList(
            g_sharedState,
            g_sharedEvent,
            g_remoteHwnds,
            alpha,
            !g_remoteHwnds.empty());
    }
}

void ActivateRevealedTarget(bool fromKeyRelease) {
    POINT pt;
    bool hasPt = GetCursorPos(&pt) != FALSE;

    FocusTarget target = {};
    if (hasPt) {
        std::vector<HWND> stack = GetWindowStackAtPoint(pt);
        size_t count = std::min(g_peelDepth, stack.size());
        target = ResolveFocusTarget(stack, count);
    }

    if (!fromKeyRelease) {
        g_suppressUntilRelease.store(true, std::memory_order_relaxed);
    }
    g_wheelRotated = false;
    g_peelDepth = 1;
    if (g_timerId) {
        KillTimer(nullptr, g_timerId);
        g_timerId = 0;
    }
    RestoreAll();

    if (!hasPt || target.keepCurrent || (!target.isDesktop && !target.hwnd)) {
        return;
    }

    if (target.isDesktop) {
        OpenDesktopPopup(pt);
    } else {
        FocusWindow(target.hwnd);
    }
}

void SetSwallowedKeyBit(DWORD vk, bool swallowed) {
    if (vk >= 256) return;
    size_t idx = vk >> 6;
    uint64_t bit = 1ULL << (vk & 63);
    if (swallowed) {
        g_swallowedKeysMask[idx] |= bit;
    } else {
        g_swallowedKeysMask[idx] &= ~bit;
    }
}

bool ConsumeSwallowedKeyBit(DWORD vk) {
    if (vk >= 256) return false;
    size_t idx = vk >> 6;
    uint64_t bit = 1ULL << (vk & 63);
    bool wasSet = (g_swallowedKeysMask[idx] & bit) != 0;
    g_swallowedKeysMask[idx] &= ~bit;
    return wasSet;
}

bool IsAltGrFakeLCtrl(const KBDLLHOOKSTRUCT* kb) {
    // On layouts using AltGr (such as ABNT2), Windows typically synthesizes
    // VK_LCONTROL with scanCode 0x21D alongside VK_RMENU.
    return kb->vkCode == VK_LCONTROL && kb->scanCode == 0x21D;
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        bool isInjected = (kb->flags & LLKHF_INJECTED) != 0;
        bool isKeyUp = ((kb->flags & LLKHF_UP) != 0) || (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
        bool isKeyDown = ((kb->flags & LLKHF_UP) == 0) && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
        DWORD targetVk = g_settings.targetVk.load(std::memory_order_relaxed);

        // Handle synthetic VK_LCONTROL (0x21D) emitted alongside AltGr (VK_RMENU)
        if (!isInjected && IsAltGrFakeLCtrl(kb)) {
            if (isKeyUp && g_swallowAltGrFakeCtrlUp.exchange(false, std::memory_order_relaxed)) {
                return 1;
            }
            if (targetVk == VK_RMENU) {
                if (isKeyDown) {
                    g_swallowAltGrFakeCtrlUp.store(true, std::memory_order_relaxed);
                    return 1;
                }
                return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
            }
            if (targetVk == VK_LCONTROL) {
                // Do not mistake AltGr for a physical Left Ctrl press
                return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
            }
        }

        // Primary modifier key handling
        if (targetVk != 0 && kb->vkCode == targetVk) {
            if (isKeyDown) {
                if (!g_keyHeld.exchange(true, std::memory_order_acq_rel)) {
                    if (!g_suppressUntilRelease.load(std::memory_order_relaxed)) {
                        g_swallowTargetKeyUp.store(true, std::memory_order_relaxed);
                        PostThreadMessageW(g_threadId, WM_APP_APPLY, 0, 0);
                    }
                }
                if (g_swallowTargetKeyUp.load(std::memory_order_relaxed)) {
                    return 1;
                }
            } else if (isKeyUp) {
                bool wasHeld = g_keyHeld.exchange(false, std::memory_order_acq_rel);
                if (wasHeld) {
                    PostThreadMessageW(g_threadId, WM_APP_RESTORE, 0, 0);
                }
                if (g_swallowTargetKeyUp.exchange(false, std::memory_order_relaxed)) {
                    return 1;
                }
            }
        } else if (!isInjected) {
            // While holding the peek modifier key, block other keyboard input to the focused window
            bool holding = g_keyHeld.load(std::memory_order_acquire) &&
                           !g_suppressUntilRelease.load(std::memory_order_relaxed);

            if (isKeyDown) {
                if (holding) {
                    SetSwallowedKeyBit(kb->vkCode, true);
                    return 1;
                }
                // Clear any stale swallowed bit on normal press so keys never get stuck
                SetSwallowedKeyBit(kb->vkCode, false);
            } else if (isKeyUp) {
                if (ConsumeSwallowedKeyBit(kb->vkCode)) {
                    return 1;
                }
            }

            // Desktop toggle shortcut (runs only when not holding the peek modifier key)
            DesktopShortcutConfig sc = UnpackDesktopShortcut(
                g_desktopShortcutPacked.load(std::memory_order_relaxed));

            if (sc.enabled && kb->vkCode == sc.vk) {
                if (isKeyDown) {
                    bool winDown = ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                                   ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);
                    bool ctrlDown = ((GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0);
                    bool altDown = ((GetAsyncKeyState(VK_MENU) & 0x8000) != 0);
                    bool shiftDown = ((GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0);

                    if (kb->vkCode == VK_LWIN || kb->vkCode == VK_RWIN) winDown = true;
                    if (kb->vkCode == VK_CONTROL || kb->vkCode == VK_LCONTROL || kb->vkCode == VK_RCONTROL) ctrlDown = true;
                    if (kb->vkCode == VK_MENU || kb->vkCode == VK_LMENU || kb->vkCode == VK_RMENU) altDown = true;
                    if (kb->vkCode == VK_SHIFT || kb->vkCode == VK_LSHIFT || kb->vkCode == VK_RSHIFT) shiftDown = true;

                    if (winDown == sc.needWin &&
                        ctrlDown == sc.needCtrl &&
                        altDown == sc.needAlt &&
                        shiftDown == sc.needShift) {
                        if (sc.needWin) {
                            INPUT inputs[2] = {};
                            inputs[0].type = INPUT_KEYBOARD;
                            inputs[0].ki.wVk = 0x07;
                            inputs[1].type = INPUT_KEYBOARD;
                            inputs[1].ki.wVk = 0x07;
                            inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;
                            SendInput(2, inputs, sizeof(INPUT));
                        }

                        g_swallowShortcutUpVk.store(kb->vkCode, std::memory_order_relaxed);
                        PostThreadMessageW(g_threadId, WM_APP_DESKTOP_SHORTCUT, 0, 0);
                        return 1;
                    }
                } else if (isKeyUp) {
                    DWORD expected = g_swallowShortcutUpVk.load(std::memory_order_relaxed);
                    if (expected != 0 && kb->vkCode == expected) {
                        g_swallowShortcutUpVk.store(0, std::memory_order_relaxed);
                        return 1;
                    }
                }
            }
        }
    }
    return CallNextHookEx(g_kbHook, nCode, wParam, lParam);
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
        bool isInjected = (ms->flags & LLMHF_INJECTED) != 0;

        if (!isInjected &&
            wParam == WM_LBUTTONDOWN &&
            g_settings.interceptShowDesktopButton.load(std::memory_order_relaxed) &&
            IsShowDesktopButtonAtPoint(ms->pt)) {
            g_swallowShowDesktopUp.store(true, std::memory_order_relaxed);
            PostThreadMessageW(
                g_threadId,
                WM_APP_SHOW_DESKTOP_BTN,
                static_cast<WPARAM>(static_cast<intptr_t>(ms->pt.x)),
                static_cast<LPARAM>(static_cast<intptr_t>(ms->pt.y)));
            return 1;
        }
        if (wParam == WM_LBUTTONUP &&
            g_swallowShowDesktopUp.exchange(false, std::memory_order_relaxed)) {
            return 1;
        }

        // Block mouse clicks and wheel events to the focused window while the modifier key is held
        bool holding = g_keyHeld.load(std::memory_order_acquire) &&
                       !g_suppressUntilRelease.load(std::memory_order_relaxed);

        if (wParam == WM_MOUSEWHEEL) {
            if (holding) {
                short delta = static_cast<short>(HIWORD(ms->mouseData));
                if (delta != 0) {
                    PostThreadMessageW(g_threadId, WM_APP_WHEEL, static_cast<WPARAM>(delta), 0);
                }
                return 1;
            }
        } else if (wParam == WM_MOUSEHWHEEL) {
            if (holding) {
                return 1;
            }
        } else if (wParam == WM_MBUTTONDOWN) {
            if (holding) {
                g_swallowMiddleUp.store(true, std::memory_order_relaxed);
                if (g_settings.middleClickFocus.load(std::memory_order_relaxed)) {
                    PostThreadMessageW(g_threadId, WM_APP_MIDDLE_CLICK, 0, 0);
                }
                return 1;
            }
        } else if (wParam == WM_MBUTTONUP) {
            if (g_swallowMiddleUp.exchange(false, std::memory_order_relaxed)) {
                return 1;
            }
        } else if (wParam == WM_LBUTTONDOWN) {
            if (holding) {
                g_swallowLButtonUp.store(true, std::memory_order_relaxed);
                return 1;
            }
        } else if (wParam == WM_LBUTTONUP) {
            if (g_swallowLButtonUp.exchange(false, std::memory_order_relaxed)) {
                return 1;
            }
        } else if (wParam == WM_RBUTTONDOWN) {
            if (holding) {
                g_swallowRButtonUp.store(true, std::memory_order_relaxed);
                return 1;
            }
        } else if (wParam == WM_RBUTTONUP) {
            if (g_swallowRButtonUp.exchange(false, std::memory_order_relaxed)) {
                return 1;
            }
        } else if (wParam == WM_XBUTTONDOWN) {
            if (holding) {
                g_swallowXButtonUp.store(true, std::memory_order_relaxed);
                return 1;
            }
        } else if (wParam == WM_XBUTTONUP) {
            if (g_swallowXButtonUp.exchange(false, std::memory_order_relaxed)) {
                return 1;
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

DWORD WINAPI ExplorerHookThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_gdip.Init();

    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    CreateTooltipWindow();

    g_kbHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, nullptr, 0);
    if (!g_kbHook) {
        Wh_Log(L"Failed to install WH_KEYBOARD_LL: %lu", GetLastError());
        DestroyTooltipWindow();
        g_gdip.Shutdown();
        CoUninitialize();
        return 1;
    }

    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, nullptr, 0);
    if (!g_mouseHook) {
        Wh_Log(L"Failed to install WH_MOUSE_LL: %lu", GetLastError());
    }

    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
        if (popup && msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            PostMessageW(popup, WM_CLOSE, 0, 0);
            continue;
        }

        if (msg.message == WM_APP_DESKTOP_SHORTCUT || msg.message == WM_APP_SHOW_DESKTOP_BTN) {
            if (popup && IsWindow(popup)) {
                PostMessageW(popup, WM_CLOSE, 0, 0);
            } else {
                g_keyHeld.store(false, std::memory_order_relaxed);
                g_sessionActive = false;
                g_wheelRotated = false;
                g_peelDepth = 1;
                if (g_timerId) {
                    KillTimer(nullptr, g_timerId);
                    g_timerId = 0;
                }
                RestoreAll();

                POINT pt = {};
                if (msg.message == WM_APP_SHOW_DESKTOP_BTN) {
                    pt.x = static_cast<LONG>(static_cast<intptr_t>(msg.wParam));
                    pt.y = static_cast<LONG>(static_cast<intptr_t>(msg.lParam));
                } else {
                    GetCursorPos(&pt);
                }
                OpenDesktopPopup(pt);
            }
        } else if (msg.message == WM_APP_APPLY) {
            if (!g_sessionActive &&
                !g_suppressUntilRelease.load(std::memory_order_relaxed)) {
                g_sessionActive = true;
                g_wheelRotated = false;
                g_peelDepth = 1;
                UpdateStackTransparency(true);
                bool needTimer = g_settings.trackCursor.load(std::memory_order_relaxed) ||
                                 g_settings.showTooltip.load(std::memory_order_relaxed);
                if (needTimer && !g_timerId) {
                    g_timerId = SetTimer(nullptr, 0, kPollIntervalMs, nullptr);
                }
            }
        } else if (msg.message == WM_APP_WHEEL) {
            if (g_sessionActive &&
                !g_suppressUntilRelease.load(std::memory_order_relaxed)) {
                short delta = static_cast<short>(msg.wParam);
                bool deeper = (delta < 0);
                if (g_settings.invertWheel.load(std::memory_order_relaxed)) {
                    deeper = !deeper;
                }

                size_t minDepth = g_settings.allowScrollToCurrentWindow.load(std::memory_order_relaxed) ? 0 : 1;

                POINT pt;
                size_t maxAvail = kMaxPeelDepth;
                bool hasEmptyDesktopTarget = false;
                if (GetCursorPos(&pt)) {
                    size_t n = GetWindowStackAtPoint(pt).size();
                    if (n > 0) {
                        maxAvail = n;
                    } else if (g_settings.desktopPeelPopup.load(std::memory_order_relaxed)) {
                        maxAvail = 1;
                        hasEmptyDesktopTarget = true;
                    } else {
                        maxAvail = 0;
                    }
                }

                size_t oldDepth = g_peelDepth;
                if (deeper) {
                    if (g_peelDepth < maxAvail) {
                        g_peelDepth++;
                    }
                } else {
                    if (g_peelDepth > minDepth) {
                        g_peelDepth--;
                    }
                }

                bool hitDesktopConfirmation = deeper && (maxAvail > 0) && (g_peelDepth == maxAvail) &&
                                              (hasEmptyDesktopTarget || g_settings.desktopPeelPopup.load(std::memory_order_relaxed));
                if (g_peelDepth != oldDepth || hitDesktopConfirmation) {
                    g_wheelRotated = true;
                }
                UpdateStackTransparency(true);
            }
        } else if (msg.message == WM_APP_MIDDLE_CLICK) {
            if (g_sessionActive &&
                !g_suppressUntilRelease.load(std::memory_order_relaxed)) {
                g_sessionActive = false;
                ActivateRevealedTarget(false);
            }
        } else if (msg.message == WM_TIMER && msg.wParam == g_timerId) {
            if (g_sessionActive &&
                !g_suppressUntilRelease.load(std::memory_order_relaxed)) {
                bool track = g_settings.trackCursor.load(std::memory_order_relaxed);
                UpdateStackTransparency(track);
            }
        } else if (msg.message == WM_APP_RESTORE) {
            bool wasActive = g_sessionActive;
            bool didWheelRotate = g_wheelRotated;
            g_sessionActive = false;
            g_wheelRotated = false;
            bool wasSuppressed = g_suppressUntilRelease.exchange(false, std::memory_order_relaxed);
            if (wasActive && !wasSuppressed && didWheelRotate &&
                g_settings.focusOnRelease.load(std::memory_order_relaxed)) {
                ActivateRevealedTarget(true);
            } else {
                g_peelDepth = 1;
                if (g_timerId) {
                    KillTimer(nullptr, g_timerId);
                    g_timerId = 0;
                }
                RestoreAll();
            }
        } else {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (g_timerId) {
        KillTimer(nullptr, g_timerId);
        g_timerId = 0;
    }
    g_sessionActive = false;
    g_wheelRotated = false;
    g_keyHeld.store(false, std::memory_order_relaxed);
    g_suppressUntilRelease.store(false, std::memory_order_relaxed);
    RestoreAll();

    if (g_mouseHook) {
        UnhookWindowsHookEx(g_mouseHook);
        g_mouseHook = nullptr;
    }
    if (g_kbHook) {
        UnhookWindowsHookEx(g_kbHook);
        g_kbHook = nullptr;
    }
    DestroyDesktopPopup();
    DestroyTooltipWindow();
    g_gdip.Shutdown();
    CoUninitialize();
    return 0;
}

void TryConnectIpc(HANDLE& map, HANDLE& evt, SharedState*& state, LONG& lastSeq) {
    if (state && evt) {
        return;
    }
    map = OpenFileMappingW(FILE_MAP_READ, FALSE, kSharedMapName);
    evt = OpenEventW(SYNCHRONIZE, FALSE, kSharedEvtName);

    if (map && evt) {
        state = static_cast<SharedState*>(
            MapViewOfFile(map, FILE_MAP_READ, 0, 0, sizeof(SharedState)));
        if (state) {
            lastSeq = state->seq;
            return;
        }
    }

    if (evt) { CloseHandle(evt); evt = nullptr; }
    if (map) { CloseHandle(map); map = nullptr; }
}

void ProcessSharedStateUpdate(SharedState* state, LONG& lastSeq, DWORD myPid, bool& localTriggered) {
    LONG seq = state->seq;
    if (seq == lastSeq) {
        return;
    }
    lastSeq = seq;

    if (state->active) {
        std::vector<HWND> myTargets;
        uint32_t count = std::min(state->targetCount, static_cast<uint32_t>(kMaxPeelDepth));
        for (uint32_t i = 0; i < count; i++) {
            HWND target = reinterpret_cast<HWND>(static_cast<uintptr_t>(state->targetHwnds[i]));
            if (target && IsWindow(target)) {
                DWORD pid = 0;
                GetWindowThreadProcessId(target, &pid);
                if (pid == myPid) {
                    myTargets.push_back(target);
                }
            }
        }

        localTriggered = false;
        for (auto it = g_savedList.begin(); it != g_savedList.end(); ) {
            if (std::find(myTargets.begin(), myTargets.end(), it->hwnd) == myTargets.end()) {
                RestoreWindowState(*it);
                it = g_savedList.erase(it);
            } else {
                ++it;
            }
        }
        for (HWND target : myTargets) {
            ApplyLocalWindow(target, state->opacity);
        }
    } else if (!g_savedList.empty() && !localTriggered) {
        RestoreAllLocalWindows();
    }
}

DWORD WINAPI ElevatedListenerThreadProc(LPVOID) {
    LONG lastSeq = 0;
    DWORD myPid = GetCurrentProcessId();
    bool localTriggered = false;
    ULONGLONG lastIpcAttempt = 0;

    HANDLE map = nullptr;
    HANDLE evt = nullptr;
    SharedState* state = nullptr;

    TryConnectIpc(map, evt, state, lastSeq);

    while (true) {
        if (!state || !evt) {
            ULONGLONG now = GetTickCount64();
            if (now - lastIpcAttempt >= 1500) {
                lastIpcAttempt = now;
                TryConnectIpc(map, evt, state, lastSeq);
            }
        }

        if (state && evt) {
            if (state->seq != lastSeq) {
                ProcessSharedStateUpdate(state, lastSeq, myPid, localTriggered);
                continue;
            }

            HANDLE handles[2] = { g_stopEvent, evt };
            DWORD wait = WaitForMultipleObjects(2, handles, FALSE, kPollIntervalMs);
            if (wait == WAIT_OBJECT_0) {
                break;
            }
            if (wait == WAIT_OBJECT_0 + 1) {
                ProcessSharedStateUpdate(state, lastSeq, myPid, localTriggered);
                continue;
            }
        } else {
            if (WaitForSingleObject(g_stopEvent, kPollIntervalMs) != WAIT_TIMEOUT) {
                break;
            }
        }

        int vk = static_cast<int>(g_settings.targetVk.load(std::memory_order_relaxed));
        bool keyDown = (vk != 0) && ((GetAsyncKeyState(vk) & 0x8000) != 0);
        if (keyDown && vk == VK_LCONTROL && ((GetAsyncKeyState(VK_RMENU) & 0x8000) != 0)) {
            keyDown = false;
        }
        bool trackCursor = g_settings.trackCursor.load(std::memory_order_relaxed);

        if (keyDown) {
            HWND fg = GetForegroundWindow();
            DWORD fgPid = 0;
            if (fg) {
                GetWindowThreadProcessId(fg, &fgPid);
            }

            if (fgPid == myPid && (g_savedList.empty() || (localTriggered && trackCursor))) {
                POINT pt;
                if (GetCursorPos(&pt)) {
                    std::vector<HWND> stack = GetWindowStackAtPoint(pt);
                    HWND target = stack.empty() ? nullptr : stack[0];
                    HWND current = g_savedList.empty() ? nullptr : g_savedList[0].hwnd;
                    if (target != current) {
                        RestoreAllLocalWindows();
                        localTriggered = false;
                        if (target) {
                            BYTE alpha = g_settings.opacity.load(std::memory_order_relaxed);
                            if (ApplyLocalWindow(target, alpha)) {
                                localTriggered = true;
                            }
                        }
                    }
                }
            }
        } else if (localTriggered) {
            RestoreAllLocalWindows();
            localTriggered = false;
        }
    }

    RestoreAllLocalWindows();
    if (state) UnmapViewOfFile(state);
    if (evt) CloseHandle(evt);
    if (map) CloseHandle(map);
    return 0;
}

} // namespace

BOOL Wh_ModInit() {
    wchar_t procName[MAX_PATH] = {};
    GetCurrentProcessName(procName, ARRAYSIZE(procName));
    g_isExplorer = (_wcsicmp(procName, L"explorer.exe") == 0);

    if (g_isExplorer) {
        g_sharedMap = CreateFileMappingW(
            INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(SharedState), kSharedMapName);
        if (g_sharedMap) {
            g_sharedState = static_cast<SharedState*>(
                MapViewOfFile(g_sharedMap, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedState)));
            if (g_sharedState) {
                ZeroMemory(g_sharedState, sizeof(SharedState));
            }
        }
        g_sharedEvent = CreateEventW(nullptr, TRUE, FALSE, kSharedEvtName);

        LoadSettings();

        Wh_SetFunctionHook(
            reinterpret_cast<void*>(ShellExecuteExW),
            reinterpret_cast<void*>(ShellExecuteExW_Hook),
            reinterpret_cast<void**>(&g_origShellExecuteExW));

        g_thread = CreateThread(nullptr, 0, ExplorerHookThreadProc, nullptr, 0, &g_threadId);
        return g_thread != nullptr;
    }

    if (!IsCurrentProcessElevated()) {
        return FALSE;
    }

    LoadSettings();

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        return FALSE;
    }

    g_thread = CreateThread(nullptr, 0, ElevatedListenerThreadProc, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
        return FALSE;
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        if (g_thread) {
            HWND popup = g_desktopPopupHwnd.load(std::memory_order_relaxed);
            if (popup) {
                PostMessageW(popup, WM_CANCELMODE, 0, 0);
                PostMessageW(popup, WM_CLOSE, 0, 0);
            }
            PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_thread, 3000);
            CloseHandle(g_thread);
            g_thread = nullptr;
            g_threadId = 0;
        }
        if (g_sharedState) {
            UnmapViewOfFile(g_sharedState);
            g_sharedState = nullptr;
        }
        if (g_sharedMap) {
            CloseHandle(g_sharedMap);
            g_sharedMap = nullptr;
        }
        if (g_sharedEvent) {
            CloseHandle(g_sharedEvent);
            g_sharedEvent = nullptr;
        }
    } else {
        if (g_stopEvent) {
            SetEvent(g_stopEvent);
        }
        if (g_thread) {
            WaitForSingleObject(g_thread, 3000);
            CloseHandle(g_thread);
            g_thread = nullptr;
            g_threadId = 0;
        }
        if (g_stopEvent) {
            CloseHandle(g_stopEvent);
            g_stopEvent = nullptr;
        }
    }
}
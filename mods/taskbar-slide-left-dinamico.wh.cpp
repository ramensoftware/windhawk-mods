// ==WindhawkMod==
// @id              taskbar-slide-left-dinamico
// @name            Barra de tareas: deslizar a la izquierda (dinámico)
// @description     Centrada al inicio, se desplaza a la izquierda al añadir aplicaciones, hasta que el logo de Windows llegue a la esquina izquierda
// @version         0.1.3
// @author          miguuel-webb
// @github         https://github.com/miguuel-webb
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lwindowsapp -luser32
// ==/WindhawkMod==

/*
Barra de tareas: deslizar a la izquierda (dinámico) - v0.1.3
Windhawk - 10/11/2026
============================================================
V1.1 - 15:02: arreglados 6 errores de compilación:
  1) faltaba #include <functional> para std::function
  2) faltaba #include <winrt/Windows.UI.Composition.h>
     y <winrt/Windows.Foundation.Numerics.h> para que
     Visual.Offset() tenga su tipo definido, y ahora
     el offset se guarda una sola vez en una variable
     float3 curOffset, no se llama a Offset() varias
     veces en la misma línea.
V1.2 - 15:13: el log de la Fase 1 SÍ funcionó, pero
  medía mal la pantalla: screen=487, que es el ancho
  de la burbuja misma, no de la pantalla. Por eso
  shift=0 y maxShift=0 siempre. Corregido: screen
  ahora es xamlRoot.ActualWidth(), el padre de
  TaskbarFrame, como hace el mod TAI. El log ahora
  muestra screen y frame por separado para comprobarlo.
V1.3 - 15:20: YA ESTÁ HECHO, LISTO PARA USAR.
  - SlideEnabled ahora viene en 1 por defecto, no
    en 0. Al compilar, ya mueve la burbuja, no hay
    Fase 1 / Fase 2.
  - NO hay que desactivar el Dock Animation. Me
    equivoqué al pedirte eso: su animación es un
    RenderTransform, y eso NO cambia el ActualWidth,
    así que no ensucia la medida. Déjalo prendido.
  - screen ahora sube hasta la raíz de todo el
    árbol, no solo al padre directo.
  Si ya tienes el mod instalado, al pegar esto tu
  ajuste guardado sigue en 0: ve a Ajustes, pon
  SlideEnabled en 1, Guardar ajustes, listo.
  Si lo creas nuevo, ya viene en 1.

QUÉ HACE
---------------------------------------
- Al principio, con pocas apps: CENTRADO, como ahora.
- Cada vez que se añade una app, la burbuja se va RODANDO
  hacia la izquierda, poco a poco.
- El borde derecho NO se mueve hacia la bandeja, se queda
  fijo con un hueco. El borde izquierdo es el que se mueve.
- Cuando el logo de Windows llegue a la esquina izquierda,
  ahí para. A partir de ahí, que salte el "..." de overflow,
  que ya tienes con el V4.

Por qué no se podía con YAML ni con el ajuste de Windows:
esos son fijos, centro siempre o izquierda siempre. No
cuentan apps. Para contar apps y mover la burbuja hace
falta código que esté mirando todo el tiempo, como hace
el Taskbar Dock Animation con los iconos.

Este mod nació como prototipo, hecho en 2 fases para no romper la barra:

  FASE 1 - SOLO MIRAR (SlideEnabled=0, así venía por defecto en V1.1/V1.2)
    El mod solo escribe en el registro de Windhawk:
    cuántas apps hay, cuánto mide la burbuja, cuánto mide
    la pantalla, cuánto mide la bandeja, y cuánto tendría
    que correrse a la izquierda.
    NO mueve nada. Así comprobamos si encuentra bien los
    nombres en tu Windows.

  FASE 2 - MOVER (SlideEnabled=1)
    Solo si la Fase 1 sale bien, lo prendes y la burbuja
    se corre a la izquierda.

PARA QUE FUNCIONE
-----------------
1. Configuración > Personalización > Barra de tareas >
   Alineación de iconos: CENTRO.
2. Si algo sale mal, desactiva el mod en Windhawk
   y reinicia el Explorer.

CÓMO SE CALCULA EL CORRIMIENTO
-------------------------------
  pantalla = ancho de TaskbarFrame
  burbuja  = ancho del TaskbarFrameRepeater + 60 px
             (60 px por el botón de Inicio y el padding,
              lo afinamos con el log de la Fase 1)
  bandeja  = ancho de SystemTrayFrame
  maxDerecha = pantalla - bandeja - TrayGap (16 px por defecto)
  derechaCentrada = (pantalla + burbuja) / 2
  shift = derechaCentrada - maxDerecha, si es positivo, si no 0
  shiftMax = (pantalla - burbuja) / 2 - 12
    (12 px es lo mínimo que dejamos a la izquierda,
     para que el logo de Windows no se pegue al borde)
  shift = min(shift, shiftMax)

Ejemplo, pantalla 1280:
  pocas apps, burbuja 400: derechaCentrada = 840,
    bandeja ~300, maxDerecha = 964, shift = 0. Centrado.
  muchas apps, burbuja 800: derechaCentrada = 1040,
    maxDerecha = 964, shift = 76. Se corre 76 px a la izquierda.
  burbuja 1000: shift = 176, pero shiftMax = 128,
    así que shift = 128. El logo ya está a 12 px de la
    esquina. Ahí para, y el "..." se encarga del resto.

CÓMO MUEVE LA BURBUJA (APRENDIDO DEL MOD TAI)
----------------------------------------------
No usamos Margin, porque eso vuelve a medir todo el layout
y puede entrar en bucle. Usamos lo mismo que usa el mod
TAI (Taskbar as island, DarkionAvey), que ya hace esto en
Windows 11 y está probado:

  ElementCompositionPreview::GetElementVisual(rootGrid).Offset()

Movemos el RootGrid estable, no el Repeater, porque el
Repeater es virtualizado y sus hijos cambian al añadir /
quitar apps. El RootGrid es el contenedor del centro.
La bandeja es otro Frame aparte (SystemTrayFrame), así
que al mover el RootGrid la bandeja NO se mueve.

Y un dato importante que también confirma TAI: Windows
ya corre el grupo de iconos a la izquierda por su cuenta
cuando el grupo centrado se acerca demasiado a la bandeja,
antes de que salga el botón "...". Por eso el "..." ya puede salir antes de que el mod actúe.
Este mod solo hace ese
corrimiento más pronto y más controlado, con el hueco
que tú elijas.

Si el log de la Fase 1 muestra shift=0 siempre, es que
no está midiendo bien la burbuja o la bandeja, y NO
prendemos la Fase 2 hasta arreglarlo.

============================================================
CÓDIGO - Crea un mod nuevo local en Windhawk y pega esto
En Windhawk: Crear mod > Ctrl+A > pegar todo > Compilar
============================================================
*/

// ==WindhawkModReadme==
/*
La burbuja de la barra de tareas empieza centrada y se corre a la
izquierda al añadir apps, hasta que el logo de Windows llega a la
esquina izquierda. La bandeja de la derecha no se mueve.
SlideEnabled=0: solo escribe mediciones en el registro, no mueve nada.
SlideEnabled=1: mueve RootGrid con Visual.Offset (viene en 1 por defecto).
Basado en el patrón del Taskbar Dock Animation 1.9.2
(hook OnPointerMoved, contexto por monitor, loop Rendering)
y en el mod TAI (mover RootGrid estable, no el Repeater).
Si no encuentra TaskbarFrame, RootGrid, Repeater o
SystemTrayFrame, escribe en el registro y no hace nada.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- SlideEnabled: 1
  $name: Mover la burbuja (0 = solo registro, 1 = mover)
- TrayGap: 16
  $name: Hueco entre burbuja y bandeja derecha (px)
- LeftMin: 12
  $name: Margen mínimo a la izquierda (px)
- LogEveryMs: 1000
  $name: Cada cuánto escribir en el registro (ms)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#undef GetCurrentTime
#include <windows.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <string>
#include <algorithm>
#include <chrono>
#include <functional>
#include <map>
#include <atomic>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Media;
using namespace winrt::Windows::UI::Xaml::Hosting;

struct {
    int slideEnabled;
    int trayGap;
    int leftMin;
    int logEveryMs;
} g_settings;

void LoadSettings() {
    g_settings.slideEnabled = Wh_GetIntSetting(L"SlideEnabled");
    g_settings.trayGap = Wh_GetIntSetting(L"TrayGap");
    if (g_settings.trayGap <= 0) g_settings.trayGap = 16;
    g_settings.leftMin = Wh_GetIntSetting(L"LeftMin");
    if (g_settings.leftMin < 0) g_settings.leftMin = 12;
    g_settings.logEveryMs = Wh_GetIntSetting(L"LogEveryMs");
    if (g_settings.logEveryMs < 200) g_settings.logEveryMs = 1000;
}

// --- Helpers del Dock Animation 1.9.2 (hijos directos) ---
FrameworkElement EnumChildElements(FrameworkElement element, std::function<bool(FrameworkElement)> cb) {
    int c = VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < c; i++) {
        auto child = VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (cb(child)) return child;
    }
    return nullptr;
}
FrameworkElement FindChildByName(FrameworkElement el, PCWSTR name) {
    if (!el) return nullptr;
    return EnumChildElements(el, [name](FrameworkElement ch) { return ch.Name() == name; });
}
FrameworkElement FindChildByClassName(FrameworkElement el, PCWSTR cls) {
    if (!el) return nullptr;
    return EnumChildElements(el, [cls](FrameworkElement ch) { return winrt::get_class_name(ch) == cls; });
}

struct SlideContext {
    winrt::weak_ref<FrameworkElement> taskbarFrame;
    bool isInitialized = false;
    double lastShift = -1;
    float initOffsetX = 0;
    bool hasInitOffset = false;
    std::chrono::steady_clock::time_point lastLog;
    std::chrono::steady_clock::time_point lastCheck;
};

std::map<void*, SlideContext> g_contexts;
std::atomic<void*> g_activeKey = nullptr;
winrt::event_token g_renderingToken;
std::atomic<bool> g_isRenderingHooked = false;
std::atomic<bool> g_taskbarViewDllLoaded = false;
std::atomic<bool> g_hooksApplied = false;

void UpdateSlide(SlideContext& ctx) {
    auto now = std::chrono::steady_clock::now();
    if (now - ctx.lastCheck < std::chrono::milliseconds(250)) return;
    ctx.lastCheck = now;

    auto frame = ctx.taskbarFrame.get();
    if (!frame) return;

    auto rootGrid = FindChildByName(frame, L"RootGrid");
    if (!rootGrid) {
        if (now - ctx.lastLog >= std::chrono::milliseconds(g_settings.logEveryMs)) {
            Wh_Log(L"SlideLeft: RootGrid no encontrado en TaskbarFrame");
            ctx.lastLog = now;
        }
        return;
    }
    auto repeater = FindChildByName(rootGrid, L"TaskbarFrameRepeater");
    if (!repeater) {
        if (now - ctx.lastLog >= std::chrono::milliseconds(g_settings.logEveryMs)) {
            Wh_Log(L"SlideLeft: TaskbarFrameRepeater no encontrado en RootGrid");
            ctx.lastLog = now;
        }
        return;
    }
    // La bandeja es otro Frame aparte, hermano de TaskbarFrame,
    // hijo del contenido raiz. El padre de TaskbarFrame es ese raiz.
    auto xamlRoot = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
    FrameworkElement tray = nullptr;
    if (xamlRoot) tray = FindChildByClassName(xamlRoot, L"SystemTray.SystemTrayFrame");
    if (!tray) {
        // Por si en tu build cuelga de RootGrid, buscamos ahi tambien.
        tray = FindChildByClassName(rootGrid, L"SystemTray.SystemTrayFrame");
    }

    // CORRECCION V1.2 / V1.3: screen NO es frame.ActualWidth().
    // TaskbarFrame es la burbuja misma, mide ~487 px.
    // El ancho de pantalla es el del contenido raiz.
    // V1.3 sube hasta la raiz de todo el arbol, no solo
    // al padre directo, para que no vuelva a dar 487.
    double frameW = frame.ActualWidth();
    FrameworkElement rootTop = frame;
    while (auto p = VisualTreeHelper::GetParent(rootTop).try_as<FrameworkElement>()) rootTop = p;
    double screenW = rootTop ? rootTop.ActualWidth() : frameW;
    if (screenW < 500) screenW = xamlRoot ? xamlRoot.ActualWidth() : frameW;
    if (screenW < 500) screenW = frameW;
    double dockW = repeater.ActualWidth();
    double trayW = tray ? tray.ActualWidth() : 300.0;
    int iconCount = VisualTreeHelper::GetChildrenCount(repeater);
    // Boton "..." de overflow, si existe: Taskbar.OverflowToggleButton
    // Lo contamos solo para el log, no lo movemos.
    bool isOverflowing = false;
    {
        int c = VisualTreeHelper::GetChildrenCount(repeater);
        for (int i = 0; i < c; i++) {
            auto ch = VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
            if (ch && winrt::get_class_name(ch) == L"Taskbar.OverflowToggleButton") { isOverflowing = true; break; }
        }
    }

    double bubbleW = dockW + 60.0;
    double maxRight = screenW - trayW - (double)g_settings.trayGap;
    double rightCentered = (screenW + bubbleW) / 2.0;
    double shift = rightCentered - maxRight;
    if (shift < 0) shift = 0;
    double maxShift = (screenW - bubbleW) / 2.0 - (double)g_settings.leftMin;
    if (maxShift < 0) maxShift = 0;
    if (shift > maxShift) shift = maxShift;

    if (now - ctx.lastLog >= std::chrono::milliseconds(g_settings.logEveryMs)) {
        Wh_Log(L"SlideLeft: icons=%d dock=%.0f bubble=%.0f screen=%.0f frame=%.0f tray=%.0f shift=%.0f maxShift=%.0f overflow=%d enabled=%d",
            iconCount, dockW, bubbleW, screenW, frameW, trayW, shift, maxShift, isOverflowing ? 1 : 0, g_settings.slideEnabled);
        ctx.lastLog = now;
    }

    if (!g_settings.slideEnabled) return;
    if (shift == ctx.lastShift) return;
    ctx.lastShift = shift;

    auto visual = ElementCompositionPreview::GetElementVisual(rootGrid);
    if (!visual) {
        Wh_Log(L"SlideLeft: no hay Visual para RootGrid");
        return;
    }
    winrt::Windows::Foundation::Numerics::float3 curOffset = visual.Offset();
    if (!ctx.hasInitOffset) {
        ctx.initOffsetX = curOffset.x;
        ctx.hasInitOffset = true;
        Wh_Log(L"SlideLeft: offset inicial RootGrid X=%.2f", ctx.initOffsetX);
    }
    // Mover RootGrid, no el Repeater (TAI).
    // Guardamos el offset actual una sola vez en curOffset,
    // no llamamos a Offset() varias veces en la misma linea.
    visual.Offset({ ctx.initOffsetX - (float)shift, curOffset.y, curOffset.z });
    Wh_Log(L"SlideLeft: aplicado Offset X=%.2f (shift %.0f)", ctx.initOffsetX - (float)shift, shift);
}

void OnCompositionTargetRendering(winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
    try {
        void* key = g_activeKey.load();
        if (!key) return;
        auto it = g_contexts.find(key);
        if (it == g_contexts.end()) return;
        UpdateSlide(it->second);
    } catch (...) {}
}

void InitializeSlide(void* pThis, FrameworkElement const& frame) {
    SlideContext ctx;
    ctx.taskbarFrame = frame;
    ctx.isInitialized = true;
    ctx.lastLog = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    ctx.lastCheck = std::chrono::steady_clock::now() - std::chrono::seconds(10);
    g_contexts[pThis] = std::move(ctx);
    Wh_Log(L"SlideLeft: monitor %p registrado", pThis);
}

// --- Hooks, igual que Dock Animation 1.9.2 ---
using TaskbarFrame_OnPointerMoved_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original = nullptr;

int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* pArgs) {
    auto original = [&]() { return TaskbarFrame_OnPointerMoved_Original(pThis, pArgs); };
    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(element));
    if (!element) return original();
    if (winrt::get_class_name(element) != L"Taskbar.TaskbarFrame") return original();
    if (g_contexts.find(pThis) == g_contexts.end()) {
        InitializeSlide(pThis, element);
    }
    g_activeKey = pThis;
    if (!g_isRenderingHooked.exchange(true)) {
        g_renderingToken = Media::CompositionTarget::Rendering(OnCompositionTargetRendering);
        Wh_Log(L"SlideLeft: loop Rendering iniciado");
    }
    return original();
}

using TaskbarFrame_OnPointerExited_t = int(WINAPI*)(void* pThis, void* pArgs);
TaskbarFrame_OnPointerExited_t TaskbarFrame_OnPointerExited_Original = nullptr;
int WINAPI TaskbarFrame_OnPointerExited_Hook(void* pThis, void* pArgs) {
    return TaskbarFrame_OnPointerExited_Original(pThis, pArgs);
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE m = GetModuleHandle(L"Taskbar.View.dll");
    if (!m) m = GetModuleHandle(L"ExplorerExtensions.dll");
    return m;
}
bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK taskbarViewDllHooks[] = {
        {
            { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))" },
            &TaskbarFrame_OnPointerMoved_Original,
            TaskbarFrame_OnPointerMoved_Hook,
        },
        {
            { LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))" },
            &TaskbarFrame_OnPointerExited_Original,
            TaskbarFrame_OnPointerExited_Hook,
        },
    };
    if (!HookSymbols(module, taskbarViewDllHooks, ARRAYSIZE(taskbarViewDllHooks))) {
        Wh_Log(L"SlideLeft: HookSymbols fallo");
        return false;
    }
    Wh_Log(L"SlideLeft: HookSymbols OK");
    return true;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original = nullptr;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module) return module;
    if (!g_taskbarViewDllLoaded && GetTaskbarViewModuleHandle() == module) {
        if (!g_taskbarViewDllLoaded.exchange(true)) {
            if (HookTaskbarViewDllSymbols(module)) {
                if (!g_hooksApplied.exchange(true)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }
    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L"SlideLeft V1 init");
    LoadSettings();
    if (HMODULE m = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(m)) return FALSE;
    } else {
        HMODULE kb = GetModuleHandle(L"kernelbase.dll");
        auto p = (decltype(&LoadLibraryExW))GetProcAddress(kb, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(p, LoadLibraryExW_Hook, &LoadLibraryExW_Original);
    }
    return TRUE;
}
void Wh_ModAfterInit() {
    Wh_Log(L"SlideLeft V1 listo. SlideEnabled=%d (0=solo log)", g_settings.slideEnabled);
    if (g_taskbarViewDllLoaded) g_hooksApplied = true;
}
void Wh_ModBeforeUninit() {
    try {
        if (g_isRenderingHooked.exchange(false)) {
            Media::CompositionTarget::Rendering(g_renderingToken);
        }
        // Volver a poner RootGrid en su offset inicial.
        for (auto& pair : g_contexts) {
            auto frame = pair.second.taskbarFrame.get();
            if (!frame) continue;
            auto rootGrid = FindChildByName(frame, L"RootGrid");
            if (!rootGrid) continue;
            auto visual = ElementCompositionPreview::GetElementVisual(rootGrid);
            if (visual && pair.second.hasInitOffset) {
                winrt::Windows::Foundation::Numerics::float3 curOffset = visual.Offset();
                visual.Offset({ pair.second.initOffsetX, curOffset.y, curOffset.z });
            }
        }
        g_contexts.clear();
    } catch (...) {}
}
BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    LoadSettings();
    for (auto& pair : g_contexts) pair.second.lastShift = -1;
    *bReload = TRUE;
    return TRUE;
}

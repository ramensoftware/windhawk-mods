// ==WindhawkMod==
// @id              start-menu-size
// @name            Start Menu Size
// @description     Set a custom size for the Start menu and search menu on Windows 11
// @version         1.2
// @author          m417z
// @github          https://github.com/m417z
// @twitter         https://twitter.com/m417z
// @homepage        https://m417z.com/
// @include         StartMenuExperienceHost.exe
// @include         explorer.exe
// @include         ShellHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues
//
// For pull requests, development takes place here:
// https://github.com/m417z/my-windhawk-mods

// ==WindhawkModReadme==
/*
# Start Menu Size

Set a custom size for the Start menu and search menu on Windows 11.

Allows you to override the default width and height of the Start menu and the
search menu.

The classic menu width is 666, and the height is 750. [The redesigned Start
menu](https://microsoft.design/articles/start-fresh-redesigning-windows-start-menu/)
width is 858, and the height is 890. The sizes might vary for smaller screen
sizes.

The [new Windows Search
experience](https://blogs.windows.com/windows-insider/2026/10/07/from-searching-to-doing-building-a-faster-more-streamlined-windows-search/),
rolling out to Windows Insiders, has its own size settings. Its width is 500,
and by default its height adapts to the results.

![Screenshot](https://i.imgur.com/FoFSFOV.png) \
_Example for making the Start menu smaller_
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 0
  $name: Start menu width
  $description: >-
    A custom width for the Start menu in pixels. Set to 0 to use the default
    system value.
- height: 0
  $name: Start menu height
  $description: >-
    A custom height for the Start menu in pixels. Set to 0 to use the default
    system value.
- searchWidth: 0
  $name: Search menu width
  $description: >-
    A custom width for the search menu in pixels. Set to 0 to use the Start
    menu width value. Set to -1 to use the system default.
- searchHeight: 0
  $name: Search menu height
  $description: >-
    A custom height for the search menu in pixels. Set to 0 to use the Start
    menu height value. Set to -1 to use the system default.
- newSearchWidth: 0
  $name: New Windows Search experience width
  $description: >-
    A custom width for the new Windows Search experience in pixels. Set to 0 to
    use the default system value.
- newSearchHeight: 0
  $name: New Windows Search experience height
  $description: >-
    A custom height for the new Windows Search experience in pixels. Set to 0
    to use the default system value, which adapts to the results.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <roapi.h>
#include <winrt/base.h>
#include <winstring.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.h>

#include <atomic>
#include <cmath>
#include <functional>
#include <optional>

using namespace winrt::Windows::UI::Xaml;

enum class Target {
    StartMenu,
    Explorer,
    ShellHost,
};

Target g_target;

struct {
    int width;
    int height;
    int searchWidth;
    int searchHeight;
    int newSearchWidth;
    int newSearchHeight;
} g_settings;

std::atomic<bool> g_unloading;

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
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

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

struct OriginalWidthParams {
    std::optional<double> width;
    std::optional<double> minWidth;
    std::optional<double> maxWidth;
};

struct OriginalHeightParams {
    std::optional<double> height;
    std::optional<double> minHeight;
    std::optional<double> maxHeight;
};

// The functions below take a framework element of either UWP XAML or WinUI 3.

template <typename Element>
void SaveWidth(Element element, OriginalWidthParams& out) {
    double width = element.Width();
    out.width = std::isnan(width) ? std::nullopt : std::optional(width);

    double minWidth = element.MinWidth();
    out.minWidth = minWidth == 0 ? std::nullopt : std::optional(minWidth);

    double maxWidth = element.MaxWidth();
    out.maxWidth =
        std::isinf(maxWidth) ? std::nullopt : std::optional(maxWidth);
}

template <typename Element>
void RestoreWidth(Element element, const OriginalWidthParams& original) {
    if (original.width) {
        element.Width(*original.width);
    } else {
        element.ClearValue(Element::WidthProperty());
    }

    if (original.minWidth) {
        element.MinWidth(*original.minWidth);
    } else {
        element.ClearValue(Element::MinWidthProperty());
    }

    if (original.maxWidth) {
        element.MaxWidth(*original.maxWidth);
    } else {
        element.ClearValue(Element::MaxWidthProperty());
    }
}

template <typename Element>
void SaveHeight(Element element, OriginalHeightParams& out) {
    double height = element.Height();
    out.height = std::isnan(height) ? std::nullopt : std::optional(height);

    double minHeight = element.MinHeight();
    out.minHeight = minHeight == 0 ? std::nullopt : std::optional(minHeight);

    double maxHeight = element.MaxHeight();
    out.maxHeight =
        std::isinf(maxHeight) ? std::nullopt : std::optional(maxHeight);
}

template <typename Element>
void RestoreHeight(Element element, const OriginalHeightParams& original) {
    if (original.height) {
        element.Height(*original.height);
    } else {
        element.ClearValue(Element::HeightProperty());
    }

    if (original.minHeight) {
        element.MinHeight(*original.minHeight);
    } else {
        element.ClearValue(Element::MinHeightProperty());
    }

    if (original.maxHeight) {
        element.MaxHeight(*original.maxHeight);
    } else {
        element.ClearValue(Element::MaxHeightProperty());
    }
}

namespace StartMenuUI {

bool g_applyStylePending;
winrt::event_token g_layoutUpdatedToken;
winrt::event_token g_visibilityChangedToken;

// Classic start menu: single element for both width and height.
std::optional<OriginalWidthParams> g_originalClassicWidth;
std::optional<OriginalWidthParams> g_originalClassicRootGridWidth;
std::optional<OriginalHeightParams> g_originalClassicHeight;

// Redesigned start menu: mainMenu for width, frameRoot for height and margin.
std::optional<OriginalWidthParams> g_originalMainMenuWidth;
std::optional<OriginalHeightParams> g_originalFrameRootHeight;
std::optional<Thickness> g_originalFrameRootMargin;

HWND GetCoreWnd() {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
    };

    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                *param.hWnd = hWnd;
                return FALSE;
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnd;
}

void ApplyStyle();

void ApplyStyleClassicStartMenu(FrameworkElement content) {
    FrameworkElement startSizingFrame =
        FindChildByClassName(content, L"StartDocked.StartSizingFrame");
    if (!startSizingFrame) {
        Wh_Log(L"Failed to find StartDocked.StartSizingFrame");
        return;
    }

    // Navigate to RootGrid and RootContent to remove MinWidth constraints.
    FrameworkElement rootGrid = nullptr;
    FrameworkElement rootContent = nullptr;
    bool isNewerVersion = false;

    FrameworkElement child = startSizingFrame;
    if ((child = FindChildByClassName(child,
                                      L"StartDocked.StartSizingFramePanel")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ContentPresenter")) &&
        (child =
             FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Frame")) &&
        (child = FindChildByClassName(
             child, L"Windows.UI.Xaml.Controls.ContentPresenter")) &&
        (child = FindChildByClassName(child, L"StartDocked.LauncherFrame"))) {
        // Newer versions have RootPanel > RootGrid > RootContent, older
        // versions have RootGrid > RootContent.
        FrameworkElement rootPanel = FindChildByName(child, L"RootPanel");
        isNewerVersion = !!rootPanel;
        rootGrid = FindChildByName(rootPanel ? rootPanel : child, L"RootGrid");
        if (rootGrid) {
            rootContent = FindChildByName(rootGrid, L"RootContent");
        }
    }

    if (!rootContent) {
        Wh_Log(L"Failed to find RootContent");
    }

    Wh_Log(L"Invalidating measure");
    startSizingFrame.InvalidateMeasure();

    Wh_Log(L"Setting size: %dx%d", g_settings.width, g_settings.height);

    if (g_unloading) {
        if (g_originalClassicWidth) {
            RestoreWidth(startSizingFrame, *g_originalClassicWidth);
            g_originalClassicWidth.reset();
        }
        if (g_originalClassicRootGridWidth) {
            if (rootGrid) {
                RestoreWidth(rootGrid, *g_originalClassicRootGridWidth);
            }
            g_originalClassicRootGridWidth.reset();
        }
        if (g_originalClassicHeight) {
            RestoreHeight(startSizingFrame, *g_originalClassicHeight);
            g_originalClassicHeight.reset();
        }
    } else {
        // The settings define the outer window size. The classic start menu has
        // a fixed padding of 12px on each edge between the window edge and
        // startSizingFrame (the Canvas is full-screen).
        constexpr double kPadding = 12 * 2;

        if (g_settings.width > 0) {
            if (!g_originalClassicWidth) {
                g_originalClassicWidth.emplace();
                SaveWidth(startSizingFrame, *g_originalClassicWidth);
            }
            double width =
                std::fmax(static_cast<double>(g_settings.width) - kPadding, 0);
            startSizingFrame.Width(width);
            startSizingFrame.MinWidth(width);
            startSizingFrame.MaxWidth(width);

            if (isNewerVersion && rootGrid) {
                if (!g_originalClassicRootGridWidth) {
                    g_originalClassicRootGridWidth.emplace();
                    SaveWidth(rootGrid, *g_originalClassicRootGridWidth);
                }
                rootGrid.Width(width);
                rootGrid.MinWidth(width);
                rootGrid.MaxWidth(width);
            }

            if (rootContent) {
                rootContent.as<DependencyObject>().ClearValue(
                    FrameworkElement::MinWidthProperty());
            }
        } else if (g_originalClassicWidth) {
            RestoreWidth(startSizingFrame, *g_originalClassicWidth);
            g_originalClassicWidth.reset();
            if (g_originalClassicRootGridWidth) {
                if (rootGrid) {
                    RestoreWidth(rootGrid, *g_originalClassicRootGridWidth);
                }
                g_originalClassicRootGridWidth.reset();
            }
        }

        if (g_settings.height > 0) {
            if (!g_originalClassicHeight) {
                g_originalClassicHeight.emplace();
                SaveHeight(startSizingFrame, *g_originalClassicHeight);
            }
            double height =
                std::fmax(static_cast<double>(g_settings.height) - kPadding, 0);
            startSizingFrame.Height(height);
            startSizingFrame.MinHeight(height);
            startSizingFrame.MaxHeight(height);
        } else if (g_originalClassicHeight) {
            RestoreHeight(startSizingFrame, *g_originalClassicHeight);
            g_originalClassicHeight.reset();
        }
    }
}

void ApplyStyleRedesignedStartMenu(FrameworkElement content) {
    // Navigate: FrameRoot > AnimationRoot > MainMenu.
    FrameworkElement frameRoot = FindChildByName(content, L"FrameRoot");
    if (!frameRoot) {
        Wh_Log(L"Failed to find FrameRoot");
        return;
    }

    FrameworkElement animationRoot =
        FindChildByName(frameRoot, L"AnimationRoot");
    if (!animationRoot) {
        Wh_Log(L"Failed to find AnimationRoot");
        return;
    }

    FrameworkElement mainMenu = FindChildByName(animationRoot, L"MainMenu");
    if (!mainMenu) {
        Wh_Log(L"Failed to find MainMenu");
        return;
    }

    Wh_Log(L"Setting size: %dx%d", g_settings.width, g_settings.height);

    if (g_unloading) {
        if (g_originalMainMenuWidth) {
            RestoreWidth(mainMenu, *g_originalMainMenuWidth);
            g_originalMainMenuWidth.reset();
        }
        if (g_originalFrameRootHeight) {
            RestoreHeight(frameRoot, *g_originalFrameRootHeight);
            g_originalFrameRootHeight.reset();
        }
        if (g_originalFrameRootMargin) {
            frameRoot.Margin(*g_originalFrameRootMargin);
            g_originalFrameRootMargin.reset();
        }
    } else {
        constexpr int kMinWidth = 270;

        if (g_settings.width > 0) {
            if (!g_originalMainMenuWidth) {
                g_originalMainMenuWidth.emplace();
                SaveWidth(mainMenu, *g_originalMainMenuWidth);
            }

            // The requested width is the overall visible width. MainMenu is
            // nested inside frameRoot > AnimationRoot, so subtract the padding
            // between them to get the correct inner width. AnimationRoot is
            // measured rather than MainMenu because it also holds the
            // companion pane (e.g. Phone Link) next to MainMenu.
            double frameRootActualWidth = frameRoot.ActualWidth();
            double animationRootActualWidth = animationRoot.ActualWidth();
            double padding = 0;
            if (frameRootActualWidth > 0 && animationRootActualWidth > 0) {
                padding = frameRootActualWidth - animationRootActualWidth;
            }

            double width =
                static_cast<double>(std::fmax(g_settings.width, kMinWidth));
            width = std::fmax(width - padding, kMinWidth);
            mainMenu.Width(width);
            mainMenu.MinWidth(width);
            mainMenu.MaxWidth(width);
        } else if (g_originalMainMenuWidth) {
            RestoreWidth(mainMenu, *g_originalMainMenuWidth);
            g_originalMainMenuWidth.reset();
        }

        if (g_settings.height > 0) {
            if (!g_originalFrameRootHeight) {
                g_originalFrameRootHeight.emplace();
                SaveHeight(frameRoot, *g_originalFrameRootHeight);
            }
            double height = static_cast<double>(g_settings.height);
            frameRoot.Height(height);
            frameRoot.MinHeight(height);
            frameRoot.MaxHeight(height);

            if (!g_originalFrameRootMargin) {
                g_originalFrameRootMargin = frameRoot.Margin();
            }
            frameRoot.Margin(Thickness{0, 0, 0, 0});
        } else if (g_originalFrameRootHeight) {
            RestoreHeight(frameRoot, *g_originalFrameRootHeight);
            g_originalFrameRootHeight.reset();
            if (g_originalFrameRootMargin) {
                frameRoot.Margin(*g_originalFrameRootMargin);
                g_originalFrameRootMargin.reset();
            }
        }
    }
}

void ApplyStyle() {
    Wh_Log(L"Applying Start menu size");

    auto window = Window::Current();
    FrameworkElement content = window.Content().as<FrameworkElement>();

    winrt::hstring contentClassName = winrt::get_class_name(content);
    Wh_Log(L"Start menu content class name: %s", contentClassName.c_str());

    if (contentClassName == L"Windows.UI.Xaml.Controls.Canvas") {
        ApplyStyleClassicStartMenu(content);
    } else if (contentClassName == L"StartMenu.StartBlendedFlexFrame") {
        ApplyStyleRedesignedStartMenu(content);
    } else {
        Wh_Log(L"Error: Unsupported Start menu content class name");
    }
}

void Init() {
    if (g_layoutUpdatedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    if (!g_visibilityChangedToken) {
        g_visibilityChangedToken = window.VisibilityChanged(
            [](winrt::Windows::Foundation::IInspectable const& sender,
               winrt::Windows::UI::Core::VisibilityChangedEventArgs const&
                   args) {
                Wh_Log(L"Window visibility changed: %d", args.Visible());
                if (args.Visible()) {
                    g_applyStylePending = true;
                }
            });
    }

    auto contentUI = window.Content();
    if (!contentUI) {
        return;
    }

    auto content = contentUI.as<FrameworkElement>();
    g_layoutUpdatedToken = content.LayoutUpdated(
        [](winrt::Windows::Foundation::IInspectable const&,
           winrt::Windows::Foundation::IInspectable const&) {
            if (g_applyStylePending) {
                g_applyStylePending = false;
                ApplyStyle();
            }
        });

    ApplyStyle();
}

void Uninit() {
    if (!g_layoutUpdatedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    if (g_visibilityChangedToken) {
        window.VisibilityChanged(g_visibilityChangedToken);
        g_visibilityChangedToken = {};
    }

    auto contentUI = window.Content();
    if (!contentUI) {
        return;
    }

    auto content = contentUI.as<FrameworkElement>();
    content.LayoutUpdated(g_layoutUpdatedToken);
    g_layoutUpdatedToken = {};

    ApplyStyle();
}

void SettingsChanged() {
    ApplyStyle();
}

using RoGetActivationFactory_t = decltype(&RoGetActivationFactory);
RoGetActivationFactory_t RoGetActivationFactory_Original;
HRESULT WINAPI RoGetActivationFactory_Hook(HSTRING activatableClassId,
                                           REFIID iid,
                                           void** factory) {
    thread_local static bool isInHook;

    if (isInHook) {
        return RoGetActivationFactory_Original(activatableClassId, iid,
                                               factory);
    }

    isInHook = true;

    if (wcscmp(WindowsGetStringRawBuffer(activatableClassId, nullptr),
               L"Windows.UI.Xaml.Hosting.XamlIsland") == 0) {
        try {
            Init();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    HRESULT ret =
        RoGetActivationFactory_Original(activatableClassId, iid, factory);

    isInHook = false;

    return ret;
}

}  // namespace StartMenuUI

namespace ExplorerUI {

int GetMonitorInfoDpi(const void* monitorInfo) {
    int dpi = *reinterpret_cast<const int*>(
        static_cast<const char*>(monitorInfo) + 0x38);
    if (dpi < 96 || dpi > 960) {
        Wh_Log(L"Unexpected DPI value: %d", dpi);
        dpi = 96;
    }
    return dpi;
}

int GetEffectiveSearchWidth() {
    if (g_settings.searchWidth == -1) {
        return 0;  // Use system default.
    }
    return g_settings.searchWidth > 0 ? g_settings.searchWidth
                                      : g_settings.width;
}

int GetEffectiveSearchHeight() {
    if (g_settings.searchHeight == -1) {
        return 0;  // Use system default.
    }
    return g_settings.searchHeight > 0 ? g_settings.searchHeight
                                       : g_settings.height;
}

using GetSearchPaneWidthAndHeight_t = int*(WINAPI*)(void* pThis,
                                                    int out[2],
                                                    const void* monitorInfo,
                                                    bool flag);
GetSearchPaneWidthAndHeight_t GetSearchPaneWidthAndHeight_Original;
int* WINAPI GetSearchPaneWidthAndHeight_Hook(void* pThis,
                                             int out[2],
                                             const void* monitorInfo,
                                             bool flag) {
    int* ret =
        GetSearchPaneWidthAndHeight_Original(pThis, out, monitorInfo, flag);

    Wh_Log(L"GetSearchPaneWidthAndHeight: %dx%d", out[0], out[1]);

    if (!g_unloading) {
        int dpi = GetMonitorInfoDpi(monitorInfo);

        int w = GetEffectiveSearchWidth();
        int h = GetEffectiveSearchHeight();
        if (w > 0) {
            out[0] = MulDiv(w, dpi, 96);
        }
        if (h > 0) {
            out[1] = MulDiv(h, dpi, 96);
        }
    }

    return ret;
}

using GetDefaultStartSearchAppPopupHeight_t = int(WINAPI*)(void* pThis,
                                                           int trayStuckPlace,
                                                           const RECT* rect,
                                                           int dpi);
GetDefaultStartSearchAppPopupHeight_t
    GetDefaultStartSearchAppPopupHeight_Original;
int WINAPI GetDefaultStartSearchAppPopupHeight_Hook(void* pThis,
                                                    int trayStuckPlace,
                                                    const RECT* rect,
                                                    int dpi) {
    int result = GetDefaultStartSearchAppPopupHeight_Original(
        pThis, trayStuckPlace, rect, dpi);

    Wh_Log(L"GetDefaultStartSearchAppPopupHeight: %d", result);

    int h = GetEffectiveSearchHeight();
    if (!g_unloading && h > 0) {
        result = h;
    }

    return result;
}

using GetDefaultStartSearchAppWidth_t = int(WINAPI*)(void* pThis,
                                                     const void* monitorInfo);
GetDefaultStartSearchAppWidth_t GetDefaultStartSearchAppWidth_Original;
int WINAPI GetDefaultStartSearchAppWidth_Hook(void* pThis,
                                              const void* monitorInfo) {
    int result = GetDefaultStartSearchAppWidth_Original(pThis, monitorInfo);

    Wh_Log(L"GetDefaultStartSearchAppWidth: %d", result);

    int w = GetEffectiveSearchWidth();
    if (!g_unloading && w > 0) {
        result = w;
    }

    return result;
}

using GetSearchSize_t = float*(WINAPI*)(float out[2],
                                        const RECT* rect,
                                        int dpi);
GetSearchSize_t GetSearchSize_Original;
float* WINAPI GetSearchSize_Hook(float out[2], const RECT* rect, int dpi) {
    float* ret = GetSearchSize_Original(out, rect, dpi);

    Wh_Log(L"GetSearchSize: %.0fx%.0f", out[0], out[1]);

    if (!g_unloading) {
        int w = GetEffectiveSearchWidth();
        int h = GetEffectiveSearchHeight();
        if (w > 0) {
            out[0] = static_cast<float>(w);
        }
        if (h > 0) {
            out[1] = static_cast<float>(h);
        }
    }

    return ret;
}

bool HookTwinuiPcshellSymbols() {
    HMODULE module = LoadLibraryEx(L"twinui.pcshell.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load twinui.pcshell.dll");
        return false;
    }

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(private: struct std::pair<int,int> __cdecl SearchBoxOnTaskbarSearchAppPositioner::GetSearchPaneWidthAndHeight(struct MonitorInfo const &,bool)const )"},
            &GetSearchPaneWidthAndHeight_Original,
            GetSearchPaneWidthAndHeight_Hook,
        },
        {
            {LR"(private: int __cdecl SearchBoxOnTaskbarSearchAppPositioner::GetDefaultStartSearchAppPopupHeight(enum EDGEUI_TRAYSTUCKPLACE,struct tagRECT,int))"},
            &GetDefaultStartSearchAppPopupHeight_Original,
            GetDefaultStartSearchAppPopupHeight_Hook,
        },
        {
            {LR"(private: int __cdecl SearchBoxOnTaskbarSearchAppPositioner::GetDefaultStartSearchAppWidth(struct MonitorInfo const &))"},
            &GetDefaultStartSearchAppWidth_Original,
            GetDefaultStartSearchAppWidth_Hook,
            true,  // Missing in older builds (e.g. 10.0.26100.6584).
        },
        {
            {LR"(struct winrt::Windows::Foundation::Size __cdecl GetSearchSize(struct tagRECT const &,int))"},
            &GetSearchSize_Original,
            GetSearchSize_Hook,
            true,  // Missing in older builds (e.g. 10.0.26100.6584).
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

}  // namespace ExplorerUI

// The new Windows Search experience is WinUI 3 content in a window which covers
// the monitor. The functions below run on the window's thread.
namespace NewSearchUI {

namespace mux = winrt::Microsoft::UI::Xaml;

std::atomic<HWND> g_searchWnd;
winrt::event_token g_gettingFocusToken;
winrt::event_token g_gotFocusToken;
bool g_inApplyStyle;
winrt::weak_ref<mux::FrameworkElement> g_paletteWeakRef;
winrt::weak_ref<mux::FrameworkElement> g_backPlateWeakRef;
int64_t g_maxHeightPropertyChangedToken;

std::optional<OriginalWidthParams> g_originalPaletteWidth;
std::optional<OriginalWidthParams> g_originalBackPlateWidth;
std::optional<OriginalHeightParams> g_originalPaletteHeight;
std::optional<OriginalHeightParams> g_originalBackPlateHeight;

bool IsCustomized() {
    return g_settings.newSearchWidth > 0 || g_settings.newSearchHeight > 0;
}

bool IsSearchWindow(HWND hWnd) {
    DWORD processId = 0;
    if (!GetWindowThreadProcessId(hWnd, &processId) ||
        processId != GetCurrentProcessId()) {
        return false;
    }

    WCHAR szClassName[32];
    return GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) &&
           _wcsicmp(szClassName, L"ShellUXFrameWindowClass") == 0;
}

HWND FindSearchWindow() {
    HWND hSearchWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            if (!IsSearchWindow(hWnd)) {
                return TRUE;
            }

            *(HWND*)lParam = hWnd;
            return FALSE;
        },
        (LPARAM)&hSearchWnd);

    return hSearchWnd;
}

mux::FrameworkElement FindChildByName(mux::FrameworkElement element,
                                      PCWSTR name) {
    int childrenCount = mux::Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < childrenCount; i++) {
        auto child = mux::Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<mux::FrameworkElement>();
        if (child && child.Name() == name) {
            return child;
        }
    }

    return nullptr;
}

// The palette is the panel, and the back plate is its only child, which has
// the same size constraints.
void ApplyStyleToElements(mux::FrameworkElement palette,
                          mux::FrameworkElement backPlate,
                          bool restore) {
    int width = restore ? 0 : g_settings.newSearchWidth;
    int height = restore ? 0 : g_settings.newSearchHeight;

    Wh_Log(L"Setting the new search size: %dx%d", width, height);

    if (width > 0) {
        if (!g_originalPaletteWidth) {
            g_originalPaletteWidth.emplace();
            SaveWidth(palette, *g_originalPaletteWidth);
            g_originalBackPlateWidth.emplace();
            SaveWidth(backPlate, *g_originalBackPlateWidth);
        }

        for (auto element : {palette, backPlate}) {
            element.Width(width);
            element.MinWidth(width);
            element.MaxWidth(width);
        }
    } else if (g_originalPaletteWidth) {
        RestoreWidth(palette, *g_originalPaletteWidth);
        RestoreWidth(backPlate, *g_originalBackPlateWidth);
        g_originalPaletteWidth.reset();
        g_originalBackPlateWidth.reset();
    }

    if (height > 0) {
        if (!g_originalPaletteHeight) {
            g_originalPaletteHeight.emplace();
            SaveHeight(palette, *g_originalPaletteHeight);
            g_originalBackPlateHeight.emplace();
            SaveHeight(backPlate, *g_originalBackPlateHeight);
        }

        for (auto element : {palette, backPlate}) {
            element.Height(height);
            element.MinHeight(height);
            element.MaxHeight(height);
        }
    } else if (g_originalPaletteHeight) {
        RestoreHeight(palette, *g_originalPaletteHeight);
        RestoreHeight(backPlate, *g_originalBackPlateHeight);
        g_originalPaletteHeight.reset();
        g_originalBackPlateHeight.reset();
    }
}

void ApplyStyle(bool restore = false) {
    auto palette = g_paletteWeakRef.get();
    auto backPlate = g_backPlateWeakRef.get();
    if (!palette || !backPlate) {
        return;
    }

    g_inApplyStyle = true;

    try {
        ApplyStyleToElements(palette, backPlate, restore);
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        Wh_Log(L"Error %08X", hr);
    }

    g_inApplyStyle = false;
}

void UninitElements() {
    auto palette = g_paletteWeakRef.get();
    if (palette && g_maxHeightPropertyChangedToken) {
        palette.UnregisterPropertyChangedCallback(
            mux::FrameworkElement::MaxHeightProperty(),
            g_maxHeightPropertyChangedToken);
    }

    g_maxHeightPropertyChangedToken = 0;
}

// There's no API to get the XAML content of a window, so it's found from the
// search box, which gets the focus when the search opens.
void OnFocusChanged(mux::DependencyObject const& newFocusedElement) {
    if (g_paletteWeakRef.get()) {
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

    mux::FrameworkElement palette = nullptr;
    mux::FrameworkElement backPlate = nullptr;
    if (auto rootGrid = FindChildByName(content, L"RootGrid")) {
        if (auto clippingAnchor =
                FindChildByName(rootGrid, L"ClippingAnchor")) {
            palette =
                FindChildByName(clippingAnchor, L"PaletteComposerInstance");
            if (palette) {
                backPlate = FindChildByName(palette, L"BackPlate");
            }
        }
    }

    if (!backPlate) {
        Wh_Log(L"Failed to find the new search panel");
        return;
    }

    Wh_Log(L"Found the new search panel");

    UninitElements();

    g_paletteWeakRef = palette;
    g_backPlateWeakRef = backPlate;
    g_originalPaletteWidth.reset();
    g_originalBackPlateWidth.reset();
    g_originalPaletteHeight.reset();
    g_originalBackPlateHeight.reset();

    // The search sets the panel's maximum height when it opens. Keep the new
    // value for restoring, and override it.
    g_maxHeightPropertyChangedToken = palette.RegisterPropertyChangedCallback(
        mux::FrameworkElement::MaxHeightProperty(),
        [](mux::DependencyObject const& sender,
           mux::DependencyProperty const& property) {
            if (g_inApplyStyle || !g_originalPaletteHeight) {
                return;
            }

            double maxHeight = sender.as<mux::FrameworkElement>().MaxHeight();
            Wh_Log(L"Panel MaxHeight changed to %f", maxHeight);
            g_originalPaletteHeight->maxHeight =
                std::isinf(maxHeight) ? std::nullopt : std::optional(maxHeight);
            ApplyStyle();
        });

    ApplyStyle();
}

// Returns false for a window other than the tracked one, which is ignored.
bool TrackSearchWindow(HWND hWnd) {
    HWND searchWnd = g_searchWnd;
    if (hWnd == searchWnd) {
        return true;
    }

    if (searchWnd && IsWindow(searchWnd)) {
        Wh_Log(L"Ignoring another search window %08X", (DWORD)(ULONG_PTR)hWnd);
        return false;
    }

    // A window destroyed with DestroyWindow is untracked in its hook, so the
    // previous window, if any, is gone with its thread, handlers and content.
    g_paletteWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
    g_searchWnd = hWnd;

    // The search box gets the focus before the window is shown. GettingFocus
    // reports it right away, if the handlers are registered by then. GotFocus
    // reports it after the first frame is rendered, which covers handlers
    // registered as the window is shown.
    g_gettingFocusToken = mux::Input::FocusManager::GettingFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::GettingFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        });

    g_gotFocusToken = mux::Input::FocusManager::GotFocus(
        [](winrt::Windows::Foundation::IInspectable const&,
           mux::Input::FocusManagerGotFocusEventArgs const& args) {
            try {
                OnFocusChanged(args.NewFocusedElement());
            } catch (...) {
                HRESULT hr = winrt::to_hresult();
                Wh_Log(L"Error %08X", hr);
            }
        });

    return true;
}

void Uninit() {
    if (g_gettingFocusToken) {
        mux::Input::FocusManager::GettingFocus(g_gettingFocusToken);
        g_gettingFocusToken = {};
    }

    if (g_gotFocusToken) {
        mux::Input::FocusManager::GotFocus(g_gotFocusToken);
        g_gotFocusToken = {};
    }

    UninitElements();
    ApplyStyle(/*restore=*/true);

    g_paletteWeakRef = nullptr;
    g_backPlateWeakRef = nullptr;
}

using ShowWindow_t = decltype(&ShowWindow);
ShowWindow_t ShowWindow_Original;
BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    // The window is positioned on the monitor before it's shown, and its XAML
    // content can be adjusted before it's rendered.
    if (!g_unloading && nCmdShow != SW_HIDE && IsSearchWindow(hWnd) &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        Wh_Log(L"Showing the new search window %08X", (DWORD)(ULONG_PTR)hWnd);
        try {
            if (TrackSearchWindow(hWnd)) {
                ApplyStyle();

                // Wh_ModBeforeUninit might have run meanwhile and missed this
                // window.
                if (g_unloading) {
                    Uninit();
                }
            }
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    return ShowWindow_Original(hWnd, nCmdShow);
}

using DestroyWindow_t = decltype(&DestroyWindow);
DestroyWindow_t DestroyWindow_Original;
BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    // The handlers are registered on the window's thread, which might outlive
    // the window.
    if (hWnd && hWnd == g_searchWnd &&
        GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
        Wh_Log(L"Destroying the new search window %08X",
               (DWORD)(ULONG_PTR)hWnd);
        try {
            Uninit();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }

        g_searchWnd = nullptr;
    }

    return DestroyWindow_Original(hWnd);
}

}  // namespace NewSearchUI

void LoadSettings() {
    g_settings.width = Wh_GetIntSetting(L"width");
    g_settings.height = Wh_GetIntSetting(L"height");
    g_settings.searchWidth = Wh_GetIntSetting(L"searchWidth");
    g_settings.searchHeight = Wh_GetIntSetting(L"searchHeight");
    g_settings.newSearchWidth = Wh_GetIntSetting(L"newSearchWidth");
    g_settings.newSearchHeight = Wh_GetIntSetting(L"newSearchHeight");
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    g_target = Target::StartMenu;

    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;

        default:
            if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
                moduleFileName++;
                if (_wcsicmp(moduleFileName, L"explorer.exe") == 0) {
                    g_target = Target::Explorer;
                } else if (_wcsicmp(moduleFileName, L"ShellHost.exe") == 0) {
                    g_target = Target::ShellHost;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }

    if (g_target == Target::StartMenu) {
        HMODULE winrtModule =
            GetModuleHandle(L"api-ms-win-core-winrt-l1-1-0.dll");
        auto pRoGetActivationFactory =
            (decltype(&RoGetActivationFactory))GetProcAddress(
                winrtModule, "RoGetActivationFactory");
        WindhawkUtils::SetFunctionHook(
            pRoGetActivationFactory, StartMenuUI::RoGetActivationFactory_Hook,
            &StartMenuUI::RoGetActivationFactory_Original);
    } else if (g_target == Target::Explorer) {
        if (!ExplorerUI::HookTwinuiPcshellSymbols()) {
            return FALSE;
        }
    } else if (g_target == Target::ShellHost) {
        if (!NewSearchUI::IsCustomized()) {
            Wh_Log(L"No need to be loaded due to settings");
            return FALSE;
        }

        WindhawkUtils::SetFunctionHook(ShowWindow, NewSearchUI::ShowWindow_Hook,
                                       &NewSearchUI::ShowWindow_Original);
        WindhawkUtils::SetFunctionHook(DestroyWindow,
                                       NewSearchUI::DestroyWindow_Hook,
                                       &NewSearchUI::DestroyWindow_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_target == Target::StartMenu) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Initializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Init(); }, nullptr);
        }
    } else if (g_target == Target::ShellHost) {
        // If ShellHost is already running, the search window exists and can be
        // tracked before it's shown.
        HWND hSearchWnd = NewSearchUI::FindSearchWindow();
        if (hSearchWnd) {
            Wh_Log(L"Initializing - Found search window");
            RunFromWindowThread(
                hSearchWnd,
                [](PVOID param) {
                    try {
                        NewSearchUI::TrackSearchWindow((HWND)param);
                    } catch (...) {
                        HRESULT hr = winrt::to_hresult();
                        Wh_Log(L"Error %08X", hr);
                    }
                },
                hSearchWnd);
        }
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    if (g_target == Target::StartMenu) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Uninitializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Uninit(); }, nullptr);
        }
    } else if (g_target == Target::ShellHost) {
        HWND hSearchWnd = NewSearchUI::g_searchWnd;
        if (hSearchWnd) {
            RunFromWindowThread(
                hSearchWnd, [](PVOID) { NewSearchUI::Uninit(); }, nullptr);
        }
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L">");

    LoadSettings();

    if (g_target == Target::StartMenu) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Applying settings - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::SettingsChanged(); },
                nullptr);
        }
    } else if (g_target == Target::ShellHost) {
        if (!NewSearchUI::IsCustomized()) {
            Wh_Log(L"No need to be loaded due to settings");
            return FALSE;
        }

        HWND hSearchWnd = NewSearchUI::g_searchWnd;
        if (hSearchWnd) {
            RunFromWindowThread(
                hSearchWnd, [](PVOID) { NewSearchUI::ApplyStyle(); }, nullptr);
        }
    }

    return TRUE;
}

// ==WindhawkMod==
// @id              wifi-ethernet
// @name            Show Ethernet icon for Wi-Fi
// @description     Replaces the Wi-Fi signal bars with the Ethernet icon on the primary Windows 11 taskbar.
// @version         1.6
// @author          whoiserick
// @github          https://github.com/whoiserick
// @twitter         https://x.com/6hrn2_4fjc9cvmw
// @license         GPL-3.0-only
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion
// ==/WindhawkMod==

// Source code is published under The GNU General Public License v3.0.
// Adapted from taskbar-tray-system-icon-tweaks 1.3.2 by m417z (GPL-3.0).
// https://github.com/m417z/my-windhawk-mods
// Changes by whoiserick (2026-12-20) replace the original tray styling
// with a reversible overlay for connected Wi-Fi states.

// ==WindhawkModReadme==
/*
# Show Ethernet icon for Wi-Fi

![Ethernet icon on the Windows 11 taskbar](https://raw.githubusercontent.com/whoiserick/windhawk-mods/wifi-ethernet-preview/wifi-ethernet.png)

Prefer the wired network icon? This mod shows the Windows Ethernet monitor
and cable in place of the Wi-Fi waves on the primary Windows 11 taskbar.

Taskbar tray system icon tweaks can hide the network icon. This mod keeps
the network control visible and follows its live connection state. A
Taskbar Styler selector such as `[Text=...]` matches once when the control
is styled. Here the original glyph stays bound to Windows and determines
when a separate Ethernet icon is visible, even if the same control is
reused for a different connection state.

All signal strengths use the same icon. To check signal strength, open
Quick Settings. The mod leaves airplane mode and offline glyphs alone.
If Windows draws a separate badge inside the Wi-Fi visual, the overlay
may hide it. Check Quick Settings for the current connection status.
The mod leaves your connection, network settings and system files unchanged.

Tested on Windows 11 26H2 (x64), build 26300.10253. The mod uses Explorer's
internal taskbar layout, which can change with Windows updates.

Taskbar access is adapted from [Taskbar tray system icon tweaks](https://windhawk.net/mods/taskbar-tray-system-icon-tweaks)
by m417z, under GPL-3.0-only.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <atomic>
#include <functional>
#include <list>
#include <optional>

#undef GetCurrentTime

#include <winrt/Windows.UI.Xaml.Data.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;
HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}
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

FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

void* CTaskBand_ITaskListWndSite_vftable;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
            return nullptr;
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
            return nullptr;
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) return nullptr;
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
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

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

using TextBlock = Controls::TextBlock;
using Grid = Controls::Grid;

std::atomic<bool> g_unloading = false;
std::atomic<bool> g_systemTrayModuleHooked = false;

bool IsWifi(winrt::hstring const& text) {
    if (text.size() != 1) {
        return false;
    }
    const auto glyph = text[0];
    return (glyph >= 0xEC3C && glyph <= 0xEC3F) ||
           (glyph >= 0xF8C3 && glyph <= 0xF8C6) ||
           (glyph >= 0xE872 && glyph <= 0xE874);
}

void BindStyle(TextBlock const& target, TextBlock const& source,
               DependencyProperty const& property, PCWSTR path) {
    Data::Binding binding;
    binding.Source(source);
    binding.Path(PropertyPath(path));
    binding.Mode(Data::BindingMode::OneWay);
    target.SetBinding(property, binding);
}

// All visual state is confined to the primary taskbar thread. The XAML
// tree owns the visuals. No strong UI references survive Explorer shutdown.
struct IconState {
    winrt::weak_ref<TextBlock> source;
    winrt::weak_ref<FrameworkElement> layer;
    winrt::weak_ref<TextBlock> overlay;
    int64_t callback;
    double originalOpacity;
    bool active = false;

    void Restore() {
        if (!active) {
            return;
        }
        if (auto content = layer.get()) {
            content.Opacity(originalOpacity);
        }
        if (auto monitor = overlay.get()) {
            auto parent = Media::VisualTreeHelper::GetParent(monitor);
            auto grid = parent ? parent.try_as<Grid>() : nullptr;
            uint32_t index;
            if (grid && grid.Children().IndexOf(monitor, index)) {
                grid.Children().RemoveAt(index);
            }
        }
        overlay = {};
        active = false;
    }

    void Update(TextBlock const& text) {
        if (!IsWifi(text.Text())) {
            Restore();
            return;
        }
        // A change in signal strength needs no layout or style changes.
        if (active) {
            return;
        }
        auto content = layer.get();
        if (!content) {
            return;
        }
        auto parent = Media::VisualTreeHelper::GetParent(content);
        auto grid = parent ? parent.try_as<Grid>() : nullptr;
        if (!grid) {
            return;
        }

        TextBlock monitor;
        monitor.Text(L"\uE839");
        monitor.HorizontalAlignment(HorizontalAlignment::Center);
        monitor.VerticalAlignment(VerticalAlignment::Center);
        monitor.IsHitTestVisible(false);
        Automation::AutomationProperties::SetAccessibilityView(
            monitor, Automation::Peers::AccessibilityView::Raw);
        Grid::SetColumn(monitor, Grid::GetColumn(content));
        Grid::SetRow(monitor, Grid::GetRow(content));
        BindStyle(monitor, text, TextBlock::ForegroundProperty(), L"Foreground");
        BindStyle(monitor, text, TextBlock::FontSizeProperty(), L"FontSize");
        BindStyle(monitor, text, TextBlock::FontFamilyProperty(), L"FontFamily");

        // The signal waves are drawn in multiple layers. Leave the original
        // text and its system binding intact, including its hit target.
        originalOpacity = content.Opacity();
        overlay = winrt::make_weak(monitor);
        grid.Children().Append(monitor);
        active = true;
        content.Opacity(0);
        Wh_Log(L"Ethernet overlay applied");
    }

    void Detach() {
        if (auto text = source.get()) {
            text.UnregisterPropertyChangedCallback(TextBlock::TextProperty(),
                                                   callback);
        }
        Restore();
    }
};

using LoadedRevoker = FrameworkElement::Loaded_revoker;
// Revoke handlers on the taskbar thread at unload. During process exit,
// XAML may already be gone when global destructors run.
[[clang::no_destroy]] std::optional<std::list<LoadedRevoker>> g_pending{
    std::in_place};
std::list<IconState> g_icons;

void WatchIcon(FrameworkElement const& icon) {
    auto child = FindChildByName(icon, L"ContainerGrid");
    if (!child || !(child = FindChildByName(child, L"ContentGrid"))) {
        return;
    }
    auto content = FindChildByClassName(child, L"SystemTray.TextIconContent");
    if (!content || !(child = FindChildByName(content, L"ContainerGrid")) ||
        !(child = FindChildByName(child, L"Base")) ||
        !(child = FindChildByName(child, L"InnerTextBlock"))) {
        return;
    }
    auto text = child.try_as<TextBlock>();
    if (!text) {
        return;
    }

    for (auto it = g_icons.begin(); it != g_icons.end();) {
        auto previous = it->source.get();
        if (previous == text) {
            return;
        }
        if (!previous || !previous.IsLoaded() || it->layer.get() == content) {
            it->Detach();
            it = g_icons.erase(it);
        } else {
            ++it;
        }
    }

    // Observe the base glyph even if this icon starts offline or empty.
    // The other control center glyphs never create an overlay.
    auto& state = g_icons.emplace_back();
    state.source = winrt::make_weak(text);
    state.layer = winrt::make_weak(content);
    state.callback = text.RegisterPropertyChangedCallback(
        TextBlock::TextProperty(), [&state](auto const& sender, auto const&) noexcept {
            if (!g_unloading) {
                try {
                    state.Update(sender.template as<TextBlock>());
                } catch (...) {
                    Wh_Log(L"Unable to update tray glyph");
                }
            }
        });
    state.Update(text);
}

void ScanExisting(FrameworkElement const& element, int depth = 0) {
    if (!element || depth > 16) {
        return;
    }
    if (element.Name() == L"SystemTrayIcon") {
        WatchIcon(element);
        return;
    }
    EnumChildElements(element, [depth](FrameworkElement child) {
        ScanExisting(child, depth + 1);
        return false;
    });
}

void OnTaskbarThread(void*) noexcept {
    try {
        if (g_unloading) {
            g_pending.reset();
            for (auto& icon : g_icons) {
                try {
                    icon.Detach();
                } catch (...) {
                    Wh_Log(L"Unable to detach tray glyph");
                }
            }
            g_icons.clear();
            return;
        }
        auto taskbar = FindCurrentProcessTaskbarWnd();
        auto root = GetTaskbarXamlRoot(taskbar);
        if (!root || !root.Content()) {
            return;
        }
        auto frame = FindSystemTrayFrame(root.Content().as<FrameworkElement>());
        if (frame) {
            auto grid = FindChildByName(frame, L"SystemTrayFrameGrid");
            if (grid) {
                ScanExisting(FindChildByName(grid, L"ControlCenterButton"));
            }
        }
    } catch (...) {
        Wh_Log(L"Taskbar unavailable");
    }
}

using IconView_IconView_t = void*(WINAPI*)(void*);
IconView_IconView_t IconView_IconView_Original;

void* WINAPI IconView_IconView_Hook(void* self) {
    void* result = IconView_IconView_Original(self);
    if (g_unloading) {
        return result;
    }
    auto taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar || GetWindowThreadProcessId(taskbar, nullptr) != GetCurrentThreadId()) {
        return result;
    }
    try {
        FrameworkElement icon = nullptr;
        ((IUnknown**)self)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                             winrt::put_abi(icon));
        if (!icon) {
            return result;
        }
        if (!g_pending) {
            return result;
        }
        auto entry = g_pending->emplace(g_pending->end());
        *entry = icon.Loaded(winrt::auto_revoke,
            [entry](auto const& sender, RoutedEventArgs const&) noexcept {
                try {
                    if (g_unloading || !g_pending) {
                        return;
                    }
                    g_pending->erase(entry);
                    auto view = sender.template as<FrameworkElement>();
                    if (view.Name() != L"SystemTrayIcon") {
                        return;
                    }
                    auto parent = Media::VisualTreeHelper::GetParent(view);
                    while (parent) {
                        auto element = parent.template try_as<FrameworkElement>();
                        if (element && element.Name() == L"ControlCenterButton") {
                            WatchIcon(view);
                            break;
                        }
                        parent = Media::VisualTreeHelper::GetParent(parent);
                    }
                } catch (...) {
                    Wh_Log(L"Unable to watch tray icon");
                }
            });
    } catch (...) {
        Wh_Log(L"Unable to observe icon creation");
    }
    return result;
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll or ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // hook Taskbar.View.dll at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_unloading && !g_systemTrayModuleHooked) {
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (auto taskbar = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(taskbar, OnTaskbarThread, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;
    if (auto taskbar = FindCurrentProcessTaskbarWnd()) {
        RunFromWindowThread(taskbar, OnTaskbarThread, nullptr);
    }
}

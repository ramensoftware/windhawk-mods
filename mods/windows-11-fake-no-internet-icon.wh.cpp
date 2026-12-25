// ==WindhawkMod==
// @id              windows-11-fake-no-internet-icon
// @name            Windows 11 Fake No Internet Icon
// @description     Shows the "no internet" globe in place of the Wi-Fi/network taskbar icon while the mod is enabled
// @version         1.0
// @author          ferdidisanti
// @github          https://github.com/ferdidisanti
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 11 Fake No Internet Icon

While this mod is enabled, the network icon in the Windows 11 taskbar is
replaced with the globe that Windows shows when there is no internet
connection. Disable the mod to get the real icon back.

![The network icon with the mod off and on](https://raw.githubusercontent.com/ferdidisanti/windhawk-mods/0753ae2ea6d0385892d52bdca601116117fccec9/images/windows-11-fake-no-internet-icon-before-after.png)

Only the icon changes. The connection, the tooltip and the quick settings panel
are not affected. The real connection state is not visible in the icon while the
mod is enabled. The Ethernet and airplane mode icons are replaced too.

Only Windows 11 is supported.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <activation.h>
#include <roapi.h>
#include <winstring.h>

#include <atomic>

// The taskbar gets the network icon from the WindowsUdk.UI.Shell.NetworkIcon
// class. Each time the PrimaryIconInfoChanged event is raised, the taskbar
// requests a new NetworkIconInfo object and shows the glyphs it holds. The mod
// replaces the glyphs when the object is created, and raises the event when the
// mod is loaded and unloaded to have the taskbar update the icon.

// NetworkOffline in Segoe Fluent Icons.
constexpr WCHAR kNoInternetGlyph[] = L"\uF384";

bool g_refreshAfterInit;
std::atomic<bool> g_iconReplaced;

// The strings are passed by value, which is a pointer to a copy that the
// constructor releases.
using NetworkIconInfo_NetworkIconInfo_t = void*(WINAPI*)(void* pThis,
                                                         HSTRING* background,
                                                         HSTRING* middle,
                                                         HSTRING* foreground,
                                                         HSTRING* altText,
                                                         HSTRING* toolTipText);
NetworkIconInfo_NetworkIconInfo_t NetworkIconInfo_NetworkIconInfo_Original;
void* WINAPI NetworkIconInfo_NetworkIconInfo_Hook(void* pThis,
                                                  HSTRING* background,
                                                  HSTRING* middle,
                                                  HSTRING* foreground,
                                                  HSTRING* altText,
                                                  HSTRING* toolTipText) {
    HSTRING glyph;
    if (SUCCEEDED(WindowsCreateString(
            kNoInternetGlyph, ARRAYSIZE(kNoInternetGlyph) - 1, &glyph))) {
        WindowsDeleteString(*background);
        *background = nullptr;
        WindowsDeleteString(*middle);
        *middle = glyph;
        WindowsDeleteString(*foreground);
        *foreground = nullptr;

        g_iconReplaced = true;
    }

    return NetworkIconInfo_NetworkIconInfo_Original(
        pThis, background, middle, foreground, altText, toolTipText);
}

void* NetworkIcon_vftable;

// Raises PrimaryIconInfoChanged. The function doesn't read its two parameters,
// which was verified in the disassembly of builds 22000, 22621, 26100, 26300 and
// 28000 (x64).
using NetworkIcon_HandleInternalNetworkIconEvent_t =
    void(WINAPI*)(void* pThis, bool, const void* iconData);
NetworkIcon_HandleInternalNetworkIconEvent_t
    NetworkIcon_HandleInternalNetworkIconEvent;

void RefreshNetworkIcon() {
    HRESULT hrInit = RoInitialize(RO_INIT_MULTITHREADED);

    constexpr WCHAR kClassName[] = L"WindowsUdk.UI.Shell.NetworkIcon";
    HSTRING_HEADER classNameHeader;
    HSTRING className;
    IActivationFactory* factory = nullptr;
    HRESULT hr =
        WindowsCreateStringReference(kClassName, ARRAYSIZE(kClassName) - 1,
                                     &classNameHeader, &className);
    if (SUCCEEDED(hr)) {
        hr = RoGetActivationFactory(className, IID_PPV_ARGS(&factory));
    }

    if (SUCCEEDED(hr)) {
        // The object begins with its own vtable and the reference count, which
        // are followed by the interfaces, IActivationFactory being the first.
        void** networkIcon = (void**)factory - 2;
        if (*networkIcon == NetworkIcon_vftable) {
            const void* iconData = nullptr;
            NetworkIcon_HandleInternalNetworkIconEvent(networkIcon, false,
                                                       &iconData);
        } else {
            Wh_Log(L"Unsupported NetworkIcon layout");
        }

        factory->Release();
    } else {
        Wh_Log(L"Getting NetworkIcon failed: %08X", hr);
    }

    if (SUCCEEDED(hrInit)) {
        RoUninitialize();
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    // If the module isn't loaded yet, the icon wasn't requested yet either.
    g_refreshAfterInit = !!GetModuleHandle(L"windowsudk.shellcommon.dll");

    HMODULE module = LoadLibraryEx(L"windowsudk.shellcommon.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load windowsudk.shellcommon.dll");
        return FALSE;
    }

    // windowsudk.shellcommon.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::WindowsUdk::UI::Shell::implementation::NetworkIconInfo::NetworkIconInfo(struct winrt::hstring,struct winrt::hstring,struct winrt::hstring,struct winrt::hstring,struct winrt::hstring))"},
            &NetworkIconInfo_NetworkIconInfo_Original,
            NetworkIconInfo_NetworkIconInfo_Hook,
        },
        {
            {LR"(const winrt::impl::heap_implements<struct winrt::WindowsUdk::UI::Shell::factory_implementation::NetworkIcon>::`vftable')"},
            &NetworkIcon_vftable,
        },
        {
            {LR"(private: void __cdecl winrt::WindowsUdk::UI::Shell::factory_implementation::NetworkIcon::HandleInternalNetworkIconEvent(bool,struct winrt::Windows::Internal::UI::NetworkUX::NetworkIcon::IconData const &))"},
            &NetworkIcon_HandleInternalNetworkIconEvent,
        },
    };

    return HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks));
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (g_refreshAfterInit) {
        RefreshNetworkIcon();
    }
}

// The hook is already removed at this point, so the taskbar gets the real icon.
void Wh_ModUninit() {
    Wh_Log(L">");

    // Explorer processes without a taskbar never request the icon.
    if (g_iconReplaced) {
        RefreshNetworkIcon();
    }
}

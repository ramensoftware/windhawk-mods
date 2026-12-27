// ==WindhawkMod==
// @id              file-operation-styler
// @name            File Operation Styler
// @description     Customize Windows 11 file operation dialogs with circular progress, themes and glass effects. Supports compatible Android and MTP transfers.
// @version         1.6.0
// @author          digART
// @github          https://github.com/digart11
// @license         GPL-3.0
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lgdiplus -lshlwapi -ladvapi32 -luxtheme -lruntimeobject -lole32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

# File Operation Styler

Customize copy, move, delete and recycle dialogs in Windows 11. Windows handles the file operations, conflicts and errors.

![File Operation Styler](https://raw.githubusercontent.com/digart11/File-Operation-Styler/master/images/file-operation-styler.png)

## What's new in 1.6.0

**New features**

- Styled transfers to and from Android and compatible MTP devices.
- Optional Windows accent color synchronization.
- Mica and Mica Alt background effects.

**Improvements**

- Better handling of long filenames and folder locations.
- Improved text readability and color customization.
- More reliable stacked transfers and conflict dialogs.
- Improved compatibility with older Windows 11 builds.

[Full changelog](https://github.com/digart11/File-Operation-Styler/blob/master/CHANGELOG.md)

## Interactive controls

Click the progress circle to pause or resume a supported operation. Expand **More details** to see the speed graph. Windows decides which transfers share a window. Stacked rows scroll when space runs out.

![Progress and transfer controls](https://raw.githubusercontent.com/digart11/File-Operation-Styler/master/images/file-operation-styler-controls.png)

[Compare the default and styled dialogs](https://github.com/digart11/File-Operation-Styler/blob/master/images/file-operation-styler-compare.png)

## Android and MTP

Copy files to or from a compatible device in Explorer. Portable transfers show progress and Cancel. Pause, speed and time estimates are unavailable in this view.

![Portable transfer with example names](https://raw.githubusercontent.com/digart11/File-Operation-Styler/master/images/file-operation-styler-portable.png)

## Appearance

Under **Customization**, enable **Follow Windows accent color** to match Windows. A manual **Colors > Accent** setting takes priority.

For **Frosted Glass**, choose Windows Acrylic, Custom Blur, Mica or Mica Alt. The Mica options are previews and require Windows backdrop support.

![File Operation Styler themes](https://raw.githubusercontent.com/digart11/File-Operation-Styler/master/images/file-operation-styler-themes-1.2.png)

## Compatibility

- Windows 11 x64. Support varies by Windows build and device. Some 23H2 and LTSC layouts may keep the native dialog.
- For compatible third-party file managers, add `OneCommander.exe` or `FPilot.exe` under **Advanced > Custom process inclusion list** and restart the app. Support is experimental.

[GitHub](https://github.com/digart11/File-Operation-Styler) · [Report an issue](https://github.com/digart11/File-Operation-Styler/issues) · [GPL-3.0](https://github.com/digart11/File-Operation-Styler/blob/master/LICENSE)

## Credits

Author — [digART](https://github.com/digart11)

Contributor — [steveji2021](https://github.com/steveji2021) · Mica, accent colors and path improvements

Acknowledgments — [Rooock-roll](https://github.com/Rooock-roll) · Windows 11 23H2 compatibility research

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showCurrentFileProgressBar: true
  $name: Show current-file progress bar
  $description: Show progress for the file currently being copied or moved.

- hideSmallControlButtons: false
  $name: Hide small control buttons
  $description: Hide the small Pause / Resume and Cancel controls in the upper-right corner. The progress circle and bottom Cancel button remain available.

- hideTitleBarPercentage: false
  $name: Hide title-bar percentage
  $description: Hide the normal progress percentage from the visible window title bar.


- customization:
  - enabled: false
    $name: Enable customization
    $description: Turn on themes and custom style settings.
  - preset: blueDark
    $name: Theme
    $description: Change color theme.
    $options:
    - blueDark: Blue Dark
    - graphite: Graphite
    - midnight: Midnight
    - warmDark: Warm Dark
    - light: Light
    - system: Windows / System
    - glass: Frosted Glass

  - followAccent: false
    $name: Follow Windows accent color
    $description: Use the Windows accent for progress, links and graphs. A color set under Colors > Accent takes priority.

  - glassEffect: acrylic
    $name: Frosted Glass style
    $description: Choose the glass effect used by the Frosted Glass theme.
    $options:
    - acrylic: Windows Acrylic
    - blur: Custom Blur
    - mica: Mica (preview)
    - micaAlt: Mica Alt (preview)
    #! $showIf: {preset: glass}

  - glassTint: "#000000"
    $name: Blur tint
    $description: Tint color used by Custom Blur.
    #! $format: colorRgb
    #! $showIf: {preset: glass, glassEffect: blur}

  - glassTintStrength: 0
    $name: Glass opacity
    $description: Higher values make Custom Blur less transparent while preserving the selected tint color.
    #! $showIf: {preset: glass, glassEffect: blur}

  - footerStyle: glass
    $name: Footer
    $description: Frosted Glass footer is available only when the Frosted Glass theme is selected.
    $options:
    - glass: Frosted Glass
    - solid: Solid
    #! $showIf: {preset: glass}
  - footerColorPreset: theme
    $name: Solid footer color preset
    $description: Used when Frosted Glass is selected with a Solid footer.
    $options:
    - theme: Theme default
    - blueDark: Blue Dark
    - graphite: Graphite
    - midnight: Midnight
    - warmDark: Warm Dark
    - light: Light
    - system: Windows / System
    - custom: Custom
    #! $showIf: {preset: glass, footerStyle: solid}
  - footerColor: ""
    #! $format: colorRgb
    $name: Solid footer custom color
    $description: Used only when Solid footer color preset is Custom. Enter a hex color such as #1C3346.
    #! $showIf: {preset: glass, footerStyle: solid, footerColorPreset: custom}
  - colors:
    - backgroundOverride: ""
      #! $format: colorRgb
      $name: Background
    - accentOverride: ""
      #! $format: colorRgb
      $name: Accent
      $description: Circle, progress bar, graph, and links.
    - primaryTextOverride: ""
      #! $format: colorRgb
      $name: Main text
      $description: Large numbers and values.
    - secondaryTextOverride: ""
      #! $format: colorRgb
      $name: Secondary text
      $description: Labels and smaller text.
    - inactiveOverride: ""
      #! $format: colorRgb
      $name: Track / inactive
      $description: Circle track and progress track.
    $name: Colors
    $description: "Leave blank to use the theme color. Enter a hex color such as #2D8BE0."
  - style:
    - circleThickness: 7
      $name: Circle thickness
    - progressThickness: 8
      $name: Progress bar thickness
    - innerCircleBorder:
      - style: "off"
        $name: Border style
        $options:
        - "off": "Off"
        - solid: Solid
        - dashed: Dashed
        - animatedDashed: Animated dashed
      - segments: 5
        $name: Number of segments
        $description: Dashed styles only (1–8).
        #! $min: 1
        #! $max: 8
        #! $showIf: {style: [dashed, animatedDashed]}
      - gap: 14
        $name: Gap between segments
        $description: Dashed styles only (0–30 DIP).
        #! $min: 0
        #! $max: 30
        #! $showIf: {style: [dashed, animatedDashed]}
      - spacing: 6
        $name: Distance from main ring
        $description: Space between the edges of the rings (1–15 DIP).
        #! $min: 1
        #! $max: 15
        #! $hideIf: {style: "off"}
      - rotationPeriod: 12
        $name: Rotation period
        $description: Animated dashed only (2–30 seconds per revolution).
        #! $min: 2
        #! $max: 30
        #! $showIf: {style: animatedDashed}
      - thickness: 2
        $name: Border thickness
        $description: Thickness in DIP (1–5).
        #! $min: 1
        #! $max: 5
        #! $hideIf: {style: "off"}
      - opacity: 70
        $name: Border opacity
        $description: Accent opacity (10–100%).
        #! $min: 10
        #! $max: 100
        #! $hideIf: {style: "off"}
      $name: Inner circle border
    $name: Progress style
  - text:
    - fontPreset: default
      $name: Font
      $description: Choose one font for the whole window.
      $options:
      - default: Windows default
      - segoeUI: Segoe UI
      - segoeUIVariable: Segoe UI Variable
      - arial: Arial
      - calibri: Calibri
      - tahoma: Tahoma
      - verdana: Verdana
      - trebuchetMS: Trebuchet MS
      - georgia: Georgia
      - timesNewRoman: Times New Roman
      - consolas: Consolas
    - customFont: ""
      $name: Custom font
      $description: Optional. Enter an installed font name here to use it instead of the selection above.
    - bodySize: 11
      $name: Details text size
      $description: Source and destination, items, speed, time, Complete, and footer text.
    - summarySize: 23
      $name: Summary text size
      $description: The large transferred / total line, for example 1.2 GB / 4.0 GB.
    - percentSize: 26
      $name: Circle percentage size
      $description: The percentage number inside the progress circle.
    $name: Text
  $name: Customization
*/
// ==/WindhawkModSettings==

// 0.12 architecture: Explorer remains the operation engine and native
// fallback, while normal-operation visuals are rendered in DPI-aware child
// windows owned by this mod. Native DirectUI controls stay alive underneath.

#include <windhawk_utils.h>

#include <commctrl.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <psapi.h>
#include <shlwapi.h>
#include <windows.h>

#include <uxtheme.h>
#include <shobjidl.h>
#include <shlobj.h>
#include <memory>
#include <utility>
#include <roapi.h>
#include <winstring.h>
#include <windows.ui.viewmanagement.h>
#include <wrl/client.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <condition_variable>
#include <cstring>
#include <cwchar>
#include <limits>
#include <mutex>
#include <string>
#include <vector>

struct COperationDataProvider;
struct COperationStatusTile;
struct COperationStatusTileRateCalculator;
struct OperationTileElement;

namespace DirectUI
{
    struct DUIXmlParser;
    struct Element;
    struct IClassInfo;
    struct PropertyInfo;
    struct Value;
} // namespace DirectUI

namespace
{
    // Keep the existing call sites, but bind all four helpers to the SAME v6
    // module. decltype is unevaluated and adds no COMCTL32 import references.
    decltype(&::SetWindowSubclass) SetWindowSubclass = nullptr;
    decltype(&::GetWindowSubclass) GetWindowSubclass = nullptr;
    decltype(&::RemoveWindowSubclass) RemoveWindowSubclass = nullptr;
    decltype(&::DefSubclassProc) DefSubclassProc = nullptr;
    HMODULE g_commonControlsV6Module = nullptr;

    // Called only before hooks/UI initialization, or after all subclasses and
    // callbacks have been drained by the existing owning-thread teardown.
    void ShutdownCommonControlsSubclassApi()
    {
        SetWindowSubclass = nullptr;
        GetWindowSubclass = nullptr;
        RemoveWindowSubclass = nullptr;
        DefSubclassProc = nullptr;
        if (g_commonControlsV6Module)
        {
            FreeLibrary(g_commonControlsV6Module);
            g_commonControlsV6Module = nullptr;
        }
    }

    bool InitializeCommonControlsSubclassApi()
    {
        if (g_commonControlsV6Module)
            return true;

        wchar_t shellPath[MAX_PATH]{};
        UINT length = GetSystemDirectoryW(shellPath, ARRAYSIZE(shellPath));
        constexpr wchar_t shellName[] = L"\\shell32.dll";
        if (!length || length + ARRAYSIZE(shellName) > ARRAYSIZE(shellPath))
        {
            Wh_Log(L"Subclass setup failed: system-directory path unavailable");
            return false;
        }
        lstrcatW(shellPath, shellName);

        // Windows Shell's isolation manifest declares Common Controls v6.
        // Resource 124 is a Windows implementation detail: if it disappears
        // or stops selecting v6, fail closed rather than falling back to v5.
        // No host manifest, process default, or window-creation context changes.
        ACTCTXW contextInfo{};
        contextInfo.cbSize = sizeof(contextInfo);
        contextInfo.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID;
        contextInfo.lpSource = shellPath;
        contextInfo.lpResourceName = MAKEINTRESOURCEW(124);
        HANDLE context = CreateActCtxW(&contextInfo);
        if (context == INVALID_HANDLE_VALUE)
        {
            Wh_Log(L"Subclass setup failed: CreateActCtxW error=%lu", GetLastError());
            return false;
        }

        ULONG_PTR cookie = 0;
        if (!ActivateActCtx(context, &cookie))
        {
            Wh_Log(L"Subclass setup failed: ActivateActCtx error=%lu", GetLastError());
            ReleaseActCtx(context);
            return false;
        }

        // SxS redirection under this context selects v6 even in a v5-only
        // host. The search flag prevents a working-directory DLL fallback.
        HMODULE module = LoadLibraryExW(
            L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        DWORD loadError = module ? ERROR_SUCCESS : GetLastError();
        BOOL deactivated = DeactivateActCtx(0, cookie);
        DWORD deactivateError = deactivated ? ERROR_SUCCESS : GetLastError();
        ReleaseActCtx(context);
        if (!module || !deactivated)
        {
            Wh_Log(L"Subclass setup failed: load error=%lu deactivate error=%lu",
                   loadError, deactivateError);
            if (module)
                FreeLibrary(module);
            return false;
        }

        auto versionFn = reinterpret_cast<HRESULT(CALLBACK *)(DLLVERSIONINFO *)>(
            GetProcAddress(module, "DllGetVersion"));
        DLLVERSIONINFO version{};
        version.cbSize = sizeof(version);
        auto set = reinterpret_cast<decltype(SetWindowSubclass)>(
            GetProcAddress(module, "SetWindowSubclass"));
        auto get = reinterpret_cast<decltype(GetWindowSubclass)>(
            GetProcAddress(module, "GetWindowSubclass"));
        auto remove = reinterpret_cast<decltype(RemoveWindowSubclass)>(
            GetProcAddress(module, "RemoveWindowSubclass"));
        auto def = reinterpret_cast<decltype(DefSubclassProc)>(
            GetProcAddress(module, "DefSubclassProc"));
        if (!versionFn || FAILED(versionFn(&version)) ||
            version.dwMajorVersion != 6 || !set || !get || !remove || !def)
        {
            Wh_Log(L"Subclass setup failed: required v6 exports unavailable "
                   L"version=%lu.%lu", version.dwMajorVersion, version.dwMinorVersion);
            FreeLibrary(module);
            return false;
        }

        // Publish only the complete API. The explicit LoadLibrary reference
        // outlives the temporary context and every installed subclass, through
        // Wh_ModBeforeUninit and ShutdownProgressCircleUi in Wh_ModUninit.
        SetWindowSubclass = set;
        GetWindowSubclass = get;
        RemoveWindowSubclass = remove;
        DefSubclassProc = def;
        g_commonControlsV6Module = module;
        Wh_Log(L"Subclass API initialized: Common Controls %lu.%lu build=%lu",
               version.dwMajorVersion, version.dwMinorVersion, version.dwBuildNumber);
        return true;
    }

    HMODULE g_ownedOle32Module = nullptr;

    void FreeShellMemory(void *memory)
    {
        if (!memory)
            return;

        using CoTaskMemFree_t = void(WINAPI *)(LPVOID);

        static CoTaskMemFree_t freeFn = []() -> CoTaskMemFree_t
        {
            HMODULE ole32 = GetModuleHandleW(L"ole32.dll");
            if (!ole32)
            {
                ole32 = LoadLibraryExW(
                    L"ole32.dll",
                    nullptr,
                    LOAD_LIBRARY_SEARCH_SYSTEM32);

                if (ole32)
                {
                    g_ownedOle32Module = ole32;
                }
            }

            return ole32
                       ? reinterpret_cast<CoTaskMemFree_t>(
                             GetProcAddress(ole32, "CoTaskMemFree"))
                       : nullptr;
        }();

        if (freeFn)
            freeFn(memory);
    }

    void ShutdownShellMemoryApi()
    {
        if (g_ownedOle32Module)
        {
            FreeLibrary(g_ownedOle32Module);
            g_ownedOle32Module = nullptr;
        }
    }

    static_assert(sizeof(void *) == 8);
    static_assert(sizeof(unsigned long) == sizeof(ULONG));
    static_assert(sizeof(ATOM) == sizeof(unsigned short));

    struct SkinState
    {
        bool active;
        bool collecting;
        DirectUI::Element *operationTileRoot;
        DirectUI::Element *tileHeaderRoot;
    };

    thread_local SkinState g_skinState{};
    std::atomic<bool> g_unloading{};
    std::mutex g_presentationActivationMutex;
    std::condition_variable g_presentationActivationCondition;
    unsigned int g_presentationActivations{};
    std::atomic<unsigned long long> g_skinEventSequence{};
    std::atomic<unsigned long long> g_displayTransitionSequence{};

    class ScopedPresentationActivation
    {
    public:
        ScopedPresentationActivation()
        {
            std::lock_guard<std::mutex> lock(g_presentationActivationMutex);
            if (!g_unloading.load(std::memory_order_acquire))
            {
                ++g_presentationActivations;
                active_ = true;
            }
        }

        ~ScopedPresentationActivation()
        {
            if (!active_)
            {
                return;
            }

            std::lock_guard<std::mutex> lock(g_presentationActivationMutex);
            if (--g_presentationActivations == 0)
            {
                g_presentationActivationCondition.notify_all();
            }
        }

        ScopedPresentationActivation(
            ScopedPresentationActivation const &) = delete;
        ScopedPresentationActivation &operator=(
            ScopedPresentationActivation const &) = delete;

    private:
        bool active_ = false;
    };

    void ClearSkinState()
    {
        ZeroMemory(&g_skinState, sizeof(g_skinState));
    }

    class ScopedTileSkin
    {
    public:
        ScopedTileSkin()
        {
            auto &state = g_skinState;
            if (state.active)
            {
                nestedCall_ = true;
                previousCollecting_ = state.collecting;
                state.collecting = false;
                return;
            }

            ClearSkinState();
            state.active = true;
            state.collecting = true;
            ownsSkin_ = true;
        }

        ~ScopedTileSkin()
        {
            if (ownsSkin_)
            {
                ClearSkinState();
            }
            else if (nestedCall_)
            {
                g_skinState.collecting = previousCollecting_;
            }
        }

        ScopedTileSkin(ScopedTileSkin const &) = delete;
        ScopedTileSkin &operator=(ScopedTileSkin const &) = delete;

        bool OwnsSkin() const
        {
            return ownsSkin_;
        }

    private:
        bool ownsSkin_ = false;
        bool nestedCall_ = false;
        bool previousCollecting_ = false;
    };

    // Exact verified x64 member-function ABI for the dui70.dll export:
    // ?CreateElement@DUIXmlParser@DirectUI@@QEAAJPEBGPEAVElement@2@1PEAKPEAPEAV32@@Z
    // The raw detour receives the implicit DUIXmlParser "this" pointer first.
    using DUIXmlParser_CreateElement_t = HRESULT(__cdecl *)(
        DirectUI::DUIXmlParser *parser,
        PCWSTR resourceName,
        DirectUI::Element *parent,
        DirectUI::Element *insertBefore,
        ULONG *deferCookie,
        DirectUI::Element **createdElement);
    DUIXmlParser_CreateElement_t DUIXmlParser_CreateElement_Original;

    HRESULT __cdecl DUIXmlParser_CreateElement_Hook(
        DirectUI::DUIXmlParser *parser,
        PCWSTR resourceName,
        DirectUI::Element *parent,
        DirectUI::Element *insertBefore,
        ULONG *deferCookie,
        DirectUI::Element **createdElement)
    {
        auto &state = g_skinState;
        if (g_unloading.load(std::memory_order_acquire) ||
            !state.active || !state.collecting)
        {
            return DUIXmlParser_CreateElement_Original(
                parser, resourceName, parent, insertBefore, deferCookie,
                createdElement);
        }

        bool isOperationTile = false;
        bool isTileHeader = false;
        if (resourceName && !IS_INTRESOURCE(resourceName))
        {
            isOperationTile = lstrcmpW(resourceName, L"idOperationTile") == 0;
            isTileHeader = lstrcmpW(resourceName, L"idTileHeader") == 0;
        }

        HRESULT result = DUIXmlParser_CreateElement_Original(
            parser, resourceName, parent, insertBefore, deferCookie,
            createdElement);

        if (SUCCEEDED(result) && createdElement && *createdElement)
        {
            if (isOperationTile)
            {
                state.operationTileRoot = *createdElement;
            }
            else if (isTileHeader)
            {
                state.tileHeaderRoot = *createdElement;
            }
        }

        return result;
    }

    // Verified DUI70!StrToID ABI. The returned atom is used only for the immediate
    // lookup and is never retained or hard-coded.
    using StrToID_t = ATOM(WINAPI *)(PCWSTR resourceName);
    StrToID_t StrToID_Original;

    // Exact verified x64 member-function ABI for:
    // ?FindDescendent@Element@DirectUI@@QEAAPEAV12@G@Z
    // The raw call includes the implicit DirectUI::Element "this" pointer first.
    using Element_FindDescendent_t = DirectUI::Element *(__cdecl *)(DirectUI::Element * thisPtr,
                                                                    unsigned short id);
    Element_FindDescendent_t Element_FindDescendent_Original;

    // Verified dui70.dll export:
    // ?GetParent@Element@DirectUI@@QEAAPEAV12@XZ
    using Element_GetParent_t = DirectUI::Element *(__cdecl *)(DirectUI::Element * thisPtr);
    Element_GetParent_t Element_GetParent_Original;

    using Value_Release_t = void(__cdecl *)(DirectUI::Value *thisPtr);
    Value_Release_t Value_Release_Original;

    // Verified dui70.dll export on the Windows 11 24H2 diagnostic target:
    // ?GetVisible@Element@DirectUI@@QEAA_NXZ
    using Element_GetVisible_t = bool(__cdecl *)(
        DirectUI::Element *thisPtr);
    Element_GetVisible_t Element_GetVisible_Original;

    // Visibility is the only native visual property changed in normal mode:
    // duplicate native content is hidden without changing its geometry, font,
    // colors, or ownership, and is restored for fallback/unload.
    using Element_SetVisible_t = HRESULT(__cdecl *)(
        DirectUI::Element *thisPtr,
        bool visible);
    Element_SetVisible_t Element_SetVisible_Original;

    // Optional read-only bridge. DirectUI text is copied immediately and is
    // never retained. The getter is optional so an export difference causes a
    // generic description, not an explorer.exe initialization failure.
    using Element_GetContentString_t = PCWSTR(__cdecl *)(
        DirectUI::Element *thisPtr,
        DirectUI::Value **valueToken);
    Element_GetContentString_t Element_GetContentString_Optional;

    // Exact build-matched x64 ABIs from shell32.pdb and DUI70 exports. The
    // OnPropertyChanged disassembly reads the second Value* with Value::GetInt,
    // then sends that integer to the native progress HWND with PBM_SETPOS.
    using OperationTileElement_ProgressPositionProp_t =
        DirectUI::PropertyInfo const *(__cdecl *)();
    OperationTileElement_ProgressPositionProp_t
        OperationTileElement_ProgressPositionProp_Original;

    using OperationTileElement_GetProgressHWND_t = HWND(__cdecl *)(
        OperationTileElement *thisPtr);
    OperationTileElement_GetProgressHWND_t
        OperationTileElement_GetProgressHWND_Original;

    using OperationTileElement_OnPropertyChanged_t = void(__cdecl *)(
        OperationTileElement *thisPtr,
        DirectUI::PropertyInfo const *property,
        int propertyIndex,
        DirectUI::Value *oldValue,
        DirectUI::Value *newValue);
    OperationTileElement_OnPropertyChanged_t
        OperationTileElement_OnPropertyChanged_Original;

    using OperationTileElement_Destructor_t = void(__cdecl *)(
        OperationTileElement *thisPtr);
    OperationTileElement_Destructor_t OperationTileElement_Destructor_Original;

    using OperationTileElement_DeletingDestructor_t = void *(__cdecl *)(
        OperationTileElement *thisPtr, unsigned int flags);
    OperationTileElement_DeletingDestructor_t
        OperationTileElement_DeletingDestructor_Original;

    using COperationStatusTile_UpdateRemainingItemsAndSize_t =
        HRESULT(__cdecl *)(COperationStatusTile *thisPtr,
                           unsigned long long completedItems,
                           unsigned long long totalItems,
                           unsigned long long completedBytes,
                           unsigned long long totalBytes);
    COperationStatusTile_UpdateRemainingItemsAndSize_t
        COperationStatusTile_UpdateRemainingItemsAndSize_Original;

    using COperationDataProvider_WriteCurrentItem_t = HRESULT(__cdecl *)(
        COperationDataProvider *thisPtr,
        IShellItem *currentItem);
    COperationDataProvider_WriteCurrentItem_t
        COperationDataProvider_WriteCurrentItem_Original;

    using COperationDataProvider_WriteProgressValues_t = HRESULT(__cdecl *)(
        COperationDataProvider *thisPtr,
        unsigned long long value0,
        unsigned long long value1,
        unsigned long long value2,
        unsigned long long value3,
        unsigned long long value4,
        unsigned long long value5);
    COperationDataProvider_WriteProgressValues_t
        COperationDataProvider_WriteProgressValues_Original;

    using COperationStatusTile_RefreshDisplayProgress_t = void(__cdecl *)(
        COperationStatusTile *thisPtr,
        unsigned long long value0,
        unsigned long long value1);
    COperationStatusTile_RefreshDisplayProgress_t
        COperationStatusTile_RefreshDisplayProgress_Original;

    using COperationStatusTile_UpdateSummary_t = HRESULT(__cdecl *)(
        COperationStatusTile *thisPtr,
        PCWSTR summary);
    COperationStatusTile_UpdateSummary_t COperationStatusTile_UpdateSummary_Original;

    using COperationStatusTile_SetTileDisplayMode_t = HRESULT(__cdecl *)(
        COperationStatusTile *thisPtr,
        bool expanded);
    COperationStatusTile_SetTileDisplayMode_t
        COperationStatusTile_SetTileDisplayMode_Original;

    using COperationStatusTileRateCalculator_CalculateRate_t = double(__cdecl *)(
        COperationStatusTileRateCalculator *thisPtr,
        unsigned long long value1,
        unsigned long long value2,
        unsigned long long value3,
        unsigned long long value4,
        unsigned long long value5,
        unsigned long long value6,
        unsigned long long value7,
        double *secondaryRate);
    COperationStatusTileRateCalculator_CalculateRate_t
        COperationStatusTileRateCalculator_CalculateRate_Original;

    // Windows 11 24H2 shell32.dll 10.0.26100.8972, PDB
    // 4907816C-76AB-D628-8BBE-01D3E8033EE9 age 1:
    // - COperationStatusTile's constructor writes the
    //   IOperationStatusTilePriv vftable at complete-object offset 0x18.
    // - SetTileDisplayMode is at RVA 0x3943A0. Its entry is a full method
    //   body, not an adjustor thunk, and it explicitly computes the complete
    //   object with LEA reg,[this-18h] before internal tile calls.
    constexpr ULONG_PTR kSetTileDisplayModeThisAdjustment = 0x18;

    struct TransferSummaryState
    {
        COperationStatusTile *owner;
        OperationTileElement *tile;
        DirectUI::Element *operationTileRoot;
        DirectUI::Element *tileHeaderRoot;
        unsigned long long completedBytes;
        unsigned long long totalBytes;
        bool bytesValid;
        unsigned long long currentFileSize = 0;
        unsigned long long currentFileStartBytes = 0;
        unsigned long long currentFileCompletedBytes = 0;
        int currentFilePercent = 0;
        bool currentFileProgressValid = false;
        bool displayModeKnown;
        bool expanded;
        double nativeDisplayRate = 0.0;
        bool nativeDisplayRateValid = false;
        unsigned long long completedItems = 0;
        unsigned long long totalItems = 0;
        bool itemsValid = false;
        bool deleteLikeKnown = false;
        bool deleteLike = false;
        bool initialWaitLogged = false;
        bool preferMeasuredRate = false;
        double measuredDisplayRate = 0.0;
        bool measuredDisplayRateValid = false;
        ULONGLONG measuredSampleTick = 0;
        unsigned long long measuredSampleCompletedBytes = 0;
        unsigned long long measuredSampleCompletedItems = 0;
        bool measuredSampleInitialized = false;
        bool resumedFromSpecialState = false;
        std::vector<double> nativeRateHistory;
        std::vector<DirectUI::Element *> nativeElementsHiddenByMod;
    };

    std::mutex g_transferSummaryMutex;
    std::vector<TransferSummaryState> g_transferSummaries;

    struct OperationDataBinding
    {
        COperationDataProvider *writer = nullptr;

        unsigned long long latestCompletedItems = 0;
        unsigned long long latestTotalItems = 0;
        unsigned long long latestCompletedBytes = 0;
        unsigned long long latestTotalBytes = 0;
        bool latestProgressValid = false;

        unsigned long long currentFileSize = 0;
        unsigned long long currentFileStartBytes = 0;
        bool currentFileValid = false;
        int sharedSlot = -1;
    };

    std::vector<OperationDataBinding> g_operationDataBindings;

    constexpr int kSharedProgressSlotCount = 16;
    constexpr ULONGLONG kSharedProgressFreshnessMs = 5000;

    struct SharedCurrentFileProgressSlot
    {
        volatile LONG sequence = 0;
        volatile LONG ownerPid = 0;
        unsigned long long writerKey = 0;

        unsigned long long completedItems = 0;
        unsigned long long totalItems = 0;
        unsigned long long completedBytes = 0;
        unsigned long long totalBytes = 0;

        unsigned long long currentFileSize = 0;
        unsigned long long currentFileStartBytes = 0;
        BOOL currentFileValid = FALSE;

        ULONGLONG updateTick = 0;
    };

    struct SharedCurrentFileProgressTable
    {
        SharedCurrentFileProgressSlot slots[kSharedProgressSlotCount];
    };

    HANDLE g_sharedProgressMapping = nullptr;
    SharedCurrentFileProgressTable *g_sharedProgressTable = nullptr;

    bool EnsureSharedProgressBridge()
    {
        if (g_sharedProgressTable)
        {
            return true;
        }

        HANDLE mapping = CreateFileMappingW(
            INVALID_HANDLE_VALUE,
            nullptr,
            PAGE_READWRITE,
            0,
            sizeof(SharedCurrentFileProgressTable),
            L"Local\\Windhawk.FileOperationStyler.CurrentFile.v1");

        if (!mapping)
        {
            return false;
        }

        auto *table = static_cast<SharedCurrentFileProgressTable *>(
            MapViewOfFile(
                mapping,
                FILE_MAP_ALL_ACCESS,
                0, 0,
                sizeof(SharedCurrentFileProgressTable)));

        if (!table)
        {
            CloseHandle(mapping);
            return false;
        }

        g_sharedProgressMapping = mapping;
        g_sharedProgressTable = table;
        return true;
    }

    void ShutdownSharedProgressBridge()
    {
        if (g_sharedProgressTable)
        {
            UnmapViewOfFile(g_sharedProgressTable);
            g_sharedProgressTable = nullptr;
        }

        if (g_sharedProgressMapping)
        {
            CloseHandle(g_sharedProgressMapping);
            g_sharedProgressMapping = nullptr;
        }
    }

    int EnsureSharedProgressSlot(
        OperationDataBinding &binding)
    {
        if (!binding.writer || !EnsureSharedProgressBridge())
        {
            return -1;
        }

        DWORD pid = GetCurrentProcessId();
        unsigned long long writerKey =
            reinterpret_cast<unsigned long long>(binding.writer);

        if (binding.sharedSlot >= 0 &&
            binding.sharedSlot < kSharedProgressSlotCount)
        {
            auto &slot =
                g_sharedProgressTable->slots[binding.sharedSlot];

            if (static_cast<DWORD>(slot.ownerPid) == pid &&
                slot.writerKey == writerKey)
            {
                return binding.sharedSlot;
            }

            binding.sharedSlot = -1;
        }

        ULONGLONG now = GetTickCount64();

        for (int i = 0; i < kSharedProgressSlotCount; ++i)
        {
            auto &slot = g_sharedProgressTable->slots[i];

            if (static_cast<DWORD>(slot.ownerPid) == pid &&
                slot.writerKey == writerKey)
            {
                binding.sharedSlot = i;
                return i;
            }
        }

        for (int i = 0; i < kSharedProgressSlotCount; ++i)
        {
            auto &slot = g_sharedProgressTable->slots[i];
            LONG existingPid = slot.ownerPid;
            bool stale =
                existingPid != 0 &&
                now >= slot.updateTick &&
                now - slot.updateTick > 30000;

            if (existingPid == 0 || stale)
            {
                if (InterlockedCompareExchange(
                        &slot.ownerPid,
                        static_cast<LONG>(pid),
                        existingPid) == existingPid)
                {
                    InterlockedIncrement(&slot.sequence);
                    slot.writerKey = writerKey;
                    slot.completedItems = 0;
                    slot.totalItems = 0;
                    slot.completedBytes = 0;
                    slot.totalBytes = 0;
                    slot.currentFileSize = 0;
                    slot.currentFileStartBytes = 0;
                    slot.currentFileValid = FALSE;
                    slot.updateTick = now;
                    InterlockedIncrement(&slot.sequence);

                    binding.sharedSlot = i;

                    return i;
                }
            }
        }

        return -1;
    }

    void PublishSharedProgress(
        OperationDataBinding &binding)
    {
        int index = EnsureSharedProgressSlot(binding);

        if (index < 0)
        {
            return;
        }

        auto &slot = g_sharedProgressTable->slots[index];

        InterlockedIncrement(&slot.sequence);

        slot.completedItems = binding.latestCompletedItems;
        slot.totalItems = binding.latestTotalItems;
        slot.completedBytes = binding.latestCompletedBytes;
        slot.totalBytes = binding.latestTotalBytes;
        slot.currentFileSize = binding.currentFileSize;
        slot.currentFileStartBytes =
            binding.currentFileStartBytes;
        slot.currentFileValid =
            binding.currentFileValid ? TRUE : FALSE;
        slot.updateTick = GetTickCount64();

        MemoryBarrier();
        InterlockedIncrement(&slot.sequence);
    }

    void ClearOperationDataBindingsLocked()
    {
        if (g_sharedProgressTable)
        {
            DWORD pid = GetCurrentProcessId();

            for (OperationDataBinding const &binding :
                 g_operationDataBindings)
            {
                if (!binding.writer ||
                    binding.sharedSlot < 0 ||
                    binding.sharedSlot >= kSharedProgressSlotCount)
                {
                    continue;
                }

                auto &slot =
                    g_sharedProgressTable->slots[binding.sharedSlot];

                unsigned long long writerKey =
                    reinterpret_cast<unsigned long long>(
                        binding.writer);

                if (static_cast<DWORD>(slot.ownerPid) != pid ||
                    slot.writerKey != writerKey)
                {
                    continue;
                }

                InterlockedIncrement(&slot.sequence);

                slot.writerKey = 0;
                slot.completedItems = 0;
                slot.totalItems = 0;
                slot.completedBytes = 0;
                slot.totalBytes = 0;
                slot.currentFileSize = 0;
                slot.currentFileStartBytes = 0;
                slot.currentFileValid = FALSE;
                slot.updateTick = 0;

                MemoryBarrier();
                InterlockedIncrement(&slot.sequence);

                // Release ownership only after the slot contents are stable.
                InterlockedExchange(&slot.ownerPid, 0);
            }
        }

        g_operationDataBindings.clear();
    }

    thread_local COperationStatusTile *g_nativeRateOwnerHint = nullptr;

    struct ThemePalette
    {
        COLORREF background = RGB(44, 44, 44);
        COLORREF primaryText = RGB(242, 244, 247);
        COLORREF secondaryText = RGB(154, 163, 174);
        COLORREF accent = RGB(64, 126, 170);
        COLORREF inactive = RGB(58, 65, 74);
        COLORREF graphSurface = RGB(36, 40, 46);
        COLORREF graphGrid = RGB(120, 128, 138);
        COLORREF graphLine = RGB(64, 126, 170);
        COLORREF graphFill = RGB(64, 126, 170);
        COLORREF actionSurface = RGB(52, 57, 64);
        COLORREF actionBorder = RGB(58, 65, 74);
        COLORREF actionText = RGB(242, 244, 247);
        int graphGridAlpha = 70;
        int graphFillAlpha = 150;
        int graphReferenceAlpha = 190;
        int graphLabelBackgroundAlpha = 235;
    };

    struct LayoutConfig
    {
        int windowWidth = 570;
        int leftColumnWidth = 156;
        int contentTopPadding = 8;
        int contentRightPadding = 24;
        int contentBottomPadding = 4;
        int tileVerticalMargin = 0;
        int circleColumnWidth = 156;
        int circleWindowHeight = 130;
        int circleDiameter = 118;
        int circleTop = 4;
        int circleXOffset = 0;
        int circleY = 8;
        int circleStroke = 7;
        int infoXOffset = 0;
        int infoTop = 72;
        int compactPanelHeight = 84;
        int expandedPanelHeight = 144;
        int itemsY = 0;
        int speedY = 20;
        int progressY = 46;
        int progressHeight = 8;
        int graphY = 82;
        int graphHeight = 60;
        int compactTileHeight = 148;
        int expandedTileHeight = 226;
        int footerReserveHeight = 52;
        int nativeChartAreaHeight = 60;
        int nativeChartTopMargin = 4;
        int nativeChartBottomMargin = 3;
        int nativeGraphHeight = 52;
        int cancelWidth = 78;
        int cancelHeight = 26;
        int cancelRightPadding = 0;
        int cancelBottomPadding = 8;
    };

    struct TypographyConfig
    {
        std::wstring bodyFont = L"Segoe UI Variable Text";
        std::wstring summaryFont = L"Segoe UI Variable Display";
        std::wstring circleFont = L"Segoe UI Variable Display";
        std::wstring circleLabelFont = L"Segoe UI Variable";
        std::wstring nativeFont = L"Segoe UI Variable";
        int circlePercentSize = 26;
        int circleLabelSize = 11;
        int bodySize = 11;
        int graphValueSize = 10;
        int summarySize = 23;
        int summaryWeight = 500;
        int summaryTopMargin = 26;
        int footerSize = 11;
        int headerWeight = 400;
        int nativeDetailSize = 14;
        int nativeValueWeight = 500;
        int nativeLabelWeight = 400;
        int actionSize = 17;
        int actionWeight = 500;
    };

    struct ElementConfig
    {
        bool showCircle = true;
        bool showCompleteLabel = true;
        bool showDescription = true;
        bool showSummary = true;
        bool showItems = true;
        bool showSpeedTime = true;
        bool showProgressBar = true;
        bool showGraph = true;
        bool showCancel = true;
    };

    enum class InnerCircleBorderStyle
    {
        Off,
        Solid,
        Dashed,
        AnimatedDashed,
    };

    struct InnerCircleBorderSettings
    {
        InnerCircleBorderStyle style = InnerCircleBorderStyle::Off;
        int segments = 5;
        int gap = 14;
        int spacing = 6;
        int rotationPeriod = 12;
        int thickness = 2;
        int opacity = 70;
    };

    struct ModSettings
    {
        bool customizationEnabled = false;
        bool followAccent = false;
        bool overrideSecondary = false;
        bool hideSmallControlButtons = false;
        bool hideTitleBarPercentage = false;
        std::wstring preset = L"blueDark";
        ThemePalette theme{};
        bool applyNativeColors = false;
        LayoutConfig layout{};
        TypographyConfig typography{};
        ElementConfig elements{};

        std::wstring glassEffect = L"acrylic";
        COLORREF glassTint = RGB(0, 0, 0);
        int glassStrength = 0;
        std::wstring footerStyle = L"glass";
        std::wstring footerColorPreset = L"theme";
        COLORREF footerColor = RGB(0, 0, 0);
        bool customFooterColor = false;
        InnerCircleBorderSettings innerCircleBorder{};
    };

    const LayoutConfig kDefaultLayout{};
    const TypographyConfig kDefaultTypography{};
    const ElementConfig kDefaultElements{};
    ModSettings g_settings{};
    bool g_showCurrentFileProgressBar = true;

    bool IsGlassTheme()
    {
        return g_settings.customizationEnabled &&
               g_settings.preset == L"glass";
    }

    bool IsMicaStyle()
    {
        return IsGlassTheme() &&
               (g_settings.glassEffect == L"mica" || g_settings.glassEffect == L"micaAlt");
    }

    bool UseGlassFooter()
    {
        return IsGlassTheme() &&
               g_settings.footerStyle != L"solid";
    }

    LayoutConfig const &ActiveLayout()
    {
        return g_settings.customizationEnabled ? g_settings.layout
                                               : kDefaultLayout;
    }

    TypographyConfig const &ActiveTypography()
    {
        return g_settings.customizationEnabled ? g_settings.typography
                                               : kDefaultTypography;
    }

    ElementConfig const &ActiveElements()
    {
        return g_settings.customizationEnabled ? g_settings.elements
                                               : kDefaultElements;
    }

    bool IsDarkColor(COLORREF color)
    {
        int luminance =
            (GetRValue(color) * 299 +
             GetGValue(color) * 587 +
             GetBValue(color) * 114) /
            1000;
        return luminance < 128;
    }

    bool IsWindowsAppsDarkMode()
    {
        HIGHCONTRASTW highContrast{};
        highContrast.cbSize = sizeof(highContrast);
        if (SystemParametersInfoW(
                SPI_GETHIGHCONTRAST, sizeof(highContrast),
                &highContrast, 0) &&
            (highContrast.dwFlags & HCF_HIGHCONTRASTON))
        {
            return IsDarkColor(GetSysColor(COLOR_WINDOW));
        }

        DWORD appsUseLightTheme = 1;
        DWORD size = sizeof(appsUseLightTheme);
        if (RegGetValueW(
                HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"AppsUseLightTheme",
                RRF_RT_REG_DWORD, nullptr,
                &appsUseLightTheme, &size) == ERROR_SUCCESS)
        {
            return appsUseLightTheme == 0;
        }

        return IsDarkColor(GetSysColor(COLOR_WINDOW));
    }

    ThemePalette MakeSystemTheme()
    {
        ThemePalette theme{};
        HIGHCONTRASTW highContrast{};
        highContrast.cbSize = sizeof(highContrast);
        bool highContrastEnabled =
            SystemParametersInfoW(
                SPI_GETHIGHCONTRAST, sizeof(highContrast),
                &highContrast, 0) &&
            (highContrast.dwFlags & HCF_HIGHCONTRASTON);

        if (highContrastEnabled)
        {
            theme.background = GetSysColor(COLOR_WINDOW);
            theme.primaryText = GetSysColor(COLOR_WINDOWTEXT);
            theme.secondaryText = GetSysColor(COLOR_GRAYTEXT);
            theme.accent = GetSysColor(COLOR_HIGHLIGHT);
            theme.inactive = GetSysColor(COLOR_3DSHADOW);
            theme.graphSurface = theme.background;
            theme.graphGrid = theme.secondaryText;
            theme.graphLine = theme.accent;
            theme.graphFill = theme.accent;
            theme.actionSurface = GetSysColor(COLOR_BTNFACE);
            theme.actionBorder = GetSysColor(COLOR_BTNSHADOW);
            theme.actionText = GetSysColor(COLOR_BTNTEXT);
            return theme;
        }

        bool dark = IsWindowsAppsDarkMode();
        if (dark)
        {
            theme.background = RGB(32, 32, 32);
            theme.primaryText = RGB(245, 245, 245);
            theme.secondaryText = RGB(174, 174, 174);
            theme.accent = GetSysColor(COLOR_HIGHLIGHT);
            theme.inactive = RGB(64, 64, 64);
            theme.graphSurface = RGB(27, 27, 27);
            theme.graphGrid = RGB(105, 105, 105);
            theme.graphLine = theme.accent;
            theme.graphFill = theme.accent;
            theme.actionSurface = RGB(48, 48, 48);
            theme.actionBorder = RGB(72, 72, 72);
            theme.actionText = theme.primaryText;
        }
        else
        {
            theme.background = GetSysColor(COLOR_WINDOW);
            theme.primaryText = GetSysColor(COLOR_WINDOWTEXT);
            theme.secondaryText = RGB(96, 96, 96);
            theme.accent = GetSysColor(COLOR_HIGHLIGHT);
            theme.inactive = RGB(210, 210, 210);
            theme.graphSurface = RGB(245, 245, 245);
            theme.graphGrid = RGB(175, 175, 175);
            theme.graphLine = theme.accent;
            theme.graphFill = theme.accent;
            theme.actionSurface = RGB(242, 242, 242);
            theme.actionBorder = RGB(205, 205, 205);
            theme.actionText = theme.primaryText;
        }

        return theme;
    }

    ThemePalette MakePresetTheme(std::wstring const &preset)
    {
        if (preset == L"system")
        {
            return MakeSystemTheme();
        }

        ThemePalette theme{};
        if (preset == L"graphite")
        {
            // Deliberately monochrome and darker than the Windows/system dark
            // palette so Graphite reads as an intentional skin, not "default".
            theme.background = RGB(25, 25, 25);
            theme.primaryText = RGB(246, 246, 246);
            theme.secondaryText = RGB(164, 164, 164);
            theme.accent = RGB(185, 185, 185);
            theme.inactive = RGB(61, 61, 61);
            theme.graphSurface = RGB(18, 18, 18);
            theme.graphGrid = RGB(92, 92, 92);
            theme.graphLine = RGB(205, 205, 205);
            theme.graphFill = RGB(126, 126, 126);
            theme.actionSurface = RGB(39, 39, 39);
            theme.actionBorder = RGB(72, 72, 72);
            theme.actionText = theme.primaryText;
        }
        else if (preset == L"midnight")
        {
            // Midnight: very dark navy, still visibly blue rather than gray.
            theme.background = RGB(8, 17, 31);
            theme.primaryText = RGB(239, 246, 255);
            theme.secondaryText = RGB(128, 150, 178);
            theme.accent = RGB(65, 145, 235);
            theme.inactive = RGB(27, 44, 65);
            theme.graphSurface = RGB(5, 12, 24);
            theme.graphGrid = RGB(48, 70, 96);
            theme.graphLine = RGB(79, 157, 245);
            theme.graphFill = RGB(55, 132, 220);
            theme.actionSurface = RGB(17, 30, 47);
            theme.actionBorder = RGB(38, 57, 79);
            theme.actionText = theme.primaryText;
        }
        else if (preset == L"warmDark")
        {
            theme.background = RGB(43, 39, 36);
            theme.primaryText = RGB(247, 242, 236);
            theme.secondaryText = RGB(177, 164, 151);
            theme.accent = RGB(196, 124, 73);
            theme.inactive = RGB(71, 63, 56);
            theme.graphSurface = RGB(34, 31, 28);
            theme.graphGrid = RGB(112, 99, 88);
            theme.graphLine = RGB(216, 139, 84);
            theme.graphFill = RGB(196, 124, 73);
            theme.actionSurface = RGB(61, 53, 47);
            theme.actionBorder = RGB(82, 70, 61);
            theme.actionText = theme.primaryText;
        }
        else if (preset == L"light")
        {
            theme.background = RGB(247, 247, 247);
            theme.primaryText = RGB(32, 32, 32);
            theme.secondaryText = RGB(96, 96, 96);
            theme.accent = RGB(0, 120, 212);
            theme.inactive = RGB(210, 210, 210);
            theme.graphSurface = RGB(238, 238, 238);
            theme.graphGrid = RGB(170, 170, 170);
            theme.graphLine = RGB(0, 108, 190);
            theme.graphFill = RGB(0, 120, 212);
            theme.actionSurface = RGB(235, 235, 235);
            theme.actionBorder = RGB(200, 200, 200);
            theme.actionText = theme.primaryText;
        }
        else
        {
            // Blue Dark: clearly blue-tinted body with a strong blue accent.
            // Glass shares this palette; only its host backdrop is different.
            theme.background = RGB(18, 38, 56);
            theme.primaryText = RGB(243, 248, 253);
            theme.secondaryText = RGB(151, 177, 199);
            theme.accent = RGB(45, 145, 230);
            theme.inactive = RGB(42, 67, 88);
            theme.graphSurface = RGB(12, 29, 44);
            theme.graphGrid = RGB(68, 96, 120);
            theme.graphLine = RGB(58, 158, 242);
            theme.graphFill = RGB(45, 145, 230);
            theme.actionSurface = RGB(28, 51, 70);
            theme.actionBorder = RGB(53, 78, 99);
            theme.actionText = theme.primaryText;
        }
        return theme;
    }

    std::wstring GetStringSettingValue(PCWSTR name)
    {
        PCWSTR raw = Wh_GetStringSetting(name);
        std::wstring value = raw ? raw : L"";
        if (raw)
        {
            Wh_FreeStringSetting(raw);
        }
        return value;
    }

    int GetClampedIntSetting(PCWSTR name, int minimum, int maximum)
    {
        return std::clamp(Wh_GetIntSetting(name), minimum, maximum);
    }

    bool ParseColorValue(std::wstring value, COLORREF *color)
    {
        if (!color)
        {
            return false;
        }

        if (value.empty() || _wcsicmp(value.c_str(), L"auto") == 0)
        {
            return false;
        }

        if (value[0] == L'#')
        {
            value.erase(value.begin());
        }
        else if (value.size() > 2 &&
                 value[0] == L'0' &&
                 (value[1] == L'x' || value[1] == L'X'))
        {
            value.erase(0, 2);
        }

        if (value.size() != 6)
        {
            return false;
        }

        wchar_t *end = nullptr;
        unsigned long rgb = wcstoul(value.c_str(), &end, 16);
        if (!end || *end != L'\0' || rgb > 0xFFFFFF)
        {
            return false;
        }

        *color = RGB((rgb >> 16) & 0xFF,
                     (rgb >> 8) & 0xFF,
                     rgb & 0xFF);
        return true;
    }

    bool ApplyColorOverride(PCWSTR name, COLORREF *target)
    {
        COLORREF parsed{};
        if (!ParseColorValue(GetStringSettingValue(name), &parsed))
        {
            return false;
        }
        *target = parsed;
        return true;
    }

    // Adapted from steveji2021's PR #11. Use the app accent, which can
    // differ from DWM's window colorization. Leave the host's COM apartment
    // alone and keep no WinRT objects or subscriptions beyond this read.
    COLORREF ReadWindowsAccent()
    {
        HIGHCONTRASTW hc{sizeof(hc)};
        if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) ||
            (hc.dwFlags & HCF_HIGHCONTRASTON))
            return GetSysColor(COLOR_HIGHLIGHT);

        using namespace ABI::Windows::UI::ViewManagement;
        auto &className = RuntimeClass_Windows_UI_ViewManagement_UISettings;
        HSTRING_HEADER header{};
        HSTRING name{};
        Microsoft::WRL::ComPtr<IInspectable> instance;
        Microsoft::WRL::ComPtr<IUISettings3> settings;
        ABI::Windows::UI::Color color{};
        if (FAILED(WindowsCreateStringReference(
                className, ARRAYSIZE(className) - 1, &header, &name)) ||
            FAILED(RoActivateInstance(name, instance.GetAddressOf())) || !instance ||
            FAILED(instance.As(&settings)) || !settings ||
            FAILED(settings->GetColorValue(UIColorType_Accent, &color)) || !color.A)
            return GetSysColor(COLOR_HIGHLIGHT);

        return RGB(color.R, color.G, color.B);
    }

    // Every custom surface paints on its owning host's UI thread. A burst
    // of color messages needs one palette read per thread, never per row.
    thread_local ThemePalette g_accentTheme{};
    thread_local bool g_accentReady = false;
    thread_local bool g_accentDirty = false;
    UINT g_refreshAccentMessage = 0;

    constexpr wchar_t kAccentPending[] = L"FileOperationStyler.AccentPending";

    void ScheduleWindowsAccentRefresh(HWND hostWindow)
    {
        if (!g_settings.followAccent || !g_refreshAccentMessage)
            return;

        // Several broadcasts can describe a single change. Cache the palette
        // per UI thread, but queue just one repaint for each affected host.
        g_accentDirty = true;
        if (GetPropW(hostWindow, kAccentPending))
            return;
        SetPropW(hostWindow, kAccentPending, reinterpret_cast<HANDLE>(1));
        if (!PostMessageW(hostWindow, g_refreshAccentMessage, 0, 0))
            RemovePropW(hostWindow, kAccentPending);
    }

    void RefreshWindowsAccent()
    {
        if (!g_settings.followAccent)
            return;

        // A nested WinRT message pump can already have refreshed a newer
        // notification by the time this read returns.
        static thread_local unsigned int generation = 0;
        unsigned int current = ++generation;
        g_accentDirty = false;
        auto theme = g_settings.applyNativeColors ? g_settings.theme : MakeSystemTheme();
        theme.accent = theme.graphLine = theme.graphFill = ReadWindowsAccent();
        if (generation != current)
            return;

        g_accentTheme = theme;
        g_accentReady = true;
    }

    // Preserve Glass's brighter default here unless overridden, as
    // proposed by steveji2021 in #11.
    COLORREF HeaderAndFooterSecondaryText(ThemePalette const &theme)
    {
        return IsGlassTheme() && !g_settings.overrideSecondary
                   ? RGB(184, 202, 218)
                   : theme.secondaryText;
    }

    ThemePalette GetDrawingTheme(HWND)
    {
        // 0.12 skin boundary:
        // Presets/colors are consumed only by File Operation Styler's own
        // GDI+/HWND presentation surfaces. We intentionally do not skin the
        // native DirectUI operation tree, so the same palette code is portable
        // across machines whose Explorer backing surfaces differ.
        if (g_settings.followAccent && g_accentReady)
            return g_accentTheme;

        if (g_settings.applyNativeColors)
        {
            return g_settings.theme;
        }

        // Customization-off is system-derived, but never sampled from an
        // undocumented DirectUI-owned pixel. This keeps one deterministic
        // palette on machines whose native backing surfaces differ.
        return MakeSystemTheme();
    }

    bool ShouldApplyNativeColorOverrides()
    {
        return g_settings.applyNativeColors;
    }

    DirectUI::Element *FindSkinElement(
        DirectUI::Element *tileRoot,
        DirectUI::Element *tileHeaderRoot,
        PCWSTR name,
        bool allowHeaderFallback);
    void LoadSettings()
    {
        // Start from the proven 0.12 defaults. The public settings intentionally
        // expose only meaningful style controls; geometry/visibility internals
        // remain fixed so customization can't accidentally break the layout.
        g_settings = ModSettings{};

        g_showCurrentFileProgressBar =
            Wh_GetIntSetting(L"showCurrentFileProgressBar") != 0;

        g_settings.hideSmallControlButtons =
            Wh_GetIntSetting(L"hideSmallControlButtons") != 0;

        g_settings.hideTitleBarPercentage =
            Wh_GetIntSetting(L"hideTitleBarPercentage") != 0;

        g_settings.customizationEnabled =
            Wh_GetIntSetting(L"customization.enabled") != 0;

        g_settings.preset =
            GetStringSettingValue(L"customization.preset");
        if (g_settings.preset.empty())
        {
            g_settings.preset = L"blueDark";
        }

        g_settings.theme = MakePresetTheme(g_settings.preset);

        g_settings.glassEffect =
            GetStringSettingValue(
                L"customization.glassEffect");

        if (!IsMicaStyle() && g_settings.glassEffect != L"blur" &&
            g_settings.glassEffect != L"acrylic")
        {
            g_settings.glassEffect = L"acrylic";
        }

        g_settings.glassTint = RGB(0, 0, 0);

        ParseColorValue(
            GetStringSettingValue(
                L"customization.glassTint"),
            &g_settings.glassTint);

        g_settings.glassStrength =
            GetClampedIntSetting(
                L"customization.glassTintStrength",
                0,
                100);

        g_settings.footerStyle =
            GetStringSettingValue(
                L"customization.footerStyle");

        if (g_settings.footerStyle != L"solid")
        {
            g_settings.footerStyle = L"glass";
        }

        g_settings.footerColorPreset =
            GetStringSettingValue(
                L"customization.footerColorPreset");

        if (g_settings.footerColorPreset.empty())
        {
            g_settings.footerColorPreset = L"theme";
        }

        g_settings.customFooterColor = false;

        if (g_settings.footerColorPreset == L"custom")
        {
            g_settings.customFooterColor =
                ParseColorValue(
                    GetStringSettingValue(
                        L"customization.footerColor"),
                    &g_settings.footerColor);
        }
        else if (g_settings.footerColorPreset == L"blueDark" ||
                 g_settings.footerColorPreset == L"graphite" ||
                 g_settings.footerColorPreset == L"midnight" ||
                 g_settings.footerColorPreset == L"warmDark" ||
                 g_settings.footerColorPreset == L"light" ||
                 g_settings.footerColorPreset == L"system")
        {
            ThemePalette footerTheme =
                MakePresetTheme(g_settings.footerColorPreset);

            g_settings.footerColor = footerTheme.background;
            g_settings.customFooterColor = true;
        }
        else
        {
            g_settings.footerColorPreset = L"theme";
        }
        bool anyColorOverride = false;

        bool customBackground = ApplyColorOverride(
            L"customization.colors.backgroundOverride",
            &g_settings.theme.background);
        anyColorOverride |= customBackground;

        bool customAccent = ApplyColorOverride(
            L"customization.colors.accentOverride",
            &g_settings.theme.accent);
        anyColorOverride |= customAccent;

        bool customPrimary = ApplyColorOverride(
            L"customization.colors.primaryTextOverride",
            &g_settings.theme.primaryText);
        anyColorOverride |= customPrimary;

        bool customSecondary = ApplyColorOverride(
            L"customization.colors.secondaryTextOverride",
            &g_settings.theme.secondaryText);
        anyColorOverride |= customSecondary;

        bool customInactive = ApplyColorOverride(
            L"customization.colors.inactiveOverride",
            &g_settings.theme.inactive);
        anyColorOverride |= customInactive;

        // One Accent controls the visual identity instead of five separate
        // color pickers.
        if (customAccent)
        {
            g_settings.theme.graphLine = g_settings.theme.accent;
            g_settings.theme.graphFill = g_settings.theme.accent;
        }

        // Background means the whole custom body, including the graph surface.
        if (customBackground)
        {
            g_settings.theme.graphSurface = g_settings.theme.background;
        }

        if (customPrimary)
        {
            g_settings.theme.actionText = g_settings.theme.primaryText;
        }

        if (customInactive)
        {
            g_settings.theme.graphGrid = g_settings.theme.inactive;
            g_settings.theme.actionBorder = g_settings.theme.inactive;
        }

        g_settings.followAccent = g_settings.customizationEnabled && !customAccent &&
                                  Wh_GetIntSetting(L"customization.followAccent") != 0;
        g_settings.overrideSecondary = customSecondary;
        g_settings.applyNativeColors =
            g_settings.customizationEnabled &&
            (g_settings.preset != L"system" || anyColorOverride);

        auto &layout = g_settings.layout;
        layout.circleStroke =
            GetClampedIntSetting(
                L"customization.style.circleThickness", 1, 30);
        layout.progressHeight =
            GetClampedIntSetting(
                L"customization.style.progressThickness", 2, 20);

        layout.circleStroke =
            std::min(layout.circleStroke,
                     std::max(layout.circleDiameter / 3, 1));

        if (g_settings.customizationEnabled)
        {
            auto &border = g_settings.innerCircleBorder;
            auto style = GetStringSettingValue(L"customization.style.innerCircleBorder.style");
            if (style == L"solid")
                border.style = InnerCircleBorderStyle::Solid;
            else if (style == L"dashed")
                border.style = InnerCircleBorderStyle::Dashed;
            else if (style == L"animatedDashed")
                border.style = InnerCircleBorderStyle::AnimatedDashed;

            if (border.style != InnerCircleBorderStyle::Off)
            {
                border.spacing = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.spacing", 1, 15);
                border.thickness = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.thickness", 1, 5);
                border.opacity = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.opacity", 10, 100);
            }
            if (border.style == InnerCircleBorderStyle::Dashed ||
                border.style == InnerCircleBorderStyle::AnimatedDashed)
            {
                border.segments = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.segments", 1, 8);
                border.gap = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.gap", 0, 30);
            }
            if (border.style == InnerCircleBorderStyle::AnimatedDashed)
            {
                border.rotationPeriod = GetClampedIntSetting(
                    L"customization.style.innerCircleBorder.rotationPeriod", 2, 30);
            }
        }

        // Typography is grouped: one font and one normal-text size, with only
        // the two visually important large sizes exposed separately.
        auto &type = g_settings.typography;

        std::wstring selectedFont;
        std::wstring fontPreset =
            GetStringSettingValue(L"customization.text.fontPreset");

        if (fontPreset == L"segoeUI")
        {
            selectedFont = L"Segoe UI";
        }
        else if (fontPreset == L"segoeUIVariable")
        {
            selectedFont = L"Segoe UI Variable";
        }
        else if (fontPreset == L"arial")
        {
            selectedFont = L"Arial";
        }
        else if (fontPreset == L"calibri")
        {
            selectedFont = L"Calibri";
        }
        else if (fontPreset == L"tahoma")
        {
            selectedFont = L"Tahoma";
        }
        else if (fontPreset == L"verdana")
        {
            selectedFont = L"Verdana";
        }
        else if (fontPreset == L"trebuchetMS")
        {
            selectedFont = L"Trebuchet MS";
        }
        else if (fontPreset == L"georgia")
        {
            selectedFont = L"Georgia";
        }
        else if (fontPreset == L"timesNewRoman")
        {
            selectedFont = L"Times New Roman";
        }
        else if (fontPreset == L"consolas")
        {
            selectedFont = L"Consolas";
        }

        // A custom installed font name, when provided, wins over the list.
        std::wstring customFont =
            GetStringSettingValue(L"customization.text.customFont");
        if (!customFont.empty())
        {
            selectedFont = customFont;
        }

        if (!selectedFont.empty())
        {
            type.bodyFont = selectedFont;
            type.summaryFont = selectedFont;
            type.circleFont = selectedFont;
            type.circleLabelFont = selectedFont;
            type.nativeFont = selectedFont;
        }

        type.bodySize =
            GetClampedIntSetting(
                L"customization.text.bodySize", 8, 24);
        type.summarySize =
            GetClampedIntSetting(
                L"customization.text.summarySize", 14, 48);
        type.circlePercentSize =
            GetClampedIntSetting(
                L"customization.text.percentSize", 14, 56);

        // Keep related small text together instead of exposing every label.
        type.circleLabelSize = type.bodySize;
        type.footerSize = type.bodySize;
        type.graphValueSize = std::max(type.bodySize - 1, 7);
    }

#define kBackgroundColor (g_settings.theme.background)
#define kPrimaryTextColor (g_settings.theme.primaryText)
#define kSecondaryTextColor (g_settings.theme.secondaryText)
#define kInactiveRingColor (g_settings.theme.inactive)
#define kAccentRingColor (g_settings.theme.accent)
#define kGraphSurfaceColor (g_settings.theme.graphSurface)
#define kActionSurfaceColor (g_settings.theme.actionSurface)

#define kRequestedTileWidth (ActiveLayout().windowWidth)
#define kReservedLeftWidth (ActiveLayout().leftColumnWidth)
#define kContentTopPadding (ActiveLayout().contentTopPadding)
#define kContentRightPadding (ActiveLayout().contentRightPadding)
#define kCircleColumnWidth (ActiveLayout().circleColumnWidth)
#define kCircleWindowHeight (ActiveLayout().circleWindowHeight)
#define kCircleDiameter (ActiveLayout().circleDiameter)
#define kCircleTop (ActiveLayout().circleTop)
#define kCircleHostY (ActiveLayout().circleY)
#define kCircleStrokeWidth (ActiveLayout().circleStroke)

    // Windows 11 DWM attributes. Resolve DwmSetWindowAttribute dynamically so
    // the mod doesn't need an additional import library. Making the caption
    // use the same color as the client area removes the stock gray "tab"
    // look and makes OperationStatusWindow read as one continuous card.
    constexpr DWORD kDwmwaUseImmersiveDarkMode = 20;
    constexpr DWORD kDwmwaBorderColor = 34;
    constexpr DWORD kDwmwaCaptionColor = 35;
    constexpr DWORD kDwmwaTextColor = 36;
    constexpr COLORREF kDwmColorDefault = 0xFFFFFFFF;
    constexpr COLORREF kDwmColorNone = 0xFFFFFFFE;
    constexpr DWORD kDwmwaSystemBackdropType = 38;
    constexpr int kDwmsbtAuto = 0;
    constexpr int kDwmsbtMainWindow = 2;
    constexpr int kDwmsbtTransientWindow = 3;
    constexpr int kDwmsbtTabbedWindow = 4;
    constexpr wchar_t kMicaPreviousBackdrop[] =
        L"Windhawk.FileOperationStyler.MicaPreviousBackdrop";

    constexpr int kWcaAccentPolicy = 19;
    constexpr int kAccentStateDisabled = 0;

    constexpr wchar_t kGlassEffectAppliedProperty[] =
        L"Windhawk.FileOperationStyler.GlassEffectApplied";

    constexpr wchar_t kGlassAccentBlurAppliedProperty[] =
        L"Windhawk.FileOperationStyler.GlassAccentBlurApplied";

    struct GlassAccentPolicy
    {
        int accentState;
        int accentFlags;
        int gradientColor;
        int animationId;
    };

    struct GlassWindowCompositionAttributeData
    {
        int attribute;
        PVOID data;
        SIZE_T size;
    };

    using SetWindowCompositionAttribute_t =
        BOOL(WINAPI *)(
            HWND,
            GlassWindowCompositionAttributeData *);

    using DwmEnableBlurBehindWindow_t =
        HRESULT(WINAPI *)(
            HWND,
            DWM_BLURBEHIND const *);

    static thread_local bool g_glassTransparentInfoPanelPaint = false;

    using DwmSetWindowAttribute_t = HRESULT(WINAPI *)(
        HWND hwnd, DWORD attribute, LPCVOID value, DWORD valueSize);

    HMODULE g_ownedDwmApiModule;
    DwmSetWindowAttribute_t g_dwmSetWindowAttribute;
    DwmEnableBlurBehindWindow_t g_dwmEnableBlurBehindWindow;

    DwmSetWindowAttribute_t GetDwmSetWindowAttribute()
    {
        static std::once_flag initializeOnce;
        std::call_once(initializeOnce, []
                       {
            HMODULE module = GetModuleHandleW(L"dwmapi.dll");
            bool owned = false;
            if (!module)
            {
                module = LoadLibraryExW(
                    L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                owned = module != nullptr;
            }
            if (!module)
            {
                return;
            }

            g_dwmSetWindowAttribute =
                reinterpret_cast<DwmSetWindowAttribute_t>(
                GetProcAddress(module, "DwmSetWindowAttribute"));

            g_dwmEnableBlurBehindWindow =
                reinterpret_cast<DwmEnableBlurBehindWindow_t>(
                    GetProcAddress(
                        module,
                        "DwmEnableBlurBehindWindow"));
            if (owned)
            {
                g_ownedDwmApiModule = module;
            } });
        return g_dwmSetWindowAttribute;
    }

    void ShutdownDwmApi()
    {
        g_dwmSetWindowAttribute = nullptr;
        g_dwmEnableBlurBehindWindow = nullptr;
        if (g_ownedDwmApiModule)
        {
            FreeLibrary(g_ownedDwmApiModule);
            g_ownedDwmApiModule = nullptr;
        }
    }

    DwmEnableBlurBehindWindow_t GetDwmEnableBlurBehindWindow()
    {
        GetDwmSetWindowAttribute();
        return g_dwmEnableBlurBehindWindow;
    }

    SetWindowCompositionAttribute_t GetSetWindowCompositionAttribute()
    {
        static SetWindowCompositionAttribute_t function =
            reinterpret_cast<SetWindowCompositionAttribute_t>(
                GetProcAddress(
                    GetModuleHandleW(L"user32.dll"),
                    "SetWindowCompositionAttribute"));

        return function;
    }

    DWORD MakeGlassAccentGradientColor()
    {
        // ACCENT_POLICY uses AABBGGRR. COLORREF already stores BBGGRR.
        // Keep a small tint contribution at every opacity level so choosing
        // opacity 0 never removes the selected Custom Blur color.
        constexpr DWORD kCustomBlurBaseTintAlpha = 32;

        return (kCustomBlurBaseTintAlpha << 24) |
               (static_cast<DWORD>(g_settings.glassTint) & 0x00FFFFFF);
    }

    void SetGlassAccentBlurBehind(
        HWND hostWindow,
        bool enabled)
    {
        if (!hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        if (!enabled)
        {
            // Never send ACCENT_STATE_DISABLED to a window that never had
            // our Blur recipe. Doing so can disturb the native Acrylic
            // SystemBackdrop path even though Acrylic itself is correct.
            if (!GetPropW(
                    hostWindow,
                    kGlassAccentBlurAppliedProperty))
            {
                return;
            }
        }

        SetWindowCompositionAttribute_t setCompositionAttribute =
            GetSetWindowCompositionAttribute();

        if (!setCompositionAttribute)
        {
            Wh_Log(
                L"Glass: SetWindowCompositionAttribute unavailable hwnd=%p",
                reinterpret_cast<void *>(hostWindow));
            return;
        }

        // ACCENT_ENABLE_BLURBEHIND = 3.
        // Custom Blur uses the classic blur material; Windows Acrylic
        // remains on the separate SystemBackdrop path above.
        constexpr int kCustomAccentEnableBlurBehind = 3;

        GlassAccentPolicy accentPolicy{};
        accentPolicy.accentState =
            enabled
                ? kCustomAccentEnableBlurBehind
                : kAccentStateDisabled;

        if (enabled)
        {
            accentPolicy.gradientColor =
                static_cast<int>(
                    MakeGlassAccentGradientColor());
        }

        GlassWindowCompositionAttributeData data{};
        data.attribute = kWcaAccentPolicy;
        data.data = &accentPolicy;
        data.size = sizeof(accentPolicy);

        if (!setCompositionAttribute(hostWindow, &data))
        {
            Wh_Log(
                L"Glass: SetWindowCompositionAttribute failed "
                L"hwnd=%p error=%lu",
                reinterpret_cast<void *>(hostWindow),
                GetLastError());
            return;
        }

        if (enabled)
        {
            SetPropW(
                hostWindow,
                kGlassAccentBlurAppliedProperty,
                reinterpret_cast<HANDLE>(1));
        }
        else
        {
            RemovePropW(
                hostWindow,
                kGlassAccentBlurAppliedProperty);
        }

        Wh_Log(
            L"Glass: AccentBlurBehind %s tint=#%02X%02X%02X strength=%d hwnd=%p",
            enabled ? L"enabled" : L"disabled",
            GetRValue(g_settings.glassTint),
            GetGValue(g_settings.glassTint),
            GetBValue(g_settings.glassTint),
            g_settings.glassStrength,
            reinterpret_cast<void *>(hostWindow));
    }
    struct GlassFrameMargins
    {
        int left;
        int right;
        int top;
        int bottom;
    };

    using DwmExtendFrameIntoClientArea_t =
        HRESULT(WINAPI *)(
            HWND hwnd,
            GlassFrameMargins const *margins);

    void SetGlassDwmBlurRegion(
        HWND hostWindow,
        bool enabled)
    {
        if (!hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        auto enableBlurBehind =
            GetDwmEnableBlurBehindWindow();

        if (!enableBlurBehind)
        {
            return;
        }

        HRGN blurRegion =
            enabled
                ? CreateRectRgn(0, 0, -1, -1)
                : nullptr;

        DWM_BLURBEHIND blurBehind{};
        blurBehind.dwFlags =
            DWM_BB_ENABLE |
            (enabled ? DWM_BB_BLURREGION : 0);
        blurBehind.fEnable = enabled ? TRUE : FALSE;
        blurBehind.hRgnBlur = blurRegion;

        HRESULT result =
            enableBlurBehind(
                hostWindow,
                &blurBehind);

        if (blurRegion)
        {
            DeleteObject(blurRegion);
        }

        if (FAILED(result))
        {
            Wh_Log(
                L"Glass: DwmEnableBlurBehindWindow failed "
                L"result=0x%08X hwnd=%p",
                static_cast<unsigned int>(result),
                reinterpret_cast<void *>(hostWindow));
        }
    }
    bool SetGlassClientFrameExtension(
        HWND hostWindow,
        bool enabled)
    {
        if (!hostWindow || !IsWindow(hostWindow))
        {
            return false;
        }

        HMODULE module =
            GetModuleHandleW(L"dwmapi.dll");

        if (!module)
        {
            return false;
        }

        auto extendFrame =
            reinterpret_cast<DwmExtendFrameIntoClientArea_t>(
                GetProcAddress(
                    module,
                    "DwmExtendFrameIntoClientArea"));

        if (!extendFrame)
        {
            return false;
        }

        GlassFrameMargins margins =
            enabled
                ? GlassFrameMargins{-1, -1, -1, -1}
                : GlassFrameMargins{0, 0, 0, 0};

        HRESULT result =
            extendFrame(
                hostWindow,
                &margins);

        if (FAILED(result))
        {
            Wh_Log(
                L"Glass: ExtendFrame failed result=0x%08X hwnd=%p",
                static_cast<unsigned int>(result),
                reinterpret_cast<void *>(hostWindow));
        }
        return SUCCEEDED(result);
    }

    void ApplyUnifiedHostChrome(HWND hostWindow)
    {
        if (!IsGlassTheme())
        {
            return;
        }

        DwmSetWindowAttribute_t setAttribute = GetDwmSetWindowAttribute();
        if (!setAttribute || !hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        // Acrylic is the compatibility path. Keep this sequence equivalent
        // to the proven 1.1 implementation and do not touch ACCENT_POLICY.
        if (g_settings.glassEffect == L"acrylic")
        {
            int backdropType = kDwmsbtTransientWindow;

            HRESULT backdropResult =
                setAttribute(
                    hostWindow,
                    kDwmwaSystemBackdropType,
                    &backdropType,
                    sizeof(backdropType));

            if (FAILED(backdropResult))
            {
                Wh_Log(
                    L"Glass: Acrylic SYSTEMBACKDROP_TYPE failed "
                    L"result=0x%08X hwnd=%p",
                    static_cast<unsigned int>(backdropResult),
                    reinterpret_cast<void *>(hostWindow));
            }

            SetGlassClientFrameExtension(hostWindow, true);

            SetPropW(
                hostWindow,
                kGlassEffectAppliedProperty,
                reinterpret_cast<HANDLE>(1));

            if (!IsIconic(hostWindow))
            {
                DefWindowProcW(hostWindow, WM_NCACTIVATE, TRUE, -1);
            }

            Wh_Log(
                L"Glass: applied effect=acrylic tint=#%02X%02X%02X "
                L"strength=%d hwnd=%p",
                GetRValue(g_settings.glassTint),
                GetGValue(g_settings.glassTint),
                GetBValue(g_settings.glassTint),
                g_settings.glassStrength,
                reinterpret_cast<void *>(hostWindow));

            return;
        }

        // Custom Blur uses AccentBlurBehind instead of the Windows
        // Acrylic SystemBackdrop recipe.
        int backdropType = kDwmsbtAuto;

        HRESULT backdropResult =
            setAttribute(
                hostWindow,
                kDwmwaSystemBackdropType,
                &backdropType,
                sizeof(backdropType));

        if (FAILED(backdropResult))
        {
            Wh_Log(
                L"Glass: SYSTEMBACKDROP_TYPE failed result=0x%08X hwnd=%p",
                static_cast<unsigned int>(backdropResult),
                reinterpret_cast<void *>(hostWindow));
        }

        SetGlassDwmBlurRegion(hostWindow, true);
        SetGlassAccentBlurBehind(hostWindow, true);

        SetGlassClientFrameExtension(hostWindow, true);

        SetPropW(
            hostWindow,
            kGlassEffectAppliedProperty,
            reinterpret_cast<HANDLE>(1));

        Wh_Log(
            L"Glass: applied effect=%s tint=#%02X%02X%02X strength=%d hwnd=%p",
            g_settings.glassEffect.c_str(),
            GetRValue(g_settings.glassTint),
            GetGValue(g_settings.glassTint),
            GetBValue(g_settings.glassTint),
            g_settings.glassStrength,
            reinterpret_cast<void *>(hostWindow));

        if (!IsIconic(hostWindow))
        {
            DefWindowProcW(hostWindow, WM_NCACTIVATE, TRUE, -1);
        }
    }

    using GetBackdropAttribute = HRESULT(WINAPI *)(HWND, DWORD, PVOID, DWORD);
    using ExtendBackdropFrame = bool (*)(HWND, bool);

    // Save the native value on its own HWND. The nonzero token encodes a
    // small enum, never an allocation or a pointer into an unloaded DLL.
    void RestoreMica(HWND host, DwmSetWindowAttribute_t set, ExtendBackdropFrame extend)
    {
        HANDLE token = RemovePropW(host, kMicaPreviousBackdrop);
        if (!token)
            return;
        int prior = static_cast<int>(reinterpret_cast<ULONG_PTR>(token) - 1);
        if (!extend(host, false))
            Wh_Log(L"Glass: Mica frame reset failed hwnd=%p", reinterpret_cast<void *>(host));
        if (IsWindow(host) && FAILED(set(host, kDwmwaSystemBackdropType, &prior, sizeof(prior))))
            Wh_Log(L"Glass: Mica backdrop reset failed hwnd=%p", reinterpret_cast<void *>(host));
    }

    // steveji2021, PR #11. Keep the existing Glass palette, tint rules and
    // caption handling. Never run the Acrylic or ACCENT_POLICY recipe here.
    bool TryApplyMica(HWND host, GetBackdropAttribute get, DwmSetWindowAttribute_t set,
                      ExtendBackdropFrame extend)
    {
        if (!host || !get || !set || !extend ||
            GetWindowThreadProcessId(host, nullptr) != GetCurrentThreadId())
            return false;

        // DWM can synchronously dispatch window messages. Do not consider
        // our saved value proof of a completed setup during nested entry.
        static thread_local bool applying = false;
        if (applying)
            return false;
        if (GetPropW(host, kMicaPreviousBackdrop))
            return true;
        struct Scope
        {
            Scope() { applying = true; }
            ~Scope() { applying = false; }
        } guard;
        int prior = -1;
        if (FAILED(get(host, kDwmwaSystemBackdropType, &prior, sizeof(prior))) ||
            prior < 0 || prior > kDwmsbtTabbedWindow)
            return false;

        HANDLE token = reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(prior + 1));
        if (!SetPropW(host, kMicaPreviousBackdrop, token))
            return false;
        int requested = g_settings.glassEffect == L"micaAlt"
                            ? kDwmsbtTabbedWindow : kDwmsbtMainWindow;
        if (FAILED(set(host, kDwmwaSystemBackdropType, &requested, sizeof(requested))))
        {
            RemovePropW(host, kMicaPreviousBackdrop);
            return false;
        }

        int actual = -1;
        if (GetPropW(host, kMicaPreviousBackdrop) != token)
            return false;
        if (FAILED(get(host, kDwmwaSystemBackdropType, &actual, sizeof(actual))) ||
            actual != requested)
        {
            if (RemovePropW(host, kMicaPreviousBackdrop) == token &&
                FAILED(set(host, kDwmwaSystemBackdropType, &prior, sizeof(prior))))
                Wh_Log(L"Glass: Mica readback rollback failed");
            return false;
        }

        if (GetPropW(host, kMicaPreviousBackdrop) != token)
            return false;
        if (!extend(host, true))
        {
            RestoreMica(host, set, extend);
            return false;
        }
        if (GetPropW(host, kMicaPreviousBackdrop) != token)
            return false;
        Wh_Log(L"Glass: applied effect=%s backdrop=%d previous=%d hwnd=%p",
               g_settings.glassEffect.c_str(), actual, prior, reinterpret_cast<void *>(host));
        return true;
    }

    bool TryApplyGlassChrome(HWND host)
    {
        if (!IsMicaStyle())
        {
            ApplyUnifiedHostChrome(host);
            return true;
        }
        auto set = GetDwmSetWindowAttribute();
        HMODULE module = GetModuleHandleW(L"dwmapi.dll");
        auto get = module ? reinterpret_cast<GetBackdropAttribute>(
                                GetProcAddress(module, "DwmGetWindowAttribute")) : nullptr;
        if (TryApplyMica(host, get, set, SetGlassClientFrameExtension))
            return true;
        Wh_Log(L"Glass: %s unavailable, keeping native presentation hwnd=%p",
               g_settings.glassEffect.c_str(), reinterpret_cast<void *>(host));
        return false;
    }

    void ApplyHostThemeColors(HWND hostWindow)
    {
        if (!ShouldApplyNativeColorOverrides())
        {
            return;
        }

        DwmSetWindowAttribute_t setAttribute = GetDwmSetWindowAttribute();
        if (!setAttribute || !hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        BOOL darkMode = IsDarkColor(kBackgroundColor) ? TRUE : FALSE;
        // Suppress only Glass's native caption fill so DWM's Acrylic shows
        // through behind the native caption text and buttons.
        COLORREF captionColor =
            IsGlassTheme() ? kDwmColorNone : kBackgroundColor;
        COLORREF textColor = kPrimaryTextColor;
        COLORREF borderColor = kInactiveRingColor;

        setAttribute(
            hostWindow,
            kDwmwaUseImmersiveDarkMode,
            &darkMode,
            sizeof(darkMode));

        setAttribute(
            hostWindow,
            kDwmwaCaptionColor,
            &captionColor,
            sizeof(captionColor));

        setAttribute(
            hostWindow,
            kDwmwaTextColor,
            &textColor,
            sizeof(textColor));

        setAttribute(
            hostWindow,
            kDwmwaBorderColor,
            &borderColor,
            sizeof(borderColor));
    }
    void ResetUnifiedHostChrome(HWND hostWindow)
    {
        if (!IsGlassTheme() && !ShouldApplyNativeColorOverrides())
        {
            return;
        }

        DwmSetWindowAttribute_t setAttribute = GetDwmSetWindowAttribute();
        if (!setAttribute || !hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        bool hadGlassEffect =
            RemovePropW(
                hostWindow,
                kGlassEffectAppliedProperty) != nullptr;

        if (IsMicaStyle())
        {
            RestoreMica(hostWindow, setAttribute, SetGlassClientFrameExtension);
        }
        else if (hadGlassEffect || IsGlassTheme())
        {
            SetGlassAccentBlurBehind(hostWindow, false);
            SetGlassDwmBlurRegion(hostWindow, false);
            SetGlassClientFrameExtension(hostWindow, false);
        }

        BOOL systemDarkMode = IsWindowsAppsDarkMode() ? TRUE : FALSE;

        setAttribute(
            hostWindow,
            kDwmwaUseImmersiveDarkMode,
            &systemDarkMode,
            sizeof(systemDarkMode));

        COLORREF defaultColor = kDwmColorDefault;

        setAttribute(
            hostWindow,
            kDwmwaCaptionColor,
            &defaultColor,
            sizeof(defaultColor));

        setAttribute(
            hostWindow,
            kDwmwaTextColor,
            &defaultColor,
            sizeof(defaultColor));

        setAttribute(
            hostWindow,
            kDwmwaBorderColor,
            &defaultColor,
            sizeof(defaultColor));

        if (IsGlassTheme() && !IsMicaStyle())
        {
            int backdropType = kDwmsbtAuto;
            setAttribute(
                hostWindow,
                kDwmwaSystemBackdropType,
                &backdropType,
                sizeof(backdropType));

            // Reset on the owning UI thread for native special states/unload.
            DefWindowProcW(hostWindow, WM_NCACTIVATE,
                           GetActiveWindow() == hostWindow, -1);
        }
    }

#define kDisplayModeFooterReserveHeight (ActiveLayout().footerReserveHeight)

    constexpr wchar_t kCircleWindowClass[] =
        L"Windhawk.FileOperationStyler.ProgressCircle.1.0.0";
    constexpr wchar_t kInfoPanelWindowClass[] =
        L"Windhawk.FileOperationStyler.OperationPresentation.1.0.0";
    constexpr wchar_t kFooterOverlayWindowClass[] =
        L"Windhawk.FileOperationStyler.FooterPresentation.1.0.0";

#define kInfoPanelTop (ActiveLayout().infoTop)
#define kInfoPanelCommonHeight (ActiveLayout().compactPanelHeight)
#define kInfoPanelExpandedHeight (ActiveLayout().expandedPanelHeight)
#define kInfoPanelItemsTop (ActiveLayout().itemsY)
#define kInfoPanelSpeedTop (ActiveLayout().speedY)
#define kInfoPanelProgressTop (ActiveLayout().progressY)
#define kInfoPanelProgressHeight (ActiveLayout().progressHeight)
#define kInfoPanelChartTop (ActiveLayout().graphY)
#define kInfoPanelChartHeight (ActiveLayout().graphHeight)
#define kCompactRegularTileHeight (ActiveLayout().compactTileHeight)
#define kExpandedRegularTileHeight (ActiveLayout().expandedTileHeight)
#define kInfoPanelCancelWidth (ActiveLayout().cancelWidth)
#define kInfoPanelCancelHeight (ActiveLayout().cancelHeight)
#define kInfoPanelCancelRightPadding (ActiveLayout().cancelRightPadding)
#define kInfoPanelCancelBottomPadding (ActiveLayout().cancelBottomPadding)
#define kFooterOverlayHeight (ActiveLayout().footerReserveHeight)
    constexpr size_t kInfoPanelRateHistorySamples = 72;
    constexpr UINT_PTR kHostWindowSubclassId = 0xF0510010;
    constexpr UINT_PTR kProgressWindowSubclassId = 0xF0510011;
    constexpr WPARAM kRemoveProgressWindowSubclassCommand = 1;

    constexpr UINT kCurrentFileAnimationMessage = WM_APP + 0x51;
    constexpr UINT_PTR kCurrentFileAnimationTimer = 0xF0510020;
    constexpr UINT_PTR kCircleHoverAnimationTimer = 0xF0510021;
    constexpr UINT_PTR kInnerCircleAnimationTimer = 0xF0510022;
    constexpr UINT kCircleHoverAnimationIntervalMs = 16;
    constexpr UINT kPausedBreathingIntervalMs = 66;

    struct CurrentFileAnimation
    {
        double displayedPercent = 0.0;
        double targetPercent = 0.0;
        double displayedOverallPercent = 0.0;
        double targetOverallPercent = 0.0;
        ULONGLONG lastTick = 0;
        unsigned long long fileStartBytes = 0;
        unsigned long long fileSize = 0;
        bool identityValid = false;
        bool overallInitialized = false;
        bool timerRunning = false;
    };

    struct InnerCircleAnimation
    {
        RECT visibleBounds{};
        ULONGLONG elapsed = 0;
        ULONGLONG activeSince = 0;
        bool running = false;

        ULONGLONG ElapsedAt(ULONGLONG now) const
        {
            return elapsed + (running ? now - activeSince : 0);
        }

        void SetRunning(bool active, ULONGLONG now)
        {
            elapsed = ElapsedAt(now);
            activeSince = now;
            running = active;
        }

        Gdiplus::REAL AngleAt(ULONGLONG now, ULONGLONG period) const
        {
            return static_cast<Gdiplus::REAL>(ElapsedAt(now) % period) *
                   360.0f / static_cast<Gdiplus::REAL>(period);
        }
    };

    struct CircleState
    {
        OperationTileElement *tile;
        HWND circleWindow;
        HWND infoWindow;
        HWND progressWindow;
        HWND hostWindow;
        int progressPercent;
        int progressRangeLow;
        int progressRangeHigh;
        bool progressRangeInitialized;
        bool progressRangeValid;
        bool paused;
        bool pausedStateKnown;
        unsigned long long eventId;
        int positionX;
        int positionY;
        int positionWidth;
        int positionHeight;
        bool positionValid;
        CurrentFileAnimation currentFileAnimation{};
        bool circleHovered = false;
        RECT infoClip{};
        bool infoClipValid = false;
        InnerCircleAnimation innerCircleAnimation{};
    };

    struct HostPositionRequest
    {
        HWND hostWindow;
        PCWSTR reason;
    };

    struct DeferredDisplaySnapshot
    {
        COperationStatusTile *owner;
        OperationTileElement *tile;
        DirectUI::Element *operationTileRoot;
        HWND hostWindow;
        DWORD uiThreadId;
        unsigned long long transitionId;
        bool requestedExpanded;
    };

    std::mutex g_circleMutex;
    std::vector<CircleState> g_circles;
    std::vector<HWND> g_subclassedHosts;

    // Snapshots are copied under this lock. HWND work is done only on the
    // owning UI thread, without holding a registry lock across window calls.
    struct HostGeometryTarget
    {
        int windowWidth = 0;
        int windowHeight = 0;
        int clientWidth = 0;
        int clientHeight = 0;
        int top = 0;
        unsigned long long transitionId = 0;
        unsigned long long verificationId = 0;
        UINT dpi = 0;
        size_t tileCount = 0;
        bool expanded = false;
    };

    struct HostScrollState
    {
        HWND hostWindow = nullptr;
        HWND scrollBar = nullptr;
        int offset = 0;
        int wheelRemainder = 0;
        UINT dpi = USER_DEFAULT_SCREEN_DPI;
        bool updating = false;
        bool failed = false;
        bool geometryPending = false;
        HostGeometryTarget geometryTarget{};
    };

    struct TransferViewport
    {
        std::vector<OperationTileElement *> tiles;
        RECT bounds{};
        int rowHeight = 0;
        int contentHeight = 0;
        int offset = 0;
        int scrollBarWidth = 0;
        UINT dpi = USER_DEFAULT_SCREEN_DPI;
    };

    std::mutex g_hostScrollMutex;
    std::vector<HostScrollState> g_hostScrollStates;
    std::atomic<unsigned long long> g_geometryVerificationSequence{};
    constexpr wchar_t kTransferScrollBarOwnerProperty[] =
        L"Windhawk.FileOperationStyler.TransferScrollBarOwner";

    HostScrollState ReadHostScrollState(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_hostScrollMutex);
        for (auto const &state : g_hostScrollStates)
        {
            if (state.hostWindow == hostWindow)
                return state;
        }
        HostScrollState state{};
        state.hostWindow = hostWindow;
        return state;
    }

    struct HostPresentationState
    {
        HWND hostWindow;
        bool sawNormalProgressCaption;
        bool specialOperationState;
        // Excludes incomplete registration so ordinary tile activation does
        // not enter the post-conflict measured-rate recovery path.
        bool nativeSpecialState;
    };

    struct HostNativeGeometry
    {
        HWND hostWindow;
        int width;
        int height;
        bool restorationAttempted;
    };

    std::mutex g_hostPresentationMutex;
    std::vector<HostPresentationState> g_hostPresentationStates;
    std::mutex g_hostNativeGeometryMutex;
    std::vector<HostNativeGeometry> g_hostNativeGeometries;
    thread_local HWND g_suppressNativeGeometryCaptureHost;
    thread_local HWND g_restoringNativeGeometryHost;
    thread_local WINDOWPOS const *g_requestedHostGeometry;
    std::vector<HostPositionRequest> g_hostPositionRequests;
    std::mutex g_displayDiagnosticMutex;
    std::vector<DeferredDisplaySnapshot> g_deferredDisplaySnapshots;
    HINSTANCE g_circleClassInstance;
    ATOM g_circleClassAtom;
    ATOM g_infoPanelClassAtom;
    ATOM g_footerOverlayClassAtom;
    ULONG_PTR g_gdiplusToken;
    UINT g_removeHostSubclassMessage;
    UINT g_positionCirclesMessage;
    UINT g_logDisplayStateMessage;

    class ScopedHostGeometryChange
    {
    public:
        ScopedHostGeometryChange(HWND hostWindow,
                                 bool restoringNativeGeometry,
                                 WINDOWPOS const *request = nullptr)
            : m_previousCaptureSuppression(
                  g_suppressNativeGeometryCaptureHost),
              m_previousRestoration(g_restoringNativeGeometryHost),
              m_previousRequest(g_requestedHostGeometry)
        {
            g_suppressNativeGeometryCaptureHost = hostWindow;
            g_requestedHostGeometry = request;
            if (restoringNativeGeometry)
            {
                g_restoringNativeGeometryHost = hostWindow;
            }
        }

        ~ScopedHostGeometryChange()
        {
            g_suppressNativeGeometryCaptureHost =
                m_previousCaptureSuppression;
            g_restoringNativeGeometryHost = m_previousRestoration;
            g_requestedHostGeometry = m_previousRequest;
        }

        ScopedHostGeometryChange(ScopedHostGeometryChange const &) = delete;
        ScopedHostGeometryChange &operator=(
            ScopedHostGeometryChange const &) = delete;

    private:
        HWND m_previousCaptureSuppression;
        HWND m_previousRestoration;
        WINDOWPOS const *m_previousRequest;
    };

    void CaptureHostNativeGeometry(HWND hostWindow, WINDOWPOS const &position)
    {
        if (g_unloading.load(std::memory_order_acquire) || !hostWindow ||
            (position.flags & SWP_NOSIZE) ||
            position.cx <= 0 || position.cy <= 0 ||
            g_suppressNativeGeometryCaptureHost == hostWindow)
        {
            return;
        }

        std::lock_guard<std::mutex> lock(g_hostNativeGeometryMutex);
        auto it = std::find_if(
            g_hostNativeGeometries.begin(), g_hostNativeGeometries.end(),
            [hostWindow](HostNativeGeometry const &geometry)
            { return geometry.hostWindow == hostWindow; });
        if (it == g_hostNativeGeometries.end())
        {
            g_hostNativeGeometries.push_back(
                {hostWindow, position.cx, position.cy, false});
        }
        else
        {
            it->width = position.cx;
            it->height = position.cy;
        }
    }

    void ForgetHostNativeGeometry(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_hostNativeGeometryMutex);
        g_hostNativeGeometries.erase(
            std::remove_if(
                g_hostNativeGeometries.begin(),
                g_hostNativeGeometries.end(),
                [hostWindow](HostNativeGeometry const &geometry)
                { return geometry.hostWindow == hostWindow; }),
            g_hostNativeGeometries.end());
    }

    void RestoreHostNativeGeometry(HWND hostWindow)
    {
        HostNativeGeometry geometry{};
        bool found = false;
        {
            std::lock_guard<std::mutex> lock(g_hostNativeGeometryMutex);
            auto it = std::find_if(
                g_hostNativeGeometries.begin(),
                g_hostNativeGeometries.end(),
                [hostWindow](HostNativeGeometry const &candidate)
                { return candidate.hostWindow == hostWindow; });
            if (it == g_hostNativeGeometries.end())
            {
                g_hostNativeGeometries.push_back(
                    {hostWindow, 0, 0, true});
            }
            else
            {
                if (it->restorationAttempted)
                {
                    return;
                }
                it->restorationAttempted = true;
                geometry = *it;
                found = geometry.width > 0 && geometry.height > 0;
            }
        }

        if (!found)
        {
            Wh_Log(L"Presentation teardown has no captured native geometry "
                   L"host=%p",
                   reinterpret_cast<void *>(hostWindow));
            return;
        }

        ScopedHostGeometryChange geometryChange(hostWindow, true);
        if (!SetWindowPos(
                hostWindow, nullptr, 0, 0, geometry.width, geometry.height,
                SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                    SWP_NOOWNERZORDER))
        {
            Wh_Log(L"Presentation teardown failed to restore native geometry "
                   L"host=%p width=%d height=%d error=%lu",
                   reinterpret_cast<void *>(hostWindow), geometry.width,
                   geometry.height, GetLastError());
        }
    }

    DirectUI::Element *FindSkinElement(DirectUI::Element *tileRoot,
                                       DirectUI::Element *tileHeaderRoot,
                                       PCWSTR name,
                                       bool allowHeaderFallback)
    {
        ATOM id = StrToID_Original(name);
        if (!id)
        {
            return nullptr;
        }

        DirectUI::Element *element =
            Element_FindDescendent_Original(tileRoot, id);
        if (!element && allowHeaderFallback && tileHeaderRoot)
        {
            element = Element_FindDescendent_Original(tileHeaderRoot, id);
        }

        return element;
    }

    DirectUI::Element *FindSkinElementWithAncestorFallback(
        DirectUI::Element *tileRoot,
        DirectUI::Element *tileHeaderRoot,
        DirectUI::Element *parentElement,
        PCWSTR name,
        bool allowHeaderFallback)
    {
        DirectUI::Element *element = FindSkinElement(
            tileRoot, tileHeaderRoot, name, allowHeaderFallback);
        if (element)
        {
            return element;
        }

        ATOM id = StrToID_Original(name);
        if (!id)
        {
            return nullptr;
        }

        // More/Fewer details is outside idOperationTile on this shell build.
        // Search only the verified CreateTileElement parent chain; do not
        // broaden the lookup process-wide.
        DirectUI::Element *searchRoot = parentElement;
        for (int depth = 0; searchRoot && depth < 6; ++depth)
        {
            element = Element_FindDescendent_Original(searchRoot, id);
            if (element)
            {
                return element;
            }
            searchRoot = Element_GetParent_Original(searchRoot);
        }

        return nullptr;
    }

    bool IsLocalProgressControl(HWND window)
    {
        wchar_t name[64]{};
        return window && GetWindowThreadProcessId(window, nullptr) == GetCurrentThreadId() &&
               GetClassNameW(window, name, ARRAYSIZE(name)) &&
               lstrcmpiW(name, PROGRESS_CLASSW) == 0;
    }

    HWND NativeProgressHost(HWND progress)
    {
        if (!IsLocalProgressControl(progress))
            return nullptr;

        HWND host = GetAncestor(progress, GA_ROOT);
        wchar_t name[64]{};
        return host && GetWindowThreadProcessId(host, nullptr) == GetCurrentThreadId() &&
               GetClassNameW(host, name, ARRAYSIZE(name)) &&
               lstrcmpW(name, L"OperationStatusWindow") == 0 ? host : nullptr;
    }

    struct WindowLookupContext
    {
        unsigned long long eventId;
        HWND operationStatusWindow;
        bool ambiguous = false;
    };

    BOOL CALLBACK FindOperationStatusWindow(HWND window, LPARAM parameter)
    {
        auto *context = reinterpret_cast<WindowLookupContext *>(parameter);
        wchar_t className[64];
        int classNameLength =
            GetClassNameW(window, className, ARRAYSIZE(className));
        if (!classNameLength)
        {
            Wh_Log(L"eventId=%llu base-layout GetClassNameW failed hwnd=%p "
                   L"error=%lu",
                   context->eventId, reinterpret_cast<void *>(window),
                   GetLastError());
            return TRUE;
        }

        if (lstrcmpW(className, L"OperationStatusWindow") == 0)
        {
            if (context->operationStatusWindow)
            {
                context->ambiguous = true;
                return FALSE;
            }
            context->operationStatusWindow = window;
        }

        return TRUE;
    }

    int ScaleForDpi(int value, UINT dpi)
    {
        return MulDiv(value, static_cast<int>(dpi), USER_DEFAULT_SCREEN_DPI);
    }

    HWND FindCurrentThreadOperationStatusWindow(unsigned long long eventId)
    {
        WindowLookupContext context{eventId, nullptr};
        SetLastError(ERROR_SUCCESS);
        BOOL enumResult = EnumThreadWindows(
            GetCurrentThreadId(), FindOperationStatusWindow,
            reinterpret_cast<LPARAM>(&context));
        if (context.ambiguous)
        {
            Wh_Log(L"eventId=%llu circle ambiguous OperationStatusWindow tid=%lu",
                   eventId, GetCurrentThreadId());
            return nullptr;
        }
        if (!context.operationStatusWindow)
        {
            DWORD error = enumResult ? ERROR_NOT_FOUND : GetLastError();
            if (error == ERROR_SUCCESS)
            {
                error = ERROR_NOT_FOUND;
            }
            Wh_Log(L"eventId=%llu circle OperationStatusWindow lookup failed "
                   L"error=%lu",
                   eventId, error);
        }

        return context.operationStatusWindow;
    }

    void DestroyProgressCircle(OperationTileElement *tile);
    void PositionProgressCirclesForHost(HWND hostWindow, PCWSTR reason);
    void PositionInfoPanel(OperationTileElement *tile);
    void PositionFooterOverlay(OperationTileElement *tile);
    void InvalidateInfoPanelForTile(OperationTileElement *tile,
                                    bool notifyAnimation = true);
    void StopCurrentFileAnimation(HWND infoWindow);
    void ScheduleProgressCirclePosition(HWND hostWindow, PCWSTR reason);
    void HandleDeferredDisplaySnapshot(HWND hostWindow,
                                       unsigned long long transitionId);
    void ScheduleDeferredDisplaySnapshot(COperationStatusTile *owner,
                                         unsigned long long transitionId,
                                         bool requestedExpanded);
    bool ResizeOperationStatusWindowForMode(
        HWND hostWindow,
        bool expanded,
        unsigned long long transitionId);

    struct NativeProgressSnapshot
    {
        int position;
        int rangeLow;
        int rangeHigh;
        int percent;
        bool rangeValid;
    };

    NativeProgressSnapshot ReadNativeProgress(
        HWND progressWindow,
        int fallbackPercent);
    bool EnsureProgressCircle(
        OperationTileElement *tile,
        unsigned long long eventId,
        NativeProgressSnapshot const &progress);

    bool ApplyDisplayMode(COperationStatusTile *owner,
                          bool applyFinalHostGeometry,
                          unsigned long long transitionId = 0);
    void InitializeRegisteredDisplayMode(COperationStatusTile *owner);
    bool GetVerifiedCustomHostWindowHeight(HWND hostWindow,
                                           int nativeWindowHeight,
                                           int *targetWindowHeight,
                                           RECT const *placement = nullptr,
                                           int *targetTop = nullptr);
    bool GetTransferViewport(HWND hostWindow, TransferViewport *viewport);
    bool UpdateHostTransferViewport(HWND hostWindow);
    void ClearPendingHostGeometry(HWND hostWindow);
    bool VerifyPendingHostGeometry(HWND hostWindow, bool finalCheck);
    void SuspendHostTransferViewport(HWND hostWindow);
    bool DestroyHostTransferViewport(HWND hostWindow);
    void ForgetHostTransferViewport(HWND hostWindow);
    void FailHostTransferViewport(HWND hostWindow, PCWSTR reason);
    bool RouteTransferScrollMessage(HWND hostWindow, UINT message,
                                    WPARAM wParam, LPARAM lParam);
    bool IsHostInSpecialOperationState(HWND hostWindow);
    bool IsNormalPresentationHierarchyValidForHost(HWND hostWindow,
                                                   bool *stateAvailable);
    bool IsSingleNormalProgressTileForHost(OperationTileElement *tile,
                                           HWND hostWindow);
    void ApplyNativeDisplayRatesForHost(HWND hostWindow);
    void CancelDeferredDisplaySnapshotsForHost(HWND hostWindow);
    void CancelDeferredDisplaySnapshotsForTile(OperationTileElement *tile);
    HWND FindDescendantWindowByClass(HWND parent, PCWSTR className);
    HWND GetRegisteredCircleHost(OperationTileElement *tile);
    size_t GetRegisteredTileCountForHost(HWND hostWindow);
    void MarkHostForMeasuredMultiRate(HWND hostWindow)
    {
        if (!hostWindow)
        {
            return;
        }

        std::vector<OperationTileElement *> hostTiles;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState const &circle : g_circles)
            {
                if (circle.hostWindow == hostWindow && circle.tile)
                {
                    hostTiles.push_back(circle.tile);
                }
            }
        }

        if (hostTiles.size() < 2)
        {
            return;
        }

        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        for (TransferSummaryState &state : g_transferSummaries)
        {
            if (std::find(hostTiles.begin(), hostTiles.end(), state.tile) ==
                hostTiles.end())
            {
                continue;
            }

            // In a multi-operation host the Shell rate-calculator callbacks
            // share one UI thread and don't expose a stable tile identity.
            // Don't risk assigning one operation's native rate to another.
            // Use the event-derived per-owner rate from
            // UpdateRemainingItemsAndSize instead.
            state.preferMeasuredRate = true;
            state.nativeDisplayRateValid = false;
            state.nativeRateHistory.clear();
        }
    }

    bool GetMultiTileSlotBounds(
        OperationTileElement *tile,
        HWND hostWindow,
        int *slotTop,
        int *slotBottom);
    bool GetMultiTileSlotBounds(
        OperationTileElement *tile,
        TransferViewport const &viewport,
        int *slotTop,
        int *slotBottom);
    void RefreshDeleteLikeOperationKind(
        COperationStatusTile *owner,
        TransferSummaryState const &state);
    bool HostHasDeleteLikeOperation(HWND hostWindow);
    void MarkHostForMeasuredMultiRate(HWND hostWindow);

    LRESULT CALLBACK NativeProgressWindowSubclassProc(
        HWND window,
        UINT message,
        WPARAM wParam,
        LPARAM lParam,
        UINT_PTR subclassId,
        DWORD_PTR referenceData);

    int GetCircleProgress(HWND circleWindow)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        for (auto const &state : g_circles)
        {
            if (state.circleWindow == circleWindow)
            {
                return state.progressPercent;
            }
        }
        return 0;
    }

    void DrawProgressCircleFrame(HWND circleWindow,
                                 HDC deviceContext,
                                 RECT const &clientRect)
    {
        int width = clientRect.right - clientRect.left;
        int height = clientRect.bottom - clientRect.top;
        UINT dpi = GetDpiForWindow(circleWindow);
        if (!dpi)
        {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }

        ThemePalette theme = GetDrawingTheme(circleWindow);
        TypographyConfig const &type = ActiveTypography();

        Gdiplus::Graphics graphics(deviceContext);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

        Gdiplus::SolidBrush backgroundBrush(Gdiplus::Color(
            255, GetRValue(theme.background), GetGValue(theme.background),
            GetBValue(theme.background)));
        graphics.FillRectangle(&backgroundBrush, 0, 0, width, height);

        Gdiplus::REAL diameter =
            static_cast<Gdiplus::REAL>(ScaleForDpi(kCircleDiameter, dpi));
        Gdiplus::REAL ringLeft =
            (static_cast<Gdiplus::REAL>(width) - diameter) / 2.0f;
        Gdiplus::REAL ringTop =
            static_cast<Gdiplus::REAL>(ScaleForDpi(kCircleTop, dpi));
        Gdiplus::REAL strokeWidth = static_cast<Gdiplus::REAL>(
            ScaleForDpi(kCircleStrokeWidth, dpi));
        Gdiplus::RectF ringBounds(ringLeft + strokeWidth / 2.0f,
                                  ringTop + strokeWidth / 2.0f,
                                  diameter - strokeWidth,
                                  diameter - strokeWidth);

        Gdiplus::Pen inactivePen(
            Gdiplus::Color(255, GetRValue(theme.inactive),
                           GetGValue(theme.inactive),
                           GetBValue(theme.inactive)),
            strokeWidth);
        graphics.DrawEllipse(&inactivePen, ringBounds);

        int nativeProgress = GetCircleProgress(circleWindow);
        int displayProgress = std::clamp(nativeProgress, 0, 100);
        if (displayProgress > 0)
        {
            Gdiplus::Pen accentPen(
                Gdiplus::Color(255, GetRValue(theme.accent),
                               GetGValue(theme.accent),
                               GetBValue(theme.accent)),
                strokeWidth);
            accentPen.SetStartCap(Gdiplus::LineCapRound);
            accentPen.SetEndCap(Gdiplus::LineCapRound);
            graphics.DrawArc(&accentPen, ringBounds, -90.0f,
                             static_cast<Gdiplus::REAL>(displayProgress) *
                                 3.6f);
        }

        wchar_t percentageText[16];
        wsprintfW(percentageText, L"%d%%", displayProgress);
        Gdiplus::Font percentageFont(
            type.circleFont.c_str(),
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.circlePercentSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font percentageFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.circlePercentSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font labelFont(
            type.circleLabelFont.c_str(),
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.circleLabelSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font labelFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.circleLabelSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font *selectedPercentageFont =
            percentageFont.GetLastStatus() == Gdiplus::Ok
                ? &percentageFont
                : &percentageFallback;
        Gdiplus::Font *selectedLabelFont =
            labelFont.GetLastStatus() == Gdiplus::Ok ? &labelFont
                                                     : &labelFallback;

        Gdiplus::SolidBrush primaryBrush(Gdiplus::Color(
            255, GetRValue(theme.primaryText), GetGValue(theme.primaryText),
            GetBValue(theme.primaryText)));
        Gdiplus::SolidBrush secondaryBrush(Gdiplus::Color(
            255, GetRValue(theme.secondaryText),
            GetGValue(theme.secondaryText), GetBValue(theme.secondaryText)));
        Gdiplus::StringFormat centeredText;
        centeredText.SetAlignment(Gdiplus::StringAlignmentCenter);
        centeredText.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        Gdiplus::RectF percentageBounds(
            ringLeft, ringTop + diameter * 0.29f, diameter,
            static_cast<Gdiplus::REAL>(ScaleForDpi(42, dpi)));
        Gdiplus::RectF labelBounds(
            ringLeft, ringTop + diameter * 0.59f, diameter,
            static_cast<Gdiplus::REAL>(ScaleForDpi(24, dpi)));
        graphics.DrawString(percentageText, -1, selectedPercentageFont,
                            percentageBounds, &centeredText, &primaryBrush);
        if (ActiveElements().showCompleteLabel)
        {
            graphics.DrawString(L"Complete", -1, selectedLabelFont,
                                labelBounds, &centeredText,
                                &secondaryBrush);
        }
    }

    void PaintProgressCircle(HWND circleWindow)
    {
        PAINTSTRUCT paint;
        HDC paintDeviceContext = BeginPaint(circleWindow, &paint);
        if (!paintDeviceContext)
        {
            return;
        }

        RECT clientRect;
        if (!GetClientRect(circleWindow, &clientRect))
        {
            EndPaint(circleWindow, &paint);
            return;
        }
        int width = clientRect.right - clientRect.left;
        int height = clientRect.bottom - clientRect.top;
        if (width <= 0 || height <= 0)
        {
            EndPaint(circleWindow, &paint);
            return;
        }

        HDC memoryDeviceContext = CreateCompatibleDC(paintDeviceContext);
        HBITMAP backBuffer = memoryDeviceContext
                                 ? CreateCompatibleBitmap(
                                       paintDeviceContext, width, height)
                                 : nullptr;
        HGDIOBJ previousBitmap = backBuffer
                                     ? SelectObject(memoryDeviceContext,
                                                    backBuffer)
                                     : nullptr;
        if (memoryDeviceContext && backBuffer && previousBitmap &&
            previousBitmap != HGDI_ERROR)
        {
            DrawProgressCircleFrame(circleWindow, memoryDeviceContext,
                                    clientRect);
            if (!BitBlt(paintDeviceContext, 0, 0, width, height,
                        memoryDeviceContext, 0, 0, SRCCOPY))
            {
                DrawProgressCircleFrame(circleWindow, paintDeviceContext,
                                        clientRect);
            }
            SelectObject(memoryDeviceContext, previousBitmap);
        }
        else
        {
            DrawProgressCircleFrame(circleWindow, paintDeviceContext,
                                    clientRect);
        }

        if (backBuffer)
        {
            DeleteObject(backBuffer);
        }
        if (memoryDeviceContext)
        {
            DeleteDC(memoryDeviceContext);
        }

        EndPaint(circleWindow, &paint);
    }

    std::wstring ReadDirectUiText(DirectUI::Element *element)
    {
        if (!element || !Element_GetContentString_Optional ||
            !Value_Release_Original)
        {
            return {};
        }

        DirectUI::Value *valueToken = nullptr;
        PCWSTR text =
            Element_GetContentString_Optional(element, &valueToken);
        std::wstring copied = text ? std::wstring(text) : std::wstring{};
        if (valueToken)
        {
            Value_Release_Original(valueToken);
        }
        return copied;
    }

    void AppendDescriptionFragment(std::wstring *description,
                                   std::wstring const &fragment)
    {
        if (!description || fragment.empty())
        {
            return;
        }

        if (!description->empty() && description->back() != L' ' &&
            fragment.front() != L' ' && fragment.front() != L',' &&
            fragment.front() != L'.' && fragment.front() != L':')
        {
            description->push_back(L' ');
        }
        description->append(fragment);
    }

    std::wstring ReadNativeOperationDescription(
        TransferSummaryState const &state)
    {
        std::wstring description;
        const PCWSTR fragments[] = {
            L"eltStartText",
            L"eltFirstLocation",
            L"eltMiddleText",
            L"eltSecondLocation",
            L"eltEndText",
        };

        for (PCWSTR name : fragments)
        {
            DirectUI::Element *element = FindSkinElement(
                state.operationTileRoot, state.tileHeaderRoot, name, true);
            AppendDescriptionFragment(&description, ReadDirectUiText(element));
        }

        if (!description.empty())
        {
            return description;
        }

        // A missing optional getter must fail visually, not functionally.
        // Keep the fallback truthful without guessing Copy versus Move.
        if (state.deleteLikeKnown && state.deleteLike)
        {
            return state.totalItems == 1 ? L"Deleting 1 item"
                                         : L"Deleting items";
        }
        return L"File operation in progress";
    }

    struct InfoPanelSnapshot
    {
        int percent = 0;
        double displayedOverallPercent = 0.0;
        double displayedCurrentFilePercent = 0.0;
        bool currentFileProgressValid = false;
        unsigned long long completedBytes = 0;
        unsigned long long totalBytes = 0;
        unsigned long long completedItems = 0;
        unsigned long long totalItems = 0;
        bool bytesValid = false;
        bool itemsValid = false;
        double nativeRate = 0.0;
        bool nativeRateValid = false;
        bool expanded = false;
        bool displayModeKnown = false;
        bool deleteLike = false;
        bool paused = false;
        bool circleHovered = false;
        Gdiplus::REAL innerCircleAngle = 0.0f;
        std::wstring description;
        std::wstring descriptionStart;
        std::wstring firstLocation;
        std::wstring descriptionMiddle;
        std::wstring secondLocation;
        std::wstring descriptionEnd;
        std::wstring currentItemName;
        std::wstring timeRemainingLabel;
        std::wstring itemsRemainingLabel;
        std::vector<double> rateHistory;
    };

    bool GetInfoPanelSnapshot(HWND infoWindow,
                              InfoPanelSnapshot *snapshot,
                              bool circleOnly = false)
    {
        OperationTileElement *tile = nullptr;
        bool storedPaused = false;
        bool storedPausedKnown = false;
        CurrentFileAnimation animation{};
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [infoWindow](CircleState const &state)
                { return state.infoWindow == infoWindow; });
            if (it == g_circles.end())
            {
                return false;
            }
            tile = it->tile;
            snapshot->percent = std::clamp(it->progressPercent, 0, 100);
            storedPaused = it->paused;
            storedPausedKnown = it->pausedStateKnown;
            snapshot->circleHovered = it->circleHovered;
            if (g_settings.innerCircleBorder.style ==
                InnerCircleBorderStyle::AnimatedDashed)
            {
                snapshot->innerCircleAngle = it->innerCircleAnimation.AngleAt(
                    GetTickCount64(), g_settings.innerCircleBorder.rotationPeriod * 1000ULL);
            }
            animation = it->currentFileAnimation;

            snapshot->displayedOverallPercent =
                animation.overallInitialized
                    ? std::clamp(
                          animation.displayedOverallPercent,
                          0.0, 100.0)
                    : static_cast<double>(snapshot->percent);
        }

        // The per-tile state is authoritative after this operation's custom
        // Pause/Resume action succeeds. New tiles start running; never infer a
        // tile state from Explorer's localized or aggregate host caption.
        snapshot->paused = storedPausedKnown && storedPaused;
        if (circleOnly)
        {
            return true;
        }

        TransferSummaryState stateCopy{};
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it == g_transferSummaries.end())
            {
                return false;
            }
            stateCopy = *it;
        }

        snapshot->completedBytes = stateCopy.completedBytes;
        snapshot->totalBytes = stateCopy.totalBytes;
        if (stateCopy.resumedFromSpecialState && snapshot->totalBytes > 0 &&
            snapshot->completedBytes == 0 && snapshot->percent > 0)
        {
            long double estimated =
                static_cast<long double>(snapshot->totalBytes) *
                static_cast<long double>(snapshot->percent) / 100.0L;
            snapshot->completedBytes =
                static_cast<unsigned long long>(
                    std::clamp<long double>(
                        estimated, 0.0L,
                        static_cast<long double>(snapshot->totalBytes)));
        }
        snapshot->completedItems = stateCopy.completedItems;
        snapshot->totalItems = stateCopy.totalItems;
        snapshot->bytesValid = stateCopy.bytesValid;
        // A newly observed identity renders zero even if its animation-start
        // message hasn't been dispatched yet. Never show the previous file.
        if (animation.identityValid &&
            animation.fileStartBytes == stateCopy.currentFileStartBytes &&
            animation.fileSize == stateCopy.currentFileSize)
        {
            double realCurrentFilePercent = 0.0;

            if (stateCopy.currentFileSize > 0)
            {
                long double rawPercent =
                    static_cast<long double>(
                        stateCopy.currentFileCompletedBytes) *
                    100.0L /
                    static_cast<long double>(
                        stateCopy.currentFileSize);

                realCurrentFilePercent =
                    static_cast<double>(
                        std::clamp<long double>(
                            rawPercent, 0.0L, 100.0L));
            }

            snapshot->displayedCurrentFilePercent =
                std::min(
                    animation.displayedPercent,
                    realCurrentFilePercent);
        }
        snapshot->currentFileProgressValid =
            stateCopy.currentFileProgressValid;
        snapshot->itemsValid = stateCopy.itemsValid;
        bool useMeasuredRate =
            stateCopy.preferMeasuredRate &&
            stateCopy.measuredDisplayRateValid;
        if (useMeasuredRate)
        {
            snapshot->nativeRate = stateCopy.measuredDisplayRate;
            snapshot->nativeRateValid = true;
        }
        else if (stateCopy.nativeDisplayRateValid)
        {
            snapshot->nativeRate = stateCopy.nativeDisplayRate;
            snapshot->nativeRateValid = true;
        }
        else
        {
            snapshot->nativeRate = stateCopy.measuredDisplayRate;
            snapshot->nativeRateValid =
                stateCopy.measuredDisplayRateValid;
        }
        snapshot->expanded = stateCopy.expanded;
        snapshot->displayModeKnown = stateCopy.displayModeKnown;
        snapshot->deleteLike =
            stateCopy.deleteLikeKnown && stateCopy.deleteLike;
        snapshot->rateHistory = stateCopy.nativeRateHistory;
        // DirectUI is queried only on this UI thread and its returned buffer is
        // copied immediately. No native string pointer crosses a paint pass.
        snapshot->description = ReadNativeOperationDescription(stateCopy);

        // Preserve Explorer's semantic description fragments separately.
        // The source and destination locations are rendered with the accent
        // link treatment, while the surrounding sentence stays secondary.
        auto readDescriptionFragment = [&stateCopy](PCWSTR name)
        {
            DirectUI::Element *element = FindSkinElement(
                stateCopy.operationTileRoot, stateCopy.tileHeaderRoot,
                name, true);
            return ReadDirectUiText(element);
        };
        snapshot->descriptionStart =
            readDescriptionFragment(L"eltStartText");
        snapshot->firstLocation =
            readDescriptionFragment(L"eltFirstLocation");
        snapshot->descriptionMiddle =
            readDescriptionFragment(L"eltMiddleText");
        snapshot->secondLocation =
            readDescriptionFragment(L"eltSecondLocation");
        snapshot->descriptionEnd =
            readDescriptionFragment(L"eltEndText");
        snapshot->timeRemainingLabel =
            readDescriptionFragment(L"eltTimeRemainingLabel");
        snapshot->itemsRemainingLabel =
            readDescriptionFragment(L"eltItemsRemainingLabel");
        if (snapshot->timeRemainingLabel.empty())
        {
            snapshot->timeRemainingLabel = L"Time remaining:";
        }
        if (snapshot->itemsRemainingLabel.empty())
        {
            snapshot->itemsRemainingLabel = L"Items remaining:";
        }
        if (snapshot->expanded)
        {
            DirectUI::Element *currentItem = FindSkinElement(
                stateCopy.operationTileRoot, stateCopy.tileHeaderRoot,
                L"eltItemName", false);
            snapshot->currentItemName = ReadDirectUiText(currentItem);
        }
        return true;
    }

    void FormatRemainingTime(InfoPanelSnapshot const &snapshot,
                             wchar_t *buffer,
                             size_t bufferLength)
    {
        if (!buffer || !bufferLength)
        {
            return;
        }

        if (snapshot.deleteLike && snapshot.itemsValid &&
            snapshot.totalItems <= snapshot.completedItems)
        {
            lstrcpynW(buffer, L"0s", static_cast<int>(bufferLength));
            return;
        }
        if (!snapshot.deleteLike && snapshot.bytesValid &&
            snapshot.totalBytes <= snapshot.completedBytes)
        {
            lstrcpynW(buffer, L"0s", static_cast<int>(bufferLength));
            return;
        }

        if (!snapshot.nativeRateValid)
        {
            lstrcpynW(buffer, L"Calculating...",
                      static_cast<int>(bufferLength));
            return;
        }

        double secondsDouble = 0.0;
        if (snapshot.deleteLike)
        {
            if (!snapshot.itemsValid || snapshot.nativeRate < 0.01 ||
                snapshot.totalItems < snapshot.completedItems)
            {
                lstrcpynW(buffer, L"Calculating...",
                          static_cast<int>(bufferLength));
                return;
            }
            secondsDouble =
                static_cast<double>(snapshot.totalItems -
                                    snapshot.completedItems) /
                snapshot.nativeRate;
        }
        else
        {
            if (!snapshot.bytesValid || snapshot.nativeRate < 1.0 ||
                snapshot.totalBytes < snapshot.completedBytes)
            {
                lstrcpynW(buffer, L"Calculating...",
                          static_cast<int>(bufferLength));
                return;
            }
            secondsDouble =
                static_cast<double>(snapshot.totalBytes -
                                    snapshot.completedBytes) /
                snapshot.nativeRate;
        }
        unsigned long long seconds =
            static_cast<unsigned long long>(
                std::max(0.0, std::ceil(secondsDouble)));

        if (seconds < 60)
        {
            std::swprintf(buffer, bufferLength, L"%llus", seconds);
        }
        else if (seconds < 3600)
        {
            unsigned long long minutes = seconds / 60;
            unsigned long long remainder = seconds % 60;
            if (remainder)
            {
                std::swprintf(buffer, bufferLength, L"%llum %llus",
                              minutes, remainder);
            }
            else
            {
                std::swprintf(buffer, bufferLength, L"%llum", minutes);
            }
        }
        else
        {
            unsigned long long hours = seconds / 3600;
            unsigned long long minutes = (seconds % 3600) / 60;
            std::swprintf(buffer, bufferLength, L"%lluh %llum",
                          hours, minutes);
        }
    }

    void FillCapsule(Gdiplus::Graphics &graphics,
                     Gdiplus::Brush &brush,
                     Gdiplus::REAL x,
                     Gdiplus::REAL y,
                     Gdiplus::REAL width,
                     Gdiplus::REAL height)
    {
        if (width <= 0.0f || height <= 0.0f)
        {
            return;
        }

        // For very short progress values, keep the fill visually rounded
        // instead of producing a square sliver. Normal-width bars use true
        // semicircular end caps.
        if (width <= height)
        {
            graphics.FillEllipse(&brush, x, y, width, height);
            return;
        }

        Gdiplus::REAL radius = height / 2.0f;
        Gdiplus::GraphicsPath path;
        path.AddArc(x, y, height, height, 90.0f, 180.0f);
        path.AddLine(x + radius, y, x + width - radius, y);
        path.AddArc(x + width - height, y, height, height, 270.0f, 180.0f);
        path.AddLine(x + width - radius, y + height, x + radius, y + height);
        path.CloseFigure();
        graphics.FillPath(&brush, &path);
    }

    void GetInfoPanelPauseRect(HWND infoWindow, RECT *pauseRect);
    void GetInfoPanelCancelRect(HWND infoWindow, RECT *cancelRect);

    void SetCircleHoverState(HWND infoWindow, bool hovered)
    {
        if (!infoWindow || !IsWindow(infoWindow))
        {
            return;
        }

        OperationTileElement *tile = nullptr;
        bool changed = false;
        bool paused = false;

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);

            auto it = std::find_if(
                g_circles.begin(),
                g_circles.end(),
                [infoWindow](CircleState const &state)
                {
                    return state.infoWindow == infoWindow;
                });

            if (it == g_circles.end())
            {
                return;
            }

            tile = it->tile;
            paused =
                it->pausedStateKnown &&
                it->paused;

            if (it->circleHovered != hovered)
            {
                it->circleHovered = hovered;
                changed = true;
            }
        }

        if (changed)
        {
            if (hovered)
            {
                SetTimer(
                    infoWindow,
                    kCircleHoverAnimationTimer,
                    kCircleHoverAnimationIntervalMs,
                    nullptr);
            }
            else if (paused)
            {
                SetTimer(
                    infoWindow,
                    kCircleHoverAnimationTimer,
                    kPausedBreathingIntervalMs,
                    nullptr);
            }
            else
            {
                KillTimer(
                    infoWindow,
                    kCircleHoverAnimationTimer);
            }

            if (tile)
            {
                InvalidateInfoPanelForTile(tile, false);
            }
        }
    }
    void ClearCircleHoverStatesForHost(HWND hostWindow)
    {
        if (!hostWindow)
        {
            return;
        }

        std::vector<HWND> infoWindows;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState const &state : g_circles)
            {
                if (state.hostWindow == hostWindow &&
                    state.infoWindow)
                {
                    infoWindows.push_back(state.infoWindow);
                }
            }
        }

        for (HWND infoWindow : infoWindows)
        {
            SetCircleHoverState(infoWindow, false);
        }
    }

    Gdiplus::RectF GetEmbeddedCircleBounds(UINT dpi)
    {
        auto diameter = static_cast<Gdiplus::REAL>(ScaleForDpi(kCircleDiameter, dpi));
        auto columnWidth = static_cast<Gdiplus::REAL>(ScaleForDpi(kCircleColumnWidth, dpi));
        return {(columnWidth - diameter) / 2.0f + ScaleForDpi(ActiveLayout().circleXOffset, dpi),
                static_cast<Gdiplus::REAL>(ScaleForDpi(kCircleHostY + kCircleTop, dpi)),
                diameter, diameter};
    }

    RECT GetEmbeddedCirclePaintBounds(UINT dpi)
    {
        auto bounds = GetEmbeddedCircleBounds(dpi);
        // Include antialias coverage at the edge of the circle.
        return {static_cast<LONG>(std::floor(bounds.X)) - 1,
                static_cast<LONG>(std::floor(bounds.Y)) - 1,
                static_cast<LONG>(std::ceil(bounds.GetRight())) + 1,
                static_cast<LONG>(std::ceil(bounds.GetBottom())) + 1};
    }

    bool IsInnerCircleAnimationEnabled()
    {
        auto const &border = g_settings.innerCircleBorder;
        return border.style == InnerCircleBorderStyle::AnimatedDashed &&
               border.gap > 0 && ActiveElements().showCircle;
    }

    bool IsEmbeddedCircleOnlyPaint(RECT const &dirty, UINT dpi)
    {
        if (IsRectEmpty(&dirty))
            return false;

        RECT bounds = GetEmbeddedCirclePaintBounds(dpi);
        // The body begins to the right of the ring and the graph below it.
        return dirty.left >= bounds.left && dirty.top >= bounds.top &&
               dirty.right <= bounds.right && dirty.bottom <= bounds.bottom &&
               dirty.right < ScaleForDpi(kReservedLeftWidth + ActiveLayout().infoXOffset, dpi) &&
               dirty.bottom < ScaleForDpi(kInfoPanelTop, dpi) + ScaleForDpi(kInfoPanelChartTop, dpi);
    }

    Gdiplus::REAL InnerCircleArcSweep(Gdiplus::REAL radius,
                                      Gdiplus::REAL gap,
                                      int segments,
                                      Gdiplus::REAL minimumArcLength)
    {
        constexpr Gdiplus::REAL radiansToDegrees = 57.29577951308232f;
        Gdiplus::REAL pitch = 360.0f / segments;
        // Preserve at least one DIP of arc, or half the pitch for tiny rings.
        Gdiplus::REAL minimumSweep = std::min(
            pitch / 2.0f, minimumArcLength * radiansToDegrees / radius);
        return pitch - std::min(gap * radiansToDegrees / radius, pitch - minimumSweep);
    }

    bool CircleTextFits(Gdiplus::Graphics &graphics, PCWSTR text,
                        Gdiplus::Font const *font, Gdiplus::RectF const &layout,
                        Gdiplus::REAL centerX, Gdiplus::REAL centerY,
                        Gdiplus::REAL clearRadius)
    {
        Gdiplus::RectF measured{};
        if (graphics.MeasureString(text, -1, font, Gdiplus::PointF(), &measured) !=
            Gdiplus::Ok)
        {
            return false;
        }
        auto x = std::abs(layout.X + layout.Width / 2.0f - centerX) + measured.Width / 2.0f;
        auto y = std::abs(layout.Y + layout.Height / 2.0f - centerY) + measured.Height / 2.0f;
        return x * x + y * y <= clearRadius * clearRadius;
    }

    void DrawInnerCircleBorder(Gdiplus::Graphics &graphics, UINT dpi,
                               ThemePalette const &theme, Gdiplus::RectF const &ringBounds,
                               Gdiplus::REAL strokeWidth, Gdiplus::REAL angle,
                               PCWSTR percentageText, Gdiplus::Font const *percentageFont,
                               Gdiplus::RectF const &percentageBounds,
                               Gdiplus::Font const *labelFont, Gdiplus::RectF const &labelBounds)
    {
        auto const &border = g_settings.innerCircleBorder;
        Gdiplus::REAL scale = static_cast<Gdiplus::REAL>(dpi) / USER_DEFAULT_SCREEN_DPI;
        Gdiplus::REAL thickness = border.thickness * scale;
        Gdiplus::REAL radius = ringBounds.Width / 2.0f - strokeWidth / 2.0f -
                               border.spacing * scale - thickness / 2.0f;
        Gdiplus::REAL clearRadius = radius - thickness / 2.0f - scale;
        Gdiplus::REAL centerX = ringBounds.X + ringBounds.Width / 2.0f;
        Gdiplus::REAL centerY = ringBounds.Y + ringBounds.Height / 2.0f;
        // Large fonts or tightly spaced rings can leave too little room.
        // Keep the existing text and the requested ring geometry intact.
        if (clearRadius <= 0.0f ||
            !CircleTextFits(graphics, percentageText, percentageFont, percentageBounds,
                            centerX, centerY, clearRadius) ||
            (ActiveElements().showCompleteLabel &&
             !CircleTextFits(graphics, L"Complete", labelFont, labelBounds,
                             centerX, centerY, clearRadius)))
        {
            return;
        }

        Gdiplus::RectF bounds(centerX - radius, centerY - radius,
                              2.0f * radius, 2.0f * radius);
        BYTE alpha = static_cast<BYTE>(MulDiv(border.opacity, 255, 100));
        Gdiplus::Pen pen(Gdiplus::Color(alpha, GetRValue(theme.accent),
                                        GetGValue(theme.accent), GetBValue(theme.accent)),
                         thickness);
        if (border.style == InnerCircleBorderStyle::Solid || border.gap == 0)
        {
            graphics.DrawEllipse(&pen, bounds);
            return;
        }

        pen.SetStartCap(Gdiplus::LineCapFlat);
        pen.SetEndCap(Gdiplus::LineCapFlat);
        Gdiplus::REAL pitch = 360.0f / border.segments;
        Gdiplus::REAL sweep = InnerCircleArcSweep(radius, border.gap * scale,
                                                  border.segments, scale);
        Gdiplus::REAL start = -90.0f + (pitch - sweep) / 2.0f + angle;
        for (int segment = 0; segment < border.segments; ++segment)
        {
            graphics.DrawArc(&pen, bounds, start + segment * pitch, sweep);
        }
    }

    void DrawEmbeddedProgressCircle(Gdiplus::Graphics &graphics,
                                    UINT dpi,
                                    double displayProgress,
                                    ThemePalette const &theme,
                                    TypographyConfig const &type,
                                    bool paused = false,
                                    bool hovered = false,
                                    Gdiplus::REAL innerCircleAngle = 0.0f)
    {
        if (!ActiveElements().showCircle)
        {
            return;
        }

        // The progress ring is intentionally rendered into the SAME buffered
        // presentation HWND as the rest of the normal-operation content.
        // Older 0.12 builds used a separate sibling child HWND for the ring;
        // Explorer could restack OperationTileHost between the siblings while
        // moving or transitioning More/Fewer, making the ring flicker or
        // disappear. One surface means one Z-order owner and one paint pass.
        auto circleBounds = GetEmbeddedCircleBounds(dpi);
        Gdiplus::REAL diameter = circleBounds.Width;
        Gdiplus::REAL ringLeft = circleBounds.X;
        Gdiplus::REAL ringTop = circleBounds.Y;
        Gdiplus::REAL strokeWidth = static_cast<Gdiplus::REAL>(
            ScaleForDpi(kCircleStrokeWidth, dpi));
        Gdiplus::RectF ringBounds(
            ringLeft + strokeWidth / 2.0f,
            ringTop + strokeWidth / 2.0f,
            diameter - strokeWidth,
            diameter - strokeWidth);

        Gdiplus::Pen inactivePen(
            Gdiplus::Color(255, GetRValue(theme.inactive),
                           GetGValue(theme.inactive),
                           GetBValue(theme.inactive)),
            strokeWidth);
        graphics.DrawEllipse(&inactivePen, ringBounds);

        displayProgress = std::clamp(displayProgress, 0.0, 100.0);
        if (displayProgress > 0.0)
        {
            Gdiplus::Pen accentPen(
                Gdiplus::Color(255, GetRValue(theme.accent),
                               GetGValue(theme.accent),
                               GetBValue(theme.accent)),
                strokeWidth);
            accentPen.SetStartCap(Gdiplus::LineCapRound);
            accentPen.SetEndCap(Gdiplus::LineCapRound);
            graphics.DrawArc(&accentPen, ringBounds, -90.0f,
                             static_cast<Gdiplus::REAL>(displayProgress) *
                                 3.6f);
        }

        int displayProgressText = std::clamp(
            static_cast<int>(displayProgress + 0.5),
            0, 100);

        wchar_t percentageText[16]{};
        wsprintfW(percentageText, L"%d%%", displayProgressText);

        Gdiplus::Font percentageFont(
            type.circleFont.c_str(),
            static_cast<Gdiplus::REAL>(
                ScaleForDpi(type.circlePercentSize, dpi)),
            Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font percentageFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(
                ScaleForDpi(type.circlePercentSize, dpi)),
            Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
        Gdiplus::Font labelFont(
            type.circleLabelFont.c_str(),
            static_cast<Gdiplus::REAL>(
                ScaleForDpi(type.circleLabelSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font labelFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(
                ScaleForDpi(type.circleLabelSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font *selectedPercentageFont =
            percentageFont.GetLastStatus() == Gdiplus::Ok
                ? &percentageFont
                : &percentageFallback;
        Gdiplus::Font *selectedLabelFont =
            labelFont.GetLastStatus() == Gdiplus::Ok
                ? &labelFont
                : &labelFallback;

        Gdiplus::SolidBrush primaryBrush(Gdiplus::Color(
            255, GetRValue(theme.primaryText), GetGValue(theme.primaryText),
            GetBValue(theme.primaryText)));
        Gdiplus::SolidBrush secondaryBrush(Gdiplus::Color(
            255, GetRValue(theme.secondaryText),
            GetGValue(theme.secondaryText), GetBValue(theme.secondaryText)));
        Gdiplus::StringFormat centeredText;
        centeredText.SetAlignment(Gdiplus::StringAlignmentCenter);
        centeredText.SetLineAlignment(Gdiplus::StringAlignmentCenter);

        Gdiplus::RectF percentageBounds(
            ringLeft, ringTop + diameter * 0.29f, diameter,
            static_cast<Gdiplus::REAL>(ScaleForDpi(42, dpi)));
        Gdiplus::RectF labelBounds(
            ringLeft, ringTop + diameter * 0.59f, diameter,
            static_cast<Gdiplus::REAL>(ScaleForDpi(24, dpi)));
        if (g_settings.innerCircleBorder.style != InnerCircleBorderStyle::Off)
        {
            DrawInnerCircleBorder(graphics, dpi, theme, ringBounds, strokeWidth,
                                  innerCircleAngle, percentageText,
                                  selectedPercentageFont, percentageBounds,
                                  selectedLabelFont, labelBounds);
        }
        // ------------------------------------------------------------
        // INTERACTIVE CIRCLE CENTER
        // ------------------------------------------------------------

        constexpr double kInteractionPi =
            3.14159265358979323846;

        double interactionPhase =
            static_cast<double>(
                GetTickCount64() % 800) /
            800.0;

        double interactionWave =
            0.5 -
            0.5 * std::cos(
                      interactionPhase *
                      2.0 *
                      kInteractionPi);

        Gdiplus::REAL centerX =
            ringLeft + diameter / 2.0f;

        Gdiplus::REAL centerY =
            ringTop + diameter / 2.0f;

        if (!paused && !hovered)
        {
            // Normal running state: use the original clean presentation.
            graphics.DrawString(
                percentageText,
                -1,
                selectedPercentageFont,
                percentageBounds,
                &centeredText,
                &primaryBrush);

            if (ActiveElements().showCompleteLabel)
            {
                graphics.DrawString(
                    L"Complete",
                    -1,
                    selectedLabelFont,
                    labelBounds,
                    &centeredText,
                    &secondaryBrush);
            }
        }
        else if (!paused && hovered)
        {
            // Hover state: show only the Pause affordance.
            Gdiplus::REAL iconScale =
                static_cast<Gdiplus::REAL>(
                    1.0 +
                    interactionWave * 0.08);

            Gdiplus::REAL halfHeight =
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(20, dpi)) *
                iconScale;

            Gdiplus::REAL separation =
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(9, dpi)) *
                iconScale;

            BYTE outerGlowAlpha =
                static_cast<BYTE>(
                    22 +
                    interactionWave * 14);

            BYTE innerGlowAlpha =
                static_cast<BYTE>(
                    44 +
                    interactionWave * 22);

            BYTE foregroundAlpha =
                static_cast<BYTE>(
                    165 +
                    interactionWave * 18);

            Gdiplus::Pen pauseOuterGlow(
                Gdiplus::Color(
                    outerGlowAlpha,
                    GetRValue(theme.accent),
                    GetGValue(theme.accent),
                    GetBValue(theme.accent)),
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(15, dpi)));

            pauseOuterGlow.SetStartCap(
                Gdiplus::LineCapRound);
            pauseOuterGlow.SetEndCap(
                Gdiplus::LineCapRound);

            Gdiplus::Pen pauseInnerGlow(
                Gdiplus::Color(
                    innerGlowAlpha,
                    GetRValue(theme.primaryText),
                    GetGValue(theme.primaryText),
                    GetBValue(theme.primaryText)),
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(12, dpi)));

            pauseInnerGlow.SetStartCap(
                Gdiplus::LineCapRound);
            pauseInnerGlow.SetEndCap(
                Gdiplus::LineCapRound);

            Gdiplus::Pen pausePen(
                Gdiplus::Color(
                    foregroundAlpha,
                    GetRValue(theme.primaryText),
                    GetGValue(theme.primaryText),
                    GetBValue(theme.primaryText)),
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(10, dpi)));

            pausePen.SetStartCap(
                Gdiplus::LineCapRound);
            pausePen.SetEndCap(
                Gdiplus::LineCapRound);

            auto drawPauseBars =
                [&](Gdiplus::Pen *pen)
            {
                graphics.DrawLine(
                    pen,
                    centerX - separation,
                    centerY - halfHeight,
                    centerX - separation,
                    centerY + halfHeight);

                graphics.DrawLine(
                    pen,
                    centerX + separation,
                    centerY - halfHeight,
                    centerX + separation,
                    centerY + halfHeight);
            };

            drawPauseBars(&pauseOuterGlow);
            drawPauseBars(&pauseInnerGlow);
            drawPauseBars(&pausePen);
        }
        else
        {
            // Paused operation.
            // Away from the mouse this is a STATE indicator:
            // Pause icon + "Paused". Hover changes the whole center
            // immediately into the available ACTION: Play + "Resume".
            if (!hovered)
            {
                Gdiplus::REAL iconScale =
                    static_cast<Gdiplus::REAL>(
                        0.88 + interactionWave * 0.16);

                Gdiplus::REAL pauseCenterY =
                    centerY -
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(5, dpi));

                Gdiplus::REAL halfHeight =
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(18, dpi)) *
                    iconScale;

                Gdiplus::REAL barOffset =
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(7, dpi)) *
                    iconScale;

                BYTE outerGlowAlpha =
                    static_cast<BYTE>(
                        22 + interactionWave * 30);

                Gdiplus::Pen pauseOuterGlow(
                    Gdiplus::Color(
                        outerGlowAlpha,
                        GetRValue(theme.accent),
                        GetGValue(theme.accent),
                        GetBValue(theme.accent)),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(10, dpi)));

                pauseOuterGlow.SetStartCap(
                    Gdiplus::LineCapRound);
                pauseOuterGlow.SetEndCap(
                    Gdiplus::LineCapRound);

                Gdiplus::Pen pausePen(
                    Gdiplus::Color(
                        225,
                        GetRValue(theme.primaryText),
                        GetGValue(theme.primaryText),
                        GetBValue(theme.primaryText)),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(7, dpi)));

                pausePen.SetStartCap(
                    Gdiplus::LineCapRound);
                pausePen.SetEndCap(
                    Gdiplus::LineCapRound);

                auto drawPausedBars =
                    [&](Gdiplus::Pen *pen)
                {
                    graphics.DrawLine(
                        pen,
                        centerX - barOffset,
                        pauseCenterY - halfHeight,
                        centerX - barOffset,
                        pauseCenterY + halfHeight);

                    graphics.DrawLine(
                        pen,
                        centerX + barOffset,
                        pauseCenterY - halfHeight,
                        centerX + barOffset,
                        pauseCenterY + halfHeight);
                };

                drawPausedBars(&pauseOuterGlow);
                drawPausedBars(&pausePen);

                if (ActiveElements().showCompleteLabel)
                {
                    Gdiplus::Font pausedFont(
                        type.circleLabelFont.c_str(),
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(
                                type.circleLabelSize + 1,
                                dpi)),
                        Gdiplus::FontStyleBold,
                        Gdiplus::UnitPixel);

                    Gdiplus::Font pausedFallback(
                        L"Segoe UI",
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(
                                type.circleLabelSize + 1,
                                dpi)),
                        Gdiplus::FontStyleBold,
                        Gdiplus::UnitPixel);

                    Gdiplus::Font *selectedPausedFont =
                        pausedFont.GetLastStatus() == Gdiplus::Ok
                            ? &pausedFont
                            : &pausedFallback;

                    Gdiplus::RectF pausedBounds(
                        ringLeft,
                        ringTop + diameter * 0.70f,
                        diameter,
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(21, dpi)));

                    Gdiplus::SolidBrush pausedBrush(
                        Gdiplus::Color(
                            210,
                            GetRValue(theme.primaryText),
                            GetGValue(theme.primaryText),
                            GetBValue(theme.primaryText)));

                    graphics.DrawString(
                        L"Paused",
                        -1,
                        selectedPausedFont,
                        pausedBounds,
                        &centeredText,
                        &pausedBrush);
                }
            }
            else
            {
                // Hover is an immediate action preview.
                // No interpolation: icon and text change together.
                Gdiplus::REAL playScale =
                    static_cast<Gdiplus::REAL>(
                        0.94 + interactionWave * 0.12);

                Gdiplus::REAL playCenterY =
                    centerY -
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(5, dpi));

                Gdiplus::REAL halfHeight =
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(23, dpi)) *
                    playScale;

                Gdiplus::REAL halfWidth =
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(19, dpi)) *
                    playScale;

                Gdiplus::PointF playPoints[3] =
                    {
                        {centerX - halfWidth * 0.58f,
                         playCenterY - halfHeight},
                        {centerX - halfWidth * 0.58f,
                         playCenterY + halfHeight},
                        {centerX + halfWidth,
                         playCenterY}};

                Gdiplus::Pen playOuterGlow(
                    Gdiplus::Color(
                        static_cast<BYTE>(
                            32 + interactionWave * 28),
                        GetRValue(theme.accent),
                        GetGValue(theme.accent),
                        GetBValue(theme.accent)),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(10, dpi)));

                playOuterGlow.SetLineJoin(
                    Gdiplus::LineJoinRound);

                graphics.DrawPolygon(
                    &playOuterGlow,
                    playPoints,
                    ARRAYSIZE(playPoints));

                Gdiplus::Pen playInnerGlow(
                    Gdiplus::Color(
                        static_cast<BYTE>(
                            60 + interactionWave * 28),
                        GetRValue(theme.primaryText),
                        GetGValue(theme.primaryText),
                        GetBValue(theme.primaryText)),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(5, dpi)));

                playInnerGlow.SetLineJoin(
                    Gdiplus::LineJoinRound);

                graphics.DrawPolygon(
                    &playInnerGlow,
                    playPoints,
                    ARRAYSIZE(playPoints));

                Gdiplus::SolidBrush playBrush(
                    Gdiplus::Color(
                        230,
                        GetRValue(theme.primaryText),
                        GetGValue(theme.primaryText),
                        GetBValue(theme.primaryText)));

                graphics.FillPolygon(
                    &playBrush,
                    playPoints,
                    ARRAYSIZE(playPoints));

                Gdiplus::Pen playRoundedEdge(
                    Gdiplus::Color(
                        230,
                        GetRValue(theme.primaryText),
                        GetGValue(theme.primaryText),
                        GetBValue(theme.primaryText)),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(4, dpi)));

                playRoundedEdge.SetLineJoin(
                    Gdiplus::LineJoinRound);

                graphics.DrawPolygon(
                    &playRoundedEdge,
                    playPoints,
                    ARRAYSIZE(playPoints));

                Gdiplus::Pen playHighlight(
                    Gdiplus::Color(
                        110,
                        255,
                        255,
                        255),
                    static_cast<Gdiplus::REAL>(
                        ScaleForDpi(1, dpi)));

                playHighlight.SetLineJoin(
                    Gdiplus::LineJoinRound);

                graphics.DrawPolygon(
                    &playHighlight,
                    playPoints,
                    ARRAYSIZE(playPoints));

                if (ActiveElements().showCompleteLabel)
                {
                    Gdiplus::Font resumeFont(
                        type.circleLabelFont.c_str(),
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(
                                type.circleLabelSize + 1,
                                dpi)),
                        Gdiplus::FontStyleBold,
                        Gdiplus::UnitPixel);

                    Gdiplus::Font resumeFallback(
                        L"Segoe UI",
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(
                                type.circleLabelSize + 1,
                                dpi)),
                        Gdiplus::FontStyleBold,
                        Gdiplus::UnitPixel);

                    Gdiplus::Font *selectedResumeFont =
                        resumeFont.GetLastStatus() == Gdiplus::Ok
                            ? &resumeFont
                            : &resumeFallback;

                    Gdiplus::RectF resumeBounds(
                        ringLeft,
                        ringTop + diameter * 0.70f,
                        diameter,
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(21, dpi)));

                    Gdiplus::SolidBrush resumeBrush(
                        Gdiplus::Color(
                            210,
                            GetRValue(theme.primaryText),
                            GetGValue(theme.primaryText),
                            GetBValue(theme.primaryText)));

                    graphics.DrawString(
                        L"Resume",
                        -1,
                        selectedResumeFont,
                        resumeBounds,
                        &centeredText,
                        &resumeBrush);
                }
            }
        }
    }

    // Adapted from steveji2021's PR #10 (GPL-3.0). Only the paint snapshot
    // changes. DirectUI text and native operation identities stay untouched.
    struct HeaderFragment
    {
        std::wstring &text;
        bool link;
        float gap = 0;
        float width = 0;
    };

    // Split only between UTF-16 scalars. Keep common combining marks,
    // variation selectors, emoji modifiers and joined emoji together.
    std::vector<size_t> LocationBoundaries(std::wstring const &name)
    {
        if (name.empty() || name.size() > INT_MAX)
            return {};
        std::vector<WORD> types(name.size());
        if (!GetStringTypeW(CT_CTYPE3, name.data(), static_cast<int>(name.size()),
                            types.data()))
            return {};

        std::vector<size_t> boundaries{0};
        bool joinNext = false;
        bool flagStart = false;
        for (size_t i = 0; i < name.size();)
        {
            size_t start = i;
            unsigned ch = name[i++];
            if (IS_HIGH_SURROGATE(ch) && i < name.size() && IS_LOW_SURROGATE(name[i]))
            {
                ch = 0x10000 + ((ch - 0xD800) << 10) + (name[i++] - 0xDC00);
            }
            bool regional = ch >= 0x1F1E6 && ch <= 0x1F1FF;
            bool attached = (regional && flagStart) ||
                            (types[start] & (C3_NONSPACING | C3_VOWELMARK)) ||
                            ch == 0x200D || (ch >= 0xFE00 && ch <= 0xFE0F) ||
                            (ch >= 0x1F3FB && ch <= 0x1F3FF) ||
                            (ch >= 0xE0100 && ch <= 0xE01EF);
            if (start && !attached && !joinNext)
                boundaries.push_back(start);
            joinNext = ch == 0x200D;
            flagStart = regional && !flagStart;
        }
        boundaries.push_back(name.size());
        return boundaries;
    }

    template<typename Measure>
    bool FitLocation(HeaderFragment &part, float limit, Measure const &measure)
    {
        if (part.width <= limit || part.text.empty())
            return true;
        std::wstring best = L"\u2026";
        float width = measure(best, true);
        if (width <= 0 || width > limit)
            return false;

        auto cuts = LocationBoundaries(part.text);
        if (cuts.empty())
            return false;

        size_t low = 0, high = cuts.size() - 1;
        while (low + 1 < high)
        {
            size_t count = low + (high - low) / 2;
            size_t left = cuts[(count + 1) / 2];
            size_t right = cuts[cuts.size() - 1 - count / 2];
            auto candidate = part.text.substr(0, left) + L"\u2026" +
                             part.text.substr(right);
            float measured = measure(candidate, true);
            if (measured <= 0)
                return false;
            if (measured <= limit)
            {
                best = std::move(candidate);
                width = measured;
                low = count;
            }
            else
                high = count;
        }
        part.text = std::move(best);
        part.width = width;
        return true;
    }

    template<typename Measure>
    bool FitHeaderFragments(HeaderFragment (&parts)[5], float budget,
                            Measure const &measure)
    {
        bool any = false;
        float space = measure(L" ", false);
        for (auto &part : parts)
        {
            part.gap = part.width = 0;
            auto &text = part.text;
            text.erase(0, text.find_first_not_of(L" \t\r\n"));
            if (text.empty())
                continue;
            text.erase(text.find_last_not_of(L" \t\r\n") + 1);
            part.gap = any && !std::wcschr(L",.:;", text.front()) ? space : 0;
            part.width = measure(text, part.link);
            if (part.width <= 0)
                return false;
            budget -= part.gap + (part.link ? 0 : part.width);
            any = true;
        }
        if (!any || budget < 0)
            return false;

        // Reserve the localized sentence first. Short links yield their
        // unused half to the other link. If even the ellipses cannot fit,
        // draw the complete native description with normal end trimming.
        auto &first = parts[1];
        auto &second = parts[3];
        if (first.width + second.width <= budget)
            return true;
        float firstLimit = budget - std::min(second.width, budget / 2);
        return FitLocation(first, firstLimit, measure) &&
               FitLocation(second, budget - first.width, measure);
    }

    int HeaderTextWidth(int left, int right, RECT const &pause, UINT dpi)
    {
        if (!g_settings.hideSmallControlButtons)
        {
            right = IsRectEmpty(&pause) ? right - ScaleForDpi(84, dpi)
                                        : std::min<int>(right, pause.left - ScaleForDpi(4, dpi));
        }
        return std::max(right - left, 1);
    }

    void DrawInfoPanelFrame(HWND infoWindow,
                            HDC deviceContext,
                            RECT const &clientRect,
                            RECT const *hostClip = nullptr,
                            bool circleOnly = false,
                            POINT bufferOrigin = {},
                            InfoPanelSnapshot const *portable = nullptr,
                            RECT const *portableCancel = nullptr)
    {
        int width = clientRect.right - clientRect.left;
        int height = clientRect.bottom - clientRect.top;
        if (width <= 0 || height <= 0)
        {
            return;
        }

        UINT dpi = GetDpiForWindow(infoWindow);
        if (!dpi)
        {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }

        InfoPanelSnapshot snapshot{};
        if (portable)
            snapshot = *portable;
        else
            GetInfoPanelSnapshot(infoWindow, &snapshot, circleOnly);
        ThemePalette theme = GetDrawingTheme(infoWindow);
        TypographyConfig const &type = ActiveTypography();
        ElementConfig const &elements = ActiveElements();

        Gdiplus::Graphics graphics(deviceContext);

        // Normal child-window painting starts at 0,0. A Glass host can contain
        // several operation tiles, so render each logical panel at the origin
        // supplied by its host slot and keep its drawing inside that slot.
        graphics.TranslateTransform(
            static_cast<Gdiplus::REAL>(clientRect.left - bufferOrigin.x),
            static_cast<Gdiplus::REAL>(clientRect.top - bufferOrigin.y));

        graphics.SetClip(
            Gdiplus::RectF(
                0.0f,
                0.0f,
                static_cast<Gdiplus::REAL>(width),
                static_cast<Gdiplus::REAL>(height)),
            Gdiplus::CombineModeReplace);
        if (hostClip)
        {
            graphics.SetClip(Gdiplus::Rect(
                                 hostClip->left - clientRect.left,
                                 hostClip->top - clientRect.top,
                                 hostClip->right - hostClip->left,
                                 hostClip->bottom - hostClip->top),
                             Gdiplus::CombineModeIntersect);
        }

        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHighQuality);
        graphics.SetTextRenderingHint(
            g_glassTransparentInfoPanelPaint
                ? Gdiplus::TextRenderingHintAntiAliasGridFit
                : Gdiplus::TextRenderingHintClearTypeGridFit);

        Gdiplus::SolidBrush backgroundBrush(Gdiplus::Color(
            255, GetRValue(theme.background), GetGValue(theme.background),
            GetBValue(theme.background)));
        if (!g_glassTransparentInfoPanelPaint)
        {
            graphics.FillRectangle(
                &backgroundBrush,
                0,
                0,
                width,
                height);
        }

        DrawEmbeddedProgressCircle(
            graphics,
            dpi,
            snapshot.displayedOverallPercent,
            theme,
            type,
            snapshot.paused,
            snapshot.circleHovered,
            snapshot.innerCircleAngle);

        if (circleOnly)
            return;

        int effectiveBodySize =
            type.bodySize +
            (g_glassTransparentInfoPanelPaint ? 1 : 0);

        PCWSTR effectiveBodyFont =
            g_glassTransparentInfoPanelPaint
                ? L"Segoe UI Semibold"
                : type.bodyFont.c_str();

        Gdiplus::Font detailFont(
            effectiveBodyFont,
            static_cast<Gdiplus::REAL>(ScaleForDpi(effectiveBodySize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font detailFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(ScaleForDpi(effectiveBodySize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font *selectedFont =
            detailFont.GetLastStatus() == Gdiplus::Ok
                ? &detailFont
                : &detailFallback;

        Gdiplus::SolidBrush primaryBrush(Gdiplus::Color(
            255, GetRValue(theme.primaryText), GetGValue(theme.primaryText),
            GetBValue(theme.primaryText)));
        COLORREF infoSecondaryText = HeaderAndFooterSecondaryText(theme);

        Gdiplus::SolidBrush secondaryBrush(Gdiplus::Color(
            255, GetRValue(infoSecondaryText),
            GetGValue(infoSecondaryText), GetBValue(infoSecondaryText)));
        Gdiplus::SolidBrush linkBrush(Gdiplus::Color(
            255, GetRValue(theme.accent),
            GetGValue(theme.accent), GetBValue(theme.accent)));
        Gdiplus::Font linkFont(
            effectiveBodyFont,
            static_cast<Gdiplus::REAL>(ScaleForDpi(effectiveBodySize, dpi)),
            Gdiplus::FontStyleUnderline, Gdiplus::UnitPixel);
        Gdiplus::Font linkFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(ScaleForDpi(effectiveBodySize, dpi)),
            Gdiplus::FontStyleUnderline, Gdiplus::UnitPixel);
        Gdiplus::Font *selectedLinkFont =
            linkFont.GetLastStatus() == Gdiplus::Ok
                ? &linkFont
                : &linkFallback;
        // Every visible coordinate is expressed in 96-DPI logical units and
        // converted exactly once at the HWND/GDI+ boundary. The native
        // DirectUI tree contributes data and actions, never primary geometry.
        int contentLeft = ScaleForDpi(
            kReservedLeftWidth + ActiveLayout().infoXOffset, dpi);
        int contentRight = std::max(
            contentLeft + 1,
            width - ScaleForDpi(kContentRightPadding, dpi));
        int contentWidth = std::max(contentRight - contentLeft, 1);
        int detailsOffset = ScaleForDpi(kInfoPanelTop, dpi);
        bool showCurrentItem =
            snapshot.expanded &&
            snapshot.currentItemName.find_first_not_of(L" \t\r\n") !=
                std::wstring::npos;
        int detailLineReserve = ScaleForDpi(12, dpi);

        RECT pauseRect{};
        // Portable copies have a native Cancel target but no Pause action.
        if (portableCancel)
            pauseRect = *portableCancel;
        else
            GetInfoPanelPauseRect(infoWindow, &pauseRect);
        if (elements.showDescription)
        {
            Gdiplus::RectF descriptionBounds(
                static_cast<Gdiplus::REAL>(contentLeft),
                static_cast<Gdiplus::REAL>(ScaleForDpi(portable ? 25 : 10, dpi)),
                static_cast<Gdiplus::REAL>(
                    HeaderTextWidth(contentLeft, contentRight, pauseRect, dpi)),
                static_cast<Gdiplus::REAL>(ScaleForDpi(20, dpi)));

            // Use the same typographic advances for fitting and drawing.
            // Default GDI+ bearings add extra space between adjacent runs.
            Gdiplus::StringFormat segmentFormat(
                Gdiplus::StringFormat::GenericTypographic());
            segmentFormat.SetFormatFlags(
                Gdiplus::StringFormatFlagsNoWrap |
                Gdiplus::StringFormatFlagsMeasureTrailingSpaces);
            Gdiplus::PointF origin(descriptionBounds.X, descriptionBounds.Y);
            auto measure = [&](std::wstring const &text, bool link)
            {
                Gdiplus::RectF measured{};
                auto status = graphics.MeasureString(
                    text.c_str(), -1, link && !portable ? selectedLinkFont : selectedFont,
                    origin, &segmentFormat, &measured);
                return status == Gdiplus::Ok ? measured.Width : 0.0f;
            };
            HeaderFragment parts[] = {
                {snapshot.descriptionStart, false},
                {snapshot.firstLocation, true},
                {snapshot.descriptionMiddle, false},
                {snapshot.secondLocation, true},
                {snapshot.descriptionEnd, false},
            };
            if (FitHeaderFragments(parts, descriptionBounds.Width - ScaleForDpi(2, dpi),
                                   measure))
            {
                auto clipState = graphics.Save();
                graphics.SetClip(descriptionBounds, Gdiplus::CombineModeIntersect);
                for (auto const &part : parts)
                {
                    if (part.text.empty())
                        continue;
                    origin.X += part.gap;
                    // Locations still share the middle-ellipsis budget. A device
                    // location is plain text, so use the configured secondary
                    // color and regular font instead of a navigable link.
                    bool link = part.link && !portable;
                    graphics.DrawString(
                        part.text.c_str(), -1, link ? selectedLinkFont : selectedFont,
                        origin, &segmentFormat, link ? &linkBrush : &secondaryBrush);
                    origin.X += part.width;
                }
                graphics.Restore(clipState);
            }
            else
            {
                Gdiplus::StringFormat descriptionFormat;
                descriptionFormat.SetFormatFlags(
                    Gdiplus::StringFormatFlagsNoWrap);
                descriptionFormat.SetTrimming(
                    Gdiplus::StringTrimmingEllipsisCharacter);
                graphics.DrawString(
                    snapshot.description.c_str(), -1,
                    selectedFont, descriptionBounds,
                    &descriptionFormat, &secondaryBrush);
            }
        }

        if (elements.showSummary)
        {
            wchar_t completedText[64]{};
            wchar_t totalText[64]{};
            wchar_t summaryText[160]{};
            if (!portable && snapshot.bytesValid &&
                StrFormatByteSizeW(
                    static_cast<LONGLONG>(snapshot.completedBytes),
                    completedText, ARRAYSIZE(completedText)) &&
                StrFormatByteSizeW(
                    static_cast<LONGLONG>(snapshot.totalBytes),
                    totalText, ARRAYSIZE(totalText)))
            {
                std::swprintf(summaryText, ARRAYSIZE(summaryText),
                              L"%s / %s", completedText, totalText);
            }
            else if (!portable)
            {
                lstrcpynW(summaryText, L"Calculating...",
                          ARRAYSIZE(summaryText));
            }

            Gdiplus::Font summaryFont(
                type.summaryFont.c_str(),
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(type.summarySize, dpi)),
                type.summaryWeight >= 600 ? Gdiplus::FontStyleBold
                                          : Gdiplus::FontStyleRegular,
                Gdiplus::UnitPixel);
            Gdiplus::Font summaryFallback(
                L"Segoe UI",
                static_cast<Gdiplus::REAL>(
                    ScaleForDpi(type.summarySize, dpi)),
                type.summaryWeight >= 600 ? Gdiplus::FontStyleBold
                                          : Gdiplus::FontStyleRegular,
                Gdiplus::UnitPixel);
            Gdiplus::Font *selectedSummaryFont =
                summaryFont.GetLastStatus() == Gdiplus::Ok
                    ? &summaryFont
                    : &summaryFallback;
            Gdiplus::StringFormat summaryFormat;
            summaryFormat.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            summaryFormat.SetTrimming(
                Gdiplus::StringTrimmingEllipsisCharacter);
            Gdiplus::RectF summaryBounds(
                static_cast<Gdiplus::REAL>(contentLeft),
                static_cast<Gdiplus::REAL>(ScaleForDpi(portable ? 49 : 27, dpi)),
                static_cast<Gdiplus::REAL>(portable ? contentWidth :
                    std::max(contentWidth - ScaleForDpi(84, dpi), 1)),
                static_cast<Gdiplus::REAL>(ScaleForDpi(38, dpi)));
            std::wstring name;
            if (portable)
            {
                auto measureName = [&](std::wstring const &text, bool)
                {
                    Gdiplus::RectF size{};
                    graphics.MeasureString(text.c_str(), -1, selectedSummaryFont,
                                           Gdiplus::PointF{}, &summaryFormat, &size);
                    return size.Width;
                };
                HeaderFragment item{snapshot.currentItemName, true};
                item.width = measureName(item.text, true);
                FitLocation(item, summaryBounds.Width, measureName);
                name = std::move(item.text);
            }
            graphics.DrawString(portable ? name.c_str() : summaryText, -1, selectedSummaryFont,
                                summaryBounds, &summaryFormat,
                                &primaryBrush);
        }

        if (showCurrentItem)
        {
            Gdiplus::StringFormat currentItemFormat;
            currentItemFormat.SetFormatFlags(
                Gdiplus::StringFormatFlagsNoWrap);
            currentItemFormat.SetTrimming(
                Gdiplus::StringTrimmingEllipsisCharacter);
            Gdiplus::RectF currentItemBounds(
                static_cast<Gdiplus::REAL>(contentLeft),
                static_cast<Gdiplus::REAL>(
                    detailsOffset - ScaleForDpi(8, dpi)),
                static_cast<Gdiplus::REAL>(contentWidth),
                static_cast<Gdiplus::REAL>(ScaleForDpi(20, dpi)));
            graphics.DrawString(
                snapshot.currentItemName.c_str(), -1, selectedFont,
                currentItemBounds, &currentItemFormat, &secondaryBrush);
        }

        wchar_t rateSize[64]{};
        wchar_t rateValue[80]{};
        wchar_t timeText[64]{};
        if (snapshot.deleteLike)
        {
            if (snapshot.nativeRateValid)
            {
                double rate = std::max(0.0, snapshot.nativeRate);
                double rounded = std::round(rate);
                if (std::fabs(rate - rounded) < 0.05)
                {
                    std::swprintf(rateValue, ARRAYSIZE(rateValue),
                                  L"%.0f items/s", rounded);
                }
                else
                {
                    std::swprintf(rateValue, ARRAYSIZE(rateValue),
                                  L"%.1f items/s", rate);
                }
            }
            else
            {
                lstrcpynW(rateValue, L"\x2014", ARRAYSIZE(rateValue));
            }
        }
        else
        {
            if (snapshot.nativeRateValid)
            {
                unsigned long long roundedRate =
                    static_cast<unsigned long long>(
                        std::max(0.0, snapshot.nativeRate) + 0.5);
                StrFormatByteSizeW(static_cast<LONGLONG>(roundedRate),
                                   rateSize, ARRAYSIZE(rateSize));
            }
            else
            {
                lstrcpynW(rateSize, L"\x2014", ARRAYSIZE(rateSize));
            }
            std::swprintf(rateValue, ARRAYSIZE(rateValue),
                          L"%s/s", rateSize);
        }
        FormatRemainingTime(snapshot, timeText, ARRAYSIZE(timeText));

        // Labels stay subdued like the Items remaining row; only the live
        // transfer values are promoted to the primary foreground.
        auto drawInlineSegment = [&](PCWSTR text,
                                     Gdiplus::SolidBrush *brush,
                                     Gdiplus::REAL y,
                                     Gdiplus::REAL *x)
        {
            if (!text || !*text || !brush || !x)
            {
                return;
            }
            Gdiplus::PointF origin(*x, y);
            Gdiplus::RectF measured{};
            graphics.MeasureString(text, -1, selectedFont, origin, &measured);
            graphics.DrawString(text, -1, selectedFont, origin, brush);
            *x += measured.Width;
        };

        if (!portable && elements.showSpeedTime)
        {
            Gdiplus::REAL speedX =
                static_cast<Gdiplus::REAL>(contentLeft);
            Gdiplus::REAL speedY = static_cast<Gdiplus::REAL>(
                detailsOffset + detailLineReserve +
                ScaleForDpi(kInfoPanelSpeedTop, dpi));
            drawInlineSegment(L"Speed: ", &secondaryBrush, speedY, &speedX);
            drawInlineSegment(rateValue, &primaryBrush, speedY, &speedX);
            drawInlineSegment(L"  \x2022  ", &secondaryBrush, speedY,
                              &speedX);
            drawInlineSegment(snapshot.timeRemainingLabel.c_str(),
                              &secondaryBrush, speedY, &speedX);
            drawInlineSegment(L" ", &secondaryBrush, speedY, &speedX);
            drawInlineSegment(timeText, &primaryBrush, speedY, &speedX);
        }

        wchar_t remainingSize[64]{};
        wchar_t itemsValue[128]{};
        unsigned long long remainingItems = 0;
        unsigned long long remainingBytes = 0;
        if (snapshot.itemsValid &&
            snapshot.totalItems >= snapshot.completedItems)
        {
            remainingItems = snapshot.totalItems - snapshot.completedItems;
        }
        if (snapshot.bytesValid &&
            snapshot.totalBytes >= snapshot.completedBytes)
        {
            remainingBytes = snapshot.totalBytes - snapshot.completedBytes;
            StrFormatByteSizeW(static_cast<LONGLONG>(remainingBytes),
                               remainingSize, ARRAYSIZE(remainingSize));
        }

        if (snapshot.itemsValid && snapshot.bytesValid)
        {
            std::swprintf(itemsValue, ARRAYSIZE(itemsValue), L"%llu (%s)",
                          remainingItems, remainingSize);
        }
        else if (snapshot.itemsValid)
        {
            std::swprintf(itemsValue, ARRAYSIZE(itemsValue), L"%llu",
                          remainingItems);
        }
        else
        {
            lstrcpynW(itemsValue, L"Calculating...", ARRAYSIZE(itemsValue));
        }

        if (!portable && elements.showItems)
        {
            Gdiplus::REAL itemsX =
                static_cast<Gdiplus::REAL>(contentLeft);
            Gdiplus::REAL itemsY = static_cast<Gdiplus::REAL>(
                detailsOffset + detailLineReserve +
                ScaleForDpi(kInfoPanelItemsTop, dpi));
            drawInlineSegment(snapshot.itemsRemainingLabel.c_str(),
                              &secondaryBrush, itemsY, &itemsX);
            drawInlineSegment(L" ", &secondaryBrush, itemsY, &itemsX);
            drawInlineSegment(itemsValue, &primaryBrush, itemsY, &itemsX);
        }

        if (elements.showProgressBar &&
            g_showCurrentFileProgressBar)
        {
            Gdiplus::REAL progressTop = static_cast<Gdiplus::REAL>(
                portable ? ScaleForDpi(100, dpi) :
                detailsOffset + detailLineReserve + ScaleForDpi(kInfoPanelProgressTop, dpi));
            Gdiplus::REAL progressHeight = static_cast<Gdiplus::REAL>(
                ScaleForDpi(kInfoPanelProgressHeight, dpi));
            Gdiplus::REAL progressWidth =
                static_cast<Gdiplus::REAL>(contentWidth);
            Gdiplus::SolidBrush progressTrack(Gdiplus::Color(
                255, GetRValue(theme.inactive),
                GetGValue(theme.inactive), GetBValue(theme.inactive)));
            Gdiplus::SolidBrush progressFill(Gdiplus::Color(
                255, GetRValue(theme.accent),
                GetGValue(theme.accent), GetBValue(theme.accent)));
            FillCapsule(graphics, progressTrack,
                        static_cast<Gdiplus::REAL>(contentLeft), progressTop,
                        progressWidth, progressHeight);
            Gdiplus::REAL completedWidth =
                progressWidth *
                static_cast<Gdiplus::REAL>(
                    std::clamp(
                        snapshot.currentFileProgressValid
                            ? snapshot.displayedCurrentFilePercent
                            : static_cast<double>(snapshot.percent),
                        0.0, 100.0)) /
                100.0f;
            if (completedWidth > 0.0f)
            {
                FillCapsule(graphics, progressFill,
                            static_cast<Gdiplus::REAL>(contentLeft),
                            progressTop,
                            completedWidth, progressHeight);
            }
        }

        // The visible control is deliberately minimal like Explorer's native
        // pause/resume affordance. Its click still invokes the live native
        // DirectUI action; only presentation is custom.
        Gdiplus::Pen actionPen(Gdiplus::Color(
                                   255, GetRValue(theme.actionText), GetGValue(theme.actionText),
                                   GetBValue(theme.actionText)),
                               static_cast<Gdiplus::REAL>(ScaleForDpi(2, dpi)));
        if (!portable && !g_settings.hideSmallControlButtons)
        {
            Gdiplus::REAL actionCenterX =
                static_cast<Gdiplus::REAL>(pauseRect.left + pauseRect.right) /
                2.0f;
            Gdiplus::REAL actionCenterY =
                static_cast<Gdiplus::REAL>(pauseRect.top + pauseRect.bottom) /
                2.0f;
            Gdiplus::REAL actionHalfHeight =
                static_cast<Gdiplus::REAL>(ScaleForDpi(7, dpi));
            if (snapshot.paused)
            {
                Gdiplus::GraphicsPath playPath;
                playPath.AddLine(actionCenterX - ScaleForDpi(4, dpi),
                                 actionCenterY - actionHalfHeight,
                                 actionCenterX + ScaleForDpi(6, dpi),
                                 actionCenterY);
                playPath.AddLine(actionCenterX + ScaleForDpi(6, dpi),
                                 actionCenterY,
                                 actionCenterX - ScaleForDpi(4, dpi),
                                 actionCenterY + actionHalfHeight);
                playPath.CloseFigure();
                Gdiplus::SolidBrush playBrush(Gdiplus::Color(
                    255, GetRValue(theme.actionText),
                    GetGValue(theme.actionText), GetBValue(theme.actionText)));
                graphics.FillPath(&playBrush, &playPath);
            }
            else
            {
                Gdiplus::REAL barOffset =
                    static_cast<Gdiplus::REAL>(ScaleForDpi(3, dpi));
                graphics.DrawLine(&actionPen,
                                  actionCenterX - barOffset,
                                  actionCenterY - actionHalfHeight,
                                  actionCenterX - barOffset,
                                  actionCenterY + actionHalfHeight);
                graphics.DrawLine(&actionPen,
                                  actionCenterX + barOffset,
                                  actionCenterY - actionHalfHeight,
                                  actionCenterX + barOffset,
                                  actionCenterY + actionHalfHeight);
            }
        }

        if (!g_settings.hideSmallControlButtons &&
            elements.showCancel)
        {
            RECT cancelRect{};
            if (portableCancel)
                cancelRect = *portableCancel;
            else
                GetInfoPanelCancelRect(infoWindow, &cancelRect);
            Gdiplus::REAL cancelCenterX =
                static_cast<Gdiplus::REAL>(
                    cancelRect.left + cancelRect.right) /
                2.0f;
            Gdiplus::REAL cancelCenterY =
                static_cast<Gdiplus::REAL>(
                    cancelRect.top + cancelRect.bottom) /
                2.0f;
            Gdiplus::REAL cancelHalf =
                static_cast<Gdiplus::REAL>(ScaleForDpi(5, dpi));
            graphics.DrawLine(
                &actionPen,
                cancelCenterX - cancelHalf,
                cancelCenterY - cancelHalf,
                cancelCenterX + cancelHalf,
                cancelCenterY + cancelHalf);
            graphics.DrawLine(
                &actionPen,
                cancelCenterX + cancelHalf,
                cancelCenterY - cancelHalf,
                cancelCenterX - cancelHalf,
                cancelCenterY + cancelHalf);
        }

        if (!snapshot.expanded || !elements.showGraph)
        {
            return;
        }

        int chartTop = detailsOffset +
                       ScaleForDpi(kInfoPanelChartTop, dpi);
        int chartHeight = ScaleForDpi(kInfoPanelChartHeight, dpi);
        int chartLeft = ScaleForDpi(kContentRightPadding, dpi);
        int chartWidth = std::max(contentRight - chartLeft, 0);
        if (chartTop + chartHeight > height || chartWidth <= 0)
        {
            return;
        }

        graphics.TranslateTransform(
            static_cast<Gdiplus::REAL>(chartLeft), 0.0f);

        Gdiplus::SolidBrush chartBackground(Gdiplus::Color(
            255, GetRValue(theme.graphSurface),
            GetGValue(theme.graphSurface), GetBValue(theme.graphSurface)));
        graphics.FillRectangle(&chartBackground, 0, chartTop,
                               chartWidth, chartHeight);

        Gdiplus::Pen gridPen(
            Gdiplus::Color(
                theme.graphGridAlpha,
                GetRValue(theme.graphGrid),
                GetGValue(theme.graphGrid),
                GetBValue(theme.graphGrid)),
            1.0f);
        for (int row = 1; row < 4; ++row)
        {
            int yPixels =
                chartTop + (chartHeight * row) / 4;
            Gdiplus::REAL y =
                static_cast<Gdiplus::REAL>(yPixels);
            graphics.DrawLine(&gridPen, 0.0f, y,
                              static_cast<Gdiplus::REAL>(chartWidth), y);
        }
        for (int column = 1; column < 6; ++column)
        {
            int xPixels =
                (chartWidth * column) / 6;
            Gdiplus::REAL x =
                static_cast<Gdiplus::REAL>(xPixels);
            graphics.DrawLine(&gridPen, x,
                              static_cast<Gdiplus::REAL>(chartTop), x,
                              static_cast<Gdiplus::REAL>(
                                  chartTop + chartHeight));
        }

        if (snapshot.rateHistory.empty())
        {
            return;
        }

        size_t firstUsableSample = 0;
        while (firstUsableSample + 1 < snapshot.rateHistory.size())
        {
            double rate = snapshot.rateHistory[firstUsableSample];
            if (std::isfinite(rate) && rate > 0.0)
            {
                break;
            }
            ++firstUsableSample;
        }

        std::vector<double> visibleHistory(
            snapshot.rateHistory.begin() + firstUsableSample,
            snapshot.rateHistory.end());
        if (visibleHistory.empty())
        {
            return;
        }

        double maximumRate = 1.0;
        for (double rate : visibleHistory)
        {
            if (std::isfinite(rate))
            {
                maximumRate = std::max(maximumRate, rate);
            }
        }

        size_t sampleCount = visibleHistory.size();
        std::vector<Gdiplus::PointF> linePoints;
        linePoints.reserve(sampleCount);
        for (size_t index = 0; index < sampleCount; ++index)
        {
            double rate = std::isfinite(visibleHistory[index])
                              ? std::max(0.0, visibleHistory[index])
                              : 0.0;
            Gdiplus::REAL x = sampleCount > 1
                                  ? static_cast<Gdiplus::REAL>(
                                        (static_cast<double>(index) /
                                         static_cast<double>(
                                             sampleCount - 1)) *
                                        (chartWidth - 1))
                                  : 0.0f;
            Gdiplus::REAL normalized =
                static_cast<Gdiplus::REAL>(rate / maximumRate);
            Gdiplus::REAL y =
                static_cast<Gdiplus::REAL>(chartTop + chartHeight - 1) -
                normalized *
                    static_cast<Gdiplus::REAL>(chartHeight - 2);
            linePoints.emplace_back(x, y);
        }

        if (linePoints.size() >= 2)
        {
            std::vector<Gdiplus::PointF> fillPoints;
            fillPoints.reserve(linePoints.size() + 2);
            fillPoints.emplace_back(
                linePoints.front().X,
                static_cast<Gdiplus::REAL>(chartTop + chartHeight));
            fillPoints.insert(fillPoints.end(), linePoints.begin(),
                              linePoints.end());
            fillPoints.emplace_back(
                linePoints.back().X,
                static_cast<Gdiplus::REAL>(chartTop + chartHeight));

            Gdiplus::SolidBrush chartFill(Gdiplus::Color(
                theme.graphFillAlpha, GetRValue(theme.graphFill),
                GetGValue(theme.graphFill), GetBValue(theme.graphFill)));
            Gdiplus::Pen chartLine(Gdiplus::Color(
                                       255, GetRValue(theme.graphLine),
                                       GetGValue(theme.graphLine), GetBValue(theme.graphLine)),
                                   1.5f);
            graphics.FillPolygon(&chartFill, fillPoints.data(),
                                 static_cast<INT>(fillPoints.size()));
            graphics.DrawLines(&chartLine, linePoints.data(),
                               static_cast<INT>(linePoints.size()));
        }

        // Native-inspired graph readout: current speed is represented by a
        // horizontal reference line at its actual level on the graph. The
        // numeric value belongs to that line, so it doesn't read as a second
        // copy of the status-row "Speed:" label.
        if (snapshot.nativeRateValid && maximumRate > 0.0)
        {
            double currentRate = std::clamp(snapshot.nativeRate, 0.0,
                                            maximumRate);
            Gdiplus::REAL normalized =
                static_cast<Gdiplus::REAL>(currentRate / maximumRate);
            Gdiplus::REAL referenceY =
                static_cast<Gdiplus::REAL>(chartTop + chartHeight - 1) -
                normalized *
                    static_cast<Gdiplus::REAL>(chartHeight - 2);

            Gdiplus::Pen referencePen(Gdiplus::Color(
                                          theme.graphReferenceAlpha, GetRValue(theme.secondaryText),
                                          GetGValue(theme.secondaryText),
                                          GetBValue(theme.secondaryText)),
                                      1.0f);
            graphics.DrawLine(&referencePen, 0.0f, referenceY,
                              static_cast<Gdiplus::REAL>(chartWidth),
                              referenceY);

            int graphValueSize =
                type.graphValueSize + (IsGlassTheme() ? 1 : 0);
            Gdiplus::FontStyle graphValueStyle =
                IsGlassTheme() ? Gdiplus::FontStyleBold
                               : Gdiplus::FontStyleRegular;

            Gdiplus::Font graphValueFont(
                type.bodyFont.c_str(),
                static_cast<Gdiplus::REAL>(ScaleForDpi(graphValueSize, dpi)),
                graphValueStyle, Gdiplus::UnitPixel);
            Gdiplus::Font graphValueFallback(
                L"Segoe UI",
                static_cast<Gdiplus::REAL>(ScaleForDpi(graphValueSize, dpi)),
                graphValueStyle, Gdiplus::UnitPixel);
            Gdiplus::Font *selectedGraphValueFont =
                graphValueFont.GetLastStatus() == Gdiplus::Ok
                    ? &graphValueFont
                    : &graphValueFallback;

            Gdiplus::PointF measureOrigin(0.0f, 0.0f);
            Gdiplus::RectF measured{};
            graphics.MeasureString(rateValue, -1, selectedGraphValueFont,
                                   measureOrigin, &measured);

            Gdiplus::REAL labelX =
                std::max(0.0f,
                         static_cast<Gdiplus::REAL>(chartWidth) -
                             measured.Width -
                             static_cast<Gdiplus::REAL>(
                                 ScaleForDpi(5, dpi)));
            Gdiplus::REAL labelY =
                std::clamp(
                    referenceY -
                        static_cast<Gdiplus::REAL>(
                            ScaleForDpi(14, dpi)),
                    static_cast<Gdiplus::REAL>(chartTop + 1),
                    static_cast<Gdiplus::REAL>(
                        chartTop + chartHeight -
                        ScaleForDpi(14, dpi)));

            // Small background patch keeps the readout legible when the
            // history line passes behind it.
            Gdiplus::SolidBrush labelBackground(Gdiplus::Color(
                theme.graphLabelBackgroundAlpha, GetRValue(theme.graphSurface),
                GetGValue(theme.graphSurface),
                GetBValue(theme.graphSurface)));
            Gdiplus::RectF labelBackgroundRect(
                labelX - 2.0f, labelY,
                measured.Width + 4.0f,
                static_cast<Gdiplus::REAL>(ScaleForDpi(14, dpi)));
            graphics.FillRectangle(&labelBackground, labelBackgroundRect);
            graphics.DrawString(rateValue, -1, selectedGraphValueFont,
                                Gdiplus::PointF(labelX, labelY),
                                &primaryBrush);
        }
    }

    void PaintInfoPanel(HWND infoWindow)
    {
        PAINTSTRUCT paint{};
        HDC paintDeviceContext = BeginPaint(infoWindow, &paint);
        if (!paintDeviceContext)
        {
            return;
        }

        RECT clientRect{};
        if (!GetClientRect(infoWindow, &clientRect))
        {
            EndPaint(infoWindow, &paint);
            return;
        }

        bool circleOnly = IsInnerCircleAnimationEnabled() &&
                          IsEmbeddedCircleOnlyPaint(paint.rcPaint, GetDpiForWindow(infoWindow));
        RECT bufferRect = circleOnly ? paint.rcPaint : clientRect;
        int width = bufferRect.right - bufferRect.left;
        int height = bufferRect.bottom - bufferRect.top;
        RECT const *clip = circleOnly ? &bufferRect : nullptr;
        HDC memoryDeviceContext =
            width > 0 && height > 0
                ? CreateCompatibleDC(paintDeviceContext)
                : nullptr;
        HBITMAP backBuffer =
            memoryDeviceContext
                ? CreateCompatibleBitmap(paintDeviceContext, width, height)
                : nullptr;
        HGDIOBJ previousBitmap =
            backBuffer
                ? SelectObject(memoryDeviceContext, backBuffer)
                : nullptr;

        if (memoryDeviceContext && backBuffer && previousBitmap &&
            previousBitmap != HGDI_ERROR)
        {
            DrawInfoPanelFrame(infoWindow, memoryDeviceContext, clientRect, clip,
                               circleOnly, {bufferRect.left, bufferRect.top});
            BitBlt(paintDeviceContext, bufferRect.left, bufferRect.top, width, height,
                   memoryDeviceContext, 0, 0, SRCCOPY);
            SelectObject(memoryDeviceContext, previousBitmap);
        }
        else
        {
            DrawInfoPanelFrame(infoWindow, paintDeviceContext, clientRect, clip, circleOnly);
        }

        if (backBuffer)
        {
            DeleteObject(backBuffer);
        }
        if (memoryDeviceContext)
        {
            DeleteDC(memoryDeviceContext);
        }
        EndPaint(infoWindow, &paint);
    }

    void GetInfoPanelCancelRect(HWND infoWindow, RECT *cancelRect)
    {
        if (!cancelRect)
        {
            return;
        }
        SetRectEmpty(cancelRect);

        if (g_settings.hideSmallControlButtons)
        {
            return;
        }

        RECT clientRect{};
        HWND geometryWindow = infoWindow;
        if (g_glassTransparentInfoPanelPaint)
        {
            HWND hostWindow = GetAncestor(infoWindow, GA_ROOT);
            if (hostWindow && IsWindow(hostWindow))
            {
                geometryWindow = hostWindow;
            }
        }
        UINT dpi = GetDpiForWindow(geometryWindow);
        if (!dpi || !GetClientRect(geometryWindow, &clientRect) ||
            !ActiveElements().showCancel)
        {
            return;
        }
        if (g_glassTransparentInfoPanelPaint)
        {
            TransferViewport viewport{};
            if (!GetTransferViewport(geometryWindow, &viewport))
                return;
            clientRect.right = viewport.bounds.right;
            clientRect.bottom = viewport.rowHeight;
        }

        LONG rightPadding = ScaleForDpi(kContentRightPadding, dpi);
        LONG controlSize = ScaleForDpi(32, dpi);
        cancelRect->right =
            std::max<LONG>(clientRect.right - rightPadding, 0L);
        cancelRect->left =
            std::max<LONG>(cancelRect->right - controlSize, 0L);
        cancelRect->top = ScaleForDpi(4, dpi);
        cancelRect->bottom = std::min<LONG>(
            cancelRect->top + controlSize, clientRect.bottom);
    }

    void GetInfoPanelPauseRect(HWND infoWindow, RECT *pauseRect)
    {
        if (!pauseRect)
        {
            return;
        }
        SetRectEmpty(pauseRect);

        if (g_settings.hideSmallControlButtons)
        {
            return;
        }

        RECT clientRect{};
        HWND geometryWindow = infoWindow;
        if (g_glassTransparentInfoPanelPaint)
        {
            HWND hostWindow = GetAncestor(infoWindow, GA_ROOT);
            if (hostWindow && IsWindow(hostWindow))
            {
                geometryWindow = hostWindow;
            }
        }
        UINT dpi = GetDpiForWindow(geometryWindow);
        if (!dpi || !GetClientRect(geometryWindow, &clientRect))
        {
            return;
        }
        if (g_glassTransparentInfoPanelPaint)
        {
            TransferViewport viewport{};
            if (!GetTransferViewport(geometryWindow, &viewport))
                return;
            clientRect.right = viewport.bounds.right;
            clientRect.bottom = viewport.rowHeight;
        }

        LONG rightPadding = ScaleForDpi(kContentRightPadding, dpi);
        LONG controlSize = ScaleForDpi(32, dpi);
        LONG gap = ScaleForDpi(4, dpi);

        RECT cancelRect{};
        GetInfoPanelCancelRect(infoWindow, &cancelRect);
        LONG rightEdge =
            cancelRect.right > cancelRect.left
                ? cancelRect.left - gap
                : std::max<LONG>(
                      clientRect.right - rightPadding, 0L);

        pauseRect->right = std::max<LONG>(rightEdge, 0L);
        pauseRect->left =
            std::max<LONG>(pauseRect->right - controlSize, 0L);
        pauseRect->top = ScaleForDpi(4, dpi);
        pauseRect->bottom = std::min<LONG>(
            pauseRect->top + controlSize, clientRect.bottom);
    }

    void GetInfoPanelCircleActionRect(
        HWND infoWindow,
        RECT *circleRect)
    {
        if (!circleRect)
        {
            return;
        }

        SetRectEmpty(circleRect);

        if (!ActiveElements().showCircle ||
            !infoWindow ||
            !IsWindow(infoWindow))
        {
            return;
        }

        HWND geometryWindow = infoWindow;
        if (g_glassTransparentInfoPanelPaint)
        {
            HWND hostWindow = GetAncestor(infoWindow, GA_ROOT);
            if (hostWindow && IsWindow(hostWindow))
            {
                geometryWindow = hostWindow;
            }
        }

        UINT dpi = GetDpiForWindow(geometryWindow);
        if (!dpi)
        {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }

        int diameter = ScaleForDpi(kCircleDiameter, dpi);
        int columnWidth = ScaleForDpi(kCircleColumnWidth, dpi);
        int ringLeft =
            (columnWidth - diameter) / 2 +
            ScaleForDpi(ActiveLayout().circleXOffset, dpi);
        int ringTop =
            ScaleForDpi(kCircleHostY + kCircleTop, dpi);

        // Slightly enlarge the hit target beyond the visible ring so the
        // circle feels easy to click without changing its appearance.
        int hitPadding = ScaleForDpi(6, dpi);

        circleRect->left = ringLeft - hitPadding;
        circleRect->top = ringTop - hitPadding;
        circleRect->right = ringLeft + diameter + hitPadding;
        circleRect->bottom = ringTop + diameter + hitPadding;
    }

    struct ChildWindowClassLookup
    {
        PCWSTR className;
        HWND window;
    };

    BOOL CALLBACK FindChildWindowByClass(HWND window, LPARAM parameter)
    {
        auto *lookup = reinterpret_cast<ChildWindowClassLookup *>(parameter);
        wchar_t className[64]{};
        if (GetClassNameW(window, className, ARRAYSIZE(className)) &&
            lstrcmpW(className, lookup->className) == 0)
        {
            lookup->window = window;
            return FALSE;
        }
        return TRUE;
    }

    HWND FindDescendantWindowByClass(HWND parent, PCWSTR className)
    {
        ChildWindowClassLookup lookup{className, nullptr};
        EnumChildWindows(parent, FindChildWindowByClass,
                         reinterpret_cast<LPARAM>(&lookup));
        return lookup.window;
    }

    bool InvokeDirectUiButtonDefaultAction(DirectUI::Element *element,
                                           PCWSTR actionName)
    {
        if (!element)
        {
            return false;
        }

        HMODULE dui70 = GetModuleHandleW(L"dui70.dll");
        if (!dui70)
        {
            Wh_Log(L"custom action=%s dui70.dll not loaded", actionName);
            return false;
        }

        FARPROC buttonGetClassInfoExport = GetProcAddress(
            dui70, "?GetClassInfoW@Button@DirectUI@@UEAAPEAUIClassInfo@2@XZ");
        auto buttonVtable = reinterpret_cast<void **>(GetProcAddress(
            dui70, "??_7Button@DirectUI@@6B@"));

        constexpr size_t kMaxButtonVtableSlots = 64;
        size_t getClassInfoSlot = kMaxButtonVtableSlots;
        for (size_t i = 0;
             buttonGetClassInfoExport && buttonVtable &&
             i < kMaxButtonVtableSlots;
             ++i)
        {
            if (buttonVtable[i] ==
                reinterpret_cast<void *>(buttonGetClassInfoExport))
            {
                getClassInfoSlot = i;
                break;
            }
        }

        using ButtonGetClassInfoPtr_t = DirectUI::IClassInfo *(*)();
        using ElementGetClassInfo_t =
            DirectUI::IClassInfo *(*)(DirectUI::Element *);
        using ClassInfoIsSubclassOf_t =
            bool (*)(DirectUI::IClassInfo const *, DirectUI::IClassInfo *);
        using ButtonDefaultAction_t = long (*)(DirectUI::Element *);

        auto buttonGetClassInfoPtr =
            reinterpret_cast<ButtonGetClassInfoPtr_t>(GetProcAddress(
                dui70,
                "?GetClassInfoPtr@Button@DirectUI@@SAPEAUIClassInfo@2@XZ"));
        auto classInfoIsSubclassOf =
            reinterpret_cast<ClassInfoIsSubclassOf_t>(GetProcAddress(
                dui70,
                "?IsSubclassOf@ClassInfoBase@DirectUI@@UEBA_NPEAUIClassInfo@2@@Z"));
        auto buttonDefaultAction =
            reinterpret_cast<ButtonDefaultAction_t>(GetProcAddress(
                dui70, "?DefaultAction@Button@DirectUI@@UEAAJXZ"));

        if (getClassInfoSlot == kMaxButtonVtableSlots ||
            !buttonGetClassInfoPtr || !classInfoIsSubclassOf ||
            !buttonDefaultAction)
        {
            Wh_Log(L"custom action=%s DirectUI Button validation exports "
                   L"unavailable",
                   actionName);
            return false;
        }

        auto elementVtable = *reinterpret_cast<void ***>(element);
        auto elementGetClassInfo =
            elementVtable
                ? reinterpret_cast<ElementGetClassInfo_t>(
                      elementVtable[getClassInfoSlot])
                : nullptr;
        DirectUI::IClassInfo *elementClassInfo =
            elementGetClassInfo ? elementGetClassInfo(element) : nullptr;
        DirectUI::IClassInfo *buttonClassInfo = buttonGetClassInfoPtr();
        if (!elementClassInfo || !buttonClassInfo ||
            !classInfoIsSubclassOf(elementClassInfo, buttonClassInfo))
        {
            Wh_Log(L"custom action=%s rejected: native element is not a "
                   L"DirectUI::Button",
                   actionName);
            return false;
        }

        // Preserve Explorer's semantic action mechanism after fail-closed
        // runtime class validation. Never synthesize mouse input here.
        long result = buttonDefaultAction(element);

        return result >= 0;
    }

    bool InvokeNativeActionForTile(OperationTileElement *tile,
                                   PCWSTR elementName,
                                   PCWSTR actionName)
    {
        DirectUI::Element *operationTileRoot = nullptr;
        DirectUI::Element *tileHeaderRoot = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it == g_transferSummaries.end())
            {
                return false;
            }
            operationTileRoot = it->operationTileRoot;
            tileHeaderRoot = it->tileHeaderRoot;
        }

        DirectUI::Element *actionElement = FindSkinElement(
            operationTileRoot, tileHeaderRoot, elementName, false);
        if (!actionElement)
        {
            Wh_Log(L"custom action=%s native element=%s not found tile=%p",
                   actionName, elementName, reinterpret_cast<void *>(tile));
            return false;
        }

        return InvokeDirectUiButtonDefaultAction(actionElement, actionName);
    }

    void StopInnerCircleAnimation(CircleState &circle, ULONGLONG now)
    {
        if (circle.innerCircleAnimation.running)
        {
            KillTimer(circle.infoWindow, kInnerCircleAnimationTimer);
            circle.innerCircleAnimation.SetRunning(false, now);
        }
    }

    void UpdateInnerCircleAnimation(HWND infoWindow, bool timerTick = false,
                                    RECT const *visibleBounds = nullptr)
    {
        if (!IsInnerCircleAnimationEnabled() ||
            GetWindowThreadProcessId(infoWindow, nullptr) != GetCurrentThreadId())
        {
            return;
        }

        HWND host = GetParent(infoWindow);
        bool glass = IsGlassTheme();
        bool visible = host && IsWindowVisible(host) && !IsIconic(host) &&
                       !IsHostInSpecialOperationState(host) &&
                       (glass || IsWindowVisible(infoWindow));
        ULONGLONG now = GetTickCount64();
        std::lock_guard<std::mutex> lock(g_circleMutex);
        for (CircleState &circle : g_circles)
        {
            if (circle.infoWindow != infoWindow || circle.hostWindow != host || !circle.tile)
                continue;

            auto &animation = circle.innerCircleAnimation;
            if (visibleBounds)
                animation.visibleBounds = *visibleBounds;
            if (g_unloading.load(std::memory_order_acquire) || !visible ||
                IsRectEmpty(&animation.visibleBounds) || circle.paused ||
                circle.progressPercent >= 100)
            {
                StopInnerCircleAnimation(circle, now);
            }
            else if (!animation.running && !timerTick &&
                     SetTimer(infoWindow, kInnerCircleAnimationTimer,
                              kCircleHoverAnimationIntervalMs, nullptr))
            {
                animation.SetRunning(true, now);
            }

            if (timerTick && animation.running)
                InvalidateRect(glass ? host : infoWindow, &animation.visibleBounds, FALSE);
            return;
        }

        KillTimer(infoWindow, kInnerCircleAnimationTimer);
    }

    void SetInnerCircleClip(HWND infoWindow, UINT dpi, RECT const &clip, int offsetY = 0)
    {
        if (!IsInnerCircleAnimationEnabled())
            return;

        RECT bounds = GetEmbeddedCirclePaintBounds(dpi);
        RECT visible{};
        IntersectRect(&visible, &bounds, &clip);
        if (!IsRectEmpty(&visible))
            OffsetRect(&visible, 0, offsetY);
        UpdateInnerCircleAnimation(infoWindow, false, &visible);
    }

    void SetTilePausedPresentationState(
        OperationTileElement *tile,
        bool paused)
    {
        HWND infoWindow = nullptr;
        bool hovered = false;

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it == g_circles.end())
            {
                return;
            }

            it->paused = paused;
            it->pausedStateKnown = true;
            infoWindow = it->infoWindow;
            hovered = it->circleHovered;
        }

        if (infoWindow && IsWindow(infoWindow))
        {
            UpdateInnerCircleAnimation(infoWindow);
            if (paused)
            {
                StopCurrentFileAnimation(infoWindow);

                // Paused is an intentionally animated state. Keep the
                // breathing effect active until the operation resumes.
                SetTimer(
                    infoWindow,
                    kCircleHoverAnimationTimer,
                    hovered
                        ? kCircleHoverAnimationIntervalMs
                        : kPausedBreathingIntervalMs,
                    nullptr);
            }
            else
            {
                // Hover still owns the animation timer while the pointer
                // remains over the interactive circle.
                if (hovered)
                {
                    SetTimer(
                        infoWindow,
                        kCircleHoverAnimationTimer,
                        kCircleHoverAnimationIntervalMs,
                        nullptr);
                }
                else
                {
                    KillTimer(
                        infoWindow,
                        kCircleHoverAnimationTimer);
                }

                PostMessageW(
                    infoWindow,
                    kCurrentFileAnimationMessage,
                    0,
                    0);
            }

            InvalidateInfoPanelForTile(tile, false);
        }
    }
    bool InvokeNativeActionFromInfoPanel(HWND infoWindow,
                                         PCWSTR elementName,
                                         PCWSTR actionName)
    {
        OperationTileElement *tile = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [infoWindow](CircleState const &state)
                { return state.infoWindow == infoWindow; });
            if (it == g_circles.end())
            {
                return false;
            }
            tile = it->tile;
        }

        bool isPauseResume =
            elementName &&
            lstrcmpW(elementName, L"eltPauseButton") == 0;
        bool wasPaused = false;
        bool pauseStateResolved = false;

        if (isPauseResume)
        {
            InfoPanelSnapshot beforeAction{};
            if (GetInfoPanelSnapshot(infoWindow, &beforeAction))
            {
                wasPaused = beforeAction.paused;
                pauseStateResolved = true;
            }
        }

        bool invoked =
            InvokeNativeActionForTile(tile, elementName, actionName);
        if (invoked && isPauseResume && pauseStateResolved)
        {
            // The native DirectUI action has been accepted by Explorer.
            // Mirror the resulting Pause / Resume state in our presentation.
            SetTilePausedPresentationState(tile, !wasPaused);
        }

        return invoked;
    }

    void StopCurrentFileAnimation(HWND infoWindow)
    {
        // Called only by the owning window thread, including teardown.
        KillTimer(infoWindow, kCurrentFileAnimationTimer);
        std::lock_guard<std::mutex> lock(g_circleMutex);
        for (CircleState &state : g_circles)
        {
            if (state.infoWindow == infoWindow)
            {
                state.currentFileAnimation.timerRunning = false;
                break;
            }
        }
    }

    double AdvanceProgressChase(double displayed,
                                double target,
                                double elapsedMs)
    {
        target = std::clamp(target, 0.0, 100.0);

        // Progress must never visually run ahead of the most recent real value.
        if (displayed > target)
        {
            return target;
        }

        if (displayed >= target)
        {
            return displayed;
        }

        // Keep following the real value instead of completing a short fixed
        // animation and waiting. The elapsed-time calculation keeps motion
        // consistent even when WM_TIMER delivery isn't perfectly regular.
        double chaseAmount =
            std::clamp(elapsedMs / 140.0, 0.0, 0.30);

        double next =
            displayed + (target - displayed) * chaseAmount;

        // Stop chasing once the remaining difference is smaller than a
        // visible fraction of a pixel. This prevents the animation timer
        // from running after the progress is visually complete.
        if (target - next < 0.05)
        {
            next = target;
        }

        return std::min(next, target);
    }

    void AdvanceCurrentFileAnimation(CurrentFileAnimation &animation,
                                     unsigned long long fileStartBytes,
                                     unsigned long long fileSize,
                                     double currentFileTarget,
                                     double overallTarget,
                                     bool animateCurrentFile,
                                     bool animateOverall,
                                     ULONGLONG now)
    {
        double elapsedMs = 16.0;

        if (animation.lastTick != 0 && now >= animation.lastTick)
        {
            elapsedMs = static_cast<double>(
                std::min<ULONGLONG>(
                    now - animation.lastTick,
                    50));
        }

        animation.lastTick = now;

        if (animateOverall)
        {
            overallTarget =
                std::clamp(overallTarget, 0.0, 100.0);

            if (!animation.overallInitialized)
            {
                animation.overallInitialized = true;
                animation.displayedOverallPercent =
                    std::min(
                        animation.displayedOverallPercent,
                        overallTarget);
            }

            animation.targetOverallPercent = overallTarget;

            animation.displayedOverallPercent =
                AdvanceProgressChase(
                    animation.displayedOverallPercent,
                    animation.targetOverallPercent,
                    elapsedMs);
        }

        if (animateCurrentFile)
        {
            currentFileTarget =
                std::clamp(currentFileTarget, 0.0, 100.0);

            bool newFile =
                !animation.identityValid ||
                animation.fileStartBytes != fileStartBytes ||
                animation.fileSize != fileSize;

            if (newFile)
            {
                animation.identityValid = true;
                animation.fileStartBytes = fileStartBytes;
                animation.fileSize = fileSize;
                animation.displayedPercent = 0.0;
            }

            animation.targetPercent = currentFileTarget;

            animation.displayedPercent =
                AdvanceProgressChase(
                    animation.displayedPercent,
                    animation.targetPercent,
                    elapsedMs);
        }
        else
        {
            animation.identityValid = false;
            animation.displayedPercent = 0.0;
            animation.targetPercent = 0.0;
        }
    }

    void UpdateCurrentFileAnimation(HWND infoWindow, bool timerTick)
    {
        CircleState circle{};
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [infoWindow](CircleState const &state)
                { return state.infoWindow == infoWindow; });
            if (it == g_circles.end() || !it->tile)
            {
                KillTimer(infoWindow, kCurrentFileAnimationTimer);
                return;
            }
            circle = *it;
        }

        // KillTimer doesn't remove already queued WM_TIMER messages.
        if (timerTick && !circle.currentFileAnimation.timerRunning)
        {
            return;
        }

        bool animateCurrentFile =
            g_showCurrentFileProgressBar &&
            ActiveElements().showProgressBar;

        bool animateOverall =
            ActiveElements().showCircle;

        if (g_unloading.load(std::memory_order_acquire) ||
            (!animateCurrentFile && !animateOverall) ||
            circle.paused ||
            IsHostInSpecialOperationState(circle.hostWindow))
        {
            StopCurrentFileAnimation(infoWindow);
            return;
        }

        bool currentFileValid = false;
        unsigned long long fileStartBytes = 0;
        unsigned long long fileSize = 0;
        double currentFileTarget = 0.0;

        double overallTarget =
            static_cast<double>(
                std::clamp(circle.progressPercent, 0, 100));

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(),
                g_transferSummaries.end(),
                [&circle](TransferSummaryState const &state)
                { return state.tile == circle.tile; });

            if (it != g_transferSummaries.end())
            {
                currentFileValid =
                    it->currentFileProgressValid &&
                    it->currentFileSize > 0;

                fileStartBytes = it->currentFileStartBytes;
                fileSize = it->currentFileSize;

                if (currentFileValid)
                {
                    long double rawCurrentFileTarget =
                        static_cast<long double>(
                            it->currentFileCompletedBytes) *
                        100.0L /
                        static_cast<long double>(
                            it->currentFileSize);

                    currentFileTarget =
                        static_cast<double>(
                            std::clamp<long double>(
                                rawCurrentFileTarget,
                                0.0L, 100.0L));
                }

                // Copy/Move overall progress follows transferred bytes.
                // Delete/Recycle must keep Explorer's native overall percent:
                // its byte accounting can reach the total before the actual
                // delete operation has finished.
                if (!(it->deleteLikeKnown && it->deleteLike) &&
                    it->bytesValid &&
                    it->totalBytes > 0)
                {
                    long double rawOverallTarget =
                        static_cast<long double>(
                            it->completedBytes) *
                        100.0L /
                        static_cast<long double>(
                            it->totalBytes);

                    overallTarget =
                        static_cast<double>(
                            std::clamp<long double>(
                                rawOverallTarget,
                                0.0L, 100.0L));
                }
            }
        }

        CurrentFileAnimation animation =
            circle.currentFileAnimation;

        bool wasRunning = animation.timerRunning;

        AdvanceCurrentFileAnimation(
            animation,
            fileStartBytes,
            fileSize,
            currentFileTarget,
            overallTarget,
            animateCurrentFile && currentFileValid,
            animateOverall,
            GetTickCount64());

        bool currentFileNeedsTimer =
            animateCurrentFile &&
            currentFileValid &&
            animation.displayedPercent <
                animation.targetPercent;

        bool overallNeedsTimer =
            animateOverall &&
            animation.displayedOverallPercent <
                animation.targetOverallPercent;

        animation.timerRunning =
            currentFileNeedsTimer ||
            overallNeedsTimer;

        if (animation.timerRunning &&
            !wasRunning &&
            !SetTimer(
                infoWindow,
                kCurrentFileAnimationTimer,
                16,
                nullptr))
        {
            // Resource failure falls back to truthful static progress.
            animation.displayedPercent =
                animation.targetPercent;
            animation.displayedOverallPercent =
                animation.targetOverallPercent;
            animation.timerRunning = false;
        }

        if (!animation.timerRunning)
        {
            KillTimer(
                infoWindow,
                kCurrentFileAnimationTimer);
        }

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);

            auto it = std::find_if(
                g_circles.begin(),
                g_circles.end(),
                [infoWindow, &circle](CircleState const &state)
                {
                    return state.infoWindow == infoWindow &&
                           state.tile == circle.tile;
                });

            if (it == g_circles.end())
            {
                KillTimer(
                    infoWindow,
                    kCurrentFileAnimationTimer);
                return;
            }

            it->currentFileAnimation = animation;
        }

        if (animation.displayedPercent !=
                circle.currentFileAnimation.displayedPercent ||
            animation.displayedOverallPercent !=
                circle.currentFileAnimation.displayedOverallPercent ||
            animation.identityValid !=
                circle.currentFileAnimation.identityValid ||
            animation.overallInitialized !=
                circle.currentFileAnimation.overallInitialized)
        {
            // Circle and current-file bar share one buffered presentation and
            // therefore stay visually synchronized.
            InvalidateInfoPanelForTile(
                circle.tile,
                false);
        }
    }

    LRESULT CALLBACK InfoPanelWindowProc(HWND window,
                                         UINT message,
                                         WPARAM wParam,
                                         LPARAM lParam)
    {
        if (message == WM_DESTROY ||
            (g_removeHostSubclassMessage &&
             message == g_removeHostSubclassMessage))
        {
            StopCurrentFileAnimation(window);
            KillTimer(window, kCircleHoverAnimationTimer);
            if (IsInnerCircleAnimationEnabled())
                KillTimer(window, kInnerCircleAnimationTimer);
        }
        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage)
        {
            return DestroyWindow(window) ? TRUE : FALSE;
        }
        if (g_unloading.load(std::memory_order_acquire))
        {
            StopCurrentFileAnimation(window);
            return DefWindowProcW(window, message, wParam, lParam);
        }

        switch (message)
        {
        case kCurrentFileAnimationMessage:
            UpdateInnerCircleAnimation(window);
            UpdateCurrentFileAnimation(window, false);
            return 0;
        case WM_TIMER:
            if (wParam == kInnerCircleAnimationTimer)
            {
                UpdateInnerCircleAnimation(window, true);
                return 0;
            }

            if (wParam == kCurrentFileAnimationTimer)
            {
                UpdateCurrentFileAnimation(window, true);
                return 0;
            }

            if (wParam == kCircleHoverAnimationTimer)
            {
                OperationTileElement *tile = nullptr;
                bool hovered = false;
                bool paused = false;

                {
                    std::lock_guard<std::mutex> lock(g_circleMutex);

                    auto it = std::find_if(
                        g_circles.begin(),
                        g_circles.end(),
                        [window](CircleState const &state)
                        {
                            return state.infoWindow == window;
                        });

                    if (it != g_circles.end())
                    {
                        tile = it->tile;
                        hovered = it->circleHovered;
                        paused =
                            it->pausedStateKnown &&
                            it->paused;
                    }
                }

                if (!hovered && !paused)
                {
                    KillTimer(
                        window,
                        kCircleHoverAnimationTimer);
                    return 0;
                }

                if (tile)
                {
                    InvalidateInfoPanelForTile(tile, false);
                }

                return 0;
            }
            break;
        case WM_PAINT:
            PaintInfoPanel(window);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            // The normal-operation surface is intentionally opaque and owns
            // its hit area. This prevents invisible native buttons underneath
            // from being activated at machine-dependent coordinates.
            if (IsHostInSpecialOperationState(
                    GetAncestor(window, GA_ROOT)))
            {
                return HTTRANSPARENT;
            }
            return HTCLIENT;
        case WM_LBUTTONUP:
        {
            POINT point{static_cast<short>(LOWORD(lParam)),
                        static_cast<short>(HIWORD(lParam))};
            RECT cancelRect{};
            GetInfoPanelCancelRect(window, &cancelRect);
            if (PtInRect(&cancelRect, point))
            {
                InvokeNativeActionFromInfoPanel(
                    window, L"eltCancelButton", L"cancel-top-x");
                return 0;
            }

            RECT pauseRect{};
            GetInfoPanelPauseRect(window, &pauseRect);
            if (PtInRect(&pauseRect, point))
            {
                InvokeNativeActionFromInfoPanel(
                    window, L"eltPauseButton", L"pause-resume");
                return 0;
            }

            RECT circleRect{};
            GetInfoPanelCircleActionRect(window, &circleRect);
            if (PtInRect(&circleRect, point))
            {
                InvokeNativeActionFromInfoPanel(
                    window,
                    L"eltPauseButton",
                    L"circle-pause-resume");
                return 0;
            }

            return 0;
        }
        case WM_MOUSEMOVE:
        {
            TRACKMOUSEEVENT tracking{};
            tracking.cbSize = sizeof(tracking);
            tracking.dwFlags = TME_LEAVE;
            tracking.hwndTrack = window;
            TrackMouseEvent(&tracking);

            POINT point{
                static_cast<short>(LOWORD(lParam)),
                static_cast<short>(HIWORD(lParam))};
            RECT circleRect{};
            GetInfoPanelCircleActionRect(window, &circleRect);

            SetCircleHoverState(
                window,
                PtInRect(&circleRect, point) != FALSE);
            break;
        }
        case WM_MOUSELEAVE:
            SetCircleHoverState(window, false);
            return 0;
        case WM_SETCURSOR:
        {
            POINT point{};
            if (GetCursorPos(&point))
            {
                ScreenToClient(window, &point);
                RECT cancelRect{};
                GetInfoPanelCancelRect(window, &cancelRect);
                RECT pauseRect{};
                GetInfoPanelPauseRect(window, &pauseRect);
                RECT circleRect{};
                GetInfoPanelCircleActionRect(window, &circleRect);

                bool overCircle =
                    PtInRect(&circleRect, point) != FALSE;

                SetCircleHoverState(window, overCircle);

                if (PtInRect(&cancelRect, point) ||
                    PtInRect(&pauseRect, point) ||
                    overCircle)
                {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }
            }
            break;
        }
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    OperationTileElement *GetFooterOverlayTile(HWND footerWindow)
    {
        return reinterpret_cast<OperationTileElement *>(
            GetWindowLongPtrW(footerWindow, GWLP_USERDATA));
    }

    struct FooterOverlaySnapshot
    {
        bool expanded = false;
        std::wstring displayModeLabel;
        std::wstring cancelLabel;
    };

    bool GetFooterOverlaySnapshot(OperationTileElement *tile,
                                  FooterOverlaySnapshot *snapshot)
    {
        if (!tile || !snapshot)
        {
            return false;
        }

        TransferSummaryState stateCopy{};
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it == g_transferSummaries.end() || !it->displayModeKnown)
            {
                return false;
            }
            stateCopy = *it;
        }

        snapshot->expanded = stateCopy.expanded;
        DirectUI::Element *displayModeButton =
            FindSkinElementWithAncestorFallback(
                stateCopy.operationTileRoot, stateCopy.tileHeaderRoot,
                stateCopy.operationTileRoot, L"eltDisplayModeBtn", true);
        snapshot->displayModeLabel = ReadDirectUiText(displayModeButton);
        if (snapshot->displayModeLabel.empty())
        {
            snapshot->displayModeLabel =
                snapshot->expanded ? L"Fewer details" : L"More details";
        }

        DirectUI::Element *cancelButton = FindSkinElement(
            stateCopy.operationTileRoot, stateCopy.tileHeaderRoot,
            L"eltCancelButton", false);
        snapshot->cancelLabel = ReadDirectUiText(cancelButton);
        if (snapshot->cancelLabel.empty())
        {
            snapshot->cancelLabel = L"Cancel";
        }
        return true;
    }

    void GetFooterCancelRect(HWND footerWindow, RECT *cancelRect)
    {
        if (!cancelRect)
        {
            return;
        }
        SetRectEmpty(cancelRect);
        if (!ActiveElements().showCancel)
        {
            return;
        }

        RECT clientRect{};
        UINT dpi = GetDpiForWindow(footerWindow);
        if (!dpi || !GetClientRect(footerWindow, &clientRect))
        {
            return;
        }

        LONG width = ScaleForDpi(kInfoPanelCancelWidth, dpi);
        LONG height = ScaleForDpi(kInfoPanelCancelHeight, dpi);
        LONG rightPadding = ScaleForDpi(kContentRightPadding, dpi);
        cancelRect->right =
            std::max<LONG>(clientRect.right - rightPadding, 0L);
        cancelRect->left =
            std::max<LONG>(cancelRect->right - width, 0L);
        cancelRect->top = std::max<LONG>(
            (clientRect.bottom - clientRect.top - height) / 2, 0L);
        cancelRect->bottom = std::min<LONG>(
            cancelRect->top + height, clientRect.bottom);
    }

    void DrawFooterOverlayFrame(HWND footerWindow,
                                HDC deviceContext,
                                RECT const &clientRect,
                                bool glassHostPaint = false,
                                PCWSTR portableCancel = nullptr)
    {
        int width = clientRect.right - clientRect.left;
        int height = clientRect.bottom - clientRect.top;
        if (width <= 0 || height <= 0)
        {
            return;
        }

        UINT dpi = GetDpiForWindow(footerWindow);
        if (!dpi)
        {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }

        ThemePalette theme = GetDrawingTheme(footerWindow);
        TypographyConfig const &type = ActiveTypography();

        FooterOverlaySnapshot snapshot{};
        if (portableCancel)
            snapshot.cancelLabel = portableCancel;
        else if (!GetFooterOverlaySnapshot(
                GetFooterOverlayTile(footerWindow), &snapshot))
        {
            snapshot.displayModeLabel = L"More details";
            snapshot.cancelLabel = L"Cancel";
        }

        Gdiplus::Graphics graphics(deviceContext);
        if (portableCancel)
            graphics.TranslateTransform(0, static_cast<Gdiplus::REAL>(clientRect.top));
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetTextRenderingHint(
            glassHostPaint
                ? Gdiplus::TextRenderingHintAntiAliasGridFit
                : Gdiplus::TextRenderingHintClearTypeGridFit);

        COLORREF footerBackground = theme.background;
        if (!glassHostPaint &&
            g_settings.customizationEnabled &&
            g_settings.preset == L"glass" &&
            g_settings.footerStyle == L"solid" &&
            g_settings.customFooterColor)
        {
            footerBackground = g_settings.footerColor;
        }

        Gdiplus::SolidBrush backgroundBrush(Gdiplus::Color(
            255, GetRValue(footerBackground), GetGValue(footerBackground),
            GetBValue(footerBackground)));
        if (!glassHostPaint)
        {
            graphics.FillRectangle(&backgroundBrush, 0, 0, width, height);
        }

        Gdiplus::Font footerFont(
            type.bodyFont.c_str(),
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.footerSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font footerFallback(
            L"Segoe UI",
            static_cast<Gdiplus::REAL>(ScaleForDpi(type.footerSize, dpi)),
            Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::Font *selectedFont =
            footerFont.GetLastStatus() == Gdiplus::Ok
                ? &footerFont
                : &footerFallback;

        COLORREF footerSecondaryText = HeaderAndFooterSecondaryText(theme);

        Gdiplus::SolidBrush secondaryBrush(Gdiplus::Color(
            255, GetRValue(footerSecondaryText),
            GetGValue(footerSecondaryText),
            GetBValue(footerSecondaryText)));
        Gdiplus::SolidBrush actionTextBrush(Gdiplus::Color(
            255, GetRValue(theme.actionText),
            GetGValue(theme.actionText), GetBValue(theme.actionText)));

        Gdiplus::REAL centerY =
            static_cast<Gdiplus::REAL>(height) / 2.0f;
        Gdiplus::REAL chevronX =
            static_cast<Gdiplus::REAL>(ScaleForDpi(40, dpi));
        Gdiplus::REAL half =
            static_cast<Gdiplus::REAL>(ScaleForDpi(4, dpi));
        Gdiplus::REAL rise =
            static_cast<Gdiplus::REAL>(ScaleForDpi(3, dpi));
        Gdiplus::Pen chevronPen(Gdiplus::Color(
                                    255, GetRValue(footerSecondaryText),
                                    GetGValue(footerSecondaryText),
                                    GetBValue(footerSecondaryText)),
                                1.0f);

        if (!portableCancel && snapshot.expanded)
        {
            graphics.DrawLine(&chevronPen,
                              chevronX - half, centerY + rise,
                              chevronX, centerY - rise);
            graphics.DrawLine(&chevronPen,
                              chevronX, centerY - rise,
                              chevronX + half, centerY + rise);
        }
        else if (!portableCancel)
        {
            graphics.DrawLine(&chevronPen,
                              chevronX - half, centerY - rise,
                              chevronX, centerY + rise);
            graphics.DrawLine(&chevronPen,
                              chevronX, centerY + rise,
                              chevronX + half, centerY - rise);
        }

        graphics.DrawString(
            snapshot.displayModeLabel.c_str(),
            -1, selectedFont,
            Gdiplus::PointF(
                static_cast<Gdiplus::REAL>(ScaleForDpi(55, dpi)),
                centerY -
                    static_cast<Gdiplus::REAL>(ScaleForDpi(8, dpi))),
            &secondaryBrush);

        RECT cancelRect{};
        GetFooterCancelRect(footerWindow, &cancelRect);
        if (portableCancel)
            OffsetRect(&cancelRect, 0, -(clientRect.top / 2));
        if (cancelRect.right > cancelRect.left &&
            cancelRect.bottom > cancelRect.top)
        {
            Gdiplus::RectF buttonBounds(
                static_cast<Gdiplus::REAL>(cancelRect.left),
                static_cast<Gdiplus::REAL>(cancelRect.top),
                static_cast<Gdiplus::REAL>(
                    cancelRect.right - cancelRect.left),
                static_cast<Gdiplus::REAL>(
                    cancelRect.bottom - cancelRect.top));
            Gdiplus::SolidBrush buttonBrush(Gdiplus::Color(
                255, GetRValue(theme.actionSurface),
                GetGValue(theme.actionSurface),
                GetBValue(theme.actionSurface)));
            COLORREF buttonBorderColor =
                IsGlassTheme() ? RGB(92, 121, 145) : theme.actionBorder;
            Gdiplus::Pen buttonBorder(Gdiplus::Color(
                                          255, GetRValue(buttonBorderColor),
                                          GetGValue(buttonBorderColor),
                                          GetBValue(buttonBorderColor)),
                                      1.0f);
            graphics.FillRectangle(&buttonBrush, buttonBounds);
            graphics.DrawRectangle(&buttonBorder, buttonBounds);
            Gdiplus::StringFormat centered;
            centered.SetAlignment(Gdiplus::StringAlignmentCenter);
            centered.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            graphics.DrawString(snapshot.cancelLabel.c_str(), -1,
                                selectedFont, buttonBounds, &centered,
                                &actionTextBrush);
        }
    }

    bool InvokeNativeDisplayModeFromFooter(HWND footerWindow)
    {
        OperationTileElement *tile = GetFooterOverlayTile(footerWindow);
        if (!tile)
        {
            return false;
        }

        TransferSummaryState state{};
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &candidate)
                { return candidate.tile == tile; });
            if (it == g_transferSummaries.end())
            {
                return false;
            }
            state = *it;
        }

        DirectUI::Element *displayModeButton =
            FindSkinElementWithAncestorFallback(
                state.operationTileRoot, state.tileHeaderRoot,
                state.operationTileRoot, L"eltDisplayModeBtn", true);
        if (!displayModeButton)
        {
            return false;
        }

        return InvokeDirectUiButtonDefaultAction(
            displayModeButton, L"more-fewer-details");
    }

    LRESULT CALLBACK FooterOverlayWindowProc(HWND window,
                                             UINT message,
                                             WPARAM wParam,
                                             LPARAM lParam)
    {
        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage)
        {
            return DestroyWindow(window) ? TRUE : FALSE;
        }
        if (g_unloading.load(std::memory_order_acquire))
        {
            return DefWindowProcW(window, message, wParam, lParam);
        }

        switch (message)
        {
        case WM_NCCREATE:
        {
            auto *create =
                reinterpret_cast<CREATESTRUCTW *>(lParam);
            SetWindowLongPtrW(
                window, GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(
                    create->lpCreateParams));
            return TRUE;
        }
        case WM_PAINT:
        {
            PAINTSTRUCT paint{};
            HDC paintDc = BeginPaint(window, &paint);
            if (!paintDc)
            {
                return 0;
            }

            RECT client{};
            if (!GetClientRect(window, &client))
            {
                EndPaint(window, &paint);
                return 0;
            }

            int width = client.right - client.left;
            int height = client.bottom - client.top;
            HDC memoryDc =
                width > 0 && height > 0
                    ? CreateCompatibleDC(paintDc)
                    : nullptr;
            HBITMAP backBuffer =
                memoryDc
                    ? CreateCompatibleBitmap(paintDc, width, height)
                    : nullptr;
            HGDIOBJ oldBitmap =
                backBuffer
                    ? SelectObject(memoryDc, backBuffer)
                    : nullptr;

            if (memoryDc && backBuffer && oldBitmap &&
                oldBitmap != HGDI_ERROR)
            {
                DrawFooterOverlayFrame(window, memoryDc, client);
                BitBlt(paintDc, 0, 0, width, height,
                       memoryDc, 0, 0, SRCCOPY);
                SelectObject(memoryDc, oldBitmap);
            }
            else
            {
                DrawFooterOverlayFrame(window, paintDc, client);
            }

            if (backBuffer)
            {
                DeleteObject(backBuffer);
            }
            if (memoryDc)
            {
                DeleteDC(memoryDc);
            }

            EndPaint(window, &paint);
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            if (IsHostInSpecialOperationState(
                    GetAncestor(window, GA_ROOT)))
            {
                return HTTRANSPARENT;
            }
            return HTCLIENT;
        case WM_LBUTTONUP:
        {
            POINT point{static_cast<short>(LOWORD(lParam)),
                        static_cast<short>(HIWORD(lParam))};
            RECT cancelRect{};
            GetFooterCancelRect(window, &cancelRect);
            if (PtInRect(&cancelRect, point))
            {
                InvokeNativeActionForTile(
                    GetFooterOverlayTile(window),
                    L"eltCancelButton", L"cancel");
            }
            else
            {
                InvokeNativeDisplayModeFromFooter(window);
            }
            return 0;
        }
        case WM_SETCURSOR:
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
        return DefWindowProcW(window, message, wParam, lParam);
    }

    HWND GetFooterOverlayWindow(HWND hostWindow)
    {
        return hostWindow && IsWindow(hostWindow)
                   ? FindWindowExW(hostWindow, nullptr,
                                   kFooterOverlayWindowClass,
                                   nullptr)
                   : nullptr;
    }

    bool GetGlassFooterBounds(HWND hostWindow,
                              HWND *footerWindow,
                              RECT *hostBounds)
    {
        if (!UseGlassFooter() || IsHostInSpecialOperationState(hostWindow))
        {
            return false;
        }

        HWND footer = GetFooterOverlayWindow(hostWindow);
        RECT screenBounds{};
        if (!footer || !GetWindowRect(footer, &screenBounds))
        {
            return false;
        }
        POINT origin{screenBounds.left, screenBounds.top};
        if (!ScreenToClient(hostWindow, &origin))
        {
            return false;
        }
        *footerWindow = footer;
        *hostBounds = {origin.x, origin.y,
                       origin.x + screenBounds.right - screenBounds.left,
                       origin.y + screenBounds.bottom - screenBounds.top};
        return hostBounds->right > hostBounds->left &&
               hostBounds->bottom > hostBounds->top;
    }

    void DrawGlassHostFooter(HWND hostWindow, HDC deviceContext)
    {
        HWND footerWindow = nullptr;
        RECT bounds{};
        if (!GetGlassFooterBounds(hostWindow, &footerWindow, &bounds))
        {
            return;
        }

        int savedDc = SaveDC(deviceContext);
        if (!savedDc)
        {
            return;
        }
        if (SetViewportOrgEx(deviceContext, bounds.left, bounds.top, nullptr))
        {
            RECT local{0, 0, bounds.right - bounds.left,
                       bounds.bottom - bounds.top};
            if (IntersectClipRect(deviceContext, 0, 0,
                                  local.right, local.bottom) != ERROR)
            {
                DrawFooterOverlayFrame(
                    footerWindow, deviceContext, local, true);
            }
        }
        RestoreDC(deviceContext, savedDc);
    }

    bool RouteGlassFooterMouseMessage(HWND hostWindow,
                                      UINT message,
                                      WPARAM wParam,
                                      LPARAM lParam,
                                      LRESULT *result)
    {
        if (message != WM_LBUTTONUP && message != WM_SETCURSOR &&
            message != WM_MOUSEACTIVATE)
        {
            return false;
        }
        if (message != WM_LBUTTONUP && LOWORD(lParam) != HTCLIENT)
        {
            return false;
        }

        HWND footerWindow = nullptr;
        RECT bounds{};
        if (!GetGlassFooterBounds(hostWindow, &footerWindow, &bounds))
        {
            return false;
        }
        POINT point{};
        if (message == WM_LBUTTONUP)
        {
            point = {static_cast<short>(LOWORD(lParam)),
                     static_cast<short>(HIWORD(lParam))};
        }
        else if (!GetCursorPos(&point) ||
                 !ScreenToClient(hostWindow, &point))
        {
            return false;
        }
        if (!PtInRect(&bounds, point))
        {
            return false;
        }

        if (message == WM_LBUTTONUP)
        {
            lParam = MAKELPARAM(point.x - bounds.left, point.y - bounds.top);
        }
        else if (message == WM_SETCURSOR)
        {
            wParam = reinterpret_cast<WPARAM>(footerWindow);
        }
        // The hidden footer remains the existing command/geometry anchor.
        // Its procedure still handles hit testing, native commands, the hand
        // cursor and MA_NOACTIVATE. No transparent child surface is involved.
        *result = SendMessageW(footerWindow, message, wParam, lParam);
        return true;
    }

    void PositionFooterOverlay(OperationTileElement *tile)
    {
        if (!tile || !g_footerOverlayClassAtom)
        {
            return;
        }

        HWND hostWindow = GetRegisteredCircleHost(tile);
        if (!hostWindow || !IsWindow(hostWindow) ||
            IsHostInSpecialOperationState(hostWindow))
        {
            return;
        }

        RECT clientRect{};
        UINT dpi = GetDpiForWindow(hostWindow);
        if (!dpi || !GetClientRect(hostWindow, &clientRect))
        {
            return;
        }

        int overlayHeight =
            ScaleForDpi(kFooterOverlayHeight, dpi);
        int overlayTop =
            std::max(static_cast<int>(clientRect.bottom) -
                         overlayHeight - 1,
                     0);
        overlayHeight =
            std::max(static_cast<int>(clientRect.bottom) - overlayTop, 1);
        int overlayWidth =
            std::max(static_cast<int>(clientRect.right), 1);

        HWND footerWindow = GetFooterOverlayWindow(hostWindow);
        bool created = false;
        if (!footerWindow)
        {
            footerWindow = CreateWindowExW(
                WS_EX_NOACTIVATE | WS_EX_NOPARENTNOTIFY,
                kFooterOverlayWindowClass, nullptr,
                WS_CHILD | WS_CLIPSIBLINGS,
                0, overlayTop, overlayWidth, overlayHeight,
                hostWindow, nullptr, g_circleClassInstance, tile);
            created = footerWindow != nullptr;
        }
        if (!footerWindow)
        {
            FailHostTransferViewport(hostWindow, L"footer-creation");
            return;
        }

        if (GetWindowLongPtrW(footerWindow, GWLP_USERDATA) !=
            reinterpret_cast<LONG_PTR>(tile))
        {
            SetWindowLongPtrW(
                footerWindow, GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(tile));
        }

        RECT oldBounds{};
        bool haveOldBounds = false;
        bool geometryChanged = true;
        RECT currentScreen{};
        if (GetWindowRect(footerWindow, &currentScreen))
        {
            POINT origin{currentScreen.left, currentScreen.top};
            if (ScreenToClient(hostWindow, &origin))
            {
                oldBounds = {origin.x, origin.y,
                             origin.x + currentScreen.right - currentScreen.left,
                             origin.y + currentScreen.bottom - currentScreen.top};
                haveOldBounds = true;
                geometryChanged =
                    origin.x != 0 || origin.y != overlayTop ||
                    oldBounds.right - oldBounds.left != overlayWidth ||
                    oldBounds.bottom - oldBounds.top != overlayHeight;
            }
        }

        bool glass = UseGlassFooter();
        bool isVisible = (GetWindowLongPtrW(footerWindow, GWL_STYLE) &
                          WS_VISIBLE) != 0;
        bool shouldShow = !glass;
        bool visibilityChanged = isVisible != shouldShow;
        if (!created && !geometryChanged && !visibilityChanged)
        {
            return;
        }

        if (geometryChanged || visibilityChanged)
        {
            UINT flags = SWP_NOACTIVATE | SWP_NOOWNERZORDER |
                         (glass ? SWP_HIDEWINDOW | SWP_NOZORDER
                                : SWP_SHOWWINDOW);
            if (!SetWindowPos(footerWindow, HWND_TOP,
                              0, overlayTop, overlayWidth, overlayHeight,
                              flags))
            {
                FailHostTransferViewport(hostWindow, L"footer-position");
                return;
            }
        }

        if (glass)
        {
            // The footer's Glass pixels live in the host. Repaint only the
            // old and new footer rectangles when placement actually changes.
            if (!IsHostInSpecialOperationState(hostWindow))
            {
                if (haveOldBounds && geometryChanged && !created)
                {
                    InvalidateRect(hostWindow, &oldBounds, FALSE);
                }
                RECT newBounds{0, overlayTop, overlayWidth,
                               overlayTop + overlayHeight};
                InvalidateRect(hostWindow, &newBounds, FALSE);
            }
        }
        else
        {
            InvalidateRect(footerWindow, nullptr, FALSE);
        }
    }

    void ForgetCircleWindow(HWND circleWindow);

    LRESULT CALLBACK ProgressCircleWindowProc(HWND window,
                                              UINT message,
                                              WPARAM wParam,
                                              LPARAM lParam)
    {
        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage)
        {
            return DestroyWindow(window) ? TRUE : FALSE;
        }
        if (g_unloading.load(std::memory_order_acquire) &&
            message != WM_NCDESTROY)
        {
            return DefWindowProcW(window, message, wParam, lParam);
        }

        switch (message)
        {
        case WM_PAINT:
            PaintProgressCircle(window);
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_NCDESTROY:
            ForgetCircleWindow(window);
            break;
        }

        return DefWindowProcW(window, message, wParam, lParam);
    }

    void RemoveHostSubclassRecord(HWND hostWindow)
    {
        RemovePropW(hostWindow, kAccentPending);
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find(g_subclassedHosts.begin(),
                                g_subclassedHosts.end(), hostWindow);
            if (it != g_subclassedHosts.end())
            {
                g_subclassedHosts.erase(it);
            }
            auto requestIt = std::find_if(
                g_hostPositionRequests.begin(), g_hostPositionRequests.end(),
                [hostWindow](HostPositionRequest const &request)
                {
                    return request.hostWindow == hostWindow;
                });
            if (requestIt != g_hostPositionRequests.end())
            {
                g_hostPositionRequests.erase(requestIt);
            }
        }
        ForgetHostNativeGeometry(hostWindow);
        ForgetHostTransferViewport(hostWindow);
    }

    bool RemoveDestroyedHostRecords(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        for (CircleState const &state : g_circles)
        {
            if (state.hostWindow == hostWindow &&
                ((state.circleWindow && IsWindow(state.circleWindow)) ||
                 (state.infoWindow && IsWindow(state.infoWindow)) ||
                 (state.progressWindow && IsWindow(state.progressWindow))))
            {
                return false;
            }
        }

        g_circles.erase(
            std::remove_if(
                g_circles.begin(), g_circles.end(),
                [hostWindow](CircleState const &state)
                { return state.hostWindow == hostWindow; }),
            g_circles.end());
        g_subclassedHosts.erase(
            std::remove(g_subclassedHosts.begin(),
                        g_subclassedHosts.end(), hostWindow),
            g_subclassedHosts.end());
        g_hostPositionRequests.erase(
            std::remove_if(
                g_hostPositionRequests.begin(),
                g_hostPositionRequests.end(),
                [hostWindow](HostPositionRequest const &request)
                { return request.hostWindow == hostWindow; }),
            g_hostPositionRequests.end());
        ForgetHostNativeGeometry(hostWindow);
        ForgetHostTransferViewport(hostWindow);
        return true;
    }

    PCWSTR TakeProgressCirclePositionReason(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        auto it = std::find_if(
            g_hostPositionRequests.begin(), g_hostPositionRequests.end(),
            [hostWindow](HostPositionRequest const &request)
            {
                return request.hostWindow == hostWindow;
            });
        if (it == g_hostPositionRequests.end())
        {
            return nullptr;
        }
        PCWSTR reason = it->reason;
        g_hostPositionRequests.erase(it);
        return reason;
    }

    bool RemoveProgressWindowSubclassForTeardown(HWND progressWindow)
    {
        if (!progressWindow || !IsWindow(progressWindow))
        {
            return true;
        }

        DWORD progressWindowThreadId =
            GetWindowThreadProcessId(progressWindow, nullptr);
        if (progressWindowThreadId != GetCurrentThreadId())
        {
            HWND hostWindow = GetAncestor(progressWindow, GA_ROOT);
            DWORD_PTR result = FALSE;
            if (hostWindow &&
                GetWindowThreadProcessId(hostWindow, nullptr) ==
                    progressWindowThreadId &&
                SendMessageTimeoutW(
                    hostWindow, g_removeHostSubclassMessage,
                    kRemoveProgressWindowSubclassCommand,
                    reinterpret_cast<LPARAM>(progressWindow),
                    SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result) &&
                result == TRUE)
            {
                return true;
            }

            Wh_Log(L"Presentation teardown owning-thread progress subclass "
                   L"removal was not acknowledged hwnd=%p",
                   reinterpret_cast<void *>(progressWindow));
            return false;
        }

        DWORD_PTR referenceData = 0;
        if (!GetWindowSubclass(progressWindow,
                               NativeProgressWindowSubclassProc,
                               kProgressWindowSubclassId, &referenceData))
        {
            return true;
        }

        BOOL removed = RemoveWindowSubclass(
            progressWindow, NativeProgressWindowSubclassProc,
            kProgressWindowSubclassId);
        DWORD removeError = removed ? ERROR_SUCCESS : GetLastError();
        if (GetWindowSubclass(progressWindow,
                              NativeProgressWindowSubclassProc,
                              kProgressWindowSubclassId, &referenceData))
        {
            Wh_Log(L"Presentation teardown failed to remove progress "
                   L"subclass hwnd=%p error=%lu",
                   reinterpret_cast<void *>(progressWindow),
                   removeError);
            return false;
        }

        return true;
    }

    bool DestroyWindowOnOwningThread(HWND window, PCWSTR role)
    {
        if (!window || !IsWindow(window))
        {
            return true;
        }

        if (GetWindowThreadProcessId(window, nullptr) !=
            GetCurrentThreadId())
        {
            DWORD_PTR result = FALSE;
            if (SendMessageTimeoutW(
                    window, g_removeHostSubclassMessage, 0, 0,
                    SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result) &&
                result == TRUE &&
                !IsWindow(window))
            {
                return true;
            }

            Wh_Log(L"Presentation teardown owning-thread destruction was "
                   L"not acknowledged role=%s hwnd=%p",
                   role, reinterpret_cast<void *>(window));
            return false;
        }

        if (!DestroyWindow(window) && IsWindow(window))
        {
            Wh_Log(L"Presentation teardown DestroyWindow failed role=%s "
                   L"hwnd=%p error=%lu",
                   role, reinterpret_cast<void *>(window), GetLastError());
            return false;
        }

        return true;
    }

    bool CleanupCircleStateResources(CircleState *state,
                                     bool destroyCircleAnchor)
    {
        if (!state)
        {
            return true;
        }

        if (!RemoveProgressWindowSubclassForTeardown(
                state->progressWindow))
        {
            return false;
        }
        state->progressWindow = nullptr;

        if (!DestroyWindowOnOwningThread(state->infoWindow,
                                         L"information-panel"))
        {
            return false;
        }
        state->infoWindow = nullptr;

        if (destroyCircleAnchor &&
            !DestroyWindowOnOwningThread(state->circleWindow,
                                         L"circle-anchor"))
        {
            return false;
        }

        return true;
    }

    bool CircleStateRecordsHaveSameIdentity(CircleState const &candidate,
                                            CircleState const &state)
    {
        if (state.circleWindow)
        {
            return candidate.circleWindow == state.circleWindow;
        }
        if (state.progressWindow)
        {
            return candidate.progressWindow == state.progressWindow;
        }
        if (state.infoWindow)
        {
            return candidate.infoWindow == state.infoWindow;
        }
        return false;
    }

    void EraseCircleStateRecord(CircleState const &state)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        auto it = std::find_if(
            g_circles.begin(), g_circles.end(),
            [&state](CircleState const &candidate)
            {
                return CircleStateRecordsHaveSameIdentity(candidate, state);
            });
        if (it != g_circles.end())
        {
            g_circles.erase(it);
        }
    }

    void RetainCleanupOnlyCircleState(CircleState state,
                                      PCWSTR reason)
    {
        state.tile = nullptr;
        state.positionValid = false;
        bool shouldLog = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [&state](CircleState const &candidate)
                {
                    return CircleStateRecordsHaveSameIdentity(candidate, state);
                });
            if (it == g_circles.end())
            {
                g_circles.push_back(state);
                shouldLog = true;
            }
            else
            {
                shouldLog = it->tile != nullptr;
                *it = state;
            }
        }

        if (shouldLog)
        {
            Wh_Log(L"Presentation cleanup retained for teardown reason=%s "
                   L"host=%p circle=%p info=%p progress=%p",
                   reason, reinterpret_cast<void *>(state.hostWindow),
                   reinterpret_cast<void *>(state.circleWindow),
                   reinterpret_cast<void *>(state.infoWindow),
                   reinterpret_cast<void *>(state.progressWindow));
        }
    }

    void ForgetCircleWindow(HWND circleWindow)
    {
        if (!circleWindow)
        {
            return;
        }

        CircleState state{};
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [circleWindow](CircleState const &candidate)
                {
                    return candidate.circleWindow &&
                           candidate.circleWindow == circleWindow;
                });
            if (it == g_circles.end())
            {
                return;
            }
            state = *it;
        }

        if (!CleanupCircleStateResources(&state, false))
        {
            RetainCleanupOnlyCircleState(
                state, L"circle-anchor-destruction");
            return;
        }

        EraseCircleStateRecord(state);
    }

    bool DestroyProgressCirclesForHost(HWND hostWindow)
    {
        if (!DestroyHostTransferViewport(hostWindow))
            return false;
        std::vector<CircleState> states;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState const &state : g_circles)
            {
                if (state.hostWindow == hostWindow)
                {
                    states.push_back(state);
                }
            }
        }

        // Every call is made by the owning host UI thread. Remove callbacks
        // into this module before destroying their custom lifetime anchors.
        for (CircleState const &state : states)
        {
            if (!RemoveProgressWindowSubclassForTeardown(
                    state.progressWindow))
            {
                return false;
            }
        }

        for (CircleState const &state : states)
        {
            if (!DestroyWindowOnOwningThread(state.infoWindow,
                                             L"information-panel"))
            {
                return false;
            }
            if (state.circleWindow && IsWindow(state.circleWindow))
            {
                if (!DestroyWindowOnOwningThread(state.circleWindow,
                                                 L"circle-anchor"))
                {
                    return false;
                }
            }
            else if (state.circleWindow)
            {
                ForgetCircleWindow(state.circleWindow);
            }
            else
            {
                EraseCircleStateRecord(state);
            }
        }

        HWND footerWindow = GetFooterOverlayWindow(hostWindow);
        if (!DestroyWindowOnOwningThread(footerWindow, L"footer-overlay"))
        {
            return false;
        }

        return true;
    }

    void CancelDeferredDisplaySnapshotsForHost(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
        g_deferredDisplaySnapshots.erase(
            std::remove_if(
                g_deferredDisplaySnapshots.begin(),
                g_deferredDisplaySnapshots.end(),
                [hostWindow](DeferredDisplaySnapshot const &snapshot)
                { return snapshot.hostWindow == hostWindow; }),
            g_deferredDisplaySnapshots.end());
    }

    void CancelDeferredDisplaySnapshotsForTile(OperationTileElement *tile)
    {
        std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
        g_deferredDisplaySnapshots.erase(
            std::remove_if(
                g_deferredDisplaySnapshots.begin(),
                g_deferredDisplaySnapshots.end(),
                [tile](DeferredDisplaySnapshot const &snapshot)
                { return snapshot.tile == tile; }),
            g_deferredDisplaySnapshots.end());
    }

    bool LooksLikeNativeProgressCaption(PCWSTR text)
    {
        return text && *text && wcsstr(text, L"%") != nullptr &&
               wcsstr(text, L" / ") == nullptr;
    }

    bool LooksLikeTransferSummaryCaption(PCWSTR text)
    {
        if (!text || !*text)
        {
            return false;
        }

        // Explorer can use either the full "x / y (p%)" form or a transient
        // "x / y" form while returning from a native special state. This is
        // classification only; Explorer remains the owner of the caption.
        return wcsstr(text, L" / ") != nullptr;
    }

    bool IsKnownSpecialOperationCaption(PCWSTR caption)
    {
        if (!caption || !*caption)
        {
            return false;
        }

        // Non-authoritative English heuristics observed on this shell build.
        // DirectUI normal-presentation validation remains authoritative.
        return lstrcmpW(caption, L"Replace or Skip Files") == 0 ||
               lstrcmpW(caption, L"File In Use") == 0 ||
               lstrcmpW(caption, L"Folder In Use") == 0 ||
               lstrcmpW(caption, L"Item Not Found") == 0;
    }

    bool IsHostInSpecialOperationState(HWND hostWindow)
    {
        if (!hostWindow)
        {
            return false;
        }

        if (ReadHostScrollState(hostWindow).failed)
        {
            return true;
        }

        std::lock_guard<std::mutex> lock(g_hostPresentationMutex);
        auto it = std::find_if(
            g_hostPresentationStates.begin(),
            g_hostPresentationStates.end(),
            [hostWindow](HostPresentationState const &state)
            { return state.hostWindow == hostWindow; });
        return it != g_hostPresentationStates.end() &&
               it->specialOperationState;
    }

    void SetHostCaptionDrawingSuppressed(
        HWND hostWindow,
        bool suppressed)
    {
        if (!hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        WTA_OPTIONS options{};
        options.dwFlags =
            suppressed ? WTNCA_NODRAWCAPTION : 0;
        options.dwMask = WTNCA_NODRAWCAPTION;

        HRESULT result = SetWindowThemeAttribute(
            hostWindow,
            WTA_NONCLIENT,
            &options,
            sizeof(options));

        if (FAILED(result))
        {
            Wh_Log(
                L"Caption drawing update failed result=0x%08X hwnd=%p",
                static_cast<unsigned int>(result),
                reinterpret_cast<void *>(hostWindow));
        }
    }

    void ForgetHostPresentationState(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_hostPresentationMutex);
        g_hostPresentationStates.erase(
            std::remove_if(
                g_hostPresentationStates.begin(),
                g_hostPresentationStates.end(),
                [hostWindow](HostPresentationState const &state)
                { return state.hostWindow == hostWindow; }),
            g_hostPresentationStates.end());
    }

    void SetNativeDuplicatePresentation(
        TransferSummaryState const &state,
        bool customNormalMode)
    {
        if (!Element_GetVisible_Original ||
            !Element_SetVisible_Original ||
            !state.tile ||
            !state.operationTileRoot)
        {
            return;
        }

        auto find = [&state](PCWSTR name, bool headerFallback = false)
        {
            return FindSkinElement(
                state.operationTileRoot, state.tileHeaderRoot,
                name, headerFallback);
        };

        auto *chart = find(L"eltRateChart_New");
        // Suppress just the selected ID. On restore, match any previously
        // owned legacy chart that is still a live descendant.
        auto *legacy = (!chart || !customNormalMode) ? find(L"eltRateChart") : nullptr;
        std::vector<DirectUI::Element *> elements{
            state.tileHeaderRoot,
            find(L"eltSummary"),
            find(L"eltDetails"),
            find(L"eltChartArea"),
            chart, legacy,
            find(L"eltProgressBarContainer"),
            find(L"eltProgressBar")};

        if (customNormalMode)
        {
            std::vector<DirectUI::Element *> alreadyOwned;
            {
                std::lock_guard<std::mutex> lock(
                    g_transferSummaryMutex);

                auto it = std::find_if(
                    g_transferSummaries.begin(),
                    g_transferSummaries.end(),
                    [&state](TransferSummaryState const &candidate)
                    {
                        return candidate.tile == state.tile &&
                               candidate.operationTileRoot ==
                                   state.operationTileRoot;
                    });

                if (it == g_transferSummaries.end())
                {
                    return;
                }

                alreadyOwned = it->nativeElementsHiddenByMod;
            }

            std::vector<DirectUI::Element *> newlyHidden;

            for (DirectUI::Element *element : elements)
            {
                if (!element)
                {
                    continue;
                }

                bool owned =
                    std::find(
                        alreadyOwned.begin(),
                        alreadyOwned.end(),
                        element) != alreadyOwned.end();

                if (owned)
                {
                    // Explorer may have made an element visible again
                    // during an unrelated native refresh. We still own
                    // its original visible state, so suppress it again
                    // without changing the saved restoration record.
                    if (Element_GetVisible_Original(element))
                    {
                        Element_SetVisible_Original(element, false);
                    }
                    continue;
                }

                if (!Element_GetVisible_Original(element))
                {
                    // It was already hidden by Explorer. Do not claim
                    // ownership and never force it visible later.
                    continue;
                }

                HRESULT result =
                    Element_SetVisible_Original(element, false);

                if (SUCCEEDED(result))
                {
                    newlyHidden.push_back(element);
                }
            }

            if (newlyHidden.empty())
            {
                return;
            }

            bool stateStillLive = false;
            {
                std::lock_guard<std::mutex> lock(
                    g_transferSummaryMutex);

                auto it = std::find_if(
                    g_transferSummaries.begin(),
                    g_transferSummaries.end(),
                    [&state](TransferSummaryState const &candidate)
                    {
                        return candidate.tile == state.tile &&
                               candidate.operationTileRoot ==
                                   state.operationTileRoot;
                    });

                if (it != g_transferSummaries.end())
                {
                    stateStillLive = true;

                    for (DirectUI::Element *element : newlyHidden)
                    {
                        if (std::find(
                                it->nativeElementsHiddenByMod.begin(),
                                it->nativeElementsHiddenByMod.end(),
                                element) ==
                            it->nativeElementsHiddenByMod.end())
                        {
                            it->nativeElementsHiddenByMod.push_back(
                                element);
                        }
                    }
                }
            }

            if (!stateStillLive)
            {
                // Registration disappeared while applying suppression.
                // Undo only the changes made by this invocation.
                for (DirectUI::Element *element : newlyHidden)
                {
                    Element_SetVisible_Original(element, true);
                }
            }

            return;
        }

        std::vector<DirectUI::Element *> ownedElements;
        {
            std::lock_guard<std::mutex> lock(
                g_transferSummaryMutex);

            auto it = std::find_if(
                g_transferSummaries.begin(),
                g_transferSummaries.end(),
                [&state](TransferSummaryState const &candidate)
                {
                    return candidate.tile == state.tile &&
                           candidate.operationTileRoot ==
                               state.operationTileRoot;
                });

            if (it == g_transferSummaries.end())
            {
                return;
            }

            ownedElements.swap(it->nativeElementsHiddenByMod);
        }

        std::vector<DirectUI::Element *> failedRestores;

        for (DirectUI::Element *element : ownedElements)
        {
            if (!element ||
                std::find(elements.begin(), elements.end(), element) ==
                    elements.end())
            {
                // The old descendant is no longer part of this live
                // tile. Do not dereference or alter a replacement.
                continue;
            }

            if (Element_GetVisible_Original(element))
            {
                continue;
            }

            HRESULT result =
                Element_SetVisible_Original(element, true);

            if (FAILED(result))
            {
                failedRestores.push_back(element);
            }
        }

        if (!failedRestores.empty())
        {
            std::lock_guard<std::mutex> lock(
                g_transferSummaryMutex);

            auto it = std::find_if(
                g_transferSummaries.begin(),
                g_transferSummaries.end(),
                [&state](TransferSummaryState const &candidate)
                {
                    return candidate.tile == state.tile &&
                           candidate.operationTileRoot ==
                               state.operationTileRoot;
                });

            if (it != g_transferSummaries.end())
            {
                for (DirectUI::Element *element : failedRestores)
                {
                    if (std::find(
                            it->nativeElementsHiddenByMod.begin(),
                            it->nativeElementsHiddenByMod.end(),
                            element) ==
                        it->nativeElementsHiddenByMod.end())
                    {
                        it->nativeElementsHiddenByMod.push_back(
                            element);
                    }
                }
            }
        }
    }
    void RestoreNativePresentationForHost(HWND hostWindow)
    {
        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }
        for (TransferSummaryState const &state : states)
        {
            if (state.tile && GetRegisteredCircleHost(state.tile) == hostWindow)
            {
                SetNativeDuplicatePresentation(state, false);
            }
        }
    }

    void RestoreGlassDirectUiForHost(HWND hostWindow);

    void HideCustomPresentationForHost(HWND hostWindow)
    {
        SuspendHostTransferViewport(hostWindow);
        SetHostCaptionDrawingSuppressed(hostWindow, false);

        // Special Explorer states must temporarily leave the
        // full-client Acrylic presentation before native DirectUI
        // becomes visible again.
        if (IsGlassTheme())
        {
            ResetUnifiedHostChrome(hostWindow);
        }

        RestoreNativePresentationForHost(hostWindow);

        if (IsGlassTheme())
        {
            RestoreGlassDirectUiForHost(hostWindow);
        }
        if (ShouldApplyNativeColorOverrides())
        {
            if (!IsGlassTheme())
                ResetUnifiedHostChrome(hostWindow);
            HWND operationTileHost =
                FindDescendantWindowByClass(
                    hostWindow, L"OperationTileHost");
            if (operationTileHost)
            {
                InvalidateRect(operationTileHost, nullptr, TRUE);
            }
        }

        std::vector<HWND> windows;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState &state : g_circles)
            {
                if (state.hostWindow != hostWindow)
                {
                    continue;
                }

                state.positionValid = false;
                state.circleHovered = false;
                if (state.circleWindow)
                {
                    windows.push_back(state.circleWindow);
                }
                if (state.infoWindow)
                {
                    windows.push_back(state.infoWindow);
                }
            }
        }

        for (HWND child : windows)
        {
            if (child && IsWindow(child))
            {
                StopCurrentFileAnimation(child);
                RECT empty{};
                UpdateInnerCircleAnimation(child, false, &empty);
                KillTimer(
                    child,
                    kCircleHoverAnimationTimer);
            }
            if (child && IsWindow(child) && IsWindowVisible(child))
            {
                ShowWindow(child, SW_HIDE);
            }
        }

        HWND footerWindow = GetFooterOverlayWindow(hostWindow);
        if (footerWindow && IsWindowVisible(footerWindow))
        {
            ShowWindow(footerWindow, SW_HIDE);
        }
    }

    void ScheduleCustomReapplyForHost(HWND hostWindow,
                                      bool resumeTransferState)
    {
        // A failed custom viewport stays native for this HWND's lifetime.
        if (ReadHostScrollState(hostWindow).failed)
        {
            return;
        }
        SetHostCaptionDrawingSuppressed(
            hostWindow,
            g_settings.hideTitleBarPercentage);

        if (IsGlassTheme())
        {
            if (!TryApplyGlassChrome(hostWindow))
            {
                FailHostTransferViewport(hostWindow, L"mica-backdrop");
                return;
            }
            // Returning from Explorer's native special view replaces the
            // whole client surface, even when the footer geometry is stable.
            InvalidateRect(hostWindow, nullptr, FALSE);
        }
        ApplyHostThemeColors(hostWindow);

        std::vector<OperationTileElement *> hostTiles;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState const &circle : g_circles)
            {
                if (circle.hostWindow == hostWindow && circle.tile)
                {
                    hostTiles.push_back(circle.tile);
                }
            }
        }

        if (resumeTransferState)
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            for (TransferSummaryState &state : g_transferSummaries)
            {
                if (std::find(hostTiles.begin(), hostTiles.end(), state.tile) ==
                    hostTiles.end())
                {
                    continue;
                }

                // After Replace/Skip and similar native interruption UIs,
                // Explorer can resume item progress while its byte-rate/
                // completed-byte counters temporarily remain at zero. Keep
                // using Explorer's actual operation engine, but switch our
                // presentation to the per-owner measured fallback until this
                // tile is destroyed.
                state.resumedFromSpecialState = true;
                state.preferMeasuredRate = true;
                state.nativeDisplayRateValid = false;
                state.measuredDisplayRate = 0.0;
                state.measuredDisplayRateValid = false;
                state.measuredSampleInitialized = false;
                state.nativeRateHistory.clear();
            }
        }

        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        for (TransferSummaryState const &state : states)
        {
            if (!state.owner || !state.tile || !state.displayModeKnown)
            {
                continue;
            }

            HWND registeredHost = GetRegisteredCircleHost(state.tile);
            if (registeredHost != hostWindow)
            {
                continue;
            }

            unsigned long long transitionId =
                ++g_displayTransitionSequence;
            ScheduleDeferredDisplaySnapshot(
                state.owner, transitionId, state.expanded);
        }

        ScheduleProgressCirclePosition(hostWindow, L"resume-normal");
    }

    bool HostHasDeleteLikeOperation(HWND hostWindow)
    {
        if (!hostWindow)
        {
            return false;
        }

        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        for (TransferSummaryState const &state : states)
        {
            if (!state.tile || !state.deleteLikeKnown || !state.deleteLike)
            {
                continue;
            }
            if (GetRegisteredCircleHost(state.tile) == hostWindow)
            {
                return true;
            }
        }
        return false;
    }

    void UpdateHostPresentationStateFromCaption(
        HWND hostWindow,
        PCWSTR caption,
        bool *enteredSpecial,
        bool *leftSpecial,
        bool *leftNativeSpecial)
    {
        if (enteredSpecial)
        {
            *enteredSpecial = false;
        }
        if (leftSpecial)
        {
            *leftSpecial = false;
        }
        if (leftNativeSpecial)
        {
            *leftNativeSpecial = false;
        }

        if (!hostWindow)
        {
            return;
        }

        bool normalProgress = LooksLikeNativeProgressCaption(caption);
        bool transferSummary = LooksLikeTransferSummaryCaption(caption);
        bool knownSpecial = IsKnownSpecialOperationCaption(caption);

        // Caption shape is not authoritative: it is localized and can be an
        // aggregate host description. Validate the already-discovered normal
        // DirectUI presentation before taking g_hostPresentationMutex so the
        // presentation lock is never nested with tile/transfer registries.
        bool hierarchyStateAvailable = false;
        bool normalHierarchy = IsNormalPresentationHierarchyValidForHost(
            hostWindow, &hierarchyStateAvailable);
        bool multiTileHost = GetRegisteredTileCountForHost(hostWindow) > 1;
        bool deleteLikeHost = HostHasDeleteLikeOperation(hostWindow);
        bool sawNormalCaptionHint =
            normalProgress || transferSummary ||
            ((multiTileHost || deleteLikeHost) &&
             hierarchyStateAvailable && normalHierarchy);
        bool specialOperationState =
            knownSpecial || !hierarchyStateAvailable || !normalHierarchy;
        bool nativeSpecialState =
            knownSpecial ||
            (hierarchyStateAvailable && !normalHierarchy);

        std::lock_guard<std::mutex> lock(g_hostPresentationMutex);

        auto it = std::find_if(
            g_hostPresentationStates.begin(),
            g_hostPresentationStates.end(),
            [hostWindow](HostPresentationState const &state)
            { return state.hostWindow == hostWindow; });

        if (it == g_hostPresentationStates.end())
        {
            g_hostPresentationStates.push_back(
                {hostWindow, sawNormalCaptionHint, specialOperationState,
                 nativeSpecialState});
            if (enteredSpecial && specialOperationState)
            {
                *enteredSpecial = true;
            }
            return;
        }

        bool wasSpecial = it->specialOperationState;
        bool wasNativeSpecial = it->nativeSpecialState;
        if (sawNormalCaptionHint)
        {
            it->sawNormalProgressCaption = true;
        }

        // The language-independent normal hierarchy is authoritative. Any
        // missing, invalid, hidden, or ambiguous normal presentation fails
        // closed to Explorer's native UI. English captions remain only a
        // secondary special-state hint.
        it->specialOperationState = specialOperationState;
        it->nativeSpecialState = nativeSpecialState;

        if (enteredSpecial && !wasSpecial && it->specialOperationState)
        {
            *enteredSpecial = true;
        }
        if (leftSpecial && wasSpecial && !it->specialOperationState)
        {
            *leftSpecial = true;
            if (leftNativeSpecial)
            {
                *leftNativeSpecial = wasNativeSpecial;
            }
        }
    }

    void RefreshHostPresentationStateFromCaption(
        HWND hostWindow,
        PCWSTR captionHint)
    {
        bool enteredSpecial = false;
        bool leftSpecial = false;
        bool leftNativeSpecial = false;
        UpdateHostPresentationStateFromCaption(
            hostWindow, captionHint, &enteredSpecial, &leftSpecial,
            &leftNativeSpecial);

        if (enteredSpecial)
        {

            HideCustomPresentationForHost(hostWindow);
        }
        else if (leftSpecial)
        {

            ScheduleCustomReapplyForHost(hostWindow, leftNativeSpecial);
        }
    }

    void RefreshHostPresentationState(HWND hostWindow)
    {
        wchar_t caption[256]{};
        PCWSTR captionHint =
            GetWindowTextW(hostWindow, caption, ARRAYSIZE(caption))
                ? caption
                : nullptr;

        RefreshHostPresentationStateFromCaption(
            hostWindow, captionHint);
    }

    struct GlassBufferedPaintApi
    {
        using Init_t =
            HRESULT(WINAPI *)();

        using UnInit_t =
            HRESULT(WINAPI *)();

        using Begin_t =
            HPAINTBUFFER(WINAPI *)(
                HDC,
                RECT const *,
                BP_BUFFERFORMAT,
                BP_PAINTPARAMS *,
                HDC *);

        using End_t =
            HRESULT(WINAPI *)(
                HPAINTBUFFER,
                BOOL);

        HMODULE module = nullptr;
        Init_t init = nullptr;
        UnInit_t uninit = nullptr;
        Begin_t begin = nullptr;
        End_t end = nullptr;
    };

    GlassBufferedPaintApi g_glassBufferedPaintApi{};
    bool g_glassBufferedPaintApiInitialized = false;
    HMODULE g_ownedGlassBufferedPaintModule = nullptr;
    std::mutex g_glassBufferedPaintApiMutex;

    GlassBufferedPaintApi *GetGlassBufferedPaintApi()
    {
        std::lock_guard<std::mutex> lock(g_glassBufferedPaintApiMutex);

        GlassBufferedPaintApi &api = g_glassBufferedPaintApi;
        bool &initialized = g_glassBufferedPaintApiInitialized;

        if (!initialized)
        {
            initialized = true;

            api.module =
                GetModuleHandleW(L"uxtheme.dll");

            if (!api.module)
            {
                api.module =
                    LoadLibraryExW(
                        L"uxtheme.dll",
                        nullptr,
                        LOAD_LIBRARY_SEARCH_SYSTEM32);

                if (api.module)
                {
                    g_ownedGlassBufferedPaintModule = api.module;
                }
            }

            if (api.module)
            {
                api.init =
                    reinterpret_cast<GlassBufferedPaintApi::Init_t>(
                        GetProcAddress(
                            api.module,
                            "BufferedPaintInit"));

                api.uninit =
                    reinterpret_cast<GlassBufferedPaintApi::UnInit_t>(
                        GetProcAddress(
                            api.module,
                            "BufferedPaintUnInit"));

                api.begin =
                    reinterpret_cast<GlassBufferedPaintApi::Begin_t>(
                        GetProcAddress(
                            api.module,
                            "BeginBufferedPaint"));

                api.end =
                    reinterpret_cast<GlassBufferedPaintApi::End_t>(
                        GetProcAddress(
                            api.module,
                            "EndBufferedPaint"));
            }
        }

        if (!api.init ||
            !api.uninit ||
            !api.begin ||
            !api.end)
        {
            return nullptr;
        }

        return &api;
    }

    void ShutdownGlassBufferedPaintApi()
    {
        std::lock_guard<std::mutex> lock(g_glassBufferedPaintApiMutex);

        g_glassBufferedPaintApi = {};
        g_glassBufferedPaintApiInitialized = false;

        if (g_ownedGlassBufferedPaintModule)
        {
            FreeLibrary(g_ownedGlassBufferedPaintModule);
            g_ownedGlassBufferedPaintModule = nullptr;
        }
    }

    constexpr wchar_t kGlassDirectUiHiddenByModProperty[] =
        L"Windhawk.FileOperationStyler.GlassDirectUiHidden";

    void RestoreGlassDirectUiForHost(HWND hostWindow)
    {
        if (!hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        HWND directUi = nullptr;
        while ((directUi = FindWindowExW(
                    hostWindow,
                    directUi,
                    L"DirectUIHWND",
                    nullptr)) != nullptr)
        {
            if (!GetPropW(
                    directUi,
                    kGlassDirectUiHiddenByModProperty))
            {
                continue;
            }

            if (!IsWindowVisible(directUi))
            {
                ShowWindow(directUi, SW_SHOWNA);
            }

            if (IsWindowVisible(directUi))
            {
                RemovePropW(
                    directUi,
                    kGlassDirectUiHiddenByModProperty);

                InvalidateRect(
                    directUi,
                    nullptr,
                    TRUE);
            }
        }
    }

    bool DrawGlassHostProgressRing(HWND hostWindow, HDC deviceContext)
    {
        if (!hostWindow || !deviceContext)
        {
            return false;
        }

        double progressPercent = 0.0;
        bool found = false;

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);

            for (CircleState const &state : g_circles)
            {
                if (state.hostWindow == hostWindow && state.tile)
                {
                    progressPercent =
                        state.currentFileAnimation.overallInitialized
                            ? std::clamp(
                                  state.currentFileAnimation
                                      .displayedOverallPercent,
                                  0.0, 100.0)
                            : static_cast<double>(
                                  std::clamp(
                                      state.progressPercent,
                                      0, 100));

                    found = true;
                    break;
                }
            }
        }

        if (!found)
        {
            return false;
        }

        UINT dpi = GetDpiForWindow(hostWindow);
        if (!dpi)
        {
            dpi = USER_DEFAULT_SCREEN_DPI;
        }

        ThemePalette theme =
            GetDrawingTheme(hostWindow);

        TypographyConfig const &type =
            ActiveTypography();

        Gdiplus::Graphics graphics(deviceContext);

        graphics.SetSmoothingMode(
            Gdiplus::SmoothingModeAntiAlias);

        graphics.SetPixelOffsetMode(
            Gdiplus::PixelOffsetModeHighQuality);

        graphics.SetTextRenderingHint(
            Gdiplus::TextRenderingHintAntiAliasGridFit);

        DrawEmbeddedProgressCircle(
            graphics,
            dpi,
            progressPercent,
            theme,
            type);

        return true;
    }

    LRESULT CALLBACK OperationStatusWindowSubclassProc(
        HWND window,
        UINT message,
        WPARAM wParam,
        LPARAM lParam,
        UINT_PTR subclassId,
        DWORD_PTR)
    {
        if (message == WM_WINDOWPOSCHANGING && lParam)
        {
            CaptureHostNativeGeometry(
                window,
                *reinterpret_cast<WINDOWPOS *>(lParam));
        }

        if (g_unloading.load(std::memory_order_acquire) &&
            message != g_removeHostSubclassMessage &&
            message != WM_NCDESTROY)
        {
            return DefSubclassProc(
                window,
                message,
                wParam,
                lParam);
        }

        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage &&
            wParam == kRemoveProgressWindowSubclassCommand)
        {
            HWND progressWindow =
                reinterpret_cast<HWND>(lParam);

            if (!progressWindow ||
                !IsWindow(progressWindow))
            {
                return TRUE;
            }

            if (GetWindowThreadProcessId(
                    progressWindow,
                    nullptr) != GetCurrentThreadId())
            {
                return FALSE;
            }

            return RemoveProgressWindowSubclassForTeardown(
                       progressWindow)
                       ? TRUE
                       : FALSE;
        }

        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage)
        {
            // Restore Explorer's normal non-client caption drawing.
            SetHostCaptionDrawingSuppressed(window, false);

            // Restore anything hidden by the custom Glass presentation.
            RestoreGlassDirectUiForHost(window);

            // Restore Explorer's own normal presentation.
            RestoreNativePresentationForHost(window);

            // Settings reload happens after teardown, so the old theme still
            // selects which caption/backdrop state needs restoring here.
            ResetUnifiedHostChrome(window);

            RestoreHostNativeGeometry(window);

            if (!DestroyProgressCirclesForHost(window))
            {
                return FALSE;
            }

            CancelDeferredDisplaySnapshotsForHost(window);
            ForgetHostPresentationState(window);

            DWORD_PTR referenceData = 0;

            if (!RemoveWindowSubclass(
                    window,
                    OperationStatusWindowSubclassProc,
                    subclassId) &&
                GetWindowSubclass(
                    window,
                    OperationStatusWindowSubclassProc,
                    subclassId,
                    &referenceData))
            {
                Wh_Log(
                    L"Presentation teardown failed to remove host "
                    L"subclass hwnd=%p error=%lu",
                    reinterpret_cast<void *>(window),
                    GetLastError());

                return FALSE;
            }

            RemoveHostSubclassRecord(window);

            return TRUE;
        }

        if (g_refreshAccentMessage && message == g_refreshAccentMessage)
        {
            // A nested broadcast during the WinRT read needs its own refresh.
            RemovePropW(window, kAccentPending);
            // Query outside tile creation, native broadcasts and painting.
            // The queued message owns no pointers. Recheck the subclass
            // after WinRT in case of synchronous destruction or teardown.
            ScopedPresentationActivation activationGuard;
            if (!g_unloading.load(std::memory_order_acquire) && g_accentDirty)
                RefreshWindowsAccent();
            DWORD_PTR data = 0;
            if (!g_unloading.load(std::memory_order_acquire) && IsWindow(window) &&
                GetWindowSubclass(window, OperationStatusWindowSubclassProc, subclassId, &data) &&
                !IsHostInSpecialOperationState(window))
                RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN);
            return 0;
        }

        if (message == WM_DWMCOLORIZATIONCOLORCHANGED || message == WM_THEMECHANGED ||
            message == WM_SYSCOLORCHANGE ||
            (message == WM_SETTINGCHANGE && (!wParam || wParam == SPI_SETHIGHCONTRAST)))
            ScheduleWindowsAccentRefresh(window);

        if (message == g_positionCirclesMessage)
        {
            PCWSTR reason =
                TakeProgressCirclePositionReason(window);

            auto geometryState = ReadHostScrollState(window);
            bool verifyingGeometry = geometryState.geometryPending;
            if (verifyingGeometry)
            {
                // Older layout/verification messages may already be queued.
                // Only this request's own posted callback can fail it finally.
                if (wParam != geometryState.geometryTarget.verificationId)
                    return 0;
                if (!VerifyPendingHostGeometry(window, true))
                    return 0;
                reason = L"geometry-verified";
            }

            if (reason)
            {
                if (!verifyingGeometry && !IsHostInSpecialOperationState(window) && !IsIconic(window) &&
                    GetRegisteredTileCountForHost(window) > 0)
                    ResizeOperationStatusWindowForMode(window, false, 0);
                PositionProgressCirclesForHost(
                    window,
                    reason);

                ApplyNativeDisplayRatesForHost(window);
            }

            return 0;
        }

        if (message == g_logDisplayStateMessage)
        {
            HandleDeferredDisplaySnapshot(
                window,
                static_cast<unsigned long long>(wParam));

            return 0;
        }

        if (message == WM_NCDESTROY)
        {
            RestoreGlassDirectUiForHost(window);

            CancelDeferredDisplaySnapshotsForHost(window);
            ForgetHostPresentationState(window);
            ForgetHostNativeGeometry(window);

            if (!DestroyProgressCirclesForHost(window))
            {
                Wh_Log(
                    L"Presentation cleanup incomplete during host "
                    L"destruction hwnd=%p",
                    reinterpret_cast<void *>(window));
            }

            RemoveHostSubclassRecord(window);

            if (!RemoveWindowSubclass(
                    window,
                    OperationStatusWindowSubclassProc,
                    subclassId))
            {
                Wh_Log(
                    L"Presentation cleanup failed to remove destroying "
                    L"host subclass hwnd=%p error=%lu",
                    reinterpret_cast<void *>(window),
                    GetLastError());
            }
        }

        if (message == WM_ERASEBKGND &&
            IsGlassTheme() &&
            !IsHostInSpecialOperationState(window))
        {
            // Glass owns the complete visible client surface.
            // Prevent Explorer from erasing it immediately before
            // our buffered WM_PAINT, which can expose a blank frame.
            return 1;
        }

        if (IsGlassTheme() && message == WM_MOUSELEAVE)
        {
            ClearCircleHoverStatesForHost(window);
        }

        if (RouteTransferScrollMessage(window, message, wParam, lParam))
            return 0;

        // In Glass mode the info panels are painted into the shared host
        // instead of shown as interactive child windows. Route Pause/Cancel
        // to the operation tile whose visual slot contains the mouse.
        if (IsGlassTheme() &&
            !IsHostInSpecialOperationState(window) &&
            (message == WM_LBUTTONUP ||
             message == WM_SETCURSOR ||
             message == WM_MOUSEMOVE))
        {
            if (message == WM_MOUSEMOVE)
            {
                TRACKMOUSEEVENT tracking{};
                tracking.cbSize = sizeof(tracking);
                tracking.dwFlags = TME_LEAVE;
                tracking.hwndTrack = window;
                TrackMouseEvent(&tracking);
            }
            struct GlassActionEntry
            {
                OperationTileElement *tile = nullptr;
                HWND infoWindow = nullptr;
            };

            std::vector<GlassActionEntry> actionEntries;

            {
                std::lock_guard<std::mutex> lock(g_circleMutex);

                for (CircleState const &state : g_circles)
                {
                    if (state.hostWindow == window &&
                        state.tile &&
                        state.infoWindow &&
                        IsWindow(state.infoWindow))
                    {
                        actionEntries.push_back(
                            {state.tile, state.infoWindow});
                    }
                }
            }

            POINT point{};
            bool havePoint = false;

            if (message == WM_LBUTTONUP ||
                message == WM_MOUSEMOVE)
            {
                point = {
                    static_cast<short>(LOWORD(lParam)),
                    static_cast<short>(HIWORD(lParam))};
                havePoint = true;
            }
            else if (LOWORD(lParam) == HTCLIENT &&
                     GetCursorPos(&point) &&
                     ScreenToClient(window, &point))
            {
                havePoint = true;
            }

            if (havePoint && !actionEntries.empty())
            {
                HWND glassInfoActionWindow = nullptr;
                POINT panelPoint = point;
                TransferViewport viewport{};
                if (GetTransferViewport(window, &viewport) &&
                    PtInRect(&viewport.bounds, point))
                {
                    for (GlassActionEntry const &entry : actionEntries)
                    {
                        int slotTop = 0;
                        int slotBottom = 0;

                        if (!GetMultiTileSlotBounds(
                                entry.tile,
                                window,
                                &slotTop,
                                &slotBottom))
                        {
                            continue;
                        }

                        if (point.y >= slotTop &&
                            point.y < slotBottom)
                        {
                            glassInfoActionWindow =
                                entry.infoWindow;

                            // Existing hit-test rectangles are local to one
                            // logical info panel, not to the whole host.
                            panelPoint.y -= slotTop;
                            break;
                        }
                    }
                }

                if (glassInfoActionWindow)
                {
                    RECT cancelRect{};
                    RECT pauseRect{};
                    RECT circleRect{};

                    bool previousTransparentPaint =
                        g_glassTransparentInfoPanelPaint;
                    g_glassTransparentInfoPanelPaint = true;

                    GetInfoPanelCancelRect(
                        glassInfoActionWindow, &cancelRect);
                    GetInfoPanelPauseRect(
                        glassInfoActionWindow, &pauseRect);
                    GetInfoPanelCircleActionRect(
                        glassInfoActionWindow, &circleRect);

                    g_glassTransparentInfoPanelPaint =
                        previousTransparentPaint;

                    bool overCancel =
                        PtInRect(&cancelRect, panelPoint) != FALSE;
                    bool overPause =
                        PtInRect(&pauseRect, panelPoint) != FALSE;
                    bool overCircle =
                        PtInRect(&circleRect, panelPoint) != FALSE;

                    if (message == WM_SETCURSOR ||
                        message == WM_MOUSEMOVE)
                    {
                        for (GlassActionEntry const &entry : actionEntries)
                        {
                            SetCircleHoverState(
                                entry.infoWindow,
                                entry.infoWindow == glassInfoActionWindow &&
                                    overCircle);
                        }
                    }

                    if (overCancel || overPause || overCircle)
                    {
                        if (message == WM_SETCURSOR)
                        {
                            SetCursor(
                                LoadCursorW(nullptr, IDC_HAND));
                            return TRUE;
                        }

                        if (message == WM_MOUSEMOVE)
                        {
                            return DefSubclassProc(
                                window, message, wParam, lParam);
                        }

                        if (overCancel)
                        {
                            InvokeNativeActionFromInfoPanel(
                                glassInfoActionWindow,
                                L"eltCancelButton",
                                L"cancel-top-x");
                        }
                        else if (overCircle)
                        {
                            InvokeNativeActionFromInfoPanel(
                                glassInfoActionWindow,
                                L"eltPauseButton",
                                L"circle-pause-resume");
                        }
                        else
                        {
                            InvokeNativeActionFromInfoPanel(
                                glassInfoActionWindow,
                                L"eltPauseButton",
                                L"pause-resume");
                        }

                        return 0;
                    }
                }
            }
        }

        // If Glass routing reached this point, the pointer did not
        // remain over an actionable circle. Clear any tile that was
        // left hovered by a previous routed mouse message.
        if (IsGlassTheme() &&
            (message == WM_SETCURSOR ||
             message == WM_MOUSEMOVE))
        {
            ClearCircleHoverStatesForHost(window);
        }

        LRESULT footerResult = 0;
        if (RouteGlassFooterMouseMessage(
                window, message, wParam, lParam, &footerResult))
        {
            return footerResult;
        }

        if (message == WM_PAINT &&
            IsGlassTheme())
        {

            // Native conflict/permission/file-in-use pages own the
            // host while Explorer is in a special operation state.
            if (IsHostInSpecialOperationState(window))
            {
                return DefSubclassProc(
                    window, message, wParam, lParam);
            }

            if (!UpdateHostTransferViewport(window))
                return DefSubclassProc(window, message, wParam, lParam);
            TransferViewport viewport{};
            if (!GetTransferViewport(window, &viewport))
            {
                FailHostTransferViewport(window, L"glass-mapping");
                return DefSubclassProc(window, message, wParam, lParam);
            }

            PAINTSTRUCT paint{};
            HDC paintDc = BeginPaint(window, &paint);

            if (!paintDc)
            {
                return 0;
            }

            RECT client{};
            if (!GetClientRect(window, &client))
            {
                EndPaint(window, &paint);
                return 0;
            }
            if (viewport.scrollBarWidth)
            {
                // EndBufferedPaint must not copy host pixels over the native
                // scrollbar child, including while its thumb is being dragged.
                ExcludeClipRect(paintDc, viewport.bounds.right, 0,
                                client.right, viewport.bounds.bottom);
            }

            bool clipToUpdate = IsInnerCircleAnimationEnabled() && !IsRectEmpty(&paint.rcPaint);
            GlassBufferedPaintApi *bp =
                GetGlassBufferedPaintApi();

            if (!bp)
            {
                Wh_Log(
                    L"Glass: buffered-paint API unavailable");

                EndPaint(window, &paint);
                FailHostTransferViewport(window, L"glass-buffer-api");
                return 0;
            }

            HRESULT initResult =
                bp->init();

            if (FAILED(initResult))
            {
                Wh_Log(
                    L"Glass: BufferedPaintInit failed result=0x%08X",
                    static_cast<unsigned int>(initResult));

                EndPaint(window, &paint);
                FailHostTransferViewport(window, L"glass-buffer-init");
                return 0;
            }

            BP_PAINTPARAMS params{};
            params.cbSize = sizeof(params);
            // Custom Blur depends on a transparent host surface. This clears
            // the top-down DIB to ARGB {0, 0, 0, 0} before any drawing.
            params.dwFlags = BPPF_ERASE;

            HDC bufferDc = nullptr;

            HPAINTBUFFER buffer =
                bp->begin(
                    paintDc,
                    &client,
                    BPBF_TOPDOWNDIB,
                    &params,
                    &bufferDc);

            if (!buffer || !bufferDc)
            {
                Wh_Log(L"Glass: BeginBufferedPaint failed");

                if (buffer)
                {
                    bp->end(buffer, FALSE);
                }

                bp->uninit();
                EndPaint(window, &paint);
                FailHostTransferViewport(window, L"glass-buffer-begin");
                return 0;
            }

            // The custom paint surface is ready. Only now hide Explorer's
            // native DirectUI presentation so a paint failure can always
            // fall back to usable native content.
            HWND directUi = nullptr;
            while ((directUi = FindWindowExW(
                        window,
                        directUi,
                        L"DirectUIHWND",
                        nullptr)) != nullptr)
            {
                if (!IsWindowVisible(directUi))
                {
                    continue;
                }

                if (!SetPropW(
                        directUi,
                        kGlassDirectUiHiddenByModProperty,
                        reinterpret_cast<HANDLE>(1)))
                {
                    // Fail closed: without an ownership marker we
                    // cannot safely restore this HWND later.
                    continue;
                }

                ShowWindow(directUi, SW_HIDE);

                if (IsWindowVisible(directUi))
                {
                    // Hiding failed, so this HWND never became ours.
                    RemovePropW(
                        directUi,
                        kGlassDirectUiHiddenByModProperty);
                }
            }

            {
                if (g_settings.glassEffect == L"blur" &&
                    g_settings.glassStrength > 0)
                {
                    // AccentBlurBehind already supplies the base tint.
                    // This overlay controls only additional opacity.
                    // Use a quadratic curve so low values stay subtle
                    // instead of quickly turning into a solid color fill.
                    constexpr int kCustomBlurMaximumOverlayAlpha = 90;

                    int strength = std::clamp(
                        g_settings.glassStrength,
                        0,
                        100);

                    int tintAlpha =
                        strength * strength *
                        kCustomBlurMaximumOverlayAlpha / 10000;

                    Gdiplus::Graphics glassGraphics(bufferDc);
                    Gdiplus::SolidBrush tintBrush(
                        Gdiplus::Color(
                            tintAlpha,
                            GetRValue(g_settings.glassTint),
                            GetGValue(g_settings.glassTint),
                            GetBValue(g_settings.glassTint)));

                    RECT const &tintRect = clipToUpdate ? paint.rcPaint : client;
                    glassGraphics.FillRectangle(
                        &tintBrush, static_cast<int>(tintRect.left), static_cast<int>(tintRect.top),
                        static_cast<int>(tintRect.right - tintRect.left),
                        static_cast<int>(tintRect.bottom - tintRect.top));
                }

                struct GlassInfoPanelPaintEntry
                {
                    OperationTileElement *tile = nullptr;
                    HWND infoWindow = nullptr;
                };

                std::vector<GlassInfoPanelPaintEntry> glassInfoPanels;

                {
                    std::lock_guard<std::mutex> lock(g_circleMutex);

                    for (CircleState const &state : g_circles)
                    {
                        if (state.hostWindow == window &&
                            state.tile &&
                            state.infoWindow &&
                            IsWindow(state.infoWindow))
                        {
                            glassInfoPanels.push_back(
                                {state.tile, state.infoWindow});
                        }
                    }
                }

                bool drewInfoPanel = false;
                bool frameReady = glassInfoPanels.size() == viewport.tiles.size();

                if (!glassInfoPanels.empty())
                {
                    RECT hostClient{};

                    if (GetClientRect(window, &hostClient))
                    {
                        g_glassTransparentInfoPanelPaint = true;

                        for (GlassInfoPanelPaintEntry const &entry :
                             glassInfoPanels)
                        {
                            RECT panelRect{0, 0, viewport.bounds.right, 0};
                            int slotTop = 0;
                            int slotBottom = 0;
                            if (!GetMultiTileSlotBounds(
                                    entry.tile, viewport, &slotTop, &slotBottom))
                            {
                                frameReady = false;
                                break;
                            }
                            panelRect.top = slotTop;
                            panelRect.bottom = slotBottom;
                            RECT visible{};
                            if (!IntersectRect(&visible, &panelRect, &viewport.bounds))
                                continue;

                            drewInfoPanel = true;
                            bool circleOnly = false;
                            if (clipToUpdate)
                            {
                                RECT dirty{};
                                if (!IntersectRect(&dirty, &visible, &paint.rcPaint))
                                    continue;
                                visible = dirty;
                                RECT rowPaint = dirty;
                                OffsetRect(&rowPaint, -panelRect.left, -panelRect.top);
                                circleOnly = IsEmbeddedCircleOnlyPaint(rowPaint, viewport.dpi);
                            }

                            int savedDc = SaveDC(bufferDc);

                            if (savedDc != 0)
                            {
                                if (IntersectClipRect(
                                        bufferDc,
                                        visible.left, visible.top,
                                        visible.right, visible.bottom) == ERROR)
                                {
                                    RestoreDC(bufferDc, savedDc);
                                    frameReady = false;
                                    break;
                                }

                                DrawInfoPanelFrame(
                                    entry.infoWindow,
                                    bufferDc,
                                    panelRect, &visible, circleOnly);

                                RestoreDC(bufferDc, savedDc);
                            }
                            else
                            {
                                frameReady = false;
                                break;
                            }
                        }

                        g_glassTransparentInfoPanelPaint = false;
                    }
                }

                if (!frameReady)
                {
                    bp->end(buffer, FALSE);
                    bp->uninit();
                    EndPaint(window, &paint);
                    FailHostTransferViewport(window, L"glass-row-clipping");
                    return 0;
                }

                if (!drewInfoPanel)
                {
                    DrawGlassHostProgressRing(
                        window,
                        bufferDc);
                }

                if (!clipToUpdate || paint.rcPaint.bottom > viewport.bounds.bottom)
                    DrawGlassHostFooter(window, bufferDc);

                HRESULT commitResult =
                    bp->end(buffer, TRUE);

                if (FAILED(commitResult))
                {
                    Wh_Log(
                        L"Glass: EndBufferedPaint commit failed "
                        L"result=0x%08X hwnd=%p",
                        static_cast<unsigned int>(commitResult),
                        reinterpret_cast<void *>(window));

                    // Return the complete host to its native presentation.
                    bp->uninit();
                    EndPaint(window, &paint);
                    FailHostTransferViewport(window, L"glass-buffer-commit");
                    return 0;
                }
            }

            bp->uninit();

            EndPaint(
                window,
                &paint);

            return 0;
        }
        LRESULT result = DefSubclassProc(window, message, wParam, lParam);
        if (message == WM_NCACTIVATE && IsGlassTheme() &&
            !g_unloading.load(std::memory_order_acquire) &&
            IsWindow(window) && !IsIconic(window) &&
            !IsHostInSpecialOperationState(window))
        {
            // Let Explorer process the real activation notification first.
            // Only DWM's appearance is held active; WM_ACTIVATE, focus, and
            // the native return value are preserved. No backdrop recreation.
            DefWindowProcW(window, WM_NCACTIVATE, TRUE, -1);
        }
        if (message == WM_SETTEXT || message == WM_SIZE ||
            message == WM_WINDOWPOSCHANGED)
        {
            RefreshHostPresentationState(window);

            // Explorer owns/localizes the caption. Its text is only a
            // secondary hint after native state processing; DirectUI normal-
            // hierarchy validation is the primary fallback signal.
        }
        if (message == WM_WINDOWPOSCHANGING && lParam)
        {
            auto *windowPosition = reinterpret_cast<WINDOWPOS *>(lParam);
            int nativeCy = windowPosition->cy;
            int customCy = 0;
            int customTop = 0;
            static thread_local bool applyingHeightOverride;
            if (g_requestedHostGeometry && g_requestedHostGeometry->hwnd == window &&
                g_restoringNativeGeometryHost != window &&
                !IsIconic(window) &&
                !IsHostInSpecialOperationState(window))
            {
                // Explorer can rewrite our WINDOWPOS in DefSubclassProc.
                // This passive correction must run even while recursive
                // sizing and native-geometry capture are suppressed.
                auto const &request = *g_requestedHostGeometry;
                if (windowPosition->cx != request.cx || windowPosition->cy != request.cy ||
                    (windowPosition->flags & SWP_NOSIZE))
                {
                    Wh_Log(L"CUSTOM_LAYOUT native geometry rewrite host=%p "
                           L"requestedWindow=%dx%d nativeWindow=%dx%d",
                           reinterpret_cast<void *>(window), request.cx, request.cy,
                           windowPosition->cx, windowPosition->cy);
                }
                windowPosition->x = request.x;
                windowPosition->y = request.y;
                windowPosition->cx = request.cx;
                windowPosition->cy = request.cy;
                windowPosition->flags &= ~(SWP_NOSIZE | SWP_NOMOVE);
            }
            else if (!applyingHeightOverride && !IsIconic(window) &&
                     g_suppressNativeGeometryCaptureHost != window &&
                     g_restoringNativeGeometryHost != window &&
                     (!(windowPosition->flags & SWP_NOSIZE) ||
                      !(windowPosition->flags & SWP_NOMOVE)))
            {
                RECT placement{};
                if (!GetWindowRect(window, &placement))
                    return result;
                if (!(windowPosition->flags & SWP_NOMOVE))
                {
                    OffsetRect(&placement, windowPosition->x - placement.left,
                               windowPosition->y - placement.top);
                }
                applyingHeightOverride = true;
                bool verified = GetVerifiedCustomHostWindowHeight(
                    window, nativeCy, &customCy, &placement, &customTop);
                applyingHeightOverride = false;
                if (verified)
                {
                    windowPosition->cy = customCy;
                    windowPosition->flags &= ~SWP_NOSIZE;
                    if (placement.top != customTop)
                    {
                        windowPosition->x = placement.left;
                        windowPosition->y = customTop;
                        windowPosition->flags &= ~SWP_NOMOVE;
                    }

                    RECT currentWindow{};
                    RECT currentClient{};
                    UINT dpi = GetDpiForWindow(window);
                    if (dpi && GetWindowRect(window, &currentWindow) &&
                        GetClientRect(window, &currentClient))
                    {
                        int nonClientWidth =
                            (currentWindow.right - currentWindow.left) -
                            (currentClient.right - currentClient.left);
                        windowPosition->cx =
                            ScaleForDpi(kRequestedTileWidth, dpi) +
                            nonClientWidth;
                    }
                }
            }
        }
        if (IsInnerCircleAnimationEnabled() &&
            ((message == WM_SHOWWINDOW && !wParam) ||
             (message == WM_SIZE && wParam == SIZE_MINIMIZED)))
        {
            ULONGLONG now = GetTickCount64();
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState &circle : g_circles)
            {
                if (circle.hostWindow == window)
                    StopInnerCircleAnimation(circle, now);
            }
        }
        if (message == WM_SHOWWINDOW && wParam && IsInnerCircleAnimationEnabled())
        {
            ScheduleProgressCirclePosition(window, L"host-show");
        }

        if (message == WM_SIZE)
        {
            // Explorer can restore its cached/native width after a
            // minimize/restore cycle. Reapply the verified custom geometry
            // once the host is restored, excluding our own synchronous resize.
            if (wParam == SIZE_RESTORED &&
                g_suppressNativeGeometryCaptureHost != window &&
                !IsHostInSpecialOperationState(window))
            {
                static thread_local bool repairingRestoreGeometry;

                if (!repairingRestoreGeometry)
                {
                    OperationTileElement *hostTile = nullptr;

                    {
                        std::lock_guard<std::mutex> lock(g_circleMutex);

                        auto circleIt = std::find_if(
                            g_circles.begin(),
                            g_circles.end(),
                            [window](CircleState const &candidate)
                            {
                                return candidate.hostWindow == window &&
                                       candidate.tile != nullptr;
                            });

                        if (circleIt != g_circles.end())
                        {
                            hostTile = circleIt->tile;
                        }
                    }

                    bool modeKnown = false;
                    bool expanded = false;

                    if (hostTile)
                    {
                        std::lock_guard<std::mutex> lock(
                            g_transferSummaryMutex);

                        auto stateIt = std::find_if(
                            g_transferSummaries.begin(),
                            g_transferSummaries.end(),
                            [hostTile](TransferSummaryState const &candidate)
                            {
                                return candidate.tile == hostTile &&
                                       candidate.displayModeKnown;
                            });

                        if (stateIt != g_transferSummaries.end())
                        {
                            modeKnown = true;
                            expanded = stateIt->expanded;
                        }
                    }

                    if (modeKnown)
                    {
                        repairingRestoreGeometry = true;
                        ResizeOperationStatusWindowForMode(
                            window, expanded, 0);
                        repairingRestoreGeometry = false;
                    }
                }
            }

            PositionProgressCirclesForHost(
                window, L"host-size-sync");
            ApplyNativeDisplayRatesForHost(window);
        }
        else if (message == WM_WINDOWPOSCHANGED)
        {
            if (g_suppressNativeGeometryCaptureHost != window &&
                ReadHostScrollState(window).geometryPending)
                VerifyPendingHostGeometry(window, false);
            // Explorer can restack OperationTileHost while the top-level
            // window moves. Repair our single opaque presentation surface in
            // the same message instead of one posted message later.
            PositionProgressCirclesForHost(window, L"host-position-sync");
            ApplyNativeDisplayRatesForHost(window);
        }
        else if (message == WM_DPICHANGED || message == WM_DISPLAYCHANGE ||
                 (message == WM_SETTINGCHANGE && wParam == SPI_SETWORKAREA))
        {
            // The old verification target no longer describes this monitor.
            ClearPendingHostGeometry(window);
            ScheduleProgressCirclePosition(window, L"work-area-or-dpi-change");
        }
        return result;
    }

    void DetachCircleFromProgressWindow(HWND progressWindow)
    {
        HWND hostWindow = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [progressWindow](CircleState const &state)
                { return state.progressWindow == progressWindow; });
            if (it == g_circles.end())
            {
                return;
            }

            hostWindow = it->hostWindow;
            it->progressWindow = nullptr;
            it->positionValid = false;
        }

        // More/Fewer Details can replace the native progress HWND while the
        // OperationTileElement itself stays alive. The circle belongs to the
        // tile, not to that temporary HWND. Keep the circle VISIBLE during
        // the handoff; hiding it here caused it to disappear permanently when
        // Explorer created the replacement progress HWND after our deferred
        // reposition message had already run.
        //
        // The tile-relative bounds remain valid across the transition, so the
        // existing circle can stay on screen and will rebind to the new native
        // progress HWND on the next layout/progress notification.
        if (hostWindow && IsWindow(hostWindow))
        {
            ScheduleProgressCirclePosition(hostWindow,
                                           L"progress-hwnd-recreated");
        }
    }

    LRESULT CALLBACK NativeProgressWindowSubclassProc(
        HWND window,
        UINT message,
        WPARAM wParam,
        LPARAM lParam,
        UINT_PTR subclassId,
        DWORD_PTR)
    {
        if (g_removeHostSubclassMessage &&
            message == g_removeHostSubclassMessage)
        {
            if (!RemoveWindowSubclass(
                    window, NativeProgressWindowSubclassProc, subclassId))
            {
                Wh_Log(L"Presentation teardown failed to remove owning-thread "
                       L"progress subclass hwnd=%p error=%lu",
                       reinterpret_cast<void *>(window), GetLastError());
                return FALSE;
            }
            return TRUE;
        }

        LRESULT result = DefSubclassProc(window, message, wParam, lParam);
        if (message == WM_NCDESTROY)
        {
            RemoveWindowSubclass(window, NativeProgressWindowSubclassProc,
                                 subclassId);
            DetachCircleFromProgressWindow(window);
        }
        else if (message == WM_STYLECHANGED && wParam == static_cast<WPARAM>(GWL_STYLE) &&
                 lParam && !g_unloading.load(std::memory_order_acquire))
        {
            auto *style = reinterpret_cast<const STYLESTRUCT *>(lParam);
            if ((style->styleOld ^ style->styleNew) & PBS_MARQUEE)
            {
                if (HWND host = NativeProgressHost(window))
                    RefreshHostPresentationState(host);
            }
        }
        else if (message == WM_WINDOWPOSCHANGED)
        {
            HWND hostWindow = GetAncestor(window, GA_ROOT);
            if (hostWindow)
            {
                ScheduleProgressCirclePosition(hostWindow, L"tile-layout");
            }
        }
        return result;
    }

    bool GetCirclePlacement(CircleState const &state,
                            int *x,
                            int *y,
                            int *width,
                            int *height)
    {
        UINT dpi = GetDpiForWindow(state.hostWindow);
        if (!dpi)
        {
            return false;
        }

        *width = ScaleForDpi(kCircleColumnWidth, dpi);
        *height = ScaleForDpi(kCircleWindowHeight, dpi);

        // Use an explicit host-relative target position. DirectUI bounds are
        // deliberately not a fallback: an unsupported host fails closed.
        *x = ScaleForDpi(ActiveLayout().circleXOffset, dpi);
        *y = ScaleForDpi(kCircleHostY, dpi);
        if (GetRegisteredTileCountForHost(state.hostWindow) > 0)
        {
            int slotTop = 0;
            int slotBottom = 0;
            if (!GetMultiTileSlotBounds(
                    state.tile, state.hostWindow,
                    &slotTop, &slotBottom))
            {
                return false;
            }

            *y = slotTop + ScaleForDpi(kCircleHostY, dpi);
            if (*y + *height > slotBottom)
            {
                *height = std::max(slotBottom - *y, 1);
            }
            return true;
        }
        if (IsWindow(state.hostWindow))
        {
            return true;
        }
        return false;
    }

    HWND GetInfoPanelWindowForTile(OperationTileElement *tile)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        auto it = std::find_if(
            g_circles.begin(), g_circles.end(),
            [tile](CircleState const &state)
            { return state.tile == tile; });
        return it != g_circles.end() ? it->infoWindow : nullptr;
    }

    void InvalidateInfoPanelForTile(OperationTileElement *tile,
                                    bool notifyAnimation)
    {
        HWND infoWindow = nullptr;
        HWND hostWindow = nullptr;

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);

            auto it = std::find_if(
                g_circles.begin(),
                g_circles.end(),
                [tile](CircleState const &state)
                {
                    return state.tile == tile;
                });

            if (it != g_circles.end())
            {
                infoWindow = it->infoWindow;
                hostWindow = it->hostWindow;
            }
        }

        bool hostIconic =
            hostWindow &&
            IsWindow(hostWindow) &&
            IsIconic(hostWindow);

        if (infoWindow && IsWindow(infoWindow))
        {
            // Progress may arrive outside this HWND's thread. Marshal all
            // animation state/timer changes to its existing window procedure.
            if (notifyAnimation &&
                !g_unloading.load(std::memory_order_acquire))
            {
                PostMessageW(infoWindow, kCurrentFileAnimationMessage, 0, 0);
            }
            if (!hostIconic)
            {
                InvalidateRect(infoWindow, nullptr, FALSE);
            }
        }

        if (IsGlassTheme() &&
            hostWindow &&
            IsWindow(hostWindow) &&
            !hostIconic)
        {
            InvalidateRect(
                hostWindow,
                nullptr,
                FALSE);
        }
    }

    void PositionInfoPanel(OperationTileElement *tile)
    {
        HWND infoWindow = nullptr;
        HWND hostWindow = nullptr;
        RECT oldClip{};
        bool clipValid = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it == g_circles.end())
            {
                return;
            }
            infoWindow = it->infoWindow;
            hostWindow = it->hostWindow;
            oldClip = it->infoClip;
            clipValid = it->infoClipValid;
        }

        if (!infoWindow || !IsWindow(infoWindow) ||
            !hostWindow || !IsWindow(hostWindow))
        {
            return;
        }

        bool glass = IsGlassTheme();
        if (glass)
        {
            if (IsWindowVisible(infoWindow))
            {
                ShowWindow(infoWindow, SW_HIDE);
            }

            if (!IsInnerCircleAnimationEnabled())
                return;
        }

        if (IsHostInSpecialOperationState(hostWindow))
        {
            RECT empty{};
            UpdateInnerCircleAnimation(infoWindow, false, &empty);
            if (IsWindowVisible(infoWindow))
            {
                ShowWindow(infoWindow, SW_HIDE);
            }
            return;
        }

        TransferViewport viewport{};
        int slotTop = 0;
        int slotBottom = 0;
        if (!GetTransferViewport(hostWindow, &viewport) ||
            !GetMultiTileSlotBounds(tile, viewport, &slotTop, &slotBottom))
        {
            if (glass)
            {
                RECT empty{};
                UpdateInnerCircleAnimation(infoWindow, false, &empty);
            }
            else
            {
                FailHostTransferViewport(hostWindow, L"panel-mapping");
            }
            return;
        }
        // Only mod-owned child panels move. Native DirectUI and progress
        // HWND geometry is untouched; a region clips partially visible rows.
        int x = 0;
        int y = slotTop;
        int width = viewport.bounds.right;
        int height = viewport.rowHeight;
        RECT clip{0, std::max(-y, 0), width,
                  std::min(height, static_cast<int>(viewport.bounds.bottom) - y)};
        if (glass)
        {
            // The hidden panel owns the timer, but the host paints the row.
            SetInnerCircleClip(infoWindow, viewport.dpi, clip, y);
            return;
        }
        if (clip.bottom <= clip.top)
        {
            RECT empty{};
            UpdateInnerCircleAnimation(infoWindow, false, &empty);
            ShowWindow(infoWindow, SW_HIDE);
            return;
        }

        // Avoid forcing the child through SetWindowPos/InvalidateRect on
        // every host WM_WINDOWPOSCHANGED or rate update. While the top-level
        // window is being dragged, this child geometry normally doesn't
        // change at all; repeatedly restacking/repainting it causes visible
        // flashes.
        RECT currentScreen{};
        bool geometryChanged = true;
        if (GetWindowRect(infoWindow, &currentScreen))
        {
            POINT topLeft{currentScreen.left, currentScreen.top};
            if (ScreenToClient(hostWindow, &topLeft))
            {
                int currentWidth =
                    currentScreen.right - currentScreen.left;
                int currentHeight =
                    currentScreen.bottom - currentScreen.top;
                geometryChanged =
                    topLeft.x != x || topLeft.y != y ||
                    currentWidth != width || currentHeight != height;
            }
        }

        bool needsShow = !IsWindowVisible(infoWindow);
        UINT positionFlags =
            SWP_NOACTIVATE | SWP_NOOWNERZORDER | SWP_SHOWWINDOW;
        if (!geometryChanged)
        {
            // Explorer can restack OperationTileHost above this sibling during
            // More/Fewer transitions without changing either rectangle. Keep
            // the custom information surface above native normal-mode content
            // even when no move, resize, or repaint is otherwise required.
            positionFlags |= SWP_NOMOVE | SWP_NOSIZE;
        }

        bool clipChanged = !clipValid || !EqualRect(&clip, &oldClip);
        // Apply the region before showing/moving the panel so even an
        // intermediate child paint cannot cover the fixed footer.
        if (clipChanged)
        {
            HRGN region = CreateRectRgn(clip.left, clip.top, clip.right, clip.bottom);
            if (!region || !SetWindowRgn(infoWindow, region, FALSE))
            {
                if (region)
                    DeleteObject(region);
                FailHostTransferViewport(hostWindow, L"panel-clipping");
                return;
            }
            // Successful SetWindowRgn transfers ownership to USER32.
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (auto &state : g_circles)
            {
                if (state.infoWindow == infoWindow)
                {
                    state.infoClip = clip;
                    state.infoClipValid = true;
                    break;
                }
            }
        }
        if (!SetWindowPos(infoWindow, HWND_TOP, x, y, width, height, positionFlags))
        {
            FailHostTransferViewport(hostWindow, L"panel-position");
            return;
        }

        SetInnerCircleClip(infoWindow, viewport.dpi, clip);

        // Geometry/mode/show changes need one repaint. A pure Z-order repair
        // keeps the existing pixels and avoids drag-time flashing.
        if (geometryChanged || needsShow || clipChanged)
        {
            InvalidateRect(infoWindow, nullptr, FALSE);
        }
    }

    bool InstallAndTrackProgressWindowSubclass(
        OperationTileElement *tile,
        HWND progressWindow)
    {
        if (!tile || !progressWindow ||
            !SetWindowSubclass(
                progressWindow, NativeProgressWindowSubclassProc,
                kProgressWindowSubclassId, 0))
        {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it != g_circles.end() &&
                (!it->progressWindow ||
                 it->progressWindow == progressWindow))
            {
                it->progressWindow = progressWindow;
                it->positionValid = false;
                return true;
            }
        }

        CircleState cleanupState{};
        cleanupState.progressWindow = progressWindow;
        cleanupState.hostWindow = GetAncestor(progressWindow, GA_ROOT);
        if (!CleanupCircleStateResources(&cleanupState, false))
        {
            RetainCleanupOnlyCircleState(
                cleanupState, L"unpublished-progress-subclass");
        }
        return false;
    }

    void PositionProgressCircle(OperationTileElement *tile, PCWSTR reason)
    {
        if (!tile)
        {
            return;
        }

        (void)reason;
        HWND circleWindow = nullptr;

        HWND registeredHost = GetRegisteredCircleHost(tile);
        if (registeredHost &&
            IsHostInSpecialOperationState(registeredHost))
        {
            HideCustomPresentationForHost(registeredHost);
            return;
        }
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
        bool placementAvailable = false;

        // A compact/expanded transition can swap the progress HWND without
        // changing the tile. Re-resolve it here, including while paused when
        // no progress-position notification may arrive.
        HWND latestProgressWindow =
            OperationTileElement_GetProgressHWND_Original(tile);
        if (latestProgressWindow &&
            (!registeredHost || NativeProgressHost(latestProgressWindow) != registeredHost))
        {
            latestProgressWindow = nullptr;
        }

        // The native progress HWND remains alive and visible underneath our
        // opaque normal-operation surface. When a special state is detected,
        // hiding our surface reveals Explorer's complete native presentation
        // without reconstructing native visibility.

        HWND previousProgressWindow = nullptr;
        bool progressWindowChanged = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto bindingIt = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (bindingIt != g_circles.end() && latestProgressWindow &&
                bindingIt->progressWindow != latestProgressWindow)
            {
                previousProgressWindow = bindingIt->progressWindow;
                progressWindowChanged = true;
            }
        }

        if (previousProgressWindow && IsWindow(previousProgressWindow))
        {
            DWORD_PTR referenceData = 0;
            if (GetWindowSubclass(previousProgressWindow,
                                  NativeProgressWindowSubclassProc,
                                  kProgressWindowSubclassId,
                                  &referenceData) &&
                !RemoveWindowSubclass(previousProgressWindow,
                                      NativeProgressWindowSubclassProc,
                                      kProgressWindowSubclassId))
            {
                Wh_Log(L"Progress HWND rebind failed to remove old subclass "
                       L"hwnd=%p error=%lu",
                       reinterpret_cast<void *>(previousProgressWindow),
                       GetLastError());
                return;
            }
        }

        if (previousProgressWindow)
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto bindingIt = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (bindingIt != g_circles.end() &&
                bindingIt->progressWindow == previousProgressWindow)
            {
                bindingIt->progressWindow = nullptr;
                bindingIt->positionValid = false;
            }
        }

        if (progressWindowChanged)
        {
            if (!InstallAndTrackProgressWindowSubclass(
                    tile, latestProgressWindow))
            {
                Wh_Log(
                    L"Progress HWND rebind failed to install/track subclass "
                    L"hwnd=%p error=%lu",
                    reinterpret_cast<void *>(latestProgressWindow),
                    GetLastError());
            }
        }

        CircleState placementState{};
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it == g_circles.end())
            {
                return;
            }
            placementState = *it;
            circleWindow = it->circleWindow;
        }

        placementAvailable =
            GetCirclePlacement(placementState, &x, &y, &width, &height);

        if (!placementAvailable || !circleWindow || !IsWindow(circleWindow))
        {
            return;
        }

        // Keep the legacy circle HWND as a lifetime/registration anchor only.
        // The visible ring is painted inside infoWindow, eliminating the
        // sibling-Z-order race that made the ring disappear while moving the
        // Explorer window or toggling More/Fewer.
        if (IsWindowVisible(circleWindow))
        {
            ShowWindow(circleWindow, SW_HIDE);
        }

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it != g_circles.end() && it->circleWindow == circleWindow)
            {
                it->positionX = x;
                it->positionY = y;
                it->positionWidth = width;
                it->positionHeight = height;
                it->positionValid = true;
            }
        }

        PositionInfoPanel(tile);
        PositionFooterOverlay(tile);
    }

    void PositionProgressCirclesForHost(HWND hostWindow, PCWSTR reason)
    {
        // SetWindowPos synchronously delivers size/position notifications.
        // Its caller lays out the rows after the outer host resize completes.
        if (g_suppressNativeGeometryCaptureHost == hostWindow)
            return;
        if (!UpdateHostTransferViewport(hostWindow))
            return;
        std::vector<OperationTileElement *> tiles;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (auto const &state : g_circles)
            {
                if (state.hostWindow == hostWindow && state.tile)
                {
                    tiles.push_back(state.tile);
                }
            }
        }
        for (OperationTileElement *tile : tiles)
        {
            PositionProgressCircle(tile, reason);
        }
    }

    void ScheduleProgressCirclePosition(HWND hostWindow, PCWSTR reason)
    {
        if (g_unloading.load(std::memory_order_acquire) ||
            !hostWindow || !g_positionCirclesMessage)
        {
            return;
        }

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_hostPositionRequests.begin(),
                g_hostPositionRequests.end(),
                [hostWindow](HostPositionRequest const &request)
                {
                    return request.hostWindow == hostWindow;
                });
            if (it != g_hostPositionRequests.end())
            {
                it->reason = reason;
                return;
            }
            g_hostPositionRequests.push_back({hostWindow, reason});
        }

        if (!PostMessageW(hostWindow, g_positionCirclesMessage, 0, 0))
        {
            DWORD error = GetLastError();
            TakeProgressCirclePositionReason(hostWindow);
            Wh_Log(L"Circle position scheduling failed host=%p error=%lu",
                   reinterpret_cast<void *>(hostWindow), error);
        }
    }

    bool EnsureHostSubclass(HWND hostWindow, unsigned long long eventId)
    {
        if (g_unloading.load(std::memory_order_acquire))
        {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            if (std::find(g_subclassedHosts.begin(), g_subclassedHosts.end(),
                          hostWindow) != g_subclassedHosts.end())
            {
                return true;
            }
        }

        if (IsGlassTheme() && !TryApplyGlassChrome(hostWindow))
            return false;
        ApplyHostThemeColors(hostWindow);

        if (!SetWindowSubclass(hostWindow, OperationStatusWindowSubclassProc,
                               kHostWindowSubclassId, 0))
        {
            Wh_Log(L"eventId=%llu circle SetWindowSubclass host failed "
                   L"error=%lu",
                   eventId, GetLastError());
            if (ShouldApplyNativeColorOverrides())
            {
                ResetUnifiedHostChrome(hostWindow);
            }
            return false;
        }

        SetHostCaptionDrawingSuppressed(
            hostWindow,
            g_settings.hideTitleBarPercentage);

        // Capture Explorer's current native size before any mod-owned
        // resize can occur. Later genuine native size changes may
        // update this snapshot through WM_WINDOWPOSCHANGING.
        RECT initialNativeWindowRect{};
        if (GetWindowRect(hostWindow, &initialNativeWindowRect))
        {
            WINDOWPOS initialNativePosition{};
            initialNativePosition.cx =
                initialNativeWindowRect.right -
                initialNativeWindowRect.left;
            initialNativePosition.cy =
                initialNativeWindowRect.bottom -
                initialNativeWindowRect.top;

            if (initialNativePosition.cx > 0 &&
                initialNativePosition.cy > 0)
            {
                CaptureHostNativeGeometry(
                    hostWindow, initialNativePosition);
            }
        }
        else
        {
            Wh_Log(
                L"eventId=%llu initial native geometry capture failed "
                L"host=%p error=%lu",
                eventId,
                reinterpret_cast<void *>(hostWindow),
                GetLastError());
        }

        bool shuttingDown = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            shuttingDown = g_unloading.load(std::memory_order_acquire);
            if (!shuttingDown)
            {
                g_subclassedHosts.push_back(hostWindow);
            }
        }

        if (shuttingDown)
        {
            DWORD_PTR referenceData = 0;
            bool subclassRemains =
                !RemoveWindowSubclass(
                    hostWindow, OperationStatusWindowSubclassProc,
                    kHostWindowSubclassId) &&
                GetWindowSubclass(
                    hostWindow, OperationStatusWindowSubclassProc,
                    kHostWindowSubclassId, &referenceData);
            if (subclassRemains)
            {
                std::lock_guard<std::mutex> lock(g_circleMutex);
                if (std::find(g_subclassedHosts.begin(),
                              g_subclassedHosts.end(), hostWindow) ==
                    g_subclassedHosts.end())
                {
                    // This is teardown tracking, not presentation activation.
                    // Wh_ModBeforeUninit will synchronously retry removal.
                    g_subclassedHosts.push_back(hostWindow);
                }
                Wh_Log(L"Presentation activation rollback failed to remove "
                       L"host subclass hwnd=%p error=%lu",
                       reinterpret_cast<void *>(hostWindow), GetLastError());
            }
            else
            {
                ForgetHostNativeGeometry(hostWindow);
            }
            if (ShouldApplyNativeColorOverrides())
            {
                ResetUnifiedHostChrome(hostWindow);
            }
            return false;
        }

        // An idle UI thread can miss color notifications between hosts.
        ScheduleWindowsAccentRefresh(hostWindow);
        wchar_t currentCaption[160]{};
        if (GetWindowTextW(hostWindow, currentCaption,
                           ARRAYSIZE(currentCaption)) > 0)
        {
            bool enteredSpecial = false;
            bool leftSpecial = false;
            UpdateHostPresentationStateFromCaption(
                hostWindow, currentCaption,
                &enteredSpecial, &leftSpecial, nullptr);
            if (enteredSpecial)
            {
                HideCustomPresentationForHost(hostWindow);
            }
        }

        return true;
    }

    HWND GetOperationStatusWindowForTile(HWND progressWindow,
                                         unsigned long long eventId)
    {
        // Never redirect a supplied control to another transfer on this thread.
        // Some delete/recycle tiles initially have no HWND. Require a unique host.
        return progressWindow ? NativeProgressHost(progressWindow)
                              : FindCurrentThreadOperationStatusWindow(eventId);
    }

    bool CopyRegisteredTransferState(COperationStatusTile *owner,
                                     TransferSummaryState *state)
    {
        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        auto it = std::find_if(
            g_transferSummaries.begin(), g_transferSummaries.end(),
            [owner](TransferSummaryState const &candidate)
            { return candidate.owner == owner; });
        if (it == g_transferSummaries.end())
        {
            return false;
        }
        *state = *it;
        return true;
    }

    HWND GetRegisteredCircleHost(OperationTileElement *tile)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        auto it = std::find_if(
            g_circles.begin(), g_circles.end(),
            [tile](CircleState const &state)
            { return state.tile == tile; });
        return it != g_circles.end() ? it->hostWindow : nullptr;
    }

    size_t GetRegisteredTileCountForHost(HWND hostWindow)
    {
        if (!hostWindow)
        {
            return 0;
        }

        std::lock_guard<std::mutex> lock(g_circleMutex);
        size_t count = 0;
        for (CircleState const &state : g_circles)
        {
            if (state.hostWindow == hostWindow && state.tile)
            {
                ++count;
            }
        }
        return count;
    }

    bool GetHostTransferRows(HWND hostWindow,
                             std::vector<OperationTileElement *> *tiles,
                             bool *expanded)
    {
        tiles->clear();
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            for (CircleState const &state : g_circles)
            {
                if (state.hostWindow == hostWindow && state.tile)
                {
                    tiles->push_back(state.tile);
                }
            }
        }
        *expanded = false;
        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        for (auto *tile : *tiles)
        {
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it == g_transferSummaries.end() || !it->displayModeKnown)
                return false;
            *expanded = *expanded || it->expanded;
        }
        return !tiles->empty();
    }

    // Pure geometry: fixed-height rows share a single scroll coordinate space.
    bool CalculateTransferViewport(size_t count, int rowHeight,
                                   int clientWidth, int clientHeight,
                                   int footerHeight, int scrollBarWidth,
                                   int requestedOffset,
                                   TransferViewport *viewport)
    {
        if (!count || rowHeight <= 0 || footerHeight <= 0 ||
            clientHeight <= footerHeight + 1 || clientWidth <= 0 ||
            count > static_cast<size_t>(INT_MAX / rowHeight))
        {
            return false;
        }
        viewport->rowHeight = rowHeight;
        // The existing footer begins one pixel above its reserved area.
        // Exclude that seam from both the viewport and the last row's extent:
        // fitting hosts retain their exact height and never gain a scrollbar.
        viewport->bounds = {0, 0, clientWidth,
                            clientHeight - footerHeight - 1};
        viewport->contentHeight = static_cast<int>(count) * rowHeight - 1;
        int maximumOffset = std::max<int>(
            viewport->contentHeight - viewport->bounds.bottom, 0);
        viewport->offset = std::clamp(requestedOffset, 0, maximumOffset);
        viewport->scrollBarWidth = maximumOffset > 0 ? scrollBarWidth : 0;
        viewport->bounds.right -= viewport->scrollBarWidth;
        return viewport->bounds.right > 0 &&
               (maximumOffset == 0 || scrollBarWidth > 0);
    }

    bool GetTransferViewport(HWND hostWindow, TransferViewport *viewport)
    {
        bool expanded = false;
        RECT clientRect{};
        UINT dpi = GetDpiForWindow(hostWindow);
        if (!dpi || !GetClientRect(hostWindow, &clientRect) ||
            !GetHostTransferRows(hostWindow, &viewport->tiles, &expanded))
        {
            return false;
        }
        auto state = ReadHostScrollState(hostWindow);
        viewport->dpi = dpi;
        return CalculateTransferViewport(
            viewport->tiles.size(),
            ScaleForDpi(expanded ? kExpandedRegularTileHeight
                                 : kCompactRegularTileHeight,
                        dpi),
            clientRect.right, clientRect.bottom,
            ScaleForDpi(kDisplayModeFooterReserveHeight, dpi),
            GetSystemMetricsForDpi(SM_CXVSCROLL, dpi),
            MulDiv(state.offset, dpi, state.dpi), viewport);
    }

    bool GetMultiTileSlotBounds(OperationTileElement *tile, HWND hostWindow,
                                int *slotTop, int *slotBottom)
    {
        TransferViewport viewport{};
        return GetTransferViewport(hostWindow, &viewport) &&
               GetMultiTileSlotBounds(tile, viewport, slotTop, slotBottom);
    }

    bool GetMultiTileSlotBounds(OperationTileElement *tile, TransferViewport const &viewport,
                                int *slotTop, int *slotBottom)
    {
        if (!tile || !slotTop || !slotBottom)
        {
            return false;
        }
        auto it = std::find(viewport.tiles.begin(), viewport.tiles.end(), tile);
        if (it == viewport.tiles.end())
            return false;
        *slotTop = static_cast<int>(it - viewport.tiles.begin()) *
                       viewport.rowHeight -
                   viewport.offset;
        *slotBottom = *slotTop + viewport.rowHeight;
        return true;
    }

    void SuspendHostTransferViewport(HWND hostWindow)
    {
        HWND scrollBar = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            for (auto &state : g_hostScrollStates)
            {
                if (state.hostWindow != hostWindow)
                    continue;
                scrollBar = state.scrollBar;
                state.offset = 0;
                state.wheelRemainder = 0;
                state.geometryPending = false;
                break;
            }
        }
        if (scrollBar && GetParent(scrollBar) == hostWindow &&
            GetPropW(scrollBar, kTransferScrollBarOwnerProperty) == g_circleClassInstance)
            ShowWindow(scrollBar, SW_HIDE);
    }

    bool DestroyHostTransferViewport(HWND hostWindow)
    {
        HWND scrollBar = ReadHostScrollState(hostWindow).scrollBar;
        bool owned = scrollBar && GetParent(scrollBar) == hostWindow &&
                     GetPropW(scrollBar, kTransferScrollBarOwnerProperty) == g_circleClassInstance;
        if (owned && !DestroyWindowOnOwningThread(scrollBar, L"transfer-scrollbar"))
            return false;
        std::lock_guard<std::mutex> lock(g_hostScrollMutex);
        for (auto &state : g_hostScrollStates)
        {
            if (state.hostWindow == hostWindow)
            {
                state.scrollBar = nullptr;
                state.offset = 0;
                state.wheelRemainder = 0;
                state.geometryPending = false;
            }
        }
        return true;
    }

    void ForgetHostTransferViewport(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_hostScrollMutex);
        g_hostScrollStates.erase(std::remove_if(
                                     g_hostScrollStates.begin(), g_hostScrollStates.end(),
                                     [hostWindow](HostScrollState const &state)
                                     { return state.hostWindow == hostWindow; }),
                                 g_hostScrollStates.end());
    }

    void FailHostTransferViewport(HWND hostWindow, PCWSTR reason)
    {
        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            auto it = std::find_if(
                g_hostScrollStates.begin(), g_hostScrollStates.end(),
                [hostWindow](HostScrollState const &state)
                { return state.hostWindow == hostWindow; });
            if (it == g_hostScrollStates.end())
            {
                HostScrollState state{};
                state.hostWindow = hostWindow;
                g_hostScrollStates.push_back(state);
                it = g_hostScrollStates.end() - 1;
            }
            changed = !it->failed;
            it->failed = true;
            it->geometryPending = false;
        }
        if (!changed)
            return;
        Wh_Log(L"Transfer viewport: native fallback host=%p reason=%s",
               reinterpret_cast<void *>(hostWindow), reason);
        HideCustomPresentationForHost(hostWindow);
        RestoreHostNativeGeometry(hostWindow);
        RedrawWindow(hostWindow, nullptr, nullptr,
                     RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }

    bool UpdateHostTransferViewport(HWND hostWindow)
    {
        if (g_unloading.load(std::memory_order_acquire) ||
            !hostWindow || !IsWindow(hostWindow) || IsIconic(hostWindow) ||
            GetWindowThreadProcessId(hostWindow, nullptr) != GetCurrentThreadId())
            return false;
        if (IsHostInSpecialOperationState(hostWindow) ||
            GetRegisteredTileCountForHost(hostWindow) == 0)
        {
            SuspendHostTransferViewport(hostWindow);
            return false;
        }
        auto state = ReadHostScrollState(hostWindow);
        if (state.geometryPending)
            return false;
        if (state.updating)
            return true;
        TransferViewport viewport{};
        bool ready = GetTransferViewport(hostWindow, &viewport);
        if (ready && !viewport.scrollBarWidth && !state.scrollBar)
        {
            // Fitting layouts (especially the normal single-transfer case)
            // need no scroll state allocation or scrollbar initialization.
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            for (auto &entry : g_hostScrollStates)
            {
                if (entry.hostWindow == hostWindow)
                {
                    entry.offset = 0;
                    entry.wheelRemainder = 0;
                    entry.dpi = viewport.dpi;
                    break;
                }
            }
            return true;
        }
        {
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            auto it = std::find_if(
                g_hostScrollStates.begin(), g_hostScrollStates.end(),
                [hostWindow](HostScrollState const &entry)
                { return entry.hostWindow == hostWindow; });
            if (it == g_hostScrollStates.end())
            {
                g_hostScrollStates.push_back(state);
                it = g_hostScrollStates.end() - 1;
            }
            it->updating = true;
        }
        HWND scrollBar = state.scrollBar;
        if (ready && viewport.scrollBarWidth)
        {
            if (!scrollBar)
            {
                scrollBar = CreateWindowExW(
                    WS_EX_NOPARENTNOTIFY, L"SCROLLBAR", nullptr,
                    WS_CHILD | WS_TABSTOP | SBS_VERT,
                    0, 0, 0, 0, hostWindow, nullptr,
                    g_circleClassInstance, nullptr);
                if (scrollBar && !SetPropW(scrollBar, kTransferScrollBarOwnerProperty,
                                           g_circleClassInstance))
                {
                    DestroyWindow(scrollBar);
                    scrollBar = nullptr;
                }
            }
            ready = scrollBar && GetParent(scrollBar) == hostWindow &&
                    GetPropW(scrollBar, kTransferScrollBarOwnerProperty) == g_circleClassInstance &&
                    SetWindowPos(scrollBar, HWND_TOP, viewport.bounds.right, 0,
                                 viewport.scrollBarWidth, viewport.bounds.bottom,
                                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
            if (ready)
            {
                SetWindowTextW(scrollBar, L"Transfers");
                SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS};
                info.nMax = viewport.contentHeight - 1;
                info.nPage = viewport.bounds.bottom;
                info.nPos = viewport.offset;
                SetScrollInfo(scrollBar, SB_CTL, &info, TRUE);
                SCROLLINFO actual{sizeof(actual), SIF_RANGE | SIF_PAGE | SIF_POS};
                ready = GetScrollInfo(scrollBar, SB_CTL, &actual) &&
                        actual.nMax == info.nMax && actual.nPage == info.nPage &&
                        actual.nPos == info.nPos &&
                        (GetWindowLongPtrW(scrollBar, GWL_STYLE) & WS_VISIBLE);
            }
        }
        else if (scrollBar && GetParent(scrollBar) == hostWindow &&
                 GetPropW(scrollBar, kTransferScrollBarOwnerProperty) == g_circleClassInstance)
        {
            ShowWindow(scrollBar, SW_HIDE);
        }
        // Window calls above can synchronously enter native fallback or
        // teardown. Never publish their pre-callback snapshot as ready after
        // the host has relinquished its custom presentation.
        bool suspended = g_unloading.load(std::memory_order_acquire) ||
                         !IsWindow(hostWindow) || IsHostInSpecialOperationState(hostWindow) ||
                         GetRegisteredTileCountForHost(hostWindow) == 0;
        ready = ready && !suspended;
        bool statePresent = false;
        {
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            for (auto &entry : g_hostScrollStates)
            {
                if (entry.hostWindow != hostWindow)
                    continue;
                statePresent = true;
                entry.scrollBar = scrollBar;
                entry.offset = ready ? viewport.offset : 0;
                entry.dpi = viewport.dpi;
                if (!viewport.scrollBarWidth)
                    entry.wheelRemainder = 0;
                entry.updating = false;
                break;
            }
        }
        if (!statePresent)
        {
            // Teardown can retire the registry while a newly created control
            // is still local to this invocation.
            if (scrollBar && GetParent(scrollBar) == hostWindow &&
                GetPropW(scrollBar, kTransferScrollBarOwnerProperty) == g_circleClassInstance)
                DestroyWindowOnOwningThread(scrollBar, L"retired-transfer-scrollbar");
            return false;
        }
        if (suspended)
        {
            SuspendHostTransferViewport(hostWindow);
            if (GetRegisteredTileCountForHost(hostWindow) == 0)
                DestroyHostTransferViewport(hostWindow);
            return false;
        }
        if (!ready)
            FailHostTransferViewport(hostWindow, L"scrollbar-or-geometry");
        else if (viewport.offset != state.offset || viewport.dpi != state.dpi)
            ClearCircleHoverStatesForHost(hostWindow);
        return ready;
    }

    bool RouteTransferScrollMessage(HWND hostWindow, UINT message,
                                    WPARAM wParam, LPARAM lParam)
    {
        if ((message != WM_VSCROLL && message != WM_MOUSEWHEEL) ||
            IsHostInSpecialOperationState(hostWindow))
            return false;
        auto state = ReadHostScrollState(hostWindow);
        TransferViewport viewport{};
        if (!state.scrollBar || GetParent(state.scrollBar) != hostWindow ||
            GetPropW(state.scrollBar, kTransferScrollBarOwnerProperty) != g_circleClassInstance ||
            !IsWindowVisible(state.scrollBar) ||
            !GetTransferViewport(hostWindow, &viewport) || !viewport.scrollBarWidth)
            return false;

        long long requested = viewport.offset;
        int line = ScaleForDpi(24, viewport.dpi);
        int page = std::max<int>(viewport.bounds.bottom - line, line);
        if (message == WM_VSCROLL)
        {
            // Ignore Explorer's native scrollbar messages completely.
            if (reinterpret_cast<HWND>(lParam) != state.scrollBar)
                return false;
            switch (LOWORD(wParam))
            {
            case SB_LINEUP:
                requested -= line;
                break;
            case SB_LINEDOWN:
                requested += line;
                break;
            case SB_PAGEUP:
                requested -= page;
                break;
            case SB_PAGEDOWN:
                requested += page;
                break;
            case SB_TOP:
                requested = 0;
                break;
            case SB_BOTTOM:
                requested = viewport.contentHeight;
                break;
            case SB_THUMBTRACK:
            case SB_THUMBPOSITION:
            {
                SCROLLINFO info{sizeof(info), SIF_TRACKPOS};
                if (!GetScrollInfo(state.scrollBar, SB_CTL, &info))
                {
                    FailHostTransferViewport(hostWindow, L"scrollbar-track");
                    return true;
                }
                requested = info.nTrackPos;
                break;
            }
            default:
                return true;
            }
        }
        else
        {
            if (LOWORD(wParam) & (MK_CONTROL | MK_SHIFT))
                return false;
            POINT point{static_cast<short>(LOWORD(lParam)),
                        static_cast<short>(HIWORD(lParam))};
            RECT client{};
            if (!ScreenToClient(hostWindow, &point) ||
                !GetClientRect(hostWindow, &client) || !PtInRect(&client, point))
                return false;
            UINT lines = 3;
            SystemParametersInfoW(SPI_GETWHEELSCROLLLINES, 0, &lines, 0);
            int delta = state.wheelRemainder + static_cast<short>(HIWORD(wParam));
            int steps = delta / WHEEL_DELTA;
            state.wheelRemainder = delta % WHEEL_DELTA;
            requested -= static_cast<long long>(steps) *
                         (lines == WHEEL_PAGESCROLL ? page : static_cast<long long>(line) * lines);
        }
        int offset = static_cast<int>(std::clamp<long long>(
            requested, 0, std::max<int>(viewport.contentHeight - viewport.bounds.bottom, 0)));
        {
            std::lock_guard<std::mutex> lock(g_hostScrollMutex);
            for (auto &entry : g_hostScrollStates)
            {
                if (entry.hostWindow != hostWindow)
                    continue;
                entry.offset = offset;
                // The input snapshot may already use the new monitor's DPI
                // before its posted layout refresh has run.
                entry.dpi = viewport.dpi;
                entry.wheelRemainder = state.wheelRemainder;
                break;
            }
        }
        if (offset != viewport.offset)
        {
            ClearCircleHoverStatesForHost(hostWindow);
            PositionProgressCirclesForHost(hostWindow, L"transfer-scroll");
            InvalidateRect(hostWindow, &viewport.bounds, FALSE);
        }
        return true;
    }

    bool TryGetDeleteLikeOperationKind(
        TransferSummaryState const &state,
        bool *deleteLike)
    {
        if (!state.operationTileRoot || !deleteLike)
        {
            return false;
        }

        DirectUI::Element *firstLocation = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltFirstLocation", true);
        DirectUI::Element *secondLocation = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltSecondLocation", true);

        // Operation kind is data, not layout. Read the native description
        // strings instead of inferring meaning from machine-dependent bounds.
        bool firstPresent = !ReadDirectUiText(firstLocation).empty();
        bool secondPresent = !ReadDirectUiText(secondLocation).empty();

        if (!firstPresent && !secondPresent)
        {
            // Empty Recycle Bin can expose neither location string while
            // Explorer is still discovering the recycle-bin contents.
            // During that phase the discovered item/byte totals grow while
            // completed work remains zero.
            if (state.itemsValid &&
                state.bytesValid &&
                state.totalItems > 0 &&
                state.totalBytes > 0)
            {
                *deleteLike = true;
                return true;
            }

            return false;
        }

        // Copy/move expose a non-empty source and destination location. Delete
        // has only the source location; an empty second-location placeholder can
        // still exist, so content rather than element existence is decisive.
        *deleteLike = firstPresent && !secondPresent;
        return true;
    }

    void RefreshDeleteLikeOperationKind(
        COperationStatusTile *owner,
        TransferSummaryState const &state)
    {
        bool deleteLike = false;
        if (!owner || !TryGetDeleteLikeOperationKind(state, &deleteLike))
        {
            return;
        }

        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        auto it = std::find_if(
            g_transferSummaries.begin(), g_transferSummaries.end(),
            [owner](TransferSummaryState const &candidate)
            { return candidate.owner == owner; });
        if (it == g_transferSummaries.end())
        {
            return;
        }

        it->deleteLikeKnown = true;
        it->deleteLike = deleteLike;
    }

    bool GetUniqueRegisteredCircleHost(OperationTileElement *tile,
                                       HWND *hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        HWND match = nullptr;
        size_t matches = 0;
        for (CircleState const &state : g_circles)
        {
            if (state.tile == tile)
            {
                match = state.hostWindow;
                ++matches;
            }
        }
        if (matches != 1)
        {
            return false;
        }
        *hostWindow = match;
        return true;
    }

    PCWSTR DisplayOwnerFailure(TransferSummaryState const &state)
    {
        if (!state.tile || !state.operationTileRoot)
            return L"missing-tile-root";
        HWND host = nullptr;
        if (!GetUniqueRegisteredCircleHost(state.tile, &host))
            return L"no-unique-circle";
        if (!host || !IsWindow(host))
            return L"invalid-host";
        if (GetWindowThreadProcessId(host, nullptr) != GetCurrentThreadId())
            return L"wrong-ui-thread";
        wchar_t name[64]{};
        if (!GetClassNameW(host, name, ARRAYSIZE(name)) ||
            lstrcmpW(name, L"OperationStatusWindow") != 0)
            return L"wrong-host-class";
        return nullptr;
    }

    bool ResolveDisplayModeOwner(COperationStatusTile *requestedOwner,
                                 unsigned long long transitionId,
                                 COperationStatusTile **canonicalOwner,
                                 bool logResult = true)
    {
        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        auto resolveCandidate = [&states](COperationStatusTile *candidate)
            -> PCWSTR
        {
            TransferSummaryState match{};
            size_t matches = 0;
            for (TransferSummaryState const &state : states)
            {
                if (state.owner == candidate)
                {
                    match = state;
                    ++matches;
                }
            }
            if (matches != 1)
                return matches ? L"ambiguous-owner" : L"unregistered-owner";
            return DisplayOwnerFailure(match);
        };

        PCWSTR direct = resolveCandidate(requestedOwner);
        PCWSTR adjusted = L"not-applicable";
        if (!direct)
        {
            *canonicalOwner = requestedOwner;
            return true;
        }

        ULONG_PTR requestedAddress =
            reinterpret_cast<ULONG_PTR>(requestedOwner);
        if (requestedAddress >= kSetTileDisplayModeThisAdjustment)
        {
            auto *adjustedCandidate = reinterpret_cast<COperationStatusTile *>(
                requestedAddress - kSetTileDisplayModeThisAdjustment);
            adjusted = resolveCandidate(adjustedCandidate);
            if (!adjusted)
            {
                *canonicalOwner = adjustedCandidate;
                return true;
            }
        }

        if (logResult)
            Wh_Log(L"MODE[%llu] unresolved tid=%lu registered=%zu direct=%s adjusted=%s",
                   transitionId, GetCurrentThreadId(), states.size(), direct, adjusted);
        *canonicalOwner = nullptr;
        return false;
    }

    void ScheduleDeferredDisplaySnapshot(COperationStatusTile *owner,
                                         unsigned long long transitionId,
                                         bool requestedExpanded)
    {
        if (g_unloading.load(std::memory_order_acquire) ||
            !g_logDisplayStateMessage)
        {
            return;
        }

        TransferSummaryState state{};
        if (!CopyRegisteredTransferState(owner, &state) || !state.tile ||
            !state.operationTileRoot)
        {
            return;
        }

        HWND progressWindow =
            OperationTileElement_GetProgressHWND_Original(state.tile);
        HWND hostWindow = GetRegisteredCircleHost(state.tile);
        if (progressWindow && NativeProgressHost(progressWindow) != hostWindow)
            return;
        DWORD currentThreadId = GetCurrentThreadId();
        if (!hostWindow || !IsWindow(hostWindow) ||
            GetWindowThreadProcessId(hostWindow, nullptr) != currentThreadId)
        {
            Wh_Log(L"MODE[%llu] DEFERRED schedule-skipped "
                   L"reason=invalid-or-cross-thread-host host=%p thread=%lu",
                   transitionId, reinterpret_cast<void *>(hostWindow),
                   currentThreadId);
            return;
        }

        DeferredDisplaySnapshot snapshot{
            owner, state.tile, state.operationTileRoot, hostWindow,
            currentThreadId, transitionId, requestedExpanded};
        {
            std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
            g_deferredDisplaySnapshots.push_back(snapshot);
        }

        if (!PostMessageW(hostWindow, g_logDisplayStateMessage,
                          static_cast<WPARAM>(transitionId), 0))
        {
            DWORD error = GetLastError();
            std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
            g_deferredDisplaySnapshots.erase(
                std::remove_if(
                    g_deferredDisplaySnapshots.begin(),
                    g_deferredDisplaySnapshots.end(),
                    [transitionId](DeferredDisplaySnapshot const &candidate)
                    { return candidate.transitionId == transitionId; }),
                g_deferredDisplaySnapshots.end());
            Wh_Log(L"MODE[%llu] DEFERRED PostMessage failed error=%lu",
                   transitionId, error);
        }
    }

    // Called as a Wh_Log argument so disabled logging does no discovery.
    // No cached DirectUI objects, paths, native captions or item text in logs.
    // GetWidth/GetHeight can be -1 for auto sizing. This optional x64
    // DUI70 export reads the laid-out rectangle relative to the root.
    using ElementBounds = HRESULT(__cdecl *)(DirectUI::Element *, RECT *);
    ElementBounds g_getRootRelativeBounds;

    std::wstring DescribeDisplayState(TransferSummaryState const &state)
    {
        HWND host = nullptr;
        TransferSummaryState current{};
        if (g_unloading.load() || !state.operationTileRoot || !state.tile ||
            !CopyRegisteredTransferState(state.owner, &current) ||
            current.tile != state.tile || current.operationTileRoot != state.operationTileRoot ||
            !GetUniqueRegisteredCircleHost(state.tile, &host) || !host ||
            GetWindowThreadProcessId(host, nullptr) != GetCurrentThreadId())
            return L"no live UI-thread host";

        HWND progress = OperationTileElement_GetProgressHWND_Original
                            ? OperationTileElement_GetProgressHWND_Original(state.tile)
                            : nullptr;
        RECT window{}, client{}, bar{};
        bool geometry = GetWindowRect(host, &window) && GetClientRect(host, &client);
        bool valid = host && NativeProgressHost(progress) == host;
        bool rect = valid && GetWindowRect(progress, &bar);
        wchar_t buffer[384]{};
        swprintf_s(buffer,
            L"pid=%lu tid=%lu host=%p rows=%zu dpi=%u geometry=%d window=%ldx%ld "
            L"client=%ldx%ld progress=%p valid=%d visible=%d rect=%d[%ld,%ld,%ld,%ld]",
            GetCurrentProcessId(), GetCurrentThreadId(), static_cast<void *>(host),
            GetRegisteredTileCountForHost(host), GetDpiForWindow(host), geometry,
            window.right - window.left, window.bottom - window.top, client.right, client.bottom,
            static_cast<void *>(progress), valid, valid && IsWindowVisible(progress), rect,
            bar.left, bar.top, bar.right, bar.bottom);
        std::wstring result(buffer);
        for (PCWSTR id : {L"eltRegularTile", L"eltDetails", L"eltRateChart_New",
                          L"eltRateChart", L"eltProgressBar", L"eltDisplayModeBtn"})
        {
            bool button = lstrcmpW(id, L"eltDisplayModeBtn") == 0;
            auto *element = button ? FindSkinElementWithAncestorFallback(
                state.operationTileRoot, nullptr, state.operationTileRoot, id, false)
                : FindSkinElement(state.operationTileRoot, nullptr, id, false);
            result += L" ";
            result += id;
            if (!element)
            {
                result += L"=missing";
                continue;
            }
            result += Element_GetVisible_Original(element) ? L"=visible" : L"=hidden";
            RECT bounds{};
            if (g_getRootRelativeBounds &&
                SUCCEEDED(g_getRootRelativeBounds(element, &bounds)))
            {
                swprintf_s(buffer, L"[%ld,%ld,%ld,%ld]", bounds.left, bounds.top,
                           bounds.right, bounds.bottom);
                result += buffer;
            }
            else
                result += L"(bounds unavailable)";
            if (button)
                result += L" label=" + ReadDirectUiText(element).substr(0, 64);
        }
        return result;
    }

    void HandleDeferredDisplaySnapshot(HWND hostWindow,
                                       unsigned long long transitionId)
    {
        DeferredDisplaySnapshot snapshot{};
        bool found = false;
        {
            std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
            auto it = std::find_if(
                g_deferredDisplaySnapshots.begin(),
                g_deferredDisplaySnapshots.end(),
                [hostWindow, transitionId](
                    DeferredDisplaySnapshot const &candidate)
                {
                    return candidate.hostWindow == hostWindow &&
                           candidate.transitionId == transitionId;
                });
            if (it != g_deferredDisplaySnapshots.end())
            {
                snapshot = *it;
                g_deferredDisplaySnapshots.erase(it);
                found = true;
            }
        }

        if (!found)
        {
            return;
        }

        TransferSummaryState currentState{};
        HWND currentHostWindow = nullptr;
        bool currentRegistration =
            CopyRegisteredTransferState(snapshot.owner, &currentState) &&
            currentState.tile == snapshot.tile &&
            currentState.operationTileRoot == snapshot.operationTileRoot &&
            currentState.displayModeKnown &&
            currentState.expanded == snapshot.requestedExpanded &&
            GetCurrentThreadId() == snapshot.uiThreadId &&
            GetUniqueRegisteredCircleHost(currentState.tile,
                                          &currentHostWindow) &&
            currentHostWindow == hostWindow && IsWindow(hostWindow) &&
            GetWindowThreadProcessId(hostWindow, nullptr) ==
                snapshot.uiThreadId;
        if (!currentRegistration)
        {
            return;
        }

        Wh_Log(L"MODE[%llu] deferred expanded=%d %s", transitionId,
               snapshot.requestedExpanded, DescribeDisplayState(currentState).c_str());
        ApplyDisplayMode(snapshot.owner, true, transitionId);
    }

    void RegisterTransferSummary(COperationStatusTile *owner,
                                 OperationTileElement *tile,
                                 DirectUI::Element *operationTileRoot,
                                 DirectUI::Element *tileHeaderRoot)
    {
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            if (g_unloading.load(std::memory_order_acquire))
            {
                return;
            }
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &state)
                { return state.owner == owner; });
            if (it == g_transferSummaries.end())
            {
                TransferSummaryState state{};
                state.owner = owner;
                state.tile = tile;
                state.operationTileRoot = operationTileRoot;
                state.tileHeaderRoot = tileHeaderRoot;
                g_transferSummaries.push_back(state);
            }
            else
            {
                if (it->tile != tile)
                    it->initialWaitLogged = false;
                it->tile = tile;
                it->operationTileRoot = operationTileRoot;
                it->tileHeaderRoot = tileHeaderRoot;
            }
        }

        HWND hostWindow = tile ? GetRegisteredCircleHost(tile) : nullptr;
        if (hostWindow && GetRegisteredTileCountForHost(hostWindow) > 1)
        {
            MarkHostForMeasuredMultiRate(hostWindow);
        }

        // Establish copy/move vs. delete before the first custom display-mode
        // application. That prevents a normal delete caption from being
        // mistaken for a special/error transition during startup.
        TransferSummaryState registeredState{};
        if (CopyRegisteredTransferState(owner, &registeredState))
        {
            RefreshDeleteLikeOperationKind(owner, registeredState);
        }

        if (hostWindow)
        {
            RefreshHostPresentationState(hostWindow);
        }

        // Reapply only state already associated with this exact live owner.
        // Unregistered display-mode subobject pointers are never retained.
        InitializeRegisteredDisplayMode(owner);
    }

    void RemoveTransferSummary(OperationTileElement *tile)
    {
        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        g_transferSummaries.erase(
            std::remove_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; }),
            g_transferSummaries.end());

        if (g_transferSummaries.empty())
        {
            ClearOperationDataBindingsLocked();
        }
    }

    void ApplyTransferSummary(COperationStatusTile *owner)
    {
        OperationTileElement *tile = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &candidate)
                { return candidate.owner == owner; });
            if (it == g_transferSummaries.end())
            {
                return;
            }
            tile = it->tile;
        }

        // The transferred/total summary is now rendered entirely by the
        // custom presentation. Never rewrite Explorer's native summary; it is
        // part of the untouched fallback revealed for special/error states.
        InvalidateInfoPanelForTile(tile);
    }

    void ApplyNativeDisplayRate(COperationStatusTile *owner)
    {
        TransferSummaryState state{};
        if (!CopyRegisteredTransferState(owner, &state) ||
            !state.nativeDisplayRateValid || !state.tile)
        {
            return;
        }

        // The custom info panel renders speed from the native Shell rate.
        // Do not repurpose Explorer's item-name link/value pair anymore.
        InvalidateInfoPanelForTile(state.tile);
    }

    void ApplyNativeDisplayRatesForHost(HWND hostWindow)
    {
        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }
        for (TransferSummaryState const &state : states)
        {
            HWND registeredHost = nullptr;
            if (state.nativeDisplayRateValid && state.owner && state.tile &&
                GetUniqueRegisteredCircleHost(state.tile, &registeredHost) &&
                registeredHost == hostWindow)
            {
                ApplyNativeDisplayRate(state.owner);
            }
        }
    }

    bool RecordNativeDisplayRateForOwner(
        COperationStatusTile *owner,
        double nativeDisplayRate)
    {
        if (!owner)
        {
            return false;
        }

        OperationTileElement *tile = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &candidate)
                { return candidate.owner == owner; });
            if (it == g_transferSummaries.end() || !it->tile ||
                !it->operationTileRoot || it->preferMeasuredRate)
            {
                return false;
            }
            tile = it->tile;
        }

        HWND hostWindow = nullptr;
        if (!GetUniqueRegisteredCircleHost(tile, &hostWindow) ||
            !hostWindow || !IsWindow(hostWindow) ||
            GetWindowThreadProcessId(hostWindow, nullptr) !=
                GetCurrentThreadId())
        {
            return false;
        }

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner, tile](TransferSummaryState const &candidate)
                { return candidate.owner == owner && candidate.tile == tile; });
            if (it == g_transferSummaries.end())
            {
                return false;
            }
            bool deleteLike =
                it->deleteLikeKnown && it->deleteLike;
            bool keepPreviousDeleteRate =
                deleteLike && nativeDisplayRate < 0.01 &&
                it->nativeDisplayRateValid &&
                it->nativeDisplayRate >= 0.01;

            if (!keepPreviousDeleteRate)
            {
                it->nativeDisplayRate = nativeDisplayRate;
                it->nativeDisplayRateValid = true;
                it->nativeRateHistory.push_back(nativeDisplayRate);
            }
            if (it->nativeRateHistory.size() > kInfoPanelRateHistorySamples)
            {
                it->nativeRateHistory.erase(
                    it->nativeRateHistory.begin(),
                    it->nativeRateHistory.begin() +
                        (it->nativeRateHistory.size() -
                         kInfoPanelRateHistorySamples));
            }
        }

        InvalidateInfoPanelForTile(tile);
        return true;
    }

    void RecordNativeDisplayRateForCurrentThread(double nativeDisplayRate)
    {
        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        COperationStatusTile *owner = nullptr;
        OperationTileElement *tile = nullptr;
        HWND matchedHostWindow = nullptr;
        size_t matches = 0;
        DWORD currentThreadId = GetCurrentThreadId();
        for (TransferSummaryState const &state : states)
        {
            HWND hostWindow = nullptr;
            if (!state.owner || !state.tile || !state.operationTileRoot ||
                !GetUniqueRegisteredCircleHost(state.tile, &hostWindow) ||
                !hostWindow || !IsWindow(hostWindow) ||
                GetWindowThreadProcessId(hostWindow, nullptr) !=
                    currentThreadId ||
                !IsSingleNormalProgressTileForHost(state.tile, hostWindow))
            {
                continue;
            }
            owner = state.owner;
            tile = state.tile;
            matchedHostWindow = hostWindow;
            ++matches;
        }
        if (matches != 1)
        {
            return;
        }

        bool recorded = false;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner, tile](TransferSummaryState const &candidate)
                {
                    return candidate.owner == owner &&
                           candidate.tile == tile;
                });
            if (it != g_transferSummaries.end())
            {
                it->nativeDisplayRate = nativeDisplayRate;
                it->nativeDisplayRateValid = true;
                it->nativeRateHistory.push_back(nativeDisplayRate);
                if (it->nativeRateHistory.size() >
                    kInfoPanelRateHistorySamples)
                {
                    it->nativeRateHistory.erase(
                        it->nativeRateHistory.begin(),
                        it->nativeRateHistory.begin() +
                            (it->nativeRateHistory.size() -
                             kInfoPanelRateHistorySamples));
                }
                recorded = true;
            }
        }
        if (recorded)
        {
            ScheduleProgressCirclePosition(matchedHostWindow,
                                           L"native-rate");
        }
    }

    bool IsElementDescendantOf(DirectUI::Element *element,
                               DirectUI::Element *ancestor);

    struct NormalProgressLayoutElements
    {
        DirectUI::Element *descriptionHeader;
        DirectUI::Element *summary;
        DirectUI::Element *details;
        DirectUI::Element *speedLabel;
        DirectUI::Element *speedValue;
        DirectUI::Element *timeRemainingLabel;
        DirectUI::Element *timeRemaining;
        DirectUI::Element *itemsRemainingLabel;
        DirectUI::Element *itemsRemaining;
        DirectUI::Element *chartArea;
        DirectUI::Element *rateChart;
        PCWSTR chartId = L"eltRateChart_New";
        DirectUI::Element *progressBarContainer;
        DirectUI::Element *progressBar;
        DirectUI::Element *regularTile;
    };

    void DiscoverNormalProgressLayout(
        TransferSummaryState const &state,
        NormalProgressLayoutElements *elements)
    {
        elements->descriptionHeader = state.tileHeaderRoot;
        elements->summary = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltSummary", false);
        elements->details = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltDetails", false);
        elements->speedLabel = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltItemNameLabel", false);
        elements->speedValue = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltItemName", false);
        elements->timeRemainingLabel = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltTimeRemainingLabel", false);
        elements->timeRemaining = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltTimeRemaining", false);
        elements->itemsRemainingLabel = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltItemsRemainingLabel", false);
        elements->itemsRemaining = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltItemsRemaining", false);
        elements->chartArea = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltChartArea", false);
        // Rooock-roll's 23H2 report identified the old chart ID. Keep
        // the modern ID authoritative, including when its ancestry is wrong.
        elements->chartId = L"eltRateChart_New";
        elements->rateChart = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot, elements->chartId, false);
        if (!elements->rateChart)
        {
            elements->chartId = L"eltRateChart";
            elements->rateChart = FindSkinElement(
                state.operationTileRoot, state.tileHeaderRoot, elements->chartId, false);
            if (!elements->rateChart)
                elements->chartId = L"eltRateChart_New|eltRateChart";
        }
        elements->progressBarContainer = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltProgressBarContainer", false);
        elements->progressBar = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltProgressBar", false);
        elements->regularTile = FindSkinElement(
            state.operationTileRoot, state.tileHeaderRoot,
            L"eltRegularTile", false);
    }

    bool IsElementDescendantOf(DirectUI::Element *element,
                               DirectUI::Element *ancestor)
    {
        constexpr unsigned int kMaximumAncestryDepth = 32;
        DirectUI::Element *visited[kMaximumAncestryDepth]{};

        if (!element || !ancestor)
        {
            return false;
        }

        for (unsigned int depth = 0; depth < kMaximumAncestryDepth; ++depth)
        {
            if (!element)
            {
                return false;
            }
            for (unsigned int index = 0; index < depth; ++index)
            {
                if (visited[index] == element)
                {
                    return false;
                }
            }
            visited[depth] = element;

            if (element == ancestor)
            {
                return true;
            }
            element = Element_GetParent_Original(element);
        }
        return false;
    }

    // One rule set for admission, retry and fallback. The first failed
    // relationship is reported only at creation, never on a paint/update loop.
    struct LayoutFailure
    {
        PCWSTR element;
        PCWSTR expectedParent;
        bool missing;
    };

    LayoutFailure CheckProgressLayout(NormalProgressLayoutElements const &e,
                                      bool deleteLike)
    {
        if (!e.regularTile)
            return {L"eltRegularTile", L"idOperationTile", true};
        struct Rule
        {
            DirectUI::Element *child;
            DirectUI::Element *parent;
            PCWSTR childName;
            PCWSTR parentName;
            bool optionalOnDelete;
        };
        Rule const rules[] = {
            {e.descriptionHeader, e.regularTile, L"idTileHeader", L"eltRegularTile", false},
            {e.summary, e.regularTile, L"eltSummary", L"eltRegularTile", false},
            {e.details, e.regularTile, L"eltDetails", L"eltRegularTile", false},
            {e.speedLabel, e.details, L"eltItemNameLabel", L"eltDetails", true},
            {e.speedValue, e.details, L"eltItemName", L"eltDetails", true},
            {e.timeRemainingLabel, e.details, L"eltTimeRemainingLabel", L"eltDetails", true},
            {e.timeRemaining, e.details, L"eltTimeRemaining", L"eltDetails", true},
            {e.itemsRemainingLabel, e.details, L"eltItemsRemainingLabel", L"eltDetails", true},
            {e.itemsRemaining, e.details, L"eltItemsRemaining", L"eltDetails", true},
            {e.chartArea, e.details, L"eltChartArea", L"eltDetails", true},
            {e.rateChart, e.chartArea, e.chartId, L"eltChartArea", true},
            {e.progressBarContainer, e.regularTile, L"eltProgressBarContainer", L"eltRegularTile", true},
            {e.progressBar, e.progressBarContainer, L"eltProgressBar", L"eltProgressBarContainer", true},
        };
        for (auto const &rule : rules)
        {
            if (!rule.child && deleteLike && rule.optionalOnDelete)
                continue;
            if (!rule.child || !IsElementDescendantOf(rule.child, rule.parent))
                return {rule.childName, rule.parentName, !rule.child};
        }
        return {};
    }

    // Explorer can add a conflict tile with its own native progress control
    // before it ever publishes a recognizable compact/expanded mode. A count
    // of registered circles alone cannot detect that uncovered operation.
    // Count hidden bars too. This is a veto only, never a source of identity.
    struct NativeProgressCount
    {
        size_t registered;
        size_t found;
        bool marquee = false;
    };

    BOOL CALLBACK CountNativeProgress(HWND child, LPARAM context)
    {
        auto &count = *reinterpret_cast<NativeProgressCount *>(context);
        wchar_t name[64]{};
        if (GetClassNameW(child, name, ARRAYSIZE(name)) &&
            lstrcmpiW(name, PROGRESS_CLASSW) == 0)
        {
            count.marquee = (GetWindowLongPtrW(child, GWL_STYLE) & PBS_MARQUEE) != 0;
            if (++count.found > count.registered || count.marquee)
                return FALSE;
        }
        return TRUE;
    }

    bool IsNormalPresentationHierarchyValidForHost(HWND hostWindow,
                                                   bool *stateAvailable)
    {
        if (stateAvailable)
        {
            *stateAvailable = false;
        }
        if (!hostWindow || !IsWindow(hostWindow) ||
            !Element_GetVisible_Original || !stateAvailable)
        {
            return false;
        }

        size_t registeredTileCount =
            GetRegisteredTileCountForHost(hostWindow);
        if (!registeredTileCount)
        {
            return false;
        }

        // Use only this host's existing state-change callbacks. No registry
        // lock across USER32. A later normal registration revalidates the host.
        NativeProgressCount count{registeredTileCount, 0};
        EnumChildWindows(hostWindow, CountNativeProgress, reinterpret_cast<LPARAM>(&count));
        if (count.marquee || count.found > registeredTileCount)
            return false;

        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        std::vector<TransferSummaryState> hostStates;
        for (TransferSummaryState const &state : states)
        {
            if (state.tile &&
                GetRegisteredCircleHost(state.tile) == hostWindow)
            {
                hostStates.push_back(state);
            }
        }
        if (hostStates.size() != registeredTileCount)
        {
            return false;
        }
        *stateAvailable = true;

        for (TransferSummaryState const &state : hostStates)
        {
            if (!state.operationTileRoot ||
                !Element_GetVisible_Original(state.operationTileRoot))
            {
                return false;
            }

            NormalProgressLayoutElements elements{};
            DiscoverNormalProgressLayout(state, &elements);
            bool deleteLike = state.deleteLikeKnown && state.deleteLike;
            if (!state.deleteLikeKnown &&
                !TryGetDeleteLikeOperationKind(state, &deleteLike))
            {
                return false;
            }

            if (CheckProgressLayout(elements, deleteLike).element ||
                !Element_GetVisible_Original(elements.regularTile))
            {
                return false;
            }
        }

        return true;
    }

    bool IsSingleNormalProgressTileForHost(OperationTileElement *tile,
                                           HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_circleMutex);
        size_t hostTiles = 0;
        size_t matchingTiles = 0;
        for (CircleState const &circle : g_circles)
        {
            if (circle.hostWindow == hostWindow)
            {
                ++hostTiles;
                if (circle.tile == tile)
                {
                    ++matchingTiles;
                }
            }
        }
        return hostTiles == 1 && matchingTiles == 1;
    }

    bool CalculateCustomHostWindowHeight(HWND hostWindow,
                                         bool expanded,
                                         int *targetWindowHeight,
                                         int *targetClientHeight = nullptr,
                                         RECT const *placement = nullptr,
                                         int *targetTop = nullptr)
    {
        RECT windowRect{};
        RECT clientRect{};
        UINT dpi = GetDpiForWindow(hostWindow);
        if (!dpi || !GetWindowRect(hostWindow, &windowRect) ||
            !GetClientRect(hostWindow, &clientRect))
        {
            return false;
        }

        std::vector<OperationTileElement *> tiles;
        if (!GetHostTransferRows(hostWindow, &tiles, &expanded))
            return false;
        int rowHeight = ScaleForDpi(
            expanded ? kExpandedRegularTileHeight : kCompactRegularTileHeight, dpi);
        if (rowHeight <= 0 || tiles.size() > static_cast<size_t>(INT_MAX / rowHeight))
            return false;
        int footerHeight = ScaleForDpi(kDisplayModeFooterReserveHeight, dpi);
        int windowHeight = windowRect.bottom - windowRect.top;
        int clientHeight = clientRect.bottom - clientRect.top;
        int nonClientHeight = windowHeight - clientHeight;
        RECT proposed = placement ? *placement : windowRect;
        MONITORINFO monitor{sizeof(monitor)};
        if (!GetMonitorInfoW(MonitorFromRect(&proposed, MONITOR_DEFAULTTONEAREST),
                             &monitor) ||
            nonClientHeight < 0)
            return false;
        // Keep the existing top edge while there is room for a useful viewport.
        // Recover an off-screen/near-bottom caption by moving it only as far
        // as necessary to leave the footer and a small scrollable body usable.
        int minimumHeight = footerHeight + ScaleForDpi(80, dpi) + nonClientHeight;
        if (monitor.rcWork.bottom - monitor.rcWork.top < minimumHeight)
            return false;
        int top = std::clamp<int>(proposed.top, monitor.rcWork.top,
                                  monitor.rcWork.bottom - minimumHeight);
        long long desiredHeight = static_cast<long long>(tiles.size()) *
                                      rowHeight +
                                  footerHeight + nonClientHeight;
        *targetWindowHeight = static_cast<int>(std::min<long long>(
            desiredHeight, monitor.rcWork.bottom - top));
        if (targetClientHeight)
        {
            *targetClientHeight = *targetWindowHeight - nonClientHeight;
        }
        if (targetTop)
            *targetTop = top;
        return true;
    }

    bool GetVerifiedCustomHostWindowHeight(HWND hostWindow,
                                           int nativeWindowHeight,
                                           int *targetWindowHeight,
                                           RECT const *placement,
                                           int *targetTop)
    {
        (void)nativeWindowHeight;

        if (IsHostInSpecialOperationState(hostWindow))
        {
            return false;
        }

        std::vector<TransferSummaryState> states;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            states = g_transferSummaries;
        }

        bool expanded = false;
        bool modeFound = false;
        for (TransferSummaryState const &state : states)
        {
            if (!state.displayModeKnown || !state.tile ||
                !state.operationTileRoot)
            {
                continue;
            }

            HWND registeredHost = nullptr;
            if (GetUniqueRegisteredCircleHost(state.tile, &registeredHost) &&
                registeredHost == hostWindow)
            {
                expanded = expanded || state.expanded;
                modeFound = true;
            }
        }
        if (!modeFound || GetRegisteredTileCountForHost(hostWindow) == 0)
        {
            return false;
        }

        return CalculateCustomHostWindowHeight(
            hostWindow, expanded, targetWindowHeight, nullptr,
            placement, targetTop);
    }

    bool HostGeometryMatches(HWND hostWindow, HostGeometryTarget const &target)
    {
        RECT window{}, client{};
        return GetWindowRect(hostWindow, &window) && GetClientRect(hostWindow, &client) &&
               window.right - window.left == target.windowWidth &&
               window.bottom - window.top == target.windowHeight &&
               client.right - client.left == target.clientWidth &&
               client.bottom - client.top == target.clientHeight && window.top == target.top;
    }

    void ClearPendingHostGeometry(HWND hostWindow)
    {
        std::lock_guard<std::mutex> lock(g_hostScrollMutex);
        for (auto &state : g_hostScrollStates)
            if (state.hostWindow == hostWindow)
                state.geometryPending = false;
    }

    bool VerifyPendingHostGeometry(HWND hostWindow, bool finalCheck)
    {
        auto state = ReadHostScrollState(hostWindow);
        if (!state.geometryPending)
            return true;
        if (!IsWindow(hostWindow) || IsIconic(hostWindow) ||
            g_unloading.load(std::memory_order_acquire) ||
            IsHostInSpecialOperationState(hostWindow) ||
            GetRegisteredTileCountForHost(hostWindow) == 0)
        {
            ClearPendingHostGeometry(hostWindow);
            return false;
        }
        std::vector<OperationTileElement *> tiles;
        bool expanded = false;
        if (!GetHostTransferRows(hostWindow, &tiles, &expanded))
        {
            ClearPendingHostGeometry(hostWindow);
            FailHostTransferViewport(hostWindow, L"deferred-geometry-state");
            return false;
        }
        if (GetDpiForWindow(hostWindow) != state.geometryTarget.dpi ||
            tiles.size() != state.geometryTarget.tileCount ||
            expanded != state.geometryTarget.expanded)
        {
            // This is a new layout request, not a retry of the failed target.
            ClearPendingHostGeometry(hostWindow);
            ScheduleProgressCirclePosition(hostWindow, L"geometry-target-changed");
            return false;
        }
        if (HostGeometryMatches(hostWindow, state.geometryTarget))
        {
            ClearPendingHostGeometry(hostWindow);
            return true;
        }
        if (!finalCheck)
            return false;
        ClearPendingHostGeometry(hostWindow);
        Wh_Log(L"MODE[%llu] CUSTOM_LAYOUT deferred resize-verification-failed host=%p",
               state.geometryTarget.transitionId, reinterpret_cast<void *>(hostWindow));
        FailHostTransferViewport(hostWindow, L"host-size-verification");
        return false;
    }

    bool ResizeOperationStatusWindowForMode(
        HWND hostWindow,
        bool expanded,
        unsigned long long transitionId)
    {
        if (g_suppressNativeGeometryCaptureHost == hostWindow)
            return false;
        if (IsHostInSpecialOperationState(hostWindow) || IsIconic(hostWindow))
            return false;
        if (GetRegisteredTileCountForHost(hostWindow) == 0)
            return false;
        if (GetWindowThreadProcessId(hostWindow, nullptr) != GetCurrentThreadId())
            return false;
        if (ReadHostScrollState(hostWindow).geometryPending)
            return false;
        RECT windowRect{};
        RECT clientRect{};
        int targetWindowHeight = 0;
        int targetClientHeight = 0;
        int targetTop = 0;
        if (!GetWindowRect(hostWindow, &windowRect) ||
            !GetClientRect(hostWindow, &clientRect) ||
            !CalculateCustomHostWindowHeight(
                hostWindow, expanded, &targetWindowHeight,
                &targetClientHeight, nullptr, &targetTop))
        {
            Wh_Log(L"MODE[%llu] CUSTOM_LAYOUT resize-failed host=%p "
                   L"reason=window-rect error=%lu",
                   transitionId, reinterpret_cast<void *>(hostWindow),
                   GetLastError());
            FailHostTransferViewport(hostWindow, L"host-size-calculation");
            return false;
        }

        int windowWidth = windowRect.right - windowRect.left;
        int windowHeight = windowRect.bottom - windowRect.top;
        int clientWidth = clientRect.right - clientRect.left;
        UINT dpi = GetDpiForWindow(hostWindow);
        if (!dpi)
        {
            return false;
        }
        int targetClientWidth = ScaleForDpi(kRequestedTileWidth, dpi);
        int nonClientWidth = windowWidth - clientWidth;
        int targetWindowWidth = targetClientWidth + nonClientWidth;
        HostGeometryTarget target{};
        target.windowWidth = targetWindowWidth;
        target.windowHeight = targetWindowHeight;
        target.clientWidth = targetClientWidth;
        target.clientHeight = targetClientHeight;
        target.top = targetTop;
        target.transitionId = transitionId;
        target.dpi = dpi;
        std::vector<OperationTileElement *> targetTiles;
        if (!GetHostTransferRows(hostWindow, &targetTiles, &target.expanded))
            return false;
        target.tileCount = targetTiles.size();

        if (windowHeight != targetWindowHeight ||
            windowWidth != targetWindowWidth || windowRect.top != targetTop)
        {
            WINDOWPOS request{hostWindow, nullptr, windowRect.left, targetTop,
                              targetWindowWidth, targetWindowHeight,
                              SWP_NOZORDER | SWP_NOACTIVATE};
            ScopedHostGeometryChange geometryChange(hostWindow, false, &request);
            if (!SetWindowPos(hostWindow, nullptr, windowRect.left, targetTop,
                              targetWindowWidth, targetWindowHeight,
                              SWP_NOZORDER | SWP_NOACTIVATE))
            {
                Wh_Log(L"MODE[%llu] CUSTOM_LAYOUT resize-failed host=%p "
                       L"targetClientWidth=%d targetClientHeight=%d "
                       L"targetWindowWidth=%d targetWindowHeight=%d "
                       L"error=%lu",
                       transitionId, reinterpret_cast<void *>(hostWindow),
                       targetClientWidth, targetClientHeight,
                       targetWindowWidth, targetWindowHeight, GetLastError());
                FailHostTransferViewport(hostWindow, L"host-resize");
                return false;
            }
        }

        if (IsHostInSpecialOperationState(hostWindow) || IsIconic(hostWindow))
            return false;
        RECT windowAfter{};
        RECT clientAfter{};
        if (!GetWindowRect(hostWindow, &windowAfter) ||
            !GetClientRect(hostWindow, &clientAfter))
        {
            return false;
        }
        int actualWindowWidth = windowAfter.right - windowAfter.left;
        int actualWindowHeight = windowAfter.bottom - windowAfter.top;
        int actualClientWidth = clientAfter.right - clientAfter.left;
        int actualClientHeight = clientAfter.bottom - clientAfter.top;
        bool sizeVerified = actualWindowWidth == targetWindowWidth &&
                            actualWindowHeight == targetWindowHeight &&
                            actualClientWidth == targetClientWidth &&
                            actualClientHeight == targetClientHeight &&
                            windowAfter.top == targetTop;

        if (!sizeVerified)
        {
            target.verificationId = ++g_geometryVerificationSequence;
            Wh_Log(L"MODE[%llu] CUSTOM_LAYOUT resize-verification-pending "
                   L"host=%p targetClient=%dx%d actualClient=%dx%d "
                   L"targetWindow=%dx%d actualWindow=%dx%d",
                   transitionId, reinterpret_cast<void *>(hostWindow),
                   targetClientWidth, targetClientHeight,
                   actualClientWidth, actualClientHeight,
                   targetWindowWidth, targetWindowHeight,
                   actualWindowWidth, actualWindowHeight);
            {
                std::lock_guard<std::mutex> lock(g_hostScrollMutex);
                auto it = std::find_if(g_hostScrollStates.begin(), g_hostScrollStates.end(),
                                       [hostWindow](HostScrollState const &state)
                                       { return state.hostWindow == hostWindow; });
                if (it == g_hostScrollStates.end())
                {
                    HostScrollState state{};
                    state.hostWindow = hostWindow;
                    g_hostScrollStates.push_back(state);
                    it = g_hostScrollStates.end() - 1;
                }
                it->geometryTarget = target;
                it->geometryPending = true;
            }
            // Native messages queued by SetWindowPos run first. The existing
            // host layout message then verifies once, without another resize.
            if (!g_positionCirclesMessage ||
                !PostMessageW(hostWindow, g_positionCirclesMessage,
                              static_cast<WPARAM>(target.verificationId), 0))
                FailHostTransferViewport(hostWindow, L"host-size-verification-post");
            return false;
        }
        return UpdateHostTransferViewport(hostWindow);
    }

    bool ApplyDisplayMode(COperationStatusTile *owner,
                          bool applyFinalHostGeometry,
                          unsigned long long transitionId)
    {
        TransferSummaryState state{};
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &candidate)
                { return candidate.owner == owner; });
            if (it == g_transferSummaries.end() || !it->displayModeKnown ||
                !it->tile || !it->operationTileRoot)
            {
                return false;
            }
            state = *it;
        }

        HWND hostWindow = nullptr;
        if (!GetUniqueRegisteredCircleHost(state.tile, &hostWindow) ||
            !hostWindow || !IsWindow(hostWindow) ||
            GetWindowThreadProcessId(hostWindow, nullptr) !=
                GetCurrentThreadId())
        {
            Wh_Log(L"MODE[%llu] CUSTOM_LAYOUT owner=%p result=skipped "
                   L"reason=invalid-tile-host",
                   transitionId, reinterpret_cast<void *>(owner));
            return false;
        }

        if (IsHostInSpecialOperationState(hostWindow))
        {
            HideCustomPresentationForHost(hostWindow);
            return false;
        }

        if (!applyFinalHostGeometry)
        {
            // Native mode changes are not yet settled. In particular, do not
            // initialize a scrollbar from the single tile's old native size.
            ScheduleProgressCirclePosition(hostWindow, L"display-mode");
            return false;
        }

        bool geometryApplied =
            ResizeOperationStatusWindowForMode(
                hostWindow, state.expanded, transitionId);

        if (!geometryApplied || !UpdateHostTransferViewport(hostWindow))
            return false;

        // Suppress duplicate native visuals only after geometry is verified.
        // Their live elements/actions remain intact for native fallback.
        if (IsSingleNormalProgressTileForHost(state.tile, hostWindow))
            SetNativeDuplicatePresentation(state, true);

        PositionInfoPanel(state.tile);
        PositionFooterOverlay(state.tile);
        ScheduleProgressCirclePosition(hostWindow, L"display-mode");

        HWND infoWindow = GetInfoPanelWindowForTile(state.tile);
        HWND circleWindow = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto circleIt = std::find_if(
                g_circles.begin(), g_circles.end(),
                [&state](CircleState const &candidate)
                { return candidate.tile == state.tile; });
            if (circleIt != g_circles.end())
            {
                circleWindow = circleIt->circleWindow;
            }
        }

        if (infoWindow && IsWindow(infoWindow))
        {
            InvalidateRect(infoWindow, nullptr, FALSE);
        }
        if (circleWindow && IsWindow(circleWindow))
        {
            InvalidateRect(circleWindow, nullptr, FALSE);
        }
        HWND footerWindow = GetFooterOverlayWindow(hostWindow);
        if (footerWindow && IsWindow(footerWindow))
        {
            InvalidateRect(footerWindow, nullptr, FALSE);
        }

        bool infoVisible = infoWindow && IsWindow(infoWindow) &&
                           IsWindowVisible(infoWindow);
        return geometryApplied && infoVisible;
    }

    PCWSTR InitialProgressFailure(TransferSummaryState const &state, bool deleteLike,
                                  HWND progress)
    {
        // Delete and recycle can initially have no progress HWND. A supplied
        // control must always be a real determinate bar on this UI thread.
        if (!progress && !deleteLike)
            return L"progress-hwnd-missing";
        if (progress && !NativeProgressHost(progress))
            return L"invalid-progress-host";
        if (progress && (GetWindowLongPtrW(progress, GWL_STYLE) & PBS_MARQUEE))
            return L"indeterminate-progress";
        if (!deleteLike)
        {
            for (PCWSTR id : {L"eltPauseButton", L"eltCancelButton"})
            {
                auto *action = FindSkinElement(state.operationTileRoot, nullptr, id, false);
                if (!action || !Element_GetVisible_Original(action))
                    return id;
            }
        }
        return nullptr;
    }

    void InitializeRegisteredDisplayMode(COperationStatusTile *owner)
    {
        TransferSummaryState state{};
        if (!CopyRegisteredTransferState(owner, &state) || !state.tile ||
            !state.operationTileRoot)
        {
            return;
        }

        NormalProgressLayoutElements elements{};
        DiscoverNormalProgressLayout(state, &elements);
        bool deleteLike = state.deleteLikeKnown && state.deleteLike;

        if (CheckProgressLayout(elements, deleteLike).element)
        {
            return;
        }

        bool detailsVisible =
            elements.details &&
            Element_GetVisible_Original(elements.details);
        bool progressBarVisible =
            elements.progressBar &&
            Element_GetVisible_Original(elements.progressBar);
        bool chartVisible =
            (elements.chartArea &&
             Element_GetVisible_Original(elements.chartArea)) ||
            (elements.rateChart &&
             Element_GetVisible_Original(elements.rateChart));

        bool nativeCompact = false;
        bool nativeExpanded = false;

        if (deleteLike)
        {
            // Before custom visibility is applied, the native details/chart
            // state is the most stable expanded-mode signal for delete/recycle.
            nativeExpanded = detailsVisible || chartVisible;
            nativeCompact = !nativeExpanded;
        }
        else
        {
            // Proven copy/move signature from 0.10.81.
            nativeCompact = !detailsVisible && progressBarVisible;
            nativeExpanded = detailsVisible && !progressBarVisible;
        }

        if (!nativeCompact && !nativeExpanded)
        {
            return;
        }

        HWND nativeProgressWindow =
            OperationTileElement_GetProgressHWND_Original(state.tile);
        PCWSTR failure = InitialProgressFailure(state, deleteLike, nativeProgressWindow);
        NativeProgressSnapshot initialProgress{};
        if (!failure)
        {
            initialProgress = ReadNativeProgress(nativeProgressWindow, 0);
            if (nativeProgressWindow && !initialProgress.rangeValid)
                failure = L"progress-range-invalid";
        }
        // Native controls can be populated late. Report at most the first
        // admission failure per tile, then retry on existing callbacks only.
        if (failure)
        {
            if (!state.initialWaitLogged)
            {
                bool log = false;
                {
                    std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
                    for (auto &entry : g_transferSummaries)
                    {
                        if (entry.owner == owner && entry.tile == state.tile &&
                            !entry.initialWaitLogged)
                        {
                            log = entry.initialWaitLogged = true;
                            break;
                        }
                    }
                }
                if (log)
                    Wh_Log(L"INITIAL_MODE waiting tid=%lu missing-hidden-or-invalid=%s",
                           GetCurrentThreadId(), failure);
            }
            return;
        }

        bool expanded = nativeExpanded;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &candidate)
                { return candidate.owner == owner; });
            if (it == g_transferSummaries.end() || it->tile != state.tile ||
                it->operationTileRoot != state.operationTileRoot ||
                g_unloading.load(std::memory_order_acquire))
            {
                return;
            }
            it->displayModeKnown = true;
            it->expanded = expanded;
        }

        if (!EnsureProgressCircle(state.tile, 0, initialProgress))
        {
            // Keep the native presentation authoritative and allow a
            // later native update to retry activation.
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &candidate)
                { return candidate.owner == owner; });
            if (it != g_transferSummaries.end() &&
                it->tile == state.tile)
            {
                it->displayModeKnown = false;
            }
            return;
        }

        HWND hostWindow = GetRegisteredCircleHost(state.tile);
        if (hostWindow && GetRegisteredTileCountForHost(hostWindow) > 1)
        {
            MarkHostForMeasuredMultiRate(hostWindow);
        }
        if (hostWindow)
        {
            RefreshHostPresentationState(hostWindow);
        }

        unsigned long long transitionId = ++g_displayTransitionSequence;
        ApplyDisplayMode(owner, false, transitionId);
        ScheduleDeferredDisplaySnapshot(owner, transitionId, expanded);
    }

    void RecordDisplayMode(COperationStatusTile *owner,
                           bool expanded,
                           unsigned long long transitionId)
    {
        OperationTileElement *sourceTile = nullptr;

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(),
                g_transferSummaries.end(),
                [owner](TransferSummaryState const &state)
                { return state.owner == owner; });

            if (it == g_transferSummaries.end() ||
                !it->tile ||
                !it->operationTileRoot)
            {
                return;
            }

            sourceTile = it->tile;
        }

        HWND hostWindow =
            GetRegisteredCircleHost(sourceTile);

        std::vector<OperationTileElement *> hostTiles;

        if (hostWindow)
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);

            for (CircleState const &circle : g_circles)
            {
                if (circle.hostWindow == hostWindow &&
                    circle.tile)
                {
                    hostTiles.push_back(circle.tile);
                }
            }
        }

        std::vector<COperationStatusTile *> ownersToApply;

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);

            for (TransferSummaryState &state :
                 g_transferSummaries)
            {
                bool sameHost =
                    !hostTiles.empty() &&
                    std::find(
                        hostTiles.begin(),
                        hostTiles.end(),
                        state.tile) != hostTiles.end();

                // If host lookup unexpectedly failed, preserve the
                // previous single-owner behavior instead of changing
                // unrelated transfer state.
                bool sourceOwnerFallback =
                    hostTiles.empty() &&
                    state.owner == owner;

                if ((!sameHost && !sourceOwnerFallback) ||
                    !state.owner ||
                    !state.tile ||
                    !state.operationTileRoot)
                {
                    continue;
                }

                state.displayModeKnown = true;
                state.expanded = expanded;
                ownersToApply.push_back(state.owner);
            }
        }

        // Re-layout every custom tile in this host. Do this outside
        // the state locks because ApplyDisplayMode performs window
        // and DirectUI work.
        for (COperationStatusTile *affectedOwner : ownersToApply)
        {
            ApplyDisplayMode(
                affectedOwner,
                false,
                transitionId);
        }
    }
    void RecordTransferBytes(COperationStatusTile *owner,
                             unsigned long long completedItems,
                             unsigned long long totalItems,
                             unsigned long long completedBytes,
                             unsigned long long totalBytes)
    {
        OperationTileElement *tile = nullptr;
        ULONGLONG now = GetTickCount64();

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [owner](TransferSummaryState const &state)
                { return state.owner == owner; });
            if (it == g_transferSummaries.end())
            {
                return;
            }

            if (g_showCurrentFileProgressBar &&
                EnsureSharedProgressBridge())
            {
                ULONGLONG readNow = GetTickCount64();
                bool foundSharedCurrentFile = false;
                bool ambiguousSharedCurrentFile = false;
                unsigned long long bestItemDistance = ~0ULL;
                unsigned long long bestByteDistance = ~0ULL;
                unsigned long long bestFileSize = 0;
                unsigned long long bestFileStartBytes = 0;

                for (int sharedIndex = 0;
                     sharedIndex < kSharedProgressSlotCount;
                     ++sharedIndex)
                {
                    auto &shared =
                        g_sharedProgressTable->slots[sharedIndex];

                    LONG sequenceBefore = shared.sequence;

                    if ((sequenceBefore & 1) != 0)
                    {
                        continue;
                    }

                    MemoryBarrier();

                    unsigned long long sharedCompletedItems =
                        shared.completedItems;
                    unsigned long long sharedTotalItems =
                        shared.totalItems;
                    unsigned long long sharedCompletedBytes =
                        shared.completedBytes;
                    unsigned long long sharedTotalBytes =
                        shared.totalBytes;
                    unsigned long long sharedFileSize =
                        shared.currentFileSize;
                    unsigned long long sharedFileStartBytes =
                        shared.currentFileStartBytes;
                    BOOL sharedFileValid = shared.currentFileValid;
                    ULONGLONG sharedTick = shared.updateTick;

                    MemoryBarrier();

                    LONG sequenceAfter = shared.sequence;

                    if (sequenceBefore != sequenceAfter ||
                        (sequenceAfter & 1) != 0)
                    {
                        continue;
                    }

                    if (!sharedFileValid ||
                        sharedFileSize == 0 ||
                        sharedTotalItems != totalItems ||
                        sharedTotalBytes != totalBytes ||
                        readNow < sharedTick ||
                        readNow - sharedTick >
                            kSharedProgressFreshnessMs)
                    {
                        continue;
                    }

                    unsigned long long itemDistance =
                        sharedCompletedItems >= completedItems
                            ? sharedCompletedItems - completedItems
                            : completedItems - sharedCompletedItems;

                    unsigned long long byteDistance =
                        sharedCompletedBytes >= completedBytes
                            ? sharedCompletedBytes - completedBytes
                            : completedBytes - sharedCompletedBytes;

                    bool betterCandidate =
                        !foundSharedCurrentFile ||
                        itemDistance < bestItemDistance ||
                        (itemDistance == bestItemDistance &&
                         byteDistance < bestByteDistance);

                    bool equalCandidate =
                        foundSharedCurrentFile &&
                        itemDistance == bestItemDistance &&
                        byteDistance == bestByteDistance;

                    if (betterCandidate)
                    {
                        foundSharedCurrentFile = true;
                        ambiguousSharedCurrentFile = false;
                        bestItemDistance = itemDistance;
                        bestByteDistance = byteDistance;
                        bestFileSize = sharedFileSize;
                        bestFileStartBytes =
                            sharedFileStartBytes;
                    }
                    else if (equalCandidate &&
                             (sharedFileSize != bestFileSize ||
                              sharedFileStartBytes != bestFileStartBytes))
                    {
                        ambiguousSharedCurrentFile = true;
                    }
                }

                if (foundSharedCurrentFile &&
                    !ambiguousSharedCurrentFile)
                {
                    it->currentFileSize = bestFileSize;
                    it->currentFileStartBytes =
                        bestFileStartBytes;
                    it->currentFileProgressValid = true;

                    unsigned long long copied = 0;

                    if (completedBytes >=
                        it->currentFileStartBytes)
                    {
                        copied =
                            completedBytes -
                            it->currentFileStartBytes;
                    }

                    copied = std::min(
                        copied,
                        it->currentFileSize);

                    it->currentFileCompletedBytes = copied;

                    long double currentRawPercent =
                        static_cast<long double>(copied) *
                        100.0L /
                        static_cast<long double>(
                            it->currentFileSize);

                    it->currentFilePercent =
                        static_cast<int>(
                            std::clamp<long double>(
                                currentRawPercent,
                                0.0L,
                                100.0L));
                }
                else
                {
                    it->currentFileProgressValid = false;
                }
            }
            else
            {
                it->currentFileProgressValid = false;
            }

            bool deleteLike = it->deleteLikeKnown && it->deleteLike;

            if (!it->measuredSampleInitialized)
            {
                it->measuredSampleInitialized = true;
                it->measuredSampleTick = now;
                it->measuredSampleCompletedBytes = completedBytes;
                it->measuredSampleCompletedItems = completedItems;
            }
            else
            {
                ULONGLONG elapsedMs = now - it->measuredSampleTick;
                bool countersMovedForward =
                    completedBytes >= it->measuredSampleCompletedBytes &&
                    completedItems >= it->measuredSampleCompletedItems;

                if (!countersMovedForward || elapsedMs > 10000)
                {
                    // New phase/restart or a very long idle period: reset the
                    // sample rather than dividing fresh work by stale idle time.
                    it->measuredSampleTick = now;
                    it->measuredSampleCompletedBytes = completedBytes;
                    it->measuredSampleCompletedItems = completedItems;
                }
                else if (elapsedMs >= 100)
                {
                    unsigned long long deltaItems =
                        completedItems -
                        it->measuredSampleCompletedItems;
                    unsigned long long deltaBytes =
                        completedBytes -
                        it->measuredSampleCompletedBytes;

                    double presentationDelta =
                        deleteLike
                            ? static_cast<double>(deltaItems)
                            : static_cast<double>(deltaBytes);

                    if (!deleteLike && presentationDelta <= 0.0 &&
                        it->resumedFromSpecialState &&
                        deltaItems > 0 && totalItems > 0 &&
                        totalBytes > 0)
                    {
                        // Conflict-resume fallback: preserve Copy/Move's
                        // bytes/sec presentation by converting item progress
                        // through the operation's average bytes per item.
                        presentationDelta =
                            static_cast<double>(deltaItems) *
                            (static_cast<double>(totalBytes) /
                             static_cast<double>(totalItems));
                    }

                    if (presentationDelta > 0.0)
                    {
                        double instantaneousRate =
                            presentationDelta * 1000.0 /
                            static_cast<double>(elapsedMs);

                        if (std::isfinite(instantaneousRate) &&
                            instantaneousRate > 0.0)
                        {
                            // Light smoothing keeps the display readable while
                            // still becoming available within the first useful
                            // progress callbacks.
                            if (it->measuredDisplayRateValid)
                            {
                                it->measuredDisplayRate =
                                    it->measuredDisplayRate * 0.65 +
                                    instantaneousRate * 0.35;
                            }
                            else
                            {
                                it->measuredDisplayRate = instantaneousRate;
                                it->measuredDisplayRateValid = true;
                            }

                            if (it->preferMeasuredRate ||
                                !it->nativeDisplayRateValid)
                            {
                                it->nativeRateHistory.push_back(
                                    it->measuredDisplayRate);
                                if (it->nativeRateHistory.size() >
                                    kInfoPanelRateHistorySamples)
                                {
                                    it->nativeRateHistory.erase(
                                        it->nativeRateHistory.begin(),
                                        it->nativeRateHistory.begin() +
                                            (it->nativeRateHistory.size() -
                                             kInfoPanelRateHistorySamples));
                                }
                            }
                        }
                    }

                    it->measuredSampleTick = now;
                    it->measuredSampleCompletedBytes = completedBytes;
                    it->measuredSampleCompletedItems = completedItems;
                }
            }

            it->completedItems = completedItems;
            it->totalItems = totalItems;
            it->itemsValid = true;
            it->completedBytes = completedBytes;
            it->totalBytes = totalBytes;
            it->bytesValid = true;

            tile = it->tile;
        }

        ApplyTransferSummary(owner);
        if (tile)
        {
            InvalidateInfoPanelForTile(tile);
        }
    }

    void RecordNativeSummary(COperationStatusTile *owner, PCWSTR summary)
    {
        (void)summary;
        ApplyTransferSummary(owner);
    }

    void RefreshTransferSummaryForTile(OperationTileElement *tile)
    {
        COperationStatusTile *owner = nullptr;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it != g_transferSummaries.end())
            {
                owner = it->owner;
            }
        }

        if (!owner)
        {
            return;
        }

        ApplyTransferSummary(owner);

        // Some operations, notably Empty Recycle Bin, register their tile
        // before Explorer has populated the native description/visibility
        // state. Retry classification and initial display-mode discovery on
        // later native progress updates instead of permanently giving up on
        // the first all-hidden transitional frame.
        TransferSummaryState state{};
        if (!CopyRegisteredTransferState(owner, &state) ||
            !state.tile ||
            !state.operationTileRoot)
        {
            return;
        }

        RefreshDeleteLikeOperationKind(owner, state);

        TransferSummaryState refreshedState{};
        if (CopyRegisteredTransferState(owner, &refreshedState) &&
            !refreshedState.displayModeKnown)
        {
            InitializeRegisteredDisplayMode(owner);
        }
    }

    NativeProgressSnapshot ReadNativeProgress(HWND progressWindow,
                                              int fallbackPercent)
    {
        NativeProgressSnapshot snapshot{};
        snapshot.percent = std::clamp(fallbackPercent, 0, 100);
        if (!IsLocalProgressControl(progressWindow) ||
            (GetWindowLongPtrW(progressWindow, GWL_STYLE) & PBS_MARQUEE))
        {
            return snapshot;
        }

        snapshot.position = static_cast<int>(SendMessageW(
            progressWindow, PBM_GETPOS, 0, 0));
        PBRANGE range{};
        SendMessageW(progressWindow, PBM_GETRANGE, FALSE,
                     reinterpret_cast<LPARAM>(&range));
        snapshot.rangeLow = range.iLow;
        snapshot.rangeHigh = range.iHigh;
        snapshot.rangeValid = snapshot.rangeHigh > snapshot.rangeLow;
        if (snapshot.rangeValid)
        {
            long long numerator =
                (static_cast<long long>(snapshot.position) -
                 snapshot.rangeLow) *
                100;
            long long denominator =
                static_cast<long long>(snapshot.rangeHigh) -
                snapshot.rangeLow;
            snapshot.percent = static_cast<int>(std::clamp(
                numerator / denominator, 0LL, 100LL));
        }
        return snapshot;
    }

    bool EnsureProgressCircle(OperationTileElement *tile,
                              unsigned long long eventId,
                              NativeProgressSnapshot const &progress)
    {
        if (g_unloading.load(std::memory_order_acquire) ||
            !tile || !g_circleClassAtom || !g_infoPanelClassAtom)
        {
            return false;
        }

        if (g_unloading.load(std::memory_order_acquire))
        {
            return false;
        }

        HWND progressWindow =
            OperationTileElement_GetProgressHWND_Original(tile);
        HWND hostWindow =
            GetOperationStatusWindowForTile(progressWindow, eventId);
        if (!hostWindow)
        {
            return false;
        }

        bool circleExists = false;
        bool repaintNeeded = false;
        bool progressSubclassNeeded = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it != g_circles.end())
            {
                if (it->hostWindow != hostWindow)
                    return false;
                circleExists = true;
                bool percentageChanged =
                    it->progressPercent != progress.percent;
                it->progressPercent = progress.percent;
                it->progressRangeLow = progress.rangeLow;
                it->progressRangeHigh = progress.rangeHigh;
                it->progressRangeInitialized = true;
                it->progressRangeValid = progress.rangeValid;
                if (!it->progressWindow && progressWindow)
                {
                    progressSubclassNeeded = true;
                }
                if (!it->eventId)
                {
                    it->eventId = eventId;
                }
                repaintNeeded = percentageChanged;
            }
        }
        if (circleExists)
        {
            if (progressSubclassNeeded)
            {
                if (!InstallAndTrackProgressWindowSubclass(
                        tile, progressWindow) &&
                    eventId)
                {
                    Wh_Log(
                        L"eventId=%llu circle progress subclass install/track "
                        L"failed error=%lu",
                        eventId, GetLastError());
                }
            }
            if (repaintNeeded)
            {
                // Circle and body now share the same buffered presentation
                // HWND, so one invalidation updates the percentage, ring and
                // body coherently without sibling-window flicker.
                InvalidateInfoPanelForTile(tile);
            }
            return true;
        }

        // A custom presentation must never be activated until Explorer's
        // native compact/expanded state has been positively identified.
        // Existing circles may still be refreshed after activation.
        bool displayModeKnown = false;
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto transferIt = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            displayModeKnown =
                transferIt != g_transferSummaries.end() &&
                transferIt->displayModeKnown;
        }

        if (!displayModeKnown)
        {
            return false;
        }

        HWND circleWindow = CreateWindowExW(
            WS_EX_NOACTIVATE | WS_EX_TRANSPARENT | WS_EX_NOPARENTNOTIFY,
            kCircleWindowClass, nullptr, WS_CHILD | WS_CLIPSIBLINGS, 0, 0, 1, 1,
            hostWindow, nullptr, g_circleClassInstance, nullptr);
        if (!circleWindow)
        {
            Wh_Log(L"eventId=%llu circle CreateWindowExW failed error=%lu",
                   eventId, GetLastError());
            return false;
        }

        HWND infoWindow = CreateWindowExW(
            WS_EX_NOACTIVATE | WS_EX_NOPARENTNOTIFY,
            kInfoPanelWindowClass, nullptr, WS_CHILD | WS_CLIPSIBLINGS,
            0, 0, 1, 1, hostWindow, nullptr, g_circleClassInstance, nullptr);
        if (!infoWindow)
        {
            Wh_Log(L"eventId=%llu info-panel CreateWindowExW failed error=%lu",
                   eventId, GetLastError());
            CircleState cleanupState{
                tile, circleWindow, nullptr, nullptr, hostWindow,
                progress.percent, progress.rangeLow, progress.rangeHigh,
                true, progress.rangeValid,
                false, false,
                eventId, 0, 0, 0, 0, false};
            if (!CleanupCircleStateResources(&cleanupState, true))
            {
                RetainCleanupOnlyCircleState(
                    cleanupState, L"information-panel-creation-failure");
            }
            return false;
        }

        CircleState newState{
            tile, circleWindow, infoWindow, nullptr, hostWindow,
            progress.percent, progress.rangeLow, progress.rangeHigh,
            true, progress.rangeValid,
            false, false,
            eventId, 0, 0, 0, 0, false};

        if (!EnsureHostSubclass(hostWindow, eventId))
        {
            // The progress subclass is installed only after the required host
            // subclass succeeds, so this HWND has no callback to remove.
            newState.progressWindow = nullptr;
            if (!CleanupCircleStateResources(&newState, true))
            {
                RetainCleanupOnlyCircleState(
                    newState, L"host-subclass-installation-failure");
            }
            return false;
        }

        if (progressWindow)
        {
            if (SetWindowSubclass(
                    progressWindow, NativeProgressWindowSubclassProc,
                    kProgressWindowSubclassId, 0))
            {
                newState.progressWindow = progressWindow;
            }
            else
            {
                Wh_Log(L"eventId=%llu circle SetWindowSubclass progress failed "
                       L"error=%lu",
                       eventId, GetLastError());
            }
        }

        bool shuttingDown = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            shuttingDown = g_unloading.load(std::memory_order_acquire);
            if (!shuttingDown)
            {
                g_circles.push_back(newState);
            }
        }

        if (shuttingDown)
        {
            if (!CleanupCircleStateResources(&newState, true))
            {
                RetainCleanupOnlyCircleState(
                    newState, L"activation-shutdown-race");
            }
            return false;
        }

        ScheduleProgressCirclePosition(hostWindow, L"tile-added");
        InvalidateRect(circleWindow, nullptr, FALSE);
        InvalidateRect(infoWindow, nullptr, FALSE);
        return true;
    }

    void UpdateProgressCircle(OperationTileElement *tile)
    {
        if (g_unloading.load(std::memory_order_acquire))
        {
            return;
        }

        ScopedPresentationActivation activationGuard;
        if (g_unloading.load(std::memory_order_acquire))
        {
            return;
        }

        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
            auto it = std::find_if(
                g_transferSummaries.begin(), g_transferSummaries.end(),
                [tile](TransferSummaryState const &state)
                { return state.tile == tile; });
            if (it == g_transferSummaries.end())
            {
                return;
            }
        }

        int fallbackPercent = 0;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it != g_circles.end())
            {
                fallbackPercent = it->progressPercent;
            }
        }

        HWND progressWindow =
            OperationTileElement_GetProgressHWND_Original(tile);
        NativeProgressSnapshot progress =
            ReadNativeProgress(progressWindow, fallbackPercent);

        EnsureProgressCircle(tile, 0, progress);
        RefreshTransferSummaryForTile(tile);
        InvalidateInfoPanelForTile(tile);
    }

    void DestroyProgressCircle(OperationTileElement *tile)
    {
        CircleState state{};
        bool found = false;
        {
            std::lock_guard<std::mutex> lock(g_circleMutex);
            auto it = std::find_if(
                g_circles.begin(), g_circles.end(),
                [tile](CircleState const &state)
                { return state.tile == tile; });
            if (it != g_circles.end())
            {
                state = *it;
                found = true;
            }
        }
        if (!found)
        {
            return;
        }

        if (!CleanupCircleStateResources(&state, true))
        {
            RetainCleanupOnlyCircleState(state, L"tile-destruction");
            return;
        }

        EraseCircleStateRecord(state);
        if (state.hostWindow && IsWindow(state.hostWindow))
        {
            if (GetRegisteredTileCountForHost(state.hostWindow) == 0)
            {
                DestroyHostTransferViewport(state.hostWindow);
                HWND footerWindow =
                    GetFooterOverlayWindow(state.hostWindow);
                if (footerWindow && IsWindow(footerWindow))
                {
                    DestroyWindowOnOwningThread(footerWindow,
                                                L"footer-overlay");
                }
            }
            else
            {
                // A multi-operation host can keep its old two-row height
                // after one tile disappears until Explorer performs another
                // native layout pass. Reapply our verified custom geometry
                // immediately from the remaining tile state.
                bool modeKnown = false;
                bool expanded = false;

                std::vector<OperationTileElement *> remainingTiles;
                {
                    std::lock_guard<std::mutex> lock(g_circleMutex);

                    for (CircleState const &remaining : g_circles)
                    {
                        if (remaining.hostWindow == state.hostWindow &&
                            remaining.tile)
                        {
                            remainingTiles.push_back(remaining.tile);
                        }
                    }
                }

                {
                    std::lock_guard<std::mutex> lock(
                        g_transferSummaryMutex);

                    for (TransferSummaryState const &summary :
                         g_transferSummaries)
                    {
                        if (!summary.tile ||
                            !summary.displayModeKnown)
                        {
                            continue;
                        }

                        if (std::find(
                                remainingTiles.begin(),
                                remainingTiles.end(),
                                summary.tile) ==
                            remainingTiles.end())
                        {
                            continue;
                        }

                        modeKnown = true;
                        expanded = expanded || summary.expanded;
                    }
                }

                if (modeKnown &&
                    GetWindowThreadProcessId(
                        state.hostWindow,
                        nullptr) == GetCurrentThreadId())
                {
                    ResizeOperationStatusWindowForMode(
                        state.hostWindow,
                        expanded,
                        0);
                }

                ScheduleProgressCirclePosition(
                    state.hostWindow,
                    L"tile-removed");

                InvalidateRect(
                    state.hostWindow,
                    nullptr,
                    FALSE);
            }
        }
    }

    void DestroyAllProgressCircles()
    {
        // Teardown is deliberately synchronous. Each host subclass receives
        // the registered teardown message on its owning UI thread and does
        // not acknowledge it until native visibility is restored, progress
        // subclasses are removed, custom children are destroyed, and the host
        // subclass itself is gone. Never time out into a DLL unload while a
        // callback into this module can still exist.
        std::vector<HWND> reportedHostFailures;
        auto reportHostFailure =
            [&reportedHostFailures](HWND hostWindow, PCWSTR reason)
        {
            if (std::find(reportedHostFailures.begin(),
                          reportedHostFailures.end(), hostWindow) !=
                reportedHostFailures.end())
            {
                return;
            }
            reportedHostFailures.push_back(hostWindow);
            Wh_Log(L"Presentation teardown blocked host=%p reason=%s",
                   reinterpret_cast<void *>(hostWindow), reason);
        };

        for (;;)
        {
            std::vector<HWND> hosts;
            {
                std::lock_guard<std::mutex> lock(g_circleMutex);
                hosts = g_subclassedHosts;
            }

            if (hosts.empty())
            {
                break;
            }

            bool madeProgress = false;
            for (HWND hostWindow : hosts)
            {
                if (!hostWindow || !IsWindow(hostWindow))
                {
                    if (RemoveDestroyedHostRecords(hostWindow))
                    {
                        madeProgress = true;
                    }
                    else
                    {
                        reportHostFailure(
                            hostWindow,
                            L"live child/progress state for destroyed host");
                    }
                    continue;
                }

                DWORD_PTR result = FALSE;
                if (SendMessageTimeoutW(
                        hostWindow, g_removeHostSubclassMessage, 0, 0,
                        SMTO_ABORTIFHUNG | SMTO_BLOCK, 1000, &result) &&
                    result == TRUE)
                {
                    madeProgress = true;
                }
                else
                {
                    reportHostFailure(hostWindow,
                                      L"owning thread did not acknowledge");
                }
            }

            if (!madeProgress)
            {
                // A retry is safer than allowing Windhawk to unload the DLL
                // with a live window procedure or subclass. The owning UI
                // thread remains the only thread that performs destruction.
                Sleep(10);
            }
        }

        for (;;)
        {
            CircleState state{};
            bool circlesRemain = false;
            {
                std::lock_guard<std::mutex> lock(g_circleMutex);
                circlesRemain = !g_circles.empty();
                if (!circlesRemain)
                {
                    g_hostPositionRequests.clear();
                }
                else
                {
                    state = g_circles.front();
                }
            }

            if (!circlesRemain)
            {
                break;
            }

            // Provisional activation and normal tile cleanup retain their
            // CircleState until every callback-bearing resource is verified
            // gone. Retry such cleanup on each HWND's owning thread.
            CircleState recordIdentity = state;
            if (CleanupCircleStateResources(&state, true))
            {
                EraseCircleStateRecord(recordIdentity);
            }
            else
            {
                RetainCleanupOnlyCircleState(
                    state, L"global-teardown-retry");
                Sleep(10);
            }
        }

        {
            std::lock_guard<std::mutex> lock(g_hostPresentationMutex);
            g_hostPresentationStates.clear();
        }
        {
            std::lock_guard<std::mutex> lock(g_hostNativeGeometryMutex);
            g_hostNativeGeometries.clear();
        }
    }

    bool InitializeProgressCircleUi()
    {
        Gdiplus::GdiplusStartupInput startupInput;
        if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &startupInput, nullptr) !=
            Gdiplus::Ok)
        {
            Wh_Log(L"Circle setup failed: GdiplusStartup failed");
            return false;
        }

        g_removeHostSubclassMessage = RegisterWindowMessageW(
            L"Windhawk.FileOperationStyler.RemoveHostSubclass.0.12.1");
        if (!g_removeHostSubclassMessage)
        {
            Wh_Log(L"Circle setup failed: RegisterWindowMessageW error=%lu",
                   GetLastError());
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            g_logDisplayStateMessage = 0;
            return false;
        }
        g_positionCirclesMessage = RegisterWindowMessageW(
            L"Windhawk.FileOperationStyler.PositionPresentations.0.12.1");
        if (!g_positionCirclesMessage)
        {
            Wh_Log(L"Circle setup failed: position RegisterWindowMessageW "
                   L"error=%lu",
                   GetLastError());
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            return false;
        }

        g_logDisplayStateMessage = RegisterWindowMessageW(
            L"Windhawk.FileOperationStyler.LogDisplayState.0.12.1");
        if (!g_logDisplayStateMessage)
        {
            Wh_Log(L"Diagnostic setup failed: display-state "
                   L"RegisterWindowMessageW error=%lu",
                   GetLastError());
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            return false;
        }

        HMODULE circleModule = nullptr;
        if (!GetModuleHandleExW(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                    GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<PCWSTR>(ProgressCircleWindowProc),
                &circleModule))
        {
            Wh_Log(L"Circle setup failed: GetModuleHandleExW error=%lu",
                   GetLastError());
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            g_logDisplayStateMessage = 0;
            return false;
        }
        g_circleClassInstance = circleModule;
        WNDCLASSEXW windowClass{};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_HREDRAW | CS_VREDRAW;
        windowClass.lpfnWndProc = ProgressCircleWindowProc;
        windowClass.hInstance = g_circleClassInstance;
        windowClass.lpszClassName = kCircleWindowClass;
        g_circleClassAtom = RegisterClassExW(&windowClass);
        if (!g_circleClassAtom)
        {
            Wh_Log(L"Circle setup failed: RegisterClassExW error=%lu",
                   GetLastError());
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            g_logDisplayStateMessage = 0;
            return false;
        }

        WNDCLASSEXW infoClass{};
        infoClass.cbSize = sizeof(infoClass);
        infoClass.style = CS_HREDRAW | CS_VREDRAW;
        infoClass.lpfnWndProc = InfoPanelWindowProc;
        infoClass.hInstance = g_circleClassInstance;
        infoClass.lpszClassName = kInfoPanelWindowClass;
        g_infoPanelClassAtom = RegisterClassExW(&infoClass);
        if (!g_infoPanelClassAtom)
        {
            Wh_Log(L"Info-panel setup failed: RegisterClassExW error=%lu",
                   GetLastError());
            UnregisterClassW(kCircleWindowClass, g_circleClassInstance);
            g_circleClassAtom = 0;
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            g_logDisplayStateMessage = 0;
            return false;
        }

        WNDCLASSEXW footerClass{};
        footerClass.cbSize = sizeof(footerClass);
        footerClass.style = CS_HREDRAW | CS_VREDRAW;
        footerClass.lpfnWndProc = FooterOverlayWindowProc;
        footerClass.hInstance = g_circleClassInstance;
        footerClass.lpszClassName = kFooterOverlayWindowClass;
        g_footerOverlayClassAtom = RegisterClassExW(&footerClass);
        if (!g_footerOverlayClassAtom)
        {
            Wh_Log(L"Footer-overlay setup failed: RegisterClassExW error=%lu",
                   GetLastError());
            UnregisterClassW(kInfoPanelWindowClass,
                             g_circleClassInstance);
            g_infoPanelClassAtom = 0;
            UnregisterClassW(kCircleWindowClass,
                             g_circleClassInstance);
            g_circleClassAtom = 0;
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
            g_removeHostSubclassMessage = 0;
            g_positionCirclesMessage = 0;
            g_logDisplayStateMessage = 0;
            return false;
        }

        if (g_settings.followAccent)
        {
            g_refreshAccentMessage = RegisterWindowMessageW(
                L"Windhawk.FileOperationStyler.RefreshAccent.1.6.0");
            if (!g_refreshAccentMessage)
                Wh_Log(L"Accent notification unavailable, retaining preset colors");
        }
        return true;
    }

    void ShutdownProgressCircleUi()
    {
        // Wh_ModBeforeUninit performs the owning-thread teardown while hooks
        // are still installed. This is an idempotent verification for init
        // failure and final resource shutdown paths.
        DestroyAllProgressCircles();

        if (g_footerOverlayClassAtom)
        {
            if (!UnregisterClassW(kFooterOverlayWindowClass,
                                  g_circleClassInstance))
            {
                Wh_Log(L"Footer-overlay cleanup: "
                       L"UnregisterClassW failed error=%lu",
                       GetLastError());
            }
            g_footerOverlayClassAtom = 0;
        }

        if (g_infoPanelClassAtom)
        {
            if (!UnregisterClassW(kInfoPanelWindowClass,
                                  g_circleClassInstance))
            {
                Wh_Log(L"Info-panel cleanup: UnregisterClassW failed error=%lu",
                       GetLastError());
            }
            g_infoPanelClassAtom = 0;
        }
        if (g_circleClassAtom)
        {
            if (!UnregisterClassW(kCircleWindowClass,
                                  g_circleClassInstance))
            {
                Wh_Log(L"Circle cleanup: UnregisterClassW failed error=%lu",
                       GetLastError());
            }
            g_circleClassAtom = 0;
        }
        if (g_gdiplusToken)
        {
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
        }
        g_removeHostSubclassMessage = 0;
        g_positionCirclesMessage = 0;
        g_logDisplayStateMessage = 0;
        g_refreshAccentMessage = 0;
        {
            std::lock_guard<std::mutex> lock(g_displayDiagnosticMutex);
            g_deferredDisplaySnapshots.clear();
        }
    }

    void __cdecl OperationTileElement_OnPropertyChanged_Hook(
        OperationTileElement *thisPtr,
        DirectUI::PropertyInfo const *property,
        int propertyIndex,
        DirectUI::Value *oldValue,
        DirectUI::Value *newValue)
    {
        bool isProgressPosition =
            property &&
            property == OperationTileElement_ProgressPositionProp_Original();

        OperationTileElement_OnPropertyChanged_Original(
            thisPtr, property, propertyIndex, oldValue, newValue);

        if (g_unloading.load(std::memory_order_acquire) ||
            !isProgressPosition)
        {
            return;
        }

        HWND progressWindow =
            OperationTileElement_GetProgressHWND_Original(thisPtr);
        if (!progressWindow)
        {
            return;
        }

        UpdateProgressCircle(thisPtr);
    }

    void RetryPendingInitialDisplayMode(COperationStatusTile *owner)
    {
        if (!owner ||
            g_unloading.load(std::memory_order_acquire))
        {
            return;
        }

        TransferSummaryState state{};
        if (!CopyRegisteredTransferState(owner, &state) ||
            !state.tile ||
            !state.operationTileRoot ||
            state.displayModeKnown)
        {
            return;
        }

        // A late native callback can create the first custom windows too.
        // Cover that path with the same unload barrier as tile creation.
        ScopedPresentationActivation activationGuard;
        if (g_unloading.load(std::memory_order_acquire))
            return;

        // Empty Recycle Bin can create/register the tile while its native
        // description and visibility state are still empty. Native tile
        // updates arrive later, so retry classification and initialization
        // only while the initial display mode is still unresolved.
        RefreshDeleteLikeOperationKind(owner, state);

        TransferSummaryState refreshedState{};
        if (CopyRegisteredTransferState(owner, &refreshedState) &&
            !refreshedState.displayModeKnown)
        {
            InitializeRegisteredDisplayMode(owner);
        }
    }

    HRESULT __cdecl COperationStatusTile_UpdateRemainingItemsAndSize_Hook(
        COperationStatusTile *thisPtr,
        unsigned long long completedItems,
        unsigned long long totalItems,
        unsigned long long completedBytes,
        unsigned long long totalBytes)
    {
        COperationStatusTile *previousRateOwnerHint =
            g_nativeRateOwnerHint;
        g_nativeRateOwnerHint = thisPtr;
        HRESULT result =
            COperationStatusTile_UpdateRemainingItemsAndSize_Original(
                thisPtr, completedItems, totalItems, completedBytes,
                totalBytes);
        g_nativeRateOwnerHint = previousRateOwnerHint;
        if (!g_unloading.load(std::memory_order_acquire) &&
            SUCCEEDED(result))
        {
            RecordTransferBytes(thisPtr, completedItems, totalItems,
                                completedBytes, totalBytes);
            RetryPendingInitialDisplayMode(thisPtr);
        }
        return result;
    }

    HRESULT __cdecl COperationDataProvider_WriteCurrentItem_Hook(
        COperationDataProvider *thisPtr,
        IShellItem *currentItem)
    {
        bool trackCurrentFile = g_showCurrentFileProgressBar;

        if (trackCurrentFile && currentItem)
        {
            currentItem->AddRef();
        }

        HRESULT result =
            COperationDataProvider_WriteCurrentItem_Original(
                thisPtr, currentItem);

        if (trackCurrentFile &&
            !g_unloading.load(std::memory_order_acquire))
        {
            PWSTR filePath = nullptr;

            HRESULT pathHr = currentItem
                                 ? currentItem->GetDisplayName(
                                       SIGDN_FILESYSPATH, &filePath)
                                 : E_POINTER;

            unsigned long long fileSize = 0;
            BOOL fileExists = FALSE;

            if (SUCCEEDED(pathHr) && filePath)
            {
                WIN32_FILE_ATTRIBUTE_DATA data{};
                fileExists = GetFileAttributesExW(
                    filePath, GetFileExInfoStandard, &data);

                if (fileExists &&
                    !(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                {
                    fileSize =
                        (static_cast<unsigned long long>(
                             data.nFileSizeHigh)
                         << 32) |
                        static_cast<unsigned long long>(
                            data.nFileSizeLow);
                }
            }

            {
                std::lock_guard<std::mutex> lock(g_transferSummaryMutex);

                auto binding = std::find_if(
                    g_operationDataBindings.begin(),
                    g_operationDataBindings.end(),
                    [thisPtr](OperationDataBinding const &entry)
                    { return entry.writer == thisPtr; });

                if (binding == g_operationDataBindings.end())
                {
                    OperationDataBinding entry{};
                    entry.writer = thisPtr;
                    g_operationDataBindings.push_back(entry);
                    binding = std::prev(g_operationDataBindings.end());
                }

                unsigned long long baseline = 0;

                if (binding->currentFileValid)
                {
                    // Sequential normal copy/move: the next file begins
                    // exactly where the previous file ended. This avoids
                    // losing the first chunk when WriteCurrentItem arrives
                    // slightly after aggregate byte progress has advanced.
                    baseline =
                        binding->currentFileStartBytes +
                        binding->currentFileSize;
                }
                else if (binding->latestProgressValid)
                {
                    baseline = binding->latestCompletedBytes;
                }

                binding->currentFileStartBytes = baseline;
                binding->currentFileSize = fileSize;
                binding->currentFileValid = fileSize > 0;
                PublishSharedProgress(*binding);
            }

            if (filePath)
            {
                FreeShellMemory(filePath);
            }
        }

        if (trackCurrentFile && currentItem)
        {
            currentItem->Release();
        }

        return result;
    }

    HRESULT __cdecl COperationDataProvider_WriteProgressValues_Hook(
        COperationDataProvider *thisPtr,
        unsigned long long value0,
        unsigned long long value1,
        unsigned long long value2,
        unsigned long long value3,
        unsigned long long value4,
        unsigned long long value5)
    {
        if (g_showCurrentFileProgressBar)
        {
            std::lock_guard<std::mutex> lock(g_transferSummaryMutex);

            auto binding = std::find_if(
                g_operationDataBindings.begin(),
                g_operationDataBindings.end(),
                [thisPtr](OperationDataBinding const &entry)
                { return entry.writer == thisPtr; });

            if (binding == g_operationDataBindings.end())
            {
                OperationDataBinding entry{};
                entry.writer = thisPtr;
                g_operationDataBindings.push_back(entry);
                binding = std::prev(g_operationDataBindings.end());
            }

            binding->latestCompletedItems = value2;
            binding->latestTotalItems = value3;
            binding->latestCompletedBytes = value4;
            binding->latestTotalBytes = value5;
            binding->latestProgressValid = true;
            PublishSharedProgress(*binding);
        }

        return COperationDataProvider_WriteProgressValues_Original(
            thisPtr,
            value0, value1, value2,
            value3, value4, value5);
    }

    void __cdecl COperationStatusTile_RefreshDisplayProgress_Hook(
        COperationStatusTile *thisPtr,
        unsigned long long value0,
        unsigned long long value1)
    {

        COperationStatusTile_RefreshDisplayProgress_Original(
            thisPtr, value0, value1);

        RetryPendingInitialDisplayMode(thisPtr);
    }

    HRESULT __cdecl COperationStatusTile_UpdateSummary_Hook(
        COperationStatusTile *thisPtr,
        PCWSTR summary)
    {
        HRESULT result = COperationStatusTile_UpdateSummary_Original(
            thisPtr, summary);
        if (!g_unloading.load(std::memory_order_acquire) &&
            SUCCEEDED(result))
        {
            RecordNativeSummary(thisPtr, summary);
            RetryPendingInitialDisplayMode(thisPtr);
        }
        return result;
    }

    double __cdecl COperationStatusTileRateCalculator_CalculateRate_Hook(
        COperationStatusTileRateCalculator *thisPtr,
        unsigned long long value1,
        unsigned long long value2,
        unsigned long long value3,
        unsigned long long value4,
        unsigned long long value5,
        unsigned long long value6,
        unsigned long long value7,
        double *secondaryRate)
    {
        double result = COperationStatusTileRateCalculator_CalculateRate_Original(
            thisPtr, value1, value2, value3, value4, value5, value6,
            value7, secondaryRate);
        if (!g_unloading.load(std::memory_order_acquire) &&
            std::isfinite(result) && result >= 0.0 &&
            result <= static_cast<double>(
                          std::numeric_limits<LONGLONG>::max()))
        {
            if (!g_nativeRateOwnerHint ||
                !RecordNativeDisplayRateForOwner(
                    g_nativeRateOwnerHint, result))
            {
                RecordNativeDisplayRateForCurrentThread(result);
            }
        }
        return result;
    }

    HRESULT __cdecl COperationStatusTile_SetTileDisplayMode_Hook(
        COperationStatusTile *thisPtr,
        bool expanded)
    {
        if (g_unloading.load(std::memory_order_acquire))
        {
            return COperationStatusTile_SetTileDisplayMode_Original(
                thisPtr, expanded);
        }

        unsigned long long transitionId = ++g_displayTransitionSequence;

        COperationStatusTile *canonicalOwner = nullptr;
        bool ownerResolved = ResolveDisplayModeOwner(
            thisPtr, transitionId, &canonicalOwner);

        TransferSummaryState preNativeState{};
        bool releasedNativeVisibilityForModeChange =
            ownerResolved && canonicalOwner &&
            CopyRegisteredTransferState(
                canonicalOwner, &preNativeState);

        if (releasedNativeVisibilityForModeChange)
        {
            // Give Explorer back exactly the elements we suppressed
            // before asking it to establish the new compact/expanded
            // visibility state.
            SetNativeDuplicatePresentation(
                preNativeState, false);
            Wh_Log(L"MODE[%llu] before expanded=%d %s", transitionId, expanded,
                   DescribeDisplayState(preNativeState).c_str());
        }

        HRESULT result = COperationStatusTile_SetTileDisplayMode_Original(
            thisPtr, expanded);

        COperationStatusTile *postNativeOwner = nullptr;
        bool ownerStillResolved =
            ownerResolved &&
            ResolveDisplayModeOwner(thisPtr, transitionId,
                                    &postNativeOwner) &&
            postNativeOwner == canonicalOwner;

        if (SUCCEEDED(result) && ownerStillResolved)
        {
            Wh_Log(L"MODE[%llu] after expanded=%d %s", transitionId, expanded,
                   DescribeDisplayState(preNativeState).c_str());
            RecordDisplayMode(canonicalOwner, expanded, transitionId);
            ScheduleDeferredDisplaySnapshot(canonicalOwner, transitionId,
                                            expanded);
        }
        else if (ownerStillResolved &&
                 releasedNativeVisibilityForModeChange)
        {
            TransferSummaryState currentState{};
            if (CopyRegisteredTransferState(
                    canonicalOwner, &currentState) &&
                currentState.tile)
            {
                HWND hostWindow = nullptr;
                if (GetUniqueRegisteredCircleHost(
                        currentState.tile, &hostWindow) &&
                    hostWindow &&
                    !IsHostInSpecialOperationState(hostWindow) &&
                    IsSingleNormalProgressTileForHost(
                        currentState.tile, hostWindow))
                {
                    SetNativeDuplicatePresentation(
                        currentState, true);
                }
            }
        }
        else if (!ownerStillResolved)
        {
            Wh_Log(L"MODE[%llu] DEFERRED schedule-skipped "
                   L"reason=owner-resolution-failed",
                   transitionId);
        }
        return result;
    }

    void CleanupOperationTile(OperationTileElement *tile)
    {
        CancelDeferredDisplaySnapshotsForTile(tile);
        RemoveTransferSummary(tile);
        DestroyProgressCircle(tile);
    }

    void __cdecl OperationTileElement_Destructor_Hook(
        OperationTileElement *thisPtr)
    {
        CleanupOperationTile(thisPtr);
        OperationTileElement_Destructor_Original(thisPtr);
    }

    void *__cdecl OperationTileElement_DeletingDestructor_Hook(
        OperationTileElement *thisPtr, unsigned int flags)
    {
        CleanupOperationTile(thisPtr);
        return OperationTileElement_DeletingDestructor_Original(thisPtr, flags);
    }

    // Exact verified x64 ABI encoded by the Microsoft public symbol:
    // ?_CreateTileElement@COperationStatusTile@@AEAAJKKPEAVElement@DirectUI@@@Z
    // The raw detour receives the implicit COperationStatusTile "this" pointer
    // first, followed by the two 32-bit unsigned-long arguments and Element*.
    using COperationStatusTile_CreateTileElement_t = HRESULT(__cdecl *)(
        COperationStatusTile *thisPtr,
        unsigned long arg1,
        unsigned long arg2,
        DirectUI::Element *parentElement);
    COperationStatusTile_CreateTileElement_t
        COperationStatusTile_CreateTileElement_Original;

    HRESULT __cdecl COperationStatusTile_CreateTileElement_Hook(
        COperationStatusTile *thisPtr,
        unsigned long arg1,
        unsigned long arg2,
        DirectUI::Element *parentElement)
    {
        if (g_unloading.load(std::memory_order_acquire))
        {
            return COperationStatusTile_CreateTileElement_Original(
                thisPtr, arg1, arg2, parentElement);
        }

        ScopedTileSkin skinScope;
        if (!skinScope.OwnsSkin())
        {
            return COperationStatusTile_CreateTileElement_Original(
                thisPtr, arg1, arg2, parentElement);
        }

        unsigned long long eventId = ++g_skinEventSequence;
        HRESULT result = COperationStatusTile_CreateTileElement_Original(
            thisPtr, arg1, arg2, parentElement);

        auto &state = g_skinState;
        state.collecting = false;

        if (g_unloading.load(std::memory_order_acquire))
        {
            return result;
        }

        if (FAILED(result))
        {
            Wh_Log(L"eventId=%llu presentation skipped "
                   L"reason=CreateTileElement-failed result=0x%08X",
                   eventId, static_cast<unsigned int>(result));
            return result;
        }

        DirectUI::Element *operationTileRoot = state.operationTileRoot;
        if (!operationTileRoot)
        {
            Wh_Log(L"eventId=%llu presentation skipped "
                   L"reason=idOperationTile-root-not-found",
                   eventId);
            return result;
        }

        auto *operationTile =
            reinterpret_cast<OperationTileElement *>(operationTileRoot);

        TransferSummaryState candidateState{};
        candidateState.owner = thisPtr;
        candidateState.tile = operationTile;
        candidateState.operationTileRoot = operationTileRoot;
        // A reused header can miss the parser callback. Only accept the exact
        // ID on this tile, subject to the same regular-tile ancestry check.
        candidateState.tileHeaderRoot = state.tileHeaderRoot ? state.tileHeaderRoot :
            FindSkinElement(operationTileRoot, nullptr, L"idTileHeader", false);

        NormalProgressLayoutElements layoutElements{};
        DiscoverNormalProgressLayout(candidateState, &layoutElements);
        bool deleteLike = false;
        bool deleteLikeKnown =
            TryGetDeleteLikeOperationKind(candidateState, &deleteLike);
        auto failure = CheckProgressLayout(layoutElements, deleteLikeKnown && deleteLike);
        if (failure.element)
        {
            Wh_Log(L"eventId=%llu presentation skipped reason=unsupported-layout "
                   L"tid=%lu deleteLike=%s element=%s failure=%s expectedUnder=%s chart=%s",
                   eventId, GetCurrentThreadId(),
                   !deleteLikeKnown ? L"unknown" : deleteLike ? L"yes" : L"no",
                   failure.element, failure.missing ? L"missing" : L"ancestry",
                   failure.expectedParent, layoutElements.chartId);
            return result;
        }

        // Register native state first. Custom HWNDs, Glass, positioning,
        // and host geometry are activated only after the native display
        // mode has been positively identified.
        ScopedPresentationActivation activationGuard;
        if (g_unloading.load(std::memory_order_acquire))
        {
            return result;
        }

        Wh_Log(L"eventId=%llu accepted tid=%lu details=%d progressBar=%d "
               L"chart=%d chartId=%s deleteLike=%s",
               eventId, GetCurrentThreadId(), Element_GetVisible_Original(layoutElements.details),
               layoutElements.progressBar && Element_GetVisible_Original(layoutElements.progressBar),
               layoutElements.rateChart && Element_GetVisible_Original(layoutElements.rateChart),
               layoutElements.chartId,
               !deleteLikeKnown ? L"unknown" : deleteLike ? L"yes" : L"no");
        RegisterTransferSummary(thisPtr, operationTile, operationTileRoot,
                                candidateState.tileHeaderRoot);
        return result;
    }

    struct SkinTargets
    {
        DUIXmlParser_CreateElement_t parserCreate;
        StrToID_t strToID;
        Element_FindDescendent_t findDescendent;
        Element_GetParent_t getParent;
        Value_Release_t releaseValue;
        Element_GetVisible_t getVisible;
        Element_SetVisible_t setVisible;
        COperationStatusTile_CreateTileElement_t createTileElement;
        OperationTileElement_ProgressPositionProp_t progressPositionProp;
        OperationTileElement_GetProgressHWND_t getProgressHWND;
        OperationTileElement_OnPropertyChanged_t onPropertyChanged;
        OperationTileElement_Destructor_t operationTileDestructor;
        OperationTileElement_DeletingDestructor_t operationTileDeletingDestructor;
        COperationStatusTile_UpdateRemainingItemsAndSize_t
            updateRemainingItemsAndSize;
        COperationDataProvider_WriteCurrentItem_t writeCurrentItem;
        COperationDataProvider_WriteProgressValues_t writeProgressValues;
        COperationStatusTile_RefreshDisplayProgress_t refreshDisplayProgress;
        COperationStatusTile_UpdateSummary_t updateSummary;
        COperationStatusTile_SetTileDisplayMode_t setTileDisplayMode;
        COperationStatusTileRateCalculator_CalculateRate_t calculateRate;
    };

    HMODULE g_ownedDui70Module = nullptr;
    HMODULE g_ownedShell32Module = nullptr;

    void ReleaseOwnedSkinTargetModules()
    {
        g_getRootRelativeBounds = nullptr;
        if (g_ownedShell32Module)
        {
            FreeLibrary(g_ownedShell32Module);
            g_ownedShell32Module = nullptr;
        }

        if (g_ownedDui70Module)
        {
            FreeLibrary(g_ownedDui70Module);
            g_ownedDui70Module = nullptr;
        }
    }
    bool HasShellCodeViewId(HMODULE module, const GUID &guid)
    {
        MODULEINFO info{};
        if (!K32GetModuleInformation(GetCurrentProcess(), module, &info,
                                     sizeof(info)) ||
            !info.lpBaseOfDll || info.SizeOfImage < sizeof(IMAGE_DOS_HEADER))
        {
            return false;
        }

        auto *image = static_cast<const BYTE *>(info.lpBaseOfDll);
        auto inImage = [&info](size_t offset, size_t length)
        {
            return offset <= info.SizeOfImage &&
                   length <= info.SizeOfImage - offset;
        };

        auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(image);
        if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew < 0 ||
            !inImage(dos->e_lfanew, sizeof(IMAGE_NT_HEADERS64)))
        {
            return false;
        }
        IMAGE_NT_HEADERS64 nt{};
        std::memcpy(&nt, image + dos->e_lfanew, sizeof(nt));
        if (nt.Signature != IMAGE_NT_SIGNATURE ||
            nt.FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
            nt.FileHeader.SizeOfOptionalHeader < sizeof(IMAGE_OPTIONAL_HEADER64) ||
            nt.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR64_MAGIC ||
            nt.OptionalHeader.NumberOfRvaAndSizes <= IMAGE_DIRECTORY_ENTRY_DEBUG)
        {
            return false;
        }

        const auto &directory =
            nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
        if (!directory.VirtualAddress ||
            !inImage(directory.VirtualAddress, directory.Size) ||
            directory.Size % sizeof(IMAGE_DEBUG_DIRECTORY) != 0)
        {
            return false;
        }

        struct CodeViewRecord
        {
            char signature[4];
            GUID guid;
            DWORD age;
        };
        static_assert(sizeof(CodeViewRecord) == 24);
        for (size_t offset = 0; offset < directory.Size;
             offset += sizeof(IMAGE_DEBUG_DIRECTORY))
        {
            IMAGE_DEBUG_DIRECTORY entry{};
            std::memcpy(&entry, image + directory.VirtualAddress + offset,
                        sizeof(entry));
            if (entry.Type == IMAGE_DEBUG_TYPE_CODEVIEW &&
                entry.AddressOfRawData &&
                entry.SizeOfData >= sizeof(CodeViewRecord) &&
                inImage(entry.AddressOfRawData, entry.SizeOfData))
            {
                CodeViewRecord record{};
                std::memcpy(&record, image + entry.AddressOfRawData,
                            sizeof(record));
                if (std::memcmp(record.signature, "RSDS", 4) == 0 &&
                    IsEqualGUID(record.guid, guid) && record.age == 1)
                {
                    return true;
                }
            }
        }
        return false;
    }

    bool ResolveSkinTargets(SkinTargets *targets)
    {
        HMODULE dui70 = GetModuleHandleW(L"dui70.dll");
        if (!dui70)
        {
            dui70 =
                LoadLibraryExW(
                    L"dui70.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

            if (dui70)
            {
                g_ownedDui70Module = dui70;
            }
        }

        if (!dui70)
        {
            Wh_Log(L"Skin setup failed: unable to load dui70.dll "
                   L"error=%lu",
                   GetLastError());
            return false;
        }

        constexpr PCSTR parserCreateSymbol =
            "?CreateElement@DUIXmlParser@DirectUI@@QEAAJPEBGPEAVElement@2@1PEAKPEAPEAV32@@Z";
        constexpr PCSTR findDescendentSymbol =
            "?FindDescendent@Element@DirectUI@@QEAAPEAV12@G@Z";
        constexpr PCSTR getParentSymbol =
            "?GetParent@Element@DirectUI@@QEAAPEAV12@XZ";
        constexpr PCSTR releaseValueSymbol =
            "?Release@Value@DirectUI@@QEAAXXZ";
        constexpr PCSTR getVisibleSymbol =
            "?GetVisible@Element@DirectUI@@QEAA_NXZ";
        constexpr PCSTR setVisibleSymbol =
            "?SetVisible@Element@DirectUI@@QEAAJ_N@Z";

        targets->parserCreate =
            reinterpret_cast<DUIXmlParser_CreateElement_t>(
                GetProcAddress(dui70, parserCreateSymbol));
        targets->strToID = reinterpret_cast<StrToID_t>(
            GetProcAddress(dui70, "StrToID"));
        targets->findDescendent =
            reinterpret_cast<Element_FindDescendent_t>(
                GetProcAddress(dui70, findDescendentSymbol));
        targets->getParent = reinterpret_cast<Element_GetParent_t>(
            GetProcAddress(dui70, getParentSymbol));
        targets->releaseValue = reinterpret_cast<Value_Release_t>(
            GetProcAddress(dui70, releaseValueSymbol));
        targets->getVisible = reinterpret_cast<Element_GetVisible_t>(
            GetProcAddress(dui70, getVisibleSymbol));
        targets->setVisible = reinterpret_cast<Element_SetVisible_t>(
            GetProcAddress(dui70, setVisibleSymbol));
        Element_GetContentString_Optional =
            reinterpret_cast<Element_GetContentString_t>(
                GetProcAddress(
                    dui70,
                    "?GetContentString@Element@DirectUI@@QEAAPEBGPEAPEAVValue@2@@Z"));
        // Optional diagnostic only. Never infer display mode from geometry.
        g_getRootRelativeBounds = reinterpret_cast<ElementBounds>(GetProcAddress(
            dui70, "?GetRootRelativeBounds@Element@DirectUI@@QEAAJPEAUtagRECT@@@Z"));
        // 0.12 requires read-only discovery/state exports plus SetVisible for
        // reversible suppression of duplicate normal-mode visuals.
        if (!targets->parserCreate || !targets->strToID ||
            !targets->findDescendent || !targets->getParent ||
            !targets->releaseValue || !targets->getVisible ||
            !targets->setVisible)
        {
            Wh_Log(L"Portable presentation setup failed: required dui70 "
                   L"exports missing "
                   L"ParserCreate=%p StrToID=%p FindDescendent=%p "
                   L"GetParent=%p ReleaseValue=%p GetVisible=%p "
                   L"SetVisible=%p",
                   reinterpret_cast<void *>(targets->parserCreate),
                   reinterpret_cast<void *>(targets->strToID),
                   reinterpret_cast<void *>(targets->findDescendent),
                   reinterpret_cast<void *>(targets->getParent),
                   reinterpret_cast<void *>(targets->releaseValue),
                   reinterpret_cast<void *>(targets->getVisible),
                   reinterpret_cast<void *>(targets->setVisible));
            return false;
        }

        HMODULE shell32 = GetModuleHandleW(L"shell32.dll");
        if (!shell32)
        {
            shell32 =
                LoadLibraryExW(
                    L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);

            if (shell32)
            {
                g_ownedShell32Module = shell32;
            }
        }

        if (!shell32)
        {
            Wh_Log(L"Skin setup failed: unable to load shell32.dll "
                   L"error=%lu",
                   GetLastError());
            return false;
        }

        // Only these analyzed x64 images may use the deleting-destructor ABI.
        constexpr GUID ltscShellPdb{0x4B8D8830, 0x2375, 0xB713,
                                   {0xCA, 0x86, 0xE9, 0x9F, 0xD3, 0xC7, 0xA0, 0x3D}};
        bool allowDeletingDestructor = HasShellCodeViewId(shell32, ltscShellPdb);
#ifdef FOS_DEV_FORCE_DELETING_DESTRUCTOR
        // Local diagnostic build for the verified 10.0.26100.9549 image.
        constexpr GUID developmentShellPdb{0x617696AE, 0x77CA, 0x0846,
                                          {0x74, 0x3E, 0x0C, 0x34, 0x54, 0xE1, 0x7C, 0x05}};
        bool forceDeletingDestructor = HasShellCodeViewId(shell32, developmentShellPdb);
        allowDeletingDestructor |= forceDeletingDestructor;
#endif

        WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
            {
                {LR"(private: long __cdecl COperationStatusTile::_CreateTileElement(unsigned long,unsigned long,class DirectUI::Element *))"},
                &targets->createTileElement,
                nullptr,
                false,
            },
            {
                {LR"(public: static struct DirectUI::PropertyInfo const * __cdecl OperationTileElement::ProgressPositionProp(void))"},
                &targets->progressPositionProp,
                nullptr,
                false,
            },
            {
                {LR"(private: struct HWND__ * __cdecl OperationTileElement::_GetProgressHWND(void))"},
                &targets->getProgressHWND,
                nullptr,
                false,
            },
            {
                {LR"(public: virtual void __cdecl OperationTileElement::OnPropertyChanged(struct DirectUI::PropertyInfo const *,int,class DirectUI::Value *,class DirectUI::Value *))"},
                &targets->onPropertyChanged,
                nullptr,
                false,
            },
            {
                {LR"(public: virtual __cdecl OperationTileElement::~OperationTileElement(void))"},
                &targets->operationTileDestructor,
                nullptr,
                allowDeletingDestructor,
            },
            {
                {LR"(public: virtual void * __cdecl OperationTileElement::`scalar deleting destructor'(unsigned int))"},
                &targets->operationTileDeletingDestructor,
                nullptr,
                true,
            },
            {
                {LR"(private: void __cdecl COperationStatusTile::_RefreshDisplayProgress(unsigned __int64,unsigned __int64))"},
                &targets->refreshDisplayProgress,
                nullptr,
                false,
            },

            {
                {LR"(public: virtual long __cdecl COperationDataProvider::WriteCurrentItem(struct IShellItem *))"},
                &targets->writeCurrentItem,
                nullptr,
                false,
            },
            {
                {LR"(public: virtual long __cdecl COperationDataProvider::WriteProgressValues(unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64))"},
                &targets->writeProgressValues,
                nullptr,
                false,
            },
            {
                {LR"(private: long __cdecl COperationStatusTile::_UpdateRemainingItemsAndSize(unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64))"},
                &targets->updateRemainingItemsAndSize,
                nullptr,
                false,
            },
            {
                {LR"(private: long __cdecl COperationStatusTile::_UpdateSummary(unsigned short const *))"},
                &targets->updateSummary,
                nullptr,
                false,
            },
            {
                {LR"(public: virtual long __cdecl COperationStatusTile::SetTileDisplayMode(bool))"},
                &targets->setTileDisplayMode,
                nullptr,
                false,
            },
            {
                {LR"(private: double __cdecl COperationStatusTileRateCalculator::_CalculateRate(unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,unsigned __int64,double *))"},
                &targets->calculateRate,
                nullptr,
                true,
            },
        };

        if (!WindhawkUtils::HookSymbols(shell32, shell32DllHooks,
                                        ARRAYSIZE(shell32DllHooks)) ||
            !targets->createTileElement || !targets->progressPositionProp ||
            !targets->getProgressHWND || !targets->onPropertyChanged ||
            (!targets->operationTileDestructor && !allowDeletingDestructor) ||
            !targets->writeCurrentItem ||
            !targets->writeProgressValues ||
            !targets->refreshDisplayProgress ||
            !targets->updateRemainingItemsAndSize || !targets->updateSummary ||
            !targets->setTileDisplayMode)
        {
            Wh_Log(L"Skin setup failed: unable to resolve exact "
                   L"file-operation symbols CreateTile=%p ProgressProp=%p "
                   L"GetProgressHWND=%p OnPropertyChanged=%p Destructor=%p",
                   reinterpret_cast<void *>(targets->createTileElement),
                   reinterpret_cast<void *>(targets->progressPositionProp),
                   reinterpret_cast<void *>(targets->getProgressHWND),
                   reinterpret_cast<void *>(targets->onPropertyChanged),
                   reinterpret_cast<void *>(targets->operationTileDestructor));
            Wh_Log(L"Required Shell symbols present WriteCurrentItem=%d WriteProgressValues=%d "
                   L"RefreshDisplayProgress=%d UpdateRemainingItemsAndSize=%d "
                   L"UpdateSummary=%d SetTileDisplayMode=%d deletingDestructorAllowed=%d",
                   !!targets->writeCurrentItem, !!targets->writeProgressValues,
                   !!targets->refreshDisplayProgress, !!targets->updateRemainingItemsAndSize,
                   !!targets->updateSummary, !!targets->setTileDisplayMode, allowDeletingDestructor);
            return false;
        }

#ifdef FOS_DEV_FORCE_DELETING_DESTRUCTOR
        if (forceDeletingDestructor)
        {
            Wh_Log(L"Development simulation: ignoring the ordinary tile destructor");
            targets->operationTileDestructor = nullptr;
        }
#endif
        if (!targets->operationTileDestructor &&
            (!allowDeletingDestructor || !targets->operationTileDeletingDestructor))
        {
            Wh_Log(L"Skin setup failed: verified tile deleting destructor unresolved");
            return false;
        }

        return true;
    }

    bool InstallSkinHooks(SkinTargets const &targets)
    {
        StrToID_Original = targets.strToID;
        Element_FindDescendent_Original = targets.findDescendent;
        Element_GetParent_Original = targets.getParent;
        Value_Release_Original = targets.releaseValue;
        Element_GetVisible_Original = targets.getVisible;
        Element_SetVisible_Original = targets.setVisible;
        OperationTileElement_ProgressPositionProp_Original =
            targets.progressPositionProp;
        OperationTileElement_GetProgressHWND_Original =
            targets.getProgressHWND;

        if (!WindhawkUtils::SetFunctionHook(
                targets.parserCreate, DUIXmlParser_CreateElement_Hook,
                &DUIXmlParser_CreateElement_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"dui70!DirectUI::DUIXmlParser::CreateElement");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.createTileElement,
                COperationStatusTile_CreateTileElement_Hook,
                &COperationStatusTile_CreateTileElement_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"shell32!COperationStatusTile::_CreateTileElement");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.onPropertyChanged,
                OperationTileElement_OnPropertyChanged_Hook,
                &OperationTileElement_OnPropertyChanged_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"shell32!OperationTileElement::OnPropertyChanged");
            return false;
        }

        if (targets.operationTileDestructor)
        {
            if (!WindhawkUtils::SetFunctionHook(
                    targets.operationTileDestructor,
                    OperationTileElement_Destructor_Hook,
                    &OperationTileElement_Destructor_Original))
            {
                Wh_Log(L"Skin setup failed: unable to hook "
                       L"shell32!OperationTileElement destructor");
                return false;
            }
        }
        else
        {
            if (!WindhawkUtils::SetFunctionHook(
                    targets.operationTileDeletingDestructor,
                    OperationTileElement_DeletingDestructor_Hook,
                    &OperationTileElement_DeletingDestructor_Original))
            {
                Wh_Log(L"Skin setup failed: unable to hook "
                       L"shell32!OperationTileElement deleting destructor");
                return false;
            }
            Wh_Log(L"Using the verified OperationTileElement deleting destructor");
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.updateRemainingItemsAndSize,
                COperationStatusTile_UpdateRemainingItemsAndSize_Hook,
                &COperationStatusTile_UpdateRemainingItemsAndSize_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook native byte update");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.writeCurrentItem,
                COperationDataProvider_WriteCurrentItem_Hook,
                &COperationDataProvider_WriteCurrentItem_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"shell32!COperationDataProvider::WriteCurrentItem");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.writeProgressValues,
                COperationDataProvider_WriteProgressValues_Hook,
                &COperationDataProvider_WriteProgressValues_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"shell32!COperationDataProvider::WriteProgressValues");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.refreshDisplayProgress,
                COperationStatusTile_RefreshDisplayProgress_Hook,
                &COperationStatusTile_RefreshDisplayProgress_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook "
                   L"shell32!COperationStatusTile::_RefreshDisplayProgress");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.updateSummary,
                COperationStatusTile_UpdateSummary_Hook,
                &COperationStatusTile_UpdateSummary_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook native summary update");
            return false;
        }

        if (!WindhawkUtils::SetFunctionHook(
                targets.setTileDisplayMode,
                COperationStatusTile_SetTileDisplayMode_Hook,
                &COperationStatusTile_SetTileDisplayMode_Original))
        {
            Wh_Log(L"Skin setup failed: unable to hook native display mode");
            return false;
        }

        if (targets.calculateRate)
        {
            if (!WindhawkUtils::SetFunctionHook(
                    targets.calculateRate,
                    COperationStatusTileRateCalculator_CalculateRate_Hook,
                    &COperationStatusTileRateCalculator_CalculateRate_Original))
            {
                Wh_Log(L"Skin setup failed: unable to hook native rate update");
                return false;
            }
        }
        else
        {
            Wh_Log(L"Native rate symbol unavailable; using measured fallback");
        }

        return true;
    }


    // Windows Portable Devices uses the classic Shell progress COM object.
    // A generic dialog never enters this registry by its class or contents.
    // Require WPD action provenance or a verified Shell source/dialog pair.
    // Bind only the HWND returned by that live object. No desktop scans.
    namespace Portable
    {
        UINT message = 0;
        enum Command : LPARAM { Attach = 1, Refresh, Detach };
        std::atomic<bool> ready{};
        std::atomic<UINT_PTR> sequence{};

        struct Controls
        {
            HWND surface{}, pause{}, cancel{}, cancelSink{}, bar{};
            bool operator==(Controls const &) const = default;
        };

        struct Data
        {
            std::wstring file, location;
            bool copy{}, numeric{}, complete{};
            double percent{};
            unsigned samples{};
            PCWSTR inactiveReason = L"no-copy";
        };

        // Direct is the original WPD action path. Other stages run only on
        // the producer thread of an inbound classic Shell dialog.
        enum class Step { Direct, Item, Location, Site, Checking, Active };

        // End can precede a fresh Begin. A successful Stop can release the
        // COM object while Shell is still displaying the same native window.
        enum class Finish { Working, Ended, Closing };

        struct Session
        {
            std::atomic<Finish> finish{Finish::Working};
            unsigned generation{}; // written by producer under registry lock
            bool restart{}; // consumed on the UI thread under the same lock
            Step step{Step::Direct};
            IUnknown *source{};
            std::wstring nextFile, nextLocation;
            // COM keys are compared only. Every COM call uses the current
            // method's live receiver. No cross-apartment COM references.
            IActionProgressDialog *dialog{};
            IActionProgress *action{};
            IProgressDialog *classic{};
            UINT_PTR token = ++sequence;
            DWORD producer = GetCurrentThreadId();
            HWND host{};
            DWORD uiThread{};
            Data data; // protected by registry lock
            std::atomic<bool> attached{}, dirty{}, stopped{}, styled{};
            std::atomic<PCWSTR> stopReason{L"detach"};

            // These fields are exclusively owned by the dialog UI thread.
            Controls controls;
            InfoPanelSnapshot panel;
            std::wstring cancelText;
            InnerCircleAnimation clock;
            SIZE nativeSize{};
            UINT originalDpi{}, layoutDpi{};
            UINT_PTR timer{};
            bool masked{}, chrome{}, changing{}, refreshAgain{}, pressed{}, abandoned{};
        };

        using Ref = std::shared_ptr<Session>;
        std::mutex mutex;
        std::vector<Ref> sessions;

        // A nested Stop can remove the last registry entry while a window
        // callback is still returning through DefSubclassProc. Drain those
        // callbacks after the owning threads have detached their subclasses.
        std::mutex callbackMutex;
        std::condition_variable callbacksDone;
        size_t callbacks = 0;
        struct CallbackScope
        {
            CallbackScope()
            {
                std::lock_guard lock(callbackMutex);
                ++callbacks;
            }
            ~CallbackScope()
            {
                std::lock_guard lock(callbackMutex);
                if (!--callbacks)
                    callbacksDone.notify_all();
            }
        };

        bool Prepare()
        {
            message = RegisterWindowMessageW(L"Windhawk.FileOperationStyler.Wpd.1.6.0");
            return message != 0;
        }

        template<class T>
        Ref Find(T *key, T *Session::*member)
        {
            if (!key || g_unloading.load())
                return {};
            std::lock_guard lock(mutex);
            for (auto const &s : sessions)
                if (s.get()->*member == key && !s->stopped &&
                    s->producer == GetCurrentThreadId())
                    return s;
            return {};
        }

        Ref Lookup(HWND host, UINT_PTR token)
        {
            std::lock_guard lock(mutex);
            for (auto const &s : sessions)
                if (s->host == host && s->token == token)
                    return s;
            return {};
        }

        void Forget(Ref const &s)
        {
            std::lock_guard lock(mutex);
            std::erase(sessions, s);
        }

        bool ClassIs(HWND w, PCWSTR expected)
        {
            wchar_t name[64]{};
            return w && GetClassNameW(w, name, ARRAYSIZE(name)) &&
                   lstrcmpiW(name, expected) == 0;
        }

        DWORD DialogThread(HWND w)
        {
            DWORD pid = 0;
            DWORD tid = w ? GetWindowThreadProcessId(w, &pid) : 0;
            return tid && pid == GetCurrentProcessId() &&
                   GetAncestor(w, GA_ROOT) == w && ClassIs(w, L"#32770") &&
                   reinterpret_cast<HMODULE>(GetWindowLongPtrW(w, GWLP_HINSTANCE)) ==
                       GetModuleHandleW(L"shell32.dll") ? tid : 0;
        }

        // DirectUI changes the default-button bit on focus transitions.
        // Admission still requires the default push button. Only the exact
        // previously verified target and parent can retain an ordinary
        // push button. A failed style read (zero) must never qualify.
        bool CancelStyleAllowed(LONG_PTR style, HWND button, HWND sink, Controls const *bound)
        {
            if (!(style & WS_CHILD))
                return false;
            auto type = style & BS_TYPEMASK;
            return type == BS_DEFPUSHBUTTON ||
                   (type == BS_PUSHBUTTON && bound && bound->cancel == button &&
                    bound->cancelSink == sink);
        }

        // A structural veto after provider and action identification. A
        // lookalike non-WPD IProgressDialog also has precisely this structure.
        PCWSTR LayoutFailure(HWND host, Controls &c, Controls const *bound = nullptr)
        {
            c = {};
            DWORD tid = GetCurrentThreadId();
            auto child = [tid](HWND w)
            {
                return w && GetWindowThreadProcessId(w, nullptr) == tid &&
                       GetDlgCtrlID(w) == 0;
            };
            if (DialogThread(host) != tid)
                return L"owner";
            if (!IsWindowVisible(host))
                return L"hidden";
            if (!IsWindowEnabled(host))
                return L"disabled";
            if (IsIconic(host))
                return L"iconic";
            c.surface = GetWindow(host, GW_CHILD);
            if (!child(c.surface) || !ClassIs(c.surface, L"DirectUIHWND") ||
                GetWindow(c.surface, GW_HWNDNEXT) || !IsWindowVisible(c.surface) ||
                !IsWindowEnabled(c.surface))
                return L"surface";
            unsigned count = 0;
            for (HWND sink = GetWindow(c.surface, GW_CHILD); sink;
                 sink = GetWindow(sink, GW_HWNDNEXT))
            {
                HWND control = GetWindow(sink, GW_CHILD);
                if (++count > 3 || !child(sink) || !child(control) ||
                    !ClassIs(sink, L"CtrlNotifySink") ||
                    GetWindow(control, GW_HWNDNEXT) || GetWindow(control, GW_CHILD))
                    return L"sink";
                bool visible = IsWindowVisible(control) != FALSE;
                bool enabled = IsWindowEnabled(control) != FALSE;
                if (visible != (IsWindowVisible(sink) != FALSE) || !IsWindowEnabled(sink))
                    return L"child-state";
                LONG_PTR style = GetWindowLongPtrW(control, GWL_STYLE);
                if (ClassIs(control, PROGRESS_CLASSW) && enabled && visible &&
                    !(style & PBS_MARQUEE) && !c.bar)
                    c.bar = control;
                else if (ClassIs(control, L"Button") && visible && enabled && !c.cancel)
                {
                    if (!CancelStyleAllowed(style, control, sink, bound))
                        return L"cancel-type";
                    c.cancel = control;
                    c.cancelSink = sink;
                }
                else if (ClassIs(control, L"Button") && !visible && !enabled && !c.pause)
                    c.pause = control;
                else
                    return ClassIs(control, PROGRESS_CLASSW) ? L"bar-layout" : L"control-layout";
            }
            if (count != 3 || !c.pause || !c.cancel || !c.bar)
                return L"missing-control";
            return bound && !(c == *bound) ? L"controls-changed" : nullptr;
        }

        void Queue(Ref const &s)
        {
            if (!s->attached || s->stopped || g_unloading || s->dirty.exchange(true))
                return;
            if (!PostMessageW(s->host, message, s->token, Refresh))
                s->dirty = false;
        }

        void Animate(Session &s, bool run)
        {
            run = run && IsInnerCircleAnimationEnabled() && s.styled;
            if (run && !s.timer)
            {
                s.timer = SetTimer(s.host, reinterpret_cast<UINT_PTR>(&s),
                                   kCircleHoverAnimationIntervalMs, nullptr);
                if (s.timer)
                    s.clock.SetRunning(true, GetTickCount64());
            }
            else if (!run && s.timer)
            {
                KillTimer(s.host, s.timer);
                s.timer = 0;
                s.clock.SetRunning(false, GetTickCount64());
            }
        }

        // No native child is destroyed, reparented, disabled or subclassed
        // for drawing. Only mask a surface with no existing window region.
        void Restore(Session &s, PCWSTR reason, bool destroying = false)
        {
            bool visible = s.styled.exchange(false);
            // Snapshot before unmask/resize can synchronously send more
            // window messages. No log per update for a still-hidden dialog.
            bool changed = visible || s.masked || s.originalDpi;
            DWORD cancelStyle = changed && s.controls.cancel
                ? static_cast<DWORD>(GetWindowLongPtrW(s.controls.cancel, GWL_STYLE)) : 0;
            bool active = changed && GetActiveWindow() == s.host;
            bool iconic = changed && IsIconic(s.host);
            Animate(s, false);
            if (s.pressed && GetCapture() == s.host)
                ReleaseCapture();
            s.pressed = false;
            bool previous = std::exchange(s.changing, true);
            if (s.masked)
            {
                // SetWindowRgn can synchronously reenter this procedure.
                s.masked = false;
                if (!destroying && GetParent(s.controls.surface) == s.host &&
                    !SetWindowRgn(s.controls.surface, nullptr, TRUE) &&
                    GetParent(s.controls.surface) == s.host)
                {
                    s.masked = true;
                    s.changing = previous;
                    Wh_Log(L"WPD id=%llu native region restoration pending hwnd=%p reason=%s",
                           s.token, s.host, reason);
                    return;
                }
            }
            if (std::exchange(s.chrome, false) && !destroying)
                ResetUnifiedHostChrome(s.host);
            if (s.originalDpi && !destroying && IsWindow(s.host))
            {
                UINT dpi = GetDpiForWindow(s.host);
                if (dpi)
                {
                    LONG width = MulDiv(s.nativeSize.cx, dpi, s.originalDpi);
                    LONG height = MulDiv(s.nativeSize.cy, dpi, s.originalDpi);
                    WINDOWPLACEMENT place{sizeof(place)};
                    if (IsIconic(s.host) && GetWindowPlacement(s.host, &place))
                    {
                        place.rcNormalPosition.right = place.rcNormalPosition.left + width;
                        place.rcNormalPosition.bottom = place.rcNormalPosition.top + height;
                        SetWindowPlacement(s.host, &place);
                    }
                    else
                        SetWindowPos(s.host, nullptr, 0, 0, width, height,
                                     SWP_NOACTIVATE | SWP_NOZORDER | SWP_NOMOVE);
                }
                RedrawWindow(s.host, nullptr, nullptr,
                             RDW_ERASE | RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_FRAME);
            }
            s.originalDpi = s.layoutDpi = 0;
            s.changing = previous;
            // A visual handoff after Stop is final. If the window is hidden
            // and reused instead of destroyed, release the subclass as well.
            // Let an in-flight footer click revalidate and invoke Cancel
            // on this thread before the posted detach marks us stopped.
            if (changed && !destroying && s.finish == Finish::Closing && !s.stopped)
            {
                s.stopReason = reason;
                PostMessageW(s.host, message, s.token, Detach);
            }
            if (changed)
                Wh_Log(L"WPD id=%llu restored native presentation hwnd=%p reason=%s "
                       L"styled=%d active=%d iconic=%d cancel=%p style=0x%lx visible=%d phase=%d",
                       s.token, s.host, reason, visible, active, iconic,
                       s.controls.cancel, cancelStyle, !!IsWindowVisible(s.host),
                       static_cast<int>(s.finish.load()));
        }

        SIZE ClientSize(UINT dpi)
        {
            return {ScaleForDpi(kRequestedTileWidth, dpi),
                    ScaleForDpi(kCompactRegularTileHeight + kFooterOverlayHeight, dpi)};
        }

        bool Resize(Session &s, UINT dpi)
        {
            RECT window{}, client{};
            if (!dpi || !GetWindowRect(s.host, &window) || !GetClientRect(s.host, &client))
                return false;
            LONG w = window.right - window.left, h = window.bottom - window.top;
            auto [targetW, targetH] = ClientSize(dpi);
            LONG width = targetW + w - client.right, height = targetH + h - client.bottom;
            MONITORINFO mi{sizeof(mi)};
            if (!GetMonitorInfoW(MonitorFromWindow(s.host, MONITOR_DEFAULTTONEAREST), &mi) ||
                width > mi.rcWork.right - mi.rcWork.left ||
                height > mi.rcWork.bottom - mi.rcWork.top)
                return false;
            if (!s.originalDpi)
            {
                s.nativeSize = {w, h};
                s.originalDpi = dpi;
            }
            LONG x = std::clamp(window.left, mi.rcWork.left, mi.rcWork.right - width);
            LONG y = std::clamp(window.top, mi.rcWork.top, mi.rcWork.bottom - height);
            if (!SetWindowPos(s.host, nullptr, x, y, width, height,
                              SWP_NOACTIVATE | SWP_NOZORDER) ||
                !GetClientRect(s.host, &client) ||
                client.right != targetW || client.bottom != targetH)
                return false;
            s.layoutDpi = dpi;
            return true;
        }

        bool Activate(Session &s, Controls const &c, UINT dpi, unsigned generation)
        {
            if (!GetGlassBufferedPaintApi() || !ActiveElements().showCancel)
                return false;
            HRGN empty = CreateRectRgn(0, 0, 0, 0);
            if (!empty)
                return false;
            Controls current{};
            if (GetWindowRgn(c.surface, empty) != ERROR ||
                !Resize(s, dpi) || !s.attached || s.stopped || g_unloading ||
                LayoutFailure(s.host, current) || !(current == c) ||
                GetWindowRgn(c.surface, empty) != ERROR ||
                !SetRectRgn(empty, 0, 0, 0, 0) ||
                !SetWindowRgn(c.surface, empty, FALSE))
            {
                DeleteObject(empty);
                return false;
            }
            s.controls = c;
            s.masked = true;
            if (!s.attached || s.stopped || g_unloading || !s.originalDpi)
                return false;
            s.chrome = ShouldApplyNativeColorOverrides() || IsGlassTheme();
            if (IsGlassTheme() && !TryApplyGlassChrome(s.host))
                return false;
            ApplyHostThemeColors(s.host);
            if (!s.attached || s.stopped || g_unloading || !s.masked ||
                LayoutFailure(s.host, current) || !(current == c) || GetDpiForWindow(s.host) != dpi)
                return false;
            {
                // Resize and masking can reenter the dialog while its producer
                // is ending or reusing this action. Never commit stale work.
                std::lock_guard lock(mutex);
                if (s.generation != generation || s.finish != Finish::Working ||
                    !s.data.copy || !s.data.numeric || s.data.file.empty() ||
                    s.data.location.empty() || s.stopped || g_unloading)
                    return false;
                s.styled = true;
            }
            ScheduleWindowsAccentRefresh(s.host);
            Wh_Log(L"WPD id=%llu styled hwnd=%p dpi=%u", s.token, s.host, dpi);
            return true;
        }

        void Update(Ref const &s)
        {
            if (s->changing)
            {
                s->refreshAgain = true;
                return;
            }
            if (!s->attached)
                return;
            // A failed unmask must be retried before any later activation.
            if (s->masked && !s->styled)
            {
                Restore(*s, L"unmask-retry");
                if (s->masked)
                    return;
            }
            if (s->abandoned)
                return;
            Data data;
            bool finishing, restart;
            unsigned generation;
            {
                std::lock_guard lock(mutex);
                data = s->data;
                generation = s->generation;
                restart = std::exchange(s->restart, false);
                finishing = s->finish != Finish::Working;
            }
            if (restart && s->styled)
                Restore(*s, L"action-reuse");
            // Completion may preserve an existing presentation only. No
            // admission of a fast, hidden or previously vetoed operation.
            if (finishing && !s->styled)
                return;
            Controls c{};
            if (IsIconic(s->host) && data.copy && data.numeric && !s->stopped && !g_unloading)
            {
                Animate(*s, false);
                return;
            }
            PCWSTR failure = nullptr;
            if (s->stopped || g_unloading)
                failure = g_unloading ? L"unload" : s->stopReason.load();
            else if (!data.copy)
                failure = data.inactiveReason;
            else if (!data.numeric)
                failure = L"no-progress";
            else if (data.file.empty() || data.location.empty())
                failure = data.file.empty() ? L"no-item" : L"no-location";
            else
                failure = LayoutFailure(s->host, c, s->styled && s->masked ? &s->controls : nullptr);
            if (failure)
            {
                Restore(*s, failure);
                return;
            }
            auto value = ReadNativeProgress(c.bar, 0);
            wchar_t label[160]{};
            UINT dpi = GetDpiForWindow(s->host);
            if (!dpi)
                failure = L"no-dpi";
            else if (!value.rangeValid || value.position < value.rangeLow ||
                     value.position > value.rangeHigh)
                failure = L"bar-range";
            else if (SendMessageW(c.bar, PBM_GETSTATE, 0, 0) != PBST_NORMAL)
                failure = L"bar-state";
            else if (!GetWindowTextW(c.cancel, label, ARRAYSIZE(label)))
                failure = L"cancel-label";
            else if (finishing && s->cancelText != label)
                failure = L"cancel-changed";
            else if (!s->attached)
                failure = L"detached";
            if (failure)
            {
                Restore(*s, failure);
                return;
            }

            // WPD can count bytes, items or other work units.
            // The common control can lag or coalesce rapidly arriving updates.
            // Use the latest successful 64-bit native ratio for both displays.
            int percent = static_cast<int>(data.percent);
            bool unchanged = s->styled && s->layoutDpi == dpi &&
                             s->panel.percent == percent &&
                             s->panel.currentItemName == data.file &&
                             s->panel.secondLocation == data.location &&
                             s->cancelText == label;
            if (unchanged)
            {
                Animate(*s, !finishing && !data.complete && value.position < value.rangeHigh);
                return;
            }
            s->panel.percent = percent;
            s->panel.displayedOverallPercent = s->panel.percent;
            s->panel.currentItemName = std::move(data.file);
            s->panel.secondLocation = std::move(data.location);
            s->panel.description = s->panel.secondLocation;
            s->cancelText = label;
            s->changing = true;
            bool resizing = s->styled;
            bool ok = resizing ? (s->layoutDpi == dpi || Resize(*s, dpi))
                                : Activate(*s, c, dpi, generation);
            s->changing = false;
            if (!ok)
            {
                s->abandoned = true;
                Restore(*s, resizing ? L"resize" : L"activate");
                return;
            }
            Animate(*s, !finishing && !data.complete && value.position < value.rangeHigh);
            InvalidateRect(s->host, nullptr, FALSE);
        }

        bool Paint(Session &s)
        {
            PAINTSTRUCT ps{};
            HDC dc = BeginPaint(s.host, &ps);
            RECT client{};
            auto *bp = GetGlassBufferedPaintApi();
            bool ok = false;
            if (dc && GetClientRect(s.host, &client) && bp && SUCCEEDED(bp->init()))
            {
                BP_PAINTPARAMS params{sizeof(params), BPPF_ERASE};
                HDC target = nullptr;
                HPAINTBUFFER buffer = bp->begin(dc, &client, BPBF_TOPDOWNDIB, &params, &target);
                if (buffer && target)
                {
                    RECT row = client, footer = client, cancel{};
                    footer.top = row.bottom = ScaleForDpi(kCompactRegularTileHeight, s.layoutDpi);
                    GetInfoPanelCancelRect(s.host, &cancel);
                    s.panel.innerCircleAngle = s.clock.AngleAt(
                        GetTickCount64(), g_settings.innerCircleBorder.rotationPeriod * 1000ULL);
                    bool ringOnly = IsEmbeddedCircleOnlyPaint(ps.rcPaint, s.layoutDpi);
                    bool previous = std::exchange(g_glassTransparentInfoPanelPaint, IsGlassTheme());
                    DrawInfoPanelFrame(s.host, target, row, nullptr, ringOnly, {},
                                       &s.panel, &cancel);
                    g_glassTransparentInfoPanelPaint = previous;
                    if (!ringOnly)
                        DrawFooterOverlayFrame(s.host, target, footer, UseGlassFooter(),
                                               s.cancelText.c_str());
                    ok = SUCCEEDED(bp->end(buffer, TRUE));
                }
                else if (buffer)
                    bp->end(buffer, FALSE);
                bp->uninit();
            }
            EndPaint(s.host, &ps);
            return ok;
        }

        bool HitCancel(HWND host, LPARAM point)
        {
            RECT small{}, footer{};
            GetInfoPanelCancelRect(host, &small);
            GetFooterCancelRect(host, &footer);
            int top = ScaleForDpi(kCompactRegularTileHeight, GetDpiForWindow(host));
            OffsetRect(&footer, 0, top - top / 2);
            POINT p{static_cast<short>(LOWORD(point)), static_cast<short>(HIWORD(point))};
            return PtInRect(&small, p) || PtInRect(&footer, p);
        }

        LRESULT CALLBACK HostProc(HWND window, UINT msg, WPARAM wp, LPARAM lp,
                                  UINT_PTR token, DWORD_PTR)
        {
            CallbackScope scope;
            auto s = Lookup(window, token);
            if (!s)
            {
                RemoveWindowSubclass(window, HostProc, token);
                return DefSubclassProc(window, msg, wp, lp);
            }

            if (msg == WM_NCDESTROY || (msg == message && wp == token && lp == Detach))
            {
                bool dying = msg == WM_NCDESTROY;
                s->stopped = true;
                PCWSTR reason = dying ? L"nc-destroy" :
                                g_unloading ? L"unload" : s->stopReason.load();
                Restore(*s, reason, dying);
                RemovePropW(window, kAccentPending);
                if (!dying && s->masked)
                    return FALSE;
                if (RemoveWindowSubclass(window, HostProc, token) || dying)
                {
                    s->attached = false;
                    Forget(s);
                }
                return dying ? DefSubclassProc(window, msg, wp, lp) : !s->attached;
            }
            if (msg == message && wp == token)
            {
                if (lp == Refresh)
                {
                    s->dirty = false;
                    if (!g_unloading && !s->stopped)
                        Update(s);
                    if (!s->changing && std::exchange(s->refreshAgain, false))
                        Queue(s);
                }
                return 0;
            }
            // WM_SHOWWINDOW can announce a hide while the window is still
            // visible. Keep painting through that notification. A real hide
            // can also arrive via SetWindowPos without WM_SHOWWINDOW.
            if (s->finish != Finish::Working && !s->stopped && !g_unloading)
            {
                if (msg == WM_SHOWWINDOW && !wp && IsWindowVisible(window))
                    return DefSubclassProc(window, msg, wp, lp);
                if (msg == WM_WINDOWPOSCHANGED && !s->changing && s->styled &&
                    !IsWindowVisible(window))
                    Restore(*s, L"final-hidden");
            }
            bool cancel = msg == WM_CLOSE || (msg == WM_COMMAND && LOWORD(wp) == IDCANCEL);
            if (msg == WM_DESTROY || (msg == WM_SHOWWINDOW && !wp) ||
                (msg == WM_ENABLE && !wp) || cancel ||
                (msg == WM_PARENTNOTIFY && LOWORD(wp) == WM_DESTROY))
            {
                if (cancel)
                    s->abandoned = true;
                PCWSTR reason = msg == WM_DESTROY ? L"destroy" :
                                msg == WM_SHOWWINDOW ? L"hide" :
                                msg == WM_ENABLE ? L"disable" :
                                msg == WM_CLOSE ? L"close" :
                                msg == WM_COMMAND ? L"cancel-command" : L"child-destroy";
                Restore(*s, reason, msg == WM_DESTROY);
                return DefSubclassProc(window, msg, wp, lp);
            }
            if (g_unloading || s->stopped)
                return DefSubclassProc(window, msg, wp, lp);

            if (msg == WM_SHOWWINDOW || msg == WM_ENABLE || msg == WM_DPICHANGED ||
                msg == WM_SIZE || msg == WM_PARENTNOTIFY || msg == WM_WINDOWPOSCHANGED)
            {
                if (msg == WM_SIZE && wp == SIZE_MINIMIZED)
                    Animate(*s, false);
                else if (!s->changing)
                    Queue(s);
            }
            if (g_refreshAccentMessage && msg == g_refreshAccentMessage)
                RemovePropW(window, kAccentPending);
            if (s->styled && !s->changing)
            {
                if (g_refreshAccentMessage && msg == g_refreshAccentMessage)
                {
                    ScopedPresentationActivation guard;
                    if (!g_unloading && g_accentDirty)
                        RefreshWindowsAccent();
                    if (s->styled && s->attached)
                        InvalidateRect(window, nullptr, FALSE);
                    return 0;
                }
                if (msg == WM_DWMCOLORIZATIONCOLORCHANGED || msg == WM_THEMECHANGED ||
                    msg == WM_SYSCOLORCHANGE ||
                    (msg == WM_SETTINGCHANGE && (!wp || wp == SPI_SETHIGHCONTRAST)))
                    ScheduleWindowsAccentRefresh(window);
                if (msg == WM_ERASEBKGND)
                    return TRUE;
                if (msg == WM_PAINT)
                {
                    if (!Paint(*s))
                    {
                        s->abandoned = true;
                        Restore(*s, L"paint");
                    }
                    return 0;
                }
                if (msg == WM_TIMER && s->timer && wp == s->timer)
                {
                    RECT ring = GetEmbeddedCirclePaintBounds(s->layoutDpi);
                    InvalidateRect(window, &ring, FALSE);
                    return 0;
                }
                if (msg == WM_CAPTURECHANGED)
                    s->pressed = false;
                if (msg == WM_LBUTTONDOWN && HitCancel(window, lp))
                {
                    SetCapture(window);
                    s->pressed = GetCapture() == window;
                    return 0;
                }
                if (msg == WM_LBUTTONUP && s->pressed)
                {
                    s->pressed = false;
                    if (GetCapture() == window)
                        ReleaseCapture();
                    Controls current{};
                    bool active;
                    {
                        std::lock_guard lock(mutex);
                        active = s->data.copy && s->data.numeric && !s->stopped;
                    }
                    if (active && s->styled && s->masked && HitCancel(window, lp) &&
                        !LayoutFailure(window, current, &s->controls))
                    {
                        // Restore first. Let the original button perform its
                        // native action, including any cancellation prompt.
                        s->abandoned = true;
                        Restore(*s, L"cancel-click");
                        Controls check{};
                        if (s->attached && !s->stopped && !g_unloading && !s->masked &&
                            !LayoutFailure(window, check, &current))
                            SendMessageW(current.cancel, BM_CLICK, 0, 0);
                    }
                    return 0;
                }
            }
            return DefSubclassProc(window, msg, wp, lp);
        }

        void AttachHere(Ref const &s)
        {
            if (!s || s->attached || s->stopped || g_unloading ||
                s->uiThread != GetCurrentThreadId() ||
                DialogThread(s->host) != s->uiThread)
                return;
            if (SetWindowSubclass(s->host, HostProc, s->token, 0))
            {
                s->attached = true;
                if (s->stopped || g_unloading)
                {
                    if (RemoveWindowSubclass(s->host, HostProc, s->token))
                        s->attached = false;
                    else
                        PostMessageW(s->host, message, s->token, Detach);
                }
            }
        }

        // Marshal the one subclass installation to this known Shell window's
        // owner. The message carries an opaque generation, never a pointer.
        LRESULT CALLBACK OnAttach(int code, WPARAM wp, LPARAM lp)
        {
            CallbackScope scope;
            ScopedPresentationActivation active;
            if (code == HC_ACTION && !g_unloading)
            {
                auto *call = reinterpret_cast<CWPSTRUCT const *>(lp);
                if (call->message == message && call->lParam == Attach)
                    AttachHere(Lookup(call->hwnd, call->wParam));
            }
            return CallNextHookEx(nullptr, code, wp, lp);
        }

        void Install(Ref const &s)
        {
            if (s->uiThread == GetCurrentThreadId())
                AttachHere(s);
            else
            {
                HHOOK install = SetWindowsHookExW(WH_CALLWNDPROC, OnAttach, nullptr, s->uiThread);
                if (!install)
                    return;
                DWORD_PTR result = 0;
                SendMessageTimeoutW(s->host, message, s->token, Attach,
                                    SMTO_ABORTIFHUNG | SMTO_BLOCK, 500, &result);
                UnhookWindowsHookEx(install);
            }
            Wh_Log(L"WPD id=%llu owner-thread attachment=%d", s->token, s->attached.load());
        }

        void Retire(Ref const &s)
        {
            s->stopped = true;
            if (s->attached && GetWindowThreadProcessId(s->host, nullptr) == s->uiThread)
            {
                DWORD_PTR result = 0;
                SendMessageTimeoutW(s->host, message, s->token, Detach,
                                    SMTO_ABORTIFHUNG | SMTO_BLOCK, 500, &result);
                if (s->attached && GetWindowThreadProcessId(s->host, nullptr) == s->uiThread)
                {
                    PostMessageW(s->host, message, s->token, Detach);
                    return;
                }
            }
            Forget(s);
        }

        void Shutdown()
        {
            ready = false;
            // As with ordinary hosts, never release code while a live UI
            // thread can still dispatch its subclass.
            for (;;)
            {
                Ref s;
                {
                    std::lock_guard lock(mutex);
                    if (sessions.empty())
                        break;
                    s = sessions.back();
                }
                Retire(s);
            }
            std::unique_lock lock(callbackMutex);
            callbacksDone.wait(lock, [] { return callbacks == 0; });
        }

        void ObserveInitialize(IActionProgressDialog *dialog, bool approved)
        {
            if (auto old = Find(dialog, &Session::dialog))
            {
                old->stopReason = L"action-restart";
                Retire(old);
            }
            if (!approved || g_unloading)
                return;
            Microsoft::WRL::ComPtr<IActionProgress> action;
            Microsoft::WRL::ComPtr<IProgressDialog> classic;
            if (FAILED(dialog->QueryInterface(IID_PPV_ARGS(&action))) ||
                FAILED(dialog->QueryInterface(IID_IProgressDialog,
                                             reinterpret_cast<void **>(classic.GetAddressOf()))) ||
                !action || !classic)
                return;
            auto s = std::make_shared<Session>();
            s->dialog = dialog;
            s->action = action.Get();
            s->classic = classic.Get();
            std::lock_guard lock(mutex);
            if (!g_unloading)
                sessions.push_back(s);
        }

        void StopSession(Ref const &s, PCWSTR reason);

        void ObserveBegin(IActionProgress *action, SPACTION kind, SPBEGINF flags, bool approved)
        {
            auto s = Find(action, &Session::action);
            if (!s)
                return;
            ScopedPresentationActivation guard;
            if (g_unloading)
                return;
            HWND window = nullptr;
            DWORD tid = 0;
            bool accepted = approved && kind == SPACTION_COPYING &&
                            (flags == SPBEGINF_AUTOTIME || flags == SPBEGINF_NORMAL);
            if (accepted && SUCCEEDED(IUnknown_GetWindow(action, &window)))
                tid = DialogThread(window);
            Ref previous;
            {
                std::lock_guard lock(mutex);
                if (s->stopped || s->finish == Finish::Closing)
                    return;
                ++s->generation;
                s->data = {};
                if (s->finish.exchange(Finish::Working) == Finish::Ended)
                {
                    s->restart = true;
                    s->data.inactiveReason = L"action-reuse";
                }
                if (tid && (!s->host || (s->host == window && s->uiThread == tid)))
                {
                    auto occupied = std::find_if(sessions.begin(), sessions.end(),
                        [&](Ref const &other) { return other != s && other->host == window; });
                    if (occupied != sessions.end() && (*occupied)->finish == Finish::Closing)
                        previous = *occupied;
                    if (occupied == sessions.end())
                    {
                        if (!s->host)
                        {
                            s->host = window;
                            s->uiThread = tid;
                        }
                        s->data.copy = true;
                    }
                }
                accepted = s->data.copy;
            }
            if (previous)
                StopSession(previous, L"action-reuse");
            Wh_Log(L"WPD id=%llu action=%d flags=%lu host=%p verified=%d", s->token,
                   static_cast<int>(kind), flags, window, accepted);
            if (accepted && !s->attached)
                Install(s);
            Queue(s);
        }

        void ObserveLine(IProgressDialog *classic, DWORD line, PCWSTR text)
        {
            auto s = Find(classic, &Session::classic);
            if (!s)
                return;
            // SetLine is a display string. Don't parse, resolve or log paths.
            std::wstring value;
            if (text && wcsnlen(text, 32768) < 32768)
                value = text;
            bool first = false;
            {
                std::lock_guard lock(mutex);
                auto &d = s->data;
                if (!d.copy)
                    return;
                if (s->finish != Finish::Working)
                {
                    d.copy = false;
                    d.inactiveReason = L"action-after-end";
                }
                else if (line != 1 && line != 2)
                {
                    d.copy = false;
                    d.inactiveReason = L"extra-line";
                }
                else
                {
                    auto &dest = line == 1 ? d.file : d.location;
                    first = dest.empty() && !value.empty();
                    dest = std::move(value);
                }
            }
            if (first)
                Wh_Log(L"WPD id=%llu line%lu present", s->token, line);
            Queue(s);
        }

        void ApplyProgress(Ref const &s, ULONGLONG done, ULONGLONG total)
        {
            bool valid = total != 0 && done <= total;
            bool log = false;
            {
                std::lock_guard lock(mutex);
                auto &d = s->data;
                if (!d.copy)
                    return;
                log = d.samples < 3;
                if (log)
                    ++d.samples;
                bool oldNumeric = d.numeric;
                d.numeric = valid;
                d.complete = valid && done == total;
                // Don't round a large, incomplete 64-bit job up to 100%.
                double ratio = !valid ? 0.0 : d.complete ? 100.0 :
                    std::min(99.999999, 100.0 * static_cast<double>(done) /
                                          static_cast<double>(total));
                // The classic stream can send thousands of callbacks a second.
                // Text, theme and host changes have their own refresh events.
                // Keep checking unstyled hosts for delayed native visibility.
                bool same = s->source && s->styled && oldNumeric && valid &&
                            static_cast<int>(d.percent) == static_cast<int>(ratio);
                d.percent = ratio;
                if (same && !log)
                    return;
            }
            if (log)
                Wh_Log(L"WPD id=%llu rangeValid=%d intermediate=%d", s->token,
                       valid, valid && done && done < total);
            Queue(s);
        }

        void ObserveProgress(IActionProgress *action, ULONGLONG done, ULONGLONG total)
        {
            if (auto s = Find(action, &Session::action))
            {
                if (s->finish == Finish::Ended)
                    StopSession(s, L"action-after-end");
                else
                    ApplyProgress(s, done, total);
            }
        }

        void StopSession(Ref const &s, PCWSTR reason)
        {
            // Do not hold the provider's Stop waiting on a window thread.
            // Dialog destruction is also a synchronous cleanup boundary.
            s->stopReason = reason;
            s->stopped = true;
            if (!s->attached || GetWindowThreadProcessId(s->host, nullptr) != s->uiThread)
                Forget(s);
            else
                PostMessageW(s->host, message, s->token, Detach);
        }

        // The provider's operation lifetime and the presentation lifetime
        // diverge here. A successful method return is not a transfer result.
        // Freeze only the last real sample, including partial completion.
        void FinishPresentation(Ref const &s, unsigned generation, Finish next,
                                HRESULT result, PCWSTR failure)
        {
            if (!s || s->stopped || g_unloading || generation != s->generation)
                return;
            bool closing = next == Finish::Closing;
            bool classic = s->step != Step::Direct;
            bool complete;
            {
                std::lock_guard lock(mutex);
                if (s->stopped || g_unloading || s->finish == Finish::Closing)
                    return;
                auto &d = s->data;
                complete = d.complete;
                if (!failure && result != S_OK)
                    failure = closing ? L"stop-failed" : L"action-end-failed";
                if (!failure && (!s->styled || !s->attached || !d.copy || !d.numeric ||
                                 d.file.empty() || d.location.empty()))
                    failure = L"final-ineligible";
                if (!failure && (classic ? (s->step != Step::Active || !s->source) :
                    s->finish != (closing ? Finish::Ended : Finish::Working)))
                    failure = L"final-sequence";
                if (!failure)
                {
                    s->finish = next;
                    if (closing)
                    {
                        // Retire the producer immediately. The UI keeps only
                        // its HWND + token and copied display data until hide.
                        s->action = nullptr;
                        s->dialog = nullptr;
                        s->classic = nullptr;
                        s->source = nullptr;
                    }
                }
                else if (!closing)
                {
                    d = {};
                    d.inactiveReason = failure;
                }
            }
            Wh_Log(L"WPD id=%llu %s hr=0x%08lx hwnd=%p visible=%d full=%d disposition=%s",
                   s->token, classic ? L"classic-stop" : closing ? L"action-stop" : L"action-end",
                   static_cast<unsigned long>(result), s->host,
                   !!IsWindowVisible(s->host), complete, failure ? failure : L"retain");
            if (failure && closing)
                StopSession(s, failure);
            else
                Queue(s);
        }

        HMODULE Origin(void *address)
        {
            HMODULE module = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                   GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<PCWSTR>(address), &module);
            return module;
        }

        bool Provider(HMODULE origin)
        {
            if (!origin || origin != GetModuleHandleW(L"wpdshext.dll"))
                return false;
            wchar_t system[MAX_PATH]{}, path[MAX_PATH]{};
            UINT count = GetSystemDirectoryW(system, ARRAYSIZE(system));
            DWORD length = GetModuleFileNameW(origin, path, ARRAYSIZE(path));
            if (!count || count >= ARRAYSIZE(system) || !length || length >= ARRAYSIZE(path))
                return false;
            return lstrcmpiW(path, (std::wstring(system) + L"\\wpdshext.dll").c_str()) == 0;
        }

        // The WPD worker also uses SPACTION_COPYING for playlist creation.
        // Corroborate the initialization argument against the provider's
        // localized copy resource. Never search captions or match English.
        bool CopyResource(HMODULE provider, PCWSTR title)
        {
            if (!title || !*title)
                return false;
            wchar_t copy[256]{}, other[256]{};
            int n = LoadStringW(provider, 110, copy, ARRAYSIZE(copy));
            if (n <= 0 || n >= 255 || wcscmp(copy, title))
                return false;
            for (UINT id : {111u, 112u, 113u})
            {
                n = LoadStringW(provider, id, other, ARRAYSIZE(other));
                if (n <= 0 || n >= 255 || !wcscmp(copy, other))
                    return false;
            }
            return true;
        }

        // Shell's virtual-file copy worker can display the same window for
        // many unrelated providers. Keep the observed classic dialog local
        // to the calling thread. Compare this key only, never dereference it.
        thread_local IProgressDialog *classicReceiver = nullptr;
        std::atomic<bool> classicReady{};
        CLIPFORMAT sourceFormats[5]{};
        CLIPFORMAT unadvertisedFormat{};

        bool PrepareFormats()
        {
            PCWSTR names[] = {L"WPD NSE", L"WPD NSE PnPDevicePath", L"WPD NSE StoragePUID",
                               L"WPD Storage Attributes", L"Shell IDList Array"};
            for (size_t i = 0; i < ARRAYSIZE(names); ++i)
            {
                sourceFormats[i] = static_cast<CLIPFORMAT>(RegisterClipboardFormatW(names[i]));
                if (!sourceFormats[i])
                    return false;
            }
            unadvertisedFormat = static_cast<CLIPFORMAT>(
                RegisterClipboardFormatW(L"FileOperationStyler.Unadvertised.WPD.1"));
            return unadvertisedFormat != 0;
        }

        // Query the data object Shell itself is associating with this exact
        // dialog. Never open the clipboard, fetch a payload, bind to a device
        // or read file descriptors. The OLE clipboard wrapper can answer by
        // format name alone, even for an unsupported medium. Require it to
        // reject a format that the source has never advertised.
        bool ContentSource(IUnknown *source, Session const &owner)
        {
            // COM can dispatch a nested Stop, new Start or unload. Do not
            // initiate another call after the association has been retired.
            auto current = [&] {
                return !owner.stopped && !g_unloading && classicReceiver == owner.classic;
            };
            Microsoft::WRL::ComPtr<IDataObject> object;
            if (!source || !current() ||
                source->QueryInterface(IID_PPV_ARGS(&object)) != S_OK || !object)
                return false;
            for (CLIPFORMAT format : sourceFormats)
            {
                FORMATETC request{format, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
                if (!format || !current() || object->QueryGetData(&request) != S_OK)
                    return false;
            }
            if (!current())
                return false;
            FORMATETC control{unadvertisedFormat, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
            HRESULT hr = object->QueryGetData(&control);
            return current() && (hr == DV_E_FORMATETC || hr == DV_E_CLIPFORMAT || hr == S_FALSE);
        }

        // The initial non-compact line distinguishes Shell's copy from move.
        // This is corroboration only. The content source is still unproven.
        bool CopyIntro(PCWSTR text)
        {
            HMODULE shell = GetModuleHandleW(L"shell32.dll");
            wchar_t copy[512]{}, move[512]{};
            int n = shell ? LoadStringW(shell, 5978, copy, ARRAYSIZE(copy)) : 0;
            int m = shell ? LoadStringW(shell, 5977, move, ARRAYSIZE(move)) : 0;
            return n > 0 && n < 511 && m > 0 && m < 511 && wcscmp(copy, move) &&
                   text && !wcscmp(copy, text);
        }

        void StopClassic(IProgressDialog *dialog, PCWSTR reason = L"classic-stop")
        {
            if (classicReceiver == dialog)
                classicReceiver = nullptr;
            if (auto s = Find(dialog, &Session::classic); s && s->step != Step::Direct)
                StopSession(s, reason);
        }

        void StartClassic(IProgressDialog *dialog, bool approved)
        {
            if (classicReceiver)
                StopClassic(classicReceiver, L"classic-restart");
            if (approved && !g_unloading && !Find(dialog, &Session::classic))
                classicReceiver = dialog;
        }

        void ClassicLine(IProgressDialog *dialog, DWORD line, PCWSTR text, bool compact,
                         bool shell)
        {
            if (!classicReceiver || classicReceiver != dialog)
                return;
            auto s = Find(dialog, &Session::classic);
            if (!shell || !text || !*text || wcsnlen(text, 32768) == 32768)
            {
                StopClassic(dialog, L"classic-line");
                return;
            }
            if (!s)
            {
                if (line != 2 || compact || !CopyIntro(text))
                {
                    classicReceiver = nullptr;
                    return;
                }
                s = std::make_shared<Session>();
                s->classic = dialog;
                s->step = Step::Item;
                std::lock_guard lock(mutex);
                if (!g_unloading)
                    sessions.push_back(s);
                return;
            }
            // Stage the localized lines in producer-owned storage. The UI
            // sees a pair only after Shell identifies the source for it.
            if (compact && line == 1 && (s->step == Step::Item || s->step == Step::Active))
            {
                s->nextFile = text;
                s->step = Step::Location;
            }
            else if (compact && line == 2 && s->step == Step::Location)
            {
                s->nextLocation = text;
                s->step = Step::Site;
            }
            else
                StopClassic(dialog, L"classic-order");
        }

        void ClassicSite(IUnknown *source, IProgressDialog *dialog, bool shell)
        {
            if (!dialog || classicReceiver != dialog)
                return;
            auto s = Find(dialog, &Session::classic);
            if (!s || s->step == Step::Direct)
                return;
            if (!shell || !source || s->step != Step::Site ||
                (s->source && s->source != source))
            {
                StopClassic(dialog, L"classic-source");
                return;
            }
            ScopedPresentationActivation guard;
            if (g_unloading)
                return;
            s->step = Step::Checking;
            // No registry lock across COM. Query only once per operation.
            bool first = !s->source;
            bool provider = !first || ContentSource(source, *s);
            HWND host = nullptr;
            Ref previous;
            if (provider && !s->stopped && !g_unloading && classicReceiver == dialog &&
                SUCCEEDED(IUnknown_GetWindow(dialog, &host)))
            {
                DWORD tid = DialogThread(host);
                std::lock_guard lock(mutex);
                auto occupied = std::find_if(sessions.begin(), sessions.end(),
                    [&](Ref const &other) { return other != s && other->host == host; });
                if (tid && occupied != sessions.end() && (*occupied)->finish == Finish::Closing)
                    previous = *occupied;
                if (tid && !s->stopped && !g_unloading && classicReceiver == dialog &&
                    s->step == Step::Checking &&
                    (!s->host || (s->host == host && s->uiThread == tid)) &&
                    occupied == sessions.end())
                {
                    if (first)
                    {
                        s->host = host;
                        s->uiThread = tid;
                        s->source = source; // identity comparison only
                    }
                    // Do not label a new item complete using the prior
                    // item's final sample. Wait for fresh native work.
                    if (s->data.complete)
                    {
                        s->data.complete = false;
                        s->data.numeric = false;
                        s->data.percent = 0;
                    }
                    s->data.file = std::move(s->nextFile);
                    s->data.location = std::move(s->nextLocation);
                    s->data.copy = true;
                    s->step = Step::Active;
                }
            }
            if (previous)
                StopSession(previous, L"classic-reuse");
            if (s->step != Step::Active || s->stopped || g_unloading)
            {
                if (!s->stopped && !g_unloading)
                    StopClassic(dialog, provider ? L"classic-owner" : L"classic-provider");
                return;
            }
            if (first)
            {
                Wh_Log(L"FOS-WPD inbound id=%llu source formats verified hwnd=%p", s->token, host);
                Install(s);
            }
            Queue(s);
        }

        enum class SampleOrigin { Shell, Stream, Unknown };

        void ClassicProgress(IProgressDialog *dialog, ULONGLONG done, ULONGLONG total,
                             SampleOrigin caller)
        {
            auto s = Find(dialog, &Session::classic);
            if (!s || s->step == Step::Direct)
                return;
            // A directory or skipped entry can advance Shell's boundary
            // before any stream/site exists. Discard this pair. Never promote
            // the operation until a later item has its own source evidence.
            if (caller == SampleOrigin::Shell && s->step == Step::Site)
            {
                s->nextFile.clear();
                s->nextLocation.clear();
                s->step = Step::Item;
                if (s->source)
                    ApplyProgress(s, 0, 0);
                return;
            }
            if (caller == SampleOrigin::Unknown || s->step != Step::Active || !s->source)
            {
                StopClassic(dialog, L"classic-progress");
                return;
            }
            // File boundary and skipped-work jumps can also be counted by
            // Shell. Keep these values unitless even when they match bytes.
            ApplyProgress(s, done, total);
        }

        using StartFn = HRESULT (STDMETHODCALLTYPE *)(IProgressDialog *, HWND, IUnknown *,
                                                       DWORD, LPCVOID);
        using Progress64Fn = HRESULT (STDMETHODCALLTYPE *)(IProgressDialog *, ULONGLONG, ULONGLONG);
        using StopClassicFn = HRESULT (STDMETHODCALLTYPE *)(IProgressDialog *);
        using SiteFn = HRESULT (WINAPI *)(IUnknown *, IUnknown *);
        StartFn originalStart{};
        Progress64Fn originalProgress64{};
        StopClassicFn originalClassicStop{};
        SiteFn originalSite{};

        bool FromShell(void *address)
        {
            HMODULE origin = Origin(address);
            return origin && origin == GetModuleHandleW(L"shell32.dll");
        }

        HRESULT STDMETHODCALLTYPE StartHook(IProgressDialog *dialog, HWND owner, IUnknown *modeless,
                                            DWORD flags, LPCVOID reserved)
        {
            void *pc = __builtin_return_address(0);
            HRESULT result = originalStart(dialog, owner, modeless, flags, reserved);
            if (classicReady && !g_unloading)
                StartClassic(dialog, result == S_OK && !modeless && !reserved &&
                             flags == PROGDLG_AUTOTIME && FromShell(pc));
            return result;
        }

        HRESULT WINAPI SiteHook(IUnknown *object, IUnknown *site)
        {
            void *pc = __builtin_return_address(0);
            auto *receiver = classicReceiver;
            HRESULT result = originalSite(object, site);
            // The attempt supplies the object pair even when the provider
            // does not implement IObjectWithSite. Preserve its HRESULT.
            if (receiver && site == static_cast<IUnknown *>(receiver) &&
                classicReady && !g_unloading)
            {
                DWORD error = GetLastError();
                ClassicSite(object, receiver, FromShell(pc));
                SetLastError(error);
            }
            return result;
        }

        HRESULT STDMETHODCALLTYPE Progress64Hook(IProgressDialog *dialog, ULONGLONG done,
                                                 ULONGLONG total)
        {
            void *pc = __builtin_return_address(0);
            HRESULT result = originalProgress64(dialog, done, total);
            if (classicReceiver == dialog && classicReady && !g_unloading)
            {
                HMODULE origin = Origin(pc);
                auto caller = SampleOrigin::Unknown;
                if (origin && origin == GetModuleHandleW(L"shell32.dll"))
                    caller = SampleOrigin::Shell;
                else if (origin && origin == GetModuleHandleW(L"windows.storage.dll"))
                    caller = SampleOrigin::Stream;
                ClassicProgress(dialog, done, SUCCEEDED(result) ? total : 0, caller);
            }
            return result;
        }

        HRESULT STDMETHODCALLTYPE ClassicStopHook(IProgressDialog *dialog)
        {
            if (classicReceiver != dialog || !classicReady || g_unloading)
                return originalClassicStop(dialog);
            auto s = Find(dialog, &Session::classic);
            classicReceiver = nullptr;
            PCWSTR failure = L"final-ineligible";
            if (s && s->styled && s->step == Step::Active)
            {
                HWND host = nullptr;
                if (dialog->HasUserCancelled())
                    failure = L"final-cancel";
                else if (FAILED(IUnknown_GetWindow(dialog, &host)) || host != s->host ||
                         DialogThread(host) != s->uiThread)
                    failure = L"final-owner";
                else
                    failure = nullptr;
            }
            HRESULT result = originalClassicStop(dialog);
            if (s && s->step != Step::Direct)
                FinishPresentation(s, 0, Finish::Closing, result, failure);
            return result;
        }

        using InitFn = HRESULT (STDMETHODCALLTYPE *)(IActionProgressDialog *, SPINITF, PCWSTR, PCWSTR);
        using BeginFn = HRESULT (STDMETHODCALLTYPE *)(IActionProgress *, SPACTION, SPBEGINF);
        using LineFn = HRESULT (STDMETHODCALLTYPE *)(IProgressDialog *, DWORD, PCWSTR, BOOL, LPCVOID);
        using ProgressFn = HRESULT (STDMETHODCALLTYPE *)(IActionProgress *, ULONGLONG, ULONGLONG);
        using EndFn = HRESULT (STDMETHODCALLTYPE *)(IActionProgress *);
        using StopFn = HRESULT (STDMETHODCALLTYPE *)(IActionProgressDialog *);
        InitFn originalInit{};
        BeginFn originalBegin{};
        LineFn originalLine{};
        ProgressFn originalProgress{};
        EndFn originalEnd{};
        StopFn originalStop{};

        HRESULT STDMETHODCALLTYPE InitHook(IActionProgressDialog *dialog, SPINITF flags,
                                           PCWSTR title, PCWSTR cancel)
        {
            HMODULE origin = Origin(__builtin_return_address(0));
            HRESULT result = originalInit(dialog, flags, title, cancel);
            if (ready && !g_unloading)
            {
                bool wpd = Provider(origin);
                bool copy = wpd && CopyResource(origin, title);
                if (wpd)
                    Wh_Log(L"FOS-WPD initialize pid=%lu tid=%lu wpd=%d copyResource=%d "
                           L"modal=%d defaultCancel=%d success=%d",
                           GetCurrentProcessId(), GetCurrentThreadId(), wpd, copy,
                           flags == SPINITF_MODAL, !cancel, SUCCEEDED(result));
                ObserveInitialize(dialog, copy && flags == SPINITF_MODAL && !cancel &&
                                          result == S_OK);
            }
            return result;
        }

        HRESULT STDMETHODCALLTYPE BeginHook(IActionProgress *action, SPACTION kind, SPBEGINF flags)
        {
            HMODULE origin = Origin(__builtin_return_address(0));
            HRESULT result = originalBegin(action, kind, flags);
            if (ready && !g_unloading)
            {
                bool wpd = Provider(origin);
                if (wpd)
                    Wh_Log(L"FOS-WPD begin tid=%lu wpd=%d action=%d flags=%lu success=%d",
                           GetCurrentThreadId(), wpd, static_cast<int>(kind), flags, SUCCEEDED(result));
                ObserveBegin(action, kind, flags, wpd && result == S_OK);
            }
            return result;
        }

        HRESULT STDMETHODCALLTYPE LineHook(IProgressDialog *dialog, DWORD line,
                                            PCWSTR text, BOOL compact, LPCVOID reserved)
        {
            void *pc = __builtin_return_address(0);
            HRESULT result = originalLine(dialog, line, text, compact, reserved);
            if (ready && !g_unloading)
            {
                if (classicReceiver == dialog && classicReady)
                    ClassicLine(dialog, line, SUCCEEDED(result) && !reserved ? text : nullptr,
                                !!compact, FromShell(pc));
                else
                    ObserveLine(dialog, line, SUCCEEDED(result) && compact && !reserved ? text : nullptr);
            }
            return result;
        }

        HRESULT STDMETHODCALLTYPE ProgressHook(IActionProgress *action, ULONGLONG done, ULONGLONG total)
        {
            HRESULT result = originalProgress(action, done, total);
            if (ready && !g_unloading)
                ObserveProgress(action, done, SUCCEEDED(result) ? total : 0);
            return result;
        }

        HRESULT STDMETHODCALLTYPE EndHook(IActionProgress *action)
        {
            auto s = ready && !g_unloading ? Find(action, &Session::action) : Ref{};
            unsigned generation = s ? s->generation : 0;
            PCWSTR failure = nullptr;
            if (s && s->styled)
            {
                // Only the live receiver on the producer thread. No COM
                // calls under the registry lock or after Stop has returned.
                BOOL cancelled = FALSE;
                HWND host = nullptr;
                if (action->QueryCancel(&cancelled) != S_OK || cancelled)
                    failure = cancelled ? L"final-cancel" : L"final-status";
                else if (FAILED(IUnknown_GetWindow(action, &host)) || host != s->host ||
                         DialogThread(host) != s->uiThread)
                    failure = L"final-owner";
            }
            else
                failure = L"final-ineligible";
            HRESULT result = originalEnd(action);
            FinishPresentation(s, generation, Finish::Ended, result, failure);
            return result;
        }

        HRESULT STDMETHODCALLTYPE StopHook(IActionProgressDialog *dialog)
        {
            auto s = ready && !g_unloading ? Find(dialog, &Session::dialog) : Ref{};
            unsigned generation = s ? s->generation : 0;
            HRESULT result = originalStop(dialog);
            FinishPresentation(s, generation, Finish::Closing, result, nullptr);
            return result;
        }

        bool Explorer()
        {
            wchar_t path[MAX_PATH]{};
            DWORD len = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
            return len && len < ARRAYSIZE(path) &&
                   lstrcmpiW(PathFindFileNameW(path), L"explorer.exe") == 0;
        }

        template<typename T, typename Interface>
        bool Bind(Interface *object, size_t index, T hook, T *original)
        {
            auto address = (*reinterpret_cast<void ***>(object))[index];
            HMODULE shell = GetModuleHandleW(L"shell32.dll");
            return shell && Origin(address) == shell &&
                   WindhawkUtils::SetFunctionHook(reinterpret_cast<T>(address), hook, original);
        }

        // Read the documented COM vtables of a private unstarted Shell
        // object. No operation, dialog instance, vtable or COM site is modified.
        bool BindMethods()
        {
            Microsoft::WRL::ComPtr<IActionProgress> action;
            Microsoft::WRL::ComPtr<IActionProgressDialog> dialog;
            Microsoft::WRL::ComPtr<IProgressDialog> classic;
            if (FAILED(CoCreateInstance(CLSID_ProgressDialog, nullptr, CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(action.GetAddressOf()))) ||
                FAILED(action.As(&dialog)) ||
                FAILED(action->QueryInterface(IID_IProgressDialog,
                    reinterpret_cast<void **>(classic.GetAddressOf()))))
                return false;
            bool direct = Bind(dialog.Get(), 3, InitHook, &originalInit) &&
                   Bind(dialog.Get(), 4, StopHook, &originalStop) &&
                   Bind(action.Get(), 3, BeginHook, &originalBegin) &&
                   Bind(action.Get(), 4, ProgressHook, &originalProgress) &&
                   Bind(action.Get(), 8, EndHook, &originalEnd) &&
                   Bind(classic.Get(), 10, LineHook, &originalLine);
            // The system Shell uses the Shcore COM helper. A missing optional
            // hook must never disable the working WPD action or ordinary paths.
            HMODULE core = GetModuleHandleW(L"shcore.dll");
            auto site = core ? GetProcAddress(core, "IUnknown_SetSite") : nullptr;
            classicReady = direct && site && PrepareFormats() &&
                Bind(classic.Get(), 3, StartHook, &originalStart) &&
                Bind(classic.Get(), 4, ClassicStopHook, &originalClassicStop) &&
                Bind(classic.Get(), 9, Progress64Hook, &originalProgress64) &&
                WindhawkUtils::SetFunctionHook(reinterpret_cast<SiteFn>(site), SiteHook, &originalSite);
            Wh_Log(L"FOS-WPD inbound hooks ready=%d", classicReady.load());
            return direct;
        }

        void Initialize()
        {
            if (!Explorer() || !Prepare())
                return;
            HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            if (SUCCEEDED(hr) || hr == RPC_E_CHANGED_MODE)
                ready = BindMethods();
            if (SUCCEEDED(hr))
                CoUninitialize();
            Wh_Log(L"FOS-WPD presentation hooks ready=%d", ready.load());
        }
    } // namespace Portable
} // namespace

BOOL Wh_ModInit()
{
    g_unloading.store(false, std::memory_order_release);
    Wh_Log(L"File Operation Styler " WH_MOD_VERSION L" initialization started");

    if (!InitializeCommonControlsSubclassApi())
    {
        return FALSE;
    }

    LoadSettings();

    if (!InitializeProgressCircleUi())
    {
        ShutdownCommonControlsSubclassApi();
        return FALSE;
    }

    SkinTargets targets{};
    if (!ResolveSkinTargets(&targets) || !InstallSkinHooks(targets))
    {
        ShutdownProgressCircleUi();
        ReleaseOwnedSkinTargetModules();
        ShutdownCommonControlsSubclassApi();
        return FALSE;
    }

    Portable::Initialize();
    Wh_Log(L"File Operation Styler " WH_MOD_VERSION L" initialization complete");
    return TRUE;
}

void Wh_ModBeforeUninit()
{
    if (g_unloading.exchange(true, std::memory_order_acq_rel))
    {
        return;
    }

    Wh_Log(L"File Operation Styler " WH_MOD_VERSION L" presentation teardown started");
    {
        std::unique_lock<std::mutex> lock(g_presentationActivationMutex);
        g_presentationActivationCondition.wait(
            lock, []
            { return g_presentationActivations == 0; });
    }
    Portable::Shutdown();
    DestroyAllProgressCircles();
    Wh_Log(L"File Operation Styler " WH_MOD_VERSION L" presentation teardown complete");
}

void Wh_ModUninit()
{
    ShutdownProgressCircleUi();
    {
        std::lock_guard<std::mutex> lock(g_transferSummaryMutex);
        g_transferSummaries.clear();
        ClearOperationDataBindingsLocked();
    }
    ClearSkinState();
    ReleaseOwnedSkinTargetModules();
    ShutdownSharedProgressBridge();
    ShutdownGlassBufferedPaintApi();
    ShutdownDwmApi();
    ShutdownShellMemoryApi();
    ShutdownCommonControlsSubclassApi();
    Wh_Log(L"File Operation Styler " WH_MOD_VERSION L" uninitialization complete");
}

BOOL Wh_ModSettingsChanged(BOOL *bReload)
{
    if (bReload)
    {
        *bReload = TRUE;
    }
    return TRUE;
}

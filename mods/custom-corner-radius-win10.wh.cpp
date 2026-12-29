// ==WindhawkMod==
// @id              custom-corner-radius-win10
// @name            Custom Window Corner Radius (Windows 10)
// @description     Rounds window corners in Windows 10 with a customizable radius, like Windows 11
// @version         2.2
// @author          XE3Y
// @github          https://github.com/AbdullahDS1
// @include         dwm.exe
// @architecture    x86-64
// @compilerOptions -lole32 -lwevtapi -lgdi32 -lversion
// @license         GPL-3.0
// ==/WindhawkMod==

// A Windows 10 port by XE3Y of "Custom Window Corner Radius" by m417z:
// https://windhawk.net/mods/custom-corner-radius
//
// Source code is published under The GNU General Public License v3.0, like
// the original mod.

// ==WindhawkModReadme==
/*
# Custom Window Corner Radius (Windows 10)

Rounds the corners of app windows in Windows 10, which draws them square. Pick
the radius you like, round only some corners, round context menus and
tooltips, or exclude programs.

This Windows 10 port was made by XE3Y. It's based on [Custom Window Corner
Radius](https://windhawk.net/mods/custom-corner-radius) by
[m417z](https://github.com/m417z), and keeps its settings. The original mod
was [originally
submitted](https://github.com/ramensoftware/windhawk-mods/pull/3587) by
[Kanak415](https://github.com/kanak-buet19), and its option for maximized and
snapped windows is based on a
[mod](https://github.com/ramensoftware/windhawk-mods/pull/5022) by [Alexey
Lavrinenko](https://github.com/leshaalexey).

## ⚠ Important usage note ⚠

This mod needs to hook into `dwm.exe` to work. Please navigate to Windhawk's
Settings > Advanced settings > More advanced settings > Process inclusion list,
and make sure that `dwm.exe` is in the list.

## How it works on Windows 10

The Windows 11 mod changes the radius DWM already rounds windows with. The DWM
of Windows 10 has no rounding of its own, so this mod gives each window a
rounded clip inside DWM itself. The window's frame, title bar, buttons and
content are all cut along the same curve, while its shadow is kept. Nothing
is changed inside the programs themselves.

## Notes

- Context menus and drop-down lists use the "Small corner radius" option.
- Standard tooltips can be customized separately with the "Tooltip corner
  radius" option.
- Each window corner can have its own radius with the "Per-corner radius"
  option, for example to round only the top corners.
- Maximized and snapped windows stay square by default, as in Windows 11. The
  "Rounded corners for maximized and snapped windows" option enables rounding
  for them.
- The taskbar, the Start menu, the desktop and full-screen windows are never
  rounded.
- The thin window border is cut along the curve instead of following it, and
  the shadow keeps its square shape.
- If corners look wrong on your system, try turning off "Smooth corners".
- Disabling the mod instantly restores default behavior - no system files are
  modified.
- Made for Windows 10 version 2004 to 22H2. On Windows 11, use the original
  mod instead. This one doesn't load there.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- radius: 12
  $name: Corner radius
  $description: >-
    Corner radius in pixels. Windows 11 uses 8. Use larger values (e.g. 10-20)
    for more rounded corners.

    Set to 0 or -1 to keep windows square, the Windows 10 default.
- perCornerRadius: ""
  $name: Per-corner radius
  $description: >-
    Overrides the radius of each corner, in the order top-left, top-right,
    bottom-right, bottom-left. For example, 8,8,0,0 rounds only the top corners.
- smallRadius: 6
  $name: Small corner radius
  $description: >-
    Corner radius for elements that use a smaller radius, such as context menus
    and drop-down lists. Windows 11 uses 4.

    Set to 0 or -1 to keep them square.
- tooltipRadius: -1
  $name: Tooltip corner radius
  $description: >-
    Corner radius for standard tooltips. Note that this doesn't affect modern
    (UWP) tooltips.

    Set to -1 to leave tooltips unchanged.
- roundMaximizedAndSnapped: none
  $name: Rounded corners for maximized and snapped windows
  $description: >-
    By default, maximized and snapped windows stay square, as in Windows 11.
    This option enables rounding for them using the "Corner radius" value above.
  $options:
  - none: Leave them square
  - snapped: Round snapped windows
  - snappedAndMaximized: Round snapped and maximized windows
- excludedPrograms: [""]
  $name: Excluded programs
  $description: >-
    Windows of these programs stay square.

    Entries can be process names, paths or application IDs, for example:

    mspaint.exe

    C:\Windows\System32\notepad.exe

    Microsoft.WindowsCalculator_8wekyb3d8bbwe!App
- smoothCorners: true
  $name: Smooth corners
  $description: >-
    Draws the curve with anti-aliasing. Turn this off if the corners look
    wrong, to cut them pixel by pixel instead, which looks slightly jagged.
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <initguid.h>  // Must appear before propkey.h

#include <propkey.h>
#include <propsys.h>
#include <winevt.h>
#include <winternl.h>
#include <uxtheme.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class RoundMaximizedAndSnapped {
    none,
    snapped,
    snappedAndMaximized,
};

// Corners are indexed in the order top-left, top-right, bottom-left,
// bottom-right throughout, which is also the order DWM takes them in.
constexpr int kCornerCount = 4;
constexpr int kTopLeft = 0;
constexpr int kTopRight = 1;
constexpr int kBottomLeft = 2;
constexpr int kBottomRight = 3;

struct Settings {
    // Radii in DIPs. Zero or less keeps the corners square.
    int cornerRadius[kCornerCount];
    int smallRadius;
    int tooltipRadius;
    RoundMaximizedAndSnapped roundMaximizedAndSnapped;
    bool smoothCorners;
    // Upper case.
    std::unordered_set<std::wstring> excludedPrograms;
};

// Replaced as a whole when the settings change, so DWM working with one copy
// is never affected by a reload.
std::mutex g_settingsMutex;
std::shared_ptr<const Settings> g_settings;

std::shared_ptr<const Settings> GetSettings() {
    std::lock_guard lock(g_settingsMutex);
    return g_settings;
}

// Bumped on every settings load, so that cached per-window verdicts that
// depend on the settings are recomputed.
std::atomic<int> g_settingsVersion{1};

// Set before the mod unloads: rounded windows get their clip removed.
std::atomic<bool> g_unloading;

////////////////////////////////////////////////////////////////////////////////
// udwm.dll internals
//
// The visual tree DWM builds for each top-level window in Windows 10
// (CTopLevelWindow::Initialize and EnsureClientAreaNode):
//
//   CTopLevelWindow
//     canvas
//       canvas  <- "frame container", clipped by this mod
//         CTopLevelAtlasedRectsVisual (frame images, including the shadow)
//         canvas of the non-client background (title bar, border)
//         caption text, icon, caption buttons
//         canvas
//           canvas
//             CClientArea (the program's own content)
//
// The frame container's coordinates have the window rectangle's top-left
// corner at the origin. CTopLevelWindow::UpdateNCAreaGeometry computes the
// visible rectangle of the window in those coordinates (without the invisible
// resize borders) and passes it to CreateRoundRectRgn, which is where the mod
// picks it up.
//
// The clip keeps everything outside the visible rectangle (the shadow) and
// the visible rectangle minus the corners.

struct {
    // CTopLevelWindow -> CWindowData*.
    size_t windowData;
    // CTopLevelWindow -> the frame container CVisual*.
    size_t frameContainer;
    // CWindowData -> HWND.
    size_t windowDataHwnd;
    // CWindowData -> RECT, the window rectangle in screen coordinates.
    size_t windowDataRect;
    // CVisual -> CVisualProxy*.
    size_t visualProxy;
    // Proxy -> resource, resource -> channel, resource -> handle, and the
    // channel's vtable entry that updates a combined geometry. Zero if
    // unknown, in which case smooth corners aren't available.
    size_t proxyResource;
    size_t resourceChannel;
    size_t resourceHandle;
    size_t channelCombinedGeometryUpdate;
} g_offsets;

using CTopLevelWindow_ValidateVisual_t = HRESULT(WINAPI*)(void* pThis);
CTopLevelWindow_ValidateVisual_t CTopLevelWindow_ValidateVisual_Original;

using CTopLevelWindow_UpdateNCAreaBackground_t = HRESULT(WINAPI*)(void* pThis);
CTopLevelWindow_UpdateNCAreaBackground_t
    CTopLevelWindow_UpdateNCAreaBackground_Original;

using CTopLevelWindow_UpdateNCAreaGeometry_t = HRESULT(WINAPI*)(void* pThis);
CTopLevelWindow_UpdateNCAreaGeometry_t
    CTopLevelWindow_UpdateNCAreaGeometry_Original;

using CTopLevelWindow_Destructor_t = void(WINAPI*)(void* pThis);
CTopLevelWindow_Destructor_t CTopLevelWindow_Destructor_Original;

using CreateRectangleGeometry_t = HRESULT(WINAPI*)(int left,
                                                   int top,
                                                   int width,
                                                   int height,
                                                   void** geometry);
CreateRectangleGeometry_t CreateRectangleGeometry;

using SetRectangle_t = HRESULT(WINAPI*)(void* pThis,
                                        float left,
                                        float top,
                                        float right,
                                        float bottom,
                                        float topLeftX,
                                        float topLeftY,
                                        float topRightX,
                                        float topRightY,
                                        float bottomLeftX,
                                        float bottomLeftY,
                                        float bottomRightX,
                                        float bottomRightY,
                                        bool flag);
SetRectangle_t CRectangleGeometryProxy_SetRectangle;

using CreateCombinedGeometry_t = HRESULT(WINAPI*)(const void* geometry1,
                                                  const void* geometry2,
                                                  int combineMode,
                                                  void** combined);
CreateCombinedGeometry_t CreateCombinedGeometry;

using CreateGeometryFromHRGN_t = HRESULT(WINAPI*)(HRGN region,
                                                  void** geometry);
CreateGeometryFromHRGN_t CreateGeometryFromHRGN;

using SetClip_t = HRESULT(WINAPI*)(void* visualProxy, void* geometry);
SetClip_t CVisualProxy_SetClip;

using Release_t = ULONG(WINAPI*)(void* pThis);
Release_t CBaseObject_Release;

// Only their code is read, to find offsets.
void* CWindowData_IsGhostWindow;
void* CTransitionVisualController_SetAnimationClipRegion;

// The distances from the window rectangle to the visible frame, which leave out
// the invisible resize borders. DWMWA_EXTENDED_FRAME_BOUNDS is computed from
// these.
using GetOutsideMargins_t = void(WINAPI*)(void* pThis, MARGINS* margins);
GetOutsideMargins_t CTopLevelWindow_GetOutsideMargins;

// The addresses of the hooked functions. The hooks are set after the offsets
// are found in their code.
void* g_validateVisualTarget;
void* g_updateNCAreaBackgroundTarget;
void* g_updateNCAreaGeometryTarget;
void* g_destructorTarget;

// The udwm.dll functions the mod uses, in the order of the columns of
// kKnownBuilds.
enum UdwmFunction {
    kValidateVisual,
    kUpdateNCAreaBackground,
    kUpdateNCAreaGeometry,
    kDestructor,
    kCreateRectangleGeometry,
    kSetRectangle,
    kCreateCombinedGeometry,
    kCreateGeometryFromHRGN,
    kSetClip,
    kRelease,
    kIsGhostWindow,
    kSetAnimationClipRegion,
    kGetOutsideMargins,
    kUdwmFunctionCount,
};

// Builds of udwm.dll whose function addresses are known, taken from their
// public symbols. They're used without downloading symbols, which doesn't
// work on some computers. Other builds use the symbols.
struct KnownBuild {
    PCWSTR version;
    DWORD timeDateStamp;
    DWORD sizeOfImage;
    DWORD checkSum;
    DWORD rvas[kUdwmFunctionCount];
};

constexpr KnownBuild kKnownBuilds[] = {
    {L"10.0.19041.6456",
     0x751D7028,
     0xFE000,
     0xFF33D,
     {0x1C900, 0x202F0, 0x211B0, 0x178D8, 0x20720, 0x3DCC0, 0x93754, 0x21790,
      0x33D10, 0x17C34, 0x34FE4, 0x33CB0, 0x3C264}},
    {L"10.0.19041.7940",
     0x8631CA45,
     0xFF000,
     0xFC6B5,
     {0x1C990, 0x20380, 0x21240, 0x17968, 0x207B0, 0x3DE40, 0x93D24, 0x21820,
      0x33DA0, 0x17CC4, 0x35074, 0x33D40, 0x3C3E4}},
};

// Where each function's address goes, in the order of UdwmFunction.
void** UdwmFunctionSlot(int function) {
    switch (function) {
        case kValidateVisual:
            return &g_validateVisualTarget;
        case kUpdateNCAreaBackground:
            return &g_updateNCAreaBackgroundTarget;
        case kUpdateNCAreaGeometry:
            return &g_updateNCAreaGeometryTarget;
        case kDestructor:
            return &g_destructorTarget;
        case kCreateRectangleGeometry:
            return reinterpret_cast<void**>(&CreateRectangleGeometry);
        case kSetRectangle:
            return reinterpret_cast<void**>(
                &CRectangleGeometryProxy_SetRectangle);
        case kCreateCombinedGeometry:
            return reinterpret_cast<void**>(&CreateCombinedGeometry);
        case kCreateGeometryFromHRGN:
            return reinterpret_cast<void**>(&CreateGeometryFromHRGN);
        case kSetClip:
            return reinterpret_cast<void**>(&CVisualProxy_SetClip);
        case kRelease:
            return reinterpret_cast<void**>(&CBaseObject_Release);
        case kIsGhostWindow:
            return &CWindowData_IsGhostWindow;
        case kSetAnimationClipRegion:
            return &CTransitionVisualController_SetAnimationClipRegion;
        case kGetOutsideMargins:
            return reinterpret_cast<void**>(
                &CTopLevelWindow_GetOutsideMargins);
    }
    return nullptr;
}

// Fills in the function addresses if udwm.dll is one of kKnownBuilds.
bool ResolveFromKnownBuilds(HMODULE module) {
    auto* base = reinterpret_cast<const BYTE*>(module);
    auto* dosHeader = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto* ntHeaders =
        reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dosHeader->e_lfanew);
    if (dosHeader->e_magic != IMAGE_DOS_SIGNATURE ||
        ntHeaders->Signature != IMAGE_NT_SIGNATURE) {
        return false;
    }

    const KnownBuild* build = nullptr;
    for (const auto& knownBuild : kKnownBuilds) {
        if (ntHeaders->FileHeader.TimeDateStamp == knownBuild.timeDateStamp &&
            ntHeaders->OptionalHeader.SizeOfImage == knownBuild.sizeOfImage &&
            ntHeaders->OptionalHeader.CheckSum == knownBuild.checkSum) {
            build = &knownBuild;
            break;
        }
    }

    if (!build) {
        return false;
    }

    // Every address must be in executable code.
    auto isInCode = [ntHeaders](DWORD rva) {
        const IMAGE_SECTION_HEADER* section = IMAGE_FIRST_SECTION(ntHeaders);
        for (WORD i = 0; i < ntHeaders->FileHeader.NumberOfSections;
             i++, section++) {
            if ((section->Characteristics & IMAGE_SCN_MEM_EXECUTE) &&
                rva >= section->VirtualAddress &&
                rva < section->VirtualAddress + section->Misc.VirtualSize) {
                return true;
            }
        }
        return false;
    };

    for (DWORD rva : build->rvas) {
        if (!isInCode(rva)) {
            Wh_Log(L"Known build %s has an address outside the code",
                   build->version);
            return false;
        }
    }

    for (int i = 0; i < kUdwmFunctionCount; i++) {
        *UdwmFunctionSlot(i) = const_cast<BYTE*>(base) + build->rvas[i];
    }

    Wh_Log(L"Using the built-in addresses of udwm.dll %s", build->version);
    return true;
}

// The combine modes of MIL geometries.
constexpr UINT kCombineModeUnion = 0;
constexpr UINT kCombineModeExclude = 3;

// Searches `size` bytes from `start` for `pattern`, where -1 matches any byte.
// Returns the match, or nullptr if there's no match or more than one.
const BYTE* FindUniquePattern(const void* start,
                              size_t size,
                              const std::vector<int>& pattern) {
    const BYTE* p = static_cast<const BYTE*>(start);
    const BYTE* found = nullptr;
    for (size_t i = 0; i + pattern.size() <= size; i++) {
        bool match = true;
        for (size_t j = 0; j < pattern.size(); j++) {
            if (pattern[j] != -1 && p[i + j] != pattern[j]) {
                match = false;
                break;
            }
        }

        if (match) {
            if (found) {
                return nullptr;
            }
            found = p + i;
        }
    }
    return found;
}

DWORD ReadDword(const BYTE* p) {
    DWORD value;
    memcpy(&value, p, sizeof(value));
    return value;
}

// Finds the offsets of the members the mod uses in the code of functions that
// use them. Returns false if any of the required ones can't be found, which
// means the udwm.dll build isn't one the mod knows.
bool FindOffsets() {
    // mov rax, [rsi+windowData]; movups xmm0, [rax+windowDataRect]
    const BYTE* p = FindUniquePattern(
        g_updateNCAreaGeometryTarget, 0x200,
        {0x48, 0x8B, 0x86, -1, -1, -1, -1, 0x0F, 0x10, 0x40, -1});
    if (!p) {
        Wh_Log(L"Window data pattern wasn't found");
        return false;
    }
    g_offsets.windowData = ReadDword(p + 3);
    g_offsets.windowDataRect = p[10];

    // The same member, loaded at the start of UpdateNCAreaBackground:
    // mov rax, [rcx+windowData]
    p = FindUniquePattern(
        g_updateNCAreaBackgroundTarget, 0x40,
        {0x48, 0x8B, 0x81, -1, -1, -1, -1});
    if (!p || ReadDword(p + 3) != g_offsets.windowData) {
        Wh_Log(L"Window data offset couldn't be confirmed");
        return false;
    }

    // Inserting the non-client background canvas into the frame container:
    // mov rcx, [rsi+frameContainer]; mov r9b, 1; mov rdx, [r15];
    // add rcx, 0x20
    p = FindUniquePattern(
        g_updateNCAreaBackgroundTarget, 0x600,
        {0x48, 0x8B, 0x8E, -1, -1, -1, -1, 0x41, 0xB1, 0x01, 0x49, 0x8B, 0x17,
         0x48, 0x83, 0xC1, 0x20});
    if (!p) {
        Wh_Log(L"Frame container pattern wasn't found");
        return false;
    }
    g_offsets.frameContainer = ReadDword(p + 3);

    // GetPropW(this->hwnd, L"ImmersiveGhostWindow"): mov rcx, [rcx+hwnd]
    // Falls back to the offset of Windows 10 2004-22H2.
    p = CWindowData_IsGhostWindow
            ? FindUniquePattern(CWindowData_IsGhostWindow, 0x10,
                                {0x48, 0x8B, 0x49, -1})
            : nullptr;
    if (p) {
        g_offsets.windowDataHwnd = p[3];
    } else {
        Wh_Log(L"HWND pattern wasn't found, using the default offset");
        g_offsets.windowDataHwnd = 0x28;
    }

    // CVisualProxy::SetClip(visual->proxy, ...): mov rcx, [rsi+proxy]; call
    // Falls back to the offset of Windows 10 2004-22H2.
    p = CTransitionVisualController_SetAnimationClipRegion
            ? FindUniquePattern(
                  CTransitionVisualController_SetAnimationClipRegion, 0x60,
                  {0x48, 0x8B, 0x4E, -1, 0xE8})
            : nullptr;
    if (p) {
        g_offsets.visualProxy = p[3];
    } else {
        Wh_Log(L"Visual proxy pattern wasn't found, using the default offset");
        g_offsets.visualProxy = 0x10;
    }

    if (g_offsets.windowData >= 0x1000 || g_offsets.frameContainer >= 0x1000 ||
        g_offsets.windowDataHwnd >= 0x200 ||
        g_offsets.windowDataRect >= 0x200 || g_offsets.visualProxy >= 0x100) {
        Wh_Log(L"Unexpected offsets");
        return false;
    }

    // Optional, for smooth corners. ResourceHelper::CreateCombinedGeometry
    // always sends the intersect mode to the compositor:
    // mov r8d, 1; mov rax, [rbx+resource]; mov rcx, [rax+channel];
    // mov edx, [rax+handle]; mov rax, [rcx]; mov rax, [rax+update]
    if (CreateCombinedGeometry) {
        p = FindUniquePattern(
            (void*)CreateCombinedGeometry, 0x118,
            {0x41, 0xB8, 0x01, 0x00, 0x00, 0x00, 0x48, 0x8B, 0x43, -1, 0x48,
             0x8B, 0x48, -1, 0x8B, 0x50, -1, 0x48, 0x8B, 0x01, 0x48, 0x8B, 0x80,
             -1, -1, -1, -1});
        if (p) {
            size_t update = ReadDword(p + 23);
            if (update < 0x1000 && update % sizeof(void*) == 0) {
                g_offsets.proxyResource = p[9];
                g_offsets.resourceChannel = p[13];
                g_offsets.resourceHandle = p[16];
                g_offsets.channelCombinedGeometryUpdate = update;
            }
        }
    }
    if (!g_offsets.channelCombinedGeometryUpdate) {
        Wh_Log(L"Combined geometry pattern wasn't found, smooth corners "
               L"aren't available");
    }

    Wh_Log(L"Offsets: windowData=%zx frameContainer=%zx hwnd=%zx rect=%zx "
           L"proxy=%zx combined=%zx",
           g_offsets.windowData, g_offsets.frameContainer,
           g_offsets.windowDataHwnd, g_offsets.windowDataRect,
           g_offsets.visualProxy, g_offsets.channelCombinedGeometryUpdate);
    return true;
}

template <typename T>
T MemberAt(const void* object, size_t offset) {
    return *reinterpret_cast<const T*>(static_cast<const BYTE*>(object) +
                                       offset);
}

void* GetWindowData(void* topLevelWindow) {
    return MemberAt<void*>(topLevelWindow, g_offsets.windowData);
}

////////////////////////////////////////////////////////////////////////////////
// Geometry

// Releases a udwm object when it goes out of scope.
class ProxyPtr {
   public:
    ProxyPtr() = default;
    ~ProxyPtr() {
        if (m_ptr) {
            CBaseObject_Release(m_ptr);
        }
    }

    ProxyPtr(const ProxyPtr&) = delete;
    ProxyPtr& operator=(const ProxyPtr&) = delete;

    void* get() const { return m_ptr; }
    void** put() { return &m_ptr; }
    void* detach() {
        void* ptr = m_ptr;
        m_ptr = nullptr;
        return ptr;
    }

   private:
    void* m_ptr = nullptr;
};

UINT GetProxyHandle(void* proxy) {
    void* resource = MemberAt<void*>(proxy, g_offsets.proxyResource);
    return resource ? MemberAt<UINT>(resource, g_offsets.resourceHandle) : 0;
}

// Changes the combine mode of a combined geometry created by
// ResourceHelper::CreateCombinedGeometry, which only intersects, by sending the
// same update with another mode.
HRESULT SetCombineMode(void* combined,
                       UINT mode,
                       void* geometry1,
                       void* geometry2) {
    void* resource = MemberAt<void*>(combined, g_offsets.proxyResource);
    if (!resource) {
        return E_UNEXPECTED;
    }

    void* channel = MemberAt<void*>(resource, g_offsets.resourceChannel);
    UINT handle = MemberAt<UINT>(resource, g_offsets.resourceHandle);
    UINT handle1 = GetProxyHandle(geometry1);
    UINT handle2 = GetProxyHandle(geometry2);
    if (!channel || !handle || !handle1 || !handle2) {
        return E_UNEXPECTED;
    }

    using CombinedGeometryUpdate_t =
        HRESULT(WINAPI*)(void* channel, UINT handle, UINT mode,
                         UINT geometry1, UINT geometry2);
    void** vtable = *static_cast<void***>(channel);
    auto update = (CombinedGeometryUpdate_t)
        vtable[g_offsets.channelCombinedGeometryUpdate / sizeof(void*)];
    return update(channel, handle, mode, handle1, handle2);
}

HRESULT CreateRect(const RECT& rect, void** geometry) {
    *geometry = nullptr;
    return CreateRectangleGeometry(rect.left, rect.top,
                                   rect.right - rect.left,
                                   rect.bottom - rect.top, geometry);
}

// The outside of `visible` within `outer`, plus `visible` with rounded
// corners, anti-aliased.
HRESULT CreateSmoothClip(const RECT& visible,
                         const RECT& outer,
                         const float radii[kCornerCount],
                         void** clip) {
    *clip = nullptr;

    ProxyPtr rounded;
    HRESULT hr = CreateRect(visible, rounded.put());
    if (FAILED(hr)) {
        return hr;
    }

    hr = CRectangleGeometryProxy_SetRectangle(
        rounded.get(), static_cast<float>(visible.left),
        static_cast<float>(visible.top), static_cast<float>(visible.right),
        static_cast<float>(visible.bottom), radii[kTopLeft], radii[kTopLeft],
        radii[kTopRight], radii[kTopRight], radii[kBottomLeft],
        radii[kBottomLeft], radii[kBottomRight], radii[kBottomRight], false);
    if (FAILED(hr)) {
        return hr;
    }

    ProxyPtr square;
    hr = CreateRect(visible, square.put());
    if (FAILED(hr)) {
        return hr;
    }

    ProxyPtr outside;
    hr = CreateRect(outer, outside.put());
    if (FAILED(hr)) {
        return hr;
    }

    ProxyPtr ring;
    hr = CreateCombinedGeometry(outside.get(), square.get(), kCombineModeExclude,
                                ring.put());
    if (FAILED(hr)) {
        return hr;
    }

    hr = SetCombineMode(ring.get(), kCombineModeExclude, outside.get(),
                        square.get());
    if (FAILED(hr)) {
        return hr;
    }

    ProxyPtr result;
    hr = CreateCombinedGeometry(ring.get(), rounded.get(), kCombineModeUnion,
                                result.put());
    if (FAILED(hr)) {
        return hr;
    }

    hr = SetCombineMode(result.get(), kCombineModeUnion, ring.get(),
                        rounded.get());
    if (FAILED(hr)) {
        return hr;
    }

    *clip = result.detach();
    return S_OK;
}

HRGN CreateRegionFromRects(std::vector<RECT>* rects) {
    if (rects->empty()) {
        return nullptr;
    }

    std::sort(rects->begin(), rects->end(), [](const RECT& a, const RECT& b) {
        return a.top != b.top ? a.top < b.top : a.left < b.left;
    });

    RECT bounds = rects->front();
    for (const RECT& rect : *rects) {
        UnionRect(&bounds, &bounds, &rect);
    }

    DWORD rectsSize = static_cast<DWORD>(rects->size() * sizeof(RECT));
    std::vector<BYTE> buffer(sizeof(RGNDATAHEADER) + rectsSize);
    auto* data = reinterpret_cast<RGNDATA*>(buffer.data());
    data->rdh.dwSize = sizeof(RGNDATAHEADER);
    data->rdh.iType = RDH_RECTANGLES;
    data->rdh.nCount = static_cast<DWORD>(rects->size());
    data->rdh.nRgnSize = rectsSize;
    data->rdh.rcBound = bounds;
    memcpy(data->Buffer, rects->data(), rectsSize);

    return ExtCreateRegion(nullptr, static_cast<DWORD>(buffer.size()), data);
}

// `outer` minus the part of each corner of `visible` that lies outside a
// quarter circle of that corner's radius, cut one pixel row at a time.
HRGN CreateJaggedClipRegion(const RECT& visible,
                            const RECT& outer,
                            const float radii[kCornerCount]) {
    HRGN region =
        CreateRectRgn(outer.left, outer.top, outer.right, outer.bottom);
    if (!region) {
        return nullptr;
    }

    for (int corner = 0; corner < kCornerCount; corner++) {
        double radius = radii[corner];
        if (radius < 1) {
            continue;
        }

        bool left = corner == kTopLeft || corner == kBottomLeft;
        bool top = corner == kTopLeft || corner == kTopRight;

        std::vector<RECT> rects;
        int rows = static_cast<int>(std::ceil(radius));
        for (int row = 0; row < rows; row++) {
            // Vertical distance from the circle's center to the middle of the
            // row, and how far the circle is from the edge at that height.
            double dy = radius - (row + 0.5);
            if (dy <= 0) {
                break;
            }
            double inset = radius - std::sqrt(radius * radius - dy * dy);
            int cut = static_cast<int>(std::lround(inset));
            if (cut <= 0) {
                // The rows below are closer to the circle's center.
                break;
            }

            int y = top ? visible.top + row : visible.bottom - 1 - row;
            int x = left ? visible.left : visible.right - cut;
            rects.push_back(RECT{x, y, x + cut, y + 1});
        }

        if (HRGN cutout = CreateRegionFromRects(&rects)) {
            CombineRgn(region, region, cutout, RGN_DIFF);
            DeleteObject(cutout);
        }
    }

    return region;
}

HRESULT CreateJaggedClip(const RECT& visible,
                         const RECT& outer,
                         const float radii[kCornerCount],
                         void** clip) {
    *clip = nullptr;

    HRGN region = CreateJaggedClipRegion(visible, outer, radii);
    if (!region) {
        return E_OUTOFMEMORY;
    }

    HRESULT hr = CreateGeometryFromHRGN(region, clip);
    DeleteObject(region);
    return hr;
}

////////////////////////////////////////////////////////////////////////////////
// Which windows get which radius

enum class WindowKind {
    none,
    normal,
    small,
    tooltip,
};

// Shell surfaces and helper windows that are never rounded.
bool IsClassIgnored(PCWSTR className) {
    static const PCWSTR kIgnoredClasses[] = {
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"Progman",
        L"WorkerW",
        L"NotifyIconOverflowWindow",
        L"Windows.UI.Core.CoreWindow",
        L"MultitaskingViewFrame",
        L"TaskSwitcherWnd",
        L"ForegroundStaging",
        L"XamlExplorerHostIslandWindow",
        L"Shell_InputSwitchTopLevelWindow",
        L"SysShadow",
        L"IME",
        L"MSCTFIME UI",
        L"Dwm",
        L"Ghost",
        L"SnapAssistFlyout",
        L"LockScreenControllerProxyWindow",
    };

    for (PCWSTR ignored : kIgnoredClasses) {
        if (_wcsicmp(className, ignored) == 0) {
            return true;
        }
    }
    return false;
}

WindowKind GetWindowKindByClass(HWND hwnd) {
    WCHAR className[64];
    if (!GetClassName(hwnd, className, ARRAYSIZE(className))) {
        return WindowKind::none;
    }

    if (_wcsicmp(className, L"tooltips_class32") == 0) {
        return WindowKind::tooltip;
    }

    // Popup menus and drop-down lists, the elements Windows 11 gives the small
    // radius.
    if (wcscmp(className, L"#32768") == 0 ||
        _wcsicmp(className, L"ComboLBox") == 0) {
        return WindowKind::small;
    }

    if (IsClassIgnored(className)) {
        return WindowKind::none;
    }

    return WindowKind::normal;
}

typedef struct _SYSTEM_PROCESS_ID_INFORMATION {
    HANDLE ProcessId;
    UNICODE_STRING ImageName;
} SYSTEM_PROCESS_ID_INFORMATION;

// The image path of a process in NT form, e.g.
// \Device\HarddiskVolume3\Windows\System32\notepad.exe. Unlike
// QueryFullProcessImageName, this needs no handle to the process, which dwm.exe
// can't get for most processes.
std::wstring GetProcessImageNtPath(DWORD processId) {
    using NtQuerySystemInformation_t =
        LONG(NTAPI*)(ULONG systemInformationClass, PVOID systemInformation,
                     ULONG systemInformationLength, PULONG returnLength);
    static NtQuerySystemInformation_t pNtQuerySystemInformation = []() {
        HMODULE ntdll = GetModuleHandle(L"ntdll.dll");
        return ntdll ? (NtQuerySystemInformation_t)GetProcAddress(
                           ntdll, "NtQuerySystemInformation")
                     : nullptr;
    }();
    if (!pNtQuerySystemInformation) {
        return std::wstring{};
    }

    constexpr ULONG kSystemProcessIdInformation = 88;
    constexpr LONG kStatusInfoLengthMismatch = 0xC0000004;

    SYSTEM_PROCESS_ID_INFORMATION info{
        .ProcessId = (HANDLE)(ULONG_PTR)processId,
    };

    // An empty ImageName makes the call report the size it needs.
    LONG status = pNtQuerySystemInformation(kSystemProcessIdInformation, &info,
                                            sizeof(info), nullptr);
    if (status != kStatusInfoLengthMismatch) {
        return std::wstring{};
    }

    std::wstring path(info.ImageName.MaximumLength / sizeof(WCHAR), L'\0');
    info.ImageName.Buffer = path.data();
    info.ImageName.Length = 0;

    status = pNtQuerySystemInformation(kSystemProcessIdInformation, &info,
                                       sizeof(info), nullptr);
    if (status < 0) {
        return std::wstring{};
    }

    path.resize(info.ImageName.Length / sizeof(WCHAR));
    return path;
}

// Turns \Device\HarddiskVolume3\Windows\... into C:\Windows\..., or returns an
// empty string if no drive letter maps to the device.
std::wstring NtPathToDosPath(const std::wstring& ntPath) {
    WCHAR drives[512];
    DWORD len = GetLogicalDriveStrings(ARRAYSIZE(drives), drives);
    if (!len || len > ARRAYSIZE(drives)) {
        return std::wstring{};
    }

    for (PCWSTR drive = drives; *drive; drive += wcslen(drive) + 1) {
        WCHAR driveName[] = {drive[0], L':', L'\0'};
        WCHAR target[MAX_PATH];
        if (!QueryDosDevice(driveName, target, ARRAYSIZE(target))) {
            continue;
        }

        size_t targetLen = wcslen(target);
        if (ntPath.length() > targetLen && ntPath[targetLen] == L'\\' &&
            _wcsnicmp(ntPath.c_str(), target, targetLen) == 0) {
            return driveName + ntPath.substr(targetLen);
        }
    }

    return std::wstring{};
}

// The AppUserModelID explicitly set on a window. It's what identifies packaged
// apps, whose windows belong to a shared host process. shell32 is resolved on
// demand to keep it out of dwm.exe unless exclusions are actually used.
std::wstring GetWindowAppId(HWND hWnd) {
    using SHGetPropertyStoreForWindow_t =
        HRESULT(WINAPI*)(HWND hwnd, REFIID riid, void** ppv);
    static SHGetPropertyStoreForWindow_t pSHGetPropertyStoreForWindow = []() {
        HMODULE shell32 = LoadLibraryEx(L"shell32.dll", nullptr,
                                        LOAD_LIBRARY_SEARCH_SYSTEM32);
        return shell32 ? (SHGetPropertyStoreForWindow_t)GetProcAddress(
                             shell32, "SHGetPropertyStoreForWindow")
                       : nullptr;
    }();

    std::wstring result;
    if (!pSHGetPropertyStoreForWindow) {
        return result;
    }

    IPropertyStore* propertyStore;
    HRESULT hr =
        pSHGetPropertyStoreForWindow(hWnd, IID_PPV_ARGS(&propertyStore));
    if (FAILED(hr)) {
        return result;
    }

    PROPVARIANT pv;
    PropVariantInit(&pv);
    hr = propertyStore->GetValue(PKEY_AppUserModel_ID, &pv);
    if (SUCCEEDED(hr)) {
        if (pv.vt == VT_LPWSTR && pv.pwszVal) {
            result = pv.pwszVal;
        }
        PropVariantClear(&pv);
    }

    propertyStore->Release();
    return result;
}

void MakeUpper(std::wstring* str) {
    LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, str->data(),
                  static_cast<int>(str->length()), str->data(),
                  static_cast<int>(str->length()), nullptr, nullptr, 0);
}

bool IsWindowExcluded(HWND hWnd, const Settings& settings) {
    if (settings.excludedPrograms.empty()) {
        return false;
    }

    DWORD dwProcessId = 0;
    GetWindowThreadProcessId(hWnd, &dwProcessId);

    std::wstring processPathUpper;
    if (dwProcessId) {
        std::wstring ntPath = GetProcessImageNtPath(dwProcessId);
        processPathUpper = NtPathToDosPath(ntPath);
        if (processPathUpper.empty()) {
            // Without a drive letter no configured path can match, but the
            // last component is still the file name.
            processPathUpper = std::move(ntPath);
        }
        MakeUpper(&processPathUpper);
    }

    if (!processPathUpper.empty()) {
        if (settings.excludedPrograms.contains(processPathUpper)) {
            return true;
        }

        size_t fileNamePos = processPathUpper.rfind(L'\\');
        if (fileNamePos != std::wstring::npos) {
            std::wstring fileNameUpper =
                processPathUpper.substr(fileNamePos + 1);
            if (!fileNameUpper.empty() &&
                settings.excludedPrograms.contains(fileNameUpper)) {
                return true;
            }
        }
    }

    std::wstring appIdUpper = GetWindowAppId(hWnd);
    MakeUpper(&appIdUpper);
    return !appIdUpper.empty() &&
           settings.excludedPrograms.contains(appIdUpper);
}

UINT GetWindowDpi(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND hwnd);
    static GetDpiForWindow_t pGetDpiForWindow = []() {
        HMODULE user32 = GetModuleHandle(L"user32.dll");
        return user32 ? (GetDpiForWindow_t)GetProcAddress(user32,
                                                          "GetDpiForWindow")
                      : nullptr;
    }();

    UINT dpi = pGetDpiForWindow ? pGetDpiForWindow(hwnd) : 0;
    return dpi ? dpi : 96;
}

bool IsWindowSnapped(HWND hwnd) {
    using IsWindowArranged_t = BOOL(WINAPI*)(HWND hwnd);
    static IsWindowArranged_t pIsWindowArranged = []() {
        HMODULE user32 = GetModuleHandle(L"user32.dll");
        return user32 ? (IsWindowArranged_t)GetProcAddress(user32,
                                                           "IsWindowArranged")
                      : nullptr;
    }();

    return pIsWindowArranged && pIsWindowArranged(hwnd);
}

////////////////////////////////////////////////////////////////////////////////
// Per-window state

struct WindowEntry {
    HWND hwnd = nullptr;

    // Verdicts that only change with the settings.
    int settingsVersion = 0;
    WindowKind kind = WindowKind::none;
    bool excluded = false;

    // Whether DWM updated the frame of the window since the mod loaded, whether
    // it draws a frame for the window, and how far the visible rectangle it
    // computed for the frame is from each edge of the window rectangle (the
    // invisible resize borders). Kept as distances so that they stay right
    // when the window is resized.
    bool frameKnown = false;
    bool hasFrame = false;
    RECT frameInsets{};

    // The clip the mod set, if any.
    bool clipped = false;
    void* clipProxy = nullptr;
    RECT clipRect{};
    float clipRadii[kCornerCount]{};
    bool clipSmooth = false;
};

// Only used from DWM's thread in practice; the mutex keeps it safe regardless.
// Entries hold no pointers that are ever dereferenced, so a stale entry is
// harmless.
std::mutex g_windowsMutex;
std::unordered_map<void*, WindowEntry> g_windows;

// Windows that have a clip the mod set, for unloading.
std::atomic<int> g_clippedCount;

// Returns the entry of a window, reset if the object now belongs to another
// window. Must be called with g_windowsMutex held.
WindowEntry& GetEntry(void* topLevelWindow, HWND hwnd) {
    WindowEntry& entry = g_windows[topLevelWindow];
    if (entry.hwnd != hwnd) {
        if (entry.clipped) {
            g_clippedCount--;
        }
        entry = WindowEntry{};
        entry.hwnd = hwnd;
    }
    return entry;
}

// The rectangle to round, in frame container coordinates, and the radius of
// each corner in pixels. Returns false if the window should be square.
bool GetDesiredClip(const WindowEntry& entry,
                    const Settings& settings,
                    const RECT& windowRect,
                    const RECT* outsideInsets,
                    RECT* visible,
                    float radii[kCornerCount]) {
    if (entry.excluded) {
        return false;
    }

    HWND hwnd = entry.hwnd;
    int radiiDip[kCornerCount];
    switch (entry.kind) {
        case WindowKind::normal: {
            // Windows DWM draws a frame for, and windows with a frame that
            // draw it themselves. Until DWM updates the frame, where the
            // visible rectangle is isn't known.
            if (!entry.frameKnown) {
                return false;
            }
            if (!entry.hasFrame) {
                LONG style = GetWindowLong(hwnd, GWL_STYLE);
                if ((style & WS_CHILD) ||
                    !((style & WS_CAPTION) == WS_CAPTION ||
                      (style & WS_THICKFRAME))) {
                    return false;
                }
            }
            std::copy(settings.cornerRadius,
                      settings.cornerRadius + kCornerCount, radiiDip);
            break;
        }

        case WindowKind::small:
            std::fill(radiiDip, radiiDip + kCornerCount, settings.smallRadius);
            break;

        case WindowKind::tooltip:
            std::fill(radiiDip, radiiDip + kCornerCount,
                      settings.tooltipRadius);
            break;

        case WindowKind::none:
            return false;
    }

    if (std::all_of(radiiDip, radiiDip + kCornerCount,
                    [](int r) { return r <= 0; })) {
        return false;
    }

    int width = windowRect.right - windowRect.left;
    int height = windowRect.bottom - windowRect.top;
    if (width <= 0 || height <= 0) {
        return false;
    }

    // Leave out the invisible resize borders, which are part of the window
    // rectangle on Windows 10.
    *visible = RECT{0, 0, width, height};
    const RECT* insets = nullptr;
    if (outsideInsets) {
        insets = outsideInsets;
    } else if (entry.hasFrame && entry.kind == WindowKind::normal) {
        insets = &entry.frameInsets;
    }
    if (insets) {
        visible->left += insets->left;
        visible->top += insets->top;
        visible->right -= insets->right;
        visible->bottom -= insets->bottom;
    }

    if (entry.kind == WindowKind::normal) {
        HMONITOR monitor =
            MonitorFromRect(&windowRect, MONITOR_DEFAULTTONEAREST);
        MONITORINFO monitorInfo{.cbSize = sizeof(monitorInfo)};
        bool hasMonitor = monitor && GetMonitorInfo(monitor, &monitorInfo);

        bool maximized = IsZoomed(hwnd);
        if (maximized) {
            if (settings.roundMaximizedAndSnapped !=
                RoundMaximizedAndSnapped::snappedAndMaximized) {
                return false;
            }

            // Maximized windows extend past the work area by their invisible
            // borders. Round what's on the screen.
            if (hasMonitor) {
                RECT workArea = monitorInfo.rcWork;
                OffsetRect(&workArea, -windowRect.left, -windowRect.top);
                IntersectRect(visible, visible, &workArea);
            }
        } else {
            if (IsWindowSnapped(hwnd) &&
                settings.roundMaximizedAndSnapped ==
                    RoundMaximizedAndSnapped::none) {
                return false;
            }

            // Full-screen windows, such as videos and games.
            if (hasMonitor) {
                RECT screenVisible = *visible;
                OffsetRect(&screenVisible, windowRect.left, windowRect.top);
                const RECT& m = monitorInfo.rcMonitor;
                if (screenVisible.left <= m.left &&
                    screenVisible.top <= m.top &&
                    screenVisible.right >= m.right &&
                    screenVisible.bottom >= m.bottom) {
                    return false;
                }
            }
        }
    }

    if (IsRectEmpty(visible)) {
        return false;
    }

    float scale = GetWindowDpi(hwnd) / 96.0f;
    float maxRadius = std::min(visible->right - visible->left,
                               visible->bottom - visible->top) /
                      2.0f;
    bool any = false;
    for (int i = 0; i < kCornerCount; i++) {
        float radius =
            radiiDip[i] > 0 ? std::round(radiiDip[i] * scale) : 0.0f;
        radius = std::min(radius, maxRadius);
        if (radius >= 1) {
            radii[i] = radius;
            any = true;
        } else {
            radii[i] = 0;
        }
    }

    return any;
}

void RemoveClip(WindowEntry& entry, void* proxy) {
    if (!entry.clipped) {
        return;
    }

    // Only if the proxy is still the one the clip was set on. A new proxy
    // starts without a clip.
    if (proxy && proxy == entry.clipProxy) {
        HRESULT hr = CVisualProxy_SetClip(proxy, nullptr);
        if (FAILED(hr)) {
            Wh_Log(L"Removing the clip failed: %08X", hr);
        }
    }

    entry.clipped = false;
    entry.clipProxy = nullptr;
    g_clippedCount--;
}

void UpdateWindowClip(void* topLevelWindow) {
    void* windowData = GetWindowData(topLevelWindow);
    if (!windowData) {
        return;
    }

    HWND hwnd = MemberAt<HWND>(windowData, g_offsets.windowDataHwnd);
    void* container =
        MemberAt<void*>(topLevelWindow, g_offsets.frameContainer);
    void* proxy =
        container ? MemberAt<void*>(container, g_offsets.visualProxy) : nullptr;
    if (!hwnd || !proxy) {
        return;
    }

    std::lock_guard lock(g_windowsMutex);
    WindowEntry& entry = GetEntry(topLevelWindow, hwnd);

    if (g_unloading) {
        RemoveClip(entry, proxy);
        return;
    }

    // Minimized windows aren't shown, and their geometry is meaningless.
    if (IsIconic(hwnd)) {
        return;
    }

    auto settings = GetSettings();
    if (!settings) {
        return;
    }

    int settingsVersion = g_settingsVersion;
    if (entry.settingsVersion != settingsVersion) {
        entry.settingsVersion = settingsVersion;
        entry.kind = GetWindowKindByClass(hwnd);
        entry.excluded = entry.kind != WindowKind::none &&
                         IsWindowExcluded(hwnd, *settings);
    }

    RECT windowRect = MemberAt<RECT>(windowData, g_offsets.windowDataRect);

    // The same distances DWMWA_EXTENDED_FRAME_BOUNDS uses.
    RECT outsideInsets;
    bool hasOutsideInsets = false;
    if (CTopLevelWindow_GetOutsideMargins) {
        MARGINS margins{};
        CTopLevelWindow_GetOutsideMargins(topLevelWindow, &margins);
        int width = windowRect.right - windowRect.left;
        int height = windowRect.bottom - windowRect.top;
        if (margins.cxLeftWidth >= 0 && margins.cxRightWidth >= 0 &&
            margins.cyTopHeight >= 0 && margins.cyBottomHeight >= 0 &&
            margins.cxLeftWidth + margins.cxRightWidth < width &&
            margins.cyTopHeight + margins.cyBottomHeight < height) {
            outsideInsets = RECT{margins.cxLeftWidth, margins.cyTopHeight,
                                 margins.cxRightWidth, margins.cyBottomHeight};
            hasOutsideInsets = true;
        }
    }

    RECT visible;
    float radii[kCornerCount];
    if (!GetDesiredClip(entry, *settings, windowRect,
                        hasOutsideInsets ? &outsideInsets : nullptr, &visible,
                        radii)) {
        RemoveClip(entry, proxy);
        return;
    }

    bool smooth =
        settings->smoothCorners && g_offsets.channelCombinedGeometryUpdate;

    if (entry.clipped && entry.clipProxy == proxy &&
        EqualRect(&entry.clipRect, &visible) &&
        std::equal(radii, radii + kCornerCount, entry.clipRadii) &&
        entry.clipSmooth == smooth) {
        return;
    }

    // Room for the shadow around the visible rectangle, which the clip keeps.
    int margin = MulDiv(256, GetWindowDpi(hwnd), 96);
    RECT outer = visible;
    InflateRect(&outer, margin, margin);

    ProxyPtr clip;
    HRESULT hr = smooth ? CreateSmoothClip(visible, outer, radii, clip.put())
                        : CreateJaggedClip(visible, outer, radii, clip.put());
    if (SUCCEEDED(hr)) {
        hr = CVisualProxy_SetClip(proxy, clip.get());
    }

    if (FAILED(hr)) {
        Wh_Log(L"Setting the clip of hwnd=%p failed: %08X", hwnd, hr);
        RemoveClip(entry, proxy);
        return;
    }

    if (!entry.clipped) {
        g_clippedCount++;
        Wh_Log(L"Rounded hwnd=%p kind=%d frame=%d rect=(%d,%d,%d,%d) "
               L"radius=%.0f smooth=%d",
               hwnd, static_cast<int>(entry.kind), entry.hasFrame,
               visible.left, visible.top, visible.right, visible.bottom,
               radii[kTopLeft], smooth);
    }
    entry.clipped = true;
    entry.clipProxy = proxy;
    entry.clipRect = visible;
    std::copy(radii, radii + kCornerCount, entry.clipRadii);
    entry.clipSmooth = smooth;
}

////////////////////////////////////////////////////////////////////////////////
// Hooks

// The window UpdateNCAreaBackground is running for on this thread, whether its
// UpdateNCAreaGeometry is running, and the visible rectangle it computed.
thread_local void* t_ncWindow;
thread_local bool t_ncInGeometry;
thread_local bool t_ncRectCaptured;
thread_local RECT t_ncRect;

using CreateRoundRectRgn_t = decltype(&CreateRoundRectRgn);
CreateRoundRectRgn_t CreateRoundRectRgn_Original;
HRGN WINAPI CreateRoundRectRgn_Hook(int x1,
                                    int y1,
                                    int x2,
                                    int y2,
                                    int w,
                                    int h) {
    // The first rounded region UpdateNCAreaGeometry creates is the visible
    // rectangle, one pixel larger to the right and bottom, as rounded
    // rectangle regions leave those edges out.
    if (t_ncInGeometry && !t_ncRectCaptured) {
        t_ncRectCaptured = true;
        t_ncRect = RECT{x1, y1, x2 - 1, y2 - 1};
    }

    return CreateRoundRectRgn_Original(x1, y1, x2, y2, w, h);
}

HRESULT WINAPI CTopLevelWindow_UpdateNCAreaGeometry_Hook(void* pThis) {
    bool prevInGeometry = t_ncInGeometry;
    t_ncInGeometry = pThis == t_ncWindow;
    HRESULT hr = CTopLevelWindow_UpdateNCAreaGeometry_Original(pThis);
    t_ncInGeometry = prevInGeometry;
    return hr;
}

HRESULT WINAPI CTopLevelWindow_UpdateNCAreaBackground_Hook(void* pThis) {
    void* prevWindow = t_ncWindow;
    t_ncWindow = pThis;
    t_ncRectCaptured = false;

    HRESULT hr = CTopLevelWindow_UpdateNCAreaBackground_Original(pThis);

    bool captured = t_ncRectCaptured;
    RECT rect = t_ncRect;
    t_ncWindow = prevWindow;
    t_ncRectCaptured = false;

    void* windowData = SUCCEEDED(hr) ? GetWindowData(pThis) : nullptr;
    HWND hwnd = windowData
                    ? MemberAt<HWND>(windowData, g_offsets.windowDataHwnd)
                    : nullptr;
    if (hwnd) {
        RECT windowRect = MemberAt<RECT>(windowData, g_offsets.windowDataRect);
        int width = windowRect.right - windowRect.left;
        int height = windowRect.bottom - windowRect.top;
        RECT insets{rect.left, rect.top, width - rect.right,
                    height - rect.bottom};

        std::lock_guard lock(g_windowsMutex);
        WindowEntry& entry = GetEntry(pThis, hwnd);
        // UpdateNCAreaBackground computes the frame geometry whenever the
        // window has a DWM frame.
        if (!entry.frameKnown) {
            Wh_Log(L"Frame of hwnd=%p: captured=%d insets=(%d,%d,%d,%d)", hwnd,
                   captured, insets.left, insets.top, insets.right,
                   insets.bottom);
        }
        entry.frameKnown = true;
        entry.hasFrame = captured && !IsRectEmpty(&rect) && insets.left >= 0 &&
                         insets.top >= 0 && insets.right >= 0 &&
                         insets.bottom >= 0 && insets.left + insets.right < width &&
                         insets.top + insets.bottom < height;
        if (entry.hasFrame) {
            entry.frameInsets = insets;
        }
    }

    return hr;
}

HRESULT WINAPI CTopLevelWindow_ValidateVisual_Hook(void* pThis) {
    static std::atomic<bool> logged;
    if (!logged.exchange(true)) {
        Wh_Log(L"ValidateVisual hook is active");
    }

    HRESULT hr = CTopLevelWindow_ValidateVisual_Original(pThis);
    UpdateWindowClip(pThis);
    return hr;
}

void WINAPI CTopLevelWindow_Destructor_Hook(void* pThis) {
    {
        std::lock_guard lock(g_windowsMutex);
        auto it = g_windows.find(pThis);
        if (it != g_windows.end()) {
            if (it->second.clipped) {
                g_clippedCount--;
            }
            g_windows.erase(it);
        }
    }

    CTopLevelWindow_Destructor_Original(pThis);
}

////////////////////////////////////////////////////////////////////////////////
// Settings loading

// Parses four comma-separated integers, given clockwise from the top-left
// corner, into `radii`. Leaves `radii` unchanged on failure.
bool ParseCornerRadii(PCWSTR text, int radii[kCornerCount]) {
    constexpr int kCornerIndex[kCornerCount] = {kTopLeft, kTopRight,
                                                kBottomRight, kBottomLeft};

    int values[kCornerCount];
    PCWSTR p = text;
    for (int i = 0; i < kCornerCount; i++) {
        PWSTR end;
        values[kCornerIndex[i]] = wcstol(p, &end, 10);
        if (end == p) {
            return false;
        }

        while (iswspace(*end)) {
            end++;
        }

        if (*end != (i < kCornerCount - 1 ? L',' : L'\0')) {
            return false;
        }

        p = end + 1;
    }

    std::copy(values, values + kCornerCount, radii);
    return true;
}

void LoadSettings() {
    auto settings = std::make_shared<Settings>();

    // Windows 10 windows are square, so "keep the original radius" (-1) means
    // no rounding.
    int radius = std::max(Wh_GetIntSetting(L"radius"), 0);

    int cornerRadius[kCornerCount] = {-1, -1, -1, -1};
    PCWSTR perCornerRadius = Wh_GetStringSetting(L"perCornerRadius");
    if (*perCornerRadius && !ParseCornerRadii(perCornerRadius, cornerRadius)) {
        Wh_Log(L"Invalid per-corner radius: %s", perCornerRadius);
    }
    Wh_FreeStringSetting(perCornerRadius);

    // Corners left negative follow "Corner radius".
    for (int i = 0; i < kCornerCount; i++) {
        settings->cornerRadius[i] =
            cornerRadius[i] >= 0 ? cornerRadius[i] : radius;
    }

    settings->smallRadius = Wh_GetIntSetting(L"smallRadius");
    settings->tooltipRadius = Wh_GetIntSetting(L"tooltipRadius");

    PCWSTR roundMaximizedAndSnapped =
        Wh_GetStringSetting(L"roundMaximizedAndSnapped");
    settings->roundMaximizedAndSnapped = RoundMaximizedAndSnapped::none;
    if (wcscmp(roundMaximizedAndSnapped, L"snapped") == 0) {
        settings->roundMaximizedAndSnapped = RoundMaximizedAndSnapped::snapped;
    } else if (wcscmp(roundMaximizedAndSnapped, L"snappedAndMaximized") == 0) {
        settings->roundMaximizedAndSnapped =
            RoundMaximizedAndSnapped::snappedAndMaximized;
    }
    Wh_FreeStringSetting(roundMaximizedAndSnapped);

    settings->smoothCorners = Wh_GetIntSetting(L"smoothCorners");

    for (int i = 0;; i++) {
        PCWSTR program = Wh_GetStringSetting(L"excludedPrograms[%d]", i);

        bool hasProgram = *program;
        if (hasProgram) {
            std::wstring programUpper = program;
            MakeUpper(&programUpper);
            settings->excludedPrograms.insert(std::move(programUpper));
        }

        Wh_FreeStringSetting(program);

        if (!hasProgram) {
            break;
        }
    }

    {
        std::lock_guard lock(g_settingsMutex);
        g_settings = std::move(settings);
    }

    g_settingsVersion++;
}

////////////////////////////////////////////////////////////////////////////////
// Mod lifetime

bool IsWindows11OrNewer() {
    using RtlGetVersion_t = LONG(WINAPI*)(OSVERSIONINFOW*);
    HMODULE ntdll = GetModuleHandle(L"ntdll.dll");
    auto pRtlGetVersion =
        ntdll ? (RtlGetVersion_t)GetProcAddress(ntdll, "RtlGetVersion")
              : nullptr;
    OSVERSIONINFOW info{.dwOSVersionInfoSize = sizeof(info)};
    if (!pRtlGetVersion || pRtlGetVersion(&info) != 0) {
        return false;
    }

    return info.dwMajorVersion > 10 ||
           (info.dwMajorVersion == 10 && info.dwBuildNumber >= 22000);
}

// Returns true if at least two Dwminit warnings (Level=3) were logged in the
// Application event log within the last 60 seconds. DWM logs warnings here when
// it crashes and is restarted by the session manager, so repeated warnings are
// a strong signal that something in the desktop pipeline is unstable.
bool HasMultipleDwminitWarningsInLastMinute() {
    const WCHAR* queryPath = L"Application";
    const WCHAR* query =
        L"*[System[Provider[@Name='Dwminit'] and (Level=3) and "
        L"TimeCreated[timediff(@SystemTime) <= 60000]]]";

    EVT_HANDLE queryHandle =
        EvtQuery(nullptr, queryPath, query, EvtQueryChannelPath);
    if (!queryHandle) {
        Wh_Log(L"EvtQuery failed with error: %u", GetLastError());
        return false;
    }

    EVT_HANDLE events[2] = {};
    DWORD returned = 0;
    constexpr DWORD kTimeout = 1000;
    BOOL ok =
        EvtNext(queryHandle, ARRAYSIZE(events), events, kTimeout, 0, &returned);
    if (!ok && GetLastError() != ERROR_NO_MORE_ITEMS) {
        Wh_Log(L"EvtNext failed with error: %u", GetLastError());
    }
    for (DWORD i = 0; i < returned; i++) {
        EvtClose(events[i]);
    }

    EvtClose(queryHandle);
    return ok && returned >= ARRAYSIZE(events);
}

// dwm.exe's notification window turns WM_SYSCOLORCHANGE into an internal
// settings-change message that marks every window dirty, so the next frame
// validates all of them again.
void RequestDwmRefresh() {
    HWND hDwm = FindWindow(L"Dwm", nullptr);
    if (!hDwm) {
        Wh_Log(L"DWM notification window wasn't found");
        return;
    }

    PostMessage(hDwm, WM_SYSCOLORCHANGE, 0, 0);
}

void LogModuleVersion(HMODULE module) {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileName(module, path, ARRAYSIZE(path))) {
        return;
    }

    DWORD size = GetFileVersionInfoSize(path, nullptr);
    std::vector<BYTE> data(size);
    VS_FIXEDFILEINFO* info = nullptr;
    UINT infoSize = 0;
    if (!size || !GetFileVersionInfo(path, 0, size, data.data()) ||
        !VerQueryValue(data.data(), L"\\", (void**)&info, &infoSize) ||
        !info) {
        Wh_Log(L"%s: version unknown", path);
        return;
    }

    Wh_Log(L"%s: %u.%u.%u.%u", path, HIWORD(info->dwFileVersionMS),
           LOWORD(info->dwFileVersionMS), HIWORD(info->dwFileVersionLS),
           LOWORD(info->dwFileVersionLS));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    Wh_Log(L"Loaded in process %u", GetCurrentProcessId());

    if (IsWindows11OrNewer()) {
        Wh_Log(L"Windows 11 rounds windows itself, use the original mod");
        return FALSE;
    }

    // Skip the event log query unless the previous init is recent.
    FILETIME nowFt;
    GetSystemTimeAsFileTime(&nowFt);
    ULONGLONG now =
        ((ULONGLONG)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
    ULONGLONG lastInitTime = 0;
    Wh_GetBinaryValue(L"lastInitTime", &lastInitTime, sizeof(lastInitTime));
    Wh_SetBinaryValue(L"lastInitTime", &now, sizeof(now));

    constexpr ULONGLONG kOneMinute = 60 * 10000000ULL;
    if (now - lastInitTime <= kOneMinute &&
        HasMultipleDwminitWarningsInLastMinute()) {
        Wh_Log(L"Refusing to load: multiple recent Dwminit warnings");
        return FALSE;
    }

    LoadSettings();

    HMODULE udwm = GetModuleHandle(L"udwm.dll");
    if (!udwm) {
        Wh_Log(L"udwm.dll isn't loaded");
        return FALSE;
    }

    LogModuleVersion(udwm);

    // Builds the mod knows don't need symbols. Other builds need them, and
    // every symbol is optional so that the missing ones can be reported by
    // name below.
    bool resolved = ResolveFromKnownBuilds(udwm);
    if (!resolved) {
        WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
            {
                {LR"(public: virtual long __cdecl CTopLevelWindow::ValidateVisual(void))"},
                &g_validateVisualTarget,
                nullptr,
                true,
            },
            {
                {LR"(private: long __cdecl CTopLevelWindow::UpdateNCAreaBackground(void))"},
                &g_updateNCAreaBackgroundTarget,
                nullptr,
                true,
            },
            {
                {LR"(private: long __cdecl CTopLevelWindow::UpdateNCAreaGeometry(void))"},
                &g_updateNCAreaGeometryTarget,
                nullptr,
                true,
            },
            {
                {LR"(protected: virtual __cdecl CTopLevelWindow::~CTopLevelWindow(void))",
                 LR"(public: virtual __cdecl CTopLevelWindow::~CTopLevelWindow(void))"},
                &g_destructorTarget,
                nullptr,
                true,
            },
            {
                {LR"(public: static long __cdecl ResourceHelper::CreateRectangleGeometry(int,int,int,int,class CRectangleGeometryProxy * *))"},
                &CreateRectangleGeometry,
                nullptr,
                true,
            },
            {
                {LR"(public: long __cdecl CRectangleGeometryProxy::SetRectangle(float,float,float,float,float,float,float,float,float,float,float,float,bool))"},
                &CRectangleGeometryProxy_SetRectangle,
                nullptr,
                true,
            },
            {
                {LR"(public: static long __cdecl ResourceHelper::CreateCombinedGeometry(class CBaseGeometryProxy const *,class CBaseGeometryProxy const *,enum MilCombineMode::Enum,class CCombinedGeometryProxy * *))"},
                &CreateCombinedGeometry,
                nullptr,
                true,
            },
            {
                {LR"(public: static long __cdecl ResourceHelper::CreateGeometryFromHRGN(struct HRGN__ *,class CRgnGeometryProxy * *))"},
                &CreateGeometryFromHRGN,
                nullptr,
                true,
            },
            {
                {LR"(public: long __cdecl CVisualProxy::SetClip(class CBaseGeometryProxy *))"},
                &CVisualProxy_SetClip,
                nullptr,
                true,
            },
            {
                {LR"(public: unsigned long __cdecl CBaseObject::Release(void))",
                 LR"(public: virtual unsigned long __cdecl CBaseObject::Release(void))"},
                &CBaseObject_Release,
                nullptr,
                true,
            },
            {
                {LR"(public: bool __cdecl CWindowData::IsGhostWindow(struct HWND__ * *)const )",
                 LR"(public: bool __cdecl CWindowData::IsGhostWindow(struct HWND__ * *)const)",
                 LR"(public: bool __cdecl CWindowData::IsGhostWindow(struct HWND__ * *))"},
                &CWindowData_IsGhostWindow,
                nullptr,
                true,
            },
            {
                {LR"(protected: long __cdecl CTransitionVisualController::_SetAnimationClipRegion(class CVisual *,struct tagRECT const *))",
                 LR"(private: long __cdecl CTransitionVisualController::_SetAnimationClipRegion(class CVisual *,struct tagRECT const *))"},
                &CTransitionVisualController_SetAnimationClipRegion,
                nullptr,
                true,
            },
            {
                {LR"(public: void __cdecl CTopLevelWindow::GetOutsideMargins(struct _MARGINS *))"},
                &CTopLevelWindow_GetOutsideMargins,
                nullptr,
                true,
            },
        };

        if (!WindhawkUtils::HookSymbols(udwm, udwmDllHooks,
                                        ARRAYSIZE(udwmDllHooks))) {
            Wh_Log(L"Loading the symbols of udwm.dll failed. Turn on "
                   L"\"Debug logging\" in the mod's Advanced tab to see why, "
                   L"and check that Windhawk can download symbols from "
                   L"msdl.microsoft.com");
            return FALSE;
        }
    }

    // Functions the mod can't work without, then the ones it can do without.
    struct {
        const void* address;
        PCWSTR name;
        bool required;
    } symbolChecks[] = {
        {g_validateVisualTarget, L"CTopLevelWindow::ValidateVisual", true},
        {g_updateNCAreaBackgroundTarget,
         L"CTopLevelWindow::UpdateNCAreaBackground", true},
        {g_updateNCAreaGeometryTarget, L"CTopLevelWindow::UpdateNCAreaGeometry",
         true},
        {(void*)CreateRectangleGeometry,
         L"ResourceHelper::CreateRectangleGeometry", true},
        {(void*)CreateGeometryFromHRGN,
         L"ResourceHelper::CreateGeometryFromHRGN", true},
        {(void*)CVisualProxy_SetClip, L"CVisualProxy::SetClip", true},
        {(void*)CBaseObject_Release, L"CBaseObject::Release", true},
        {g_destructorTarget, L"CTopLevelWindow::~CTopLevelWindow", false},
        {(void*)CRectangleGeometryProxy_SetRectangle,
         L"CRectangleGeometryProxy::SetRectangle", false},
        {(void*)CreateCombinedGeometry,
         L"ResourceHelper::CreateCombinedGeometry", false},
        {CWindowData_IsGhostWindow, L"CWindowData::IsGhostWindow", false},
        {CTransitionVisualController_SetAnimationClipRegion,
         L"CTransitionVisualController::_SetAnimationClipRegion", false},
        {(void*)CTopLevelWindow_GetOutsideMargins,
         L"CTopLevelWindow::GetOutsideMargins", false},
    };

    bool missingRequired = false;
    for (const auto& check : symbolChecks) {
        if (!check.address) {
            Wh_Log(L"Missing %s symbol: %s",
                   check.required ? L"required" : L"optional", check.name);
            missingRequired |= check.required;
        }
    }

    if (missingRequired) {
        Wh_Log(L"Required udwm.dll functions weren't found");
        return FALSE;
    }

    // Smooth corners need both of these.
    if (!CRectangleGeometryProxy_SetRectangle) {
        CreateCombinedGeometry = nullptr;
    }

    // The hooks aren't set yet, so the code read here is the original code.
    if (!FindOffsets()) {
        Wh_Log(L"Unsupported udwm.dll version");
        return FALSE;
    }

    struct {
        void* target;
        void* hook;
        void** original;
        PCWSTR name;
    } hooks[] = {
        {g_validateVisualTarget, (void*)CTopLevelWindow_ValidateVisual_Hook,
         (void**)&CTopLevelWindow_ValidateVisual_Original,
         L"CTopLevelWindow::ValidateVisual"},
        {g_updateNCAreaBackgroundTarget,
         (void*)CTopLevelWindow_UpdateNCAreaBackground_Hook,
         (void**)&CTopLevelWindow_UpdateNCAreaBackground_Original,
         L"CTopLevelWindow::UpdateNCAreaBackground"},
        {g_updateNCAreaGeometryTarget,
         (void*)CTopLevelWindow_UpdateNCAreaGeometry_Hook,
         (void**)&CTopLevelWindow_UpdateNCAreaGeometry_Original,
         L"CTopLevelWindow::UpdateNCAreaGeometry"},
    };

    for (const auto& hook : hooks) {
        if (!Wh_SetFunctionHook(hook.target, hook.hook, hook.original)) {
            Wh_Log(L"Hooking %s failed", hook.name);
            return FALSE;
        }
    }

    // Without this hook, a window's entry is only dropped when the window is
    // used again by another window at the same address.
    if (g_destructorTarget &&
        !Wh_SetFunctionHook(g_destructorTarget,
                            (void*)CTopLevelWindow_Destructor_Hook,
                            (void**)&CTopLevelWindow_Destructor_Original)) {
        Wh_Log(L"Hooking CTopLevelWindow::~CTopLevelWindow failed");
    }

    HMODULE gdi32 = GetModuleHandle(L"gdi32.dll");
    auto pCreateRoundRectRgn =
        gdi32 ? (CreateRoundRectRgn_t)GetProcAddress(gdi32,
                                                     "CreateRoundRectRgn")
              : nullptr;
    if (!pCreateRoundRectRgn ||
        !WindhawkUtils::SetFunctionHook(pCreateRoundRectRgn,
                                        CreateRoundRectRgn_Hook,
                                        &CreateRoundRectRgn_Original)) {
        Wh_Log(L"Hooking CreateRoundRectRgn failed");
        return FALSE;
    }

    Wh_Log(L"Initialized");
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    RequestDwmRefresh();
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    LoadSettings();
    RequestDwmRefresh();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    // Let DWM remove the clips while the hooks are still in place. Windows
    // that aren't validated in time, such as hidden ones, keep their clip
    // until DWM rebuilds them. It's plain data held by DWM, so that's
    // harmless.
    g_unloading = true;
    RequestDwmRefresh();

    for (int i = 0; i < 50 && g_clippedCount > 0; i++) {
        Sleep(20);
    }

    Wh_Log(L"Clipped windows left: %d", g_clippedCount.load());
}

void Wh_ModUninit() {
    Wh_Log(L">");
}

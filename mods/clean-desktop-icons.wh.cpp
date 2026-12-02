// ==WindhawkMod==
// @id              clean-desktop-icons
// @name            Clean Desktop Icons
// @description     Hide labels, arrows, shields and overlays on desktop icons, plus hover effects, tiles, shadows, group backgrounds, layout lock and auto-hide
// @version         1.0.0
// @author          Yunus Oztürk
// @github          https://github.com/yoztuerk
// @include         explorer.exe
// @compilerOptions -lcomctl32 -lgdi32 -lshell32 -lshlwapi -lole32 -luuid -ladvapi32 -luxtheme
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Clean Desktop Icons

Everything here applies to the **desktop only** — File Explorer windows are
not affected. Every feature has its own toggle.

**Hide things**
* Text labels (optionally shown again for the icon under the mouse).
* Shortcut arrows, UAC shields, the "shared" badge, cloud sync badges
  (OneDrive, Dropbox, ...) and any other overlays.
* The blue hover/selection boxes.

**Looks**
* Icons not under the mouse can be dimmed and/or grayscale.
* Uniform rounded tiles behind every icon.
* Drop shadow or glow under icons.
* Group backgrounds: icons sitting next to each other share one rounded
  background panel, so every cluster of icons reads as a group. Panels
  follow the icons when you move them.

**Behaviour**
* Lock layout: remembers where your icons are and puts them back after a
  game or display change shuffles them.
* Auto-hide: icons fade out when the desktop is idle and fade back in when
  you move the mouse over it.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- hideLabels: true
  $name: Hide icon labels
- labelsOnHover: false
  $name: Show label of the icon under the mouse
  $description: With labels hidden, still show the name of the hovered/selected icon
- hideShortcutArrows: true
  $name: Hide shortcut arrows
- hideUacShields: true
  $name: Hide UAC shields
  $description: The blue/yellow shield on shortcuts to apps that run as administrator
- hideSharedOverlay: false
  $name: Hide "shared" overlay
  $description: The people/hand badge on shared items
- hideCloudOverlays: false
  $name: Hide cloud sync status
  $description: OneDrive, Dropbox, Google Drive, iCloud and similar sync badges
- hideOtherOverlays: false
  $name: Hide other overlays
  $description: Anything else apps add, e.g. encryption (Enhanced Storage), Git/SVN status
- hideSelection: false
  $name: Hide hover and selection boxes
  $description: No highlight rectangle when hovering or selecting icons
- inactiveStyle: normal
  $name: Icons not under the mouse
  $options:
  - normal: Normal
  - dim: Dimmed
  - grayscale: Grayscale
  - both: Dimmed and grayscale
- inactiveOpacity: 55
  $name: Dimmed opacity (%)
- tiles: false
  $name: Uniform icon tiles
  $description: Draw a rounded tile behind every icon
- tileColor: "#FFFFFF"
  $name: Tile color
- tileOpacity: 18
  $name: Tile opacity (%)
- tileRadius: 24
  $name: Tile corner radius (% of tile size)
- tilePadding: 6
  $name: Tile padding (px)
- shadowStyle: none
  $name: Icon shadow
  $options:
  - none: None
  - shadow: Drop shadow
  - glow: Glow
- shadowOpacity: 60
  $name: Shadow/glow opacity (%)
- shadowSize: 4
  $name: Shadow/glow size (px)
- glowColor: "#FFFFFF"
  $name: Glow color
- groupBackgrounds: false
  $name: Group backgrounds
  $description: Icons next to each other share one rounded background panel
- groupColor: "#FFFFFF"
  $name: Group background color
- groupOpacity: 14
  $name: Group background opacity (%)
- groupRadius: 14
  $name: Group corner radius (px)
- groupPadding: 9
  $name: Space around icons (px)
  $description: Gap between the icons and the edge of their group's background
- groupMinSize: 1
  $name: Smallest group
  $description: Icons in a cluster smaller than this get no background (1 = every icon gets one)
- lockLayout: false
  $name: Lock icon layout
  $description: Remember icon positions and restore them after a game or display change rearranges them
- autoHide: false
  $name: Auto-hide icons
  $description: Fade icons out when the desktop is idle; move the mouse over the desktop to bring them back
- autoHideDelay: 10
  $name: Auto-hide after (seconds)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <commoncontrols.h>
#include <uxtheme.h>
#include <math.h>
#include <stdint.h>
#include <string>
#include <unordered_map>
#include <windhawk_utils.h>
#include <vector>

#ifndef GIL_CHECKSHIELD
#define GIL_CHECKSHIELD 0x0200
#endif
#ifndef GIL_SHIELD
#define GIL_SHIELD 0x0200
#endif

// ===========================================================================
// Settings
// ===========================================================================

enum InactiveStyle { IS_Normal, IS_Dim, IS_Gray, IS_Both };
enum ShadowStyle { SS_None, SS_Shadow, SS_Glow };

struct Settings {
    bool hideLabels;
    bool labelsOnHover;
    bool hideShortcutArrows;
    bool hideUacShields;
    bool hideSharedOverlay;
    bool hideCloudOverlays;
    bool hideOtherOverlays;
    bool hideSelection;
    int inactiveStyle;
    int inactiveOpacity;
    bool tiles;
    COLORREF tileColor;
    int tileOpacity;
    int tileRadius;
    int tilePadding;
    int shadowStyle;
    int shadowOpacity;
    int shadowSize;
    COLORREF glowColor;
    bool groupBackgrounds;
    COLORREF groupColor;
    int groupOpacity;
    int groupRadius;
    int groupPadding;
    int groupMinSize;
    bool lockLayout;
    bool autoHide;
    int autoHideDelay;
};

// Read and written on the desktop's UI thread only (settings changes are
// forwarded there with a posted message), except for the very first load in
// Wh_ModInit before anything else runs.
static Settings g_settings;

static int ClampInt(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static COLORREF ParseColor(PCWSTR s, COLORREF fallback) {
    if (!s) return fallback;
    while (*s == L' ' || *s == L'#') s++;
    if (wcslen(s) < 6) return fallback;
    WCHAR hex[7] = {};
    wcsncpy(hex, s, 6);
    WCHAR* end = nullptr;
    unsigned long v = wcstoul(hex, &end, 16);
    if (!end || *end) return fallback;
    return RGB((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF);
}

static int GetOptionSetting(PCWSTR name, const PCWSTR* options, int count) {
    PCWSTR value = Wh_GetStringSetting(name);
    int result = 0;
    for (int i = 0; i < count; i++) {
        if (value && wcscmp(value, options[i]) == 0) result = i;
    }
    Wh_FreeStringSetting(value);
    return result;
}

static COLORREF GetColorSetting(PCWSTR name, COLORREF fallback) {
    PCWSTR value = Wh_GetStringSetting(name);
    COLORREF c = ParseColor(value, fallback);
    Wh_FreeStringSetting(value);
    return c;
}

static void LoadSettings() {
    Settings s = {};
    s.hideLabels = Wh_GetIntSetting(L"hideLabels");
    s.labelsOnHover = Wh_GetIntSetting(L"labelsOnHover");
    s.hideShortcutArrows = Wh_GetIntSetting(L"hideShortcutArrows");
    s.hideUacShields = Wh_GetIntSetting(L"hideUacShields");
    s.hideSharedOverlay = Wh_GetIntSetting(L"hideSharedOverlay");
    s.hideCloudOverlays = Wh_GetIntSetting(L"hideCloudOverlays");
    s.hideOtherOverlays = Wh_GetIntSetting(L"hideOtherOverlays");
    s.hideSelection = Wh_GetIntSetting(L"hideSelection");

    static const PCWSTR kInactive[] = {L"normal", L"dim", L"grayscale", L"both"};
    s.inactiveStyle = GetOptionSetting(L"inactiveStyle", kInactive, 4);
    s.inactiveOpacity = ClampInt(Wh_GetIntSetting(L"inactiveOpacity"), 0, 100);

    s.tiles = Wh_GetIntSetting(L"tiles");
    s.tileColor = GetColorSetting(L"tileColor", RGB(255, 255, 255));
    s.tileOpacity = ClampInt(Wh_GetIntSetting(L"tileOpacity"), 0, 100);
    s.tileRadius = ClampInt(Wh_GetIntSetting(L"tileRadius"), 0, 50);
    s.tilePadding = ClampInt(Wh_GetIntSetting(L"tilePadding"), 0, 16);

    static const PCWSTR kShadow[] = {L"none", L"shadow", L"glow"};
    s.shadowStyle = GetOptionSetting(L"shadowStyle", kShadow, 3);
    s.shadowOpacity = ClampInt(Wh_GetIntSetting(L"shadowOpacity"), 0, 100);
    s.shadowSize = ClampInt(Wh_GetIntSetting(L"shadowSize"), 1, 10);
    s.glowColor = GetColorSetting(L"glowColor", RGB(255, 255, 255));

    s.groupBackgrounds = Wh_GetIntSetting(L"groupBackgrounds");
    s.groupColor = GetColorSetting(L"groupColor", RGB(255, 255, 255));
    s.groupOpacity = ClampInt(Wh_GetIntSetting(L"groupOpacity"), 0, 100);
    s.groupRadius = ClampInt(Wh_GetIntSetting(L"groupRadius"), 0, 40);
    s.groupPadding = ClampInt(Wh_GetIntSetting(L"groupPadding"), 0, 30);
    s.groupMinSize = ClampInt(Wh_GetIntSetting(L"groupMinSize"), 1, 100);

    s.lockLayout = Wh_GetIntSetting(L"lockLayout");
    s.autoHide = Wh_GetIntSetting(L"autoHide");
    s.autoHideDelay = ClampInt(Wh_GetIntSetting(L"autoHideDelay"), 1, 3600);

    g_settings = std::move(s);
}

// ===========================================================================
// Shared state
// ===========================================================================

static HWND g_hDesktopListView = nullptr;
static bool g_subclassed = false;
static HANDLE g_retryThread = nullptr;
static volatile bool g_stopping = false;

// Private messages / timers on the desktop listview.
static UINT g_msgSettingsChanged = 0;
static UINT g_msgStart = 0;
static UINT g_msgStop = 0;
static const UINT_PTR kShieldRetryTimerId = 0x5A1E1D;
static const UINT_PTR kFadeTimerId = 0x5A1E1E;
static const UINT_PTR kIdleTimerId = 0x5A1E1F;
static const UINT_PTR kLayoutTimerId = 0x5A1E20;
static const UINT_PTR kRestoreTimerId = 0x5A1E21;

// Set only while the desktop listview is painting (on its thread). Every hook
// checks it, which is what keeps File Explorer windows untouched.
static thread_local bool g_inDesktopPaint = false;

// Auto-hide: current icon opacity (0..255) and where it is heading.
static int g_fadeAlpha = 255;
static int g_fadeTarget = 255;
static DWORD g_lastActivity = 0;

// Items under the mouse / selected, captured at the start of each paint.
static std::vector<RECT> g_activeRects;

// Group backgrounds: one grid cell per grouped icon, with which of its four
// sides touch another icon of the same group. Captured at each paint.
enum : BYTE {
    NB_Left = 1, NB_Right = 2, NB_Top = 4, NB_Bottom = 8,
    // Diagonal neighbours: only used to fill inside corners of L/step shapes.
    NB_TopLeft = 16, NB_TopRight = 32, NB_BottomLeft = 64, NB_BottomRight = 128,
};
struct GroupCell {
    RECT cell;     // grid cell this icon owns; neighbouring cells touch
    RECT edges;    // where the panel edge would be on each side if that side
                   // is open, relative to cell's top-left
    BYTE neighbors;
};
static std::vector<GroupCell> g_groupCells;

static bool IsActivePoint(int x, int y) {
    POINT pt = {x, y};
    for (const RECT& rc : g_activeRects) {
        if (PtInRect(&rc, pt)) return true;
    }
    return false;
}

static void UpdateActiveRects(HWND lv) {
    g_activeRects.clear();
    auto add = [&](int index) {
        RECT rc = {};
        rc.left = LVIR_BOUNDS;
        if (SendMessageW(lv, LVM_GETITEMRECT, index, (LPARAM)&rc)) {
            g_activeRects.push_back(rc);
        }
    };
    int hot = (int)SendMessageW(lv, LVM_GETHOTITEM, 0, 0);
    if (hot >= 0) add(hot);
    int i = -1;
    for (int guard = 0; guard < 256; guard++) {
        i = (int)SendMessageW(lv, LVM_GETNEXTITEM, i, LVNI_SELECTED);
        if (i < 0) break;
        if (i != hot) add(i);
    }
}

static bool HideSelectionNow() {
    return g_settings.hideSelection || g_fadeAlpha < 255;
}

// ===========================================================================
// Overlay slots (shortcut arrow / shared / cloud / other)
// ===========================================================================

enum OverlayType : BYTE { OT_Other, OT_Link, OT_Share, OT_Cloud };
static OverlayType g_overlayTypes[16] = {OT_Other, OT_Share, OT_Link};
static bool g_overlayTypesBuilt = false;

static bool ShouldHideOverlay(UINT slot) {
    if (slot == 0 || slot > 15) return false;
    switch (g_overlayTypes[slot]) {
        case OT_Link:  return g_settings.hideShortcutArrows;
        case OT_Share: return g_settings.hideSharedOverlay;
        case OT_Cloud: return g_settings.hideCloudOverlays;
        default:       return g_settings.hideOtherOverlays;
    }
}

static bool IsCloudHandlerName(const WCHAR* name) {
    static const WCHAR* const kCloud[] = {
        L"OneDrive", L"SkyDrive", L"Dropbox", L"Google", L"GDrive", L"DriveFS",
        L"iCloud", L"Box", L"pCloud", L"MEGA", L"Nextcloud", L"ownCloud",
        L"Sync", L"Tresorit", L"Egnyte", L"SharePoint",
    };
    for (const WCHAR* word : kCloud) {
        if (StrStrIW(name, word)) return true;
    }
    return false;
}

// Built-in slots via SHGetIconOverlayIndex(IDO_SHGIOI_*); third-party slots by
// asking every registered IShellIconOverlayIdentifier for its icon and looking
// up the slot that icon got. Runs on the desktop's UI thread.
static void BuildOverlayTypes() {
    g_overlayTypesBuilt = true;

    OverlayType types[16] = {};
    types[1] = OT_Share;
    types[2] = OT_Link;

    int link = SHGetIconOverlayIndexW(nullptr, IDO_SHGIOI_LINK);
    int share = SHGetIconOverlayIndexW(nullptr, IDO_SHGIOI_SHARE);
    if (link >= 1 && link <= 15) {
        if (link != 2) types[2] = OT_Other;
        types[link] = OT_Link;
    }
    if (share >= 1 && share <= 15) {
        if (share != 1 && types[1] == OT_Share) types[1] = OT_Other;
        types[share] = OT_Share;
    }

    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                      L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\"
                      L"ShellIconOverlayIdentifiers",
                      0, KEY_READ, &key) == ERROR_SUCCESS) {
        for (DWORD i = 0;; i++) {
            WCHAR name[256];
            DWORD nameLen = ARRAYSIZE(name);
            if (RegEnumKeyExW(key, i, name, &nameLen, nullptr, nullptr, nullptr,
                              nullptr) != ERROR_SUCCESS) {
                break;
            }

            WCHAR clsidStr[64];
            DWORD clsidSize = sizeof(clsidStr);
            CLSID clsid;
            if (RegGetValueW(key, name, nullptr, RRF_RT_REG_SZ, nullptr, clsidStr,
                             &clsidSize) != ERROR_SUCCESS ||
                FAILED(CLSIDFromString(clsidStr, &clsid))) {
                continue;
            }

            IShellIconOverlayIdentifier* handler = nullptr;
            if (FAILED(CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER,
                                        IID_IShellIconOverlayIdentifier,
                                        (void**)&handler)) ||
                !handler) {
                continue;
            }

            WCHAR iconFile[MAX_PATH] = L"";
            int iconIndex = 0;
            DWORD flags = 0;
            if (SUCCEEDED(handler->GetOverlayInfo(iconFile, MAX_PATH, &iconIndex,
                                                  &flags)) &&
                (flags & ISIOI_ICONFILE) && iconFile[0]) {
                if (!(flags & ISIOI_ICONINDEX)) iconIndex = 0;
                int slot = SHGetIconOverlayIndexW(iconFile, iconIndex);
                if (slot >= 1 && slot <= 15 && types[slot] != OT_Link &&
                    types[slot] != OT_Share) {
                    types[slot] = IsCloudHandlerName(name) ? OT_Cloud : OT_Other;
                    Wh_Log(L"Overlay slot %d: \"%s\" -> %s", slot, name,
                           types[slot] == OT_Cloud ? L"cloud" : L"other");
                }
            }
            handler->Release();
        }
        RegCloseKey(key);
    }

    memcpy(g_overlayTypes, types, sizeof(types));
    Wh_Log(L"Overlay slots: link=%d share=%d", link, share);
}

// ===========================================================================
// UAC shield map: shielded image index -> our own shield-free HICON
// ===========================================================================

static std::unordered_map<int, HICON> g_shieldMap;
static volatile bool g_shieldMapDirty = true;
static DWORD g_shieldMapBuiltAt = 0;

struct ShieldedItem {
    WCHAR name[MAX_PATH];
    HICON icon;
};

static void ClearShieldMap() {
    for (auto& entry : g_shieldMap) {
        if (entry.second) DestroyIcon(entry.second);
    }
    g_shieldMap.clear();
}

static HICON ExtractIconFromFile(const WCHAR* file, int iconIndex, int size) {
    WCHAR expanded[MAX_PATH] = L"";
    if (!ExpandEnvironmentStringsW(file, expanded, MAX_PATH) || !expanded[0]) {
        return nullptr;
    }
    HICON large = nullptr, small = nullptr;
    UINT sizes = MAKELONG(size, GetSystemMetrics(SM_CXSMICON));
    if (FAILED(SHDefExtractIconW(expanded, iconIndex, 0, &large, &small, sizes))) {
        return nullptr;
    }
    if (small) DestroyIcon(small);
    return large;
}

// The item's own IExtractIcon answers with an internal cache key for shielded
// shortcuts, so read the icon location from the shortcut itself (custom icon,
// else the target program), or use the file for a non-shortcut.
static HICON ExtractPlainIcon(IShellFolder* folder, PCUITEMID_CHILD pidl, int size) {
    WCHAR file[MAX_PATH] = L"";
    int iconIndex = 0;

    IShellLinkW* link = nullptr;
    PCUITEMID_CHILD pidls[] = {pidl};
    if (SUCCEEDED(folder->GetUIObjectOf(nullptr, 1, pidls, IID_IShellLinkW,
                                        nullptr, (void**)&link)) &&
        link) {
        if (FAILED(link->GetIconLocation(file, MAX_PATH, &iconIndex)) || !file[0]) {
            iconIndex = 0;
            if (FAILED(link->GetPath(file, MAX_PATH, nullptr, 0))) {
                file[0] = L'\0';
            }
        }
        link->Release();
    } else {
        STRRET str = {};
        if (SUCCEEDED(folder->GetDisplayNameOf(pidl, SHGDN_FORPARSING, &str))) {
            StrRetToBufW(&str, pidl, file, MAX_PATH);
        }
    }

    return file[0] ? ExtractIconFromFile(file, iconIndex, size) : nullptr;
}

static void RebuildShieldMap(HWND hListView) {
    g_shieldMapDirty = false;
    g_shieldMapBuiltAt = GetTickCount();
    ClearShieldMap();

    int iconSize = 48;
    HIMAGELIST himl = (HIMAGELIST)SendMessageW(hListView, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    if (himl) {
        int cx = 0, cy = 0;
        if (SUCCEEDED(((IImageList*)himl)->GetIconSize(&cx, &cy)) && cx > 0) {
            iconSize = cx;
        }
    }

    IShellFolder* desktop = nullptr;
    if (FAILED(SHGetDesktopFolder(&desktop)) || !desktop) {
        Wh_Log(L"Shield map: no desktop folder");
        return;
    }

    IEnumIDList* enumerator = nullptr;
    HRESULT hr = desktop->EnumObjects(nullptr, SHCONTF_FOLDERS | SHCONTF_NONFOLDERS,
                                      &enumerator);
    if (FAILED(hr) || !enumerator) {
        desktop->Release();
        Wh_Log(L"Shield map: EnumObjects failed (0x%08X)", hr);
        return;
    }

    ShieldedItem shielded[32];
    int shieldedCount = 0;

    PITEMID_CHILD pidl = nullptr;
    while (shieldedCount < 32 && enumerator->Next(1, &pidl, nullptr) == S_OK) {
        IExtractIconW* extract = nullptr;
        PCUITEMID_CHILD pidls[] = {pidl};
        if (SUCCEEDED(desktop->GetUIObjectOf(nullptr, 1, pidls, IID_IExtractIconW,
                                             nullptr, (void**)&extract)) &&
            extract) {
            WCHAR file[MAX_PATH] = L"";
            int iconIndex = 0;
            UINT flags = 0;
            hr = extract->GetIconLocation(GIL_FORSHELL | GIL_CHECKSHIELD, file,
                                          MAX_PATH, &iconIndex, &flags);

            STRRET str = {};
            ShieldedItem& entry = shielded[shieldedCount];
            if (SUCCEEDED(hr) && (flags & GIL_SHIELD) &&
                SUCCEEDED(desktop->GetDisplayNameOf(pidl, SHGDN_INFOLDER, &str)) &&
                SUCCEEDED(StrRetToBufW(&str, pidl, entry.name, MAX_PATH))) {
                entry.icon = ExtractPlainIcon(desktop, pidl, iconSize);
                if (entry.icon) {
                    shieldedCount++;
                } else {
                    Wh_Log(L"Shield map: could not extract plain icon for \"%s\"",
                           entry.name);
                }
            }
            extract->Release();
        }
        CoTaskMemFree(pidl);
        pidl = nullptr;
    }

    enumerator->Release();
    desktop->Release();

    if (shieldedCount == 0) {
        Wh_Log(L"Shield map: no shielded icons");
        return;
    }

    int count = (int)SendMessageW(hListView, LVM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < count; i++) {
        WCHAR text[MAX_PATH] = L"";
        LVITEMW item = {};
        item.mask = LVIF_IMAGE | LVIF_TEXT;
        item.iItem = i;
        item.pszText = text;
        item.cchTextMax = MAX_PATH;
        if (!SendMessageW(hListView, LVM_GETITEMW, 0, (LPARAM)&item) ||
            item.iImage < 0) {
            continue;
        }

        for (int k = 0; k < shieldedCount; k++) {
            if (shielded[k].icon && lstrcmpiW(text, shielded[k].name) == 0 &&
                !g_shieldMap.count(item.iImage)) {
                g_shieldMap[item.iImage] = shielded[k].icon;
                shielded[k].icon = nullptr;  // owned by the map now
                Wh_Log(L"Shield map: \"%s\" image %d -> own %dpx icon", text,
                       item.iImage, iconSize);
                break;
            }
        }
    }

    for (int k = 0; k < shieldedCount; k++) {
        if (shielded[k].icon) DestroyIcon(shielded[k].icon);
    }

    Wh_Log(L"Shield map: %d shielded icon(s)", (int)g_shieldMap.size());
}

static bool IsItemChangeMessage(UINT uMsg) {
    switch (uMsg) {
        case LVM_INSERTITEMW:
        case LVM_SETITEMW:
        case LVM_DELETEITEM:
        case LVM_DELETEALLITEMS:
        case LVM_SETITEMCOUNT:
        case LVM_SETIMAGELIST:
            return true;
    }
    return false;
}

// ===========================================================================
// Pixel helpers (premultiplied BGRA, 0xAARRGGBB in memory order B,G,R,A)
// ===========================================================================

static inline uint32_t PackPixel(uint32_t a, uint32_t r, uint32_t g, uint32_t b) {
    return (a << 24) | (r << 16) | (g << 8) | b;
}

// src-over: dst = src + dst * (1 - srcA)
static void BlendOver(uint32_t* dst, int dw, int dh, const uint32_t* src, int sw,
                      int sh, int ox, int oy) {
    for (int y = 0; y < sh; y++) {
        int dy = y + oy;
        if (dy < 0 || dy >= dh) continue;
        for (int x = 0; x < sw; x++) {
            int dx = x + ox;
            if (dx < 0 || dx >= dw) continue;
            uint32_t s = src[y * sw + x];
            uint32_t sa = s >> 24;
            if (sa == 0) continue;
            uint32_t& d = dst[dy * dw + dx];
            if (sa == 255) {
                d = s;
                continue;
            }
            uint32_t inv = 255 - sa;
            uint32_t a = sa + ((d >> 24) * inv + 127) / 255;
            uint32_t r = ((s >> 16) & 0xFF) + (((d >> 16) & 0xFF) * inv + 127) / 255;
            uint32_t g = ((s >> 8) & 0xFF) + (((d >> 8) & 0xFF) * inv + 127) / 255;
            uint32_t b = (s & 0xFF) + ((d & 0xFF) * inv + 127) / 255;
            d = PackPixel(a > 255 ? 255 : a, r > 255 ? 255 : r, g > 255 ? 255 : g,
                          b > 255 ? 255 : b);
        }
    }
}

static void ScalePixels(uint32_t* px, size_t count, int factor255) {
    for (size_t i = 0; i < count; i++) {
        uint32_t p = px[i];
        if (!p) continue;
        px[i] = PackPixel(((p >> 24) * factor255 + 127) / 255,
                          (((p >> 16) & 0xFF) * factor255 + 127) / 255,
                          (((p >> 8) & 0xFF) * factor255 + 127) / 255,
                          ((p & 0xFF) * factor255 + 127) / 255);
    }
}

// GDI drawing of old-style (masked, non-alpha) icons leaves alpha at 0.
// Treat any drawn-but-transparent pixel as opaque.
static void FixMissingAlpha(uint32_t* px, size_t count) {
    for (size_t i = 0; i < count; i++) {
        if ((px[i] >> 24) == 0 && (px[i] & 0x00FFFFFF)) {
            px[i] |= 0xFF000000;
        }
    }
}

static void Grayscale(uint32_t* px, size_t count) {
    for (size_t i = 0; i < count; i++) {
        uint32_t p = px[i];
        if (!p) continue;
        uint32_t l = ((((p >> 16) & 0xFF) * 77) + (((p >> 8) & 0xFF) * 150) +
                      ((p & 0xFF) * 29)) >> 8;
        px[i] = PackPixel(p >> 24, l, l, l);
    }
}

// Two passes of a separable box blur approximate a gaussian.
static void BlurAlpha(std::vector<int>& a, int w, int h, int radius) {
    if (radius <= 0) return;
    std::vector<int> tmp(a.size());
    int window = radius * 2 + 1;
    for (int pass = 0; pass < 2; pass++) {
        for (int y = 0; y < h; y++) {
            int sum = 0;
            for (int x = -radius; x <= radius; x++) {
                sum += a[y * w + ClampInt(x, 0, w - 1)];
            }
            for (int x = 0; x < w; x++) {
                tmp[y * w + x] = sum / window;
                sum += a[y * w + ClampInt(x + radius + 1, 0, w - 1)];
                sum -= a[y * w + ClampInt(x - radius, 0, w - 1)];
            }
        }
        for (int x = 0; x < w; x++) {
            int sum = 0;
            for (int y = -radius; y <= radius; y++) {
                sum += tmp[ClampInt(y, 0, h - 1) * w + x];
            }
            for (int y = 0; y < h; y++) {
                a[y * w + x] = sum / window;
                sum += tmp[ClampInt(y + radius + 1, 0, h - 1) * w + x];
                sum -= tmp[ClampInt(y - radius, 0, h - 1) * w + x];
            }
        }
    }
}

// Anti-aliased rounded rectangle, premultiplied, cached for the last request.
static std::vector<uint32_t> g_tile;
static int g_tileW = 0, g_tileH = 0;
static uint64_t g_tileKey = 0;

static const uint32_t* GetTile(int w, int h) {
    uint64_t key = ((uint64_t)w << 48) ^ ((uint64_t)h << 36) ^
                   ((uint64_t)g_settings.tileColor << 12) ^
                   ((uint64_t)g_settings.tileOpacity << 6) ^ g_settings.tileRadius;
    if (g_tileW == w && g_tileH == h && g_tileKey == key && !g_tile.empty()) {
        return g_tile.data();
    }
    g_tile.assign((size_t)w * h, 0);
    g_tileW = w;
    g_tileH = h;
    g_tileKey = key;

    double r = (w < h ? w : h) * g_settings.tileRadius / 100.0;
    double hw = w / 2.0, hh = h / 2.0;
    int opacity = g_settings.tileOpacity * 255 / 100;
    int cr = GetRValue(g_settings.tileColor);
    int cg = GetGValue(g_settings.tileColor);
    int cb = GetBValue(g_settings.tileColor);
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            double dx = fabs(x + 0.5 - hw) - (hw - r);
            double dy = fabs(y + 0.5 - hh) - (hh - r);
            double ox = dx > 0 ? dx : 0, oy = dy > 0 ? dy : 0;
            double inside = (dx > dy ? dx : dy);
            double dist = sqrt(ox * ox + oy * oy) + (inside < 0 ? inside : 0) - r;
            double coverage = 0.5 - dist;
            if (coverage <= 0) continue;
            if (coverage > 1) coverage = 1;
            int a = (int)(coverage * opacity + 0.5);
            g_tile[y * w + x] = PackPixel(a, cr * a / 255, cg * a / 255, cb * a / 255);
        }
    }
    return g_tile.data();
}

// Reusable 32bpp top-down DIB selected into a memory DC.
struct Scratch {
    HDC dc = nullptr;
    HBITMAP bmp = nullptr;
    HGDIOBJ oldBmp = nullptr;
    uint32_t* bits = nullptr;
    int w = 0, h = 0;
};
static Scratch g_scratch;       // icon effects
static Scratch g_groupScratch;  // group background pieces

static void FreeScratch(Scratch& s) {
    if (s.dc) {
        SelectObject(s.dc, s.oldBmp);
        DeleteDC(s.dc);
    }
    if (s.bmp) DeleteObject(s.bmp);
    s = Scratch();
}

static bool EnsureScratch(Scratch& s, int w, int h) {
    if (s.dc && s.w == w && s.h == h) return true;
    FreeScratch(s);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bmp) return false;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) {
        DeleteObject(bmp);
        return false;
    }
    s.dc = dc;
    s.bmp = bmp;
    s.oldBmp = SelectObject(dc, bmp);
    s.bits = (uint32_t*)bits;
    s.w = w;
    s.h = h;
    return true;
}

static bool PresentScratch(Scratch& s, HDC dst, int x, int y, const uint32_t* pixels,
                           int w, int h, BYTE constantAlpha = 255) {
    memcpy(s.bits, pixels, (size_t)w * h * 4);
    BLENDFUNCTION bf = {AC_SRC_OVER, 0, constantAlpha, AC_SRC_ALPHA};
    return GdiAlphaBlend(dst, x, y, w, h, s.dc, 0, 0, w, h, bf);
}

// ===========================================================================
// Group backgrounds
//
// Icons that sit in neighbouring grid cells (left/right/up/down) form a
// group. Each grouped icon draws just its own cell's piece of the shared
// panel, right before its icon: the full cell on sides that touch another
// group member, and on open sides an edge a fixed padding away from the icon,
// rounded where two open sides meet. Side by side the pieces form one panel
// of any shape (a column, an L, a block).
// ===========================================================================

// Pieces are cached by shape (neighbour sides/diagonals + the four open-edge
// positions); the cache is dropped when size, color, opacity or radius change.
static std::unordered_map<uint64_t, std::vector<uint32_t>> g_groupPieces;
static uint64_t g_groupPieceKey = 0;

static const uint32_t* GetGroupPiece(int w, int h, BYTE neighbors, const RECT& edges) {
    uint64_t key = ((uint64_t)w << 48) ^ ((uint64_t)h << 36) ^
                   ((uint64_t)g_settings.groupRadius << 30) ^
                   ((uint64_t)g_settings.groupColor << 6) ^ g_settings.groupOpacity;
    if (key != g_groupPieceKey) {
        g_groupPieces.clear();
        g_groupPieceKey = key;
    }
    uint64_t shape = (uint64_t)neighbors | ((uint64_t)(edges.left & 0x3FF) << 8) |
                     ((uint64_t)(edges.top & 0x3FF) << 18) |
                     ((uint64_t)(edges.right & 0x3FF) << 28) |
                     ((uint64_t)(edges.bottom & 0x3FF) << 38);
    std::vector<uint32_t>& piece = g_groupPieces[shape];
    if (!piece.empty()) return piece.data();
    piece.assign((size_t)w * h, 0);

    // Sides that touch a group member run to the cell edge; open sides stop
    // at the panel edge computed from the icon.
    double left = (neighbors & NB_Left) ? 0 : edges.left;
    double right = (neighbors & NB_Right) ? w : edges.right;
    double top = (neighbors & NB_Top) ? 0 : edges.top;
    double bottom = (neighbors & NB_Bottom) ? h : edges.bottom;
    double maxR = ((right - left) < (bottom - top) ? (right - left) : (bottom - top)) / 2;
    if (maxR < 0) maxR = 0;
    double R = g_settings.groupRadius < maxR ? g_settings.groupRadius : maxR;
    double midX = (left + right) / 2, midY = (top + bottom) / 2;

    int opacity = g_settings.groupOpacity * 255 / 100;
    int cr = GetRValue(g_settings.groupColor);
    int cg = GetGValue(g_settings.groupColor);
    int cb = GetBValue(g_settings.groupColor);

    // Inside corners: a cell with neighbours on two adjacent sides but nothing
    // in the diagonal between them sits at an inside corner of the shape.
    // Cut out the corner beyond where the neighbours' open edges run, so those
    // edges meet cleanly instead of leaving a step.
    auto carveCorner = [&](BYTE diag, BYTE sideA, BYTE sideB) {
        return (neighbors & sideA) && (neighbors & sideB) && !(neighbors & diag);
    };
    bool carveTL = carveCorner(NB_TopLeft, NB_Top, NB_Left);
    bool carveTR = carveCorner(NB_TopRight, NB_Top, NB_Right);
    bool carveBL = carveCorner(NB_BottomLeft, NB_Bottom, NB_Left);
    bool carveBR = carveCorner(NB_BottomRight, NB_Bottom, NB_Right);

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            double px = x + 0.5, py = y + 0.5;
            bool pastLeft = px < edges.left, pastRight = px > edges.right;
            bool pastTop = py < edges.top, pastBottom = py > edges.bottom;
            if ((carveTL && pastLeft && pastTop) || (carveTR && pastRight && pastTop) ||
                (carveBL && pastLeft && pastBottom) || (carveBR && pastRight && pastBottom)) {
                continue;
            }

            bool isLeft = px < midX, isTop = py < midY;
            // A corner is rounded only where both of its sides are open.
            bool openH = isLeft ? !(neighbors & NB_Left) : !(neighbors & NB_Right);
            bool openV = isTop ? !(neighbors & NB_Top) : !(neighbors & NB_Bottom);
            double r = (openH && openV) ? R : 0;
            double qx = isLeft ? (left + r - px) : (px - (right - r));
            double qy = isTop ? (top + r - py) : (py - (bottom - r));
            double ox = qx > 0 ? qx : 0, oy = qy > 0 ? qy : 0;
            double inside = qx > qy ? qx : qy;
            double dist = sqrt(ox * ox + oy * oy) + (inside < 0 ? inside : 0) - r;
            double coverage = 0.5 - dist;
            if (coverage <= 0) continue;
            if (coverage > 1) coverage = 1;
            int a = (int)(coverage * opacity + 0.5);
            piece[(size_t)y * w + x] =
                PackPixel(a, cr * a / 255, cg * a / 255, cb * a / 255);
        }
    }
    return piece.data();
}

// Given every icon's image rectangle, find neighbours, give each icon a grid
// cell (cells of neighbours touch) and the panel edges around its image, and
// keep the icons of clusters with at least groupMinSize members.
//
// With labels hidden the panel hugs the image with the same padding on all
// four sides; with labels shown it also reaches down over the label.
static void ComputeGroupCells(const std::vector<RECT>& images, int sx, int sy,
                              const RECT& client, bool labelsVisible) {
    g_groupCells.clear();
    size_t n = images.size();
    if (!n) return;

    int pad = g_settings.groupPadding;
    std::vector<RECT> cells(n), edges(n);
    for (size_t i = 0; i < n; i++) {
        const RECT& img = images[i];
        int centerX = (img.left + img.right) / 2;
        int cellTop = labelsVisible ? img.top - pad - 4
                                    : (img.top + img.bottom) / 2 - sy / 2;
        RECT cell = {centerX - sx / 2, cellTop, centerX - sx / 2 + sx, cellTop + sy};

        // Open edges in screen coordinates, kept 1px inside the desktop so a
        // panel at the screen edge still shows its rounded corners.
        int L = img.left - pad, R = img.right + pad, T = img.top - pad;
        int B = labelsVisible ? cell.bottom - 4 : img.bottom + pad;
        if (L < client.left + 1) L = client.left + 1;
        if (T < client.top + 1) T = client.top + 1;
        if (R > client.right - 1) R = client.right - 1;
        if (B > client.bottom - 1) B = client.bottom - 1;

        // Relative to the cell, and never outside it (that's the neighbour's).
        int w = sx, h = sy;
        RECT e = {ClampInt(L - cell.left, 0, w), ClampInt(T - cell.top, 0, h),
                  ClampInt(R - cell.left, 0, w), ClampInt(B - cell.top, 0, h)};
        cells[i] = cell;
        edges[i] = e;
    }

    const int tol = 3;
    auto isNear = [&](int a, int b) { return abs(a - b) <= tol; };
    std::vector<BYTE> nb(n, 0);
    std::vector<std::vector<int>> links(n);
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; j++) {
            const RECT& a = cells[i];
            const RECT& b = cells[j];
            if (isNear(a.top, b.top) && isNear(abs(a.left - b.left), sx)) {
                nb[i] |= a.left < b.left ? NB_Right : NB_Left;
                nb[j] |= a.left < b.left ? NB_Left : NB_Right;
            } else if (isNear(a.left, b.left) && isNear(abs(a.top - b.top), sy)) {
                nb[i] |= a.top < b.top ? NB_Bottom : NB_Top;
                nb[j] |= a.top < b.top ? NB_Top : NB_Bottom;
            } else {
                // Diagonal: recorded for inside corners, but doesn't link a group.
                if (isNear(abs(a.left - b.left), sx) && isNear(abs(a.top - b.top), sy)) {
                    bool bRight = b.left > a.left, bBelow = b.top > a.top;
                    nb[i] |= bBelow ? (bRight ? NB_BottomRight : NB_BottomLeft)
                                    : (bRight ? NB_TopRight : NB_TopLeft);
                    nb[j] |= bBelow ? (bRight ? NB_TopLeft : NB_TopRight)
                                    : (bRight ? NB_BottomLeft : NB_BottomRight);
                }
                continue;
            }
            links[i].push_back((int)j);
            links[j].push_back((int)i);
        }
    }

    // Keep only clusters with at least groupMinSize icons.
    std::vector<int> cluster(n, -1);
    std::vector<int> clusterSize;
    for (size_t start = 0; start < n; start++) {
        if (cluster[start] >= 0) continue;
        int id = (int)clusterSize.size();
        int size = 0;
        std::vector<int> stack = {(int)start};
        cluster[start] = id;
        while (!stack.empty()) {
            int k = stack.back();
            stack.pop_back();
            size++;
            for (int m : links[k]) {
                if (cluster[m] < 0) {
                    cluster[m] = id;
                    stack.push_back(m);
                }
            }
        }
        clusterSize.push_back(size);
    }
    for (size_t i = 0; i < n; i++) {
        if (clusterSize[cluster[i]] >= g_settings.groupMinSize) {
            g_groupCells.push_back({cells[i], edges[i], nb[i]});
        }
    }
}

// Collect every desktop icon's image rectangle: the image is centred in the
// item's icon area (LVIR_ICON), at the image list's icon size.
static void UpdateGroupCells(HWND lv) {
    g_groupCells.clear();
    if (!g_settings.groupBackgrounds) return;

    DWORD spacing = (DWORD)SendMessageW(lv, LVM_GETITEMSPACING, FALSE, 0);
    int sx = LOWORD(spacing), sy = HIWORD(spacing);
    if (sx <= 0 || sy <= 0) return;

    int iconW = 48, iconH = 48;
    HIMAGELIST himl = (HIMAGELIST)SendMessageW(lv, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    if (himl) {
        int w = 0, h = 0;
        if (SUCCEEDED(((IImageList*)himl)->GetIconSize(&w, &h)) && w > 0 && h > 0) {
            iconW = w;
            iconH = h;
        }
    }

    int count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    if (count <= 0 || count > 4096) return;
    std::vector<RECT> images;
    images.reserve(count);
    for (int i = 0; i < count; i++) {
        RECT icon = {};
        icon.left = LVIR_ICON;
        if (!SendMessageW(lv, LVM_GETITEMRECT, i, (LPARAM)&icon)) continue;
        int left = (icon.left + icon.right) / 2 - iconW / 2;
        int top = icon.top + ((icon.bottom - icon.top) - iconH) / 2;
        images.push_back({left, top, left + iconW, top + iconH});
    }

    RECT client = {};
    GetClientRect(lv, &client);
    ComputeGroupCells(images, sx, sy, client, !g_settings.hideLabels);
}

static const GroupCell* FindGroupCell(int x, int y) {
    POINT pt = {x, y};
    for (const GroupCell& gc : g_groupCells) {
        if (PtInRect(&gc.cell, pt)) return &gc;
    }
    return nullptr;
}

static void DrawGroupPiece(HDC hdc, const GroupCell& gc) {
    int w = gc.cell.right - gc.cell.left, h = gc.cell.bottom - gc.cell.top;
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024 ||
        !EnsureScratch(g_groupScratch, w, h)) {
        return;
    }
    const uint32_t* piece = GetGroupPiece(w, h, gc.neighbors, gc.edges);
    PresentScratch(g_groupScratch, hdc, gc.cell.left, gc.cell.top, piece, w, h,
                   (BYTE)g_fadeAlpha);
}

// A partial repaint must cover whole cells, or a cell's piece of the panel
// would be cleared without its icon (which redraws the piece) being redrawn.
static void ExpandUpdateToCells(HWND lv) {
    if (g_groupCells.empty()) return;
    HRGN rgn = CreateRectRgn(0, 0, 0, 0);
    if (!rgn) return;
    if (GetUpdateRgn(lv, rgn, FALSE) > NULLREGION) {
        for (const GroupCell& gc : g_groupCells) {
            if (RectInRegion(rgn, &gc.cell)) {
                InvalidateRect(lv, &gc.cell, FALSE);
            }
        }
    }
    DeleteObject(rgn);
}

// ===========================================================================
// Hooked text drawing (labels)
// ===========================================================================

// Labels are drawn only for active (hovered/selected) items when "show label
// of the icon under the mouse" is on, never while icons are faded out.
static bool ShouldDrawTextAt(int x, int y) {
    if (g_fadeAlpha < 255) return false;
    if (!g_settings.hideLabels) return true;
    return g_settings.labelsOnHover && IsActivePoint(x, y);
}

using DrawTextExW_t = decltype(&DrawTextExW);
static DrawTextExW_t DrawTextExW_Original = nullptr;

int WINAPI DrawTextExW_Hook(HDC hdc, LPWSTR lpchText, int cchText, LPRECT lprc,
                            UINT format, LPDRAWTEXTPARAMS lpdtp) {
    if (g_inDesktopPaint && !(format & DT_CALCRECT) && lprc &&
        !ShouldDrawTextAt((lprc->left + lprc->right) / 2,
                          (lprc->top + lprc->bottom) / 2)) {
        return 0;
    }
    return DrawTextExW_Original(hdc, lpchText, cchText, lprc, format, lpdtp);
}

using DrawTextW_t = decltype(&DrawTextW);
static DrawTextW_t DrawTextW_Original = nullptr;

int WINAPI DrawTextW_Hook(HDC hdc, LPCWSTR lpchText, int cchText, LPRECT lprc,
                          UINT format) {
    if (g_inDesktopPaint && !(format & DT_CALCRECT) && lprc &&
        !ShouldDrawTextAt((lprc->left + lprc->right) / 2,
                          (lprc->top + lprc->bottom) / 2)) {
        return 0;
    }
    return DrawTextW_Original(hdc, lpchText, cchText, lprc, format);
}

using ExtTextOutW_t = decltype(&ExtTextOutW);
static ExtTextOutW_t ExtTextOutW_Original = nullptr;

BOOL WINAPI ExtTextOutW_Hook(HDC hdc, int x, int y, UINT options, const RECT* lprect,
                             LPCWSTR lpString, UINT c, const INT* lpDx) {
    if (g_inDesktopPaint) {
        int px = x, py = y;
        if (lprect) {
            px = (lprect->left + lprect->right) / 2;
            py = (lprect->top + lprect->bottom) / 2;
        }
        // c == 0 is a plain rectangle fill (label/selection background).
        bool skip = c == 0 ? (HideSelectionNow() || !ShouldDrawTextAt(px, py))
                           : !ShouldDrawTextAt(px, py);
        if (skip) return TRUE;
    }
    return ExtTextOutW_Original(hdc, x, y, options, lprect, lpString, c, lpDx);
}

// ===========================================================================
// Hooked theme drawing (hover/selection boxes)
// ===========================================================================

// While the desktop listview paints, the only themed backgrounds it draws are
// the hover/selection/focus item rectangles.
using DrawThemeBackground_t = decltype(&DrawThemeBackground);
static DrawThemeBackground_t DrawThemeBackground_Original = nullptr;

HRESULT WINAPI DrawThemeBackground_Hook(HTHEME theme, HDC hdc, int part, int state,
                                        LPCRECT rect, LPCRECT clip) {
    if (g_inDesktopPaint && HideSelectionNow()) return S_OK;
    return DrawThemeBackground_Original(theme, hdc, part, state, rect, clip);
}

using DrawThemeBackgroundEx_t = decltype(&DrawThemeBackgroundEx);
static DrawThemeBackgroundEx_t DrawThemeBackgroundEx_Original = nullptr;

HRESULT WINAPI DrawThemeBackgroundEx_Hook(HTHEME theme, HDC hdc, int part, int state,
                                          LPCRECT rect, const DTBGOPTS* options) {
    if (g_inDesktopPaint && HideSelectionNow()) return S_OK;
    return DrawThemeBackgroundEx_Original(theme, hdc, part, state, rect, options);
}

using DrawFocusRect_t = decltype(&DrawFocusRect);
static DrawFocusRect_t DrawFocusRect_Original = nullptr;

BOOL WINAPI DrawFocusRect_Hook(HDC hdc, const RECT* rect) {
    if (g_inDesktopPaint && HideSelectionNow()) return TRUE;
    return DrawFocusRect_Original(hdc, rect);
}

// ===========================================================================
// Hooked IImageList::Draw (icons)
//
// The v6 listview calls the image list's COM Draw method directly. Here we:
// * strip hidden overlays (arrow/shared/cloud/other) from fStyle,
// * swap UAC-shielded images for our own shield-free icon,
// * strip the selection tint when selection boxes are hidden,
// * and, when any visual effect is on, render the icon into a scratch bitmap,
//   apply dim/grayscale/tile/shadow/fade, and alpha-blend the result.
// ===========================================================================

using IImageList_Draw_t = HRESULT(STDMETHODCALLTYPE*)(void*, IMAGELISTDRAWPARAMS*);
static IImageList_Draw_t IImageList_Draw_Original = nullptr;
static bool g_imageListHooked = false;

// Draw the (possibly shield-swapped) icon plus its visible overlay.
static HRESULT DrawIconCore(void* self, const IMAGELISTDRAWPARAMS& dp, HICON plainIcon,
                            UINT visibleOverlay, int cx, int cy, HDC hdc, int x, int y) {
    if (plainIcon && DrawIconEx(hdc, x, y, plainIcon, cx, cy, 0, nullptr, DI_NORMAL)) {
        int overlayImage = -1;
        if (visibleOverlay &&
            SUCCEEDED(((IImageList*)self)->GetOverlayImage(visibleOverlay, &overlayImage)) &&
            overlayImage >= 0) {
            IMAGELISTDRAWPARAMS o = dp;
            o.hdcDst = hdc;
            o.x = x;
            o.y = y;
            o.i = overlayImage;
            o.fStyle = (o.fStyle & ~ILD_OVERLAYMASK) | ILD_TRANSPARENT;
            IImageList_Draw_Original(self, &o);
        }
        return S_OK;
    }

    IMAGELISTDRAWPARAMS d = dp;
    d.hdcDst = hdc;
    d.x = x;
    d.y = y;
    d.fStyle = (d.fStyle & ~ILD_OVERLAYMASK) | INDEXTOOVERLAYMASK(visibleOverlay);
    return IImageList_Draw_Original(self, &d);
}

static std::vector<uint32_t> g_iconBuf, g_outBuf, g_shadowBuf;
static std::vector<int> g_alphaBuf;

static bool DrawIconWithEffects(void* self, const IMAGELISTDRAWPARAMS& dp, HICON plainIcon,
                                UINT visibleOverlay, int cx, int cy, bool inactiveFx) {
    int pad = g_settings.tiles ? g_settings.tilePadding : 0;
    int blur = g_settings.shadowStyle != SS_None ? g_settings.shadowSize : 0;
    int offX = g_settings.shadowStyle == SS_Shadow ? (blur + 3) / 4 : 0;
    int offY = g_settings.shadowStyle == SS_Shadow ? (blur + 1) / 2 : 0;
    int margin = pad;
    int shadowReach = blur ? blur * 2 + (offX > offY ? offX : offY) : 0;
    if (shadowReach > margin) margin = shadowReach;

    int w = cx + margin * 2, h = cy + margin * 2;
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024 || !EnsureScratch(g_scratch, w, h)) return false;
    size_t count = (size_t)w * h;

    // 1. Render the icon onto transparent black.
    memset(g_scratch.bits, 0, count * 4);
    IMAGELISTDRAWPARAMS d = dp;
    d.rgbBk = CLR_NONE;
    d.fStyle |= ILD_TRANSPARENT;
    DrawIconCore(self, d, plainIcon, visibleOverlay, cx, cy, g_scratch.dc, margin, margin);
    GdiFlush();
    g_iconBuf.assign(g_scratch.bits, g_scratch.bits + count);
    FixMissingAlpha(g_iconBuf.data(), count);

    // 2. Inactive look.
    if (inactiveFx) {
        if (g_settings.inactiveStyle == IS_Gray || g_settings.inactiveStyle == IS_Both) {
            Grayscale(g_iconBuf.data(), count);
        }
        if (g_settings.inactiveStyle == IS_Dim || g_settings.inactiveStyle == IS_Both) {
            ScalePixels(g_iconBuf.data(), count, g_settings.inactiveOpacity * 255 / 100);
        }
    }

    // 3. Compose: tile, shadow, icon.
    g_outBuf.assign(count, 0);
    if (g_settings.tiles) {
        int tw = cx + pad * 2, th = cy + pad * 2;
        BlendOver(g_outBuf.data(), w, h, GetTile(tw, th), tw, th, margin - pad,
                  margin - pad);
    }
    if (blur) {
        g_alphaBuf.resize(count);
        for (size_t i = 0; i < count; i++) g_alphaBuf[i] = g_iconBuf[i] >> 24;
        BlurAlpha(g_alphaBuf, w, h, blur);
        COLORREF color = g_settings.shadowStyle == SS_Glow ? g_settings.glowColor : RGB(0, 0, 0);
        int strength = g_settings.shadowOpacity * (g_settings.shadowStyle == SS_Glow ? 2 : 1);
        int cr = GetRValue(color), cg = GetGValue(color), cb = GetBValue(color);
        g_shadowBuf.assign(count, 0);
        for (size_t i = 0; i < count; i++) {
            int a = g_alphaBuf[i] * strength / 100;
            if (a <= 0) continue;
            if (a > 255) a = 255;
            g_shadowBuf[i] = PackPixel(a, cr * a / 255, cg * a / 255, cb * a / 255);
        }
        BlendOver(g_outBuf.data(), w, h, g_shadowBuf.data(), w, h, offX, offY);
    }
    BlendOver(g_outBuf.data(), w, h, g_iconBuf.data(), w, h, 0, 0);

    // 4. Auto-hide fade.
    if (g_fadeAlpha < 255) ScalePixels(g_outBuf.data(), count, g_fadeAlpha);

    return PresentScratch(g_scratch, dp.hdcDst, dp.x - margin, dp.y - margin, g_outBuf.data(), w, h);
}

HRESULT STDMETHODCALLTYPE IImageList_Draw_Hook(void* self, IMAGELISTDRAWPARAMS* p) {
    if (!g_inDesktopPaint || !p) {
        return IImageList_Draw_Original(self, p);
    }

    IMAGELISTDRAWPARAMS dp = {};
    DWORD size = p->cbSize < sizeof(dp) ? p->cbSize : sizeof(dp);
    memcpy(&dp, p, size);

    if (HideSelectionNow()) {
        dp.fStyle &= ~(ILD_SELECTED | ILD_FOCUS);
    }

    UINT overlay = (dp.fStyle & ILD_OVERLAYMASK) >> 8;
    UINT visibleOverlay = ShouldHideOverlay(overlay) ? 0 : overlay;

    HICON plainIcon = nullptr;
    if (g_settings.hideUacShields && !g_shieldMap.empty()) {
        auto it = g_shieldMap.find(dp.i);
        if (it != g_shieldMap.end()) plainIcon = it->second;
    }

    int cx = dp.cx, cy = dp.cy;
    if (cx <= 0 || cy <= 0) {
        int w = 0, h = 0;
        ((IImageList*)self)->GetIconSize(&w, &h);
        if (cx <= 0) cx = w;
        if (cy <= 0) cy = h;
    }

    // This icon's piece of its group's shared background goes underneath.
    if (g_settings.groupBackgrounds && g_fadeAlpha > 0 && !g_groupCells.empty()) {
        if (const GroupCell* gc = FindGroupCell(dp.x + cx / 2, dp.y + cy / 2)) {
            DrawGroupPiece(dp.hdcDst, *gc);
        }
    }

    bool inactiveFx = g_settings.inactiveStyle != IS_Normal &&
                      !IsActivePoint(dp.x + cx / 2, dp.y + cy / 2);
    bool anyFx = inactiveFx || g_settings.tiles || g_settings.shadowStyle != SS_None ||
                 g_fadeAlpha < 255;

    if (anyFx) {
        if (g_fadeAlpha == 0) return S_OK;
        if (DrawIconWithEffects(self, dp, plainIcon, visibleOverlay, cx, cy, inactiveFx)) {
            return S_OK;
        }
    }
    return DrawIconCore(self, dp, plainIcon, visibleOverlay, cx, cy, dp.hdcDst, dp.x, dp.y);
}

static void HookImageListForListView(HWND hListView) {
    if (g_imageListHooked) return;

    HIMAGELIST himl = (HIMAGELIST)SendMessageW(hListView, LVM_GETIMAGELIST, LVSIL_NORMAL, 0);
    if (!himl) {
        Wh_Log(L"Desktop listview has no image list yet");
        return;
    }

    // IUnknown x3, Add, ReplaceIcon, SetOverlayImage, Replace, AddMasked, Draw.
    void** vtable = *(void***)himl;
    void* target = vtable[8];
    if (!target) {
        Wh_Log(L"IImageList::Draw not found");
        return;
    }

    if (Wh_SetFunctionHook(target, (void*)IImageList_Draw_Hook,
                           (void**)&IImageList_Draw_Original)) {
        Wh_ApplyHookOperations();
        g_imageListHooked = true;
        Wh_Log(L"Hooked IImageList::Draw at %p", target);
    }
}

// ===========================================================================
// Lock layout
//
// Every few seconds, remember where each icon is (by name), as long as the
// desktop has its normal size. When the desktop size changes (a game switched
// resolution, a monitor was disconnected) stop remembering; when it returns
// to the remembered size, put every icon back where it was.
// ===========================================================================

struct SavedPos {
    std::wstring name;
    POINT pt;
};

static std::vector<SavedPos> g_layout;
static SIZE g_layoutSize = {};
static bool g_layoutForeign = false;
static bool g_layoutLoaded = false;
// After a restore, Windows sometimes rearranges again a few seconds later.
// Until this tick count, differences are restored instead of saved.
static DWORD g_layoutGraceUntil = 0;

static SIZE ListViewSize(HWND lv) {
    RECT rc = {};
    GetClientRect(lv, &rc);
    return {rc.right - rc.left, rc.bottom - rc.top};
}

static std::vector<SavedPos> ReadLayout(HWND lv) {
    std::vector<SavedPos> result;
    int count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    for (int i = 0; i < count; i++) {
        WCHAR text[MAX_PATH] = L"";
        LVITEMW item = {};
        item.iSubItem = 0;
        item.pszText = text;
        item.cchTextMax = MAX_PATH;
        SendMessageW(lv, LVM_GETITEMTEXTW, i, (LPARAM)&item);
        POINT pt = {};
        if (text[0] && SendMessageW(lv, LVM_GETITEMPOSITION, i, (LPARAM)&pt)) {
            result.push_back({text, pt});
        }
    }
    return result;
}

static void PersistLayout() {
    std::wstring s = std::to_wstring(g_layoutSize.cx) + L"," +
                     std::to_wstring(g_layoutSize.cy) + L"\n";
    for (const SavedPos& p : g_layout) {
        s += p.name + L"\t" + std::to_wstring(p.pt.x) + L"\t" +
             std::to_wstring(p.pt.y) + L"\n";
    }
    Wh_SetStringValue(L"layout", s.c_str());
}

static void LoadPersistedLayout() {
    g_layoutLoaded = true;
    std::vector<WCHAR> buffer(65536);
    if (!Wh_GetStringValue(L"layout", buffer.data(), buffer.size())) return;

    g_layout.clear();
    const WCHAR* p = buffer.data();
    bool first = true;
    while (*p) {
        const WCHAR* end = wcschr(p, L'\n');
        std::wstring line = end ? std::wstring(p, end) : std::wstring(p);
        if (first) {
            swscanf(line.c_str(), L"%ld,%ld", &g_layoutSize.cx, &g_layoutSize.cy);
            first = false;
        } else {
            size_t t1 = line.find(L'\t');
            size_t t2 = t1 == std::wstring::npos ? t1 : line.find(L'\t', t1 + 1);
            if (t2 != std::wstring::npos) {
                SavedPos sp;
                sp.name = line.substr(0, t1);
                sp.pt.x = _wtoi(line.c_str() + t1 + 1);
                sp.pt.y = _wtoi(line.c_str() + t2 + 1);
                g_layout.push_back(sp);
            }
        }
        if (!end) break;
        p = end + 1;
    }
    Wh_Log(L"Layout: loaded %d icons for %dx%d", (int)g_layout.size(),
           (int)g_layoutSize.cx, (int)g_layoutSize.cy);
}

static void SnapshotLayout(HWND lv) {
    if (!g_layoutLoaded) LoadPersistedLayout();
    SIZE size = ListViewSize(lv);
    if (size.cx <= 0 || size.cy <= 0) return;

    if (!g_layout.empty() &&
        (size.cx != g_layoutSize.cx || size.cy != g_layoutSize.cy)) {
        if (!g_layoutForeign) {
            Wh_Log(L"Layout: desktop is %dx%d, remembered layout is %dx%d - waiting",
                   (int)size.cx, (int)size.cy, (int)g_layoutSize.cx, (int)g_layoutSize.cy);
        }
        g_layoutForeign = true;
        return;
    }
    if (g_layoutForeign) {
        // Back to the normal size: restore once things settle, don't save.
        g_layoutForeign = false;
        g_layoutGraceUntil = GetTickCount() + 12000;
        SetTimer(lv, kRestoreTimerId, 1500, nullptr);
        return;
    }

    std::vector<SavedPos> now = ReadLayout(lv);
    bool changed = now.size() != g_layout.size();
    for (size_t i = 0; !changed && i < now.size(); i++) {
        changed = now[i].name != g_layout[i].name || now[i].pt.x != g_layout[i].pt.x ||
                  now[i].pt.y != g_layout[i].pt.y;
    }
    if (changed && (int)(g_layoutGraceUntil - GetTickCount()) > 0) {
        SetTimer(lv, kRestoreTimerId, 500, nullptr);
        return;
    }
    if (changed && !now.empty()) {
        g_layout = std::move(now);
        g_layoutSize = size;
        PersistLayout();
        Wh_Log(L"Layout: saved %d icons", (int)g_layout.size());
    }
}

static void RestoreLayout(HWND lv) {
    int count = (int)SendMessageW(lv, LVM_GETITEMCOUNT, 0, 0);
    int moved = 0;
    for (int i = 0; i < count; i++) {
        WCHAR text[MAX_PATH] = L"";
        LVITEMW item = {};
        item.pszText = text;
        item.cchTextMax = MAX_PATH;
        SendMessageW(lv, LVM_GETITEMTEXTW, i, (LPARAM)&item);
        if (!text[0]) continue;
        for (const SavedPos& sp : g_layout) {
            if (sp.name == text) {
                POINT cur = {};
                SendMessageW(lv, LVM_GETITEMPOSITION, i, (LPARAM)&cur);
                if (cur.x != sp.pt.x || cur.y != sp.pt.y) {
                    POINT pt = sp.pt;
                    SendMessageW(lv, LVM_SETITEMPOSITION32, i, (LPARAM)&pt);
                    moved++;
                }
                break;
            }
        }
    }
    Wh_Log(L"Layout: restored %d icons", moved);
}

// ===========================================================================
// Auto-hide
// ===========================================================================

static void StartFade(HWND lv, int target) {
    if (g_fadeTarget == target && g_fadeAlpha == target) return;
    g_fadeTarget = target;
    SetTimer(lv, kFadeTimerId, 16, nullptr);
}

static void NoteActivity(HWND lv) {
    g_lastActivity = GetTickCount();
    if (g_fadeTarget != 255) StartFade(lv, 255);
}

static void OnFadeTimer(HWND lv) {
    // ~200 ms fade in, ~500 ms fade out.
    int step = g_fadeTarget > g_fadeAlpha ? 22 : -9;
    g_fadeAlpha += step;
    if ((step > 0 && g_fadeAlpha >= g_fadeTarget) || (step < 0 && g_fadeAlpha <= g_fadeTarget)) {
        g_fadeAlpha = g_fadeTarget;
        KillTimer(lv, kFadeTimerId);
    }
    InvalidateRect(lv, nullptr, TRUE);
}

static void OnIdleTimer(HWND lv) {
    if (!g_settings.autoHide) return;
    if (GetTickCount() - g_lastActivity < (DWORD)g_settings.autoHideDelay * 1000 ||
        g_fadeTarget == 0) {
        return;
    }
    // Don't hide while a context menu, drag or rename is in progress.
    GUITHREADINFO gui = {};
    gui.cbSize = sizeof(gui);
    if (GetGUIThreadInfo(GetCurrentThreadId(), &gui) &&
        (gui.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE | GUI_INMOVESIZE))) {
        return;
    }
    if (GetCapture() != nullptr ||
        SendMessageW(lv, LVM_GETEDITCONTROL, 0, 0) != 0) {
        return;
    }
    StartFade(lv, 0);
}

// ===========================================================================
// Listview subclass
// ===========================================================================

static void ApplyTimers(HWND lv) {
    if (g_settings.autoHide) {
        SetTimer(lv, kIdleTimerId, 500, nullptr);
    } else {
        KillTimer(lv, kIdleTimerId);
        if (g_fadeAlpha != 255 || g_fadeTarget != 255) {
            g_fadeTarget = 255;
            SetTimer(lv, kFadeTimerId, 16, nullptr);
        }
    }
    if (g_settings.lockLayout) {
        SetTimer(lv, kLayoutTimerId, 4000, nullptr);
    } else {
        KillTimer(lv, kLayoutTimerId);
        KillTimer(lv, kRestoreTimerId);
    }
}

static LRESULT CALLBACK ListViewSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                             LPARAM lParam, DWORD_PTR) {
    if (uMsg == g_msgStart && g_msgStart) {
        g_lastActivity = GetTickCount();
        ApplyTimers(hWnd);
        if (g_settings.lockLayout) SnapshotLayout(hWnd);
        return 0;
    }
    if (uMsg == g_msgSettingsChanged && g_msgSettingsChanged) {
        LoadSettings();
        g_shieldMapDirty = true;
        g_lastActivity = GetTickCount();
        ApplyTimers(hWnd);
        if (g_settings.lockLayout) SnapshotLayout(hWnd);
        InvalidateRect(hWnd, nullptr, TRUE);
        return 0;
    }
    if (uMsg == g_msgStop && g_msgStop) {
        KillTimer(hWnd, kShieldRetryTimerId);
        KillTimer(hWnd, kFadeTimerId);
        KillTimer(hWnd, kIdleTimerId);
        KillTimer(hWnd, kLayoutTimerId);
        KillTimer(hWnd, kRestoreTimerId);
        g_fadeAlpha = g_fadeTarget = 255;
        return 0;
    }
    if (uMsg == WM_NCDESTROY) {
        // Explorer is tearing the desktop down; comctl32 drops the subclass.
        g_subclassed = false;
        g_hDesktopListView = nullptr;
        return DefSubclassProc(hWnd, uMsg, wParam, lParam);
    }

    if (uMsg == WM_TIMER) {
        switch (wParam) {
            case kShieldRetryTimerId:
                KillTimer(hWnd, kShieldRetryTimerId);
                InvalidateRect(hWnd, nullptr, FALSE);
                return 0;
            case kFadeTimerId:
                OnFadeTimer(hWnd);
                return 0;
            case kIdleTimerId:
                OnIdleTimer(hWnd);
                return 0;
            case kLayoutTimerId:
                if (g_settings.lockLayout) {
                    SnapshotLayout(hWnd);
                    // Back to the normal pace after a quick WM_SIZE check.
                    SetTimer(hWnd, kLayoutTimerId, 4000, nullptr);
                }
                return 0;
            case kRestoreTimerId:
                KillTimer(hWnd, kRestoreTimerId);
                if (g_settings.lockLayout) RestoreLayout(hWnd);
                return 0;
        }
    }

    switch (uMsg) {
        case WM_MOUSEMOVE:
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MOUSEWHEEL:
        case WM_KEYDOWN:
        case WM_SETFOCUS:
            if (g_settings.autoHide) NoteActivity(hWnd);
            break;
        case WM_SIZE:
            // React to resolution changes quickly instead of waiting for the
            // next snapshot tick.
            if (g_settings.lockLayout) SetTimer(hWnd, kLayoutTimerId, 300, nullptr);
            break;
    }

    if (IsItemChangeMessage(uMsg)) {
        g_shieldMapDirty = true;
    }

    if (uMsg == WM_PAINT || uMsg == WM_PRINTCLIENT) {
        if (!g_overlayTypesBuilt) {
            BuildOverlayTypes();
        }

        if (g_shieldMapDirty && g_settings.hideUacShields) {
            // Icons load in bursts; rebuild at most every 500 ms and make
            // sure one more repaint happens after the burst settles.
            if (GetTickCount() - g_shieldMapBuiltAt >= 500) {
                RebuildShieldMap(hWnd);
            } else {
                SetTimer(hWnd, kShieldRetryTimerId, 600, nullptr);
            }
        }

        UpdateActiveRects(hWnd);
        UpdateGroupCells(hWnd);
        if (uMsg == WM_PAINT) {
            ExpandUpdateToCells(hWnd);
        }

        g_inDesktopPaint = true;
        LRESULT result = DefSubclassProc(hWnd, uMsg, wParam, lParam);
        g_inDesktopPaint = false;
        return result;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

// ===========================================================================
// Subclass management
// ===========================================================================

static HWND FindDesktopListView() {
    HWND hShellView = nullptr;

    HWND hProgman = FindWindowW(L"Progman", nullptr);
    if (hProgman) {
        hShellView = FindWindowExW(hProgman, nullptr, L"SHELLDLL_DefView", nullptr);
    }

    if (!hShellView) {
        HWND hWorkerW = nullptr;
        while ((hWorkerW = FindWindowExW(nullptr, hWorkerW, L"WorkerW", nullptr)) != nullptr) {
            hShellView = FindWindowExW(hWorkerW, nullptr, L"SHELLDLL_DefView", nullptr);
            if (hShellView) break;
        }
    }

    if (!hShellView) return nullptr;
    return FindWindowExW(hShellView, nullptr, L"SysListView32", nullptr);
}

static bool SubclassDesktopListView() {
    g_hDesktopListView = FindDesktopListView();
    if (!g_hDesktopListView) {
        Wh_Log(L"Desktop listview not found");
        return false;
    }

    Wh_Log(L"Found desktop listview: %p", (void*)g_hDesktopListView);

    HookImageListForListView(g_hDesktopListView);

    if (WindhawkUtils::SetWindowSubclassFromAnyThread(g_hDesktopListView,
                                                      ListViewSubclassProc, 0)) {
        g_subclassed = true;
        Wh_Log(L"Subclassed desktop listview successfully");
        // Timers must be created on the listview's own thread.
        PostMessageW(g_hDesktopListView, g_msgStart, 0, 0);
        InvalidateRect(g_hDesktopListView, nullptr, TRUE);
        return true;
    }
    Wh_Log(L"Failed to subclass, error: %u", GetLastError());
    return false;
}

static void UnsubclassDesktopListView() {
    if (g_subclassed && g_hDesktopListView && IsWindow(g_hDesktopListView)) {
        DWORD_PTR ignored;
        SendMessageTimeoutW(g_hDesktopListView, g_msgStop, 0, 0, SMTO_ABORTIFHUNG, 2000,
                            &ignored);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_hDesktopListView,
                                                         ListViewSubclassProc);
        InvalidateRect(g_hDesktopListView, nullptr, TRUE);
        g_subclassed = false;
        Wh_Log(L"Removed desktop listview subclass");
    }
    g_hDesktopListView = nullptr;
}

static DWORD WINAPI RetryThreadProc(LPVOID) {
    const int MAX_RETRIES = 30;
    const DWORD RETRY_INTERVAL_MS = 1000;

    for (int i = 0; i < MAX_RETRIES && !g_stopping; i++) {
        Sleep(RETRY_INTERVAL_MS);
        if (g_stopping || g_subclassed) break;
        Wh_Log(L"Retry %d/%d: looking for desktop listview...", i + 1, MAX_RETRIES);
        if (SubclassDesktopListView()) {
            Wh_Log(L"Retry succeeded on attempt %d", i + 1);
            break;
        }
    }

    if (!g_subclassed) {
        Wh_Log(L"All retries exhausted, desktop listview never found");
    }
    return 0;
}

// ===========================================================================
// Windhawk lifecycle
// ===========================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Clean Desktop Icons: Init");

    LoadSettings();
    g_msgSettingsChanged = RegisterWindowMessageW(L"CleanDesktopIcons_SettingsChanged");
    g_msgStart = RegisterWindowMessageW(L"CleanDesktopIcons_Start");
    g_msgStop = RegisterWindowMessageW(L"CleanDesktopIcons_Stop");

    Wh_SetFunctionHook((void*)DrawTextExW, (void*)DrawTextExW_Hook,
                       (void**)&DrawTextExW_Original);
    Wh_SetFunctionHook((void*)DrawTextW, (void*)DrawTextW_Hook,
                       (void**)&DrawTextW_Original);
    Wh_SetFunctionHook((void*)ExtTextOutW, (void*)ExtTextOutW_Hook,
                       (void**)&ExtTextOutW_Original);
    Wh_SetFunctionHook((void*)DrawFocusRect, (void*)DrawFocusRect_Hook,
                       (void**)&DrawFocusRect_Original);

    HMODULE uxtheme = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (uxtheme) {
        void* p = (void*)GetProcAddress(uxtheme, "DrawThemeBackground");
        if (p) {
            Wh_SetFunctionHook(p, (void*)DrawThemeBackground_Hook,
                               (void**)&DrawThemeBackground_Original);
        }
        p = (void*)GetProcAddress(uxtheme, "DrawThemeBackgroundEx");
        if (p) {
            Wh_SetFunctionHook(p, (void*)DrawThemeBackgroundEx_Hook,
                               (void**)&DrawThemeBackgroundEx_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (!SubclassDesktopListView()) {
        Wh_Log(L"Desktop not ready, starting retry thread...");
        g_stopping = false;
        g_retryThread = CreateThread(nullptr, 0, RetryThreadProc, nullptr, 0, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    g_stopping = true;
    if (g_retryThread) {
        WaitForSingleObject(g_retryThread, 5000);
        CloseHandle(g_retryThread);
        g_retryThread = nullptr;
    }
    UnsubclassDesktopListView();
}

void Wh_ModUninit() {
    // Hooks are gone by now, so nothing can still be drawing with these.
    ClearShieldMap();
    FreeScratch(g_scratch);
    FreeScratch(g_groupScratch);
    Wh_Log(L"Clean Desktop Icons: Unloaded");
}

void Wh_ModSettingsChanged() {
    // Settings are read on the desktop's thread, where all the drawing happens.
    if (g_subclassed && g_hDesktopListView && IsWindow(g_hDesktopListView)) {
        PostMessageW(g_hDesktopListView, g_msgSettingsChanged, 0, 0);
    } else {
        LoadSettings();
        SubclassDesktopListView();
    }
}

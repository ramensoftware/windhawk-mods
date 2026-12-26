// ==WindhawkMod==
// @id              explorer-image-watermark
// @name            Explorer Image Watermark
// @name:es-ES      Marca de agua para el Explorador
// @description     Show a PNG or GIF image behind your files in File Explorer
// @description:es-ES  Muestra una imagen PNG o GIF detrás de tus archivos
// @version         1.0
// @author          K3vin090
// @github          https://github.com/K3vin090
// @donateUrl       https://www.patreon.com/cw/K3VIN090
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdiplus -lmsimg32 -lcomctl32 -lole32 -lgdi32 -lshell32 -luuid
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Explorer Watermark / Marca de agua para el Explorador

Shows a PNG or GIF image **behind your files** in File Explorer, keeping the
image's transparency.

![Watermark behind the files](https://i.imgur.com/GXLD83A.png)

## Features
* A general image for every folder, plus rules for specific folders, with or
  without subfolders
* Random image from a folder of PNG and GIF files, picked again when you go to
  another folder or open a new window or tab
* Animated GIFs, paused while the window isn't active
* Opacity, maximum size, position and margins (negative margins push the image
  past the edge)
* Mirror mode
* Shrinks the image when it doesn't fit in the window

## How to use
1. In **Settings**, choose the general image or a random image folder.
2. To use something else in one folder, add a folder rule. The most specific
   rule wins. A rule with no image and no random folder shows nothing there.

With Windhawk 2.0 the path settings have a Browse button. With older versions,
use "Copy as path" in Explorer and paste.

## Limitations
* The image can't cover the status bar, and it isn't shown in the file dialogs
  of other programs.
* Random images are taken from the chosen folder only, not its subfolders.
* Large GIFs use more memory and may be cut short.
* Other customization tools may affect how the image looks.

## Tested
* On a regular PC without glass effects, with this as the only mod.
* With the Translucent Windows mod for Windhawk.
* With [DWMBlurGlass](https://github.com/Maplespe/DWMBlurGlass).
* With [ExplorerBlurMica](https://github.com/Maplespe/ExplorerBlurMica).

## En español
Muestra una imagen PNG o GIF detrás de los archivos. Permite una imagen
general, reglas por carpeta, imágenes al azar, GIF animados, opacidad, tamaño,
posición, márgenes, modo espejo y ajuste automático al tamaño de la ventana.

Probado y funcionando en un PC sin efectos Glass con solo este mod, y también
con Translucent Windows, DWMBlurGlass y ExplorerBlurMica.

## Support
Donations are welcome / Se aceptan donaciones:
* [Ko-fi](https://ko-fi.com/k3vin79047)
* [Patreon](https://www.patreon.com/cw/K3VIN090)
## Credits
The drawing technique is based on
[explorerTool](https://github.com/Maplespe/explorerTool) (MIT) by Maplespe.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- rules:
  - - folder: ""
      $name: Folder (full path)
      $name:es-ES: Carpeta (ruta completa)
      #! $format: folderPath
    - subfolders: true
      $name: Include subfolders
      $name:es-ES: Incluir subcarpetas
    - image: ""
      $name: Image (empty = none)
      $name:es-ES: Imagen (vacía = sin marca)
      #! $format: filePath
    - randomDir: ""
      $name: Random image folder (takes priority)
      $name:es-ES: Carpeta de imágenes al azar (tiene prioridad)
      #! $format: folderPath
    - opacity: 35
      $name: Opacity (0-100)
      $name:es-ES: Opacidad (0-100)
    - size: 400
      $name: Maximum size in pixels
      $name:es-ES: Tamaño máximo en píxeles
    - position: bottomRight
      $name: Position
      $name:es-ES: Posición
      $options:
      - bottomRight: Bottom right
      - bottomLeft: Bottom left
      - topRight: Top right
      - center: Center
      $options:es-ES:
      - bottomRight: Abajo derecha
      - bottomLeft: Abajo izquierda
      - topRight: Arriba derecha
      - center: Centro
    - mirror: false
      $name: Mirror
      $name:es-ES: Espejo
    - marginX: 16
      $name: Side margin (negative goes past the edge)
      $name:es-ES: Margen lateral (negativo sale del borde)
    - marginY: 16
      $name: Vertical margin (negative goes past the edge)
      $name:es-ES: Margen vertical (negativo sale del borde)
  $name: Folder rules
  $name:es-ES: Reglas por carpeta
- imagePath: ""
  $name: Image (PNG or GIF)
  $name:es-ES: Imagen (PNG o GIF)
  #! $format: filePath
- randomDir: ""
  $name: Random image folder (general)
  $name:es-ES: Carpeta de imágenes al azar (imagen general)
  #! $format: folderPath
- opacity: 35
  $name: Opacity (0-100)
  $name:es-ES: Opacidad (0-100)
- maxSize: 400
  $name: Maximum size in pixels
  $name:es-ES: Tamaño máximo en píxeles
- position: bottomRight
  $name: Position
  $name:es-ES: Posición
  $options:
  - bottomRight: Bottom right
  - bottomLeft: Bottom left
  - topRight: Top right
  - center: Center
  $options:es-ES:
  - bottomRight: Abajo derecha
  - bottomLeft: Abajo izquierda
  - topRight: Arriba derecha
  - center: Centro
- autoFit: true
  $name: Shrink the image if it does not fit
  $name:es-ES: Encoger la imagen si no cabe en la ventana
- maxFps: 15
  $name: Maximum GIF FPS
  $name:es-ES: FPS máximos del GIF
- mirror: false
  $name: Mirror (general)
  $name:es-ES: Espejo (imagen general)
- marginX: 16
  $name: Side margin (general)
  $name:es-ES: Margen lateral (imagen general)
- marginY: 16
  $name: Vertical margin (general)
  $name:es-ES: Margen vertical (imagen general)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <algorithm>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include <objidl.h>
#include <gdiplus.h>
#include <shlobj.h>

enum class Position { BottomRight, BottomLeft, TopRight, Center };

struct Rule {
    std::wstring folder, image, randomDir;
    bool subfolders = false, mirror = false;
    int opacity = 35, size = 400, marginX = 16, marginY = 16;
    Position position = Position::BottomRight;
};

struct Frame { HBITMAP bitmap; UINT delay; };

struct ImageSet {
    std::vector<Frame> frames;
    int width = 0, height = 0;
    ULONGLONG duration = 0;
    ~ImageSet() { for (auto& f : frames) DeleteObject(f.bitmap); }
};

struct View {
    std::shared_ptr<ImageSet> set;
    const Rule* rule = nullptr;
    RECT drawn{};
    size_t frame = 0;
    ULONGLONG nextTry = 0;
    int tries = 0;
    bool resolved = false, busy = false;
};

// Read-only after Wh_ModInit: a settings change reloads the mod
static Rule g_default;
static std::vector<Rule> g_rules;
static int g_fps;
static bool g_autoFit;
static UINT g_msgStop;
static std::deque<HWND> g_queue;  // views waiting for an image
static const PCWSTR kViewProp = L"ExplorerImageWatermarkView";
static HANDLE g_wake, g_thread;
static volatile LONG g_quit;

static std::mutex g_lock;  // Protects g_views, g_cache and g_queue
static std::map<HWND, View> g_views;
static std::map<std::tuple<std::wstring, int, bool>,
    std::weak_ptr<ImageSet>> g_cache;

static const UINT_PTR kRetryTimer = 0x4B34, kSettleTimer = 0x4B35;

using FillRect_t = decltype(&FillRect);
using BeginPaint_t = decltype(&BeginPaint);
using CreateCompatibleDC_t = decltype(&CreateCompatibleDC);
using CreateWindowExW_t = decltype(&CreateWindowExW);
static FillRect_t FillRect_orig;
static BeginPaint_t BeginPaint_orig;
static CreateCompatibleDC_t CreateCompatibleDC_orig;
static CreateWindowExW_t CreateWindowExW_orig;
using DeleteDC_t = decltype(&DeleteDC);
static DeleteDC_t DeleteDC_orig;

// ---- Settings ----

template <typename... Args>
static std::wstring Text(PCWSTR name, Args... args) {
    PCWSTR raw = Wh_GetStringSetting(name, args...);
    std::wstring value = raw;
    Wh_FreeStringSetting(raw);
    // "Copy as path" adds quotes
    value.erase(std::remove(value.begin(), value.end(), L'"'), value.end());
    return value;
}

static Position ParsePosition(const std::wstring& s) {
    if (s == L"bottomLeft") return Position::BottomLeft;
    if (s == L"topRight") return Position::TopRight;
    if (s == L"center") return Position::Center;
    return Position::BottomRight;
}

static void Clamp(Rule& r) {
    r.opacity = std::clamp(r.opacity, 0, 100);
    r.size = std::clamp(r.size, 32, 2000);
}

static void LoadSettings() {
    g_fps = std::clamp(Wh_GetIntSetting(L"maxFps"), 1, 30);
    g_autoFit = Wh_GetIntSetting(L"autoFit");
    g_default.image = Text(L"imagePath");
    g_default.randomDir = Text(L"randomDir");
    g_default.opacity = Wh_GetIntSetting(L"opacity");
    g_default.size = Wh_GetIntSetting(L"maxSize");
    g_default.position = ParsePosition(Text(L"position"));
    g_default.mirror = Wh_GetIntSetting(L"mirror");
    g_default.marginX = Wh_GetIntSetting(L"marginX");
    g_default.marginY = Wh_GetIntSetting(L"marginY");
    Clamp(g_default);

    for (int i = 0;; i++) {
        Rule r;
        r.folder = Text(L"rules[%d].folder", i);
        if (r.folder.empty()) break;
        if (r.folder.size() > 3 && r.folder.back() == L'\\') r.folder.pop_back();
        r.image = Text(L"rules[%d].image", i);
        r.randomDir = Text(L"rules[%d].randomDir", i);
        r.subfolders = Wh_GetIntSetting(L"rules[%d].subfolders", i);
        r.mirror = Wh_GetIntSetting(L"rules[%d].mirror", i);
        r.opacity = Wh_GetIntSetting(L"rules[%d].opacity", i);
        r.size = Wh_GetIntSetting(L"rules[%d].size", i);
        r.position = ParsePosition(Text(L"rules[%d].position", i));
        r.marginX = Wh_GetIntSetting(L"rules[%d].marginX", i);
        r.marginY = Wh_GetIntSetting(L"rules[%d].marginY", i);
        Clamp(r);
        g_rules.push_back(std::move(r));
    }
}

// An exact match or the longest folder wins
static const Rule& FindRule(const std::wstring& folder) {
    const Rule* best = &g_default;
    size_t bestScore = 0;
    for (const Rule& r : g_rules) {
        size_t n = r.folder.size();
        if (folder.size() < n || _wcsnicmp(folder.c_str(), r.folder.c_str(), n))
            continue;
        bool exact = folder.size() == n;
        if (!exact && !(r.subfolders &&
                        (r.folder.back() == L'\\' || folder[n] == L'\\')))
            continue;
        size_t score = n * 2 + exact;
        if (score > bestScore) { best = &r; bestScore = score; }
    }
    return *best;
}

// ---- Images ----

static void Decode(ImageSet& set, const Rule& rule, const std::wstring& path) {
    using namespace Gdiplus;
    Image src(path.c_str());
    if (src.GetLastStatus() != Ok || !src.GetWidth() || !src.GetHeight()) return;

    double scale = (std::min)(
        1.0, (double)rule.size / (std::max)(src.GetWidth(), src.GetHeight()));
    int w = (std::max)(1, (int)(src.GetWidth() * scale));
    int h = (std::max)(1, (int)(src.GetHeight() * scale));
    set.width = w;
    set.height = h;

    std::vector<BYTE> buffer(src.GetPropertyItemSize(PropertyTagFrameDelay));
    auto delays = (PropertyItem*)buffer.data();
    if (!buffer.empty())
        src.GetPropertyItem(PropertyTagFrameDelay, buffer.size(), delays);

    UINT count = (std::max)(1u, src.GetFrameCount(&FrameDimensionTime));
    // At most 64 MB per image
    count = (std::min<size_t>)(count, (std::max<size_t>)(1, (64u << 20) / ((size_t)w * h * 4)));

    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    ImageAttributes attributes;
    attributes.SetWrapMode(WrapModeTileFlipXY);  // no line at the edges

    for (UINT i = 0; i < count; i++) {
        if (count > 1) src.SelectActiveFrame(&FrameDimensionTime, i);
        void* bits = nullptr;
        HBITMAP bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                          nullptr, 0);
        if (!bitmap) break;
        {
            Bitmap target(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)bits);
            Graphics g(&target);
            g.Clear(Color(0, 0, 0, 0));
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            g.SetPixelOffsetMode(PixelOffsetModeHighQuality);
            g.DrawImage(&src, Rect(0, 0, w, h), 0, 0, src.GetWidth(),
                        src.GetHeight(), UnitPixel, &attributes);
        }
        if (rule.mirror) {
            GdiFlush();
            DWORD* row = (DWORD*)bits;
            for (int y = 0; y < h; y++, row += w) std::reverse(row, row + w);
        }
        UINT delay = 0;
        if (!buffer.empty() && i < delays->length / sizeof(UINT))
            delay = ((UINT*)delays->value)[i] * 10;
        if (delay <= 10) delay = 100;  // same as web browsers
        set.frames.push_back({bitmap, delay});
        set.duration += delay;
    }
}

// Returns the fixed image, or a random one without repeating the last
static std::wstring PickImage(const Rule& rule) {
    if (rule.randomDir.empty()) return rule.image;
    std::vector<std::wstring> files;
    WIN32_FIND_DATAW data;
    HANDLE find = FindFirstFileW((rule.randomDir + L"\\*").c_str(), &data);
    if (find == INVALID_HANDLE_VALUE) return rule.image;
    do {
        PCWSTR ext = wcsrchr(data.cFileName, L'.');
        if (!(data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && ext &&
            (!_wcsicmp(ext, L".png") || !_wcsicmp(ext, L".gif")))
            files.push_back(rule.randomDir + L"\\" + data.cFileName);
    } while (FindNextFileW(find, &data));
    FindClose(find);
    if (files.empty()) return rule.image;

    std::lock_guard<std::mutex> guard(g_lock);
    static std::mt19937 random{(unsigned)GetTickCount() ^ GetCurrentProcessId()};
    static std::wstring last;
    if (files.size() > 1)
        files.erase(std::remove(files.begin(), files.end(), last), files.end());
    last = files[random() % files.size()];
    return last;
}

// Runs on the worker thread, which owns GDI+
static std::shared_ptr<ImageSet> LoadSet(const Rule& rule, const std::wstring& path) {
    if (path.empty()) return nullptr;
    auto key = std::make_tuple(path, rule.size, rule.mirror);
    {
        std::lock_guard<std::mutex> guard(g_lock);
        auto found = g_cache.find(key);
        if (found != g_cache.end()) {
            if (auto cached = found->second.lock()) return cached;
            g_cache.erase(found);
        }
    }
    auto set = std::make_shared<ImageSet>();
    Decode(*set, rule, path);
    if (set->frames.empty()) {
        Wh_Log(L"Could not load: %s", path.c_str());
        return nullptr;
    }
    std::lock_guard<std::mutex> guard(g_lock);
    g_cache[key] = set;
    return set;
}

static size_t FrameAt(const ImageSet& set) {
    if (set.frames.size() < 2) return 0;
    ULONGLONG t = GetTickCount64() % set.duration;
    size_t i = 0;
    while (t >= set.frames[i].delay) t -= set.frames[i++].delay;
    return i;
}

// ---- Views ----

// false = the view is not active yet; try again
static bool FolderOf(HWND view, std::wstring& out) {
    HWND defView = GetParent(view), tab = defView;
    WCHAR cls[64];
    while ((tab = GetParent(tab)))
        if (GetClassNameW(tab, cls, 64) && !wcscmp(cls, L"ShellTabWindowClass"))
            break;
    if (!tab) return true;  // dialogs: general rule

    // Undocumented message; it does not add a reference
    auto browser = (IShellBrowser*)SendMessageW(tab, WM_USER + 7, 0, 0);
    IShellView* shellView = nullptr;
    if (!browser || FAILED(browser->QueryActiveShellView(&shellView)))
        return false;

    bool ok = false;
    HWND active = nullptr;
    shellView->GetWindow(&active);
    IFolderView* folderView = nullptr;
    if (active == defView &&
        SUCCEEDED(shellView->QueryInterface(IID_PPV_ARGS(&folderView)))) {
        IPersistFolder2* folder = nullptr;
        if (SUCCEEDED(folderView->GetFolder(IID_PPV_ARGS(&folder)))) {
            PIDLIST_ABSOLUTE pidl = nullptr;
            if (SUCCEEDED(folder->GetCurFolder(&pidl))) {
                WCHAR path[MAX_PATH];
                if (SHGetPathFromIDListW(pidl, path)) out = path;
                CoTaskMemFree(pidl);
                ok = true;
            }
            folder->Release();
        }
        folderView->Release();
    }
    shellView->Release();
    return ok;
}

// Finds the folder on the UI thread and queues the image for the worker
static void Resolve(HWND hWnd) {
    {
        std::lock_guard<std::mutex> guard(g_lock);
        View& v = g_views[hWnd];
        ULONGLONG now = GetTickCount64();
        if (v.resolved || v.busy || now < v.nextTry) return;
        v.busy = true;  // COM calls below may reenter
        v.nextTry = now + 250;
    }
    std::wstring folder;
    bool known = FolderOf(hWnd, folder);
    const Rule& rule = FindRule(folder);

    std::lock_guard<std::mutex> guard(g_lock);
    View& v = g_views[hWnd];
    v.resolved = known;
    v.busy = false;
    if (v.rule != &rule) {
        v.rule = &rule;
        v.set.reset();
        if (std::find(g_queue.begin(), g_queue.end(), hWnd) == g_queue.end())
            g_queue.push_back(hWnd);
        if (g_wake) SetEvent(g_wake);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
    if (!known && v.tries++ < 10) SetTimer(hWnd, kRetryTimer, 300, nullptr);
}

static RECT ImageRect(HWND hWnd, const ImageSet& set, const Rule& rule) {
    Position position = rule.position;
    RECT c;
    GetClientRect(hWnd, &c);
    int width = set.width, height = set.height;
    if (g_autoFit) {  // only shrinks, keeping the aspect ratio
        bool centered = position == Position::Center;
        double scale = (std::min)(
            {1.0, (double)(c.right - (centered ? 0 : rule.marginX)) / width,
             (double)(c.bottom - (centered ? 0 : rule.marginY)) / height});
        scale = (std::max)(scale, 0.0);
        width = (std::max)(1, (int)(width * scale));
        height = (std::max)(1, (int)(height * scale));
    }
    int x = c.right - width - rule.marginX;
    int y = c.bottom - height - rule.marginY;
    if (position == Position::BottomLeft) x = rule.marginX;
    if (position == Position::TopRight) y = rule.marginY;
    if (position == Position::Center) {
        x = (c.right - width) / 2;
        y = (c.bottom - height) / 2;
    }
    return {x, y, x + width, y + height};
}

// ---- Hooks ----

// DC that each view last painted into, per thread. A DC value has a single
// owner: it is forgotten as soon as it is deleted or handed to someone else.
// WM_PAINT alone isn't enough: in testing, it didn't cover the view's drawing.
struct Slot { HDC dc; HWND view; };
static thread_local Slot t_slots[32];
static thread_local unsigned t_next;

static void Forget(HDC dc) {
    for (Slot& s : t_slots)
        if (s.dc == dc) s = {};
}

static void Remember(HWND hWnd, HDC dc) {
    Forget(dc);
    if (!hWnd || !dc || !GetPropW(hWnd, kViewProp)) return;
    Slot* target = nullptr;
    for (Slot& s : t_slots) {
        if (s.view == hWnd) { target = &s; break; }
        if (!s.view && !target) target = &s;
    }
    if (!target) target = &t_slots[t_next++ % ARRAYSIZE(t_slots)];
    *target = {dc, hWnd};
}

static HDC WINAPI BeginPaint_hook(HWND hWnd, LPPAINTSTRUCT ps) {
    HDC hdc = BeginPaint_orig(hWnd, ps);
    Remember(hWnd, hdc);
    return hdc;
}

static HDC WINAPI CreateCompatibleDC_hook(HDC hdc) {
    HDC result = CreateCompatibleDC_orig(hdc);
    Remember(WindowFromDC(hdc), result);
    return result;
}

static BOOL WINAPI DeleteDC_hook(HDC hdc) {
    Forget(hdc);
    return DeleteDC_orig(hdc);
}

// Most FillRect calls stop here without taking the lock
static HWND ViewOf(HDC hdc) {
    for (const Slot& s : t_slots) {
        if (s.dc != hdc || !s.view) continue;
        std::lock_guard<std::mutex> guard(g_lock);
        return g_views.count(s.view) ? s.view : nullptr;
    }
    return nullptr;
}

// Explorer fills the background, then draws the files: draw in between
static int WINAPI FillRect_hook(HDC hdc, const RECT* rc, HBRUSH brush) {
    int result = FillRect_orig(hdc, rc, brush);
    HWND hWnd = rc ? ViewOf(hdc) : nullptr;
    if (!hWnd) return result;
    Resolve(hWnd);

    std::shared_ptr<ImageSet> set;
    RECT image, hit;
    size_t frame;
    int opacity;
    bool moved;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        auto it = g_views.find(hWnd);
        if (it == g_views.end() || !it->second.set) return result;
        View& v = it->second;
        set = v.set;
        opacity = v.rule->opacity;
        image = ImageRect(hWnd, *set, *v.rule);
        moved = !IsRectEmpty(&v.drawn) && !EqualRect(&v.drawn, &image);
        v.drawn = image;
        frame = v.frame = FrameAt(*set);
    }
    if (moved) InvalidateRect(hWnd, nullptr, TRUE);
    if (!IntersectRect(&hit, rc, &image)) return result;

    // _orig: must not change the remembered DC
    HDC memory = CreateCompatibleDC_orig(hdc);
    if (!memory) return result;
    int saved = SaveDC(hdc);
    IntersectClipRect(hdc, hit.left, hit.top, hit.right, hit.bottom);
    HGDIOBJ previous = SelectObject(memory, set->frames[frame].bitmap);
    BLENDFUNCTION blend{AC_SRC_OVER, 0, (BYTE)(opacity * 255 / 100), AC_SRC_ALPHA};
    AlphaBlend(hdc, image.left, image.top, image.right - image.left,
               image.bottom - image.top, memory, 0, 0, set->width, set->height,
               blend);
    SelectObject(memory, previous);
    DeleteDC(memory);
    RestoreDC(hdc, saved);
    return result;
}

static LRESULT CALLBACK ParentProc(HWND, UINT, WPARAM, LPARAM, DWORD_PTR);

static LRESULT CALLBACK ViewProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp,
                                 DWORD_PTR) {
    if (msg == g_msgStop) {
        // Removed on the window's own thread, so no timer can be re-armed
        KillTimer(hWnd, kRetryTimer);
        RemovePropW(hWnd, kViewProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, ViewProc);
        return 0;
    }
    if (msg == WM_TIMER && wp == kRetryTimer) {
        KillTimer(hWnd, kRetryTimer);
        InvalidateRect(hWnd, nullptr, TRUE);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemovePropW(hWnd, kViewProp);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(GetParent(hWnd),
                                                         ParentProc);
        std::lock_guard<std::mutex> guard(g_lock);
        g_views.erase(hWnd);
    }
    LRESULT result = DefSubclassProc(hWnd, msg, wp, lp);
    if (msg == WM_SIZE) InvalidateRect(hWnd, nullptr, TRUE);  // no leftovers
    return result;
}

// The parent (SHELLDLL_DefView) gets the resize
static LRESULT CALLBACK ParentProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp,
                                   DWORD_PTR data) {
    HWND view = (HWND)data;
    if (msg == g_msgStop) {
        KillTimer(hWnd, kSettleTimer);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(hWnd, ParentProc);
        return 0;
    }
    if (msg == WM_TIMER && wp == kSettleTimer) {
        KillTimer(hWnd, kSettleTimer);
        InvalidateRect(view, nullptr, TRUE);
        return 0;
    }
    LRESULT result = DefSubclassProc(hWnd, msg, wp, lp);
    if (msg == WM_SIZE) {
        InvalidateRect(view, nullptr, TRUE);
        SetTimer(hWnd, kSettleTimer, 150, nullptr);  // once dragging ends
    }
    return result;
}

static void Attach(HWND hWnd) {
    WCHAR cls[64];
    if (!GetClassNameW(hWnd, cls, 64) || wcscmp(cls, L"DirectUIHWND")) return;
    if (!GetClassNameW(GetParent(hWnd), cls, 64) ||
        wcscmp(cls, L"SHELLDLL_DefView")) return;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        g_views[hWnd];
    }
    SetPropW(hWnd, kViewProp, (HANDLE)1);
    if (WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, ViewProc, 0)) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(GetParent(hWnd), ParentProc,
                                                      (DWORD_PTR)hWnd);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

static HWND WINAPI CreateWindowExW_hook(DWORD ex, LPCWSTR cls, LPCWSTR name,
                                        DWORD style, int x, int y, int w, int h,
                                        HWND parent, HMENU menu,
                                        HINSTANCE instance, LPVOID param) {
    HWND hWnd = CreateWindowExW_orig(ex, cls, name, style, x, y, w, h, parent,
                                     menu, instance, param);
    if (hWnd) Attach(hWnd);
    return hWnd;
}

// Loads the queued images. GDI+ starts and stops on this thread only
static void LoadQueued() {
    while (!InterlockedCompareExchange(&g_quit, 0, 0)) {
        HWND hWnd;
        const Rule* rule;
        {
            std::lock_guard<std::mutex> guard(g_lock);
            if (g_queue.empty()) return;
            hWnd = g_queue.front();
            g_queue.pop_front();
            auto it = g_views.find(hWnd);
            if (it == g_views.end()) continue;
            rule = it->second.rule;
        }
        auto set = LoadSet(*rule, PickImage(*rule));
        {
            std::lock_guard<std::mutex> guard(g_lock);
            auto it = g_views.find(hWnd);
            if (it == g_views.end() || it->second.rule != rule) continue;
            it->second.set = std::move(set);
        }
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

// Single worker: loads images and animates GIFs. It sleeps until signaled
static DWORD WINAPI Worker(LPVOID) {
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR token;
    if (Gdiplus::GdiplusStartup(&token, &input, nullptr) != Gdiplus::Ok) return 0;
    DWORD wait = 0;
    while (true) {
        WaitForSingleObject(g_wake, wait);
        LoadQueued();
        if (InterlockedCompareExchange(&g_quit, 0, 0)) break;
        std::vector<std::pair<HWND, RECT>> dirty;
        wait = INFINITE;
        {
            std::lock_guard<std::mutex> guard(g_lock);
            for (auto& [hWnd, v] : g_views) {
                if (!v.set || v.set->frames.size() < 2) continue;
                wait = (std::min)(wait, (DWORD)500);  // GIF in the background
                HWND root = GetAncestor(hWnd, GA_ROOT);
                if (!IsWindowVisible(hWnd) || IsIconic(root) ||
                    GetForegroundWindow() != root) continue;
                wait = (std::min)(wait, (DWORD)(1000 / g_fps));
                if (FrameAt(*v.set) != v.frame) dirty.push_back({hWnd, v.drawn});
            }
        }
        for (auto& [hWnd, rect] : dirty) InvalidateRect(hWnd, &rect, TRUE);
    }
    Gdiplus::GdiplusShutdown(token);
    return 0;
}

// ---- Lifecycle ----

BOOL Wh_ModInit() {
    LoadSettings();
    g_msgStop = RegisterWindowMessageW(L"K3_WatermarkStop");
    WindhawkUtils::SetFunctionHook(FillRect, FillRect_hook, &FillRect_orig);
    WindhawkUtils::SetFunctionHook(BeginPaint, BeginPaint_hook, &BeginPaint_orig);
    WindhawkUtils::SetFunctionHook(CreateCompatibleDC, CreateCompatibleDC_hook,
                                   &CreateCompatibleDC_orig);
    WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_hook,
                                   &CreateWindowExW_orig);
    WindhawkUtils::SetFunctionHook(DeleteDC, DeleteDC_hook, &DeleteDC_orig);
    return TRUE;
}

// Attaches to views that were already open
static BOOL CALLBACK EnumChild(HWND child, LPARAM) {
    Attach(child);
    return TRUE;
}

static BOOL CALLBACK EnumTop(HWND top, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(top, &pid);
    if (pid == GetCurrentProcessId()) EnumChildWindows(top, EnumChild, 0);
    return TRUE;
}

void Wh_ModAfterInit() {
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, Worker, nullptr, 0, nullptr);
    EnumWindows(EnumTop, 0);
}

void Wh_ModUninit() {
    if (g_thread) {
        InterlockedExchange(&g_quit, 1);
        SetEvent(g_wake);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
    }
    if (g_wake) CloseHandle(g_wake);

    std::vector<HWND> views;
    {
        std::lock_guard<std::mutex> guard(g_lock);
        for (auto& entry : g_views) views.push_back(entry.first);
    }
    for (HWND hWnd : views) {
        SendMessageW(hWnd, g_msgStop, 0, 0);
        SendMessageW(GetParent(hWnd), g_msgStop, 0, 0);
        InvalidateRect(hWnd, nullptr, TRUE);
    }
    g_views.clear();
    g_cache.clear();
    g_rules.clear();
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    *bReload = TRUE;
    return TRUE;
}
// ==WindhawkMod==
// @id              quicklook-fast
// @name            QuickLook Fast
// @description     macOS-style Quick Look for File Explorer and the Desktop: press Space to preview files, PDFs, videos, syntax-highlighted code and interactable folders
// @version         1.5.0
// @author          rebum
// @github           https://github.com/restaffbleh
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lshlwapi -lshell32 -luser32 -lgdi32 -ldwmapi -lmsimg32 -ladvapi32 -luuid -lshcore -lcomctl32 -lruntimeobject -lmfplat -lmfuuid -lgdiplus
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# QuickLook Fast

Select a file or folder in File Explorer (or on the Desktop) and press **Space** to preview it.
Press **Space** or **Esc** again to close. Arrow keys keep working in Explorer and the
preview follows your selection. **Enter** opens the item as usual and closes the preview.
You can drag the preview by its title bar, **resize it from any edge or corner**, and scroll with the mouse wheel.

## What can be previewed
* **Folders** - an interactable list of what is inside (icons, size, date; folders first, hidden files skipped).
  * **Click** to select an item.
  * **Double-click** a folder to browse inside it (use the **←** pill button in the title bar to go back), or double-click a file to open it in its default app (keeps the preview open until you press Space).
  * **Middle-click** a file to preview it directly inside Quick Look.
  * **Right-click** any item for a context menu (Open, Preview, Show in Explorer, Copy path).
* **Videos** - native hardware/Media Foundation playback with a floating control dock (morphing play/pause FAB, scrub slider, timestamps, and mute toggle; falls back to thumbnail if a codec is unsupported).
* **PDFs** - rendered natively with Windows' built-in PDF engine (Windows.Data.Pdf), page by page
  on a background thread. Password-protected PDFs fall back to the Windows preview handler.
  Supports **Ctrl + Mouse Wheel** or **Ctrl + +/-/0** to zoom. Pages fit the window width when you resize.
* **Images** - shown instantly from the shell thumbnail, then swapped for the **full-resolution** decode (WIC, EXIF-rotated) as soon as it is ready.
  **Scroll the mouse wheel to zoom** toward the cursor (no Ctrl needed), drag with the middle/right mouse button (or Shift + drag, or left-drag with Draw off) to pan, double-click or **Ctrl + 0** to reset.
* **Text and code** - VS Code-style syntax highlighting with line numbers. **Click and drag to select, double-click a word, Ctrl + A / Ctrl + C to copy** (or right-click).
  Long lines scroll sideways (**Shift + Wheel**, horizontal wheel/touchpad). **Ctrl + Mouse Wheel** or **Ctrl + +/-/0** zooms the font.
* Switching to another file/folder inside a previewed folder **swipes** the new page in from the right (and back out to the right when going back).
* Open/close and folder switching run on the **GPU (DirectComposition)**: the snapshot is uploaded once and only a transform changes per frame, so they hold the display's full refresh rate. Falls back to the CPU path if the GPU is unavailable.
* The preview **opens from, and closes back into, the item** you selected in Explorer / on the Desktop with a springy animation.
* **Everything else** (Office, mail, ...) - the same Preview Handlers as the Explorer preview pane,
  hosted out-of-process in prevhost.exe.

## Why it is fast
* The preview window and fonts are created once and only shown/hidden.
* Open/close/zoom/scroll/transition animations are VSync-locked to your monitor refresh rate (144Hz+) via DwmFlush + QPC, using critically-damped springs and cached syntax spans.
* The keyboard hook lives on its own tiny thread and never waits on preview work.
* PDF rendering and video decoding happen off the UI thread.

## NOTE
vibecoded
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- widthPercent: 60
  $name: Window width (% of screen work area)
- heightPercent: 70
  $name: Window height (% of screen work area)
- closeOnFocusLoss: true
  $name: Close preview when Explorer loses focus
- macosAnimation: true
  $name: macOS-style zoom & fade animation when opening/closing (VSync 144Hz+)
- allowInProcHandlers: false
  $name: Allow in-process preview handlers (faster for some, but a buggy handler can crash Explorer)
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <cwctype>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include <windows.h>
#include <windowsx.h>
#include <unknwn.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>
#include <shcore.h>
#include <propsys.h>
#include <exdisp.h>
#include <servprov.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <wincodec.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfmediaengine.h>
#include <uiautomation.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>

namespace Gdiplus {
using std::min;
using std::max;
}
#include <gdiplus.h>

#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Data.Pdf.h>

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

template <class T>
struct CP {
    T* p = nullptr;
    CP() = default;
    ~CP() { reset(); }
    CP(const CP&) = delete;
    CP& operator=(const CP&) = delete;
    void reset() { if (p) { p->Release(); p = nullptr; } }
    T** put() { reset(); return &p; }
    T* get() const { return p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
    void attach(T* x) { reset(); p = x; }
};

static const GUID kSidTopLevelBrowser =
    {0x4C96BE40, 0x915C, 0x11CF, {0x99, 0xD3, 0x00, 0xAA, 0x00, 0x4A, 0xE8, 0x37}};
static const WCHAR kPreviewHandlerIID[] = L"{8895b1c6-b41f-4c1c-a562-0d564250836f}";
// CLSID_CUIAutomation / IID_IUIAutomation (spelled out so no extra import library is needed)
static const GUID kClsidUIA = {0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};
static const GUID kIidUIA = {0x30cbe57d, 0xd9d0, 0x452a, {0xab, 0x13, 0x7a, 0xc5, 0xac, 0x48, 0x25, 0xee}};

#define WM_QL_TOGGLE      (WM_APP + 1)
#define WM_QL_HIDE        (WM_APP + 2)
#define WM_QL_KICK        (WM_APP + 3)
#define WM_QL_PDFPAGE     (WM_APP + 4)   // wParam = generation, lParam = HBITMAP
#define WM_QL_PDFINFO     (WM_APP + 5)   // wParam = generation, lParam = page count
#define WM_QL_PDFFAIL     (WM_APP + 6)   // wParam = generation
#define WM_QL_VIDEO_META  (WM_APP + 7)   // wParam = generation
#define WM_QL_VIDEO_ENDED (WM_APP + 8)   // wParam = generation
#define WM_QL_VIDEO_ERR   (WM_APP + 9)   // wParam = generation
#define WM_QL_ZOOM        (WM_APP + 10)  // wParam = 1 (in), -1 (out), 0 (reset)
#define WM_QL_UNDO        (WM_APP + 11)
#define WM_QL_IMGFULL     (WM_APP + 12)  // wParam = generation, lParam = HBITMAP (full-res image)
#define WM_QL_COPY        (WM_APP + 13)  // copy text selection
#define WM_QL_SELALL      (WM_APP + 14)  // select all text

#define ID_CTX_OPEN       1001
#define ID_CTX_PREVIEW    1002
#define ID_CTX_EXPLORER   1003
#define ID_CTX_COPYPATH   1004
#define ID_CTX_COPYSEL    1005
#define ID_CTX_SELALL     1006

static const wchar_t* kWndClass = L"WhQuickLookFastWnd";
static const wchar_t* kHostClass = L"WhQuickLookFastHost";

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

static struct {
    int w = 60;
    int h = 70;
    bool closeOnFocusLoss = true;
    bool macosAnim = true;
    bool inproc = false;
} g_set;

enum Mode { M_CARD, M_IMAGE, M_TEXT, M_HANDLER, M_FOLDER, M_PDF, M_VIDEO, M_AUDIO };
enum AnimMode { ANIM_NONE, ANIM_OPEN, ANIM_CLOSE };

struct Entry {
    std::wstring name, size, date;
    bool dir = false;
    int icon = 0;
};
struct PdfPage {
    HBITMAP hb = nullptr;
    int w = 0, h = 0;
};
struct NavFrame {
    std::wstring path;
    int scroll = 0;
};

static HWND g_hwnd = nullptr, g_host = nullptr;
static std::atomic<bool> g_visible{false};
static bool g_busy = false;
static bool g_keepOpenOnLaunch = false;
static bool g_otherAppWasFg = false;
static HANDLE g_uiThread = nullptr, g_hookThread = nullptr, g_hookReady = nullptr, g_pdfEvent = nullptr;
static DWORD g_uiTid = 0, g_hookTid = 0;
static HHOOK g_hook = nullptr;
static bool g_spaceSwallowed = false;

static int g_dpi = 96;
static HFONT g_fTitle, g_fInfo, g_fMono, g_fBody, g_fBodyBold;

// Monochrome Grey & Black M3 Expressive tokens
struct Theme {
    COLORREF surface;
    COLORREF surfaceContainer;
    COLORREF surfaceContainerHigh;
    COLORREF surfaceContainerHighest;
    COLORREF onSurface;
    COLORREF onSurfaceVariant;
    COLORREF primary;
    COLORREF onPrimary;
    COLORREF primaryContainer;
    COLORREF onPrimaryContainer;
};
static Theme g_th;
static bool g_dark = true;

// 144Hz+ VSync animation state (QPC + cached DIB + UpdateLayeredWindow)
static AnimMode g_animMode = ANIM_NONE;
static LARGE_INTEGER g_qpcFreq = {};
static LARGE_INTEGER g_animStartQpc = {};
static int g_targetX = 0, g_targetY = 0, g_targetW = 900, g_targetH = 600;
static HDC g_animDc = nullptr, g_ulwDc = nullptr;
static HBITMAP g_animBmp = nullptr, g_ulwBmp = nullptr;
static void* g_animBits = nullptr;
static void* g_ulwBits = nullptr;
static int g_animBufW = 0, g_animBufH = 0;
static int g_ulwBufW = 0, g_ulwBufH = 0;
static Gdiplus::Bitmap* g_gpAnim = nullptr;  // PARGB view of g_animBits
static Gdiplus::Bitmap* g_gpUlw = nullptr;   // PARGB view of g_ulwBits (GDI+ draws with real alpha here)

static CP<IShellItem> g_explorerCur;  // current Explorer selection
static CP<IShellItem> g_cur;          // currently displayed item
static CP<IPreviewHandler> g_ph;
static Mode g_mode = M_CARD;
static std::wstring g_name, g_path, g_info;
static HBITMAP g_bmp = nullptr;
static std::vector<std::wstring> g_lines;
static bool g_trunc = false;

// smooth scrolling (pixels): critically-damped spring on both axes
static double g_scrollY = 0.0, g_scrollTarget = 0.0, g_scrollVel = 0.0;
static double g_scrollX = 0.0, g_scrollXTarget = 0.0, g_scrollXVel = 0.0;
static bool g_scrollActive = false;
static LARGE_INTEGER g_scrollLastQpc = {};

// zoom & pan (image zoom is animated; *T are the targets)
static double g_zoom = 1.0, g_zoomT = 1.0;
static int g_textPt = 10;
static int g_panX = 0, g_panY = 0;
static double g_panXd = 0.0, g_panYd = 0.0, g_panXT = 0.0, g_panYT = 0.0;
static bool g_zoomActive = false;
static LARGE_INTEGER g_zoomLastQpc = {};
static bool g_panning = false;
static POINT g_panStart = {};
static int g_panOrigX = 0, g_panOrigY = 0;

// full-resolution image (decoded with WIC on a worker thread)
static bool g_bmpHQ = false;                 // g_bmp is a top-down premultiplied DIB we decoded ourselves
static Gdiplus::Bitmap* g_gpImg = nullptr;   // GDI+ wrapper over g_bmp's bits

// text view: metrics, selection, cached highlight spans
struct TextPos { int line = 0, col = 0; };
struct SpanRec { int start, len; COLORREF col; };
static int g_lineH = 16, g_charW = 8, g_tmH = 13;
static int g_maxLineLen = 0;
static TextPos g_selA, g_selB;
static bool g_selecting = false;
static std::atomic<bool> g_hasSel{false};
static std::vector<std::vector<SpanRec>> g_spans;
static std::vector<unsigned char> g_spanOk;

// window resize / hover / origin animation
static bool g_resizing = false;
static int g_resEdge = 0;
static POINT g_resStart = {};
static RECT g_resRect = {};
static int g_userW = 0, g_userH = 0;
static int g_hoverBtn = 0;  // 1 = back, 2 = close
static bool g_hasOrigin = false;
static RECT g_originRect = {};
static CP<IUIAutomation> g_uia;

// container-transform between previews inside a previewed folder
static bool g_navActive = false, g_navHasOld = false, g_navHasRow = false;
static int g_navDir = 1;
static LARGE_INTEGER g_navStart = {};
static RECT g_navRow = {};
static HDC g_navOldDc = nullptr, g_navNewDc = nullptr;
static HBITMAP g_navOldBmp = nullptr, g_navNewBmp = nullptr;
static void* g_navOldBits = nullptr;
static void* g_navNewBits = nullptr;
static int g_navW = 0, g_navH = 0;
static Gdiplus::Bitmap* g_navOldGp = nullptr;
static Gdiplus::Bitmap* g_navNewGp = nullptr;

// persistent paint back buffer
static HDC g_bbDc = nullptr;
static HBITMAP g_bbBmp = nullptr;
static HGDIOBJ g_bbOld = nullptr;
static int g_bbW = 0, g_bbH = 0;
static bool g_bbFull = false;

// visual image annotations (ephemeral, never saved to disk)
struct AnnStroke {
    COLORREF color;
    float width;
    std::vector<Gdiplus::PointF> pts;  // normalized [0..1] image coords
};
static std::vector<AnnStroke> g_strokes;
static bool g_annActive = true;
static bool g_annDrawing = false;
static COLORREF g_annColor = RGB(255, 82, 82);
static const COLORREF kAnnPalette[5] = {
    RGB(255, 82, 82),    // red
    RGB(255, 215, 64),   // yellow
    RGB(105, 240, 174),  // green
    RGB(64, 196, 255),   // blue
    RGB(245, 245, 245)   // white
};

// folder + navigation
static std::vector<Entry> g_entries;
static HIMAGELIST g_himl = nullptr;
static int g_folderHover = -1;
static int g_folderSel = -1;
static bool g_trackingMouse = false;
static std::vector<NavFrame> g_navStack;
static std::vector<NavFrame> g_fwdStack;
static bool g_isZip = false;

// pdf
static std::vector<PdfPage> g_pages;
static uint32_t g_pdfTotal = 0;
static std::atomic<unsigned> g_gen{0};
static std::atomic<int> g_pdfWant{0};
static std::atomic<int> g_workers{0};

// video
class VideoNotify;
static CP<IMFMediaEngine> g_mediaEngine;
static CP<VideoNotify> g_videoNotify;
static CP<IWICBitmap> g_videoWic;
static void* g_videoBits = nullptr;
static int g_videoW = 0, g_videoH = 0;
static double g_videoDuration = 0.0;
static bool g_videoPlaying = false;
static bool g_videoMuted = false;
static bool g_videoFirstFrame = false;
static bool g_videoScrubbing = false;
static DWORD g_lastUiTick = 0;

static const DWORD kMaxText = 96 * 1024;
static const uint32_t kMaxPdfPages = 100;
static const size_t kMaxFolderRows = 400;

static int Sc(int v) { return MulDiv(v, g_dpi, 96); }
static int TitleH() { return Sc(54); }
static int BackBtnW() { return g_navStack.empty() ? 0 : Sc(48); }
static int VideoDockH() { return Sc(76); }
static int TextGutterW() { return Sc(52); }
static int TextLeftX() { return TextGutterW() + Sc(12); }
static int EdgeHit(int x, int y, int W, int H) {
    int b = Sc(6), e = 0;
    if (x < b) e |= 1;
    if (x >= W - b) e |= 2;
    if (y < b) e |= 4;
    if (y >= H - b) e |= 8;
    return e;
}
static double TextMaxScrollX(int W) {
    int viewW = W - TextLeftX() - Sc(16);
    int contentW = g_maxLineLen * g_charW;
    return std::max(0.0, (double)(contentW - viewW));
}
static void CopyTextToClipboard(const std::wstring& text);

static void LoadSettings() {
    g_set.w = std::clamp(Wh_GetIntSetting(L"widthPercent"), 20, 100);
    g_set.h = std::clamp(Wh_GetIntSetting(L"heightPercent"), 20, 100);
    g_set.closeOnFocusLoss = Wh_GetIntSetting(L"closeOnFocusLoss") != 0;
    g_set.macosAnim = Wh_GetIntSetting(L"macosAnimation") != 0;
    g_set.inproc = Wh_GetIntSetting(L"allowInProcHandlers") != 0;
}

static HFONT MakeFont(const wchar_t* face, int pt, int weight) {
    return CreateFontW(-MulDiv(pt, g_dpi, 72), 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, face);
}

static void UpdateTextMetrics() {
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return;
    HGDIOBJ old = SelectObject(dc, g_fMono);
    TEXTMETRICW tm = {};
    GetTextMetricsW(dc, &tm);
    SelectObject(dc, old);
    DeleteDC(dc);
    g_tmH = tm.tmHeight;
    g_lineH = tm.tmHeight + Sc(3);
    g_charW = std::max<int>(1, (int)tm.tmAveCharWidth);
}

// ---------------------------------------------------------------------------
// File type tables
// ---------------------------------------------------------------------------

static const wchar_t* kImageExt[] = {
    L"jpg", L"jpeg", L"jpe", L"jfif", L"png", L"gif", L"bmp", L"webp", L"heic", L"heif", L"avif",
    L"tif", L"tiff", L"ico", L"jxr", L"dng", L"cr2", L"cr3", L"nef", L"arw", L"orf", L"rw2"};

static const wchar_t* kVideoExt[] = {
    L"mp4", L"m4v", L"mov", L"mkv", L"avi", L"wmv", L"webm", L"mpg", L"mpeg", L"flv", L"3gp", L"ts"};

static const wchar_t* kAudioExt[] = {
    L"mp3", L"wav", L"flac", L"aac", L"m4a", L"ogg", L"opus", L"wma", L"aiff", L"aif", L"alac"};

static const wchar_t* kTextExt[] = {
    L"txt", L"md", L"markdown", L"log", L"json", L"jsonc", L"xml", L"csv", L"tsv", L"ini", L"cfg",
    L"conf", L"toml", L"yaml", L"yml", L"env", L"c", L"h", L"cpp", L"cc", L"cxx", L"hpp", L"hxx",
    L"cs", L"py", L"js", L"mjs", L"tsx", L"jsx", L"java", L"kt", L"go", L"rs", L"rb", L"php",
    L"sh", L"bash", L"zsh", L"bat", L"cmd", L"ps1", L"psm1", L"sql", L"css", L"scss", L"less",
    L"html", L"htm", L"svg", L"lua", L"r", L"swift", L"dart", L"vue", L"gitignore",
    L"gitattributes", L"cmake", L"mk", L"inf", L"reg", L"rc", L"def", L"asm", L"s", L"vb", L"vbs",
    L"tex", L"srt", L"vtt", L"diff", L"patch"};

template <size_t N>
static bool InList(const wchar_t* (&arr)[N], const std::wstring& e) {
    for (auto* a : arr) if (e == a) return true;
    return false;
}

static std::wstring ExtOf(const std::wstring& path) {
    const wchar_t* e = PathFindExtensionW(path.c_str());
    std::wstring r = (e && *e) ? e + 1 : L"";
    for (auto& c : r) c = (wchar_t)towlower(c);
    return r;
}

static std::wstring JoinPath(const std::wstring& dir, const std::wstring& name) {
    if (dir.empty()) return name;
    if (dir.back() == L'\\') return dir + name;
    return dir + L'\\' + name;
}

static std::wstring FormatDuration(double sec) {
    if (!std::isfinite(sec) || sec < 0) return L"0:00";
    long long s = (long long)sec;
    long long h = s / 3600;
    long long m = (s % 3600) / 60;
    long long rem = s % 60;
    WCHAR buf[32];
    if (h > 0) swprintf(buf, 32, L"%lld:%02lld:%02lld", h, m, rem);
    else swprintf(buf, 32, L"%lld:%02lld", m, rem);
    return buf;
}

// ---------------------------------------------------------------------------
// Video callback
// ---------------------------------------------------------------------------

class VideoNotify final : public IMFMediaEngineNotify {
    std::atomic<LONG> m_ref{1};
    unsigned m_gen;
public:
    explicit VideoNotify(unsigned gen) : m_gen(gen) {}
    void Invalidate() { m_gen = 0; }

    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == __uuidof(IMFMediaEngineNotify)) {
            *ppv = static_cast<IMFMediaEngineNotify*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return (ULONG)++m_ref; }
    STDMETHODIMP_(ULONG) Release() override {
        LONG r = --m_ref;
        if (r == 0) delete this;
        return (ULONG)r;
    }
    STDMETHODIMP EventNotify(DWORD event, DWORD_PTR, DWORD) override {
        unsigned gen = m_gen;
        if (!gen || !g_hwnd || gen != g_gen.load()) return S_OK;
        if (event == MF_MEDIA_ENGINE_EVENT_LOADEDMETADATA)
            PostMessageW(g_hwnd, WM_QL_VIDEO_META, gen, 0);
        else if (event == MF_MEDIA_ENGINE_EVENT_ENDED)
            PostMessageW(g_hwnd, WM_QL_VIDEO_ENDED, gen, 0);
        else if (event == MF_MEDIA_ENGINE_EVENT_ERROR)
            PostMessageW(g_hwnd, WM_QL_VIDEO_ERR, gen, 0);
        return S_OK;
    }
};

// ---------------------------------------------------------------------------
// Getting the selected item out of Explorer / Desktop
// ---------------------------------------------------------------------------

static bool ItemFromDispatch(IDispatch* d, IShellItem** out, bool requireVisible,
                             HWND activeTab = nullptr, HWND focusList = nullptr) {
    CP<IServiceProvider> sp;
    if (FAILED(d->QueryInterface(IID_PPV_ARGS(sp.put())))) return false;
    CP<IShellBrowser> sb;
    if (FAILED(sp->QueryService(kSidTopLevelBrowser, IID_PPV_ARGS(sb.put())))) return false;
    CP<IShellView> sv;
    if (FAILED(sb->QueryActiveShellView(sv.put()))) return false;
    HWND vh = nullptr;
    if (FAILED(sv->GetWindow(&vh))) return false;
    if (requireVisible) {
        if (!IsWindowVisible(vh)) return false;
        if (activeTab && vh != activeTab && !IsChild(activeTab, vh)) return false;
        if (focusList && vh != focusList && !IsChild(vh, focusList)) return false;
    }
    CP<IFolderView2> fv;
    if (FAILED(sv->QueryInterface(IID_PPV_ARGS(fv.put())))) return false;
    int n = 0;
    if (FAILED(fv->ItemCount(SVGIO_SELECTION, &n)) || n <= 0) return false;
    int idx = -1;
    if (FAILED(fv->GetSelectionMarkedItem(&idx)) || idx < 0) fv->GetFocusedItem(&idx);
    if (idx < 0) return false;
    PITEMID_CHILD pidl = nullptr;
    if (FAILED(fv->Item(idx, &pidl)) || !pidl) return false;
    CP<IShellFolder> sf;
    HRESULT hr = fv->GetFolder(IID_PPV_ARGS(sf.put()));
    if (SUCCEEDED(hr)) hr = SHCreateItemWithParent(nullptr, sf.get(), pidl, IID_PPV_ARGS(out));
    CoTaskMemFree(pidl);
    return SUCCEEDED(hr);
}

static bool GetSelectedItem(HWND fg, IShellItem** out) {
    if (!fg) return false;
    CP<IShellWindows> sw;
    if (FAILED(CoCreateInstance(CLSID_ShellWindows, nullptr, CLSCTX_ALL, IID_PPV_ARGS(sw.put()))))
        return false;
    WCHAR cls[64] = {};
    GetClassNameW(fg, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW")) {
        VARIANT loc, empty;
        VariantInit(&loc);
        VariantInit(&empty);
        loc.vt = VT_I4;
        loc.lVal = CSIDL_DESKTOP;
        long lh = 0;
        CP<IDispatch> d;
        if (FAILED(sw->FindWindowSW(&loc, &empty, SWC_DESKTOP, &lh, SWFO_NEEDDISPATCH, d.put())) || !d)
            return false;
        return ItemFromDispatch(d.get(), out, false);
    }
    HWND activeTab = FindWindowExW(fg, nullptr, L"ShellTabWindowClass", nullptr);
    HWND focusList = nullptr;
    GUITHREADINFO gi;
    gi.cbSize = sizeof(gi);
    if (GetGUIThreadInfo(GetWindowThreadProcessId(fg, nullptr), &gi) && gi.hwndFocus) {
        WCHAR fc[64] = {};
        GetClassNameW(gi.hwndFocus, fc, 64);
        if (!wcscmp(fc, L"DirectUIHWND") || !wcscmp(fc, L"SysListView32"))
            focusList = gi.hwndFocus;
    }

    long count = 0;
    sw->get_Count(&count);
    for (long i = 0; i < count; i++) {
        VARIANT v;
        VariantInit(&v);
        v.vt = VT_I4;
        v.lVal = i;
        CP<IDispatch> d;
        if (FAILED(sw->Item(v, d.put())) || !d) continue;
        CP<IWebBrowserApp> wb;
        if (FAILED(d->QueryInterface(IID_PPV_ARGS(wb.put())))) continue;
        SHANDLE_PTR h = 0;
        if (FAILED(wb->get_HWND(&h)) || (HWND)h != fg) continue;
        if (ItemFromDispatch(d.get(), out, true, activeTab, focusList)) return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Where is the selected item on screen? (UI Automation focused element)
// ---------------------------------------------------------------------------

static bool QueryItemScreenRect(HWND fg, RECT* out) {
    if (!fg) return false;
    if (!g_uia) {
        if (FAILED(CoCreateInstance(kClsidUIA, nullptr, CLSCTX_INPROC_SERVER, kIidUIA, (void**)g_uia.put())))
            return false;
    }
    CP<IUIAutomationElement> el;
    if (FAILED(g_uia->GetFocusedElement(el.put())) || !el) return false;
    RECT r = {};
    if (FAILED(el->get_CurrentBoundingRectangle(&r))) return false;
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w < 8 || h < 8 || h > Sc(420)) return false;
    RECT fr = {}, in = {};
    if (!GetWindowRect(fg, &fr) || !IntersectRect(&in, &r, &fr)) return false;
    *out = r;
    return true;
}

// Rows (details/list view) are wide strips: animate from their icon cell instead.
static void NormalizeOrigin(RECT* r) {
    int w = r->right - r->left, h = r->bottom - r->top;
    if (w > h * 2) {
        int sz = std::min(h, Sc(48));
        r->left += Sc(6);
        r->right = r->left + sz;
        r->top += (h - sz) / 2;
        r->bottom = r->top + sz;
    }
}

static double Clamp01(double v) { return std::clamp(v, 0.0, 1.0); }

// Underdamped spring step response (0 -> 1, ~3% overshoot, settles in ~0.4 s)
static double SpringStep(double t) {
    if (t <= 0.0) return 0.0;
    const double zeta = 0.74, omega = 15.5;
    double a = zeta * omega, wd = omega * std::sqrt(1.0 - zeta * zeta);
    return 1.0 - std::exp(-a * t) * (std::cos(wd * t) + (a / wd) * std::sin(wd * t));
}

// Critically-damped smoothing (velocity-continuous, so repeated wheel notches blend perfectly)
static void SmoothDamp(double& cur, double& vel, double target, double smoothTime, double dt) {
    double omega = 2.0 / smoothTime;
    double x = omega * dt;
    double ex = 1.0 / (1.0 + x + 0.48 * x * x + 0.235 * x * x * x);
    double change = cur - target;
    double temp = (vel + omega * change) * dt;
    vel = (vel - omega * temp) * ex;
    cur = target + (change + temp) * ex;
}

// Animation clock locked to the monitor's real vblank (from DWM), not to when our code happens to run.
// Without this, per-frame render-time jitter shows up as uneven motion even at 144 Hz.
static LONGLONG g_frameQpc = 0;
static bool g_frameClockOn = false;

static void UpdateFrameClock() {
    LARGE_INTEGER n;
    QueryPerformanceCounter(&n);
    g_frameQpc = n.QuadPart;
    DWM_TIMING_INFO ti = {};
    ti.cbSize = sizeof(ti);
    if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) && ti.qpcRefreshPeriod > 0) {
        LONGLONG v = (LONGLONG)ti.qpcVBlank, p = (LONGLONG)ti.qpcRefreshPeriod;
        LONGLONG last = (v <= n.QuadPart) ? v + ((n.QuadPart - v) / p) * p
                                          : v - (((v - n.QuadPart) + p - 1) / p) * p;
        g_frameQpc = last + p;  // the frame we are about to submit is shown at the next vblank
    }
    g_frameClockOn = true;
}

static LARGE_INTEGER NowQpc() {
    LARGE_INTEGER n;
    if (g_frameClockOn) {
        n.QuadPart = g_frameQpc;
    } else {
        QueryPerformanceCounter(&n);
    }
    return n;
}

static void KickScroll() {
    if (!g_scrollActive) {
        QueryPerformanceCounter(&g_scrollLastQpc);
        g_scrollActive = true;
    }
}

// ---------------------------------------------------------------------------
// Content loading & cleanup
// ---------------------------------------------------------------------------

static void FreeAnimBuffers() {
    if (g_gpAnim) { delete g_gpAnim; g_gpAnim = nullptr; }
    if (g_gpUlw) { delete g_gpUlw; g_gpUlw = nullptr; }
    if (g_animDc) { DeleteDC(g_animDc); g_animDc = nullptr; }
    if (g_animBmp) { DeleteObject(g_animBmp); g_animBmp = nullptr; }
    if (g_ulwDc) { DeleteDC(g_ulwDc); g_ulwDc = nullptr; }
    if (g_ulwBmp) { DeleteObject(g_ulwBmp); g_ulwBmp = nullptr; }
    g_animBits = nullptr;
    g_ulwBits = nullptr;
    g_animBufW = g_animBufH = 0;
    g_ulwBufW = g_ulwBufH = 0;
}

static void FreeVideo() {
    if (g_hwnd) KillTimer(g_hwnd, 3);
    if (g_videoNotify) {
        g_videoNotify->Invalidate();
        g_videoNotify.reset();
    }
    if (g_mediaEngine) {
        g_mediaEngine->Shutdown();
        g_mediaEngine.reset();
    }
    g_videoWic.reset();
    g_videoBits = nullptr;
    g_videoW = g_videoH = 0;
    g_videoDuration = 0.0;
    g_videoPlaying = false;
    g_videoMuted = false;
    g_videoFirstFrame = false;
    g_videoScrubbing = false;
}

static void FreeContent() {
    g_gen++;  // cancels any running PDF worker or video callback
    if (g_pdfEvent) SetEvent(g_pdfEvent);
    FreeVideo();
    if (g_ph) {
        g_ph->Unload();
        g_ph.reset();
    }
    if (g_host) ShowWindow(g_host, SW_HIDE);
    if (g_gpImg) { delete g_gpImg; g_gpImg = nullptr; }  // wrapper must go before the bits do
    g_bmpHQ = false;
    if (g_bmp) { DeleteObject(g_bmp); g_bmp = nullptr; }
    for (auto& p : g_pages) if (p.hb) DeleteObject(p.hb);
    g_pages.clear();
    g_pdfTotal = 0;
    g_lines.clear();
    g_entries.clear();
    g_isZip = false;
    g_folderHover = -1;
    g_folderSel = -1;
    g_trunc = false;
    g_scrollY = 0.0;
    g_scrollTarget = 0.0;
    g_scrollVel = 0.0;
    g_scrollX = g_scrollXTarget = g_scrollXVel = 0.0;
    g_scrollActive = false;
    g_zoom = 1.0;
    g_zoomT = 1.0;
    g_zoomActive = false;
    g_panX = 0;
    g_panY = 0;
    g_panXd = g_panYd = g_panXT = g_panYT = 0.0;
    g_panning = false;
    g_strokes.clear();
    g_annActive = true;
    g_annDrawing = false;
    g_selecting = false;
    g_hasSel = false;
    g_selA = TextPos();
    g_selB = TextPos();
    g_spans.clear();
    g_spanOk.clear();
    g_maxLineLen = 0;
    if (g_hwnd) KillTimer(g_hwnd, 4);
    if (g_textPt != 10) {
        g_textPt = 10;
        if (g_fMono) DeleteObject(g_fMono);
        g_fMono = MakeFont(L"Consolas", g_textPt, FW_NORMAL);
        UpdateTextMetrics();
    }
}

static HBITMAP GetThumb(IShellItem* si, int cx, int cy, DWORD flags) {
    CP<IShellItemImageFactory> f;
    if (FAILED(si->QueryInterface(IID_PPV_ARGS(f.put())))) return nullptr;
    HBITMAP hb = nullptr;
    SIZE sz = {std::max(cx, 16), std::max(cy, 16)};
    if (FAILED(f->GetImage(sz, flags, &hb))) return nullptr;
    return hb;
}

static bool LoadText(const std::wstring& path, bool sniff) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER sz = {};
    GetFileSizeEx(h, &sz);
    std::vector<char> buf(kMaxText);
    DWORD n = 0;
    ReadFile(h, buf.data(), kMaxText, &n, nullptr);
    CloseHandle(h);
    buf.resize(n);
    bool trunc = sz.QuadPart > (LONGLONG)n;

    std::wstring w;
    const unsigned char* u = (const unsigned char*)buf.data();
    if (n >= 2 && u[0] == 0xFF && u[1] == 0xFE) {
        w.assign((const wchar_t*)(buf.data() + 2), (n - 2) / 2);
    } else {
        if (memchr(buf.data(), 0, std::min<size_t>(n, 4096))) return false;  // binary
        size_t off = (n >= 3 && u[0] == 0xEF && u[1] == 0xBB && u[2] == 0xBF) ? 3 : 0;
        if (n > off) {
            int len = MultiByteToWideChar(CP_UTF8, 0, buf.data() + off, (int)(n - off), nullptr, 0);
            w.resize(len);
            MultiByteToWideChar(CP_UTF8, 0, buf.data() + off, (int)(n - off), &w[0], len);
        }
    }
    (void)sniff;

    g_lines.clear();
    std::wstring cur;
    for (wchar_t c : w) {
        if (c == L'\n') {
            g_lines.push_back(cur);
            cur.clear();
            if (g_lines.size() >= 3000) { trunc = true; break; }
        } else if (c == L'\r') {
        } else if (cur.size() < 4000) {
            if (c == L'\t') cur.append(4, L' ');
            else if (c < 32) cur.push_back(L' ');
            else cur.push_back(c);
        }
    }
    if (!cur.empty()) g_lines.push_back(cur);
    g_trunc = trunc;
    g_scrollY = g_scrollTarget = 0.0;
    g_scrollVel = 0.0;
    g_scrollX = g_scrollXTarget = g_scrollXVel = 0.0;
    g_maxLineLen = 0;
    for (auto& ln : g_lines) g_maxLineLen = std::max(g_maxLineLen, (int)ln.size());
    g_spans.assign(g_lines.size(), std::vector<SpanRec>());
    g_spanOk.assign(g_lines.size(), 0);
    g_selA = TextPos();
    g_selB = TextPos();
    g_hasSel = false;
    return true;
}

static std::unordered_map<std::wstring, std::pair<bool, CLSID>> g_clsidCache;

static bool GetPreviewClsid(const std::wstring& ext, CLSID* out) {
    if (ext.empty()) return false;
    auto it = g_clsidCache.find(ext);
    if (it != g_clsidCache.end()) {
        *out = it->second.second;
        return it->second.first;
    }
    WCHAR buf[64] = {};
    DWORD len = 64;
    std::wstring dotExt = L"." + ext;
    bool ok = false;
    CLSID c = {};
    if (SUCCEEDED(AssocQueryStringW(ASSOCF_INIT_DEFAULTTOSTAR, ASSOCSTR_SHELLEXTENSION,
                                    dotExt.c_str(), kPreviewHandlerIID, buf, &len))) {
        ok = SUCCEEDED(CLSIDFromString(buf, &c));
    }
    g_clsidCache[ext] = {ok, c};
    *out = c;
    return ok;
}

// ---------------------------------------------------------------------------
// GPU animation layer (DirectComposition)
// Snapshots are uploaded to the GPU once; each frame only a transform changes. No CPU pixel work per
// frame, so open/close and folder-switch animations can run at the display's full refresh rate.
// Everything is loaded at runtime; if anything is missing we fall back to the CPU paths.
// ---------------------------------------------------------------------------

typedef HRESULT(WINAPI* PFN_QlD3D11CreateDevice)(IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT,
                                                 const D3D_FEATURE_LEVEL*, UINT, UINT, ID3D11Device**,
                                                 D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);
typedef HRESULT(WINAPI* PFN_QlDCompCreateDevice)(IDXGIDevice*, REFIID, void**);

struct GpuLayer {
    CP<IDXGISwapChain1> sc;
    CP<IDCompositionVisual> vis;
    CP<IDCompositionEffectGroup> eff;
    int w = 0, h = 0;
};

static CP<ID3D11Device> g_d3d;
static CP<ID3D11DeviceContext> g_d3dCtx;
static CP<IDXGIDevice> g_dxgiDev;
static CP<IDXGIFactory2> g_dxgiFac;
static CP<IDCompositionDevice> g_dcDev;
static CP<IDCompositionTarget> g_dcTarget;
static CP<IDCompositionVisual> g_dcRoot;
static HWND g_gpuWnd = nullptr;
static bool g_gpuInited = false;
static bool g_gpuAnim = false;  // open/close animation is running on the GPU layer (real window hidden/covered)
static bool g_gpuNav = false;   // folder-switch swipe is running on the GPU layer
static RECT g_gpuRect = {};     // screen rect of the overlay window
static GpuLayer g_layA, g_layB;
static const WCHAR kGpuClass[] = L"QuickLookGpuOverlay";

static LRESULT CALLBACK GpuWndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(h, m, w, l);
}

static bool GpuInit() {
    if (g_gpuInited) return g_dcTarget && g_dcRoot;
    g_gpuInited = true;
    HMODULE d3 = LoadLibraryW(L"d3d11.dll");
    HMODULE dc = LoadLibraryW(L"dcomp.dll");
    if (!d3 || !dc) return false;
    auto pCreate = (PFN_QlD3D11CreateDevice)GetProcAddress(d3, "D3D11CreateDevice");
    auto pDc = (PFN_QlDCompCreateDevice)GetProcAddress(dc, "DCompositionCreateDevice");
    if (!pCreate || !pDc) return false;

    D3D_FEATURE_LEVEL fl[] = {D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    D3D_FEATURE_LEVEL got;
    if (FAILED(pCreate(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, fl, 3,
                       D3D11_SDK_VERSION, g_d3d.put(), &got, g_d3dCtx.put())))
        return false;
    if (FAILED(g_d3d->QueryInterface(__uuidof(IDXGIDevice), (void**)g_dxgiDev.put()))) return false;
    CP<IDXGIAdapter> ad;
    if (FAILED(g_dxgiDev->GetAdapter(ad.put()))) return false;
    if (FAILED(ad->GetParent(__uuidof(IDXGIFactory2), (void**)g_dxgiFac.put()))) return false;
    if (FAILED(pDc(g_dxgiDev.get(), __uuidof(IDCompositionDevice), (void**)g_dcDev.put()))) return false;

    HINSTANCE hi = GetModuleHandleW(nullptr);
    WNDCLASSW wc = {};
    wc.lpfnWndProc = GpuWndProc;
    wc.hInstance = hi;
    wc.lpszClassName = kGpuClass;
    RegisterClassW(&wc);
    g_gpuWnd = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                                   WS_EX_TRANSPARENT,
                               kGpuClass, L"", WS_POPUP, 0, 0, 16, 16, nullptr, nullptr, hi, nullptr);
    if (!g_gpuWnd) return false;
    if (FAILED(g_dcDev->CreateTargetForHwnd(g_gpuWnd, TRUE, g_dcTarget.put()))) return false;
    if (FAILED(g_dcDev->CreateVisual(g_dcRoot.put()))) return false;
    if (FAILED(g_dcTarget->SetRoot(g_dcRoot.get()))) return false;
    return true;
}

static void GpuLayerReset(GpuLayer& L) {
    L.eff.reset();
    L.vis.reset();
    L.sc.reset();
    L.w = L.h = 0;
}

static void GpuShutdown() {
    GpuLayerReset(g_layA);
    GpuLayerReset(g_layB);
    g_dcRoot.reset();
    g_dcTarget.reset();
    g_dcDev.reset();
    if (g_gpuWnd) { DestroyWindow(g_gpuWnd); g_gpuWnd = nullptr; }
    UnregisterClassW(kGpuClass, GetModuleHandleW(nullptr));
    g_dxgiFac.reset();
    g_dxgiDev.reset();
    g_d3dCtx.reset();
    g_d3d.reset();
}

// Uploads a top-down 32bpp BGRA image into the layer (creating its swap chain/visual if needed).
static bool GpuLayerUpload(GpuLayer& L, int w, int h, const void* bits, int pitch, bool forceOpaque) {
    if (!g_dcDev || !g_dxgiFac || w <= 0 || h <= 0 || w > 16384 || h > 16384 || !bits) return false;
    if (!L.sc || L.w != w || L.h != h) {
        GpuLayerReset(L);
        DXGI_SWAP_CHAIN_DESC1 d = {};
        d.Width = (UINT)w;
        d.Height = (UINT)h;
        d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        d.SampleDesc.Count = 1;
        d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        d.BufferCount = 2;
        d.Scaling = DXGI_SCALING_STRETCH;
        d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        d.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        if (FAILED(g_dxgiFac->CreateSwapChainForComposition(g_d3d.get(), &d, nullptr, L.sc.put()))) return false;
        if (FAILED(g_dcDev->CreateVisual(L.vis.put()))) { GpuLayerReset(L); return false; }
        L.vis->SetContent(L.sc.get());
        if (SUCCEEDED(g_dcDev->CreateEffectGroup(L.eff.put()))) L.vis->SetEffect(L.eff.get());
        L.w = w;
        L.h = h;
    }
    CP<ID3D11Texture2D> tex;
    if (FAILED(L.sc->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)tex.put()))) return false;
    if (forceOpaque) {  // GDI never writes alpha; make every pixel opaque
        std::vector<uint32_t> tmp((size_t)w * h);
        for (int y = 0; y < h; y++) {
            const uint32_t* src = (const uint32_t*)((const BYTE*)bits + (size_t)y * pitch);
            uint32_t* dst = &tmp[(size_t)y * w];
            for (int x = 0; x < w; x++) dst[x] = src[x] | 0xFF000000u;
        }
        g_d3dCtx->UpdateSubresource(tex.get(), 0, nullptr, tmp.data(), (UINT)w * 4, 0);
    } else {
        g_d3dCtx->UpdateSubresource(tex.get(), 0, nullptr, bits, (UINT)pitch, 0);
    }
    return SUCCEEDED(L.sc->Present(0, 0));
}

// Positions a layer in overlay-window coordinates: uniform scale s about its top-left, then translate.
static void GpuPlace(GpuLayer& L, double x, double y, double s, double opacity) {
    if (!L.vis) return;
    D2D_MATRIX_3X2_F m;
    m._11 = (float)s;
    m._12 = 0.0f;
    m._21 = 0.0f;
    m._22 = (float)s;
    m._31 = (float)x;
    m._32 = (float)y;
    L.vis->SetTransform(m);
    if (L.eff) L.eff->SetOpacity((float)opacity);
}

static void GpuHide() {
    if (g_gpuWnd) ShowWindow(g_gpuWnd, SW_HIDE);
    if (g_dcRoot) g_dcRoot->RemoveAllVisuals();
    GpuLayerReset(g_layA);
    GpuLayerReset(g_layB);
    if (g_dcDev) g_dcDev->Commit();
}

static void GpuShowOverlay() {
    SetWindowPos(g_gpuWnd, HWND_TOPMOST, g_gpuRect.left, g_gpuRect.top, g_gpuRect.right - g_gpuRect.left,
                 g_gpuRect.bottom - g_gpuRect.top, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

// Open/close: the overlay covers the path between the item and the target window.
static bool GpuAnimBegin() {
    if (!GpuInit() || !g_animBits || g_targetW <= 0 || g_targetH <= 0) return false;
    RECT t = {g_targetX, g_targetY, g_targetX + g_targetW, g_targetY + g_targetH};
    InflateRect(&t, g_targetW * 9 / 100 + 2, g_targetH * 9 / 100 + 2);  // room for the spring overshoot
    RECT u = t;
    if (g_hasOrigin) UnionRect(&u, &t, &g_originRect);
    g_gpuRect = u;
    if (!GpuLayerUpload(g_layA, g_targetW, g_targetH, g_animBits, g_targetW * 4, false)) return false;
    g_dcRoot->RemoveAllVisuals();
    g_dcRoot->AddVisual(g_layA.vis.get(), TRUE, nullptr);
    GpuPlace(g_layA, g_targetX - u.left, g_targetY - u.top, 0.1, 0.0);
    g_dcDev->Commit();
    return true;
}

// Folder switch: the overlay is exactly the content area; old and new pages slide as one strip.
static bool GpuNavBegin(int W, int H) {
    int TB = TitleH(), ch = H - TB;
    if (!GpuInit() || !g_navOldBits || !g_navNewBits || ch < 16) return false;
    if (!GpuLayerUpload(g_layA, W, ch, (const BYTE*)g_navOldBits + (size_t)TB * W * 4, W * 4, true)) return false;
    if (!GpuLayerUpload(g_layB, W, ch, (const BYTE*)g_navNewBits + (size_t)TB * W * 4, W * 4, true)) return false;
    POINT p = {0, TB};
    ClientToScreen(g_hwnd, &p);
    g_gpuRect = {p.x, p.y, p.x + W, p.y + ch};
    g_dcRoot->RemoveAllVisuals();
    g_dcRoot->AddVisual(g_layB.vis.get(), TRUE, nullptr);
    g_dcRoot->AddVisual(g_layA.vis.get(), TRUE, nullptr);
    GpuPlace(g_layA, 0, 0, 1.0, 1.0);
    GpuPlace(g_layB, (double)g_navDir * W, 0, 1.0, 1.0);
    g_dcDev->Commit();
    GpuShowOverlay();
    DwmFlush();  // overlay is on screen before the real window repaints underneath it
    return true;
}

// "Shown" includes the GPU open animation, during which the real window is still hidden.
static bool WinShown() { return g_gpuAnim || IsWindowVisible(g_hwnd); }

static void SetLayered(bool on) {
    if (!g_hwnd) return;
    LONG_PTR ex = GetWindowLongPtrW(g_hwnd, GWL_EXSTYLE);
    bool has = (ex & WS_EX_LAYERED) != 0;
    if (on && !has) {
        SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex | WS_EX_LAYERED);
    } else if (!on && has) {
        SetWindowLongPtrW(g_hwnd, GWL_EXSTYLE, ex & ~WS_EX_LAYERED);
        SetWindowPos(g_hwnd, nullptr, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

static void RenderFrame(HDC dc, int W, int H, bool roundAlpha, bool titleOnly = false);
static void PrepareAnimBitmap();
static void AnimTick();

static void EnsureShown() {
    if (!WinShown()) {
        if (g_set.macosAnim) {
            SetWindowPos(g_hwnd, HWND_TOPMOST, g_targetX, g_targetY, g_targetW, g_targetH,
                         SWP_NOACTIVATE | SWP_NOREDRAW);
            if (g_host) ShowWindow(g_host, SW_HIDE);
            PrepareAnimBitmap();
            bool gpu = GpuAnimBegin();  // GPU: the real window stays hidden until the animation is done
            if (gpu) g_gpuAnim = true;
            else SetLayered(true);
            g_animMode = ANIM_OPEN;
            QueryPerformanceCounter(&g_animStartQpc);
            AnimTick();
            if (!gpu) ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        } else {
            SetLayered(false);
            ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
        }
        SetTimer(g_hwnd, 2, 120, nullptr);
    } else if (g_animMode == ANIM_OPEN) {
        PrepareAnimBitmap();
    }
}

static void LayoutHost() {
    if (!g_hwnd || !g_host) return;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int tb = TitleH();
    SetWindowPos(g_host, nullptr, 0, tb, rc.right, std::max<LONG>(rc.bottom - tb, 1),
                 SWP_NOZORDER | SWP_NOACTIVATE);
    if (g_ph) {
        RECT r = {0, 0, rc.right, std::max<LONG>(rc.bottom - tb, 1)};
        g_ph->SetRect(&r);
    }
}

static bool StartHandler(IShellItem* si, const std::wstring& path, const std::wstring& ext) {
    CLSID clsid;
    if (!GetPreviewClsid(ext, &clsid)) return false;

    CP<IPreviewHandler> ph;
    HRESULT hr = CoCreateInstance(clsid, nullptr, CLSCTX_LOCAL_SERVER, IID_PPV_ARGS(ph.put()));
    if (FAILED(hr) && g_set.inproc)
        hr = CoCreateInstance(clsid, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(ph.put()));
    if (FAILED(hr) || !ph) return false;

    bool init = false;
    {
        CP<IInitializeWithItem> a;
        if (SUCCEEDED(ph->QueryInterface(IID_PPV_ARGS(a.put())))) init = SUCCEEDED(a->Initialize(si, STGM_READ));
    }
    if (!init) {
        CP<IInitializeWithFile> b;
        if (SUCCEEDED(ph->QueryInterface(IID_PPV_ARGS(b.put())))) init = SUCCEEDED(b->Initialize(path.c_str(), STGM_READ));
    }
    if (!init) {
        CP<IInitializeWithStream> c;
        if (SUCCEEDED(ph->QueryInterface(IID_PPV_ARGS(c.put())))) {
            CP<IStream> st;
            if (SUCCEEDED(SHCreateStreamOnFileEx(path.c_str(), STGM_READ | STGM_SHARE_DENY_NONE, 0,
                                                 FALSE, nullptr, st.put())))
                init = SUCCEEDED(c->Initialize(st.get(), STGM_READ));
        }
    }
    if (!init) return false;

    {
        CP<IPreviewHandlerVisuals> vis;
        if (SUCCEEDED(ph->QueryInterface(IID_PPV_ARGS(vis.put())))) {
            vis->SetBackgroundColor(g_th.surface);
            vis->SetTextColor(g_th.onSurface);
        }
    }

    LayoutHost();
    RECT rc;
    GetClientRect(g_host, &rc);
    if (FAILED(ph->SetWindow(g_host, &rc))) { ph->Unload(); return false; }
    ph->SetRect(&rc);
    if (FAILED(ph->DoPreview())) { ph->Unload(); return false; }
    if (!g_visible) { ph->Unload(); return false; }  // closed while loading
    g_ph.attach(ph.p);
    ph.p = nullptr;
    if (g_animMode == ANIM_NONE) ShowWindow(g_host, SW_SHOW);
    return true;
}

static void BuildInfo(bool folder) {
    g_info.clear();
    if (g_path.empty()) return;
    SHFILEINFOW sfi = {};
    if (SHGetFileInfoW(g_path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_TYPENAME)) g_info = sfi.szTypeName;
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (GetFileAttributesExW(g_path.c_str(), GetFileExInfoStandard, &d)) {
        if (!folder) {
            WCHAR b[32] = {};
            ULARGE_INTEGER u;
            u.LowPart = d.nFileSizeLow;
            u.HighPart = d.nFileSizeHigh;
            StrFormatByteSizeW((LONGLONG)u.QuadPart, b, 32);
            g_info += L"  \u00B7  ";
            g_info += b;
        }
        FILETIME lft;
        SYSTEMTIME st;
        if (FileTimeToLocalFileTime(&d.ftLastWriteTime, &lft) && FileTimeToSystemTime(&lft, &st)) {
            WCHAR b[64] = {};
            GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, b, 64, nullptr);
            g_info += L"  \u00B7  ";
            g_info += b;
        }
    }
}

// ---------------------------------------------------------------------------
// Video playback (Media Foundation IMFMediaEngine in frame-server mode)
// ---------------------------------------------------------------------------

static bool StartVideo(IShellItem* si, const std::wstring& path, int cw, int ch) {
    CP<IMFMediaEngineClassFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))))
        return false;

    CP<IMFAttributes> attr;
    if (FAILED(MFCreateAttributes(attr.put(), 3))) return false;

    CP<VideoNotify> notify;
    notify.attach(new VideoNotify(g_gen.load()));
    attr->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, static_cast<IMFMediaEngineNotify*>(notify.get()));
    attr->SetUINT32(MF_MEDIA_ENGINE_VIDEO_OUTPUT_FORMAT, 87);  // DXGI_FORMAT_B8G8R8A8_UNORM

    CP<IMFMediaEngine> eng;
    if (FAILED(factory->CreateInstance(0, attr.get(), eng.put())) || !eng) return false;

    WCHAR urlBuf[4096] = {};
    DWORD urlLen = 4096;
    const wchar_t* src = path.c_str();
    if (SUCCEEDED(UrlCreateFromPathW(path.c_str(), urlBuf, &urlLen, 0))) src = urlBuf;

    BSTR bstr = SysAllocString(src);
    if (!bstr) return false;
    HRESULT hr = eng->SetSource(bstr);
    SysFreeString(bstr);
    if (FAILED(hr)) return false;

    eng->Load();

    g_mediaEngine.attach(eng.p);
    eng.p = nullptr;
    g_videoNotify.attach(notify.p);
    notify.p = nullptr;
    g_videoFirstFrame = false;
    g_videoPlaying = false;
    g_videoMuted = false;
    g_videoDuration = 0.0;

    g_bmp = GetThumb(si, std::min(cw, 1600), std::min(ch, 1600),
                     SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY);
    return true;
}

static bool StartAudio(IShellItem* si, const std::wstring& path) {
    CP<IMFMediaEngineClassFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_MFMediaEngineClassFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(factory.put()))))
        return false;

    CP<IMFAttributes> attr;
    if (FAILED(MFCreateAttributes(attr.put(), 2))) return false;

    CP<VideoNotify> notify;
    notify.attach(new VideoNotify(g_gen.load()));
    attr->SetUnknown(MF_MEDIA_ENGINE_CALLBACK, static_cast<IMFMediaEngineNotify*>(notify.get()));

    CP<IMFMediaEngine> eng;
    if (FAILED(factory->CreateInstance(0, attr.get(), eng.put())) || !eng) return false;

    WCHAR urlBuf[4096] = {};
    DWORD urlLen = 4096;
    const wchar_t* src = path.c_str();
    if (SUCCEEDED(UrlCreateFromPathW(path.c_str(), urlBuf, &urlLen, 0))) src = urlBuf;

    BSTR bstr = SysAllocString(src);
    if (!bstr) return false;
    HRESULT hr = eng->SetSource(bstr);
    SysFreeString(bstr);
    if (FAILED(hr)) return false;

    eng->Load();

    g_mediaEngine.attach(eng.p);
    eng.p = nullptr;
    g_videoNotify.attach(notify.p);
    notify.p = nullptr;
    g_videoFirstFrame = false;
    g_videoPlaying = false;
    g_videoMuted = false;
    g_videoDuration = 0.0;

    g_bmp = GetThumb(si, Sc(128), Sc(128), SIIGBF_BIGGERSIZEOK);
    return true;
}

static void AudioSetup() {
    if (!g_mediaEngine || g_mode != M_AUDIO) return;
    g_videoDuration = g_mediaEngine->GetDuration();
    if (!std::isfinite(g_videoDuration) || g_videoDuration < 0) g_videoDuration = 0.0;
    if (g_videoDuration > 0.0) {
        g_info += L"  \u00B7  ";
        g_info += FormatDuration(g_videoDuration);
    }
    g_mediaEngine->Play();
    g_videoPlaying = true;
    SetTimer(g_hwnd, 3, 200, nullptr);
    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
    else InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void VideoSetupSurface() {
    if (!g_mediaEngine || g_mode != M_VIDEO) return;
    DWORD vw = 0, vh = 0;
    if (FAILED(g_mediaEngine->GetNativeVideoSize(&vw, &vh)) || vw == 0 || vh == 0) {
        g_mediaEngine->Play();
        g_videoPlaying = true;
        SetTimer(g_hwnd, 3, 200, nullptr);
        return;
    }

    g_videoDuration = g_mediaEngine->GetDuration();
    if (!std::isfinite(g_videoDuration) || g_videoDuration < 0) g_videoDuration = 0.0;

    WCHAR dimBuf[64];
    swprintf(dimBuf, 64, L"  \u00B7  %ux%u", (unsigned)vw, (unsigned)vh);
    g_info += dimBuf;
    if (g_videoDuration > 0.0) {
        g_info += L"  \u00B7  ";
        g_info += FormatDuration(g_videoDuration);
    }

    int maxW = std::clamp(g_targetW - Sc(24), 320, 1440);
    int maxH = std::clamp(g_targetH - TitleH() - VideoDockH() - Sc(16), 240, 900);
    double sc = std::min({1.0, (double)maxW / vw, (double)maxH / vh});
    int bw = std::max(2, (int)(vw * sc));
    int bh = std::max(2, (int)(vh * sc));

    CP<IWICImagingFactory> f;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(f.put()))))
        return;
    CP<IWICBitmap> wic;
    if (FAILED(f->CreateBitmap((UINT)bw, (UINT)bh, GUID_WICPixelFormat32bppPBGRA,
                               WICBitmapCacheOnLoad, wic.put())))
        return;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = bw;
    bi.bmiHeader.biHeight = -bh;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hb = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hb || !bits) {
        if (hb) DeleteObject(hb);
        return;
    }

    if (g_bmp) DeleteObject(g_bmp);
    g_bmp = hb;
    g_videoBits = bits;
    g_videoW = bw;
    g_videoH = bh;
    g_videoWic.attach(wic.p);
    wic.p = nullptr;

    g_mediaEngine->Play();
    g_videoPlaying = true;
    SetTimer(g_hwnd, 3, 15, nullptr);
    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
    else InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void VideoTick() {
    if ((g_mode != M_VIDEO && g_mode != M_AUDIO) || !g_mediaEngine || !g_visible) return;
    bool needPaint = false;

    if (g_videoWic && g_videoBits && g_videoW > 0 && g_videoH > 0) {
        LONGLONG pts = 0;
        if (g_mediaEngine->OnVideoStreamTick(&pts) == S_OK) {
            RECT dst = {0, 0, g_videoW, g_videoH};
            MFARGB bg = {0, 0, 0, 255};
            if (SUCCEEDED(g_mediaEngine->TransferVideoFrame(g_videoWic.get(), nullptr, &dst, &bg))) {
                WICRect r = {0, 0, g_videoW, g_videoH};
                CP<IWICBitmapLock> lk;
                if (SUCCEEDED(g_videoWic->Lock(&r, WICBitmapLockRead, lk.put()))) {
                    UINT bufSz = 0, stride = 0;
                    BYTE* src = nullptr;
                    if (SUCCEEDED(lk->GetStride(&stride)) && SUCCEEDED(lk->GetDataPointer(&bufSz, &src)) && src) {
                        UINT dstStride = (UINT)g_videoW * 4;
                        if (stride == dstStride) {
                            memcpy(g_videoBits, src, (size_t)dstStride * g_videoH);
                        } else {
                            for (int y = 0; y < g_videoH; y++)
                                memcpy((BYTE*)g_videoBits + (size_t)y * dstStride,
                                       src + (size_t)y * stride, dstStride);
                        }
                        g_videoFirstFrame = true;
                        needPaint = true;
                    }
                }
            }
        }
    }

    DWORD now = GetTickCount();
    if (g_videoPlaying && (now - g_lastUiTick >= 200)) {
        g_lastUiTick = now;
        needPaint = true;
    }

    if (needPaint) {
        if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
        else InvalidateRect(g_hwnd, nullptr, FALSE);
    }
}

static void VideoTogglePlay() {
    if (!g_mediaEngine) return;
    if (g_videoPlaying) {
        g_mediaEngine->Pause();
        g_videoPlaying = false;
    } else {
        double cur = g_mediaEngine->GetCurrentTime();
        if (g_videoDuration > 0.0 && cur >= g_videoDuration - 0.08)
            g_mediaEngine->SetCurrentTime(0.0);
        g_mediaEngine->Play();
        g_videoPlaying = true;
    }
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void VideoToggleMute() {
    if (!g_mediaEngine) return;
    g_videoMuted = !g_videoMuted;
    g_mediaEngine->SetMuted(g_videoMuted ? TRUE : FALSE);
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void VideoDockBounds(int W, int H, int* left, int* top, int* right, int* bottom) {
    int margin = Sc(16);
    int dh = Sc(56);
    *left = margin;
    *right = W - margin;
    *bottom = H - Sc(14);
    *top = *bottom - dh;
}

static void VideoSeekFromX(int x, int W, int H) {
    if (!g_mediaEngine || g_videoDuration <= 0.0) return;
    int dl, dt, dr, db;
    VideoDockBounds(W, H, &dl, &dt, &dr, &db);
    int barLeft = dl + Sc(64);
    int barRight = dr - Sc(168);
    if (barRight <= barLeft) return;
    double frac = std::clamp((double)(x - barLeft) / (double)(barRight - barLeft), 0.0, 1.0);
    g_mediaEngine->SetCurrentTime(frac * g_videoDuration);
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------------------
// Zoom helper
// ---------------------------------------------------------------------------

static void StartZoomAnim() {
    if (!g_zoomActive) {
        QueryPerformanceCounter(&g_zoomLastQpc);
        g_zoomActive = true;
    }
}

static void ImageArea(RECT* area) {
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    *area = {0, TitleH(), rc.right, rc.bottom - Sc(66)};
}

// Keep the zoom target's pan inside what is sensible (image can't be flung out of view)
static void ClampPanTarget(const RECT& area) {
    BITMAP bi;
    if (!g_bmp || !GetObject(g_bmp, sizeof(bi), &bi) || bi.bmWidth <= 0 || bi.bmHeight <= 0) return;
    double areaW = area.right - area.left, areaH = area.bottom - area.top;
    double aw = areaW - Sc(32), ah = areaH - Sc(32);
    if (aw <= 0 || ah <= 0) return;
    double sc = std::min(aw / bi.bmWidth, ah / bi.bmHeight) * g_zoomT;
    double dw = bi.bmWidth * sc, dh = bi.bmHeight * sc;
    double mx = dw > areaW ? (dw - areaW) * 0.5 + Sc(48) : 0.0;
    double my = dh > areaH ? (dh - areaH) * 0.5 + Sc(48) : 0.0;
    g_panXT = std::clamp(g_panXT, -mx, mx);
    g_panYT = std::clamp(g_panYT, -my, my);
}

// dir: 1 in, -1 out, 0 reset. anchor: client point to zoom around (null = centre). factor: exact multiplier.
static void ApplyZoom(int dir, const POINT* anchor = nullptr, double factor = 0.0) {
    if (g_mode == M_IMAGE) {
        RECT area;
        ImageArea(&area);
        if (dir == 0) {
            g_zoomT = 1.0;
            g_panXT = 0.0;
            g_panYT = 0.0;
        } else {
            double f = factor > 0.0 ? factor : (dir > 0 ? 1.25 : 1.0 / 1.25);
            double nz = std::clamp(g_zoomT * f, 0.2, 16.0);
            if ((g_zoomT - 1.0) * (nz - 1.0) < 0.0) nz = 1.0;  // detent when crossing "fit"
            double r = nz / g_zoomT;
            double cx = (area.left + area.right) * 0.5, cy = (area.top + area.bottom) * 0.5;
            double px = anchor ? (double)anchor->x : cx, py = anchor ? (double)anchor->y : cy;
            if (nz == 1.0) {
                g_panXT = 0.0;
                g_panYT = 0.0;
            } else {
                g_panXT = px - (px - (cx + g_panXT)) * r - cx;
                g_panYT = py - (py - (cy + g_panYT)) * r - cy;
            }
            g_zoomT = nz;
        }
        ClampPanTarget(area);
        StartZoomAnim();
        return;
    }
    if (g_mode == M_PDF) {
        if (dir == 0) {
            g_zoom = 1.0;
            g_panX = 0;
            g_panY = 0;
        } else {
            double f = factor > 0.0 ? factor : (dir > 0 ? 1.18 : 1.0 / 1.18);
            g_zoom = std::clamp(g_zoom * f, 0.5, 3.0);
            if (std::abs(g_zoom - 1.0) < 0.05) {
                g_zoom = 1.0;
                g_panX = 0;
                g_panY = 0;
            }
        }
        g_zoomT = g_zoom;
        g_panXd = g_panXT = g_panX;
        g_panYd = g_panYT = g_panY;
        InvalidateRect(g_hwnd, nullptr, FALSE);
    } else if (g_mode == M_TEXT) {
        int next = (dir == 0) ? 10 : std::clamp(g_textPt + (dir > 0 ? 1 : -1), 6, 28);
        if (next != g_textPt) {
            g_textPt = next;
            if (g_fMono) DeleteObject(g_fMono);
            g_fMono = MakeFont(L"Consolas", g_textPt, FW_NORMAL);
            UpdateTextMetrics();
            InvalidateRect(g_hwnd, nullptr, FALSE);
        }
    }
}

// ---------------------------------------------------------------------------
// Folder contents & interaction
// ---------------------------------------------------------------------------

static std::wstring FormatDate(const FILETIME& ft) {
    FILETIME l;
    SYSTEMTIME st;
    WCHAR b[64] = {};
    if (FileTimeToLocalFileTime(&ft, &l) && FileTimeToSystemTime(&l, &st))
        GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, DATE_SHORTDATE, &st, nullptr, b, 64, nullptr);
    return b;
}

static bool LoadFolder(const std::wstring& path) {
    struct Raw {
        std::wstring name;
        bool dir;
        ULONGLONG size;
        FILETIME ft;
    };
    std::wstring pat = path;
    if (pat.empty()) return false;
    if (pat.back() != L'\\') pat += L'\\';
    pat += L'*';

    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileExW(pat.c_str(), FindExInfoBasic, &fd, FindExSearchNameMatch, nullptr,
                                FIND_FIRST_EX_LARGE_FETCH);
    if (h == INVALID_HANDLE_VALUE) return false;

    std::vector<Raw> raw;
    int nDirs = 0, nFiles = 0, scanned = 0;
    do {
        if (!wcscmp(fd.cFileName, L".") || !wcscmp(fd.cFileName, L"..")) continue;
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) continue;
        bool dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        (dir ? nDirs : nFiles)++;
        raw.push_back({fd.cFileName, dir, ((ULONGLONG)fd.nFileSizeHigh << 32) | fd.nFileSizeLow,
                       fd.ftLastWriteTime});
    } while (FindNextFileW(h, &fd) && ++scanned < 20000);
    FindClose(h);

    std::sort(raw.begin(), raw.end(), [](const Raw& a, const Raw& b) {
        if (a.dir != b.dir) return a.dir;
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });

    g_entries.clear();
    g_trunc = raw.size() > kMaxFolderRows;
    std::unordered_map<std::wstring, int> iconCache;
    for (size_t i = 0; i < raw.size() && i < kMaxFolderRows; i++) {
        Entry e;
        e.name = raw[i].name;
        e.dir = raw[i].dir;
        e.date = FormatDate(raw[i].ft);
        if (!e.dir) {
            WCHAR b[32] = {};
            StrFormatByteSizeW((LONGLONG)raw[i].size, b, 32);
            e.size = b;
        }
        std::wstring key = e.dir ? L"\\dir" : ExtOf(e.name);
        auto it = iconCache.find(key);
        if (it != iconCache.end()) {
            e.icon = it->second;
        } else {
            SHFILEINFOW sfi = {};
            HIMAGELIST hl = (HIMAGELIST)SHGetFileInfoW(
                e.name.c_str(), e.dir ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES);
            if (hl) g_himl = hl;
            e.icon = sfi.iIcon;
            iconCache[key] = e.icon;
        }
        g_entries.push_back(std::move(e));
    }

    g_info = std::to_wstring(nDirs) + (nDirs == 1 ? L" folder" : L" folders") + L"  \u00B7  " +
             std::to_wstring(nFiles) + (nFiles == 1 ? L" file" : L" files");
    g_scrollY = g_scrollTarget = 0.0;
    g_folderHover = -1;
    g_folderSel = -1;
    return true;
}


static bool LoadZip(const std::wstring& path) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                           OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;

    LARGE_INTEGER fsz = {};
    if (!GetFileSizeEx(h, &fsz) || fsz.QuadPart < 22) { CloseHandle(h); return false; }

    DWORD tailSz = (DWORD)std::min<LONGLONG>(fsz.QuadPart, 65557);
    LARGE_INTEGER seekPos;
    seekPos.QuadPart = fsz.QuadPart - tailSz;
    SetFilePointerEx(h, seekPos, nullptr, FILE_BEGIN);
    std::vector<uint8_t> tail(tailSz);
    DWORD rd = 0;
    if (!ReadFile(h, tail.data(), tailSz, &rd, nullptr) || rd < 22) { CloseHandle(h); return false; }

    auto rd16 = [](const uint8_t* p) -> uint16_t { return (uint16_t)(p[0] | (p[1] << 8)); };
    auto rd32 = [](const uint8_t* p) -> uint32_t {
        return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
    };

    int eocd = -1;
    for (int i = (int)rd - 22; i >= 0; i--) {
        if (tail[i] == 0x50 && tail[i + 1] == 0x4B && tail[i + 2] == 0x05 && tail[i + 3] == 0x06) {
            eocd = i;
            break;
        }
    }
    if (eocd < 0) { CloseHandle(h); return false; }

    uint32_t cdSize = rd32(&tail[eocd + 12]);
    uint32_t cdOff = rd32(&tail[eocd + 16]);
    if (cdSize == 0 || cdSize > 8 * 1024 * 1024 || (LONGLONG)cdOff + cdSize > fsz.QuadPart) {
        CloseHandle(h);
        return false;
    }

    seekPos.QuadPart = cdOff;
    SetFilePointerEx(h, seekPos, nullptr, FILE_BEGIN);
    std::vector<uint8_t> cd(cdSize);
    if (!ReadFile(h, cd.data(), cdSize, &rd, nullptr)) { CloseHandle(h); return false; }
    CloseHandle(h);

    struct Raw { std::wstring name; bool dir; uint32_t size; FILETIME ft; };
    std::vector<Raw> raw;
    int nDirs = 0, nFiles = 0;
    size_t pos = 0;
    while (pos + 46 <= rd) {
        if (rd32(&cd[pos]) != 0x02014B50) break;
        uint16_t flags = rd16(&cd[pos + 8]);
        uint16_t dosTime = rd16(&cd[pos + 12]);
        uint16_t dosDate = rd16(&cd[pos + 14]);
        uint32_t uncomp = rd32(&cd[pos + 24]);
        uint16_t nLen = rd16(&cd[pos + 28]);
        uint16_t exLen = rd16(&cd[pos + 30]);
        uint16_t cLen = rd16(&cd[pos + 32]);
        uint32_t extAttr = rd32(&cd[pos + 38]);
        if (pos + 46 + nLen + exLen + cLen > rd) break;

        UINT cp = (flags & 0x800) ? CP_UTF8 : CP_ACP;
        std::wstring wname;
        if (nLen > 0) {
            int wl = MultiByteToWideChar(cp, 0, (const char*)&cd[pos + 46], nLen, nullptr, 0);
            wname.resize(wl);
            MultiByteToWideChar(cp, 0, (const char*)&cd[pos + 46], nLen, &wname[0], wl);
        }
        bool dir = (!wname.empty() && (wname.back() == L'/' || wname.back() == L'\\')) || ((extAttr & 0x10) != 0);
        while (!wname.empty() && (wname.back() == L'/' || wname.back() == L'\\')) wname.pop_back();
        for (auto& ch : wname) if (ch == L'/') ch = L'\\';

        FILETIME ft = {};
        FILETIME lft = {};
        if (DosDateTimeToFileTime(dosDate, dosTime, &lft)) LocalFileTimeToFileTime(&lft, &ft);

        if (!wname.empty()) {
            (dir ? nDirs : nFiles)++;
            raw.push_back({std::move(wname), dir, uncomp, ft});
        }
        pos += 46 + nLen + exLen + cLen;
    }

    std::sort(raw.begin(), raw.end(), [](const Raw& a, const Raw& b) {
        if (a.dir != b.dir) return a.dir;
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });

    g_entries.clear();
    g_trunc = raw.size() > kMaxFolderRows;
    std::unordered_map<std::wstring, int> iconCache;
    for (size_t i = 0; i < raw.size() && i < kMaxFolderRows; i++) {
        Entry e;
        e.name = raw[i].name;
        e.dir = raw[i].dir;
        e.date = FormatDate(raw[i].ft);
        if (!e.dir) {
            WCHAR b[32] = {};
            StrFormatByteSizeW((LONGLONG)raw[i].size, b, 32);
            e.size = b;
        }
        std::wstring key = e.dir ? L"\\dir" : ExtOf(e.name);
        auto it = iconCache.find(key);
        if (it != iconCache.end()) {
            e.icon = it->second;
        } else {
            const wchar_t* leaf = PathFindFileNameW(e.name.c_str());
            SHFILEINFOW sfi = {};
            HIMAGELIST hl = (HIMAGELIST)SHGetFileInfoW(
                leaf, e.dir ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL, &sfi, sizeof(sfi),
                SHGFI_SYSICONINDEX | SHGFI_SMALLICON | SHGFI_USEFILEATTRIBUTES);
            if (hl) g_himl = hl;
            e.icon = sfi.iIcon;
            iconCache[key] = e.icon;
        }
        g_entries.push_back(std::move(e));
    }

    g_info = std::to_wstring(nDirs) + (nDirs == 1 ? L" folder" : L" folders") + L"  \u00B7  " +
             std::to_wstring(nFiles) + (nFiles == 1 ? L" file" : L" files");
    g_scrollY = g_scrollTarget = 0.0;
    g_folderHover = -1;
    g_folderSel = -1;
    return true;
}

static int FolderHitTest(int x, int y) {
    if (g_mode != M_FOLDER || g_entries.empty()) return -1;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int TB = TitleH(), rowStep = Sc(40), padTop = Sc(10);
    if (y < TB + padTop || y >= rc.bottom || x < Sc(8) || x >= rc.right - Sc(14)) return -1;
    int idx = (y - (TB + padTop) + (int)std::round(g_scrollY)) / rowStep;
    if (idx < 0 || idx >= (int)g_entries.size()) return -1;
    return idx;
}

// ---------------------------------------------------------------------------
// PDF (Windows.Data.Pdf, rendered on a worker thread)
// ---------------------------------------------------------------------------

struct PdfJob {
    std::wstring path;
    int width;
    unsigned gen;
};

static HBITMAP DecodeStreamToHBitmap(const winrt::Windows::Storage::Streams::IRandomAccessStream& rs) {
    rs.Seek(0);
    CP<IStream> is;
    if (FAILED(CreateStreamOverRandomAccessStream(reinterpret_cast<IUnknown*>(winrt::get_abi(rs)),
                                                  IID_PPV_ARGS(is.put()))))
        return nullptr;
    CP<IWICImagingFactory> f;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(f.put()))))
        return nullptr;
    CP<IWICBitmapDecoder> dec;
    if (FAILED(f->CreateDecoderFromStream(is.get(), nullptr, WICDecodeMetadataCacheOnDemand, dec.put())))
        return nullptr;
    CP<IWICBitmapFrameDecode> fr;
    if (FAILED(dec->GetFrame(0, fr.put()))) return nullptr;
    CP<IWICFormatConverter> cv;
    if (FAILED(f->CreateFormatConverter(cv.put()))) return nullptr;
    if (FAILED(cv->Initialize(fr.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                              WICBitmapPaletteTypeCustom)))
        return nullptr;
    UINT w = 0, h = 0;
    cv->GetSize(&w, &h);
    if (!w || !h) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = (LONG)w;
    bi.bmiHeader.biHeight = -(LONG)h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hb = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hb) return nullptr;
    if (FAILED(cv->CopyPixels(nullptr, w * 4, w * h * 4, (BYTE*)bits))) {
        DeleteObject(hb);
        return nullptr;
    }
    return hb;
}

static DWORD WINAPI PdfWorker(LPVOID p) {
    std::unique_ptr<PdfJob> job((PdfJob*)p);
    bool failed = false;
    try {
        using namespace winrt::Windows::Storage;
        using namespace winrt::Windows::Storage::Streams;
        using namespace winrt::Windows::Data::Pdf;
        winrt::init_apartment(winrt::apartment_type::multi_threaded);

        auto file = StorageFile::GetFileFromPathAsync(job->path).get();
        auto doc = PdfDocument::LoadFromFileAsync(file).get();
        uint32_t total = doc.PageCount();
        if (g_gen == job->gen && g_hwnd)
            PostMessageW(g_hwnd, WM_QL_PDFINFO, job->gen, (LPARAM)total);

        uint32_t next = 0;
        while (g_gen == job->gen) {
            uint32_t limit = std::min<uint32_t>({total, kMaxPdfPages, (uint32_t)g_pdfWant.load()});
            if (next >= limit) {
                if (next >= std::min<uint32_t>(total, kMaxPdfPages)) break;  // everything rendered
                WaitForSingleObject(g_pdfEvent, 200);
                continue;
            }
            auto page = doc.GetPage(next);
            InMemoryRandomAccessStream stream;
            PdfPageRenderOptions opt;
            opt.DestinationWidth((uint32_t)std::max(job->width, 100));
            page.RenderToStreamAsync(stream, opt).get();
            HBITMAP hb = DecodeStreamToHBitmap(stream);
            if (!hb) { failed = (next == 0); break; }
            if (g_gen != job->gen || !g_hwnd ||
                !PostMessageW(g_hwnd, WM_QL_PDFPAGE, job->gen, (LPARAM)hb))
                DeleteObject(hb);
            next++;
        }
    } catch (...) {
        failed = true;
    }
    if (failed && g_hwnd && g_gen == job->gen) PostMessageW(g_hwnd, WM_QL_PDFFAIL, job->gen, 0);
    g_workers--;
    return 0;
}

static bool StartPdf(const std::wstring& path, int width) {
    g_pdfWant = 2;
    g_pdfTotal = 0;
    auto* job = new PdfJob{path, width, g_gen.load()};
    g_workers++;
    HANDLE t = CreateThread(nullptr, 0, PdfWorker, job, 0, nullptr);
    if (!t) {
        g_workers--;
        delete job;
        return false;
    }
    CloseHandle(t);
    return true;
}

// Pages are drawn fit-to-width, so resizing the window re-flows them.
static double PdfBase(int W = -1) {
    if (g_pages.empty()) return 1.0;
    if (W < 0) {
        if (!g_hwnd) return 1.0;
        RECT rc;
        GetClientRect(g_hwnd, &rc);
        W = rc.right;
    }
    int avail = std::max(W - Sc(48), Sc(120));
    double b = (double)avail / std::max(1, g_pages[0].w);
    if (std::abs(b - 1.0) < 0.012) b = 1.0;
    return std::clamp(b, 0.3, 2.0);
}

static int PdfTotalHeight(int W = -1) {
    int gap = Sc(14), y = gap;
    double sc = g_zoom * PdfBase(W);
    for (auto& p : g_pages) y += (int)(p.h * sc) + gap;
    return y;
}

static void PdfUpdateWant() {
    if (g_mode != M_PDF) return;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int viewH = rc.bottom - TitleH();
    int n = (int)g_pages.size();
    bool more = g_pdfTotal == 0 || n < (int)std::min<uint32_t>(g_pdfTotal, kMaxPdfPages);
    if (more && PdfTotalHeight() < (int)g_scrollTarget + viewH * 2) {
        g_pdfWant = n + 2;
        SetEvent(g_pdfEvent);
    }
}

static void PdfFallback() {
    if (!g_cur) return;
    g_mode = M_CARD;
    if (StartHandler(g_cur.get(), g_path, L"pdf")) {
        g_mode = M_HANDLER;
    } else {
        g_bmp = GetThumb(g_cur.get(), Sc(128), Sc(128), SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK);
    }
    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
    else InvalidateRect(g_hwnd, nullptr, FALSE);
}

// ---------------------------------------------------------------------------
// Full-resolution images (WIC, decoded off-thread; the shell thumbnail shows meanwhile)
// ---------------------------------------------------------------------------

// Returns a top-down 32bpp premultiplied DIB at the file's real resolution (EXIF-rotated).
// Absurdly large images are capped at ~64 megapixels to keep memory sane.
static HBITMAP DecodeImageFile(const std::wstring& path) {
    CP<IWICImagingFactory> f;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(f.put()))))
        return nullptr;
    CP<IWICBitmapDecoder> dec;
    if (FAILED(f->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
                                            WICDecodeMetadataCacheOnDemand, dec.put())))
        return nullptr;
    CP<IWICBitmapFrameDecode> fr;
    if (FAILED(dec->GetFrame(0, fr.put()))) return nullptr;

    UINT w = 0, h = 0;
    fr->GetSize(&w, &h);
    if (!w || !h) return nullptr;

    WICBitmapTransformOptions xf = WICBitmapTransformRotate0;
    {
        CP<IWICMetadataQueryReader> mr;
        if (SUCCEEDED(fr->GetMetadataQueryReader(mr.put())) && mr) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            if (SUCCEEDED(mr->GetMetadataByName(L"System.Photo.Orientation", &pv)) && pv.vt == VT_UI2) {
                switch (pv.uiVal) {
                    case 2: xf = WICBitmapTransformFlipHorizontal; break;
                    case 3: xf = WICBitmapTransformRotate180; break;
                    case 4: xf = WICBitmapTransformFlipVertical; break;
                    case 5: xf = (WICBitmapTransformOptions)(WICBitmapTransformRotate270 | WICBitmapTransformFlipHorizontal); break;
                    case 6: xf = WICBitmapTransformRotate90; break;
                    case 7: xf = (WICBitmapTransformOptions)(WICBitmapTransformRotate90 | WICBitmapTransformFlipHorizontal); break;
                    case 8: xf = WICBitmapTransformRotate270; break;
                    default: break;
                }
            }
            PropVariantClear(&pv);
        }
    }

    CP<IWICBitmapSource> src;
    fr->AddRef();
    src.attach(fr.get());

    const double kMaxPx = 64.0 * 1024.0 * 1024.0;
    if ((double)w * (double)h > kMaxPx) {
        double k = std::sqrt(kMaxPx / ((double)w * (double)h));
        UINT nw = std::max<UINT>(1, (UINT)(w * k)), nh = std::max<UINT>(1, (UINT)(h * k));
        CP<IWICBitmapScaler> sc;
        if (SUCCEEDED(f->CreateBitmapScaler(sc.put())) &&
            SUCCEEDED(sc->Initialize(src.get(), nw, nh, WICBitmapInterpolationModeFant))) {
            sc->AddRef();
            src.attach(sc.get());
        }
    }
    if (xf != WICBitmapTransformRotate0) {
        CP<IWICBitmapFlipRotator> fl;
        if (SUCCEEDED(f->CreateBitmapFlipRotator(fl.put())) && SUCCEEDED(fl->Initialize(src.get(), xf))) {
            fl->AddRef();
            src.attach(fl.get());
        }
    }

    CP<IWICFormatConverter> cv;
    if (FAILED(f->CreateFormatConverter(cv.put()))) return nullptr;
    if (FAILED(cv->Initialize(src.get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr,
                              0.0, WICBitmapPaletteTypeCustom)))
        return nullptr;
    cv->GetSize(&w, &h);
    if (!w || !h) return nullptr;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = (LONG)w;
    bi.bmiHeader.biHeight = -(LONG)h;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP hb = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hb || !bits) {
        if (hb) DeleteObject(hb);
        return nullptr;
    }
    if (FAILED(cv->CopyPixels(nullptr, w * 4, (UINT)((size_t)w * h * 4), (BYTE*)bits))) {
        DeleteObject(hb);
        return nullptr;
    }
    return hb;
}

struct ImgJob {
    std::wstring path;
    unsigned gen;
};

static DWORD WINAPI ImgWorker(LPVOID p) {
    std::unique_ptr<ImgJob> job((ImgJob*)p);
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HBITMAP hb = DecodeImageFile(job->path);
    CoUninitialize();
    if (hb) {
        if (g_gen != job->gen || !g_hwnd || !PostMessageW(g_hwnd, WM_QL_IMGFULL, job->gen, (LPARAM)hb))
            DeleteObject(hb);
    }
    g_workers--;
    return 0;
}

static void StartImageFull(const std::wstring& path) {
    if (ExtOf(path) == L"ico") return;  // WIC frame 0 of an .ico is the smallest size, the shell picks better
    auto* job = new ImgJob{path, g_gen.load()};
    g_workers++;
    HANDLE t = CreateThread(nullptr, 0, ImgWorker, job, 0, nullptr);
    if (!t) {
        g_workers--;
        delete job;
        return;
    }
    CloseHandle(t);
}

// ---------------------------------------------------------------------------
// Present & Navigation
// ---------------------------------------------------------------------------

static void PresentItem(IShellItem* si) {
    FreeContent();
    si->AddRef();
    g_cur.attach(si);

    PWSTR s = nullptr;
    g_name.clear();
    g_path.clear();
    if (SUCCEEDED(si->GetDisplayName(SIGDN_NORMALDISPLAY, &s))) { g_name = s; CoTaskMemFree(s); }
    if (SUCCEEDED(si->GetDisplayName(SIGDN_FILESYSPATH, &s))) { g_path = s; CoTaskMemFree(s); }

    SFGAOF at = 0;
    si->GetAttributes(SFGAO_FOLDER | SFGAO_STREAM, &at);
    bool isFolder = (at & SFGAO_FOLDER) && !(at & SFGAO_STREAM);
    BuildInfo(isFolder);

    int cw = g_targetW, ch = g_targetH - TitleH();
    std::wstring ext = ExtOf(g_path);
    g_mode = M_CARD;
    bool done = false;

    if (isFolder && !g_path.empty()) {
        if (LoadFolder(g_path)) { g_mode = M_FOLDER; done = true; }
    } else if (!g_path.empty()) {
        if (ext == L"pdf") {
            if (StartPdf(g_path, std::min(cw - Sc(48), 1800))) { g_mode = M_PDF; done = true; }
        } else if (ext == L"zip") {
            if (LoadZip(g_path)) { g_mode = M_FOLDER; g_isZip = true; done = true; }
        } else if (InList(kVideoExt, ext)) {
            if (StartVideo(si, g_path, cw, ch - VideoDockH())) { g_mode = M_VIDEO; done = true; }
        } else if (InList(kAudioExt, ext)) {
            if (StartAudio(si, g_path)) { g_mode = M_AUDIO; done = true; }
        } else if (InList(kImageExt, ext)) {
            // instant: shell thumbnail; then the full-resolution decode replaces it (WM_QL_IMGFULL)
            g_bmp = GetThumb(si, std::min(cw, 1600), std::min(ch, 1600),
                             SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY);
            if (g_bmp) {
                g_mode = M_IMAGE;
                done = true;
                StartImageFull(g_path);
            } else {
                HBITMAP full = DecodeImageFile(g_path);
                if (full) { g_bmp = full; g_bmpHQ = true; g_mode = M_IMAGE; done = true; }
            }
        } else if (InList(kTextExt, ext)) {
            if (LoadText(g_path, false)) { g_mode = M_TEXT; done = true; }
        }
        if (!done) {
            EnsureShown();  // show the frame immediately while the handler loads
            if (StartHandler(si, g_path, ext)) { g_mode = M_HANDLER; done = true; }
        }
        if (!done && LoadText(g_path, true)) { g_mode = M_TEXT; done = true; }
        if (!done) {
            g_bmp = GetThumb(si, std::min(cw, 1600), std::min(ch, 1600),
                             SIIGBF_BIGGERSIZEOK | SIIGBF_THUMBNAILONLY);
            if (g_bmp) { g_mode = M_IMAGE; done = true; }
        }
    }
    if (!done) {
        g_bmp = GetThumb(si, Sc(128), Sc(128), SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK);
        g_mode = M_CARD;
    }
    EnsureShown();
    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
    else InvalidateRect(g_hwnd, nullptr, FALSE);
}

static void PresentFromExplorer(IShellItem* si) {
    g_navStack.clear();
    g_fwdStack.clear();
    g_keepOpenOnLaunch = false;
    g_otherAppWasFg = false;
    si->AddRef();
    g_explorerCur.attach(si);
    PresentItem(si);
}

// --- container transform / shared-axis transition between previews --------

static void NavFreeSnap(HDC& dc, HBITMAP& bmp, void*& bits, Gdiplus::Bitmap*& gp) {
    if (gp) { delete gp; gp = nullptr; }
    if (dc) { DeleteDC(dc); dc = nullptr; }
    if (bmp) { DeleteObject(bmp); bmp = nullptr; }
    bits = nullptr;
}

static void NavEnd() {
    if (g_gpuNav) {
        GpuHide();
        g_gpuNav = false;
    }
    g_navActive = false;
    g_navHasOld = false;
    g_navHasRow = false;
    NavFreeSnap(g_navOldDc, g_navOldBmp, g_navOldBits, g_navOldGp);
    NavFreeSnap(g_navNewDc, g_navNewBmp, g_navNewBits, g_navNewGp);
}

static bool NavCapture(HDC& outDc, HBITMAP& outBmp, void*& outBits, int W, int H) {
    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    if (!dc || !bmp || !bits) {
        if (dc) DeleteDC(dc);
        if (bmp) DeleteObject(bmp);
        return false;
    }
    SelectObject(dc, bmp);
    RenderFrame(dc, W, H, false);
    outDc = dc;
    outBmp = bmp;
    outBits = bits;
    return true;
}

// Call BEFORE the content changes: snapshots what is on screen now.
static void NavBegin(int dir, int rowIdx) {
    NavEnd();
    if (!g_set.macosAnim || !g_visible || g_animMode != ANIM_NONE || !g_hwnd || !IsWindowVisible(g_hwnd)) return;
    if (g_mode == M_HANDLER) return;  // hosted handler windows can't be snapshotted
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    if (rc.right < 64 || rc.bottom < 64) return;
    if (!NavCapture(g_navOldDc, g_navOldBmp, g_navOldBits, rc.right, rc.bottom)) {
        NavEnd();
        return;
    }
    g_navW = rc.right;
    g_navH = rc.bottom;
    g_navDir = dir;
    g_navHasRow = false;
    if (rowIdx >= 0 && g_mode == M_FOLDER && dir > 0) {
        int TB = TitleH(), rowStep = Sc(40), rowH = Sc(36), padX = Sc(12), padTop = Sc(10);
        int y = TB + padTop + rowIdx * rowStep - (int)std::round(g_scrollY);
        RECT r = {padX, y, rc.right - Sc(16), y + rowH};
        if (r.bottom > TB && r.top < rc.bottom) {
            r.top = std::max<LONG>(r.top, TB);
            r.bottom = std::min<LONG>(r.bottom, rc.bottom);
            g_navRow = r;
            g_navHasRow = true;
        }
    }
    g_navHasOld = true;
}

// Call AFTER the new content is loaded: snapshots it and starts the animation.
static void NavStart() {
    if (!g_navHasOld) return;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    if (g_mode == M_HANDLER || !g_visible || g_animMode != ANIM_NONE || rc.right != g_navW || rc.bottom != g_navH) {
        NavEnd();
        return;
    }
    if (!NavCapture(g_navNewDc, g_navNewBmp, g_navNewBits, g_navW, g_navH)) {
        NavEnd();
        return;
    }
    if (GpuNavBegin(g_navW, g_navH)) {
        g_gpuNav = true;  // swipe runs on the GPU; the real window just repaints (new content) underneath
    } else {
        g_navOldGp = new Gdiplus::Bitmap(g_navW, g_navH, g_navW * 4, PixelFormat32bppRGB, (BYTE*)g_navOldBits);
        g_navNewGp = new Gdiplus::Bitmap(g_navW, g_navH, g_navW * 4, PixelFormat32bppRGB, (BYTE*)g_navNewBits);
    }
    QueryPerformanceCounter(&g_navStart);
    g_navActive = true;
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static const double kNavMs = 340.0;

static bool NavTick() {
    if (!g_navActive) return false;
    LARGE_INTEGER now = NowQpc();
    double ms = std::max(0.0, (double)(now.QuadPart - g_navStart.QuadPart) * 1000.0 / (double)g_qpcFreq.QuadPart);
    if (g_gpuNav) {
        double t = Clamp01(ms / kNavMs);
        double e = 1.0 - std::pow(1.0 - t, 4.0);  // emphasized decelerate
        double W = (double)g_layA.w, dir = (double)g_navDir;
        // pure translation, whole pixels (keeps text crisp while it moves): old page leaves, new page enters
        GpuPlace(g_layA, std::round(-dir * W * e), 0, 1.0, 1.0);
        GpuPlace(g_layB, std::round(dir * W * (1.0 - e)), 0, 1.0, 1.0);
        g_dcDev->Commit();
        if (t >= 1.0) NavEnd();
        return false;  // nothing to repaint: the real window is already showing the final content
    }
    if (ms >= kNavMs) {
        NavEnd();
        InvalidateRect(g_hwnd, nullptr, FALSE);
    }
    return true;
}

static void NavigateToPath(const std::wstring& fullPath, int fromIdx = -1) {
    CP<IShellItem> si;
    if (FAILED(SHCreateItemFromParsingName(fullPath.c_str(), nullptr, IID_PPV_ARGS(si.put()))) || !si)
        return;
    NavBegin(1, fromIdx);
    g_fwdStack.clear();
    if (!g_path.empty()) g_navStack.push_back({g_path, (int)std::round(g_scrollTarget)});
    PresentItem(si.get());
    NavStart();
}

static void NavigateBack() {
    if (g_navStack.empty()) return;
    NavFrame prev = std::move(g_navStack.back());
    g_navStack.pop_back();
    if (!g_path.empty()) g_fwdStack.push_back({g_path, (int)std::round(g_scrollTarget)});
    CP<IShellItem> si;
    if (SUCCEEDED(SHCreateItemFromParsingName(prev.path.c_str(), nullptr, IID_PPV_ARGS(si.put()))) && si) {
        NavBegin(-1, -1);
        PresentItem(si.get());
        if (g_mode == M_FOLDER || g_mode == M_TEXT || g_mode == M_PDF) {
            g_scrollY = g_scrollTarget = (double)prev.scroll;
            InvalidateRect(g_hwnd, nullptr, FALSE);
        }
        NavStart();
    }
}

static void NavigateForward() {
    if (g_fwdStack.empty()) return;
    NavFrame next = std::move(g_fwdStack.back());
    g_fwdStack.pop_back();
    if (!g_path.empty()) g_navStack.push_back({g_path, (int)std::round(g_scrollTarget)});
    CP<IShellItem> si;
    if (SUCCEEDED(SHCreateItemFromParsingName(next.path.c_str(), nullptr, IID_PPV_ARGS(si.put()))) && si) {
        NavBegin(1, -1);
        PresentItem(si.get());
        if (g_mode == M_FOLDER || g_mode == M_TEXT || g_mode == M_PDF) {
            g_scrollY = g_scrollTarget = (double)next.scroll;
            InvalidateRect(g_hwnd, nullptr, FALSE);
        }
        NavStart();
    }
}

// ---------------------------------------------------------------------------
// Show / hide / refresh / 144Hz VSync animation
// ---------------------------------------------------------------------------

static double ScrollMaxPixels() {
    if (!g_hwnd) return 0.0;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    int viewH = std::max(1, (int)(rc.bottom - TitleH()));
    if (g_mode == M_TEXT) {
        int total = (int)(g_lines.size() + (g_trunc ? 1 : 0)) * g_lineH + Sc(16);
        return std::max(0.0, (double)(total - viewH));
    } else if (g_mode == M_FOLDER) {
        int rowStep = Sc(40), padTop = Sc(10);
        int total = (int)(g_entries.size() + (g_trunc ? 1 : 0)) * rowStep + padTop * 2;
        return std::max(0.0, (double)(total - viewH));
    } else if (g_mode == M_PDF) {
        return std::max(0.0, (double)(PdfTotalHeight() - viewH));
    }
    return 0.0;
}

static double ScrollMaxX() {
    if (!g_hwnd || g_mode != M_TEXT) return 0.0;
    RECT rc;
    GetClientRect(g_hwnd, &rc);
    return TextMaxScrollX(rc.right);
}

// One frame of scrolling. Returns true when something changed and a repaint is needed.
static bool ScrollTick() {
    if (!g_scrollActive) return false;
    LARGE_INTEGER now = NowQpc();
    double dt = (double)(now.QuadPart - g_scrollLastQpc.QuadPart) / (double)g_qpcFreq.QuadPart;
    g_scrollLastQpc = now;
    dt = std::clamp(dt, 0.001, 0.05);

    double maxY = ScrollMaxPixels(), maxX = ScrollMaxX();
    g_scrollTarget = std::clamp(g_scrollTarget, 0.0, maxY);
    g_scrollXTarget = std::clamp(g_scrollXTarget, 0.0, maxX);

    SmoothDamp(g_scrollY, g_scrollVel, g_scrollTarget, 0.10, dt);
    SmoothDamp(g_scrollX, g_scrollXVel, g_scrollXTarget, 0.10, dt);
    if (g_scrollY < 0.0 || g_scrollY > maxY) { g_scrollY = std::clamp(g_scrollY, 0.0, maxY); g_scrollVel = 0.0; }
    if (g_scrollX < 0.0 || g_scrollX > maxX) { g_scrollX = std::clamp(g_scrollX, 0.0, maxX); g_scrollXVel = 0.0; }

    bool doneY = std::abs(g_scrollTarget - g_scrollY) < 0.3 && std::abs(g_scrollVel) < 6.0;
    bool doneX = std::abs(g_scrollXTarget - g_scrollX) < 0.3 && std::abs(g_scrollXVel) < 6.0;
    if (doneY && doneX) {
        g_scrollY = g_scrollTarget;
        g_scrollX = g_scrollXTarget;
        g_scrollVel = g_scrollXVel = 0.0;
        g_scrollActive = false;
    }
    if (g_mode == M_PDF) PdfUpdateWant();
    if (g_mode == M_FOLDER) {  // hover follows the content while it slides under a still mouse
        POINT pt;
        if (GetCursorPos(&pt) && ScreenToClient(g_hwnd, &pt)) g_folderHover = FolderHitTest(pt.x, pt.y);
    }
    return true;
}

static bool ZoomTick() {
    if (!g_zoomActive) return false;
    LARGE_INTEGER now = NowQpc();
    double dt = (double)(now.QuadPart - g_zoomLastQpc.QuadPart) / (double)g_qpcFreq.QuadPart;
    g_zoomLastQpc = now;
    dt = std::clamp(dt, 0.001, 0.05);

    double k = 1.0 - std::exp(-18.0 * dt);
    double lz = std::log(g_zoom), lt = std::log(g_zoomT);
    lz += (lt - lz) * k;
    g_zoom = std::exp(lz);
    g_panXd += (g_panXT - g_panXd) * k;
    g_panYd += (g_panYT - g_panYd) * k;
    g_panX = (int)std::lround(g_panXd);
    g_panY = (int)std::lround(g_panYd);

    if (std::abs(lt - lz) < 0.0008 && std::abs(g_panXT - g_panXd) < 0.4 && std::abs(g_panYT - g_panYd) < 0.4) {
        g_zoom = g_zoomT;
        g_panXd = g_panXT;
        g_panYd = g_panYT;
        g_panX = (int)std::lround(g_panXd);
        g_panY = (int)std::lround(g_panYd);
        g_zoomActive = false;
    }
    return true;
}

static void LoadTheme() {
    DWORD v = 1, sz = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &v, &sz);
    g_dark = (v == 0);
    if (g_dark) {
        // Pure Grey & Black Palette
        g_th = {
            RGB(14, 14, 15),     // surface (#0E0E0F)
            RGB(22, 22, 24),     // surfaceContainer (#161618)
            RGB(34, 34, 37),     // surfaceContainerHigh (#222225)
            RGB(48, 48, 52),     // surfaceContainerHighest (#303034)
            RGB(236, 236, 238),  // onSurface (#ECECEE)
            RGB(156, 156, 162),  // onSurfaceVariant (#9C9CA2)
            RGB(224, 224, 228),  // primary (#E0E0E4)
            RGB(16, 16, 18),     // onPrimary (#101012)
            RGB(54, 54, 58),     // primaryContainer (#36363A)
            RGB(244, 244, 246)   // onPrimaryContainer (#F4F4F6)
        };
    } else {
        // Clean Neutral Grey & White Palette
        g_th = {
            RGB(250, 250, 251),  // surface (#FAFAFB)
            RGB(238, 238, 240),  // surfaceContainer (#EEEEF0)
            RGB(226, 226, 229),  // surfaceContainerHigh (#E2E2E5)
            RGB(210, 210, 214),  // surfaceContainerHighest (#D2D2D6)
            RGB(24, 24, 27),     // onSurface (#18181B)
            RGB(96, 96, 104),    // onSurfaceVariant (#606068)
            RGB(39, 39, 42),     // primary (#27272A)
            RGB(250, 250, 250),  // onPrimary (#FAFAFA)
            RGB(216, 216, 220),  // primaryContainer (#D8D8DC)
            RGB(24, 24, 27)      // onPrimaryContainer (#18181B)
        };
    }
    BOOL d = g_dark;
    DwmSetWindowAttribute(g_hwnd, 20, &d, sizeof(d));  // DWMWA_USE_IMMERSIVE_DARK_MODE
    COLORREF noBorder = 0xFFFFFFFE;                    // DWMWA_COLOR_NONE (borderless)
    DwmSetWindowAttribute(g_hwnd, 34, &noBorder, sizeof(noBorder));
}

static void Position(HWND fg) {
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi;
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    int aw = mi.rcWork.right - mi.rcWork.left, ah = mi.rcWork.bottom - mi.rcWork.top;
    g_targetW = g_userW > 0 ? std::min(g_userW, aw) : aw * g_set.w / 100;
    g_targetH = g_userH > 0 ? std::min(g_userH, ah) : ah * g_set.h / 100;
    g_targetX = mi.rcWork.left + (aw - g_targetW) / 2;
    g_targetY = mi.rcWork.top + (ah - g_targetH) / 2;
    SetWindowPos(g_hwnd, HWND_TOPMOST, g_targetX, g_targetY, g_targetW, g_targetH,
                 SWP_NOACTIVATE | (g_set.macosAnim ? SWP_NOREDRAW : 0));
    LayoutHost();
}

static void EnsureAnimBuffers(int W, int H) {
    if (g_animBufW == W && g_animBufH == H && g_animDc && g_ulwDc) return;
    FreeAnimBuffers();

    HDC screen = GetDC(nullptr);
    g_animDc = CreateCompatibleDC(screen);
    g_ulwDc = CreateCompatibleDC(screen);

    // the layered buffer is a bit larger so the spring may overshoot the target size
    int UW = W * 115 / 100 + 4, UH = H * 115 / 100 + 4;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = W;
    bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    BITMAPINFO bu = bi;
    bu.bmiHeader.biWidth = UW;
    bu.bmiHeader.biHeight = -UH;

    g_animBmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &g_animBits, nullptr, 0);
    g_ulwBmp = CreateDIBSection(screen, &bu, DIB_RGB_COLORS, &g_ulwBits, nullptr, 0);
    ReleaseDC(nullptr, screen);

    if (g_animDc && g_animBmp) SelectObject(g_animDc, g_animBmp);
    if (g_ulwDc && g_ulwBmp) SelectObject(g_ulwDc, g_ulwBmp);
    g_animBufW = W;
    g_animBufH = H;
    g_ulwBufW = UW;
    g_ulwBufH = UH;
    if (g_animBits) g_gpAnim = new Gdiplus::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)g_animBits);
    if (g_ulwBits) g_gpUlw = new Gdiplus::Bitmap(UW, UH, UW * 4, PixelFormat32bppPARGB, (BYTE*)g_ulwBits);
}

static void PrepareAnimBitmap() {
    if (!g_hwnd || g_targetW <= 0 || g_targetH <= 0) return;
    EnsureAnimBuffers(g_targetW, g_targetH);
    if (!g_animDc || !g_animBits) return;
    memset(g_animBits, 0, (size_t)g_targetW * g_targetH * 4);
    RenderFrame(g_animDc, g_targetW, g_targetH, true);
    if (g_gpuAnim && g_layA.sc) {
        GpuLayerUpload(g_layA, g_targetW, g_targetH, g_animBits, g_targetW * 4, false);
        if (g_dcDev) g_dcDev->Commit();
    }
}

static void FreeBackBuffer() {
    if (g_bbDc) {
        if (g_bbOld) SelectObject(g_bbDc, g_bbOld);
        DeleteDC(g_bbDc);
    }
    if (g_bbBmp) DeleteObject(g_bbBmp);
    g_bbDc = nullptr;
    g_bbBmp = nullptr;
    g_bbOld = nullptr;
    g_bbW = g_bbH = 0;
    g_bbFull = false;
}

static void FinishHide() {
    g_animMode = ANIM_NONE;
    NavEnd();
    if (g_gpuAnim || g_gpuNav) GpuHide();
    g_gpuAnim = false;
    g_gpuNav = false;
    ShowWindow(g_hwnd, SW_HIDE);
    SetLayered(false);
    FreeAnimBuffers();
    FreeBackBuffer();
    FreeContent();
    g_navStack.clear();
    g_fwdStack.clear();
    g_cur.reset();
    g_explorerCur.reset();
    g_keepOpenOnLaunch = false;
    g_otherAppWasFg = false;
    g_resizing = false;
    g_hoverBtn = 0;
}

// Open: the window springs out of the selected item (scale + position, VSync-locked).
// Close: it eases back into the item while fading.
static void AnimTick() {
    if (g_animMode == ANIM_NONE) return;
    bool gpu = g_gpuAnim;
    bool ok = gpu ? (g_layA.vis && g_dcDev) : (g_ulwDc && g_animDc && g_ulwBits && g_gpAnim && g_gpUlw);
    if (!ok) {
        // no buffers (allocation failed): never get stuck in an animation
        if (g_animMode == ANIM_OPEN) {
            g_animMode = ANIM_NONE;
            if (gpu) {
                ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
                GpuHide();
                g_gpuAnim = false;
            } else {
                SetLayered(false);
            }
            LayoutHost();
            InvalidateRect(g_hwnd, nullptr, FALSE);
        } else {
            FinishHide();
        }
        return;
    }

    LARGE_INTEGER now = NowQpc();
    double ms = std::max(0.0, (double)(now.QuadPart - g_animStartQpc.QuadPart) * 1000.0 / (double)g_qpcFreq.QuadPart);

    const double kOpenMs = 430.0, kCloseMs = 230.0;
    double p, alphaF, t;
    if (g_animMode == ANIM_OPEN) {
        t = Clamp01(ms / kOpenMs);
        p = (t >= 1.0) ? 1.0 : SpringStep(ms / 1000.0);
        alphaF = 1.0 - std::pow(1.0 - Clamp01(ms / 140.0), 3.0);
    } else {
        t = Clamp01(ms / kCloseMs);
        double e = (t < 0.5) ? 4.0 * t * t * t : 1.0 - std::pow(-2.0 * t + 2.0, 3.0) / 2.0;
        p = 1.0 - e;
        double f = Clamp01((t - 0.25) / 0.75);
        alphaF = 1.0 - f * f;
    }

    double tw = g_targetW, th = g_targetH;
    double tcx = g_targetX + tw * 0.5, tcy = g_targetY + th * 0.5;
    double s0, scx, scy;
    if (g_hasOrigin) {
        double ow = g_originRect.right - g_originRect.left, oh = g_originRect.bottom - g_originRect.top;
        s0 = std::clamp(std::max(ow / tw, oh / th), 0.04, 0.5);
        scx = (g_originRect.left + g_originRect.right) * 0.5;
        scy = (g_originRect.top + g_originRect.bottom) * 0.5;
    } else {
        s0 = 0.86;
        scx = tcx;
        scy = tcy;
    }
    double sc = s0 + (1.0 - s0) * p;
    double cx = scx + (tcx - scx) * p, cy = scy + (tcy - scy) * p;

    if (gpu) {
        // GPU: one transform + opacity per frame, nothing is re-rendered or re-uploaded
        GpuPlace(g_layA, cx - tw * sc * 0.5 - g_gpuRect.left, cy - th * sc * 0.5 - g_gpuRect.top, sc, alphaF);
        g_dcDev->Commit();
        if (!IsWindowVisible(g_gpuWnd)) GpuShowOverlay();
    } else {
        int cw = std::clamp((int)std::lround(tw * sc), 1, g_ulwBufW);
        int ch = std::clamp((int)std::lround(th * sc), 1, g_ulwBufH);
        int x = (int)std::lround(cx - cw * 0.5), y = (int)std::lround(cy - ch * 0.5);
        {
            Gdiplus::Graphics ug(g_gpUlw);
            ug.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);
            ug.SetCompositingQuality(Gdiplus::CompositingQualityHighSpeed);
            ug.SetSmoothingMode(Gdiplus::SmoothingModeNone);
            ug.SetInterpolationMode((cw == g_targetW && ch == g_targetH) ? Gdiplus::InterpolationModeNearestNeighbor
                                                                          : Gdiplus::InterpolationModeBilinear);
            ug.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
            Gdiplus::ImageAttributes ia;
            ia.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
            ug.DrawImage(g_gpAnim, Gdiplus::Rect(0, 0, cw, ch), 0, 0, g_targetW, g_targetH,
                         Gdiplus::UnitPixel, &ia);
            ug.Flush(Gdiplus::FlushIntentionSync);
        }
        BYTE alpha = (BYTE)std::clamp((int)(255.0 * alphaF + 0.5), 0, 255);
        POINT ptDst = {x, y};
        SIZE szDst = {cw, ch};
        POINT ptSrc = {0, 0};
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(g_hwnd, nullptr, &ptDst, &szDst, g_ulwDc, &ptSrc, 0, &bf, ULW_ALPHA);
    }

    if (t >= 1.0) {
        if (g_animMode == ANIM_OPEN) {
            g_animMode = ANIM_NONE;
            if (gpu) {
                // reveal the real window underneath the overlay, wait until it has painted, then drop the overlay
                ShowWindow(g_hwnd, SW_SHOWNOACTIVATE);
                LayoutHost();
                if (g_mode == M_HANDLER && g_ph && g_host) ShowWindow(g_host, SW_SHOW);
                InvalidateRect(g_hwnd, nullptr, FALSE);
                UpdateWindow(g_hwnd);
                DwmFlush();
                GpuHide();
                g_gpuAnim = false;
                FreeAnimBuffers();
            } else {
                SetLayered(false);
                FreeAnimBuffers();
                LayoutHost();
                if (g_mode == M_HANDLER && g_ph && g_host) ShowWindow(g_host, SW_SHOW);
                InvalidateRect(g_hwnd, nullptr, FALSE);
            }
        } else {
            FinishHide();
        }
    }
}

static void Hide() {
    if (!g_visible) return;
    g_visible = false;
    NavEnd();
    KillTimer(g_hwnd, 1);
    KillTimer(g_hwnd, 2);
    KillTimer(g_hwnd, 3);
    KillTimer(g_hwnd, 4);
    if (g_set.macosAnim && WinShown()) {
        if (g_animMode != ANIM_OPEN) {  // mid-open the window is smaller than its real size
            RECT rc;
            GetWindowRect(g_hwnd, &rc);
            g_targetX = rc.left;
            g_targetY = rc.top;
            g_targetW = rc.right - rc.left;
            g_targetH = rc.bottom - rc.top;
        }
        // shrink back into wherever the item is *now* (selection may have moved with the arrow keys)
        HWND fg = GetForegroundWindow();
        DWORD pid = 0;
        if (fg) GetWindowThreadProcessId(fg, &pid);
        if (fg && fg != g_hwnd && pid == GetCurrentProcessId()) {
            RECT r;
            if (QueryItemScreenRect(fg, &r)) {
                NormalizeOrigin(&r);
                g_originRect = r;
                g_hasOrigin = true;
            }
        }
        if (g_host) ShowWindow(g_host, SW_HIDE);
        PrepareAnimBitmap();
        bool gpu = GpuAnimBegin();
        if (gpu) g_gpuAnim = true;
        else SetLayered(true);
        g_animMode = ANIM_CLOSE;
        QueryPerformanceCounter(&g_animStartQpc);
        AnimTick();
        if (gpu) {
            DwmFlush();                 // overlay (identical pixels) is up...
            ShowWindow(g_hwnd, SW_HIDE);  // ...so the real window can go
        }
    } else {
        FinishHide();
    }
}

static void Toggle() {
    if (g_visible) {
        if (g_mode == M_FOLDER && !g_isZip && g_folderSel >= 0 && g_folderSel < (int)g_entries.size()) {
            std::wstring fullPath = JoinPath(g_path, g_entries[g_folderSel].name);
            NavigateToPath(fullPath, g_folderSel);
            return;
        }
        Hide();
        return;
    }
    if (g_busy) return;
    g_busy = true;
    if (g_animMode == ANIM_CLOSE) FinishHide();
    HWND fg = GetForegroundWindow();
    CP<IShellItem> si;
    if (GetSelectedItem(fg, si.put())) {
        LoadTheme();
        RECT orr = {};
        g_hasOrigin = QueryItemScreenRect(fg, &orr);
        if (g_hasOrigin) {
            NormalizeOrigin(&orr);
            g_originRect = orr;
        }
        Position(fg);
        g_visible = true;
        PresentFromExplorer(si.get());
        if (!g_visible) FreeContent();
    }
    g_busy = false;
}

static void SetTopmost(bool topmost) {
    if (!g_hwnd) return;
    bool isTop = (GetWindowLongPtrW(g_hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
    if (topmost != isTop) {
        SetWindowPos(g_hwnd, topmost ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
}

static void Refresh() {
    if (!g_visible || g_busy) return;
    g_busy = true;
    HWND fg = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid != GetCurrentProcessId()) {
        if (g_set.closeOnFocusLoss && !g_keepOpenOnLaunch) Hide();
        else {
            g_otherAppWasFg = true;
            SetTopmost(false);
        }
    } else if (fg != g_hwnd && !IsChild(g_hwnd, fg)) {
        WCHAR cls[64] = {};
        GetClassNameW(fg, cls, 64);
        if (wcscmp(cls, L"CabinetWClass") && wcscmp(cls, L"Progman") && wcscmp(cls, L"WorkerW")) {
            if (g_set.closeOnFocusLoss && !g_keepOpenOnLaunch) Hide();
            else {
                g_otherAppWasFg = true;
                SetTopmost(false);
            }
        } else {
            if (!g_keepOpenOnLaunch) {
                SetTopmost(true);
            } else if (g_otherAppWasFg) {
                g_otherAppWasFg = false;
                SetWindowPos(g_hwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
            }
            CP<IShellItem> si;
            if (GetSelectedItem(fg, si.put())) {
                int order = 0;
                bool same = g_explorerCur &&
                            g_explorerCur->Compare(si.get(), SICHINT_CANONICAL, &order) == S_OK;
                if (!same && g_visible) PresentFromExplorer(si.get());
            }
        }
    }
    g_busy = false;
}

// ---------------------------------------------------------------------------
// Folder shell actions
// ---------------------------------------------------------------------------

static void OpenPath(const std::wstring& fullPath) {
    g_keepOpenOnLaunch = true;
    SetTopmost(false);
    ShellExecuteW(nullptr, L"open", fullPath.c_str(), nullptr,
                  g_path.empty() ? nullptr : g_path.c_str(), SW_SHOWNORMAL);
}

static void RevealInExplorer(const std::wstring& fullPath) {
    g_keepOpenOnLaunch = true;
    SetTopmost(false);
    PIDLIST_ABSOLUTE pidl = nullptr;
    if (SUCCEEDED(SHParseDisplayName(fullPath.c_str(), nullptr, &pidl, 0, nullptr)) && pidl) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        CoTaskMemFree(pidl);
    }
}

static void CopyTextToClipboard(const std::wstring& text) {
    if (!OpenClipboard(g_hwnd)) return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hg) {
        void* ptr = GlobalLock(hg);
        if (ptr) { memcpy(ptr, text.c_str(), bytes); GlobalUnlock(hg); }
        SetClipboardData(CF_UNICODETEXT, hg);
    }
    CloseClipboard();
}

static void ShowFolderContextMenu(int idx, POINT screenPt) {
    if (idx < 0 || idx >= (int)g_entries.size()) return;
    g_folderSel = idx;
    InvalidateRect(g_hwnd, nullptr, FALSE);

    const Entry& e = g_entries[idx];
    std::wstring fullPath = JoinPath(g_path, e.name);

    HMENU menu = CreatePopupMenu();
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, ID_CTX_OPEN, e.dir ? L"Open in Explorer" : L"Open");
    AppendMenuW(menu, MF_STRING, ID_CTX_PREVIEW, e.dir ? L"Browse folder here" : L"Preview");
    if (!e.dir) AppendMenuW(menu, MF_STRING, ID_CTX_EXPLORER, L"Show in Explorer");
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(menu, MF_STRING, ID_CTX_COPYPATH, L"Copy path");

    SetForegroundWindow(g_hwnd);
    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY,
                              screenPt.x, screenPt.y, 0, g_hwnd, nullptr);
    DestroyMenu(menu);

    if (cmd == ID_CTX_OPEN) OpenPath(fullPath);
    else if (cmd == ID_CTX_PREVIEW) NavigateToPath(fullPath, idx);
    else if (cmd == ID_CTX_EXPLORER) RevealInExplorer(fullPath);
    else if (cmd == ID_CTX_COPYPATH) CopyTextToClipboard(fullPath);
}

// ---------------------------------------------------------------------------
// VS Code-style syntax highlighting
// ---------------------------------------------------------------------------

static const std::unordered_set<std::wstring> kCtrlKw = {
    L"if", L"else", L"elif", L"for", L"while", L"do", L"switch", L"case", L"break", L"continue",
    L"return", L"try", L"catch", L"except", L"finally", L"throw", L"raise", L"import", L"from",
    L"export", L"await", L"yield", L"match", L"default", L"goto", L"with", L"as", L"in", L"pass"
};

static const std::unordered_set<std::wstring> kDeclKw = {
    L"const", L"let", L"var", L"static", L"inline", L"virtual", L"override", L"final", L"extern",
    L"class", L"struct", L"enum", L"union", L"namespace", L"using", L"template", L"typename",
    L"public", L"private", L"protected", L"def", L"fn", L"func", L"function", L"true", L"false",
    L"null", L"nullptr", L"None", L"True", L"False", L"this", L"self", L"super", L"new", L"delete",
    L"sizeof", L"auto", L"async", L"operator", L"typedef", L"explicit", L"constexpr", L"lambda",
    L"SELECT", L"FROM", L"WHERE", L"INSERT", L"UPDATE", L"DELETE", L"JOIN", L"CREATE", L"TABLE"
};

static const std::unordered_set<std::wstring> kTypeKw = {
    L"void", L"int", L"bool", L"char", L"wchar_t", L"float", L"double", L"long", L"short",
    L"unsigned", L"signed", L"size_t", L"uint8_t", L"uint16_t", L"uint32_t", L"uint64_t",
    L"int32_t", L"int64_t", L"string", L"wstring", L"vector", L"map", L"unordered_map", L"set",
    L"DWORD", L"LONG", L"UINT", L"BYTE", L"BOOL", L"HWND", L"HDC", L"HBITMAP", L"HFONT",
    L"HRESULT", L"WCHAR", L"LPVOID", L"RECT", L"POINT", L"SIZE", L"COLORREF", L"str", L"list",
    L"dict", L"tuple", L"number", L"boolean", L"any", L"std"
};

static bool IsIdentStart(wchar_t c) { return iswalpha(c) || c == L'_'; }
static bool IsIdentChar(wchar_t c) { return iswalnum(c) || c == L'_'; }

// Tokenizes one line into coloured spans (cached per line, so scrolling never re-tokenizes).
static void BuildSpans(const std::wstring& line, const std::wstring& ext, std::vector<SpanRec>& out) {
    COLORREF cText = g_th.onSurface;
    COLORREF cComment = g_dark ? RGB(106, 153, 85) : RGB(0, 128, 0);
    COLORREF cString = g_dark ? RGB(206, 145, 120) : RGB(163, 21, 21);
    COLORREF cKeyword = g_dark ? RGB(86, 156, 214) : RGB(0, 0, 255);
    COLORREF cControl = g_dark ? RGB(197, 134, 192) : RGB(175, 0, 219);
    COLORREF cType = g_dark ? RGB(78, 201, 176) : RGB(38, 127, 153);
    COLORREF cNumber = g_dark ? RGB(181, 206, 168) : RGB(9, 134, 88);
    COLORREF cProp = g_dark ? RGB(156, 220, 254) : RGB(4, 81, 165);
    COLORREF cDiffAdd = g_dark ? RGB(115, 201, 145) : RGB(0, 128, 0);
    COLORREF cDiffDel = g_dark ? RGB(244, 113, 116) : RGB(205, 49, 49);

    int n = (int)line.size();
    if (n == 0) return;
    auto emit = [&](int start, int len, COLORREF c) {
        if (len > 0) out.push_back({start, len, c});
    };

    // Diff / patch whole-line coloring
    if (ext == L"diff" || ext == L"patch") {
        if (line[0] == L'+') { emit(0, n, cDiffAdd); return; }
        if (line[0] == L'-') { emit(0, n, cDiffDel); return; }
        if (n >= 2 && line[0] == L'@' && line[1] == L'@') { emit(0, n, cControl); return; }
    }

    // Markdown headings & blockquotes
    if (ext == L"md" || ext == L"markdown") {
        if (line[0] == L'#') { emit(0, n, cKeyword); return; }
        if (line[0] == L'>') { emit(0, n, cComment); return; }
    }

    bool hashIsComment = (ext == L"py" || ext == L"sh" || ext == L"bash" || ext == L"zsh" ||
                          ext == L"yaml" || ext == L"yml" || ext == L"toml" || ext == L"ini" ||
                          ext == L"cfg" || ext == L"conf" || ext == L"env" || ext == L"r" ||
                          ext == L"ps1" || ext == L"psm1" || ext == L"cmake" || ext == L"mk" ||
                          ext == L"gitignore" || ext == L"gitattributes");

    int i = 0;
    while (i < n && line[i] == L' ') i++;  // leading whitespace needs no drawing

    // Preprocessor directive (#include, #define, etc.)
    if (i < n && line[i] == L'#' && !hashIsComment) {
        int j = i + 1;
        while (j < n && IsIdentChar(line[j])) j++;
        emit(i, j - i, cControl);
        i = j;
    }

    while (i < n) {
        wchar_t ch = line[i];

        // Line comments
        if (ch == L'/' && i + 1 < n && (line[i + 1] == L'/' || line[i + 1] == L'*')) {
            emit(i, n - i, cComment);
            break;
        }
        if (ch == L'#' && hashIsComment) {
            emit(i, n - i, cComment);
            break;
        }
        if (ch == L'-' && i + 1 < n && line[i + 1] == L'-' && (ext == L"sql" || ext == L"lua")) {
            emit(i, n - i, cComment);
            break;
        }
        if (ch == L';' && (ext == L"ini" || ext == L"cfg" || ext == L"reg" || ext == L"asm")) {
            emit(i, n - i, cComment);
            break;
        }

        // Strings ("...", '...', `...`)
        if (ch == L'"' || ch == L'\'' || ch == L'`') {
            wchar_t q = ch;
            int j = i + 1;
            while (j < n) {
                if (line[j] == L'\\' && j + 1 < n) { j += 2; continue; }
                if (line[j] == q) { j++; break; }
                j++;
            }
            j = std::min(j, n);
            // JSON property key ("key":)
            int k = j;
            while (k < n && line[k] == L' ') k++;
            COLORREF col = (q == L'"' && k < n && line[k] == L':') ? cProp : cString;
            emit(i, j - i, col);
            i = j;
            continue;
        }

        // Numbers
        if (iswdigit(ch) && (i == 0 || !IsIdentChar(line[i - 1]))) {
            int j = i + 1;
            while (j < n && (iswalnum(line[j]) || line[j] == L'.' || line[j] == L'\'')) j++;
            emit(i, j - i, cNumber);
            i = j;
            continue;
        }

        // Identifiers / Keywords / Types
        if (IsIdentStart(ch)) {
            int j = i + 1;
            while (j < n && IsIdentChar(line[j])) j++;
            std::wstring tok = line.substr(i, j - i);
            COLORREF col = cText;
            if (kCtrlKw.count(tok)) col = cControl;
            else if (kDeclKw.count(tok)) col = cKeyword;
            else if (kTypeKw.count(tok)) col = cType;
            else if (j < n && line[j] == L':') col = cProp;
            emit(i, j - i, col);
            i = j;
            continue;
        }

        // Plain span (operators, spaces, punctuation)
        int j = i + 1;
        while (j < n && !IsIdentStart(line[j]) && !iswdigit(line[j]) &&
               line[j] != L'"' && line[j] != L'\'' && line[j] != L'`' &&
               line[j] != L'/' && line[j] != L'#' && line[j] != L'-' && line[j] != L';') {
            j++;
        }
        emit(i, j - i, cText);
        i = j;
    }
}

// Monospaced grid drawing: x of column c is x0 + c * charW, so scrolling/selection/hit-testing agree.
static void DrawLineSpans(HDC dc, int idx, const std::wstring& ext, int x0, int y, int vc0, int vc1) {
    if (idx < 0 || idx >= (int)g_spans.size() || idx >= (int)g_lines.size()) return;
    const std::wstring& line = g_lines[idx];
    if (!g_spanOk[idx]) {
        g_spans[idx].clear();
        BuildSpans(line, ext, g_spans[idx]);
        g_spanOk[idx] = 1;
    }
    for (const auto& sp : g_spans[idx]) {
        if (sp.start >= vc1) break;
        if (sp.start + sp.len <= vc0) continue;
        int a = std::max(sp.start, vc0), b = std::min(sp.start + sp.len, vc1);
        if (b <= a) continue;
        SetTextColor(dc, sp.col);
        TextOutW(dc, x0 + a * g_charW, y, line.c_str() + a, b - a);
    }
}

// ---------------------------------------------------------------------------
// Text selection / copy
// ---------------------------------------------------------------------------

static bool SelRange(TextPos* a, TextPos* b) {
    TextPos x = g_selA, y = g_selB;
    if (x.line == y.line && x.col == y.col) return false;
    if (y.line < x.line || (y.line == x.line && y.col < x.col)) std::swap(x, y);
    *a = x;
    *b = y;
    return true;
}

static std::wstring GetSelectedText() {
    TextPos a, b;
    std::wstring r;
    if (!SelRange(&a, &b)) return r;
    for (int i = a.line; i <= b.line && i < (int)g_lines.size(); i++) {
        const std::wstring& ln = g_lines[i];
        int c0 = (i == a.line) ? a.col : 0;
        int c1 = (i == b.line) ? b.col : (int)ln.size();
        c0 = std::clamp(c0, 0, (int)ln.size());
        c1 = std::clamp(c1, c0, (int)ln.size());
        r.append(ln, c0, c1 - c0);
        if (i < b.line) r += L"\r\n";
    }
    return r;
}

static void SelectAll() {
    if (g_lines.empty()) return;
    g_selA = {0, 0};
    g_selB = {(int)g_lines.size() - 1, (int)g_lines.back().size()};
    g_hasSel = true;
}

static TextPos TextHit(int x, int y) {
    TextPos p;
    if (g_lines.empty()) return p;
    int row = (int)std::floor(((double)(y - TitleH() - Sc(8)) + g_scrollY) / (double)g_lineH);
    row = std::clamp(row, 0, (int)g_lines.size() - 1);
    int col = (int)std::floor(((double)(x - TextLeftX()) + g_scrollX) / (double)g_charW + 0.5);
    col = std::clamp(col, 0, (int)g_lines[row].size());
    p.line = row;
    p.col = col;
    return p;
}

static void SelectWordAt(TextPos p) {
    if (p.line < 0 || p.line >= (int)g_lines.size()) return;
    const std::wstring& ln = g_lines[p.line];
    int n = (int)ln.size();
    if (n == 0) return;
    int c = std::clamp(p.col, 0, n - 1);
    int s = c, e = c + 1;
    if (IsIdentChar(ln[c])) {
        while (s > 0 && IsIdentChar(ln[s - 1])) s--;
        while (e < n && IsIdentChar(ln[e])) e++;
    } else if (ln[c] == L' ') {
        while (s > 0 && ln[s - 1] == L' ') s--;
        while (e < n && ln[e] == L' ') e++;
    }
    g_selA = {p.line, s};
    g_selB = {p.line, e};
    g_hasSel = true;
}

static void CopySelection() {
    std::wstring t = GetSelectedText();
    if (!t.empty()) CopyTextToClipboard(t);
}

// ---------------------------------------------------------------------------
// Material 3 Expressive GDI+ drawing helpers (borderless)
// ---------------------------------------------------------------------------

static Gdiplus::Color GpCol(COLORREF c, BYTE a = 255) {
    return Gdiplus::Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
}

static void AddRoundRectPath(Gdiplus::GraphicsPath& path, Gdiplus::REAL x, Gdiplus::REAL y,
                             Gdiplus::REAL w, Gdiplus::REAL h, Gdiplus::REAL r) {
    r = std::min({r, w * 0.5f, h * 0.5f});
    if (r <= 0.5f) {
        path.AddRectangle(Gdiplus::RectF(x, y, w, h));
        return;
    }
    Gdiplus::REAL d = r * 2.0f;
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void GpFillRoundRect(Gdiplus::Graphics& g, float x, float y, float w, float h, float r,
                            COLORREF fill, BYTE alpha = 255) {
    Gdiplus::GraphicsPath path;
    AddRoundRectPath(path, x, y, w, h, r);
    Gdiplus::SolidBrush br(GpCol(fill, alpha));
    g.FillPath(&br, &path);
}

static void FillRectColor(HDC dc, const RECT& r, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    FillRect(dc, &r, b);
    DeleteObject(b);
}

static bool GetImageRect(HBITMAP bmp, RECT area, bool upscaleLimit, double zoom, int panX, int panY,
                         RECT* out) {
    BITMAP bi;
    if (!bmp || !GetObject(bmp, sizeof(bi), &bi) || bi.bmWidth <= 0 || bi.bmHeight <= 0) return false;
    int pad = Sc(16);
    int aw = (area.right - area.left) - pad * 2, ah = (area.bottom - area.top) - pad * 2;
    if (aw <= 0 || ah <= 0) return false;
    double sc = std::min((double)aw / bi.bmWidth, (double)ah / bi.bmHeight);
    if (upscaleLimit) sc = std::min(sc, 1.0);
    sc *= zoom;
    int dw = std::max(1, (int)(bi.bmWidth * sc)), dh = std::max(1, (int)(bi.bmHeight * sc));
    int x = area.left + (area.right - area.left - dw) / 2 + panX;
    int y = area.top + (area.bottom - area.top - dh) / 2 + panY;
    *out = {x, y, x + dw, y + dh};
    return true;
}

static void DrawBitmapFit(HDC dc, HBITMAP bmp, RECT area, bool upscaleLimit, double zoom = 1.0,
                          int panX = 0, int panY = 0) {
    RECT ir = {};
    if (!GetImageRect(bmp, area, upscaleLimit, zoom, panX, panY, &ir)) return;
    BITMAP bi;
    GetObject(bmp, sizeof(bi), &bi);
    int x = ir.left, y = ir.top, dw = ir.right - ir.left, dh = ir.bottom - ir.top;
    HDC md = CreateCompatibleDC(dc);
    HGDIOBJ old = SelectObject(md, bmp);
    if (bi.bmBitsPixel == 32) {
        BLENDFUNCTION bf = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        AlphaBlend(dc, x, y, dw, dh, md, 0, 0, bi.bmWidth, bi.bmHeight, bf);
    } else {
        SetStretchBltMode(dc, HALFTONE);
        StretchBlt(dc, x, y, dw, dh, md, 0, 0, bi.bmWidth, bi.bmHeight, SRCCOPY);
    }
    SelectObject(md, old);
    DeleteDC(md);
}

static bool ImgFastMode() { return g_zoomActive || g_panning || g_annDrawing || g_resizing; }

// Draws the full-resolution image with real resampling (bicubic at rest, bilinear while moving).
// Only the visible part of the source is sampled, so extreme zoom stays cheap.
static void DrawImageHQ(Gdiplus::Graphics& g, RECT ir, RECT clip) {
    BITMAP bi;
    if (!g_bmp || !GetObject(g_bmp, sizeof(bi), &bi) || !bi.bmBits || bi.bmBitsPixel != 32) return;
    if (!g_gpImg)
        g_gpImg = new Gdiplus::Bitmap(bi.bmWidth, bi.bmHeight, bi.bmWidthBytes, PixelFormat32bppPARGB,
                                      (BYTE*)bi.bmBits);
    RECT vis;
    if (!IntersectRect(&vis, &ir, &clip)) return;
    double dw = std::max<LONG>(1, ir.right - ir.left), dh = std::max<LONG>(1, ir.bottom - ir.top);
    double sx = (vis.left - ir.left) * (double)bi.bmWidth / dw;
    double sy = (vis.top - ir.top) * (double)bi.bmHeight / dh;
    double sw = (vis.right - vis.left) * (double)bi.bmWidth / dw;
    double sh = (vis.bottom - vis.top) * (double)bi.bmHeight / dh;
    g.SetInterpolationMode(ImgFastMode() ? Gdiplus::InterpolationModeBilinear
                                         : Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    Gdiplus::ImageAttributes ia;
    ia.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    g.DrawImage(g_gpImg,
                Gdiplus::RectF((float)vis.left, (float)vis.top, (float)(vis.right - vis.left),
                               (float)(vis.bottom - vis.top)),
                (float)sx, (float)sy, (float)sw, (float)sh, Gdiplus::UnitPixel, &ia);
}

// Material "container transform": the new preview grows out of the clicked row while the old one
// fades; going back uses a shared-axis slide instead.
static void DrawNavTransition(Gdiplus::Graphics& g, int W, int H, int TB) {
    LARGE_INTEGER now = NowQpc();
    double ms = std::max(0.0, (double)(now.QuadPart - g_navStart.QuadPart) * 1000.0 / (double)g_qpcFreq.QuadPart);
    double t = Clamp01(ms / 340.0);
    double e = 1.0 - std::pow(1.0 - t, 4.0);
    int ch = H - TB;
    g.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);  // 1:1 copies, translation only
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    g.SetClip(Gdiplus::Rect(0, TB, W, ch));
    double dir = (double)g_navDir;
    int ox = (int)std::lround(-dir * W * e), nx = (int)std::lround(dir * W * (1.0 - e));
    if (g_navOldGp)
        g.DrawImage(g_navOldGp, Gdiplus::Rect(ox, TB, W, ch), 0, TB, W, ch, Gdiplus::UnitPixel);
    if (g_navNewGp)
        g.DrawImage(g_navNewGp, Gdiplus::Rect(nx, TB, W, ch), 0, TB, W, ch, Gdiplus::UnitPixel);
    g.ResetClip();
}

static void DrawHScrollbar(Gdiplus::Graphics& g, int W, int H, double pos, double total, double view, int leftInset) {
    if (total <= view + 1) return;
    int padX = Sc(6);
    int V = W - leftInset - padX * 2 - Sc(12);
    if (V <= 0) return;
    int tw = std::max(Sc(32), (int)(V * view / total));
    double f = std::clamp(pos / (total - view), 0.0, 1.0);
    int tx = leftInset + padX + (int)((V - tw) * f);
    float hh = (float)Sc(6);
    GpFillRoundRect(g, (float)tx, (float)(H - Sc(11)), (float)tw, hh, hh * 0.5f, g_th.onSurfaceVariant, 130);
}

static void DrawScrollbar(Gdiplus::Graphics& g, int W, int TB, int H, double pos, double total, double view) {
    if (total <= view + 1) return;
    int padY = Sc(6);
    int V = H - TB - padY * 2;
    if (V <= 0) return;
    int th = std::max(Sc(32), (int)(V * view / total));
    double f = std::clamp(pos / (total - view), 0.0, 1.0);
    int ty = TB + padY + (int)((V - th) * f);
    float w = (float)Sc(6);
    GpFillRoundRect(g, (float)(W - Sc(11)), (float)ty, w, (float)th, w * 0.5f, g_th.onSurfaceVariant, 130);
}

static void DrawCentered(HDC dc, const wchar_t* text, RECT area) {
    SelectObject(dc, g_fBody);
    SetTextColor(dc, g_th.onSurfaceVariant);
    DrawTextW(dc, text, -1, &area, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
}

static void DrawVideoControls(HDC dc, Gdiplus::Graphics& g, int W, int H) {
    int dl, dt, dr, db;
    VideoDockBounds(W, H, &dl, &dt, &dr, &db);
    int dw = dr - dl, dh = db - dt;

    // Floating M3 Expressive Dock Pill (borderless)
    GpFillRoundRect(g, (float)dl, (float)dt, (float)dw, (float)dh, (float)Sc(20), g_th.surfaceContainerHigh, 245);

    // Expressive Play / Pause FAB
    int fabSz = Sc(38);
    int fabX = dl + Sc(10);
    int fabY = dt + (dh - fabSz) / 2;
    float fabR = g_videoPlaying ? (float)Sc(12) : (float)fabSz * 0.5f;
    GpFillRoundRect(g, (float)fabX, (float)fabY, (float)fabSz, (float)fabSz, fabR, g_th.primary);

    int pcx = fabX + fabSz / 2, pcy = fabY + fabSz / 2;
    Gdiplus::SolidBrush onPriBr(GpCol(g_th.onPrimary));
    if (g_videoPlaying) {
        float pw = (float)Sc(35) / 10.0f, ph = (float)Sc(13), gap = (float)Sc(4);
        GpFillRoundRect(g, pcx - gap * 0.5f - pw, pcy - ph * 0.5f, pw, ph, 1.5f, g_th.onPrimary);
        GpFillRoundRect(g, pcx + gap * 0.5f, pcy - ph * 0.5f, pw, ph, 1.5f, g_th.onPrimary);
    } else {
        Gdiplus::PointF tri[3] = {
            {(float)(pcx - Sc(4)), (float)(pcy - Sc(7))},
            {(float)(pcx + Sc(7)), (float)pcy},
            {(float)(pcx - Sc(4)), (float)(pcy + Sc(7))}
        };
        g.FillPolygon(&onPriBr, tri, 3);
    }

    // Thick Scrub Slider
    int barLeft = dl + Sc(64);
    int barRight = dr - Sc(168);
    double cur = g_mediaEngine ? g_mediaEngine->GetCurrentTime() : 0.0;
    if (!std::isfinite(cur) || cur < 0) cur = 0.0;
    double frac = (g_videoDuration > 0.0) ? std::clamp(cur / g_videoDuration, 0.0, 1.0) : 0.0;
    if (barRight > barLeft + Sc(24)) {
        float trackH = (float)Sc(6);
        float trackY = (float)pcy - trackH * 0.5f;
        int fillX = barLeft + (int)((barRight - barLeft) * frac);
        GpFillRoundRect(g, (float)barLeft, trackY, (float)(barRight - barLeft), trackH,
                        trackH * 0.5f, g_th.surfaceContainerHighest);
        if (fillX > barLeft + Sc(2)) {
            GpFillRoundRect(g, (float)barLeft, trackY, (float)(fillX - barLeft), trackH,
                            trackH * 0.5f, g_th.primary);
        }
        float thumbW = (float)Sc(5), thumbH = (float)Sc(18);
        GpFillRoundRect(g, (float)fillX - thumbW * 0.5f, (float)pcy - thumbH * 0.5f,
                        thumbW, thumbH, thumbW * 0.5f, g_th.primary);
    }

    // Time label
    std::wstring timeStr = FormatDuration(cur) + L" / " + FormatDuration(g_videoDuration);
    SelectObject(dc, g_fInfo);
    SetTextColor(dc, g_th.onSurfaceVariant);
    RECT tr = {dr - Sc(160), dt, dr - Sc(54), db};
    DrawTextW(dc, timeStr.c_str(), -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);

    // Mute tonal icon button
    int mutSz = Sc(34);
    int mutX = dr - Sc(10) - mutSz;
    int mutY = dt + (dh - mutSz) / 2;
    GpFillRoundRect(g, (float)mutX, (float)mutY, (float)mutSz, (float)mutSz, (float)mutSz * 0.5f,
                    g_videoMuted ? g_th.surfaceContainerHighest : g_th.primaryContainer);
    int mcx = mutX + mutSz / 2, mcy = mutY + mutSz / 2;
    COLORREF mCol = g_videoMuted ? g_th.onSurfaceVariant : g_th.onPrimaryContainer;
    Gdiplus::SolidBrush mBr(GpCol(mCol));
    Gdiplus::PointF spk[6] = {
        {(float)(mcx - Sc(6)), (float)(mcy - Sc(3))},
        {(float)(mcx - Sc(2)), (float)(mcy - Sc(3))},
        {(float)(mcx + Sc(2)), (float)(mcy - Sc(6))},
        {(float)(mcx + Sc(2)), (float)(mcy + Sc(6))},
        {(float)(mcx - Sc(2)), (float)(mcy + Sc(3))},
        {(float)(mcx - Sc(6)), (float)(mcy + Sc(3))}
    };
    g.FillPolygon(&mBr, spk, 6);
    Gdiplus::Pen mPen(GpCol(mCol), (float)std::max(1, Sc(2)));
    mPen.SetStartCap(Gdiplus::LineCapRound);
    mPen.SetEndCap(Gdiplus::LineCapRound);
    if (g_videoMuted) {
        g.DrawLine(&mPen, mcx + Sc(4), mcy - Sc(3), mcx + Sc(8), mcy + Sc(3));
        g.DrawLine(&mPen, mcx + Sc(8), mcy - Sc(3), mcx + Sc(4), mcy + Sc(3));
    } else {
        g.DrawArc(&mPen, (float)(mcx + Sc(1)), (float)(mcy - Sc(4)), (float)Sc(5), (float)Sc(8), -60.0f, 120.0f);
    }
}

static void AnnDockBounds(int W, int H, int* left, int* top, int* right, int* bottom) {
    int dw = Sc(332), dh = Sc(46);
    *left = (W - dw) / 2;
    *right = *left + dw;
    *bottom = H - Sc(14);
    *top = *bottom - dh;
}

static void DrawImageAnnotations(Gdiplus::Graphics& g, RECT imgRect) {
    if (g_strokes.empty()) return;
    float ix = (float)imgRect.left, iy = (float)imgRect.top;
    float iw = (float)std::max<LONG>(1, imgRect.right - imgRect.left);
    float ih = (float)std::max<LONG>(1, imgRect.bottom - imgRect.top);
    g.SetClip(Gdiplus::RectF(ix, iy, iw, ih));
    for (const auto& st : g_strokes) {
        if (st.pts.empty()) continue;
        float pw = std::max(2.0f, st.width * (float)g_zoom);
        if (st.pts.size() == 1) {
            Gdiplus::SolidBrush br(GpCol(st.color));
            float px = ix + st.pts[0].X * iw, py = iy + st.pts[0].Y * ih;
            g.FillEllipse(&br, px - pw * 0.5f, py - pw * 0.5f, pw, pw);
        } else {
            Gdiplus::Pen pen(GpCol(st.color), pw);
            pen.SetStartCap(Gdiplus::LineCapRound);
            pen.SetEndCap(Gdiplus::LineCapRound);
            pen.SetLineJoin(Gdiplus::LineJoinRound);
            std::vector<Gdiplus::PointF> screenPts(st.pts.size());
            for (size_t k = 0; k < st.pts.size(); k++) {
                screenPts[k] = {ix + st.pts[k].X * iw, iy + st.pts[k].Y * ih};
            }
            g.DrawLines(&pen, screenPts.data(), (INT)screenPts.size());
        }
    }
    g.ResetClip();
}

static void DrawAnnDock(HDC dc, Gdiplus::Graphics& g, int W, int H) {
    int dl, dt, dr, db;
    AnnDockBounds(W, H, &dl, &dt, &dr, &db);
    int dw = dr - dl, dh = db - dt;

    GpFillRoundRect(g, (float)dl, (float)dt, (float)dw, (float)dh, (float)Sc(23),
                    g_th.surfaceContainerHigh, 235);

    int penW = Sc(76), penH = Sc(32);
    int penX = dl + Sc(8), penY = dt + (dh - penH) / 2;
    GpFillRoundRect(g, (float)penX, (float)penY, (float)penW, (float)penH, (float)penH * 0.5f,
                    g_annActive ? g_th.primary : g_th.surfaceContainerHighest);
    SelectObject(dc, g_fInfo);
    SetTextColor(dc, g_annActive ? g_th.onPrimary : g_th.onSurface);
    RECT pr = {penX, penY, penX + penW, penY + penH};
    DrawTextW(dc, L"Draw", -1, &pr, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);

    int swSz = Sc(20), swGap = Sc(6);
    int swStartX = dl + Sc(94);
    int swY = dt + (dh - swSz) / 2;
    for (int i = 0; i < 5; i++) {
        int sx = swStartX + i * (swSz + swGap);
        if (g_annColor == kAnnPalette[i]) {
            GpFillRoundRect(g, (float)(sx - Sc(3)), (float)(swY - Sc(3)),
                            (float)(swSz + Sc(6)), (float)(swSz + Sc(6)),
                            (float)(swSz + Sc(6)) * 0.5f, g_th.onSurface);
        }
        GpFillRoundRect(g, (float)sx, (float)swY, (float)swSz, (float)swSz,
                        (float)swSz * 0.5f, kAnnPalette[i]);
    }

    int btnW = Sc(46), btnH = Sc(30);
    int undoX = dl + Sc(230), btnY = dt + (dh - btnH) / 2;
    GpFillRoundRect(g, (float)undoX, (float)btnY, (float)btnW, (float)btnH, (float)btnH * 0.5f,
                    g_th.surfaceContainerHighest);
    SetTextColor(dc, g_strokes.empty() ? g_th.onSurfaceVariant : g_th.onSurface);
    RECT ur = {undoX, btnY, undoX + btnW, btnY + btnH};
    DrawTextW(dc, L"Undo", -1, &ur, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);

    int clrX = dl + Sc(280);
    GpFillRoundRect(g, (float)clrX, (float)btnY, (float)btnW, (float)btnH, (float)btnH * 0.5f,
                    g_th.surfaceContainerHighest);
    SetTextColor(dc, g_strokes.empty() ? g_th.onSurfaceVariant : g_th.onSurface);
    RECT cr = {clrX, btnY, clrX + btnW, btnY + btnH};
    DrawTextW(dc, L"Clear", -1, &cr, DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_NOPREFIX);
}

static void RenderFrame(HDC dc, int W, int H, bool roundAlpha, bool titleOnly) {
    Gdiplus::Graphics g(dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

    int TB = TitleH();

    if (roundAlpha) {
        Gdiplus::GraphicsPath winPath;
        AddRoundRectPath(winPath, 0.0f, 0.0f, (float)W, (float)H, (float)Sc(8));  // matches DWM's rounded corners
        g.SetClip(&winPath);
        Gdiplus::SolidBrush bgBr(GpCol(g_th.surface));
        g.FillPath(&bgBr, &winPath);
        Gdiplus::SolidBrush hdrBr(GpCol(g_th.surfaceContainer));
        g.FillRectangle(&hdrBr, 0, 0, W, TB);
    } else {
        if (!titleOnly) {
            RECT rc = {0, 0, W, H};
            FillRectColor(dc, rc, g_th.surface);
        }
        RECT tb = {0, 0, W, TB};
        FillRectColor(dc, tb, g_th.surfaceContainer);
    }

    SetBkMode(dc, TRANSPARENT);

    // Optional expressive pill back button
    int backW = BackBtnW();
    if (backW > 0) {
        int bSz = Sc(32);
        int bx0 = Sc(12), by0 = (TB - bSz) / 2;
        bool bh = (g_hoverBtn == 1);
        GpFillRoundRect(g, (float)bx0, (float)by0, (float)bSz, (float)bSz,
                        bh ? (float)Sc(11) : (float)bSz * 0.5f,
                        bh ? g_th.surfaceContainerHighest : g_th.surfaceContainerHigh);
        Gdiplus::Pen bPen(GpCol(g_th.onSurface), (float)std::max(1, Sc(2)));
        bPen.SetStartCap(Gdiplus::LineCapRound);
        bPen.SetEndCap(Gdiplus::LineCapRound);
        bPen.SetLineJoin(Gdiplus::LineJoinRound);
        int bx = bx0 + bSz / 2, by = TB / 2, aw = Sc(5), ah = Sc(4);
        g.DrawLine(&bPen, bx + aw, by, bx - aw, by);
        g.DrawLine(&bPen, bx - aw, by, bx - aw + ah, by - ah);
        g.DrawLine(&bPen, bx - aw, by, bx - aw + ah, by + ah);
    }

    // Close tonal circular button on top-right
    int closeAreaW = Sc(52);
    {
        int cSz = Sc(32);
        int cx0 = W - Sc(12) - cSz, cy0 = (TB - cSz) / 2;
        bool ch2 = (g_hoverBtn == 2);
        GpFillRoundRect(g, (float)cx0, (float)cy0, (float)cSz, (float)cSz,
                        ch2 ? (float)Sc(11) : (float)cSz * 0.5f,
                        ch2 ? g_th.surfaceContainerHighest : g_th.surfaceContainerHigh);
        Gdiplus::Pen cPen(GpCol(g_th.onSurfaceVariant), (float)std::max(1, Sc(2)));
        cPen.SetStartCap(Gdiplus::LineCapRound);
        int cx = cx0 + cSz / 2, cy = TB / 2, r = Sc(4);
        g.DrawLine(&cPen, cx - r, cy - r, cx + r, cy + r);
        g.DrawLine(&cPen, cx + r, cy - r, cx - r, cy + r);
    }

    // Build header info string (including active zoom if zoomed)
    std::wstring hdrInfo = g_info;
    if ((g_mode == M_IMAGE || g_mode == M_PDF) && std::abs(g_zoom - 1.0) > 0.02) {
        hdrInfo += L"  \u00B7  " + std::to_wstring((int)(g_zoom * 100.0 + 0.5)) + L"%";
    } else if (g_mode == M_TEXT && g_textPt != 10) {
        hdrInfo += L"  \u00B7  " + std::to_wstring(g_textPt * 10) + L"%";
    }

    // Title & tonal info pill
    int titleLeft = backW > 0 ? (backW + Sc(8)) : Sc(18);
    int infoMaxW = (W - closeAreaW - titleLeft) * 46 / 100;
    HGDIOBJ oldF = SelectObject(dc, g_fInfo);
    SIZE infoSz = {};
    if (!hdrInfo.empty())
        GetTextExtentPoint32W(dc, hdrInfo.c_str(), (int)hdrInfo.size(), &infoSz);
    int pillW = hdrInfo.empty() ? 0 : std::min<int>((int)infoSz.cx + Sc(22), infoMaxW);
    int pillRight = W - closeAreaW - Sc(6);
    int pillLeft = pillRight - pillW;

    if (pillW > Sc(24)) {
        int pillH = Sc(26);
        int pillY = (TB - pillH) / 2;
        GpFillRoundRect(g, (float)pillLeft, (float)pillY, (float)pillW, (float)pillH,
                        (float)pillH * 0.5f, g_th.surfaceContainerHigh);
        SetTextColor(dc, g_th.onSurfaceVariant);
        RECT ir = {pillLeft + Sc(10), pillY, pillRight - Sc(10), pillY + pillH};
        DrawTextW(dc, hdrInfo.c_str(), -1, &ir,
                  DT_SINGLELINE | DT_VCENTER | DT_CENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    SelectObject(dc, g_fTitle);
    SetTextColor(dc, g_th.onSurface);
    RECT tr = {titleLeft, 0, (pillW > 0 ? pillLeft - Sc(12) : pillRight), TB};
    DrawTextW(dc, g_name.c_str(), -1, &tr, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

    // Content area
    int save = SaveDC(dc);
    IntersectClipRect(dc, 0, TB, W, H);
    RECT content = {0, TB, W, H};

    if (titleOnly) {
        // header-only repaint (button hover): the content is already in the back buffer
    } else if (g_navActive && !roundAlpha && g_navOldGp && g_navNewGp) {
        DrawNavTransition(g, W, H, TB);

    } else if (g_mode == M_IMAGE && g_bmp) {
        RECT imgArea = {0, TB, W, H - Sc(66)};
        RECT imgRect = {};
        if (GetImageRect(g_bmp, imgArea, false, g_zoom, g_panX, g_panY, &imgRect)) {
            if (g_bmpHQ) DrawImageHQ(g, imgRect, content);
            else DrawBitmapFit(dc, g_bmp, imgArea, false, g_zoom, g_panX, g_panY);
            DrawImageAnnotations(g, imgRect);
        }
        DrawAnnDock(dc, g, W, H);

    } else if (g_mode == M_VIDEO) {
        RECT vidArea = {0, TB, W, H - VideoDockH()};
        if (g_bmp) DrawBitmapFit(dc, g_bmp, vidArea, false);
        else DrawCentered(dc, L"Loading video\u2026", vidArea);
        DrawVideoControls(dc, g, W, H);

    } else if (g_mode == M_AUDIO) {
        int cardW = std::min(W - Sc(48), Sc(460));
        int cardH = Sc(240);
        int cardX = (W - cardW) / 2;
        int cardY = TB + (H - TB - VideoDockH() - cardH) / 2;
        GpFillRoundRect(g, (float)cardX, (float)cardY, (float)cardW, (float)cardH,
                        (float)Sc(28), g_th.surfaceContainer);
        int cy = cardY + Sc(20);
        if (g_bmp) {
            RECT ia = {cardX + (cardW - Sc(96)) / 2, cy, cardX + (cardW + Sc(96)) / 2, cy + Sc(96)};
            DrawBitmapFit(dc, g_bmp, ia, true);
        }
        SelectObject(dc, g_fTitle);
        SetTextColor(dc, g_th.onSurface);
        RECT nr = {cardX + Sc(24), cy + Sc(104), cardX + cardW - Sc(24), cy + Sc(154)};
        DrawTextW(dc, g_name.c_str(), -1, &nr, DT_CENTER | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, g_fBody);
        SetTextColor(dc, g_th.onSurfaceVariant);
        RECT ir2 = {cardX + Sc(24), cy + Sc(158), cardX + cardW - Sc(24), cy + Sc(192)};
        DrawTextW(dc, g_info.c_str(), -1, &ir2, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        DrawVideoControls(dc, g, W, H);

    } else if (g_mode == M_TEXT) {
        SelectObject(dc, g_fMono);
        int lh = g_lineH, tmH = g_tmH, cw = g_charW, pad = Sc(16);
        int gutterW = TextGutterW(), textX = TextLeftX(), textMaxX = W - Sc(16);
        int viewH = std::max(1, H - TB);
        int nLines = (int)g_lines.size();
        int totalH = (nLines + (g_trunc ? 1 : 0)) * lh + pad;
        double maxPx = std::max(0.0, (double)(totalH - viewH));
        g_scrollY = std::clamp(g_scrollY, 0.0, maxPx);
        g_scrollX = std::clamp(g_scrollX, 0.0, TextMaxScrollX(W));
        int sy = (int)std::round(g_scrollY), sx = (int)std::round(g_scrollX);
        int firstLine = std::max(0, sy / lh);
        int subY = sy % lh;
        int y0 = TB + pad / 2 - subY;

        Gdiplus::SolidBrush gutBr(GpCol(g_th.surfaceContainer, 150));
        g.FillRectangle(&gutBr, 0, TB, gutterW, H - TB);

        std::wstring ext = ExtOf(g_path);
        COLORREF selCol = g_dark ? RGB(38, 79, 120) : RGB(173, 214, 255);
        TextPos s0, s1;
        bool hasSel = SelRange(&s0, &s1);
        int vc0 = std::max(0, sx / cw - 1);
        int vc1 = (sx + std::max(0, textMaxX - textX)) / cw + 2;

        // code: clipped to the right of the gutter so long lines slide *under* it
        int i = firstLine, y = y0;
        {
            int saveT = SaveDC(dc);
            IntersectClipRect(dc, gutterW, TB, W, H);
            for (; i < nLines && y < H; i++, y += lh) {
                if (y + lh <= TB) continue;
                if (hasSel && i >= s0.line && i <= s1.line) {
                    int c0 = (i == s0.line) ? s0.col : 0;
                    int c1 = (i == s1.line) ? s1.col : (int)g_lines[i].size();
                    int extra = (i < s1.line) ? cw / 2 + 1 : 0;  // hint that the line break is selected too
                    if (c1 > c0 || extra) {
                        RECT sr = {textX - sx + c0 * cw, y, textX - sx + c1 * cw + extra, y + lh};
                        FillRectColor(dc, sr, selCol);
                    }
                }
                DrawLineSpans(dc, i, ext, textX - sx, y + (lh - tmH) / 2, vc0, vc1);
            }
            if (g_trunc && i == nLines && y < H) {
                SetTextColor(dc, g_th.onSurfaceVariant);
                RECT trc = {textX - sx, y, textMaxX, y + lh};
                DrawTextW(dc, L"\u2026 (preview truncated)", -1, &trc, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            }
            RestoreDC(dc, saveT);
        }

        // line numbers
        SetTextColor(dc, g_th.onSurfaceVariant);
        {
            int yy = y0;
            for (int k = firstLine; k < nLines && yy < H; k++, yy += lh) {
                if (yy + lh <= TB) continue;
                WCHAR ln[16];
                swprintf(ln, 16, L"%d", k + 1);
                RECT lnr = {0, yy, gutterW - Sc(10), yy + lh};
                DrawTextW(dc, ln, -1, &lnr, DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);
            }
        }
        DrawScrollbar(g, W, TB, H, g_scrollY, (double)totalH, (double)viewH);
        DrawHScrollbar(g, W, H, g_scrollX, (double)(g_maxLineLen * cw + textX + Sc(16)), (double)W, gutterW);

    } else if (g_mode == M_FOLDER) {
        if (g_entries.empty()) {
            DrawCentered(dc, L"This folder is empty", content);
        } else {
            int rowStep = Sc(40), rowH = Sc(36), padX = Sc(12), padTop = Sc(10);
            int iconSz = GetSystemMetrics(SM_CXSMICON);
            int viewH = std::max(1, H - TB);
            int totalH = (int)(g_entries.size() + (g_trunc ? 1 : 0)) * rowStep + padTop * 2;
            double maxPx = std::max(0.0, (double)(totalH - viewH));
            g_scrollY = std::clamp(g_scrollY, 0.0, maxPx);
            int sy = (int)std::round(g_scrollY);
            int firstRow = std::max(0, sy / rowStep);
            int subY = sy % rowStep;
            int y = TB + padTop - subY;
            for (int i = firstRow; i < (int)g_entries.size() && y < H; i++, y += rowStep) {
                if (y + rowH <= TB) continue;
                const Entry& e = g_entries[i];
                bool sel = (i == g_folderSel);
                bool hov = (i == g_folderHover);
                if (sel || hov) {
                    GpFillRoundRect(g, (float)padX, (float)y, (float)(W - padX - Sc(16)), (float)rowH,
                                    (float)rowH * 0.5f, sel ? g_th.primaryContainer : g_th.surfaceContainerHigh);
                }
                if (g_himl)
                    ImageList_Draw(g_himl, e.icon, dc, padX + Sc(12), y + (rowH - iconSz) / 2, ILD_NORMAL);

                SelectObject(dc, sel ? g_fBodyBold : g_fBody);
                SetTextColor(dc, sel ? g_th.onPrimaryContainer : g_th.onSurface);
                RECT nr = {padX + Sc(12) + iconSz + Sc(12), y, W - padX - Sc(276), y + rowH};
                DrawTextW(dc, e.name.c_str(), -1, &nr,
                          DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);

                SelectObject(dc, g_fInfo);
                SetTextColor(dc, sel ? g_th.onPrimaryContainer : g_th.onSurfaceVariant);
                if (e.dir) {
                    RECT chv = {W - padX - Sc(44), y, W - padX - Sc(24), y + rowH};
                    DrawTextW(dc, L"\u203A", 1, &chv, DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);
                } else {
                    RECT sr = {W - padX - Sc(266), y, W - padX - Sc(152), y + rowH};
                    DrawTextW(dc, e.size.c_str(), -1, &sr, DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);
                }
                RECT dr = {W - padX - Sc(144), y, W - padX - Sc(24), y + rowH};
                DrawTextW(dc, e.date.c_str(), -1, &dr, DT_SINGLELINE | DT_VCENTER | DT_RIGHT | DT_NOPREFIX);
            }
            if (g_trunc && y < H) {
                SelectObject(dc, g_fInfo);
                SetTextColor(dc, g_th.onSurfaceVariant);
                RECT mr = {padX + Sc(12), y, W - padX - Sc(24), y + rowH};
                DrawTextW(dc, L"\u2026 and more (open the folder to see everything)", -1, &mr,
                          DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            }
            DrawScrollbar(g, W, TB, H, g_scrollY, (double)totalH, (double)viewH);
        }

    } else if (g_mode == M_PDF) {
        if (g_pages.empty()) {
            DrawCentered(dc, L"Loading\u2026", content);
        } else {
            int gap = Sc(14), viewH = H - TB;
            int total = PdfTotalHeight(W);
            double pdfSc = g_zoom * PdfBase(W);
            g_scrollY = std::clamp(g_scrollY, 0.0, std::max(0.0, (double)(total - viewH)));
            int y = TB + gap - (int)std::round(g_scrollY);
            HDC md = CreateCompatibleDC(dc);
            for (auto& p : g_pages) {
                int dw = std::max(1, (int)(p.w * pdfSc));
                int dh = std::max(1, (int)(p.h * pdfSc));
                if (y + dh > TB && y < H) {
                    int x = (W - dw) / 2 + g_panX;
                    HGDIOBJ old = SelectObject(md, p.hb);
                    if (dw == p.w && dh == p.h) {
                        BitBlt(dc, x, y, dw, dh, md, 0, 0, SRCCOPY);
                    } else {
                        SetStretchBltMode(dc, HALFTONE);
                        StretchBlt(dc, x, y, dw, dh, md, 0, 0, p.w, p.h, SRCCOPY);
                    }
                    SelectObject(md, old);
                }
                y += dh + gap;
                if (y > H) break;
            }
            DeleteDC(md);
            DrawScrollbar(g, W, TB, H, g_scrollY, total, viewH);
        }

    } else if (g_mode == M_CARD) {
        int cardW = std::min(W - Sc(48), Sc(460));
        int cardH = Sc(260);
        int cardX = (W - cardW) / 2;
        int cardY = TB + (H - TB - cardH) / 2;
        GpFillRoundRect(g, (float)cardX, (float)cardY, (float)cardW, (float)cardH,
                        (float)Sc(28), g_th.surfaceContainer);
        int cy = cardY + Sc(24);
        if (g_bmp) {
            RECT ia = {cardX + (cardW - Sc(96)) / 2, cy, cardX + (cardW + Sc(96)) / 2, cy + Sc(96)};
            DrawBitmapFit(dc, g_bmp, ia, true);
        }
        SelectObject(dc, g_fTitle);
        SetTextColor(dc, g_th.onSurface);
        RECT nr = {cardX + Sc(24), cy + Sc(108), cardX + cardW - Sc(24), cy + Sc(162)};
        DrawTextW(dc, g_name.c_str(), -1, &nr, DT_CENTER | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, g_fBody);
        SetTextColor(dc, g_th.onSurfaceVariant);
        RECT ir2 = {cardX + Sc(24), cy + Sc(168), cardX + cardW - Sc(24), cy + Sc(204)};
        DrawTextW(dc, g_info.c_str(), -1, &ir2, DT_CENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    }

    RestoreDC(dc, save);
    SelectObject(dc, oldF);

    if (roundAlpha && g_animBits) {
        uint32_t* px = (uint32_t*)g_animBits;
        size_t n = (size_t)W * H;
        for (size_t i = 0; i < n; i++) {
            if (px[i] != 0) px[i] |= 0xFF000000u;
        }
    }
}

static void DoPaint(HWND h) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(h, &ps);
    RECT rc;
    GetClientRect(h, &rc);
    int W = rc.right, H = rc.bottom;
    if (W > 0 && H > 0) {
        if (!g_bbDc || g_bbW != W || g_bbH != H) {  // persistent back buffer: no per-frame allocation
            FreeBackBuffer();
            g_bbDc = CreateCompatibleDC(hdc);
            g_bbBmp = CreateCompatibleBitmap(hdc, W, H);
            g_bbOld = SelectObject(g_bbDc, g_bbBmp);
            g_bbW = W;
            g_bbH = H;
            g_bbFull = false;
        }
        // button hover only touches the title bar: skip re-rendering (and re-resampling) the content
        bool titleOnly = g_bbFull && ps.rcPaint.bottom <= TitleH();
        RenderFrame(g_bbDc, W, H, false, titleOnly);
        if (!titleOnly) g_bbFull = true;
        int pw = ps.rcPaint.right - ps.rcPaint.left, ph = ps.rcPaint.bottom - ps.rcPaint.top;
        if (pw > 0 && ph > 0)
            BitBlt(hdc, ps.rcPaint.left, ps.rcPaint.top, pw, ph, g_bbDc, ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
    }
    EndPaint(h, &ps);
}

// ---------------------------------------------------------------------------
// Window procs
// ---------------------------------------------------------------------------

static void BeginPan(HWND h, int x, int y) {
    g_zoomActive = false;
    g_zoomT = g_zoom;
    g_panXd = g_panXT = (double)g_panX;
    g_panYd = g_panYT = (double)g_panY;
    g_panning = true;
    g_panStart = {x, y};
    g_panOrigX = g_panX;
    g_panOrigY = g_panY;
    SetCapture(h);
}

static void EndPan() {
    g_panning = false;
    ReleaseCapture();
    InvalidateRect(g_hwnd, nullptr, FALSE);
}

static bool CanPan(int y) {
    return (g_mode == M_IMAGE || g_mode == M_PDF) && y >= TitleH() && g_zoom > 1.0;
}

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_QL_TOGGLE: Toggle(); return 0;
        case WM_QL_HIDE: Hide(); return 0;
        case WM_QL_KICK: SetTimer(h, 1, 25, nullptr); return 0;
        case WM_QL_ZOOM: ApplyZoom((int)(intptr_t)w); return 0;
        case WM_QL_UNDO:
            if (g_mode == M_IMAGE && !g_strokes.empty()) {
                g_strokes.pop_back();
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_QL_COPY:
            if (g_mode == M_TEXT) CopySelection();
            return 0;
        case WM_QL_SELALL:
            if (g_mode == M_TEXT) {
                SelectAll();
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_TIMER:
            if (w == 1) { KillTimer(h, 1); Refresh(); }
            else if (w == 2) Refresh();
            else if (w == 3) VideoTick();
            else if (w == 4) {  // drag-select autoscroll
                if (!g_selecting || g_mode != M_TEXT) { KillTimer(h, 4); return 0; }
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(h, &pt);
                RECT rc;
                GetClientRect(h, &rc);
                double dy = 0.0, dx = 0.0;
                if (pt.y < TitleH()) dy = -(double)(TitleH() - pt.y) * 0.4 - 2.0;
                else if (pt.y > rc.bottom) dy = (double)(pt.y - rc.bottom) * 0.4 + 2.0;
                if (pt.x < 0) dx = (double)pt.x * 0.4 - 2.0;
                else if (pt.x > rc.right) dx = (double)(pt.x - rc.right) * 0.4 + 2.0;
                if (dy != 0.0 || dx != 0.0) {
                    g_scrollY = std::clamp(g_scrollY + dy, 0.0, ScrollMaxPixels());
                    g_scrollX = std::clamp(g_scrollX + dx, 0.0, ScrollMaxX());
                    g_scrollTarget = g_scrollY;
                    g_scrollXTarget = g_scrollX;
                    g_scrollVel = g_scrollXVel = 0.0;
                }
                g_selB = TextHit(pt.x, pt.y);
                g_hasSel = (g_selA.line != g_selB.line || g_selA.col != g_selB.col);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;

        case WM_QL_IMGFULL: {
            HBITMAP hb = (HBITMAP)l;
            if ((unsigned)w == g_gen.load() && g_mode == M_IMAGE && g_visible && !g_bmpHQ) {
                BITMAP nb = {}, ob = {};
                GetObject(hb, sizeof(nb), &nb);
                bool bigger = true;
                if (g_bmp && GetObject(g_bmp, sizeof(ob), &ob))
                    bigger = (long long)nb.bmWidth * nb.bmHeight >= (long long)ob.bmWidth * ob.bmHeight;
                if (bigger) {
                    if (g_gpImg) { delete g_gpImg; g_gpImg = nullptr; }
                    if (g_bmp) DeleteObject(g_bmp);
                    g_bmp = hb;
                    g_bmpHQ = true;
                    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
                    else InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
            }
            DeleteObject(hb);
            return 0;
        }

        case WM_QL_PDFPAGE: {
            HBITMAP hb = (HBITMAP)l;
            if ((unsigned)w == g_gen.load() && g_mode == M_PDF && g_visible) {
                BITMAP bi;
                if (GetObject(hb, sizeof(bi), &bi)) {
                    g_pages.push_back({hb, bi.bmWidth, bi.bmHeight});
                    PdfUpdateWant();
                    if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
                    else InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
            }
            DeleteObject(hb);
            return 0;
        }
        case WM_QL_PDFINFO:
            if ((unsigned)w == g_gen.load() && g_mode == M_PDF) {
                g_pdfTotal = (uint32_t)l;
                g_info += L"  \u00B7  " + std::to_wstring(g_pdfTotal) + (g_pdfTotal == 1 ? L" page" : L" pages");
                if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
                else InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_QL_PDFFAIL:
            if ((unsigned)w == g_gen.load() && g_mode == M_PDF && g_pages.empty() && g_visible)
                PdfFallback();
            return 0;

        case WM_QL_VIDEO_META:
            if ((unsigned)w == g_gen.load() && g_visible) {
                if (g_mode == M_VIDEO) VideoSetupSurface();
                else if (g_mode == M_AUDIO) AudioSetup();
            }
            return 0;
        case WM_QL_VIDEO_ENDED:
            if ((unsigned)w == g_gen.load() && (g_mode == M_VIDEO || g_mode == M_AUDIO) && g_visible) {
                g_videoPlaying = false;
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_QL_VIDEO_ERR:
            if ((unsigned)w == g_gen.load() && (g_mode == M_VIDEO || g_mode == M_AUDIO) && !g_videoFirstFrame && g_visible) {
                FreeVideo();
                if (g_bmp) {
                    g_mode = M_IMAGE;
                } else if (g_cur) {
                    g_bmp = GetThumb(g_cur.get(), Sc(128), Sc(128), SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK);
                    g_mode = M_CARD;
                }
                if (g_animMode == ANIM_OPEN) PrepareAnimBitmap();
                else InvalidateRect(h, nullptr, FALSE);
            }
            return 0;

        case WM_ERASEBKGND: return 1;
        case WM_PAINT: DoPaint(h); return 0;
        case WM_SIZE:
            if (g_animMode == ANIM_NONE) {
                LayoutHost();
                if (IsWindowVisible(h)) InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_CAPTURECHANGED:
            g_resizing = false;
            g_annDrawing = false;
            g_panning = false;
            g_videoScrubbing = false;
            g_selecting = false;
            KillTimer(h, 4);
            return 0;
        case WM_SETCURSOR: {
            if (LOWORD(l) == HTCLIENT) {
                POINT pt;
                GetCursorPos(&pt);
                ScreenToClient(h, &pt);
                RECT rc;
                GetClientRect(h, &rc);
                int e = g_resizing ? g_resEdge : (g_animMode == ANIM_NONE ? EdgeHit(pt.x, pt.y, rc.right, rc.bottom) : 0);
                LPCWSTR cur = nullptr;
                if (e == 1 || e == 2) cur = IDC_SIZEWE;
                else if (e == 4 || e == 8) cur = IDC_SIZENS;
                else if (e == 5 || e == 10) cur = IDC_SIZENWSE;
                else if (e == 6 || e == 9) cur = IDC_SIZENESW;
                else if (g_mode == M_TEXT && pt.y >= TitleH() && pt.x >= TextGutterW()) cur = IDC_IBEAM;
                else if (g_panning) cur = IDC_SIZEALL;
                if (cur) {
                    SetCursor(LoadCursorW(nullptr, cur));
                    return TRUE;
                }
            }
            break;
        }
        case WM_NCHITTEST: {
            POINT pt = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ScreenToClient(h, &pt);
            RECT rc;
            GetClientRect(h, &rc);
            if (g_animMode == ANIM_NONE && EdgeHit(pt.x, pt.y, rc.right, rc.bottom)) return HTCLIENT;  // resize zone
            if (pt.y >= 0 && pt.y < TitleH()) {
                if (pt.x < BackBtnW()) return HTCLIENT;
                if (pt.x >= rc.right - Sc(52)) return HTCLIENT;
                return HTCAPTION;
            }
            return HTCLIENT;
        }
        case WM_MOUSEMOVE: {
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            if (g_resizing) {
                POINT cp;
                GetCursorPos(&cp);
                int dx = cp.x - g_resStart.x, dy = cp.y - g_resStart.y;
                RECT r = g_resRect;
                if (g_resEdge & 1) r.left += dx;
                if (g_resEdge & 2) r.right += dx;
                if (g_resEdge & 4) r.top += dy;
                if (g_resEdge & 8) r.bottom += dy;
                int minW = Sc(420), minH = Sc(300);
                if (r.right - r.left < minW) { if (g_resEdge & 1) r.left = r.right - minW; else r.right = r.left + minW; }
                if (r.bottom - r.top < minH) { if (g_resEdge & 4) r.top = r.bottom - minH; else r.bottom = r.top + minH; }
                SetWindowPos(h, nullptr, r.left, r.top, r.right - r.left, r.bottom - r.top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
                g_targetX = r.left;
                g_targetY = r.top;
                g_targetW = r.right - r.left;
                g_targetH = r.bottom - r.top;
                return 0;
            }
            if (g_annDrawing && g_mode == M_IMAGE && g_bmp && !g_strokes.empty()) {
                RECT rc;
                GetClientRect(h, &rc);
                RECT imgArea = {0, TitleH(), rc.right, rc.bottom - Sc(66)};
                RECT ir = {};
                if (GetImageRect(g_bmp, imgArea, false, g_zoom, g_panX, g_panY, &ir)) {
                    float iw = (float)std::max<LONG>(1, ir.right - ir.left);
                    float ih = (float)std::max<LONG>(1, ir.bottom - ir.top);
                    float u = std::clamp((x - ir.left) / iw, 0.0f, 1.0f);
                    float v = std::clamp((y - ir.top) / ih, 0.0f, 1.0f);
                    auto& pts = g_strokes.back().pts;
                    if (pts.empty() || std::hypot((u - pts.back().X) * iw, (v - pts.back().Y) * ih) >= 1.5f) {
                        pts.push_back({u, v});
                        InvalidateRect(h, nullptr, FALSE);
                    }
                }
                return 0;
            }
            if (g_panning) {
                g_panXT = g_panOrigX + (x - g_panStart.x);
                g_panYT = g_panOrigY + (y - g_panStart.y);
                if (g_mode == M_IMAGE) {
                    RECT area;
                    ImageArea(&area);
                    ClampPanTarget(area);
                }
                g_panXd = g_panXT;
                g_panYd = g_panYT;
                g_panX = (int)std::lround(g_panXd);
                g_panY = (int)std::lround(g_panYd);
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if ((g_mode == M_VIDEO || g_mode == M_AUDIO) && g_videoScrubbing) {
                RECT rc;
                GetClientRect(h, &rc);
                VideoSeekFromX(x, rc.right, rc.bottom);
                return 0;
            }
            if (g_selecting && g_mode == M_TEXT) {
                g_selB = TextHit(x, y);
                g_hasSel = (g_selA.line != g_selB.line || g_selA.col != g_selB.col);
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            RECT rc;
            GetClientRect(h, &rc);
            if (!g_trackingMouse) {
                TRACKMOUSEEVENT tme = {sizeof(tme), TME_LEAVE, h, 0};
                TrackMouseEvent(&tme);
                g_trackingMouse = true;
            }
            int hb = 0;
            if (y >= 0 && y < TitleH()) {
                if (x < BackBtnW()) hb = 1;
                else if (x >= rc.right - Sc(52)) hb = 2;
            }
            if (hb != g_hoverBtn) {
                g_hoverBtn = hb;
                RECT tb = {0, 0, rc.right, TitleH()};
                InvalidateRect(h, &tb, FALSE);
            }
            if (g_mode == M_FOLDER) {
                int hit = FolderHitTest(x, y);
                if (hit != g_folderHover) {
                    g_folderHover = hit;
                    InvalidateRect(h, nullptr, FALSE);
                }
            }
            return 0;
        }
        case WM_MOUSELEAVE: {
            g_trackingMouse = false;
            bool inv = false;
            if (g_folderHover != -1) { g_folderHover = -1; inv = true; }
            if (g_hoverBtn != 0) {
                g_hoverBtn = 0;
                RECT rc;
                GetClientRect(h, &rc);
                RECT tb = {0, 0, rc.right, TitleH()};
                InvalidateRect(h, &tb, FALSE);
            }
            if (inv) InvalidateRect(h, nullptr, FALSE);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            RECT rc;
            GetClientRect(h, &rc);
            if (g_animMode == ANIM_NONE) {
                int e = EdgeHit(x, y, rc.right, rc.bottom);
                if (e) {
                    g_resizing = true;
                    g_resEdge = e;
                    GetCursorPos(&g_resStart);
                    GetWindowRect(h, &g_resRect);
                    SetCapture(h);
                    return 0;
                }
            }
            if (g_mode == M_IMAGE && y >= TitleH()) {
                int dl, dt, dr, db;
                AnnDockBounds(rc.right, rc.bottom, &dl, &dt, &dr, &db);
                if (y >= dt && y <= db && x >= dl && x <= dr) {
                    if (x >= dl + Sc(8) && x <= dl + Sc(84)) {
                        g_annActive = !g_annActive;
                        InvalidateRect(h, nullptr, FALSE);
                    } else if (x >= dl + Sc(94) && x < dl + Sc(226)) {
                        int swSz = Sc(20), swGap = Sc(6);
                        int idx = (x - (dl + Sc(94))) / (swSz + swGap);
                        if (idx >= 0 && idx < 5) {
                            g_annColor = kAnnPalette[idx];
                            g_annActive = true;
                            InvalidateRect(h, nullptr, FALSE);
                        }
                    } else if (x >= dl + Sc(230) && x <= dl + Sc(276)) {
                        if (!g_strokes.empty()) {
                            g_strokes.pop_back();
                            InvalidateRect(h, nullptr, FALSE);
                        }
                    } else if (x >= dl + Sc(280) && x <= dl + Sc(326)) {
                        if (!g_strokes.empty()) {
                            g_strokes.clear();
                            InvalidateRect(h, nullptr, FALSE);
                        }
                    }
                    return 0;
                }
                bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                if (g_annActive && g_bmp && !shift) {  // Shift + drag pans instead of drawing
                    RECT imgArea = {0, TitleH(), rc.right, rc.bottom - Sc(66)};
                    RECT ir = {};
                    if (GetImageRect(g_bmp, imgArea, false, g_zoom, g_panX, g_panY, &ir)) {
                        float iw = (float)std::max<LONG>(1, ir.right - ir.left);
                        float ih = (float)std::max<LONG>(1, ir.bottom - ir.top);
                        float u = std::clamp((x - ir.left) / iw, 0.0f, 1.0f);
                        float v = std::clamp((y - ir.top) / ih, 0.0f, 1.0f);
                        g_strokes.push_back({g_annColor, 3.5f, {{u, v}}});
                        g_annDrawing = true;
                        SetCapture(h);
                        InvalidateRect(h, nullptr, FALSE);
                    }
                    return 0;
                }
            }
            if (CanPan(y)) {
                BeginPan(h, x, y);
                return 0;
            }
            if ((g_mode == M_VIDEO || g_mode == M_AUDIO) && y >= TitleH()) {
                int dl, dt, dr, db;
                VideoDockBounds(rc.right, rc.bottom, &dl, &dt, &dr, &db);
                if (y >= dt && y <= db && x >= dl && x <= dr) {
                    if (x < dl + Sc(56)) {
                        VideoTogglePlay();
                    } else if (x >= dr - Sc(52)) {
                        VideoToggleMute();
                    } else if (x >= dl + Sc(64) && x <= dr - Sc(168)) {
                        g_videoScrubbing = true;
                        SetCapture(h);
                        VideoSeekFromX(x, rc.right, rc.bottom);
                    }
                } else {
                    VideoTogglePlay();
                }
                return 0;
            }
            if (g_mode == M_TEXT && y >= TitleH() && !g_lines.empty()) {
                TextPos p = TextHit(x, y);
                if (x < TextGutterW()) {  // gutter click selects the whole line
                    g_selA = {p.line, 0};
                    g_selB = {p.line, (int)g_lines[p.line].size()};
                    g_hasSel = g_selB.col > 0;
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                if ((GetKeyState(VK_SHIFT) & 0x8000) != 0) g_selB = p;
                else g_selA = g_selB = p;
                g_hasSel = (g_selA.line != g_selB.line || g_selA.col != g_selB.col);
                g_selecting = true;
                SetCapture(h);
                SetTimer(h, 4, 16, nullptr);
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if (g_mode == M_FOLDER && y >= TitleH()) {
                int hit = FolderHitTest(x, y);
                if (hit != g_folderSel) {
                    g_folderSel = hit;
                    InvalidateRect(h, nullptr, FALSE);
                }
                return 0;
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (g_resizing) {
                g_resizing = false;
                ReleaseCapture();
                RECT r;
                GetWindowRect(h, &r);
                g_userW = r.right - r.left;  // remembered for the next previews
                g_userH = r.bottom - r.top;
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if (g_annDrawing) {
                g_annDrawing = false;
                ReleaseCapture();
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            if (g_selecting) {
                g_selecting = false;
                KillTimer(h, 4);
                ReleaseCapture();
                return 0;
            }
            if (g_panning) {
                EndPan();
                return 0;
            }
            if (g_videoScrubbing) {
                g_videoScrubbing = false;
                ReleaseCapture();
                return 0;
            }
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            RECT rc;
            GetClientRect(h, &rc);
            if (y < TitleH()) {
                if (x < BackBtnW()) NavigateBack();
                else if (x >= rc.right - Sc(52)) Hide();
            }
            return 0;
        }
        case WM_LBUTTONDBLCLK: {
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            if (y >= TitleH()) {
                if (g_mode == M_IMAGE || g_mode == M_PDF) {
                    if (g_mode == M_IMAGE && g_annActive) return 0;
                    ApplyZoom(0);
                    return 0;
                }
                if (g_mode == M_TEXT && !g_lines.empty() && x >= TextGutterW()) {
                    SelectWordAt(TextHit(x, y));
                    InvalidateRect(h, nullptr, FALSE);
                    return 0;
                }
                if (g_mode == M_FOLDER) {
                    int hit = FolderHitTest(x, y);
                    if (hit >= 0) {
                        if (g_isZip) {
                            OpenPath(g_path);
                        } else {
                            const Entry& e = g_entries[hit];
                            std::wstring fullPath = JoinPath(g_path, e.name);
                            if (e.dir) NavigateToPath(fullPath, hit);
                            else OpenPath(fullPath);
                        }
                    }
                }
            }
            return 0;
        }
        case WM_MBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            if (CanPan(y)) BeginPan(h, x, y);
            return 0;
        }
        case WM_MBUTTONUP: {
            if (g_panning) { EndPan(); return 0; }
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            if (g_mode == M_FOLDER && !g_isZip && y >= TitleH()) {
                int hit = FolderHitTest(x, y);
                if (hit >= 0) {
                    std::wstring fullPath = JoinPath(g_path, g_entries[hit].name);
                    NavigateToPath(fullPath, hit);
                }
            }
            return 0;
        }
        case WM_XBUTTONUP:
        case WM_NCXBUTTONUP: {
            WORD xb = GET_XBUTTON_WPARAM(w);
            if (xb == XBUTTON1) { NavigateBack(); return TRUE; }
            if (xb == XBUTTON2) { NavigateForward(); return TRUE; }
            break;
        }
        case WM_APPCOMMAND: {
            short cmd = GET_APPCOMMAND_LPARAM(l);
            if (cmd == APPCOMMAND_BROWSER_BACKWARD) { NavigateBack(); return TRUE; }
            if (cmd == APPCOMMAND_BROWSER_FORWARD) { NavigateForward(); return TRUE; }
            break;
        }
        case WM_RBUTTONUP: {
            if (g_panning) { EndPan(); return 0; }
            int x = GET_X_LPARAM(l), y = GET_Y_LPARAM(l);
            if (g_mode == M_TEXT && y >= TitleH()) {
                HMENU menu = CreatePopupMenu();
                if (menu) {
                    AppendMenuW(menu, MF_STRING | (g_hasSel.load() ? 0 : MF_GRAYED), ID_CTX_COPYSEL, L"Copy");
                    AppendMenuW(menu, MF_STRING, ID_CTX_SELALL, L"Select all");
                    POINT pt = {x, y};
                    ClientToScreen(h, &pt);
                    SetForegroundWindow(h);
                    UINT cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY,
                                              pt.x, pt.y, 0, h, nullptr);
                    DestroyMenu(menu);
                    if (cmd == ID_CTX_COPYSEL) CopySelection();
                    else if (cmd == ID_CTX_SELALL) {
                        SelectAll();
                        InvalidateRect(h, nullptr, FALSE);
                    }
                }
                return 0;
            }
            if (g_mode == M_FOLDER && !g_isZip && y >= TitleH()) {
                int hit = FolderHitTest(x, y);
                if (hit >= 0) {
                    POINT pt = {x, y};
                    ClientToScreen(h, &pt);
                    ShowFolderContextMenu(hit, pt);
                }
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int d = GET_WHEEL_DELTA_WPARAM(w);
            WORD keys = GET_KEYSTATE_WPARAM(w);
            POINT pt = {GET_X_LPARAM(l), GET_Y_LPARAM(l)};
            ScreenToClient(h, &pt);
            if (g_mode == M_IMAGE) {  // plain wheel zooms toward the cursor, no Ctrl needed
                if (pt.y >= TitleH()) ApplyZoom(d > 0 ? 1 : -1, &pt, std::pow(1.2, d / 120.0));
                return 0;
            }
            if (keys & MK_CONTROL) {
                ApplyZoom(d > 0 ? 1 : -1);
                return 0;
            }
            if (g_mode == M_TEXT && (keys & MK_SHIFT)) {  // Shift + wheel scrolls sideways
                g_scrollXTarget = std::clamp(g_scrollXTarget - (double)d * Sc(96) / 120.0, 0.0, ScrollMaxX());
                KickScroll();
                return 0;
            }
            if (g_mode == M_TEXT || g_mode == M_FOLDER || g_mode == M_PDF) {
                double step = (g_mode == M_PDF) ? (double)Sc(120) : (double)Sc(96);
                double maxPx = ScrollMaxPixels();
                g_scrollTarget = std::clamp(g_scrollTarget - (double)d * step / 120.0, 0.0, maxPx);
                KickScroll();
                if (g_mode == M_PDF) PdfUpdateWant();
            }
            return 0;
        }
        case WM_MOUSEHWHEEL: {
            int d = GET_WHEEL_DELTA_WPARAM(w);
            if (g_mode == M_TEXT) {
                g_scrollXTarget = std::clamp(g_scrollXTarget + (double)d * Sc(96) / 120.0, 0.0, ScrollMaxX());
                KickScroll();
            }
            return 0;
        }
    }
    return DefWindowProcW(h, m, w, l);
}

static LRESULT CALLBACK HostProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_XBUTTONUP) {
        WORD xb = GET_XBUTTON_WPARAM(w);
        if (xb == XBUTTON1) { NavigateBack(); return TRUE; }
        if (xb == XBUTTON2) { NavigateForward(); return TRUE; }
    }
    if (m == WM_ERASEBKGND) {
        RECT rc;
        GetClientRect(h, &rc);
        FillRectColor((HDC)w, rc, g_th.surface);
        return 1;
    }
    return DefWindowProcW(h, m, w, l);
}

// ---------------------------------------------------------------------------
// Keyboard hook (own thread, never blocks on preview work)
// ---------------------------------------------------------------------------

static bool FgIsOurProcess() {
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

static bool ExplorerListFocused() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    DWORD tid = GetWindowThreadProcessId(fg, &pid);
    if (pid != GetCurrentProcessId()) return false;
    WCHAR c[64] = {};
    GetClassNameW(fg, c, 64);
    if (wcscmp(c, L"CabinetWClass") && wcscmp(c, L"Progman") && wcscmp(c, L"WorkerW")) return false;
    GUITHREADINFO gi;
    gi.cbSize = sizeof(gi);
    if (!GetGUIThreadInfo(tid, &gi) || !gi.hwndFocus) return false;
    GetClassNameW(gi.hwndFocus, c, 64);
    return !wcscmp(c, L"DirectUIHWND") || !wcscmp(c, L"SysListView32");
}

static bool CursorOverPreview() {
    POINT p;
    if (!GetCursorPos(&p)) return false;
    return WindowFromPoint(p) == g_hwnd;
}

static LRESULT CALLBACK LowLevelKeyboardProc(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && g_hwnd) {
        auto* k = (KBDLLHOOKSTRUCT*)lp;
        if (!(k->flags & LLKHF_INJECTED)) {
            bool down = (wp == WM_KEYDOWN || wp == WM_SYSKEYDOWN);
            bool up = (wp == WM_KEYUP || wp == WM_SYSKEYUP);
            bool vis = g_visible.load();
            if (k->vkCode == VK_SPACE) {
                if (up && g_spaceSwallowed) { g_spaceSwallowed = false; return 1; }
                if (down) {
                    if (g_spaceSwallowed) return 1;  // auto-repeat
                    bool mods = (GetAsyncKeyState(VK_CONTROL) | GetAsyncKeyState(VK_MENU) |
                                 GetAsyncKeyState(VK_SHIFT) | GetAsyncKeyState(VK_LWIN) |
                                 GetAsyncKeyState(VK_RWIN)) & 0x8000;
                    if (!mods && (vis ? FgIsOurProcess() : ExplorerListFocused())) {
                        g_spaceSwallowed = true;
                        PostMessageW(g_hwnd, WM_QL_TOGGLE, 0, 0);
                        return 1;
                    }
                }
            } else if (down && vis) {
                bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
                if (ctrl && FgIsOurProcess()) {
                    if (k->vkCode == VK_OEM_PLUS || k->vkCode == VK_ADD) {
                        PostMessageW(g_hwnd, WM_QL_ZOOM, 1, 0);
                        return 1;
                    }
                    if (k->vkCode == VK_OEM_MINUS || k->vkCode == VK_SUBTRACT) {
                        PostMessageW(g_hwnd, WM_QL_ZOOM, (WPARAM)-1, 0);
                        return 1;
                    }
                    if (k->vkCode == '0' || k->vkCode == VK_NUMPAD0) {
                        PostMessageW(g_hwnd, WM_QL_ZOOM, 0, 0);
                        return 1;
                    }
                    if (k->vkCode == 'Z') {
                        PostMessageW(g_hwnd, WM_QL_UNDO, 0, 0);
                        return 1;
                    }
                    if (k->vkCode == 'C' && g_hasSel.load()) {  // copy selected preview text, not the file
                        PostMessageW(g_hwnd, WM_QL_COPY, 0, 0);
                        return 1;
                    }
                    if (k->vkCode == 'A' && g_mode == M_TEXT && CursorOverPreview()) {
                        PostMessageW(g_hwnd, WM_QL_SELALL, 0, 0);
                        return 1;
                    }
                }
                switch (k->vkCode) {
                    case VK_ESCAPE:
                        if (FgIsOurProcess()) {
                            PostMessageW(g_hwnd, WM_QL_HIDE, 0, 0);
                            return 1;
                        }
                        break;
                    case VK_RETURN:
                        PostMessageW(g_hwnd, WM_QL_HIDE, 0, 0);
                        break;
                    case VK_UP: case VK_DOWN: case VK_LEFT: case VK_RIGHT:
                    case VK_HOME: case VK_END: case VK_PRIOR: case VK_NEXT:
                        PostMessageW(g_hwnd, WM_QL_KICK, 0, 0);
                        break;
                }
            }
        }
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

static DWORD WINAPI HookThread(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);  // create queue
    g_hookTid = GetCurrentThreadId();
    g_hook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandleW(nullptr), 0);
    SetEvent(g_hookReady);
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (g_hook) UnhookWindowsHookEx(g_hook);
    g_hook = nullptr;
    return 0;
}

// ---------------------------------------------------------------------------
// UI thread
// ---------------------------------------------------------------------------

static DWORD WINAPI UiThread(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);  // frames must finish inside one refresh
    MFStartup(MF_VERSION, MFSTARTUP_NOSOCKET);
    ULONG_PTR gpToken = 0;
    Gdiplus::GdiplusStartupInput gpIn;
    Gdiplus::GdiplusStartup(&gpToken, &gpIn, nullptr);
    QueryPerformanceFrequency(&g_qpcFreq);

    HINSTANCE inst = GetModuleHandleW(nullptr);
    g_dpi = (int)GetDpiForSystem();
    g_fTitle = MakeFont(L"Segoe UI", 12, FW_SEMIBOLD);
    g_fInfo = MakeFont(L"Segoe UI", 9, FW_MEDIUM);
    g_fBody = MakeFont(L"Segoe UI", 10, FW_NORMAL);
    g_fBodyBold = MakeFont(L"Segoe UI", 10, FW_SEMIBOLD);
    g_fMono = MakeFont(L"Consolas", g_textPt, FW_NORMAL);
    UpdateTextMetrics();
    GpuInit();  // warm-up (D3D device + DirectComposition target)
    CoCreateInstance(kClsidUIA, nullptr, CLSCTX_INPROC_SERVER, kIidUIA, (void**)g_uia.put());  // warm-up
    g_pdfEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);

    WNDCLASSW wc = {};
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kWndClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&wc);
    WNDCLASSW hc = {};
    hc.lpfnWndProc = HostProc;
    hc.hInstance = inst;
    hc.lpszClassName = kHostClass;
    hc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassW(&hc);

    HWND w = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE, kWndClass, L"QuickLook",
                             WS_POPUP | WS_CLIPCHILDREN, 0, 0, 900, 600, nullptr, nullptr, inst, nullptr);
    g_host = CreateWindowExW(0, kHostClass, L"", WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, 0, 0, 10, 10,
                             w, nullptr, inst, nullptr);
    g_hwnd = w;
    if (g_hwnd) {
        DWORD corner = 2;  // DWMWCP_ROUND
        DwmSetWindowAttribute(g_hwnd, 33, &corner, sizeof(corner));
        MARGINS mg = {1, 1, 1, 1};
        DwmExtendFrameIntoClientArea(g_hwnd, &mg);  // drop shadow
        LoadTheme();

        g_hookReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        g_hookThread = CreateThread(nullptr, 0, HookThread, nullptr, 0, nullptr);
        WaitForSingleObject(g_hookReady, 3000);

        MSG msg;
        for (;;) {
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) goto done_loop;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (g_animMode != ANIM_NONE || g_scrollActive || g_zoomActive || g_navActive) {
                bool paint = false;
                UpdateFrameClock();
                if (g_animMode != ANIM_NONE) AnimTick();
                if (g_scrollActive && ScrollTick()) paint = true;
                if (g_zoomActive && ZoomTick()) paint = true;
                if (g_navActive && NavTick()) paint = true;
                if (paint && g_animMode == ANIM_NONE && g_visible.load())
                    RedrawWindow(g_hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
                g_frameClockOn = false;
                if (g_animMode != ANIM_NONE || g_scrollActive || g_zoomActive || g_navActive) {
                    if (FAILED(DwmFlush())) Sleep(4);
                }
            } else {
                if (!GetMessageW(&msg, nullptr, 0, 0)) break;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
        }
    done_loop:

        // shutdown
        if (g_hookThread) {
            PostThreadMessageW(g_hookTid, WM_QUIT, 0, 0);
            WaitForSingleObject(g_hookThread, 3000);
            CloseHandle(g_hookThread);
            g_hookThread = nullptr;
        }
        if (g_hookReady) { CloseHandle(g_hookReady); g_hookReady = nullptr; }
        g_visible = false;
        FinishHide();  // also cancels PDF workers & video
        g_uia.reset();
        GpuShutdown();
        for (int i = 0; i < 300 && g_workers.load() > 0; i++) Sleep(10);
        Sleep(30);
        DestroyWindow(g_hwnd);
    }
    g_hwnd = nullptr;
    g_host = nullptr;
    UnregisterClassW(kWndClass, inst);
    UnregisterClassW(kHostClass, inst);
    DeleteObject(g_fTitle); DeleteObject(g_fInfo); DeleteObject(g_fBody); DeleteObject(g_fBodyBold); DeleteObject(g_fMono);
    if (g_pdfEvent) { CloseHandle(g_pdfEvent); g_pdfEvent = nullptr; }
    Gdiplus::GdiplusShutdown(gpToken);
    MFShutdown();
    CoUninitialize();
    return 0;
}

// ---------------------------------------------------------------------------
// Windhawk entry points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    LoadSettings();
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, &g_uiTid);
    return g_uiThread != nullptr;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    g_userW = g_userH = 0;  // size setting changed: forget the manually resized size
}

void Wh_ModUninit() {
    if (g_uiThread) {
        PostThreadMessageW(g_uiTid, WM_QUIT, 0, 0);
        WaitForSingleObject(g_uiThread, 8000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
}

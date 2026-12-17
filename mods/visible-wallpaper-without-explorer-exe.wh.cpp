// ==WindhawkMod==
// @id              visible-wallpaper-without-explorer-exe
// @name            Visible Wallpaper without explorer.exe
// @description     Restores the behavior of Windows 7 and prior where the wallpaper will still be shown even without explorer.exe
// @version         2.0
// @author          RandomGuy5747
// @github          https://github.com/RandomGuy5747
// @include         dwm.exe
// @include         explorer.exe
// @include         sihost.exe
// @compilerOptions -lgdi32 -lole32 -lshcore -lshlwapi -ladvapi32 -fms-extensions
// @architecture    x86-64
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Visible Wallpaper without explorer.exe

This mod restores the behavior of Windows 7 and prior where the wallpaper will still be shown even without explorer.exe. I don't know why somebody needs a mod like this, maybe for transformations or something similar.

This version (2.0) has been completely rewritten to show the wallpaper at shutdown/logoff, support solid color wallpapers and also make it appear instantly.

**What you need to know:** to make this mod work properly, you need to add dwm.exe to the Windhawk inclusion list.

Screenshot:

![preview](https://raw.githubusercontent.com/RandomGuy5747/windhawk-preview/refs/heads/main/preview2.PNG)
*/
// ==/WindhawkModReadme==

#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <sddl.h>
#include <shellscalingapi.h>
#include <shlwapi.h>
#include <strsafe.h>
#include <wincodec.h>

// Named here so the link does not depend on which uuid library ships
static const GUID c_CLSID_WICImagingFactory =
    { 0xcacaf262, 0x9370, 0x4615,
      { 0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a } };
static const GUID c_IID_IWICImagingFactory =
    { 0xec5ec8a9, 0xc395, 0x4314,
      { 0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70 } };
static const GUID c_GUID_WICPixelFormat32bppBGR =
    { 0x6fddc324, 0x4e03, 0x4bfe,
      { 0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x0e } };
static const GUID c_GUID_WICPixelFormat32bppBGRA =
    { 0x6fddc324, 0x4e03, 0x4bfe,
      { 0xb1, 0x85, 0x3d, 0x77, 0x76, 0x8d, 0xc9, 0x0f } };

// The linker hands this out, it names this dll and not the host exe
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define MOD_HINST ((HINSTANCE)&__ImageBase)

#ifdef _WIN64
#   define THISCALL  __cdecl
#   define STHISCALL L"__cdecl"
#else
#   define THISCALL  __thiscall
#   define STHISCALL L"__thiscall"
#endif

//---Fixed default behavior----------------------------------

// The shell numbers its layouts, and these two are the ones that scale
#define WP_STRETCH_POS 2
#define WP_FIT_POS     3
#define WP_FILL_POS    4
#define WP_SPAN_POS    5

constexpr bool g_fWin7Layout     = true;
constexpr bool g_fWatermark      = true;
constexpr bool g_fClearCache     = true;
constexpr bool g_fKeepBg         = true;
constexpr bool g_fFollowChanges  = true;
constexpr bool g_fExclSecDesk    = true;

BOOL g_fIsExplorer = FALSE;
BOOL g_fIsDwm      = FALSE;

//---Explorer layout----------------------------------------

// Windows 7 sized the one bitmap against the primary screen only
void PrimaryMonitorRect(RECT *prc)
{
    prc->left   = 0;
    prc->top    = 0;
    prc->right  = GetSystemMetrics(SM_CXSCREEN);
    prc->bottom = GetSystemMetrics(SM_CYSCREEN);
}

struct MonitorMatch
{
    RECT rc;
    BOOL fHit;
};

BOOL CALLBACK MatchMonitor(HMONITOR hMon, HDC hdc, LPRECT prc,
                           LPARAM lParam)
{
    MonitorMatch *pm = (MonitorMatch *)lParam;

    UNREFERENCED_PARAMETER(hMon);
    UNREFERENCED_PARAMETER(hdc);

    if (EqualRect(prc, &pm->rc))
    {
        pm->fHit = TRUE;
        return FALSE;
    }
    return TRUE;
}

// The preview in Personalization goes through the same two calls
// It passes a thumbnail box, so only a real screen may be rewritten
BOOL RectIsAMonitor(const RECT *prc)
{
    MonitorMatch m;

    m.rc   = *prc;
    m.fHit = FALSE;
    EnumDisplayMonitors(nullptr, nullptr, MatchMonitor, (LPARAM)&m);
    return m.fHit;
}

typedef void (THISCALL *DetermineImageScale_t)(void *, const RECT *, int,
                                               bool, UINT *, UINT *);
typedef void (THISCALL *GetOffsetAndTileMode_t)(void *, const RECT *,
                                                const BITMAP *, int, bool,
                                                int *, int *);

DetermineImageScale_t  DetermineImageScale_orig  = nullptr;
GetOffsetAndTileMode_t GetOffsetAndTileMode_orig = nullptr;

void THISCALL DetermineImageScale_hook(void *pThis, const RECT *prc,
                                       int nPos, bool fForceFill,
                                       UINT *pcx, UINT *pcy)
{
    RECT rcPrimary;

    // Span is a Windows 8 layout, there is no Windows 7 rule to restore
    if (g_fWin7Layout && prc
        && (nPos == WP_STRETCH_POS || nPos == WP_FIT_POS
            || nPos == WP_FILL_POS)
        && RectIsAMonitor(prc))
    {
        PrimaryMonitorRect(&rcPrimary);
        prc = &rcPrimary;
    }

    DetermineImageScale_orig(pThis, prc, nPos, fForceFill, pcx, pcy);
}

void THISCALL GetOffsetAndTileMode_hook(void *pThis, const RECT *prc,
                                        const BITMAP *pbm, int nPos,
                                        bool fFlag, int *px, int *py)
{
    GetOffsetAndTileMode_orig(pThis, prc, pbm, nPos, fFlag, px, py);

    if (!prc || !pbm || !px || !py || nPos == WP_SPAN_POS)
        return;

    int cx = prc->right - prc->left;
    int cy = prc->bottom - prc->top;

    // Windows 7 centred every layout it scaled, tile alone starts at zero
    if (g_fWin7Layout
        && (nPos == WP_STRETCH_POS || nPos == WP_FIT_POS
            || nPos == WP_FILL_POS))
    {
        *px = (cx - pbm->bmWidth) / 2;
        *py = (cy - pbm->bmHeight) / 2;
        return;
    }

}

void InstallLayoutHooks(void)
{
    HMODULE hShell = LoadLibraryW(L"shell32.dll");
    if (!hShell)
    {
        Wh_Log(L"shell32 did not load, the layout stays Windows 8");
        return;
    }

    WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {
            {
                L"private: void " STHISCALL
                L" CWallpaperRenderer::_DetermineImageScale(struct tagRECT "
                L"const *,enum DESKTOP_WALLPAPER_POSITION,bool,unsigned "
                L"int *,unsigned int *)const ",
                L"?_DetermineImageScale@CWallpaperRenderer@@AEBAXPEBUtag"
                L"RECT@@W4DESKTOP_WALLPAPER_POSITION@@_NPEAI3@Z"
            },
            (void **)&DetermineImageScale_orig,
            (void *)DetermineImageScale_hook,
            true
        },
        {
            {
                L"private: void " STHISCALL
                L" CWallpaperRenderer::_GetOffsetAndTileMode(struct tagRECT "
                L"const *,struct tagBITMAP const *,enum "
                L"DESKTOP_WALLPAPER_POSITION,bool,int *,int *)const ",
                L"?_GetOffsetAndTileMode@CWallpaperRenderer@@AEBAXPEBUtag"
                L"RECT@@PEBUtagBITMAP@@W4DESKTOP_WALLPAPER_POSITION@@_NPEAH4@Z"
            },
            (void **)&GetOffsetAndTileMode_orig,
            (void *)GetOffsetAndTileMode_hook,
            true
        }
    };

    WindhawkUtils::HookSymbols(hShell, shell32DllHooks, ARRAYSIZE(shell32DllHooks));

    if (!GetOffsetAndTileMode_orig)
        Wh_Log(L"Layout offset not hooked, a filled picture rides high");
    if (!DetermineImageScale_orig)
        Wh_Log(L"Layout scale not hooked, every screen sizes on its own");
}

// The desktop keeps a finished bitmap, so a wallpaper change needs a fresh paint
// A null path makes the kernel reread the registry and notify the shell
void RepaintShellDesktop(void)
{
    SystemParametersInfoW(SPI_SETDESKWALLPAPER, 0, nullptr, 0);
}

//---Shell32 watermark--------------------------------------

// Windows 10 paints the watermark from shell32, not from the kernel
// CWallpaperRenderer::PaintMonitor calls it right after the picture blit
typedef bool (*WantWatermark_t)(void);
typedef void (*PaintWatermark3_t)(HDC, const RECT *, HFONT);
typedef void (*PaintWatermark4_t)(HDC, const RECT *, HFONT, bool);

WantWatermark_t   WantWatermark_fn   = nullptr;
PaintWatermark3_t PaintWatermark3_fn = nullptr;
PaintWatermark4_t PaintWatermark4_fn = nullptr;

// 24H2 dropped s_PaintWatermark and kept s_DesktopBuildPaint, one bool wider
// The bool is buffered alpha, PaintMonitor passes false, so we match that
void ResolveWatermark(void)
{
    HMODULE hShell = LoadLibraryW(L"shell32.dll");
    if (!hShell)
        return;

    WindhawkUtils::SYMBOL_HOOK shell32DllHooks[] = {
        {
            {
                L"public: static bool __cdecl "
                L"CDesktopWatermark::s_WantWatermark(void)",
                L"?s_WantWatermark@CDesktopWatermark@@SA_NXZ"
            },
            (void **)&WantWatermark_fn,
            nullptr,
            true
        },
        {
            {
                L"public: static void __cdecl "
                L"CDesktopWatermark::s_PaintWatermark(struct HDC__ *,"
                L"struct tagRECT const *,struct HFONT__ *)",
                L"?s_PaintWatermark@CDesktopWatermark@@SAXPEAUHDC__@@"
                L"PEBUtagRECT@@PEAUHFONT__@@@Z"
            },
            (void **)&PaintWatermark3_fn,
            nullptr,
            true
        },
        {
            {
                L"private: static void __cdecl "
                L"CDesktopWatermark::s_DesktopBuildPaint(struct HDC__ *,"
                L"struct tagRECT const *,struct HFONT__ *,bool)",
                L"?s_DesktopBuildPaint@CDesktopWatermark@@CAXPEAUHDC__@@"
                L"PEBUtagRECT@@PEAUHFONT__@@_N@Z"
            },
            (void **)&PaintWatermark4_fn,
            nullptr,
            true
        }
    };

    WindhawkUtils::HookSymbols(hShell, shell32DllHooks, ARRAYSIZE(shell32DllHooks));

    if (!WantWatermark_fn || (!PaintWatermark3_fn && !PaintWatermark4_fn))
        Wh_Log(L"Watermark symbols not read, the held desktop shows none");
}

//---Wallpaper settings-------------------------------------

// The five Windows 7 layouts plus Span, which Windows 8 added
enum WpPos { WP_CENTER, WP_TILE, WP_STRETCH, WP_FIT, WP_FILL, WP_SPAN };

struct WpState
{
    WCHAR    szPath[MAX_PATH];
    FILETIME ftWrite;
    int      nPos;
    COLORREF crBack;
};

BOOL ReadDesktopValue(PCWSTR pszName, PWSTR pszOut, DWORD cchOut)
{
    pszOut[0] = 0;

    DWORD cb = cchOut * sizeof(WCHAR);
    return ERROR_SUCCESS == RegGetValueW(HKEY_CURRENT_USER,
        L"Control Panel\\Desktop", pszName, RRF_RT_REG_SZ, nullptr,
        pszOut, &cb);
}

// TileWallpaper wins over WallpaperStyle, which is how the shell reads it
int ReadWallpaperPosition(void)
{
    WCHAR szStyle[16];
    WCHAR szTile[16];

    ReadDesktopValue(L"WallpaperStyle", szStyle, ARRAYSIZE(szStyle));
    ReadDesktopValue(L"TileWallpaper", szTile, ARRAYSIZE(szTile));

    if (_wtoi(szTile) == 1)
        return WP_TILE;

    switch (_wtoi(szStyle))
    {
    case 0:  return WP_CENTER;
    case 2:  return WP_STRETCH;
    case 6:  return WP_FIT;
    case 22: return WP_SPAN;
    default: return WP_FILL;
    }
}

// The copy the shell transcodes every picture into, next to the themes
BOOL BuildTranscodedPath(PWSTR pszOut, DWORD cchOut)
{
    pszOut[0] = 0;

    if (!GetEnvironmentVariableW(L"APPDATA", pszOut, cchOut))
        return FALSE;

    return SUCCEEDED(StringCchCatW(pszOut, cchOut,
        L"\\Microsoft\\Windows\\Themes\\TranscodedWallpaper"));
}

BOOL FileWriteTime(PCWSTR pszPath, FILETIME *pft)
{
    WIN32_FILE_ATTRIBUTE_DATA fad;

    ZeroMemory(pft, sizeof(*pft));
    if (!pszPath || !pszPath[0]
        || !GetFileAttributesExW(pszPath, GetFileExInfoStandard, &fad))
        return FALSE;

    *pft = fad.ftLastWriteTime;
    return TRUE;
}

// The shell renders the transcoded copy, never the file the user picked
// Matching that is what makes the two look the same, compression included
void ReadWallpaperState(WpState *pOut)
{
    WCHAR szTranscoded[MAX_PATH];
    WCHAR szPicked[MAX_PATH] = L"";

    ZeroMemory(pOut, sizeof(*pOut));
    pOut->nPos   = ReadWallpaperPosition();
    pOut->crBack = GetSysColor(COLOR_BACKGROUND);

    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, MAX_PATH, szPicked, 0))
        szPicked[0] = 0;

    // No picture named at all is a solid colour, and the copy on disk is
    // whatever was set before it, so it must not be reached for
    if (!szPicked[0])
        return;

    FILETIME ftPicked;
    FILETIME ftTrans;

    BOOL fPicked = FileWriteTime(szPicked, &ftPicked);
    BOOL fTrans  = BuildTranscodedPath(szTranscoded, ARRAYSIZE(szTranscoded))
                && FileWriteTime(szTranscoded, &ftTrans);

    // A picture file newer than the copy means the copy was never remade
    if (fTrans && (!fPicked || CompareFileTime(&ftTrans, &ftPicked) >= 0))
    {
        StringCchCopyW(pOut->szPath, MAX_PATH, szTranscoded);
        pOut->ftWrite = ftTrans;
        return;
    }

    if (fPicked)
    {
        StringCchCopyW(pOut->szPath, MAX_PATH, szPicked);
        pOut->ftWrite = ftPicked;
    }
}

BOOL SameWallpaper(const WpState *a, const WpState *b)
{
    return a->nPos == b->nPos
        && a->crBack == b->crBack
        && 0 == wcscmp(a->szPath, b->szPath)
        && 0 == CompareFileTime(&a->ftWrite, &b->ftWrite);
}

//---Stale render cache-------------------------------------

// Explorer caches finished renders as CachedImage_<w>_<h>_POS<n>.jpg
// A change made with no explorer running leaves those files behind
void DropRenderCache(void)
{
    WCHAR szDir[MAX_PATH];

    if (!GetEnvironmentVariableW(L"APPDATA", szDir, ARRAYSIZE(szDir)))
        return;

    if (FAILED(StringCchCatW(szDir, ARRAYSIZE(szDir),
                             L"\\Microsoft\\Windows\\Themes\\CachedImage_*.jpg")))
        return;

    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(szDir, &fd);
    if (hFind == INVALID_HANDLE_VALUE)
        return;

    // The wildcard has to come off again before each name is joined on
    PWSTR pszSlash = wcsrchr(szDir, L'\\');
    if (pszSlash)
        pszSlash[1] = 0;

    do
    {
        WCHAR szFile[MAX_PATH];
        if (SUCCEEDED(StringCchCopyW(szFile, ARRAYSIZE(szFile), szDir))
            && SUCCEEDED(StringCchCatW(szFile, ARRAYSIZE(szFile),
                                       fd.cFileName)))
        {
            DeleteFileW(szFile);
        }
    }
    while (FindNextFileW(hFind, &fd));

    FindClose(hFind);
}

//---Picture rendering--------------------------------------

struct MonitorList
{
    RECT rc[16];
    RECT rcWork[16];
    int  cMon;
};

BOOL CALLBACK CollectMonitor(HMONITOR hMon, HDC hdc, LPRECT prc,
                             LPARAM lParam)
{
    MonitorList *pList = (MonitorList *)lParam;

    UNREFERENCED_PARAMETER(hdc);

    if (pList->cMon >= ARRAYSIZE(pList->rc))
        return TRUE;

    pList->rc[pList->cMon] = *prc;

    // The desktop browser hands the watermark the work area, not the screen
    // That is the gap the taskbar leaves, and it outlives the taskbar
    MONITORINFO mi;
    ZeroMemory(&mi, sizeof(mi));
    mi.cbSize = sizeof(mi);

    if (GetMonitorInfoW(hMon, &mi))
        pList->rcWork[pList->cMon] = mi.rcWork;
    else
        pList->rcWork[pList->cMon] = *prc;

    pList->cMon++;
    return TRUE;
}

void CollectMonitors(MonitorList *pList)
{
    pList->cMon = 0;
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitor, (LPARAM)pList);

    // A machine with no monitor reported still needs one rectangle
    if (pList->cMon == 0)
    {
        pList->rc[0].left   = GetSystemMetrics(SM_XVIRTUALSCREEN);
        pList->rc[0].top    = GetSystemMetrics(SM_YVIRTUALSCREEN);
        pList->rc[0].right  = pList->rc[0].left
                            + GetSystemMetrics(SM_CXVIRTUALSCREEN);
        pList->rc[0].bottom = pList->rc[0].top
                            + GetSystemMetrics(SM_CYVIRTUALSCREEN);
        pList->rcWork[0] = pList->rc[0];
        pList->cMon = 1;
    }
}

//---Shared picture-----------------------------------------

// The compositor cannot read the user's files, denied even given the path
// So sihost draws the picture into shared memory and dwm only shows it
#define SHARE_MAGIC   0x37424757
#define SHARE_CONTROL L"Local\\Win7DesktopBackgroundControl"
#define SHARE_EVENT   L"Local\\Win7DesktopBackgroundPublished"

struct DeskControl
{
    DWORD magic;
    DWORD generation;
    LONG  serial;
    RECT  rcVirt;
    LONG  cx;
    LONG  cy;
    LONG  cMon;
    RECT  rcWork[16];
};

HANDLE       g_hCtrlSection = nullptr;
DeskControl *g_pCtrl        = nullptr;
HANDLE       g_hPixSection  = nullptr;
DWORD        g_dwPixGen     = 0;
HANDLE       g_hPublished   = nullptr;

// Local is a session namespace, so everyone here means this session
BOOL BuildShareSecurity(SECURITY_ATTRIBUTES *psa)
{
    ZeroMemory(psa, sizeof(*psa));
    psa->nLength = sizeof(*psa);

    return ConvertStringSecurityDescriptorToSecurityDescriptorW(
               L"D:(A;;GA;;;WD)", SDDL_REVISION_1,
               &psa->lpSecurityDescriptor, nullptr);
}

BOOL OpenControlBlock(BOOL fCreate)
{
    if (g_pCtrl)
        return TRUE;

    if (fCreate)
    {
        SECURITY_ATTRIBUTES sa;
        if (!BuildShareSecurity(&sa))
            return FALSE;

        g_hCtrlSection = CreateFileMappingW(INVALID_HANDLE_VALUE, &sa,
                                            PAGE_READWRITE, 0,
                                            sizeof(DeskControl),
                                            SHARE_CONTROL);
        LocalFree(sa.lpSecurityDescriptor);
    }
    else
    {
        g_hCtrlSection = OpenFileMappingW(FILE_MAP_READ, FALSE,
                                          SHARE_CONTROL);
    }

    if (!g_hCtrlSection)
        return FALSE;

    g_pCtrl = (DeskControl *)MapViewOfFile(g_hCtrlSection,
                  fCreate ? FILE_MAP_WRITE : FILE_MAP_READ, 0, 0,
                  sizeof(DeskControl));

    if (!g_pCtrl)
    {
        CloseHandle(g_hCtrlSection);
        g_hCtrlSection = nullptr;
        return FALSE;
    }

    if (fCreate)
        g_pCtrl->magic = SHARE_MAGIC;

    return TRUE;
}

// The renderer sets this after each frame and the compositor waits on it
// Whichever process gets here first makes it, the other one joins
BOOL OpenPublishEvent(void)
{
    if (g_hPublished)
        return TRUE;

    SECURITY_ATTRIBUTES sa;
    if (!BuildShareSecurity(&sa))
        return FALSE;

    g_hPublished = CreateEventW(&sa, FALSE, FALSE, SHARE_EVENT);
    LocalFree(sa.lpSecurityDescriptor);

    return g_hPublished != nullptr;
}

void CloseShare(void)
{
    if (g_pCtrl)
    {
        UnmapViewOfFile(g_pCtrl);
        g_pCtrl = nullptr;
    }
    if (g_hCtrlSection)
    {
        CloseHandle(g_hCtrlSection);
        g_hCtrlSection = nullptr;
    }
    if (g_hPixSection)
    {
        CloseHandle(g_hPixSection);
        g_hPixSection = nullptr;
    }
    if (g_hPublished)
    {
        CloseHandle(g_hPublished);
        g_hPublished = nullptr;
    }
    g_dwPixGen = 0;
}

void PixelSectionName(DWORD gen, PWSTR pszOut, DWORD cchOut)
{
    StringCchPrintfW(pszOut, cchOut,
                     L"Local\\Win7DesktopBackgroundPixels%u", gen);
}

// A section backed DIB is the one bitmap shape two processes can share
HBITMAP MakeSharedDib(HANDLE hSection, int cx, int cy)
{
    BITMAPINFO bi;
    void      *pv = nullptr;

    ZeroMemory(&bi, sizeof(bi));
    bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth       = cx;
    bi.bmiHeader.biHeight      = -cy;
    bi.bmiHeader.biPlanes      = 1;
    bi.bmiHeader.biBitCount    = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    return CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &pv, hSection, 0);
}

// A new generation every time, so the reader never sees a half drawn frame
HBITMAP CreateSharedTarget(int cx, int cy)
{
    if (!OpenControlBlock(TRUE))
        return nullptr;

    WCHAR szName[128];
    DWORD gen = g_pCtrl->generation + 1;
    PixelSectionName(gen, szName, ARRAYSIZE(szName));

    SECURITY_ATTRIBUTES sa;
    if (!BuildShareSecurity(&sa))
        return nullptr;

    ULONGLONG cb = (ULONGLONG)cx * (ULONGLONG)cy * 4;
    HANDLE h = CreateFileMappingW(INVALID_HANDLE_VALUE, &sa, PAGE_READWRITE,
                                  (DWORD)(cb >> 32), (DWORD)cb, szName);
    LocalFree(sa.lpSecurityDescriptor);

    if (!h)
    {
        Wh_Log(L"Shared picture not created, error %u", GetLastError());
        g_dwPixGen = 0;
        return nullptr;
    }

    HBITMAP hbm = MakeSharedDib(h, cx, cy);
    if (!hbm)
    {
        CloseHandle(h);
        g_dwPixGen = 0;
        return nullptr;
    }

    // The old one goes only after the new one exists, so nothing blinks
    if (g_hPixSection)
        CloseHandle(g_hPixSection);

    g_hPixSection = h;
    g_dwPixGen    = gen;
    return hbm;
}

// Called once the drawing is finished, and it is what wakes the reader
// The answer says whether a frame really went out, the signal follows one
BOOL PublishShare(const RECT *prcVirt, const MonitorList *pList, int cx,
                  int cy)
{
    // A private fallback bitmap must never be advertised as a shared one
    if (!g_pCtrl || g_dwPixGen == 0)
        return FALSE;

    g_pCtrl->rcVirt = *prcVirt;
    g_pCtrl->cx     = cx;
    g_pCtrl->cy     = cy;
    g_pCtrl->cMon   = pList->cMon;

    for (int i = 0; i < pList->cMon && i < 16; i++)
        g_pCtrl->rcWork[i] = pList->rcWork[i];

    g_pCtrl->generation = g_dwPixGen;
    InterlockedIncrement(&g_pCtrl->serial);
    return TRUE;
}

// The same decode and scale chain CMemoryCachedImage::CreateScaledDIB uses
struct PictureSource
{
    IStream               *pStream;
    IWICImagingFactory    *pFactory;
    IWICBitmapFrameDecode *pFrame;
    UINT                   cx;
    UINT                   cy;
};

void ClosePicture(PictureSource *pSrc)
{
    if (pSrc->pFrame)   pSrc->pFrame->Release();
    if (pSrc->pFactory) pSrc->pFactory->Release();
    if (pSrc->pStream)  pSrc->pStream->Release();
    ZeroMemory(pSrc, sizeof(*pSrc));
}

// Reads the file into memory first, the shell does the same thing
// Holding the file open would stop the shell rewriting the copy
BOOL OpenPicture(PCWSTR pszPath, PictureSource *pSrc)
{
    ZeroMemory(pSrc, sizeof(*pSrc));

    if (!pszPath || !pszPath[0])
        return FALSE;

    HANDLE hFile = CreateFileW(pszPath, GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE)
        return FALSE;

    LARGE_INTEGER li = { };
    BYTE  *pb     = nullptr;
    DWORD  cbRead = 0;

    // A picture past this size is not a wallpaper, it is a mistake
    if (GetFileSizeEx(hFile, &li) && li.QuadPart > 0
        && li.QuadPart < 256 * 1024 * 1024)
    {
        pb = (BYTE *)malloc((size_t)li.QuadPart);
        if (pb && !ReadFile(hFile, pb, (DWORD)li.QuadPart, &cbRead,
                            nullptr))
            cbRead = 0;
    }

    CloseHandle(hFile);

    if (!pb || cbRead == 0)
    {
        if (pb)
            free(pb);
        return FALSE;
    }

    pSrc->pStream = SHCreateMemStream(pb, cbRead);
    free(pb);

    if (!pSrc->pStream)
        return FALSE;

    IWICBitmapDecoder *pDecoder = nullptr;

    if (FAILED(CoCreateInstance(c_CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                c_IID_IWICImagingFactory,
                                (void **)&pSrc->pFactory))
        || FAILED(pSrc->pFactory->CreateDecoderFromStream(
                      pSrc->pStream, nullptr,
                      WICDecodeMetadataCacheOnDemand, &pDecoder)))
    {
        ClosePicture(pSrc);
        return FALSE;
    }

    if (FAILED(pDecoder->GetFrame(0, &pSrc->pFrame))
        || FAILED(pSrc->pFrame->GetSize(&pSrc->cx, &pSrc->cy))
        || pSrc->cx == 0 || pSrc->cy == 0)
    {
        pDecoder->Release();
        ClosePicture(pSrc);
        return FALSE;
    }

    pDecoder->Release();
    return TRUE;
}

// Wraps a remainder up into a positive one, tiling needs that
int PositiveMod(int v, int m)
{
    int r = v % m;
    return (r < 0) ? r + m : r;
}

// The shell rounds the scaled size to whole pixels before it blits
// Keeping floats here is what put the picture one or two pixels out
void ScaledSizeFor(const PictureSource *pSrc, const RECT *prcTarget,
                   int nPos, int *pcxOut, int *pcyOut)
{
    int cxImg = (int)pSrc->cx;
    int cyImg = (int)pSrc->cy;
    int cx    = prcTarget->right - prcTarget->left;
    int cy    = prcTarget->bottom - prcTarget->top;

    if (nPos == WP_STRETCH)
    {
        *pcxOut = cx;
        *pcyOut = cy;
        return;
    }

    if (nPos == WP_FIT || nPos == WP_FILL || nPos == WP_SPAN)
    {
        float sx = (float)cx / (float)cxImg;
        float sy = (float)cy / (float)cyImg;
        float s  = (nPos == WP_FIT)
                 ? ((sx < sy) ? sx : sy)
                 : ((sx > sy) ? sx : sy);

        *pcxOut = (int)((float)cxImg * s + 0.5f);
        *pcyOut = (int)((float)cyImg * s + 0.5f);
        return;
    }

    *pcxOut = cxImg;
    *pcyOut = cyImg;
}

// Bilinear because the shell asks for mode 1, and bicubic looks sharper
// A top down 32 bit section is the shape Create32BitHBITMAP hands back
HBITMAP ScaleFrame(const PictureSource *pSrc, int cx, int cy)
{
    if (cx <= 0 || cy <= 0 || !pSrc->pFactory || !pSrc->pFrame)
        return nullptr;

    IWICBitmapScaler          *pScaler = nullptr;
    IWICFormatConverter       *pConv   = nullptr;
    HBITMAP                    hbm     = nullptr;
    void                      *pvBits  = nullptr;

    if (SUCCEEDED(pSrc->pFactory->CreateBitmapScaler(&pScaler))
        && SUCCEEDED(pScaler->Initialize(pSrc->pFrame, (UINT)cx, (UINT)cy,
                                         WICBitmapInterpolationModeLinear))
        && SUCCEEDED(pSrc->pFactory->CreateFormatConverter(&pConv))
        && SUCCEEDED(pConv->Initialize(pScaler,
                                       c_GUID_WICPixelFormat32bppBGR,
                                       WICBitmapDitherTypeNone, nullptr,
                                       0.0, WICBitmapPaletteTypeCustom)))
    {
        BITMAPINFO bi;
        ZeroMemory(&bi, sizeof(bi));
        bi.bmiHeader.biSize        = sizeof(bi.bmiHeader);
        bi.bmiHeader.biWidth       = cx;
        bi.bmiHeader.biHeight      = -cy;
        bi.bmiHeader.biPlanes      = 1;
        bi.bmiHeader.biBitCount    = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        hbm = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, &pvBits,
                               nullptr, 0);

        if (hbm && pvBits)
        {
            UINT cbRow = (UINT)cx * 4;
            if (FAILED(pConv->CopyPixels(nullptr, cbRow, cbRow * (UINT)cy,
                                         (BYTE *)pvBits)))
            {
                DeleteObject(hbm);
                hbm = nullptr;
            }
        }
        else if (hbm)
        {
            DeleteObject(hbm);
            hbm = nullptr;
        }
    }

    if (pConv)   pConv->Release();
    if (pScaler) pScaler->Release();
    return hbm;
}

// The clamp is copied from _CreateBitmapOfDesktopWallpaper, sign for sign
void BlitCentred(HDC hdcDst, HDC hdcSrc, const RECT *prc, int cxImg,
                 int cyImg)
{
    int cx = prc->right - prc->left;
    int cy = prc->bottom - prc->top;

    // Whole pixel division, and it truncates toward zero as the shell does
    int x = (cx - cxImg) / 2;
    int y = (cy - cyImg) / 2;

    int lowX  = (x < 0) ? x : 0;
    int highX = (x > 0) ? x : 0;
    int lowY  = (y < 0) ? y : 0;
    int highY = (y > 0) ? y : 0;

    int cxBlit = (cx - highX >= cxImg + lowX) ? (cxImg + lowX)
                                              : (cx - highX);
    int cyBlit = (cy - highY >= cyImg + lowY) ? (cyImg + lowY)
                                              : (cy - highY);

    if (cxBlit > 0 && cyBlit > 0)
        BitBlt(hdcDst, prc->left + highX, prc->top + highY, cxBlit, cyBlit,
               hdcSrc, -lowX, -lowY, SRCCOPY);
}

// Lays the same picture out over one screen, tiles get the raw size
void TileArea(HDC hdcDst, HDC hdcSrc, const RECT *prc,
              const POINT *pptOrigin, int cxTile, int cyTile)
{
    if (cxTile <= 0 || cyTile <= 0)
        return;

    HRGN hrgn = CreateRectRgn(prc->left, prc->top, prc->right,
                              prc->bottom);
    SelectClipRgn(hdcDst, hrgn);

    // The shell counts tiles from the virtual screen corner, not zero
    // That is what keeps the pattern lined up across two monitors
    int xStart = prc->left
               - PositiveMod(prc->left - pptOrigin->x, cxTile);
    int yStart = prc->top
               - PositiveMod(prc->top - pptOrigin->y, cyTile);

    for (int y = yStart; y < prc->bottom; y += cyTile)
        for (int x = xStart; x < prc->right; x += cxTile)
            BitBlt(hdcDst, x, y, cxTile, cyTile, hdcSrc, 0, 0, SRCCOPY);

    SelectClipRgn(hdcDst, nullptr);
    DeleteObject(hrgn);
}

// Builds the whole virtual screen once, the paint then blits a slice
HBITMAP RenderDesktop(const WpState *pState, const MonitorList *pList,
                      const RECT *prcVirt)
{
    int cx = prcVirt->right - prcVirt->left;
    int cy = prcVirt->bottom - prcVirt->top;

    if (cx <= 0 || cy <= 0)
        return nullptr;

    HDC hdcScreen = GetDC(nullptr);
    if (!hdcScreen)
        return nullptr;

    // Shared so the compositor can show the very same pixels
    HBITMAP hbm    = CreateSharedTarget(cx, cy);
    HDC     hdcMem = CreateCompatibleDC(hdcScreen);

    if (!hbm)
        hbm = CreateCompatibleBitmap(hdcScreen, cx, cy);

    ReleaseDC(nullptr, hdcScreen);

    if (!hbm || !hdcMem)
    {
        if (hbm)    DeleteObject(hbm);
        if (hdcMem) DeleteDC(hdcMem);
        return nullptr;
    }

    HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbm);

    // The shell fills with the plain desktop colour, brush 2 is that one
    RECT rcAll = { 0, 0, cx, cy };
    FillRect(hdcMem, &rcAll, (HBRUSH)(COLOR_BACKGROUND + 1));

    PictureSource src;
    BOOL fOpen  = OpenPicture(pState->szPath, &src);
    HDC  hdcSrc = fOpen ? CreateCompatibleDC(hdcMem) : nullptr;

    if (fOpen && hdcSrc)
    {
        // The bitmap starts at the virtual corner, so every rect shifts
        POINT ptOrigin = { 0, 0 };
        RECT  rcSpan   = { 0, 0, cx, cy };
        RECT  rcPrimary;

        PrimaryMonitorRect(&rcPrimary);

        // Windows 7 sized the one bitmap once and reused it everywhere
        BOOL fShared = (pState->nPos == WP_SPAN)
                    || (g_fWin7Layout && pState->nPos != WP_TILE);

        int cxScaled = 0;
        int cyScaled = 0;

        if (pState->nPos == WP_SPAN)
            ScaledSizeFor(&src, &rcSpan, WP_FILL, &cxScaled, &cyScaled);
        else if (fShared)
            ScaledSizeFor(&src, &rcPrimary, pState->nPos, &cxScaled,
                          &cyScaled);

        HBITMAP hbmScaled = nullptr;
        HBITMAP hbmOldSrc = nullptr;
        int     cxHave    = 0;
        int     cyHave    = 0;

        for (int i = 0; i < pList->cMon; i++)
        {
            RECT rcArea;

            if (pState->nPos == WP_SPAN)
            {
                if (i > 0)
                    break;
                rcArea = rcSpan;
            }
            else
            {
                rcArea = pList->rc[i];
                OffsetRect(&rcArea, -prcVirt->left, -prcVirt->top);

                if (!fShared)
                    ScaledSizeFor(&src, &rcArea, pState->nPos, &cxScaled,
                                  &cyScaled);
            }

            // One scale per size, so a shared size is scaled exactly once
            if (!hbmScaled || cxScaled != cxHave || cyScaled != cyHave)
            {
                if (hbmOldSrc)
                    SelectObject(hdcSrc, hbmOldSrc);
                if (hbmScaled)
                    DeleteObject(hbmScaled);

                hbmScaled = ScaleFrame(&src, cxScaled,
                                          cyScaled);
                if (!hbmScaled)
                    break;

                hbmOldSrc = (HBITMAP)SelectObject(hdcSrc, hbmScaled);
                cxHave = cxScaled;
                cyHave = cyScaled;
            }

            if (pState->nPos == WP_TILE)
                TileArea(hdcMem, hdcSrc, &rcArea, &ptOrigin, cxScaled,
                         cyScaled);
            else
                BlitCentred(hdcMem, hdcSrc, &rcArea, cxScaled, cyScaled);
        }

        if (hbmOldSrc)
            SelectObject(hdcSrc, hbmOldSrc);
        if (hbmScaled)
            DeleteObject(hbmScaled);
    }

    if (hdcSrc)
        DeleteDC(hdcSrc);
    if (fOpen)
        ClosePicture(&src);

    SelectObject(hdcMem, hbmOld);
    DeleteDC(hdcMem);
    return hbm;
}

//---Watermark painting-------------------------------------


// Explorer builds this font per monitor from the caption font, f96
HFONT CaptionFontForRect(const RECT *prc)
{
    HMONITOR hMon = MonitorFromRect(prc, MONITOR_DEFAULTTONEAREST);
    UINT     xDpi = 96;
    UINT     yDpi = 96;

    if (FAILED(GetDpiForMonitor(hMon, MDT_EFFECTIVE_DPI, &xDpi, &yDpi)))
        xDpi = 96;

    NONCLIENTMETRICSW ncm;
    ZeroMemory(&ncm, sizeof(ncm));
    ncm.cbSize = sizeof(ncm);

    if (!SystemParametersInfoForDpi(SPI_GETNONCLIENTMETRICS, sizeof(ncm),
                                    &ncm, 0, xDpi))
        return nullptr;

    return CreateFontIndirectW(&ncm.lfCaptionFont);
}

// True when something could paint a watermark, without asking whether it will
BOOL WatermarkCanDraw(void)
{
    return g_fWatermark && WantWatermark_fn
        && (PaintWatermark3_fn || PaintWatermark4_fn);
}

// The old entry is preferred, the 24H2 one draws unbuffered like PaintMonitor
void PaintOneWatermark(HDC hdc, const RECT *prc, HFONT hFont)
{
    if (PaintWatermark3_fn)
        PaintWatermark3_fn(hdc, prc, hFont);
    else if (PaintWatermark4_fn)
        PaintWatermark4_fn(hdc, prc, hFont, false);
}

void PaintWatermarks(HDC hdc, const MonitorList *pList)
{
    if (!WatermarkCanDraw())
        return;

    if (!WantWatermark_fn())
        return;

    for (int i = 0; i < pList->cMon; i++)
    {
        HFONT hFont = CaptionFontForRect(&pList->rcWork[i]);
        PaintOneWatermark(hdc, &pList->rcWork[i], hFont);
        if (hFont)
            DeleteObject(hFont);
    }
}

//---Desktop publisher--------------------------------------

// sihost renders the picture and publishes it to shared memory
// The compositor reads that frame and draws it as its own background

const WCHAR c_szClass[] = L"Win7DesktopBackgroundHost";

HANDLE g_hThread   = nullptr;
HANDLE g_hQuit     = nullptr;
DWORD  g_dwThread  = 0;
HWND   g_hwndPub   = nullptr;
ATOM   g_atomClass = 0;

HBITMAP     g_hbmDesktop = nullptr;
MonitorList g_monitors   = { };
RECT        g_rcVirt     = { };
WpState     g_wpShown    = { };

#define TIMER_WATCH 1

//---Logoff hold--------------------------------------------

DWORD g_dwOldShutdownLevel = 0;
DWORD g_dwOldShutdownFlags = 0;
BOOL  g_fShutdownLevelSet  = FALSE;

// Logging off kills sihost, and the compositor still wants the frame after
// The last application range keeps the shared frame there through teardown
void HoldLateAtLogoff(void)
{
    if (!GetProcessShutdownParameters(&g_dwOldShutdownLevel,
                                      &g_dwOldShutdownFlags))
        return;

    if (SetProcessShutdownParameters(0x1FF, 0))
        g_fShutdownLevelSet = TRUE;
}

void RestoreShutdownOrder(void)
{
    if (g_fShutdownLevelSet)
    {
        SetProcessShutdownParameters(g_dwOldShutdownLevel,
                                     g_dwOldShutdownFlags);
        g_fShutdownLevelSet = FALSE;
    }
}

BOOL ShellOwnsDesktop(void)
{
    HWND hShell = GetShellWindow();
    return hShell != nullptr && IsWindow(hShell);
}

void CurrentVirtualRect(RECT *prc)
{
    prc->left   = GetSystemMetrics(SM_XVIRTUALSCREEN);
    prc->top    = GetSystemMetrics(SM_YVIRTUALSCREEN);
    prc->right  = prc->left + GetSystemMetrics(SM_CXVIRTUALSCREEN);
    prc->bottom = prc->top + GetSystemMetrics(SM_CYVIRTUALSCREEN);
}

void DropDesktopBitmap(void)
{
    if (g_hbmDesktop)
    {
        DeleteObject(g_hbmDesktop);
        g_hbmDesktop = nullptr;
    }
}

// Rebuilds only when the picture, the layout or the screens moved
// The answer says whether anything was redrawn, so a tick costs nothing
BOOL RefreshDesktopBitmap(BOOL fForce)
{
    RECT rcNow;
    CurrentVirtualRect(&rcNow);

    WpState wpNow;
    ReadWallpaperState(&wpNow);

    BOOL fGeometry = !EqualRect(&rcNow, &g_rcVirt);
    BOOL fPicture  = !SameWallpaper(&wpNow, &g_wpShown);

    if (!fForce && !fGeometry && !fPicture && g_hbmDesktop)
        return FALSE;


    // A picture change with no shell running leaves explorer a stale cache
    if (fPicture && g_fClearCache && !ShellOwnsDesktop()
        && g_wpShown.szPath[0])
        DropRenderCache();

    g_rcVirt  = rcNow;
    g_wpShown = wpNow;
    CollectMonitors(&g_monitors);

    DropDesktopBitmap();
    g_hbmDesktop = RenderDesktop(&g_wpShown, &g_monitors, &g_rcVirt);

    // The watermark is baked in here, the compositor cannot draw its own
    if (g_hbmDesktop && WatermarkCanDraw() && WantWatermark_fn())
    {
        HDC hdcMem = CreateCompatibleDC(nullptr);
        if (hdcMem)
        {
            HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, g_hbmDesktop);
            POINT   ptOld;

            SetWindowOrgEx(hdcMem, g_rcVirt.left, g_rcVirt.top, &ptOld);
            PaintWatermarks(hdcMem, &g_monitors);
            SetWindowOrgEx(hdcMem, ptOld.x, ptOld.y, nullptr);

            SelectObject(hdcMem, hbmOld);
            DeleteDC(hdcMem);
        }
    }

    // A published frame is no use until the compositor goes and looks
    if (PublishShare(&g_rcVirt, &g_monitors,
                     g_rcVirt.right - g_rcVirt.left,
                     g_rcVirt.bottom - g_rcVirt.top)
        && g_fFollowChanges && OpenPublishEvent())
    {
        SetEvent(g_hPublished);
    }

    return TRUE;
}

LRESULT CALLBACK PublisherProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                               LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
        // A screen moved, and the watermark font follows the dots per inch
        RefreshDesktopBitmap(TRUE);
        return 0;

    case WM_SETTINGCHANGE:
    case WM_SYSCOLORCHANGE:
        // These two arrive in bursts and say nothing about what moved, so
        // they only bring the check forward, the check decides
        RefreshDesktopBitmap(FALSE);
        return 0;

    case WM_TIMER:
        if (wParam == TIMER_WATCH)
            RefreshDesktopBitmap(FALSE);
        return 0;

    case WM_CLOSE:
        DestroyWindow(hWnd);
        return 0;

    case WM_DESTROY:
        KillTimer(hWnd, TIMER_WATCH);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

DWORD WINAPI PublisherThread(LPVOID pv)
{
    UNREFERENCED_PARAMETER(pv);

    // The picture is decoded through WIC, which is COM
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize        = sizeof(wc);
    wc.lpfnWndProc   = PublisherProc;
    wc.hInstance     = MOD_HINST;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = c_szClass;

    g_atomClass = RegisterClassExW(&wc);
    if (!g_atomClass)
    {
        Wh_Log(L"Publisher class not registered, error %u", GetLastError());
        if (SUCCEEDED(hrCo))
            CoUninitialize();
        return 0;
    }

    CurrentVirtualRect(&g_rcVirt);
    CollectMonitors(&g_monitors);

    // A hidden top level window, only here to catch broadcasts and the timer
    g_hwndPub = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, c_szClass,
        L"Windows 7 desktop background", WS_POPUP,
        0, 0, 0, 0, nullptr, nullptr, MOD_HINST, nullptr);

    if (!g_hwndPub)
    {
        Wh_Log(L"Publisher window not created, error %u", GetLastError());
        UnregisterClassW(c_szClass, MOD_HINST);
        g_atomClass = 0;
        if (SUCCEEDED(hrCo))
            CoUninitialize();
        return 0;
    }

    // Draw and publish the first frame, then keep it current on the timer
    RefreshDesktopBitmap(TRUE);
    SetTimer(g_hwndPub, TIMER_WATCH, 250, nullptr);

    for (;;)
    {
        DWORD dw = MsgWaitForMultipleObjects(1, &g_hQuit, FALSE, INFINITE,
                                             QS_ALLINPUT);
        if (dw == WAIT_OBJECT_0)
            break;

        MSG msg;
        BOOL fQuit = FALSE;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                fQuit = TRUE;
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (fQuit)
            break;
    }

    if (g_hwndPub && IsWindow(g_hwndPub))
        DestroyWindow(g_hwndPub);
    g_hwndPub = nullptr;

    UnregisterClassW(c_szClass, MOD_HINST);
    g_atomClass = 0;

    DropDesktopBitmap();
    CloseShare();

    if (SUCCEEDED(hrCo))
        CoUninitialize();

    return 0;
}

//---Mod lifecycle------------------------------------------

//---DWM background render hook-----------------------------

// The compositor draws the desktop background itself, so the picture goes
// into that render data, no window and no fade means no handover flash

typedef long (__cdecl *CBitmapSource_Create_t)(IWICBitmap *, const void *, void **);
typedef long (__cdecl *CDrawBitmapInstruction_Create_t)(void *, void **);
typedef long (__cdecl *CDrawImageInstruction_Create_t)(void *, const RECT *, void **);
typedef long (__cdecl *CRenderDataVisual_AddInstruction_t)(void *, void *);
typedef long (__cdecl *AddDrawSolidBackground_t)(void *, unsigned long);
typedef bool (__cdecl *IsLogonDesktop_t)(unsigned __int64);
typedef long (__cdecl *UpdateDesktopReplacement_t)(void *, unsigned __int64);
typedef void (__cdecl *RecreateDesktopReplacement_t)(void *);
typedef void (__cdecl *ShowDesktopReplacement_t)(void *, bool, unsigned __int64);
typedef void (__cdecl *DestroyDesktopReplacement_t)(unsigned __int64);
typedef long (__cdecl *ClearInstructions_t)(void *);
typedef unsigned long (__cdecl *CBaseObjectRelease_t)(void *);
typedef HRESULT (WINAPI *WICCreateImagingFactory_Proxy_t)(UINT, IWICImagingFactory **);

CBitmapSource_Create_t             pCBitmapSourceCreate    = nullptr;
CDrawBitmapInstruction_Create_t    pCDrawBitmapCreate      = nullptr;
CDrawImageInstruction_Create_t     pCDrawImageCreate       = nullptr;
CRenderDataVisual_AddInstruction_t pAddInstruction         = nullptr;
AddDrawSolidBackground_t           pAddDrawSolidBg_orig    = nullptr;
IsLogonDesktop_t                   pIsLogonDesktop_orig    = nullptr;
UpdateDesktopReplacement_t         pUpdateReplacement_orig = nullptr;
RecreateDesktopReplacement_t       pRecreateReplacement    = nullptr;
ShowDesktopReplacement_t           pShowReplacement_orig   = nullptr;
DestroyDesktopReplacement_t        pDestroyReplacement_orig = nullptr;
ClearInstructions_t                pClearInstructions      = nullptr;
CBaseObjectRelease_t               pBaseRelease            = nullptr;

IWICImagingFactory *g_wicFactory = nullptr;

// The image proxy the draw instruction wants lives inside the bitmap source
#define CBITMAPSOURCE_PROXY_OFFSET 0x10

// Cache, so the instruction is rebuilt only when sihost publishes a new frame
LONG        g_renderSerial  = -1;
void       *g_cachedSource  = nullptr;
void       *g_cachedInstr   = nullptr;

// Which frame is really in the background now, against the one we hold
// The background is never torn down, so a new picture has to be swapped in
LONG        g_shownSerial   = -1;

// IsLogonDesktop runs right before the background draw on the same thread
thread_local bool g_isSecureDesktop = false;

// The same call names the desktop the draw is about to be for
thread_local unsigned __int64 g_drawSession = 0;

bool __cdecl IsLogonDesktop_hook(unsigned __int64 sessionId)
{
    g_isSecureDesktop = pIsLogonDesktop_orig(sessionId);
    g_drawSession     = sessionId;
    return g_isSecureDesktop;
}

// Reads the current shared frame into an opaque WIC bitmap, caller releases it
bool BuildWicFromShare(IWICBitmap **ppWic, LONG *pSerial)
{
    *ppWic = nullptr;

    if (!g_pCtrl && !OpenControlBlock(FALSE))
        return false;
    if (g_pCtrl->magic != SHARE_MAGIC)
        return false;

    LONG  serial = g_pCtrl->serial;
    DWORD gen    = g_pCtrl->generation;
    LONG  cx     = g_pCtrl->cx;
    LONG  cy     = g_pCtrl->cy;

    if (gen == 0 || cx <= 0 || cy <= 0)
        return false;

    WCHAR szName[128];
    PixelSectionName(gen, szName, ARRAYSIZE(szName));

    HANDLE hSec = OpenFileMappingW(FILE_MAP_READ, FALSE, szName);
    if (!hSec)
        return false;

    SIZE_T cb = (SIZE_T)cx * (SIZE_T)cy * 4;
    void  *pv = MapViewOfFile(hSec, FILE_MAP_READ, 0, 0, cb);
    if (!pv)
    {
        CloseHandle(hSec);
        return false;
    }

    bool  fOk    = false;
    BYTE *pCopy  = (BYTE *)malloc(cb);
    if (pCopy)
    {
        // Copy out and force the alpha byte, GDI leaves it at zero
        memcpy(pCopy, pv, cb);
        DWORD *px = (DWORD *)pCopy;
        SIZE_T n  = (SIZE_T)cx * (SIZE_T)cy;
        for (SIZE_T i = 0; i < n; i++)
            px[i] |= 0xFF000000u;

        HRESULT hr = g_wicFactory->CreateBitmapFromMemory(
            (UINT)cx, (UINT)cy, c_GUID_WICPixelFormat32bppBGRA,
            (UINT)(cx * 4), (UINT)cb, pCopy, ppWic);
        free(pCopy);

        if (SUCCEEDED(hr) && *ppWic)
        {
            *pSerial = serial;
            fOk = true;
        }
    }

    UnmapViewOfFile(pv);
    CloseHandle(hSec);
    return fOk;
}

// The draw instruction takes its own reference on the picture, so letting
// go of ours is what uDWM itself does right after building one
void ReleaseUdwmObject(void *pObj)
{
    if (!pObj || !pBaseRelease)
        return;

    __try
    {
        pBaseRelease(pObj);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
}

// Builds and caches the draw instruction without touching any visual
// Running this early is what keeps the first explorer exit from flashing
bool EnsureWallpaperInstruction(void)
{
    if (!g_wicFactory || !pCBitmapSourceCreate || !pAddInstruction
        || (!pCDrawImageCreate && !pCDrawBitmapCreate))
    {
        return false;
    }

    if (!g_pCtrl && !OpenControlBlock(FALSE))
    {
        return false;
    }
    if (g_pCtrl->magic != SHARE_MAGIC)
    {
        return false;
    }

    // Already holding this frame, so there is nothing left to build
    if (g_pCtrl->serial == g_renderSerial && g_cachedInstr)
        return true;

    IWICBitmap *pWic = nullptr;
    LONG        s2   = -1;
    if (!BuildWicFromShare(&pWic, &s2) || !pWic)
    {
        return false;
    }

    void *pSource = nullptr;
    long  hr1 = pCBitmapSourceCreate(pWic, nullptr, &pSource);
    if (hr1 >= 0 && pSource)
    {
        void *pInstr = nullptr;
        long  hr2    = -1;

        if (pCDrawImageCreate)
        {
            // 19041 takes the source and a target rectangle straight in
            RECT rcDest;
            rcDest.left   = GetSystemMetrics(SM_XVIRTUALSCREEN);
            rcDest.top    = GetSystemMetrics(SM_YVIRTUALSCREEN);
            rcDest.right  = rcDest.left
                          + GetSystemMetrics(SM_CXVIRTUALSCREEN);
            rcDest.bottom = rcDest.top
                          + GetSystemMetrics(SM_CYVIRTUALSCREEN);
            hr2 = pCDrawImageCreate(pSource, &rcDest, &pInstr);
        }
        else if (pCDrawBitmapCreate)
        {
            // 26100 wants the image proxy that sits inside the source
            void *pProxy = *(void **)((char *)pSource
                                      + CBITMAPSOURCE_PROXY_OFFSET);
            if (pProxy)
                hr2 = pCDrawBitmapCreate(pProxy, &pInstr);
        }

        if (hr2 >= 0 && pInstr)
        {
            // The visual it is still in holds a reference of its own, so
            // the old pair goes away only once nothing draws from it
            ReleaseUdwmObject(g_cachedInstr);
            ReleaseUdwmObject(g_cachedSource);

            g_cachedInstr  = pInstr;
            g_cachedSource = pSource;
            g_renderSerial = s2;
        }
        else
        {
            // Nothing took it on, so this one is ours alone to drop
            ReleaseUdwmObject(pSource);
        }
    }
    else
    {
    }

    pWic->Release();
    return g_cachedInstr != nullptr;
}

// The backgrounds we have drawn into, so they can be refreshed in place
// A desktop is only protected once our picture is really in it
#define MAX_BG_VISUALS 8

struct BgVisual
{
    unsigned __int64 session;
    void            *pVisual;
    bool             fDrawn;
};

BgVisual g_bgVisuals[MAX_BG_VISUALS] = { };
int      g_cBgVisuals = 0;

// Worth remembering even when the picture did not go in, sihost may simply
// have been slower to start than the compositor, and it can be fitted later
void RememberBackgroundVisual(unsigned __int64 session, void *pVisual,
                              bool fDrawn)
{
    for (int i = 0; i < g_cBgVisuals; i++)
    {
        if (g_bgVisuals[i].pVisual == pVisual)
        {
            g_bgVisuals[i].session = session;
            if (fDrawn)
                g_bgVisuals[i].fDrawn = true;
            return;
        }
    }

    if (g_cBgVisuals < MAX_BG_VISUALS)
    {
        g_bgVisuals[g_cBgVisuals].session = session;
        g_bgVisuals[g_cBgVisuals].pVisual = pVisual;
        g_bgVisuals[g_cBgVisuals].fDrawn  = fDrawn;
        g_cBgVisuals++;
    }
}

// The first build for a desktop has to be let through, it is what puts the
// picture there, only after that is there anything worth protecting
bool HaveDrawnSession(unsigned __int64 session)
{
    for (int i = 0; i < g_cBgVisuals; i++)
    {
        if (g_bgVisuals[i].session == session && g_bgVisuals[i].fDrawn)
            return true;
    }
    return false;
}

// Redraws the picture without ever taking the visual out of the scene
// Clearing and adding both mark it dirty, which is what a rebuild was for
void RefreshBackgroundVisuals(void)
{
    if (!pClearInstructions || !pAddInstruction || !g_cachedInstr)
        return;

    int cDone = 0;
    for (int i = 0; i < g_cBgVisuals; i++)
    {
        __try
        {
            pClearInstructions(g_bgVisuals[i].pVisual);
            if (pAddInstruction(g_bgVisuals[i].pVisual, g_cachedInstr) >= 0)
            {
                g_bgVisuals[i].fDrawn = true;
                cDone++;
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
        }
    }

    if (cDone > 0)
        g_shownSerial = g_renderSerial;

}

// The risky body, kept apart so the hook can guard it without C++ unwinding
bool InjectWallpaperInstruction(void *pVisual)
{
    if (!EnsureWallpaperInstruction())
        return false;

    long hr3 = pAddInstruction(pVisual, g_cachedInstr);
    if (hr3 >= 0)
        g_shownSerial = g_renderSerial;

    return true;
}

// The compositor pulls its background out of the scene while explorer runs
// Putting it back can be a frame late, and that late frame is the black flash
void __cdecl ShowDesktopWindowReplacement_hook(void *pThis, bool fShow,
                                               unsigned __int64 session)
{
    // The logon desktop is not ours to hold up, and holding it there builds
    // a background we then refuse to draw, which is a black one
    bool fSecure = pIsLogonDesktop_orig && pIsLogonDesktop_orig(session);
    bool fWas    = fShow;

    // The caller still gets the last word, it drops the show on its own flag
    if (g_fKeepBg && !fShow && !fSecure)
    {
        fShow = true;
    }


    pShowReplacement_orig(pThis, fShow, session);
}

// Set only around our own rebuild, so a new picture can still be swapped in
thread_local bool g_fAllowTeardown = false;

// Taking the background out of the scene is what leaves the black gap, and
// a rebuild does it three times over, once per desktop, at the worst moment
void __cdecl DestroyDesktopWindowReplacement_hook(unsigned __int64 session)
{
    // The logon desktop tears down as it always did, it is not ours to hold
    bool fSecure = pIsLogonDesktop_orig && pIsLogonDesktop_orig(session);

    // Refusing before our picture is in would leave the stock black fill
    // there for good, because the build that installs it never runs
    if (g_fKeepBg && !fSecure && !g_fAllowTeardown
        && HaveDrawnSession(session))
    {
        return;
    }

    pDestroyReplacement_orig(session);
}

// Replaces the desktop's solid background fill with the published picture
long __cdecl AddDrawSolidBackground_hook(void *pVisual, unsigned long color)
{
    // Proves the compositor actually reaches this on takeover
    static bool s_first = false;
    if (!s_first)
    {
        s_first = true;
        Wh_Log(L"[dwm] AddDrawSolidBackground reached, color %08X secure %d",
               (unsigned)color, (int)g_isSecureDesktop);
    }

    // A bad offset or lifetime here would take dwm down, so guard it and
    // fall back to the stock solid fill on any fault
    bool fHandled = false;
    if (!(g_fExclSecDesk && g_isSecureDesktop))
    {
        __try
        {
            fHandled = InjectWallpaperInstruction(pVisual);
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            fHandled = false;
        }
    }

    // Track it either way, a failed picture is fitted once the share is up
    if (!g_isSecureDesktop)
        RememberBackgroundVisual(g_drawSession, pVisual, fHandled);

    // A stock fill here is a black background, so say which one was built

    if (fHandled)
        return 0;

    return pAddDrawSolidBg_orig(pVisual, color);
}

//---Forced rebuild-----------------------------------------

// A background that was built before the mod loaded holds the stock fill and
// is never built again, because the builder skips a visual that has drawing

// The pointer to the compositor's one instance, and what a window list is
void **g_ppDesktopMgr  = nullptr;
void  *g_pWindowListVt = nullptr;
void  *g_pWindowList   = nullptr;

// The list sits at a different slot per build, 26100 and 19041 read here
// The vtable is what says which one is right, so a wrong slot is never used
static const int c_WindowListSlots[] = { 53, 61 };

bool LooksLikeWindowList(void *p)
{
    if (!p || !g_pWindowListVt)
        return false;

    bool fOk = false;
    __try
    {
        fOk = (*(void **)p == g_pWindowListVt);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
    return fOk;
}

void *FindWindowList(void)
{
    if (g_pWindowList || !g_ppDesktopMgr)
        return g_pWindowList;

    void *pMgr = nullptr;
    __try
    {
        pMgr = *g_ppDesktopMgr;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }

    if (!pMgr)
        return nullptr;

    for (int i = 0; i < ARRAYSIZE(c_WindowListSlots); i++)
    {
        void *p = nullptr;
        __try
        {
            p = ((void **)pMgr)[c_WindowListSlots[i]];
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
        }

        if (LooksLikeWindowList(p))
        {
            Wh_Log(L"[dwm] window list read at slot %d",
                   c_WindowListSlots[i]);
            g_pWindowList = p;
            return p;
        }
    }

    Wh_Log(L"[dwm] window list not found, a stale background cannot be fixed");
    return nullptr;
}

// Bursts of settings broadcasts must not turn into a stream of rebuilds
#define REBUILD_GAP_MS 5000

ULONGLONG g_ullLastRebuild = 0;

// Takes the background out and builds it again, which is the only call that
// reaches the builder, and the builder is where the picture goes in
void ForceBackgroundRebuild(void)
{
    void *pList = FindWindowList();
    if (!pList || !pRecreateReplacement)
        return;

    ULONGLONG ullNow = GetTickCount64();
    if (g_ullLastRebuild != 0 && ullNow - g_ullLastRebuild < REBUILD_GAP_MS)
        return;

    g_ullLastRebuild = ullNow;
    Wh_Log(L"[dwm] rebuilding the background so the picture can go in");

    // Our own teardown refusal has to stand aside for this one call
    g_fAllowTeardown = true;
    __try
    {
        pRecreateReplacement(pList);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }
    g_fAllowTeardown = false;
}

// True once the picture is really in some background, which is when the
// rebuild has done its job and must not be asked for again
bool AnyBackgroundDrawn(void)
{
    for (int i = 0; i < g_cBgVisuals; i++)
    {
        if (g_bgVisuals[i].fDrawn)
            return true;
    }
    return false;
}

// The compositor caches the desktop background from its first build
// This forces one clean rebuild so a late hook is seen before explorer exits
long __cdecl UpdateDesktopWindowReplacement_hook(void *pWindowList,
                                                 unsigned __int64 session)
{
    // The list is simply the first argument here, no reading around for it
    if (!g_pWindowList && pWindowList)
        g_pWindowList = pWindowList;

    // Build the picture here, on the compositor thread and while explorer is
    // still up, so an exit has nothing left to do but hand the instruction over
    __try
    {
        EnsureWallpaperInstruction();
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
    }

    long lr = pUpdateReplacement_orig(pWindowList, session);

    // Clearing empties the visual for an instant, and the shell leaving is
    // the worst moment for that, so a good background is left entirely alone
    bool fAnyUndrawn = false;
    for (int i = 0; i < g_cBgVisuals; i++)
    {
        if (!g_bgVisuals[i].fDrawn)
            fAnyUndrawn = true;
    }

    // A newly published picture is the only other reason to touch it
    static LONG s_triedSerial = -2;
    bool fNewFrame = (g_renderSerial != g_shownSerial
                      && g_renderSerial != s_triedSerial);

    if (g_cachedInstr && g_cBgVisuals > 0 && (fAnyUndrawn || fNewFrame))
    {
        // One attempt per published frame, a failure must not spin
        // Nothing to draw into is not an attempt, that frame comes round again
        if (fNewFrame)
            s_triedSerial = g_renderSerial;

        RefreshBackgroundVisuals();
    }
    return lr;
}

//---New frame watcher--------------------------------------

// The compositor rebuilds its background only when the shell window comes
// or goes, so nothing there ever asks whether the picture changed

// uDWM takes this lock at every entry that touches the scene, and taking
// it is what makes a swap from another thread safe, as OpenGlass does
CRITICAL_SECTION *g_pDwmCS = nullptr;

// The event does the waking, this is only so a missed one costs half a second
#define WATCH_POLL_MS 500

// True when the renderer has published a frame the background is not showing
bool NewFrameWaiting(void)
{
    if (!g_pCtrl && !OpenControlBlock(FALSE))
        return false;

    return g_pCtrl->magic == SHARE_MAGIC
        && g_pCtrl->serial != g_shownSerial;
}

DWORD WINAPI FrameWatchThread(LPVOID pv)
{
    UNREFERENCED_PARAMETER(pv);

    // The picture is decoded through WIC, which is COM
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    HANDLE h[2];
    DWORD  cH = 0;

    // A few tries per frame, so a picture that cannot be read at all does
    // not rebuild eight megabytes twice a second forever
    LONG lTried   = -2;

    // Three and not one, the renderer can recycle a frame while we read it
    int  cAttempt = 0;

    h[cH++] = g_hQuit;
    if (OpenPublishEvent())
        h[cH++] = g_hPublished;
    else
        Wh_Log(L"No published signal, the watcher falls back to looking");

    for (;;)
    {
        DWORD dw = WaitForMultipleObjects(cH, h, FALSE, WATCH_POLL_MS);
        if (dw == WAIT_OBJECT_0)
            break;

        if (!g_fFollowChanges)
            continue;

        // Inside the lock, because the hooks read the same shared block
        EnterCriticalSection(g_pDwmCS);
        __try
        {
            if (NewFrameWaiting())
            {
                if (g_pCtrl->serial != lTried)
                {
                    lTried   = g_pCtrl->serial;
                    cAttempt = 0;
                }

                if (cAttempt < 3)
                {
                    cAttempt++;

                    if (EnsureWallpaperInstruction())
                    {
                        RefreshBackgroundVisuals();

                        // Nothing to swap into means the background was
                        // built before the mod loaded, so ask for a new one
                        if (!AnyBackgroundDrawn())
                            ForceBackgroundRebuild();
                    }
                }
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
        }
        LeaveCriticalSection(g_pDwmCS);
    }

    if (g_hPublished)
    {
        CloseHandle(g_hPublished);
        g_hPublished = nullptr;
    }

    if (SUCCEEDED(hrCo))
        CoUninitialize();

    return 0;
}

void StartFrameWatch(void)
{
    // Without the lock there is no safe moment to touch the scene from here
    if (!g_pDwmCS)
    {
        Wh_Log(L"Compositor lock not read, a new picture waits for the shell");
        return;
    }

    g_hQuit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hQuit)
        return;

    g_hThread = CreateThread(nullptr, 0, FrameWatchThread, nullptr, 0,
                             &g_dwThread);
    if (!g_hThread)
    {
        CloseHandle(g_hQuit);
        g_hQuit = nullptr;
    }
}

// Draws the picture into uDWM's own desktop background, returns false when
// the compositor symbols are missing so the mod stands down on that build
bool InitDwmRenderHook(void)
{
    HMODULE hCodecs = LoadLibraryW(L"windowscodecs.dll");
    auto pProxy = hCodecs
        ? (WICCreateImagingFactory_Proxy_t)GetProcAddress(
              hCodecs, "WICCreateImagingFactory_Proxy")
        : nullptr;
    if (pProxy)
        pProxy(WINCODEC_SDK_VERSION, &g_wicFactory);
    if (!g_wicFactory)
    {
        Wh_Log(L"WIC factory not created, standing down");
        return false;
    }

    HMODULE hUdwm = GetModuleHandleW(L"uDWM.dll");
    if (!hUdwm)
    {
        Wh_Log(L"uDWM not loaded, standing down");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK udwmDllHooks[] = {
        {
            {
                L"public: static long __cdecl CBitmapSource::Create(struct "
                L"IWICBitmap *,struct _MARGINS const *,class CBitmapSource * *)"
            },
            (void **)&pCBitmapSourceCreate,
            nullptr,
            false
        },
        {
            {
                L"public: static long __cdecl CDrawBitmapInstruction::Create("
                L"class CBaseImageProxy *,class CDrawBitmapInstruction * *)"
            },
            (void **)&pCDrawBitmapCreate,
            nullptr,
            true
        },
        {
            {
                L"public: static long __cdecl CDrawImageInstruction::Create("
                L"class CBitmapSource *,struct tagRECT const *,"
                L"class CDrawImageInstruction * *)"
            },
            (void **)&pCDrawImageCreate,
            nullptr,
            true
        },
        {
            {
                L"public: long __cdecl CRenderDataVisual::AddInstruction("
                L"class CRenderDataInstruction *)"
            },
            (void **)&pAddInstruction,
            nullptr,
            false
        },
        {
            {
                L"public: static bool __cdecl CDesktopManager::IsLogonDesktop("
                L"unsigned __int64)"
            },
            (void **)&pIsLogonDesktop_orig,
            (void *)IsLogonDesktop_hook,
            false
        },
        {
            {
                L"public: long __cdecl CDesktopWindowReplacement::"
                L"AddDrawSolidBackgroundInstructions(unsigned long)"
            },
            (void **)&pAddDrawSolidBg_orig,
            (void *)AddDrawSolidBackground_hook,
            false
        },
        {
            {
                L"private: long __cdecl CWindowList::"
                L"UpdateDesktopWindowReplacement(unsigned __int64)"
            },
            (void **)&pUpdateReplacement_orig,
            (void *)UpdateDesktopWindowReplacement_hook,
            false
        },
        {
            {
                L"public: void __cdecl CWindowList::"
                L"RecreateDesktopWindowReplacementForDesktops(void)"
            },
            (void **)&pRecreateReplacement,
            nullptr,
            false
        },
        {
            {
                L"public: void __cdecl CDesktopManager::"
                L"ShowDesktopWindowReplacement(bool,unsigned __int64)"
            },
            (void **)&pShowReplacement_orig,
            (void *)ShowDesktopWindowReplacement_hook,
            false
        },
        {
            {
                L"public: static void __cdecl CDesktopManager::"
                L"DestroyDesktopWindowReplacement(unsigned __int64)"
            },
            (void **)&pDestroyReplacement_orig,
            (void *)DestroyDesktopWindowReplacement_hook,
            false
        },
        {
            {
                L"public: long __cdecl CRenderDataVisual::"
                L"ClearInstructions(void)"
            },
            (void **)&pClearInstructions,
            nullptr,
            false
        },
        {
            {
                L"public: unsigned long __cdecl CBaseObject::Release(void)"
            },
            (void **)&pBaseRelease,
            nullptr,
            true
        },
        {
            {
                L"public: static class CDwmCS CDesktopManager::s_csDwmInstance"
            },
            (void **)&g_pDwmCS,
            nullptr,
            true
        },
        {
            {
                L"private: static class CDesktopManager * CDesktopManager::"
                L"s_pDesktopManagerInstance"
            },
            (void **)&g_ppDesktopMgr,
            nullptr,
            true
        },
        {
            {
                L"const CWindowList::`vftable'"
            },
            (void **)&g_pWindowListVt,
            nullptr,
            true
        }
    };

    if (!WindhawkUtils::HookSymbols(hUdwm, udwmDllHooks, ARRAYSIZE(udwmDllHooks)))
    {
        Wh_Log(L"uDWM symbols not hooked, standing down");
        return false;
    }

    // 19041 draws through CDrawImageInstruction, 26100 through CDrawBitmap
    if (!pCDrawImageCreate && !pCDrawBitmapCreate)
    {
        Wh_Log(L"No draw instruction on this build, standing down");
        return false;
    }

    Wh_Log(L"Compositor draw path, %s",
           pCDrawImageCreate ? L"image instruction" : L"bitmap instruction");

    // All three are needed to follow a change, so say which one is missing
    Wh_Log(L"Lock %p, instance %p, list type %p, release %p",
           g_pDwmCS, g_ppDesktopMgr, g_pWindowListVt, pBaseRelease);
    return true;
}

BOOL Wh_ModInit(void)
{
    // Documented as 0 normal, 1 Safe Mode, 2 Safe Mode with networking
    if (GetSystemMetrics(SM_CLEANBOOT) != 0)
    {
        Wh_Log(L"Safe Mode detected, standing down");
        return FALSE;
    }

    WCHAR szExe[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, szExe, ARRAYSIZE(szExe));

    PCWSTR pszName = wcsrchr(szExe, L'\\');
    pszName = pszName ? pszName + 1 : szExe;

    g_fIsExplorer = (0 == _wcsicmp(pszName, L"explorer.exe"));
    g_fIsDwm      = (0 == _wcsicmp(pszName, L"dwm.exe"));

    if (!g_fIsExplorer && !g_fIsDwm
        && 0 != _wcsicmp(pszName, L"sihost.exe"))
        return FALSE;

    // Explorer only bends the layout, it holds no window of its own
    if (g_fIsExplorer)
    {
        InstallLayoutHooks();
        return TRUE;
    }

    // The compositor draws the picture straight into its own background
    // No render hook on a build without the symbols means no wallpaper there
    if (g_fIsDwm)
    {
        if (InitDwmRenderHook())
        {
            StartFrameWatch();
            Wh_Log(L"DWM render hook up, picture drawn in the desktop background");
            return TRUE;
        }
        return FALSE;
    }

    // sihost renders the picture and publishes it for the compositor
    g_hQuit = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_hQuit)
        return FALSE;

    ResolveWatermark();
    HoldLateAtLogoff();

    g_hThread = CreateThread(nullptr, 0, PublisherThread, nullptr, 0,
                             &g_dwThread);
    if (!g_hThread)
    {
        CloseHandle(g_hQuit);
        g_hQuit = nullptr;
        return FALSE;
    }

    Wh_Log(L"Desktop publisher up in %s, pid %u", pszName,
           GetCurrentProcessId());
    return TRUE;
}

// True only when this explorer already owns the desktop, which means the mod
// was switched on mid session rather than loaded as explorer was starting
BOOL ThisExplorerOwnsDesktop(void)
{
    HWND  hShell = GetShellWindow();
    DWORD pid    = 0;

    if (!hShell)
        return FALSE;

    GetWindowThreadProcessId(hShell, &pid);
    return pid == GetCurrentProcessId();
}

// The engine only applies the hooks once Wh_ModInit has returned
// A finished bitmap needs asking to redraw, a starting explorer does not
void Wh_ModAfterInit(void)
{
    // Repainting a desktop that is still coming up only delays the icons
    // and republishes the picture, which stalls the compositor as well
    if (g_fIsExplorer && ThisExplorerOwnsDesktop())
        RepaintShellDesktop();
}

void Wh_ModUninit(void)
{
    // The hooks are already off by here, so this redraw comes out stock
    if (g_fIsExplorer)
    {
        RepaintShellDesktop();
        return;
    }

    if (g_hQuit)
        SetEvent(g_hQuit);

    if (g_hwndPub && IsWindow(g_hwndPub))
        PostMessageW(g_hwndPub, WM_CLOSE, 0, 0);

    if (g_dwThread)
        PostThreadMessageW(g_dwThread, WM_NULL, 0, 0);

    // A live window whose procedure has unloaded takes the process down
    if (g_hThread)
    {
        if (WaitForSingleObject(g_hThread, 10000) == WAIT_TIMEOUT)
            Wh_Log(L"Publisher thread did not stop, leaving it alone");

        CloseHandle(g_hThread);
        g_hThread = nullptr;
    }

    if (g_hQuit)
    {
        CloseHandle(g_hQuit);
        g_hQuit = nullptr;
    }

    RestoreShutdownOrder();
}

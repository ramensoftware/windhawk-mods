// ==WindhawkMod==
// @id              icon-viewer-properties
// @name            Icon Viewer Properties Tab
// @description     Adds an "Icons" tab to the Windows Properties dialog for EXE, DLL, ICO, MUN and other icon-containing files, allowing viewing, copying, and saving embedded icons.
// @version         0.4
// @author          Jäkubix
// @github          https://github.com/jakubix30
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -luser32 -lgdi32 -lshell32 -lcomdlg32 -lcomctl32 -lole32 -lgdiplus
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Icon Viewer Properties Tab

Adds an **Icons** tab to the standard Windows file Properties dialog (similar to Bot Productions IconViewer), supporting Windows 10 and Windows 11 natively.

![Icon Viewer Properties Tab](https://raw.githubusercontent.com/jakubix30/mods-windhawk/main/icon_viewer.png)

### Features
- Works with `.exe`, `.dll`, `.ico`, `.ocx`, `.cpl`, `.scr`, `.icl`, and Windows `.mun` resource files.
- Lists all embedded icon groups (`#1`, `#2`, or named resources) with thumbnails.
- Lists all device images per icon group (e.g., `256x256, 32-bit (PNG)`, `48x48, 32-bit`, `16x16, 4-bit`).
- Renders a live preview with alpha transparency.
- **Preview background toggle**: Switch between light and dark backgrounds (**Dark bg** / **Light bg**) to easily view white and light-colored icons.
- **Copy**: Copies the selected icon image to the clipboard.
- **Save...**: Saves the selected icon group (`.ico`), single device image (`.ico`), or PNG image (`.png`).
- **Export All...**: Extracts all icon groups from the file into a chosen folder as `.ico` files.

### Third-Party File Managers
By default, this mod only targets `explorer.exe`. To use the **Icons** tab in 64-bit third-party file managers or other programs, open the mod's **Advanced** tab in Windhawk and add the executable name (e.g. `dopus.exe` for Directory Opus or `TOTALCMD64.EXE` for 64-bit Total Commander) to **Custom process inclusion list**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- tabTitle: Icons
  $name: Tab title
  $description: Title of the added Properties tab
- defaultDarkBackground: false
  $name: Dark background by default
  $description: Start the Icons tab with a dark background so white and light icons are clearly visible
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <gdiplus.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Settings & Globals
// ---------------------------------------------------------------------------

static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static WCHAR g_tabTitle[128] = L"Icons";
static std::atomic<bool> g_defaultDarkBackground{false};

static std::atomic<int> g_hookCallsInFlight{0};
static std::atomic<bool> g_unloading{false};
static SRWLOCK g_openSheetsLock = SRWLOCK_INIT;
static std::vector<HWND>* g_openSheets = nullptr;

struct HookCallScope {
    HookCallScope() { g_hookCallsInFlight.fetch_add(1, std::memory_order_acq_rel); }
    ~HookCallScope() { g_hookCallsInFlight.fetch_sub(1, std::memory_order_release); }
};

static void RegisterOpenSheet(HWND hwnd) {
    if (!hwnd) return;
    AcquireSRWLockExclusive(&g_openSheetsLock);
    if (!g_openSheets) {
        g_openSheets = new std::vector<HWND>();
    }
    if (std::find(g_openSheets->begin(), g_openSheets->end(), hwnd) == g_openSheets->end()) {
        g_openSheets->push_back(hwnd);
    }
    ReleaseSRWLockExclusive(&g_openSheetsLock);
}

static void UnregisterOpenSheet(HWND hwnd) {
    if (!hwnd) return;
    AcquireSRWLockExclusive(&g_openSheetsLock);
    if (g_openSheets) {
        g_openSheets->erase(
            std::remove(g_openSheets->begin(), g_openSheets->end(), hwnd),
            g_openSheets->end());
    }
    ReleaseSRWLockExclusive(&g_openSheetsLock);
}

static std::wstring GetTabTitleSetting() {
    AcquireSRWLockShared(&g_settingsLock);
    std::wstring title = g_tabTitle[0] ? g_tabTitle : L"Icons";
    ReleaseSRWLockShared(&g_settingsLock);
    return title;
}

static ULONG_PTR g_gdiplusToken = 0;

using PropertySheetW_t = INT_PTR(WINAPI*)(LPCPROPSHEETHEADERW);
using CreatePropertySheetPageW_t = HPROPSHEETPAGE(WINAPI*)(LPCPROPSHEETPAGEW);
using SHOpenPropSheetW_t = BOOL(WINAPI*)(LPCWSTR, HKEY[], UINT, const CLSID*, IDataObject*, IShellBrowser*, LPCWSTR);

static PropertySheetW_t g_origPropertySheetW = nullptr;
static CreatePropertySheetPageW_t g_comctlCreatePropertySheetPageW = nullptr;
static SHOpenPropSheetW_t g_origSHOpenPropSheetW = nullptr;

static thread_local std::wstring tls_pendingFilePath;

// ---------------------------------------------------------------------------
// Icon Binary Structures
// ---------------------------------------------------------------------------

#pragma pack(push, 2)
struct GRPICONDIRENTRY {
    BYTE  bWidth;
    BYTE  bHeight;
    BYTE  bColorCount;
    BYTE  bReserved;
    WORD  wPlanes;
    WORD  wBitCount;
    DWORD dwBytesInRes;
    WORD  nID;
};

struct GRPICONDIR {
    WORD idReserved;
    WORD idType;
    WORD idCount;
    GRPICONDIRENTRY idEntries[1];
};

struct ICONDIRENTRY_FILE {
    BYTE  bWidth;
    BYTE  bHeight;
    BYTE  bColorCount;
    BYTE  bReserved;
    WORD  wPlanes;
    WORD  wBitCount;
    DWORD dwBytesInRes;
    DWORD dwImageOffset;
};

struct ICONDIR_FILE {
    WORD idReserved;
    WORD idType;
    WORD idCount;
    ICONDIRENTRY_FILE idEntries[1];
};
#pragma pack(pop)

struct IconImage {
    int width = 0;
    int height = 0;
    int bitCount = 0;
    bool isPng = false;
    std::vector<BYTE> rawData;
    std::wstring label;
};

struct IconGroup {
    std::wstring name;
    std::vector<IconImage> images;
};

// ---------------------------------------------------------------------------
// Helpers: String, Path, PNG/DIB Parsing
// ---------------------------------------------------------------------------

static std::wstring ToLower(std::wstring s) {
    for (wchar_t& c : s) {
        c = towlower(c);
    }
    return s;
}

static const wchar_t* GetFileNamePart(const std::wstring& path) {
    size_t pos = path.find_last_of(L"\\/");
    return (pos == std::wstring::npos) ? path.c_str() : (path.c_str() + pos + 1);
}

static bool IsSupportedExtension(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos) return false;
    std::wstring ext = ToLower(path.substr(dot));
    return ext == L".exe" || ext == L".dll" || ext == L".ico" ||
           ext == L".ocx" || ext == L".cpl" || ext == L".scr" ||
           ext == L".icl" || ext == L".mun";
}

static bool IsPngBytes(const BYTE* data, size_t size) {
    static const BYTE kPngSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    return size >= 24 && std::memcmp(data, kPngSig, 8) == 0;
}

static uint32_t ReadBE32(const BYTE* p) {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) |
           (uint32_t(p[2]) << 8) | uint32_t(p[3]);
}

static void ParseIconImageMetadata(IconImage& img, int fallbackW, int fallbackH, int fallbackBpp) {
    img.width = (fallbackW == 0) ? 256 : fallbackW;
    img.height = (fallbackH == 0) ? 256 : fallbackH;
    img.bitCount = fallbackBpp;
    img.isPng = IsPngBytes(img.rawData.data(), img.rawData.size());

    if (img.isPng) {
        if (img.rawData.size() >= 26 && std::memcmp(img.rawData.data() + 12, "IHDR", 4) == 0) {
            img.width = static_cast<int>(ReadBE32(img.rawData.data() + 16));
            img.height = static_cast<int>(ReadBE32(img.rawData.data() + 20));
            BYTE bitDepth = img.rawData[24];
            BYTE colorType = img.rawData[25];
            int channels = 1;
            if (colorType == 2) channels = 3;
            else if (colorType == 4) channels = 2;
            else if (colorType == 6) channels = 4;
            img.bitCount = bitDepth * channels;
        }
    } else if (img.rawData.size() >= sizeof(BITMAPINFOHEADER)) {
        const auto* bih = reinterpret_cast<const BITMAPINFOHEADER*>(img.rawData.data());
        if (bih->biSize >= sizeof(BITMAPINFOHEADER) && bih->biWidth > 0 && bih->biHeight != 0) {
            img.width = bih->biWidth;
            img.height = (bih->biHeight > 0 ? bih->biHeight : -bih->biHeight) / 2;
            if (bih->biBitCount > 0) {
                img.bitCount = bih->biBitCount;
            }
        }
    }

    if (img.bitCount <= 0) img.bitCount = 32;
    img.width = std::clamp(img.width, 1, 1024);
    img.height = std::clamp(img.height, 1, 1024);

    wchar_t buf[64];
    if (img.isPng) {
        swprintf_s(buf, L"%dx%d, %d-bit (PNG)", img.width, img.height, img.bitCount);
    } else {
        swprintf_s(buf, L"%dx%d, %d-bit", img.width, img.height, img.bitCount);
    }
    img.label = buf;
}

static bool LoadIconsFromIcoFile(const std::wstring& path, std::vector<IconGroup>& outGroups) {
    HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hFile, &fileSize) || fileSize.QuadPart < static_cast<LONGLONG>(sizeof(ICONDIR_FILE)) ||
        fileSize.QuadPart > 64 * 1024 * 1024) {
        CloseHandle(hFile);
        return false;
    }

    std::vector<BYTE> data(static_cast<size_t>(fileSize.QuadPart));
    DWORD bytesRead = 0;
    BOOL ok = ReadFile(hFile, data.data(), static_cast<DWORD>(data.size()), &bytesRead, nullptr);
    CloseHandle(hFile);
    if (!ok || bytesRead != data.size()) return false;

    const auto* dir = reinterpret_cast<const ICONDIR_FILE*>(data.data());
    if (dir->idReserved != 0 || dir->idType != 1 || dir->idCount == 0) return false;

    size_t entriesSize = offsetof(ICONDIR_FILE, idEntries) + dir->idCount * sizeof(ICONDIRENTRY_FILE);
    if (entriesSize > data.size()) return false;

    IconGroup grp;
    grp.name = L"#1";
    for (WORD i = 0; i < dir->idCount; ++i) {
        const auto& e = dir->idEntries[i];
        if (e.dwImageOffset > data.size() || e.dwBytesInRes > data.size() - e.dwImageOffset ||
            e.dwBytesInRes == 0) {
            continue;
        }
        IconImage img;
        img.rawData.assign(data.data() + e.dwImageOffset,
                           data.data() + e.dwImageOffset + e.dwBytesInRes);
        ParseIconImageMetadata(img, e.bWidth, e.bHeight, e.wBitCount);
        grp.images.push_back(std::move(img));
    }

    if (grp.images.empty()) return false;
    outGroups.push_back(std::move(grp));
    return true;
}

struct EnumIconsContext {
    std::vector<IconGroup>* groups;
};

static BOOL CALLBACK EnumResNameProc(HMODULE hMod, LPCWSTR /*lpType*/, LPWSTR lpName, LONG_PTR lParam) {
    auto* ctx = reinterpret_cast<EnumIconsContext*>(lParam);
    HRSRC hGrpRes = FindResourceW(hMod, lpName, RT_GROUP_ICON);
    if (!hGrpRes) return TRUE;

    HGLOBAL hGrpMem = LoadResource(hMod, hGrpRes);
    if (!hGrpMem) return TRUE;

    DWORD grpSize = SizeofResource(hMod, hGrpRes);
    const auto* grpDir = reinterpret_cast<const GRPICONDIR*>(LockResource(hGrpMem));
    if (!grpDir || grpSize < sizeof(WORD) * 3) return TRUE;

    IconGroup group;
    if (IS_INTRESOURCE(lpName)) {
        wchar_t buf[32];
        swprintf_s(buf, L"#%u", static_cast<unsigned>(reinterpret_cast<ULONG_PTR>(lpName)));
        group.name = buf;
    } else {
        group.name = lpName;
    }

    WORD count = grpDir->idCount;
    size_t maxCount = (grpSize - offsetof(GRPICONDIR, idEntries)) / sizeof(GRPICONDIRENTRY);
    if (count > maxCount) count = static_cast<WORD>(maxCount);

    for (WORD i = 0; i < count; ++i) {
        const auto& e = grpDir->idEntries[i];
        HRSRC hIconRes = FindResourceW(hMod, MAKEINTRESOURCEW(e.nID), RT_ICON);
        if (!hIconRes) continue;
        HGLOBAL hIconMem = LoadResource(hMod, hIconRes);
        if (!hIconMem) continue;
        DWORD iconSize = SizeofResource(hMod, hIconRes);
        const BYTE* iconBytes = reinterpret_cast<const BYTE*>(LockResource(hIconMem));
        if (!iconBytes || iconSize == 0) continue;

        IconImage img;
        img.rawData.assign(iconBytes, iconBytes + iconSize);
        ParseIconImageMetadata(img, e.bWidth, e.bHeight, e.wBitCount);
        group.images.push_back(std::move(img));
    }

    if (!group.images.empty()) {
        std::sort(group.images.begin(), group.images.end(), [](const IconImage& a, const IconImage& b) {
            if (a.width != b.width) return a.width > b.width;
            return a.bitCount > b.bitCount;
        });
        ctx->groups->push_back(std::move(group));
    }
    return TRUE;
}

static BOOL CALLBACK HasAnyIconsEnumProc(HMODULE /*hMod*/, LPCWSTR /*lpType*/, LPWSTR /*lpName*/, LONG_PTR lParam) {
    *reinterpret_cast<bool*>(lParam) = true;
    return FALSE; // Stop at first RT_GROUP_ICON
}

static bool HasAnyIcons(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    if (dot != std::wstring::npos && ToLower(path.substr(dot)) == L".ico") {
        HANDLE hFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile == INVALID_HANDLE_VALUE) return false;
        ICONDIR_FILE hdr{};
        DWORD read = 0;
        BOOL ok = ReadFile(hFile, &hdr, sizeof(WORD) * 3, &read, nullptr);
        CloseHandle(hFile);
        return ok && read == sizeof(WORD) * 3 &&
               hdr.idReserved == 0 && hdr.idType == 1 && hdr.idCount > 0;
    }

    HMODULE hMod = LoadLibraryExW(path.c_str(), nullptr,
                                  LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!hMod) return false;

    bool found = false;
    EnumResourceNamesW(hMod, RT_GROUP_ICON, HasAnyIconsEnumProc, reinterpret_cast<LONG_PTR>(&found));
    FreeLibrary(hMod);
    return found;
}

static bool LoadIconsFromFile(const std::wstring& path, std::vector<IconGroup>& outGroups) {
    outGroups.clear();
    size_t dot = path.find_last_of(L'.');
    if (dot != std::wstring::npos && ToLower(path.substr(dot)) == L".ico") {
        return LoadIconsFromIcoFile(path, outGroups);
    }

    HMODULE hMod = LoadLibraryExW(path.c_str(), nullptr,
                                  LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!hMod) return false;

    EnumIconsContext ctx{&outGroups};
    EnumResourceNamesW(hMod, RT_GROUP_ICON, EnumResNameProc, reinterpret_cast<LONG_PTR>(&ctx));
    FreeLibrary(hMod);

    return !outGroups.empty();
}

static HICON CreateHIconFromImage(const IconImage& img, int targetW, int targetH) {
    if (img.rawData.empty()) return nullptr;
    return CreateIconFromResourceEx(const_cast<PBYTE>(img.rawData.data()),
                                    static_cast<DWORD>(img.rawData.size()),
                                    TRUE, 0x00030000, targetW, targetH, LR_DEFAULTCOLOR);
}

static HICON CreateBestThumbForGroup(const IconGroup& grp, int thumbSize) {
    if (grp.images.empty()) return nullptr;
    const IconImage* best = &grp.images.front();
    for (const auto& img : grp.images) {
        if (img.width >= thumbSize && (best->width < thumbSize || img.width < best->width)) {
            best = &img;
        } else if (best->width < thumbSize && img.width > best->width) {
            best = &img;
        }
    }
    HICON hIcon = CreateHIconFromImage(*best, thumbSize, thumbSize);
    if (!hIcon) {
        hIcon = CreateHIconFromImage(*best, 0, 0);
    }
    return hIcon;
}

// ---------------------------------------------------------------------------
// Save & Clipboard Helpers
// ---------------------------------------------------------------------------

static bool WriteIcoFile(const std::wstring& outPath, const std::vector<const IconImage*>& imgs) {
    if (imgs.empty()) return false;

    HANDLE hFile = CreateFileW(outPath.c_str(), GENERIC_WRITE, 0, nullptr,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return false;

    WORD count = static_cast<WORD>(std::min<size_t>(imgs.size(), 65535));
    DWORD headerSize = static_cast<DWORD>(offsetof(ICONDIR_FILE, idEntries) + count * sizeof(ICONDIRENTRY_FILE));
    std::vector<BYTE> header(headerSize, 0);

    auto* dir = reinterpret_cast<ICONDIR_FILE*>(header.data());
    dir->idReserved = 0;
    dir->idType = 1;
    dir->idCount = count;

    DWORD offset = headerSize;
    for (WORD i = 0; i < count; ++i) {
        const IconImage* img = imgs[i];
        auto& e = dir->idEntries[i];
        e.bWidth = (img->width >= 256) ? 0 : static_cast<BYTE>(img->width);
        e.bHeight = (img->height >= 256) ? 0 : static_cast<BYTE>(img->height);
        e.bColorCount = (img->bitCount == 1) ? 2 : ((img->bitCount <= 4) ? 16 : 0);
        e.bReserved = 0;
        e.wPlanes = 1;
        e.wBitCount = static_cast<WORD>(img->bitCount);
        e.dwBytesInRes = static_cast<DWORD>(img->rawData.size());
        e.dwImageOffset = offset;
        offset += e.dwBytesInRes;
    }

    DWORD written = 0;
    BOOL ok = WriteFile(hFile, header.data(), headerSize, &written, nullptr) && (written == headerSize);
    if (ok) {
        for (WORD i = 0; i < count; ++i) {
            const auto& raw = imgs[i]->rawData;
            if (!WriteFile(hFile, raw.data(), static_cast<DWORD>(raw.size()), &written, nullptr) ||
                written != raw.size()) {
                ok = FALSE;
                break;
            }
        }
    }

    CloseHandle(hFile);
    return ok != FALSE;
}

static bool GetEncoderClsid(const WCHAR* format, CLSID* pClsid) {
    UINT num = 0, size = 0;
    Gdiplus::GetImageEncodersSize(&num, &size);
    if (size == 0) return false;
    std::vector<BYTE> buf(size);
    auto* pInfo = reinterpret_cast<Gdiplus::ImageCodecInfo*>(buf.data());
    Gdiplus::GetImageEncoders(num, size, pInfo);
    for (UINT i = 0; i < num; ++i) {
        if (wcscmp(pInfo[i].MimeType, format) == 0) {
            *pClsid = pInfo[i].Clsid;
            return true;
        }
    }
    return false;
}

static HBITMAP Create32bppBitmapFromIcon(HICON hIcon, int w, int h) {
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC hdcScreen = GetDC(nullptr);
    HBITMAP hBmp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (hBmp && bits) {
        std::memset(bits, 0, static_cast<size_t>(w) * h * 4);
        HDC hdcMem = CreateCompatibleDC(hdcScreen);
        HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);
        DrawIconEx(hdcMem, 0, 0, hIcon, w, h, 0, nullptr, DI_NORMAL);
        SelectObject(hdcMem, oldBmp);
        DeleteDC(hdcMem);
    }
    ReleaseDC(nullptr, hdcScreen);
    return hBmp;
}

static bool WritePngFile(const std::wstring& outPath, const IconImage& img) {
    if (img.isPng) {
        HANDLE hFile = CreateFileW(outPath.c_str(), GENERIC_WRITE, 0, nullptr,
                                   CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (hFile == INVALID_HANDLE_VALUE) return false;
        DWORD written = 0;
        BOOL ok = WriteFile(hFile, img.rawData.data(), static_cast<DWORD>(img.rawData.size()), &written, nullptr);
        CloseHandle(hFile);
        return ok && written == img.rawData.size();
    }

    HICON hIcon = CreateHIconFromImage(img, img.width, img.height);
    if (!hIcon) return false;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = img.width;
    bmi.bmiHeader.biHeight = -img.height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC hdcScreen = GetDC(nullptr);
    HBITMAP hBmp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool saved = false;
    if (hBmp && bits) {
        std::memset(bits, 0, static_cast<size_t>(img.width) * img.height * 4);
        HDC hdcMem = CreateCompatibleDC(hdcScreen);
        HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);
        DrawIconEx(hdcMem, 0, 0, hIcon, img.width, img.height, 0, nullptr, DI_NORMAL);
        SelectObject(hdcMem, oldBmp);
        DeleteDC(hdcMem);

        CLSID pngClsid{};
        if (GetEncoderClsid(L"image/png", &pngClsid)) {
            Gdiplus::Bitmap bmp(img.width, img.height, img.width * 4, PixelFormat32bppPARGB,
                                static_cast<BYTE*>(bits));
            saved = (bmp.Save(outPath.c_str(), &pngClsid, nullptr) == Gdiplus::Ok);
        }
        DeleteObject(hBmp);
    }
    ReleaseDC(nullptr, hdcScreen);
    DestroyIcon(hIcon);
    return saved;
}

static bool CopyIconImageToClipboard(HWND hwnd, const IconImage& img) {
    HICON hIcon = CreateHIconFromImage(img, img.width, img.height);
    if (!hIcon) return false;

    HBITMAP hBmp = Create32bppBitmapFromIcon(hIcon, img.width, img.height);
    DestroyIcon(hIcon);
    if (!hBmp) return false;

    if (!OpenClipboard(hwnd)) {
        DeleteObject(hBmp);
        return false;
    }
    EmptyClipboard();
    if (!SetClipboardData(CF_BITMAP, hBmp)) {
        DeleteObject(hBmp);
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    return true;
}

// ---------------------------------------------------------------------------
// Property Page UI & State
// ---------------------------------------------------------------------------

enum ControlId {
    IDC_HEADER_LABEL = 1001,
    IDC_ICON_LIST    = 1002,
    IDC_DEVICE_LABEL = 1003,
    IDC_DEVICE_LIST  = 1004,
    IDC_PREVIEW_LABEL= 1005,
    IDC_PREVIEW_BOX  = 1006,
    IDC_BTN_COPY     = 1007,
    IDC_BTN_SAVE     = 1008,
    IDC_BTN_EXPORT   = 1009,
    IDC_BTN_THEME    = 1010,
};

static constexpr COLORREF kDarkBgColor = RGB(32, 32, 32);
static constexpr COLORREF kDarkTextColor = RGB(240, 240, 240);

struct IconsPageState {
    std::wstring filePath;
    std::wstring tabTitle;
    std::vector<BYTE> dlgTemplateBuf; // Must stay alive until PSPCB_RELEASE!
    std::vector<IconGroup> groups;
    HIMAGELIST hImageList = nullptr;
    HFONT hFont = nullptr;
    HICON hPreviewIcon = nullptr;
    HBRUSH hDarkBrush = nullptr;
    bool darkBg = false;
    int selectedGroup = -1;
    int selectedImage = -1;

    ~IconsPageState() {
        if (hPreviewIcon) DestroyIcon(hPreviewIcon);
        if (hImageList) ImageList_Destroy(hImageList);
        if (hFont) DeleteObject(hFont);
        if (hDarkBrush) DeleteObject(hDarkBrush);
    }
};

static void ApplyBackgroundTheme(HWND hwndDlg, IconsPageState* state) {
    COLORREF bk = state->darkBg ? kDarkBgColor : GetSysColor(COLOR_WINDOW);
    COLORREF fg = state->darkBg ? kDarkTextColor : GetSysColor(COLOR_WINDOWTEXT);

    HWND hList = GetDlgItem(hwndDlg, IDC_ICON_LIST);
    if (hList) {
        ListView_SetBkColor(hList, bk);
        ListView_SetTextBkColor(hList, bk);
        ListView_SetTextColor(hList, fg);
        InvalidateRect(hList, nullptr, TRUE);
    }

    HWND hPreview = GetDlgItem(hwndDlg, IDC_PREVIEW_BOX);
    if (hPreview) {
        InvalidateRect(hPreview, nullptr, TRUE);
    }

    HWND hBtnTheme = GetDlgItem(hwndDlg, IDC_BTN_THEME);
    if (hBtnTheme) {
        SetWindowTextW(hBtnTheme, state->darkBg ? L"Light bg" : L"Dark bg");
    }
}

static int ScaleDpi(int px, UINT dpi) {
    return MulDiv(px, static_cast<int>(dpi), 96);
}

static void UpdatePreviewIcon(HWND hwndDlg, IconsPageState* state) {
    if (state->hPreviewIcon) {
        DestroyIcon(state->hPreviewIcon);
        state->hPreviewIcon = nullptr;
    }
    if (state->selectedGroup >= 0 && state->selectedGroup < static_cast<int>(state->groups.size())) {
        const auto& grp = state->groups[state->selectedGroup];
        if (state->selectedImage >= 0 && state->selectedImage < static_cast<int>(grp.images.size())) {
            const auto& img = grp.images[state->selectedImage];
            state->hPreviewIcon = CreateHIconFromImage(img, img.width, img.height);
        }
    }
    HWND hPreview = GetDlgItem(hwndDlg, IDC_PREVIEW_BOX);
    if (hPreview) {
        InvalidateRect(hPreview, nullptr, TRUE);
    }
    BOOL hasSelection = (state->hPreviewIcon != nullptr);
    EnableWindow(GetDlgItem(hwndDlg, IDC_BTN_COPY), hasSelection);
    EnableWindow(GetDlgItem(hwndDlg, IDC_BTN_SAVE), hasSelection);
}

static void PopulateDeviceImages(HWND hwndDlg, IconsPageState* state, int groupIdx) {
    HWND hList = GetDlgItem(hwndDlg, IDC_DEVICE_LIST);
    SendMessageW(hList, LB_RESETCONTENT, 0, 0);
    state->selectedGroup = groupIdx;
    state->selectedImage = -1;

    if (groupIdx >= 0 && groupIdx < static_cast<int>(state->groups.size())) {
        const auto& grp = state->groups[groupIdx];
        for (const auto& img : grp.images) {
            SendMessageW(hList, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(img.label.c_str()));
        }
        if (!grp.images.empty()) {
            SendMessageW(hList, LB_SETCURSEL, 0, 0);
            state->selectedImage = 0;
        }
    }
    UpdatePreviewIcon(hwndDlg, state);
}

static void LayoutPageControls(HWND hwndDlg) {
    RECT rc{};
    GetClientRect(hwndDlg, &rc);
    UINT dpi = GetDpiForWindow(hwndDlg);
    if (dpi == 0) dpi = 96;

    int pad = ScaleDpi(10, dpi);
    int gap = ScaleDpi(6, dpi);
    int labelH = ScaleDpi(16, dpi);
    int btnH = ScaleDpi(24, dpi);
    int btnW = ScaleDpi(68, dpi);
    int exportW = ScaleDpi(86, dpi);
    int themeW = ScaleDpi(74, dpi);
    int bottomH = ScaleDpi(110, dpi);

    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    int innerW = std::max(100, w - 2 * pad);

    MoveWindow(GetDlgItem(hwndDlg, IDC_HEADER_LABEL), pad, pad, innerW, labelH, TRUE);

    int listTop = pad + labelH + ScaleDpi(4, dpi);
    int bottomAreaTop = h - pad - btnH - gap - bottomH - labelH - ScaleDpi(4, dpi);
    int listH = std::max(ScaleDpi(80, dpi), bottomAreaTop - listTop - gap);

    HWND hIconList = GetDlgItem(hwndDlg, IDC_ICON_LIST);
    MoveWindow(hIconList, pad, listTop, innerW, listH, TRUE);

    if (hIconList) {
        RECT listRc{};
        GetClientRect(hIconList, &listRc);
        int availW = std::max(1, static_cast<int>(listRc.right - listRc.left));
        int minColW = ScaleDpi(66, dpi);
        int cols = std::max(1, availW / minColW);
        int colW = std::max(ScaleDpi(48, dpi), availW / cols);
        ListView_SetIconSpacing(hIconList, colW, ScaleDpi(62, dpi));
        ListView_Arrange(hIconList, LVA_DEFAULT);
    }

    int secLabelY = listTop + listH + gap;
    int deviceW = ScaleDpi(175, dpi);
    MoveWindow(GetDlgItem(hwndDlg, IDC_DEVICE_LABEL), pad, secLabelY, deviceW, labelH, TRUE);

    int previewX = pad + deviceW + gap;
    int previewW = std::max(ScaleDpi(90, dpi), innerW - deviceW - gap);
    MoveWindow(GetDlgItem(hwndDlg, IDC_PREVIEW_LABEL), previewX, secLabelY, previewW, labelH, TRUE);

    int secBodyY = secLabelY + labelH + ScaleDpi(4, dpi);
    MoveWindow(GetDlgItem(hwndDlg, IDC_DEVICE_LIST), pad, secBodyY, deviceW, bottomH, TRUE);
    MoveWindow(GetDlgItem(hwndDlg, IDC_PREVIEW_BOX), previewX, secBodyY, previewW, bottomH, TRUE);

    int btnY = secBodyY + bottomH + gap;
    MoveWindow(GetDlgItem(hwndDlg, IDC_BTN_COPY), pad, btnY, btnW, btnH, TRUE);
    MoveWindow(GetDlgItem(hwndDlg, IDC_BTN_SAVE), pad + btnW + gap, btnY, btnW, btnH, TRUE);
    MoveWindow(GetDlgItem(hwndDlg, IDC_BTN_EXPORT), pad + (btnW + gap) * 2, btnY, exportW, btnH, TRUE);
    int themeX = std::max(pad + (btnW + gap) * 2 + exportW + gap, pad + innerW - themeW);
    MoveWindow(GetDlgItem(hwndDlg, IDC_BTN_THEME), themeX, btnY, themeW, btnH, TRUE);
}

static std::wstring SanitizeResourceFileName(const std::wstring& rawName) {
    std::wstring name = rawName;
    if (!name.empty() && name[0] == L'#') {
        name = L"icon_" + name.substr(1);
    }

    std::wstring clean;
    clean.reserve(std::min<size_t>(name.size(), 100));
    for (wchar_t ch : name) {
        if (clean.size() >= 100) break;
        if (ch < 0x20 || ch == L'\\' || ch == L'/' || ch == L':' ||
            ch == L'*' || ch == L'?' || ch == L'"' || ch == L'<' ||
            ch == L'>' || ch == L'|') {
            clean.push_back(L'_');
        } else {
            clean.push_back(ch);
        }
    }
    while (!clean.empty() && (clean.back() == L' ' || clean.back() == L'.')) {
        clean.pop_back();
    }
    return clean.empty() ? L"icon" : clean;
}

static void HandleSaveButton(HWND hwndDlg, IconsPageState* state) {
    if (state->selectedGroup < 0 || state->selectedImage < 0) return;
    const auto& grp = state->groups[state->selectedGroup];
    const auto& img = grp.images[state->selectedImage];

    wchar_t fileBuf[MAX_PATH] = {};
    std::wstring defaultName = SanitizeResourceFileName(grp.name) + L".ico";
    wcsncpy_s(fileBuf, defaultName.c_str(), _TRUNCATE);

    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwndDlg;
    ofn.lpstrFilter = L"Icon Group (*.ico)\0*.ico\0Single Icon Image (*.ico)\0*.ico\0PNG Image (*.png)\0*.png\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"ico";
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;

    if (!GetSaveFileNameW(&ofn)) return;

    bool ok = false;
    if (ofn.nFilterIndex == 1) {
        std::vector<const IconImage*> all;
        all.reserve(grp.images.size());
        for (const auto& item : grp.images) all.push_back(&item);
        ok = WriteIcoFile(fileBuf, all);
    } else if (ofn.nFilterIndex == 2) {
        ok = WriteIcoFile(fileBuf, {&img});
    } else {
        ok = WritePngFile(fileBuf, img);
    }

    if (!ok) {
        MessageBoxW(hwndDlg, L"Failed to save icon file.", L"Icon Viewer", MB_ICONERROR);
    }
}

static void HandleExportAllButton(HWND hwndDlg, IconsPageState* state) {
    if (state->groups.empty()) return;

    BROWSEINFOW bi{};
    bi.hwndOwner = hwndDlg;
    bi.lpszTitle = L"Select folder to export all icons as .ico files:";
    bi.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;

    PIDLIST_ABSOLUTE pidl = SHBrowseForFolderW(&bi);
    if (!pidl) return;

    wchar_t folder[MAX_PATH] = {};
    BOOL gotPath = SHGetPathFromIDListW(pidl, folder);
    CoTaskMemFree(pidl);
    if (!gotPath) return;

    int exported = 0;
    for (const auto& grp : state->groups) {
        std::wstring name = SanitizeResourceFileName(grp.name);
        std::wstring outPath = std::wstring(folder) + L"\\" + name + L".ico";
        std::vector<const IconImage*> all;
        all.reserve(grp.images.size());
        for (const auto& item : grp.images) all.push_back(&item);
        if (WriteIcoFile(outPath, all)) {
            ++exported;
        }
    }

    wchar_t msg[128];
    swprintf_s(msg, L"Exported %d of %zu icon(s).", exported, state->groups.size());
    MessageBoxW(hwndDlg, msg, L"Icon Viewer", MB_ICONINFORMATION);
}

static INT_PTR CALLBACK IconsPropPageProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* state = reinterpret_cast<IconsPageState*>(GetWindowLongPtrW(hwndDlg, GWLP_USERDATA));

    switch (uMsg) {
        case WM_INITDIALOG: {
            auto* psp = reinterpret_cast<LPCPROPSHEETPAGEW>(lParam);
            state = reinterpret_cast<IconsPageState*>(psp->lParam);
            SetWindowLongPtrW(hwndDlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));

            UINT dpi = GetDpiForWindow(hwndDlg);
            if (dpi == 0) dpi = 96;

            NONCLIENTMETRICSW ncm{};
            ncm.cbSize = sizeof(ncm);
            if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(ncm), &ncm, 0)) {
                state->hFont = CreateFontIndirectW(&ncm.lfMessageFont);
            }
            if (!state->hFont) {
                state->hFont = static_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
            }

            const wchar_t* fileName = GetFileNamePart(state->filePath);
            wchar_t headerText[MAX_PATH + 64];
            swprintf_s(headerText, L"The file %s contains the following icon(s):", fileName);

            HWND hHeader = CreateWindowExW(0, L"STATIC", headerText, WS_CHILD | WS_VISIBLE | SS_PATHELLIPSIS,
                                           0, 0, 100, 20, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_HEADER_LABEL)), nullptr, nullptr);
            HWND hList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
                                         WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_ICON | LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_SHAREIMAGELISTS | LVS_AUTOARRANGE,
                                         0, 0, 100, 100, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_ICON_LIST)), nullptr, nullptr);
            HWND hDevLbl = CreateWindowExW(0, L"STATIC", L"Device images:", WS_CHILD | WS_VISIBLE,
                                           0, 0, 100, 20, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DEVICE_LABEL)), nullptr, nullptr);
            HWND hDevList = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                                            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                                            0, 0, 100, 100, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_DEVICE_LIST)), nullptr, nullptr);
            HWND hPrevLbl = CreateWindowExW(0, L"STATIC", L"Preview:", WS_CHILD | WS_VISIBLE,
                                            0, 0, 100, 20, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_PREVIEW_LABEL)), nullptr, nullptr);
            HWND hPrevBox = CreateWindowExW(WS_EX_CLIENTEDGE, L"STATIC", L"",
                                            WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
                                            0, 0, 100, 100, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_PREVIEW_BOX)), nullptr, nullptr);
            HWND hBtnCopy = CreateWindowExW(0, L"BUTTON", L"Copy", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                            0, 0, 80, 24, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_BTN_COPY)), nullptr, nullptr);
            HWND hBtnSave = CreateWindowExW(0, L"BUTTON", L"Save...", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                            0, 0, 80, 24, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_BTN_SAVE)), nullptr, nullptr);
            HWND hBtnExp = CreateWindowExW(0, L"BUTTON", L"Export All...", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                           0, 0, 86, 24, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_BTN_EXPORT)), nullptr, nullptr);
            HWND hBtnTheme = CreateWindowExW(0, L"BUTTON", L"Dark bg", WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                             0, 0, 74, 24, hwndDlg, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(IDC_BTN_THEME)), nullptr, nullptr);

            HWND ctrls[] = {hHeader, hList, hDevLbl, hDevList, hPrevLbl, hPrevBox, hBtnCopy, hBtnSave, hBtnExp, hBtnTheme};
            for (HWND c : ctrls) {
                SendMessageW(c, WM_SETFONT, reinterpret_cast<WPARAM>(state->hFont), FALSE);
            }

            state->hDarkBrush = CreateSolidBrush(kDarkBgColor);
            state->darkBg = g_defaultDarkBackground.load(std::memory_order_acquire);

            LoadIconsFromFile(state->filePath, state->groups);

            int thumbSize = ScaleDpi(32, dpi);
            state->hImageList = ImageList_Create(thumbSize, thumbSize, ILC_COLOR32 | ILC_MASK,
                                                 static_cast<int>(state->groups.size()), 8);
            ListView_SetImageList(hList, state->hImageList, LVSIL_NORMAL);
            ListView_SetIconSpacing(hList, ScaleDpi(72, dpi), ScaleDpi(62, dpi));

            for (size_t i = 0; i < state->groups.size(); ++i) {
                HICON hThumb = CreateBestThumbForGroup(state->groups[i], thumbSize);
                int imgIdx = hThumb ? ImageList_AddIcon(state->hImageList, hThumb) : -1;
                if (hThumb) DestroyIcon(hThumb);

                LVITEMW lvi{};
                lvi.mask = LVIF_TEXT | LVIF_IMAGE;
                lvi.iItem = static_cast<int>(i);
                lvi.pszText = const_cast<LPWSTR>(state->groups[i].name.c_str());
                lvi.iImage = imgIdx;
                ListView_InsertItem(hList, &lvi);
            }

            LayoutPageControls(hwndDlg);
            ApplyBackgroundTheme(hwndDlg, state);

            if (!state->groups.empty()) {
                ListView_SetItemState(hList, 0, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
                PopulateDeviceImages(hwndDlg, state, 0);
            } else {
                EnableWindow(hBtnCopy, FALSE);
                EnableWindow(hBtnSave, FALSE);
                EnableWindow(hBtnExp, FALSE);
            }
            return TRUE;
        }

        case WM_SIZE:
            LayoutPageControls(hwndDlg);
            return TRUE;

        case WM_DRAWITEM: {
            auto* dis = reinterpret_cast<LPDRAWITEMSTRUCT>(lParam);
            if (dis && dis->CtlID == IDC_PREVIEW_BOX && state) {
                HBRUSH bgBrush = (state->darkBg && state->hDarkBrush)
                                     ? state->hDarkBrush
                                     : reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
                FillRect(dis->hDC, &dis->rcItem, bgBrush);
                if (state->hPreviewIcon && state->selectedGroup >= 0 && state->selectedImage >= 0) {
                    const auto& img = state->groups[state->selectedGroup].images[state->selectedImage];
                    int boxW = dis->rcItem.right - dis->rcItem.left;
                    int boxH = dis->rcItem.bottom - dis->rcItem.top;
                    int drawW = img.width;
                    int drawH = img.height;
                    int maxW = std::max(16, boxW - 12);
                    int maxH = std::max(16, boxH - 12);
                    if (drawW > maxW || drawH > maxH) {
                        double scale = std::min(static_cast<double>(maxW) / drawW,
                                                static_cast<double>(maxH) / drawH);
                        drawW = std::max(1, static_cast<int>(drawW * scale));
                        drawH = std::max(1, static_cast<int>(drawH * scale));
                    }
                    int x = dis->rcItem.left + (boxW - drawW) / 2;
                    int y = dis->rcItem.top + (boxH - drawH) / 2;
                    DrawIconEx(dis->hDC, x, y, state->hPreviewIcon, drawW, drawH, 0, nullptr, DI_NORMAL);
                }
                return TRUE;
            }
            break;
        }

        case WM_NOTIFY: {
            auto* nm = reinterpret_cast<LPNMHDR>(lParam);
            if (nm && nm->idFrom == IDC_ICON_LIST && nm->code == LVN_ITEMCHANGED && state) {
                auto* nmlv = reinterpret_cast<LPNMLISTVIEW>(lParam);
                if ((nmlv->uChanged & LVIF_STATE) && (nmlv->uNewState & LVIS_SELECTED)) {
                    PopulateDeviceImages(hwndDlg, state, nmlv->iItem);
                }
            }
            break;
        }

        case WM_COMMAND: {
            if (!state) break;
            WORD id = LOWORD(wParam);
            WORD code = HIWORD(wParam);
            if (id == IDC_DEVICE_LIST && code == LBN_SELCHANGE) {
                int sel = static_cast<int>(SendMessageW(GetDlgItem(hwndDlg, IDC_DEVICE_LIST), LB_GETCURSEL, 0, 0));
                state->selectedImage = sel;
                UpdatePreviewIcon(hwndDlg, state);
                return TRUE;
            }
            if (id == IDC_BTN_COPY && code == BN_CLICKED) {
                if (state->selectedGroup >= 0 && state->selectedImage >= 0) {
                    const auto& img = state->groups[state->selectedGroup].images[state->selectedImage];
                    CopyIconImageToClipboard(hwndDlg, img);
                }
                return TRUE;
            }
            if (id == IDC_BTN_SAVE && code == BN_CLICKED) {
                HandleSaveButton(hwndDlg, state);
                return TRUE;
            }
            if (id == IDC_BTN_EXPORT && code == BN_CLICKED) {
                HandleExportAllButton(hwndDlg, state);
                return TRUE;
            }
            if (id == IDC_BTN_THEME && code == BN_CLICKED) {
                state->darkBg = !state->darkBg;
                ApplyBackgroundTheme(hwndDlg, state);
                return TRUE;
            }
            break;
        }

        case WM_DESTROY:
            SetWindowLongPtrW(hwndDlg, GWLP_USERDATA, 0);
            break;
    }
    return FALSE;
}

static UINT CALLBACK IconsPropPageCallback(HWND /*hwnd*/, UINT uMsg, LPPROPSHEETPAGEW ppsp) {
    if (uMsg == PSPCB_RELEASE && ppsp && ppsp->lParam) {
        delete reinterpret_cast<IconsPageState*>(ppsp->lParam);
        ppsp->lParam = 0;
    }
    return 1;
}

static std::vector<BYTE> BuildDialogTemplate(short cx, short cy) {
    // DLGTEMPLATE + 3 WORDs (menu=0, class=0, title=0) + WORD fontSize (8) + L"MS Shell Dlg\0"
    const wchar_t fontName[] = L"MS Shell Dlg";
    size_t totalSize = sizeof(DLGTEMPLATE) + sizeof(WORD) * 4 + sizeof(fontName);
    std::vector<BYTE> buf(totalSize, 0);

    auto* dt = reinterpret_cast<DLGTEMPLATE*>(buf.data());
    dt->style = DS_SETFONT | DS_FIXEDSYS | WS_CHILD | WS_DISABLED | WS_CAPTION;
    dt->cdit = 0;
    dt->cx = cx;
    dt->cy = cy;

    BYTE* p = buf.data() + sizeof(DLGTEMPLATE);
    p += sizeof(WORD) * 3; // menu=0, class=0, title=0
    *reinterpret_cast<WORD*>(p) = 8; // 8pt font
    p += sizeof(WORD);
    std::memcpy(p, fontName, sizeof(fontName));
    return buf;
}

static HPROPSHEETPAGE CreateIconsPropertyPage(const std::wstring& filePath) {
    if (!g_comctlCreatePropertySheetPageW) return nullptr;

    auto state = std::make_unique<IconsPageState>();
    state->filePath = filePath;
    state->tabTitle = GetTabTitleSetting();
    if (!HasAnyIcons(filePath)) {
        return nullptr;
    }

    // Standard Windows Properties page size (~210x200 DLUs at 8pt MS Shell Dlg)
    state->dlgTemplateBuf = BuildDialogTemplate(210, 200);

    PROPSHEETPAGEW psp{};
    psp.dwSize = sizeof(psp);
    psp.dwFlags = PSP_DLGINDIRECT | PSP_USETITLE | PSP_USECALLBACK;
    psp.pResource = reinterpret_cast<LPCDLGTEMPLATEW>(state->dlgTemplateBuf.data());
    psp.pszTitle = state->tabTitle.c_str();
    psp.pfnDlgProc = IconsPropPageProc;
    psp.pfnCallback = IconsPropPageCallback;
    psp.lParam = reinterpret_cast<LPARAM>(state.get());

    HPROPSHEETPAGE hPage = g_comctlCreatePropertySheetPageW(&psp);
    if (hPage) {
        state.release();
    }
    return hPage;
}

// ---------------------------------------------------------------------------
// Hooks
// ---------------------------------------------------------------------------

static std::wstring ExtractSingleFilePath(IDataObject* pdtobj) {
    if (!pdtobj) return L"";
    FORMATETC fmt = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    STGMEDIUM stg{};
    if (FAILED(pdtobj->GetData(&fmt, &stg))) return L"";

    std::wstring result;
    HDROP hDrop = static_cast<HDROP>(GlobalLock(stg.hGlobal));
    if (hDrop) {
        if (DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0) == 1) {
            wchar_t path[MAX_PATH] = {};
            if (DragQueryFileW(hDrop, 0, path, MAX_PATH) > 0) {
                result = path;
            }
        }
        GlobalUnlock(stg.hGlobal);
    }
    ReleaseStgMedium(&stg);
    return result;
}

static thread_local PFNPROPSHEETCALLBACK tls_origPropSheetCallback = nullptr;
static thread_local HWND tls_currentSheetHwnd = nullptr;

static int CALLBACK TrackedPropSheetCallback(HWND hwndDlg, UINT uMsg, LPARAM lParam) {
    if (uMsg == PSCB_INITIALIZED && hwndDlg) {
        tls_currentSheetHwnd = hwndDlg;
        RegisterOpenSheet(hwndDlg);
        if (g_unloading.load(std::memory_order_acquire)) {
            PostMessageW(hwndDlg, PSM_PRESSBUTTON, PSBTN_CANCEL, 0);
        }
    }
    if (tls_origPropSheetCallback) {
        return tls_origPropSheetCallback(hwndDlg, uMsg, lParam);
    }
    return 0;
}

static BOOL WINAPI SHOpenPropSheetW_Hook(LPCWSTR pszCaption, HKEY ahkeys[], UINT ckeys,
                                         const CLSID* pclsidDefault, IDataObject* pdtobj,
                                         IShellBrowser* psb, LPCWSTR pStartPage) {
    HookCallScope callScope;
    std::wstring prevPath = std::move(tls_pendingFilePath);
    tls_pendingFilePath.clear();

    std::wstring filePath = ExtractSingleFilePath(pdtobj);
    if (!filePath.empty() && IsSupportedExtension(filePath)) {
        tls_pendingFilePath = std::move(filePath);
    }

    BOOL res = g_origSHOpenPropSheetW(pszCaption, ahkeys, ckeys, pclsidDefault, pdtobj, psb, pStartPage);
    tls_pendingFilePath = std::move(prevPath);
    return res;
}

static INT_PTR WINAPI PropertySheetW_Hook(LPCPROPSHEETHEADERW ppsh) {
    HookCallScope callScope;
    std::wstring targetPath = std::move(tls_pendingFilePath);
    tls_pendingFilePath.clear();

    if (!ppsh || (ppsh->dwFlags & PSH_MODELESS)) {
        // A modeless sheet outlives this call, so nothing from the mod may stay
        // attached to it.
        return g_origPropertySheetW(ppsh);
    }

    PROPSHEETHEADERW modified = *ppsh;
    std::vector<HPROPSHEETPAGE> pages;

    if (!targetPath.empty() && !(ppsh->dwFlags & PSH_PROPSHEETPAGE) &&
        ppsh->phpage && ppsh->nPages > 0) {
        HPROPSHEETPAGE hIconsPage = CreateIconsPropertyPage(targetPath);
        if (hIconsPage) {
            pages.assign(ppsh->phpage, ppsh->phpage + ppsh->nPages);
            size_t insertPos = std::min<size_t>(1, pages.size());
            pages.insert(pages.begin() + insertPos, hIconsPage);
            modified.nPages = static_cast<UINT>(pages.size());
            modified.phpage = pages.data();
            if (!(modified.dwFlags & PSH_USEPSTARTPAGE) && modified.nStartPage >= insertPos) {
                ++modified.nStartPage;
            }
        }
    }

    PFNPROPSHEETCALLBACK prevOrigCb = tls_origPropSheetCallback;
    HWND prevSheetHwnd = tls_currentSheetHwnd;
    tls_origPropSheetCallback = (ppsh->dwFlags & PSH_USECALLBACK) ? ppsh->pfnCallback : nullptr;
    tls_currentSheetHwnd = nullptr;

    modified.dwFlags |= PSH_USECALLBACK;
    modified.pfnCallback = TrackedPropSheetCallback;

    INT_PTR ret = g_origPropertySheetW(&modified);

    if (tls_currentSheetHwnd) {
        UnregisterOpenSheet(tls_currentSheetHwnd);
    }
    tls_currentSheetHwnd = prevSheetHwnd;
    tls_origPropSheetCallback = prevOrigCb;
    return ret;
}

// ---------------------------------------------------------------------------
// Windhawk Entry Points
// ---------------------------------------------------------------------------

static void LoadSettings() {
    auto title = WindhawkUtils::StringSetting::make(L"tabTitle");
    AcquireSRWLockExclusive(&g_settingsLock);
    wcsncpy_s(g_tabTitle, *title.get() ? title.get() : L"Icons", _TRUNCATE);
    ReleaseSRWLockExclusive(&g_settingsLock);
    g_defaultDarkBackground.store(Wh_GetIntSetting(L"defaultDarkBackground") != 0,
                                  std::memory_order_release);
}

BOOL Wh_ModInit() {
    Wh_Log(L"Initializing icon-viewer-properties");
    LoadSettings();

    Gdiplus::GdiplusStartupInput gdiplusInput;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr) != Gdiplus::Ok) {
        Wh_Log(L"GdiplusStartup failed");
        return FALSE;
    }

    auto shutdownGdiplus = []() {
        if (g_gdiplusToken) {
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusToken = 0;
        }
    };

    HMODULE hShell32 = GetModuleHandleW(L"shell32.dll");
    if (!hShell32) hShell32 = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hShell32) {
        Wh_Log(L"Failed to load shell32.dll");
        shutdownGdiplus();
        return FALSE;
    }

    auto pSHOpenPropSheetW = reinterpret_cast<SHOpenPropSheetW_t>(
        GetProcAddress(hShell32, "SHOpenPropSheetW"));
    if (!pSHOpenPropSheetW ||
        !WindhawkUtils::SetFunctionHook(pSHOpenPropSheetW, SHOpenPropSheetW_Hook, &g_origSHOpenPropSheetW)) {
        Wh_Log(L"Failed to hook SHOpenPropSheetW");
        shutdownGdiplus();
        return FALSE;
    }

    HMODULE hComctl32 = GetModuleHandleW(L"comctl32.dll");
    if (!hComctl32) hComctl32 = LoadLibraryExW(L"comctl32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hComctl32) {
        Wh_Log(L"Failed to load comctl32.dll");
        shutdownGdiplus();
        return FALSE;
    }

    g_comctlCreatePropertySheetPageW = reinterpret_cast<CreatePropertySheetPageW_t>(
        GetProcAddress(hComctl32, "CreatePropertySheetPageW"));
    auto pPropertySheetW = reinterpret_cast<PropertySheetW_t>(
        GetProcAddress(hComctl32, "PropertySheetW"));
    if (!pPropertySheetW || !g_comctlCreatePropertySheetPageW ||
        !WindhawkUtils::SetFunctionHook(pPropertySheetW, PropertySheetW_Hook, &g_origPropertySheetW)) {
        Wh_Log(L"Failed to hook PropertySheetW");
        shutdownGdiplus();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    g_unloading.store(true, std::memory_order_release);
    AcquireSRWLockShared(&g_openSheetsLock);
    if (g_openSheets) {
        for (HWND hwnd : *g_openSheets) {
            if (IsWindow(hwnd)) {
                PostMessageW(hwnd, PSM_PRESSBUTTON, PSBTN_CANCEL, 0);
            }
        }
    }
    ReleaseSRWLockShared(&g_openSheetsLock);
}

void Wh_ModUninit() {
    Wh_Log(L"Uninitializing icon-viewer-properties");

    while (g_hookCallsInFlight.load(std::memory_order_acquire) > 0) {
        Sleep(50);
    }

    AcquireSRWLockExclusive(&g_openSheetsLock);
    delete g_openSheets;
    g_openSheets = nullptr;
    ReleaseSRWLockExclusive(&g_openSheetsLock);

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}


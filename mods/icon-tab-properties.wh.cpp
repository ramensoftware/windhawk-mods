// ==WindhawkMod==
// @id              icon-tab-properties
// @name            Properties icon tab
// @description     Adds an "Icons" tab to the Properties window of EXE/DLL/MUN/... files: browse every icon group and size, preview inside the page, export to .ico
// @version         1.0.0
// @author          AdmXP8
// @github          https://github.com/AdmXP8
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -luuid -lcomctl32 -lcomdlg32 -lshlwapi -lshell32 -luxtheme -ladvapi32 -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Icons Properties Tab

Adds an **Icons** tab to the file Properties window for files that contain icon resources

## Notes
* Enabling/disabling the mod takes effect the next time a Properties window is opened
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- extensions: "exe;dll;ocx;cpl;scr;icl;mun;mui;ax;drv;sys"
  $name: File extensions
  $description: Semicolon-separated list of extensions that get the Icons tab
- tabTitle: Icons
  $name: Tab title
- checkerboard: auto
  $name: Preview checkerboard shade
  $description: Only affects the transparency checkerboard behind the preview. Everything else in the tab is coloured by your theme. "auto" picks the shade from the actual page background.
  $options:
  - auto: Match the page background
  - black: Always black
  - dark: Always dark gray
  - light: Always light
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <uxtheme.h>

#include <algorithm>
#include <new>
#include <string>
#include <vector>
 
static const wchar_t kClsidStr[] = L"{7A3F5C21-8B4E-4D9A-9C6E-2F1B5D3E8A47}";
static const CLSID kClsid = {0x7A3F5C21, 0x8B4E, 0x4D9A,
                             {0x9C, 0x6E, 0x2F, 0x1B, 0x5D, 0x3E, 0x8A, 0x47}};
static const wchar_t kClsidKey[] =
    L"Software\\Classes\\CLSID\\{7A3F5C21-8B4E-4D9A-9C6E-2F1B5D3E8A47}";
static const wchar_t kHandlerKey[] =
    L"Software\\Classes\\*\\shellex\\PropertySheetHandlers\\WindhawkIconsTab";
static const wchar_t kApprovedKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\Shell Extensions\\Approved";

struct Config {
    std::wstring exts = L";exe;dll;ocx;cpl;scr;icl;mun;mui;ax;drv;sys;";
    std::wstring title = L"Icons";
    int dark = 0;
};

static Config g_cfg;
static SRWLOCK g_cfgLock = SRWLOCK_INIT;
static HMODULE g_self = nullptr;

static Config GetConfig() {
    AcquireSRWLockShared(&g_cfgLock);
    Config c = g_cfg;
    ReleaseSRWLockShared(&g_cfgLock);
    return c;
}

static std::wstring NormalizeExts(const wchar_t* s) {
    std::wstring out = L";";
    std::wstring tok;
    auto flush = [&]() {
        if (!tok.empty()) {
            out += tok + L";";
            tok.clear();
        }
    };
    for (; s && *s; ++s) {
        wchar_t c = *s;
        if (c == L';' || c == L',' || c == L' ' || c == L'\t') {
            flush();
        } else if (c != L'.' && c != L'*') {
            tok += (wchar_t)towlower(c);
        }
    }
    flush();
    return out;
}

static void LoadSettings() {
    Config c;
    PCWSTR e = Wh_GetStringSetting(L"extensions");
    if (e && *e) c.exts = NormalizeExts(e);
    Wh_FreeStringSetting(e);

    PCWSTR t = Wh_GetStringSetting(L"tabTitle");
    if (t && *t) c.title = t;
    Wh_FreeStringSetting(t);

    PCWSTR d = Wh_GetStringSetting(L"checkerboard");
    if (d) {
        if (lstrcmpiW(d, L"dark") == 0) c.dark = 1;
        else if (lstrcmpiW(d, L"light") == 0) c.dark = 2;
        else if (lstrcmpiW(d, L"black") == 0) c.dark = 3;
    }
    Wh_FreeStringSetting(d);

    AcquireSRWLockExclusive(&g_cfgLock);
    g_cfg = c;
    ReleaseSRWLockExclusive(&g_cfgLock);
}

#pragma pack(push, 2)
struct IcoDirHdr {
    WORD reserved;
    WORD type;
    WORD count;
};
struct IcoGrpEntry {
    BYTE w, h, colors, reserved;
    WORD planes, bpp;
    DWORD bytes;
    WORD id;
};
struct IcoFileEntry {
    BYTE w, h, colors, reserved;
    WORD planes, bpp;
    DWORD bytes;
    DWORD offset;
};
#pragma pack(pop)

struct ResName {
    bool isId = true;
    WORD id = 0;
    std::wstring str;
    LPCWSTR Ptr() const { return isId ? MAKEINTRESOURCEW(id) : str.c_str(); }
    std::wstring Label() const { return isId ? L"#" + std::to_wstring(id) : str; }
    std::wstring FileBase() const { return isId ? std::to_wstring(id) : str; }
};

struct ImgEntry {
    BYTE bw, bh, colors;
    WORD planes, bpp;
    DWORD bytes;
    WORD id;
    int w, h;
    bool png;
};

static BOOL CALLBACK EnumGroupProc(HMODULE, LPCWSTR, LPWSTR name, LONG_PTR lp) {
    auto* v = reinterpret_cast<std::vector<ResName>*>(lp);
    ResName r;
    if (IS_INTRESOURCE(name)) {
        r.isId = true;
        r.id = (WORD)(ULONG_PTR)name;
    } else {
        r.isId = false;
        r.str = name;
    }
    v->push_back(std::move(r));
    return TRUE;
}


enum {
    IDC_HEADER = 100,
    IDC_GROUPS = 101,
    IDC_SIZESLBL = 102,
    IDC_SIZES = 103,
    IDC_PREVIEW = 104,
    IDC_SAVEGROUP = 105,
    IDC_SAVEIMAGE = 106,
};

struct DlgBuilder {
    std::vector<BYTE> b;
    size_t countPos = 0;
    WORD count = 0;

    void W(WORD v) {
        b.push_back((BYTE)(v & 0xFF));
        b.push_back((BYTE)(v >> 8));
    }
    void D(DWORD v) {
        W((WORD)(v & 0xFFFF));
        W((WORD)(v >> 16));
    }
    void S(const wchar_t* s) {
        while (*s) W(*s++);
        W(0);
    }
    void Align() {
        while (b.size() % 4) b.push_back(0);
    }
    void Begin(short cx, short cy) {
        W(1);
        W(0xFFFF);
        D(0);
        D(0);
        D(DS_SHELLFONT | DS_CONTROL | WS_CHILD | WS_CLIPCHILDREN);
        countPos = b.size();
        W(0);
        W(0);
        W(0);
        W((WORD)cx);
        W((WORD)cy);
        W(0);
        W(0);
        S(L"");
        W(8);
        W(FW_NORMAL);
        b.push_back(0);
        b.push_back(DEFAULT_CHARSET);
        S(L"MS Shell Dlg");
    }
    void Item(const wchar_t* cls, const wchar_t* text, WORD id, DWORD style,
              DWORD exStyle, short x, short y, short cx, short cy) {
        Align();
        D(0);
        D(exStyle);
        D(style | WS_CHILD | WS_VISIBLE);
        W((WORD)x);
        W((WORD)y);
        W((WORD)cx);
        W((WORD)cy);
        D(id);
        S(cls);
        S(text);
        W(0);
        count++;
    }
    std::vector<BYTE> End() {
        b[countPos] = (BYTE)(count & 0xFF);
        b[countPos + 1] = (BYTE)(count >> 8);
        return b;
    }
};
static std::vector<BYTE> BuildTemplate() {
    DlgBuilder d;
    d.Begin(227, 201);
    d.Item(L"STATIC", L"", IDC_HEADER, SS_LEFT | SS_NOPREFIX | SS_ENDELLIPSIS, 0,
           6, 7, 215, 10);
    d.Item(L"SysListView32", L"", IDC_GROUPS,
           WS_TABSTOP | LVS_ICON | LVS_SINGLESEL | LVS_SHOWSELALWAYS |
               LVS_AUTOARRANGE,
           WS_EX_CLIENTEDGE, 6, 20, 215, 72);
    d.Item(L"STATIC", L"Images in the selected group:", IDC_SIZESLBL,
           SS_LEFT | SS_NOPREFIX, 0, 6, 98, 104, 10);
    d.Item(L"SysListView32", L"", IDC_SIZES,
           WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS |
               LVS_NOCOLUMNHEADER,
           WS_EX_CLIENTEDGE, 6, 110, 104, 62);
    d.Item(L"STATIC", L"", IDC_PREVIEW, SS_OWNERDRAW, 0, 116, 98, 105, 74);
    d.Item(L"BUTTON", L"Save group\u2026", IDC_SAVEGROUP,
           WS_TABSTOP | BS_PUSHBUTTON, 0, 6, 181, 62, 14);
    d.Item(L"BUTTON", L"Save image\u2026", IDC_SAVEIMAGE,
           WS_TABSTOP | BS_PUSHBUTTON, 0, 72, 181, 62, 14);
    return d.End();
}


struct PageData {
    std::wstring path, fileName, title;
    HMODULE mod = nullptr;
    std::vector<ResName> groups;
    std::vector<ImgEntry> imgs;
    std::vector<BYTE> tmpl;

    HWND dlg = nullptr, hGroups = nullptr, hSizes = nullptr, hPreview = nullptr;
    HICON preview = nullptr;
    int curGroup = -1, curImg = -1, dpi = 96;
    bool dark = false, black = false, busy = false;

    ~PageData() {
        if (preview) DestroyIcon(preview);
        if (mod) FreeLibrary(mod);
    }


    const BYTE* Res(LPCWSTR name, LPCWSTR type, DWORD* size) const {
        HRSRC r = FindResourceW(mod, name, type);
        if (!r) return nullptr;
        HGLOBAL g = LoadResource(mod, r);
        if (!g) return nullptr;
        if (size) *size = SizeofResource(mod, r);
        return static_cast<const BYTE*>(LockResource(g));
    }

    HICON IconFromId(WORD id, int w, int h) const {
        DWORD n = 0;
        const BYTE* p = Res(MAKEINTRESOURCEW(id), RT_ICON, &n);
        if (!p) return nullptr;
        return CreateIconFromResourceEx((PBYTE)p, n, TRUE, 0x00030000, w, h,
                                        LR_DEFAULTCOLOR);
    }

    HICON GroupThumb(int gi, int sz) const {
        DWORD n = 0;
        const BYTE* p = Res(groups[gi].Ptr(), RT_GROUP_ICON, &n);
        if (!p) return nullptr;
        int id = LookupIconIdFromDirectoryEx((PBYTE)p, TRUE, sz, sz, LR_DEFAULTCOLOR);
        if (!id) return nullptr;
        return IconFromId((WORD)id, sz, sz);
    }

    bool LoadImgs(int gi) {
        imgs.clear();
        DWORD n = 0;
        const BYTE* p = Res(groups[gi].Ptr(), RT_GROUP_ICON, &n);
        if (!p || n < sizeof(IcoDirHdr)) return false;
        auto* hdr = reinterpret_cast<const IcoDirHdr*>(p);
        size_t cnt = hdr->count;
        size_t maxCnt = (n - sizeof(IcoDirHdr)) / sizeof(IcoGrpEntry);
        if (cnt > maxCnt) cnt = maxCnt;
        auto* e = reinterpret_cast<const IcoGrpEntry*>(p + sizeof(IcoDirHdr));
        static const BYTE pngSig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
        for (size_t i = 0; i < cnt; i++) {
            DWORD sz = 0;
            const BYTE* d = Res(MAKEINTRESOURCEW(e[i].id), RT_ICON, &sz);
            if (!d) continue;
            ImgEntry m;
            m.bw = e[i].w;
            m.bh = e[i].h;
            m.colors = e[i].colors;
            m.planes = e[i].planes;
            m.bpp = e[i].bpp;
            m.bytes = sz;
            m.id = e[i].id;
            m.w = e[i].w ? e[i].w : 256;
            m.h = e[i].h ? e[i].h : 256;
            m.png = sz >= 8 && memcmp(d, pngSig, 8) == 0;
            imgs.push_back(m);
        }
        std::stable_sort(imgs.begin(), imgs.end(),
                         [](const ImgEntry& a, const ImgEntry& b) {
                             if (a.w != b.w) return a.w > b.w;
                             return a.bpp > b.bpp;
                         });
        return !imgs.empty();
    }

    bool PageBackgroundIsDark() const {
        HDC wdc = GetDC(dlg);
        HDC mdc = CreateCompatibleDC(wdc);
        HBITMAP bmp = CreateCompatibleBitmap(wdc, 16, 16);
        HGDIOBJ old = SelectObject(mdc, bmp);
        RECT r = {0, 0, 16, 16};
        FillRect(mdc, &r, GetSysColorBrush(COLOR_BTNFACE));
        SendMessageW(dlg, WM_ERASEBKGND, (WPARAM)mdc, 0);
        COLORREF c = GetPixel(mdc, 2, 2);
        SelectObject(mdc, old);
        DeleteObject(bmp);
        DeleteDC(mdc);
        ReleaseDC(dlg, wdc);
        if (c == CLR_INVALID) return false;
        int lum = (299 * GetRValue(c) + 587 * GetGValue(c) + 114 * GetBValue(c)) / 1000;
        return lum < 128;
    }
    void Layout() {
        if (!dlg || !hGroups) return;
        RECT rc;
        GetClientRect(dlg, &rc);
        int pw = rc.right, ph = rc.bottom;
        if (pw <= 0 || ph <= 0) return;

        auto dx = [&](int v) {
            RECT r = {v, 0, 0, 0};
            MapDialogRect(dlg, &r);
            return (int)r.left;
        };
        auto dy = [&](int v) {
            RECT r = {0, v, 0, 0};
            MapDialogRect(dlg, &r);
            return (int)r.top;
        };

        int m = dx(6), top = dy(7), lblH = dy(10), btnH = dy(14), btnW = dx(62);
        int gapX = dx(6), gapY = dy(4);
        int cw = pw - 2 * m;
        int btnY = ph - dy(7) - btnH;

        int y = top + lblH + dy(3);
        int rest = (btnY - dy(6)) - y - lblH - dy(2) - gapY;
        if (rest < dy(60)) rest = dy(60);
        int groupsH = rest * 40 / 100;
        int lowerH = rest - groupsH;
        int lblY = y + groupsH + gapY;
        int lowY = lblY + lblH + dy(2);
        int leftW = (cw - gapX) * 48 / 100;
        int rightX = m + leftW + gapX;
        int rightW = cw - leftW - gapX;

        auto mv = [&](int id, int x, int yy, int w, int h) {
            SetWindowPos(GetDlgItem(dlg, id), nullptr, x, yy, w, h,
                         SWP_NOZORDER | SWP_NOACTIVATE);
        };
        mv(IDC_HEADER, m, top, cw, lblH);
        mv(IDC_GROUPS, m, y, cw, groupsH);
        mv(IDC_SIZESLBL, m, lblY, leftW, lblH);
        mv(IDC_SIZES, m, lowY, leftW, lowerH);
        mv(IDC_PREVIEW, rightX, lblY, rightW, lowY + lowerH - lblY);
        mv(IDC_SAVEGROUP, m, btnY, btnW, btnH);
        mv(IDC_SAVEIMAGE, m + btnW + dx(4), btnY, btnW, btnH);

        RECT cr;
        GetClientRect(hSizes, &cr);
        ListView_SetColumnWidth(hSizes, 0,
                                cr.right - GetSystemMetrics(SM_CXVSCROLL) - 4);
        InvalidateRect(hPreview, nullptr, TRUE);
    }

    void Init(HWND h) {
        dlg = h;
        hGroups = GetDlgItem(h, IDC_GROUPS);
        hSizes = GetDlgItem(h, IDC_SIZES);
        hPreview = GetDlgItem(h, IDC_PREVIEW);
        dpi = (int)GetDpiForWindow(h);
        if (dpi <= 0) dpi = 96;
        Config cfg = GetConfig();
        EnableThemeDialogTexture(h, ETDT_ENABLETAB);
        black = cfg.dark == 3;
        dark = black || cfg.dark == 1 || (cfg.dark == 0 && PageBackgroundIsDark());

        Layout();

        ListView_SetExtendedListViewStyle(hGroups, LVS_EX_DOUBLEBUFFER);
        ListView_SetExtendedListViewStyle(hSizes,
                                          LVS_EX_DOUBLEBUFFER | LVS_EX_FULLROWSELECT);

        RECT rc;
        GetClientRect(hSizes, &rc);
        LVCOLUMNW col = {};
        col.mask = LVCF_WIDTH;
        col.cx = rc.right - GetSystemMetrics(SM_CXVSCROLL) - 4;
        SendMessageW(hSizes, LVM_INSERTCOLUMNW, 0, (LPARAM)&col);

        std::wstring head = L"The file " + fileName + L" contains " +
                            std::to_wstring(groups.size()) + L" icon group" +
                            (groups.size() == 1 ? L":" : L"s:");
        SetDlgItemTextW(h, IDC_HEADER, head.c_str());

        int thumb = MulDiv(32, dpi, 96);
        HIMAGELIST himl = ImageList_Create(thumb, thumb, ILC_COLOR32 | ILC_MASK,
                                           (int)groups.size(), 8);
        ListView_SetImageList(hGroups, himl, LVSIL_NORMAL);

        busy = true;
        for (size_t i = 0; i < groups.size(); i++) {
            int img = -1;
            if (HICON ic = GroupThumb((int)i, thumb)) {
                img = ImageList_ReplaceIcon(himl, -1, ic);
                DestroyIcon(ic);
            }
            std::wstring label = groups[i].Label();
            LVITEMW it = {};
            it.mask = LVIF_TEXT | LVIF_IMAGE | LVIF_PARAM;
            it.iItem = (int)i;
            it.pszText = const_cast<LPWSTR>(label.c_str());
            it.iImage = img;
            it.lParam = (LPARAM)i;
            SendMessageW(hGroups, LVM_INSERTITEMW, 0, (LPARAM)&it);
        }
        busy = false;

        if (!groups.empty()) {
            ListView_SetItemState(hGroups, 0, LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
        }
    }

    void SelectGroup(int gi) {
        if (busy || gi < 0 || gi >= (int)groups.size()) return;
        curGroup = gi;
        busy = true;
        ListView_DeleteAllItems(hSizes);
        LoadImgs(gi);
        for (size_t i = 0; i < imgs.size(); i++) {
            const ImgEntry& m = imgs[i];
            std::wstring t = std::to_wstring(m.w) + L"\u00D7" + std::to_wstring(m.h);
            if (m.bpp) t += L", " + std::to_wstring(m.bpp) + L"-bit";
            if (m.png) t += L" (PNG)";
            LVITEMW it = {};
            it.mask = LVIF_TEXT;
            it.iItem = (int)i;
            it.pszText = const_cast<LPWSTR>(t.c_str());
            SendMessageW(hSizes, LVM_INSERTITEMW, 0, (LPARAM)&it);
        }
        busy = false;
        curImg = -1;
        if (!imgs.empty()) {
            ListView_SetItemState(hSizes, 0, LVIS_SELECTED | LVIS_FOCUSED,
                                  LVIS_SELECTED | LVIS_FOCUSED);
        } else {
            SelectImage(-1);
        }
    }

    void SelectImage(int ii) {
        if (busy) return;
        curImg = ii;
        if (preview) {
            DestroyIcon(preview);
            preview = nullptr;
        }
        if (ii >= 0 && ii < (int)imgs.size())
            preview = IconFromId(imgs[ii].id, imgs[ii].w, imgs[ii].h);
        EnableWindow(GetDlgItem(dlg, IDC_SAVEIMAGE), preview != nullptr);
        EnableWindow(GetDlgItem(dlg, IDC_SAVEGROUP), !imgs.empty());
        InvalidateRect(hPreview, nullptr, TRUE);
    }

    void DrawPreview(const DRAWITEMSTRUCT* dis) const {
        HDC dc = dis->hDC;
        RECT rc = dis->rcItem;

        COLORREF c1 = black ? RGB(0, 0, 0) : dark ? RGB(30, 30, 30) : RGB(255, 255, 255);
        COLORREF c2 = black ? RGB(0, 0, 0) : dark ? RGB(6, 6, 6) : RGB(224, 224, 224);
        HBRUSH b1 = CreateSolidBrush(c1), b2 = CreateSolidBrush(c2);
        int cell = MulDiv(8, dpi, 96);
        int row = 0;
        for (int y = rc.top; y < rc.bottom; y += cell, row++) {
            int col = row;
            for (int x = rc.left; x < rc.right; x += cell, col++) {
                RECT r = {x, y, std::min<int>(x + cell, rc.right),
                          std::min<int>(y + cell, rc.bottom)};
                FillRect(dc, &r, (col & 1) ? b2 : b1);
            }
        }
        DeleteObject(b1);
        DeleteObject(b2);

        if (preview && curImg >= 0 && curImg < (int)imgs.size()) {
            int pad = MulDiv(6, dpi, 96);
            int aw = (rc.right - rc.left) - 2 * pad;
            int ah = (rc.bottom - rc.top) - 2 * pad;
            int w = imgs[curImg].w, h = imgs[curImg].h;
            if (w > aw || h > ah) {
                double s = std::min((double)aw / w, (double)ah / h);
                w = std::max(1, (int)(w * s));
                h = std::max(1, (int)(h * s));
            }
            int x = rc.left + ((rc.right - rc.left) - w) / 2;
            int y = rc.top + ((rc.bottom - rc.top) - h) / 2;
            DrawIconEx(dc, x, y, preview, w, h, 0, nullptr, DI_NORMAL);
        }
        FrameRect(dc, &rc, GetSysColorBrush(COLOR_GRAYTEXT));
    }


    void SaveIco(bool wholeGroup) {
        if (curGroup < 0 || imgs.empty()) return;
        if (!wholeGroup && (curImg < 0 || curImg >= (int)imgs.size())) return;

        std::vector<ImgEntry> sel;
        if (wholeGroup) sel = imgs;
        else sel.push_back(imgs[curImg]);

        std::wstring base = groups[curGroup].FileBase();
        if (!wholeGroup) base += L"_" + std::to_wstring(imgs[curImg].w);
        for (auto& ch : base)
            if (wcschr(L"\\/:*?\"<>|", ch)) ch = L'_';
        base += L".ico";

        wchar_t file[MAX_PATH] = {};
        lstrcpynW(file, base.c_str(), MAX_PATH);
        OPENFILENAMEW ofn = {};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = dlg;
        ofn.lpstrFilter = L"Icon files (*.ico)\0*.ico\0All files (*.*)\0*.*\0";
        ofn.lpstrFile = file;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrDefExt = L"ico";
        ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST | OFN_EXPLORER;
        if (!GetSaveFileNameW(&ofn)) return;

        std::vector<BYTE> out;
        IcoDirHdr hdr = {0, 1, (WORD)sel.size()};
        out.insert(out.end(), (BYTE*)&hdr, (BYTE*)&hdr + sizeof(hdr));
        DWORD offset = (DWORD)(sizeof(IcoDirHdr) + sel.size() * sizeof(IcoFileEntry));
        std::vector<std::pair<const BYTE*, DWORD>> blobs;
        for (auto& m : sel) {
            DWORD sz = 0;
            const BYTE* d = Res(MAKEINTRESOURCEW(m.id), RT_ICON, &sz);
            if (!d) sz = 0;
            IcoFileEntry fe = {m.bw, m.bh, m.colors, 0, m.planes, m.bpp, sz, offset};
            out.insert(out.end(), (BYTE*)&fe, (BYTE*)&fe + sizeof(fe));
            blobs.push_back({d, sz});
            offset += sz;
        }
        for (auto& bl : blobs)
            if (bl.first) out.insert(out.end(), bl.first, bl.first + bl.second);

        HANDLE f = CreateFileW(file, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                               FILE_ATTRIBUTE_NORMAL, nullptr);
        DWORD written = 0;
        bool ok = f != INVALID_HANDLE_VALUE &&
                  WriteFile(f, out.data(), (DWORD)out.size(), &written, nullptr) &&
                  written == out.size();
        if (f != INVALID_HANDLE_VALUE) CloseHandle(f);
        if (!ok)
            MessageBoxW(dlg, L"Could not write the icon file.", L"Icons",
                        MB_ICONERROR | MB_OK);
    }
};

static INT_PTR CALLBACK PageProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    PageData* pd = reinterpret_cast<PageData*>(GetWindowLongPtrW(h, DWLP_USER));
    switch (msg) {
        case WM_INITDIALOG: {
            auto* psp = reinterpret_cast<PROPSHEETPAGEW*>(l);
            pd = reinterpret_cast<PageData*>(psp->lParam);
            SetWindowLongPtrW(h, DWLP_USER, (LONG_PTR)pd);
            pd->Init(h);
            return TRUE;
        }
        case WM_NOTIFY: {
            if (!pd) break;
            auto* nh = reinterpret_cast<LPNMHDR>(l);
            if (nh->code == LVN_ITEMCHANGED &&
                (nh->idFrom == IDC_GROUPS || nh->idFrom == IDC_SIZES)) {
                auto* lv = reinterpret_cast<LPNMLISTVIEW>(l);
                if ((lv->uChanged & LVIF_STATE) && (lv->uNewState & LVIS_SELECTED) &&
                    !(lv->uOldState & LVIS_SELECTED)) {
                    if (nh->idFrom == IDC_GROUPS) pd->SelectGroup(lv->iItem);
                    else pd->SelectImage(lv->iItem);
                }
            }
            return 0;
        }
        case WM_SIZE:
            if (pd) pd->Layout();
            break;
        case WM_SHOWWINDOW:
            if (pd && w) pd->Layout();
            break;
        case WM_DRAWITEM:
            if (pd && w == IDC_PREVIEW) {
                pd->DrawPreview(reinterpret_cast<DRAWITEMSTRUCT*>(l));
                return TRUE;
            }
            break;
        case WM_COMMAND:
            if (pd && HIWORD(w) == BN_CLICKED) {
                if (LOWORD(w) == IDC_SAVEGROUP) pd->SaveIco(true);
                else if (LOWORD(w) == IDC_SAVEIMAGE) pd->SaveIco(false);
            }
            return 0;
        case WM_DESTROY:
            if (pd && pd->preview) {
                DestroyIcon(pd->preview);
                pd->preview = nullptr;
            }
            break;
    }
    return FALSE;
}

static UINT CALLBACK PageCallback(HWND, UINT msg, LPPROPSHEETPAGEW psp) {
    if (msg == PSPCB_RELEASE) delete reinterpret_cast<PageData*>(psp->lParam);
    return 1;
}


static bool HasWantedExtension(const std::wstring& path) {
    const wchar_t* ext = PathFindExtensionW(path.c_str());
    if (!ext || !*ext) return false;
    std::wstring e = L";";
    for (++ext; *ext; ++ext) e += (wchar_t)towlower(*ext);
    e += L";";
    return GetConfig().exts.find(e) != std::wstring::npos;
}

class IconsExt final : public IShellExtInit, public IShellPropSheetExt {
    LONG m_ref = 1;
    std::wstring m_path;

   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IShellExtInit)
            *ppv = static_cast<IShellExtInit*>(this);
        else if (riid == IID_IShellPropSheetExt)
            *ppv = static_cast<IShellPropSheetExt*>(this);
        else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }

    STDMETHODIMP Initialize(PCIDLIST_ABSOLUTE, IDataObject* pdo, HKEY) override {
        m_path.clear();
        if (!pdo) return S_OK;
        FORMATETC fe = {CF_HDROP, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
        STGMEDIUM sm = {};
        if (FAILED(pdo->GetData(&fe, &sm))) return S_OK;
        HDROP hd = reinterpret_cast<HDROP>(sm.hGlobal);
        if (DragQueryFileW(hd, 0xFFFFFFFF, nullptr, 0) == 1) {
            UINT len = DragQueryFileW(hd, 0, nullptr, 0);
            std::wstring p(len + 1, L'\0');
            DragQueryFileW(hd, 0, &p[0], len + 1);
            p.resize(len);
            if (HasWantedExtension(p)) m_path = p;
        }
        ReleaseStgMedium(&sm);
        return S_OK;
    }

    STDMETHODIMP AddPages(LPFNSVADDPROPSHEETPAGE pfnAdd, LPARAM lp) override {
        if (m_path.empty()) return S_OK;

        INITCOMMONCONTROLSEX icc = {sizeof(icc), ICC_LISTVIEW_CLASSES};
        InitCommonControlsEx(&icc);

        auto* pd = new (std::nothrow) PageData();
        if (!pd) return S_OK;
        pd->path = m_path;
        const wchar_t* fn = PathFindFileNameW(m_path.c_str());
        pd->fileName = fn ? fn : m_path.c_str();

        pd->mod = LoadLibraryExW(m_path.c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE);
        if (!pd->mod) {
            delete pd;
            return S_OK;
        }
        EnumResourceNamesW(pd->mod, RT_GROUP_ICON, EnumGroupProc, (LONG_PTR)&pd->groups);
        if (pd->groups.empty()) {
            delete pd;
            return S_OK;
        }

        pd->title = GetConfig().title;
        pd->tmpl = BuildTemplate();

        PROPSHEETPAGEW psp = {};
        psp.dwSize = sizeof(psp);
        psp.dwFlags = PSP_DEFAULT | PSP_USETITLE | PSP_DLGINDIRECT | PSP_USECALLBACK;
        psp.hInstance = g_self;
        psp.pResource = reinterpret_cast<LPCDLGTEMPLATEW>(pd->tmpl.data());
        psp.pszTitle = pd->title.c_str();
        psp.pfnDlgProc = PageProc;
        psp.pfnCallback = PageCallback;
        psp.lParam = reinterpret_cast<LPARAM>(pd);

        HPROPSHEETPAGE hp = CreatePropertySheetPageW(&psp);
        if (!hp) {
            delete pd;
            return S_OK;
        }
        if (!pfnAdd(hp, lp)) DestroyPropertySheetPage(hp);
        return S_OK;
    }
    STDMETHODIMP ReplacePage(UINT, LPFNSVADDPROPSHEETPAGE, LPARAM) override {
        return E_NOTIMPL;
    }
};

class IconsFactory final : public IClassFactory {
    LONG m_ref = 1;

   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == IID_IClassFactory) {
            *ppv = static_cast<IClassFactory*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&m_ref); }
    STDMETHODIMP_(ULONG) Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (!r) delete this;
        return r;
    }
    STDMETHODIMP CreateInstance(IUnknown* outer, REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        *ppv = nullptr;
        if (outer) return CLASS_E_NOAGGREGATION;
        auto* p = new (std::nothrow) IconsExt();
        if (!p) return E_OUTOFMEMORY;
        HRESULT hr = p->QueryInterface(riid, ppv);
        p->Release();
        return hr;
    }
    STDMETHODIMP LockServer(BOOL) override { return S_OK; }
};

extern "C" __declspec(dllexport) HRESULT STDAPICALLTYPE
DllGetClassObject(REFCLSID rclsid, REFIID riid, LPVOID* ppv) {
    if (!ppv) return E_POINTER;
    *ppv = nullptr;
    if (!IsEqualCLSID(rclsid, kClsid)) return CLASS_E_CLASSNOTAVAILABLE;
    auto* f = new (std::nothrow) IconsFactory();
    if (!f) return E_OUTOFMEMORY;
    HRESULT hr = f->QueryInterface(riid, ppv);
    f->Release();
    return hr;
}


static bool SetRegStr(const wchar_t* subKey, const wchar_t* name, const wchar_t* value) {
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, subKey, 0, nullptr, 0, KEY_SET_VALUE,
                        nullptr, &k, nullptr) != ERROR_SUCCESS)
        return false;
    LONG r = RegSetValueExW(k, name, 0, REG_SZ, (const BYTE*)value,
                            (DWORD)((wcslen(value) + 1) * sizeof(wchar_t)));
    RegCloseKey(k);
    return r == ERROR_SUCCESS;
}

static bool RegisterExtension(HMODULE self) {
    wchar_t dll[MAX_PATH * 2];
    DWORD n = GetModuleFileNameW(self, dll, ARRAYSIZE(dll));
    if (!n || n >= ARRAYSIZE(dll)) return false;

    std::wstring inproc = std::wstring(kClsidKey) + L"\\InprocServer32";
    bool ok = SetRegStr(kClsidKey, nullptr, L"Icons properties tab (Windhawk)");
    ok = SetRegStr(inproc.c_str(), nullptr, dll) && ok;
    ok = SetRegStr(inproc.c_str(), L"ThreadingModel", L"Apartment") && ok;
    ok = SetRegStr(kHandlerKey, nullptr, kClsidStr) && ok;
    SetRegStr(kApprovedKey, kClsidStr, L"Icons properties tab (Windhawk)");
    return ok;
}

static void UnregisterExtension() {
    RegDeleteTreeW(HKEY_CURRENT_USER, kHandlerKey);
    RegDeleteTreeW(HKEY_CURRENT_USER, kClsidKey);
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kApprovedKey, 0, KEY_SET_VALUE, &k) ==
        ERROR_SUCCESS) {
        RegDeleteValueW(k, kClsidStr);
        RegCloseKey(k);
    }
}


BOOL Wh_ModInit() {
    LoadSettings();

    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&Wh_ModInit), &g_self)) {
        Wh_Log(L"IconsTab: cannot get own module handle");
        return FALSE;
    }
    if (!GetProcAddress(g_self, "DllGetClassObject")) {
        Wh_Log(L"IconsTab: DllGetClassObject was not exported by the mod DLL");
        return FALSE;
    }
    if (!RegisterExtension(g_self)) {
        Wh_Log(L"IconsTab: could not write the registry keys");
        return FALSE;
    }
    Wh_Log(L"IconsTab: registered");
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    UnregisterExtension();
}

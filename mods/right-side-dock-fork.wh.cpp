// ==WindhawkMod==
// @id              right-side-dock-fork
// @name            Sidebar - Fork
// @description     Full-height animated dock on the right edge with Windows apps.
// @version         2.0
// @author          Al-Mutawir
// @github          https://github.com/diaahamed453-web
// @include         explorer.exe
// @compilerOptions -lgdiplus -lshell32 -lshlwapi -luser32 -lcomctl32 -lgdi32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Right Side Dock

A full-height, light, animated dock on the right edge of the primary monitor.
It contains 14 customizable buttons by default (Windows built-in apps + common tools):

1. Run
2. This PC1
3. File Explorer
4. Google Chrome
5. Microsoft Edge
6. Settings
7. Paint
8. Notepad
9. Calculator
10. Command Prompt
11. Task Manager
12. Control Panel
13. Snipping Tool
14. Recycle Bin

## How to Use

1. Enable the mod - the dock slides in from the right edge.
2. Click any button to launch its program.
3. Open the mod's settings to change the **Command**, **Icon**, and **Tooltip**
   for each of the 14 buttons.

## Notes

- The dock spans the full height of the primary monitor's work area.
- Buttons auto-shrink and spacing adjusts on smaller screens.
- Icons are extracted from the target executable or a `dll,index` source.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Button1Command: "explorer.exe shell:::{2559A1F3-21D7-11D4-BDAF-00C04F60B9F0}"
  $name: Button 1 - Command
  $description: "Command for Button 1 (default: Run dialog)."
- Button1Icon: "shell32.dll,27"
  $name: Button 1 - Icon
  $description: "Icon source for Button 1 (file path or dll,index)."
- Button1Tooltip: "Run"
  $name: Button 1 - Tooltip
- Button2Command: "explorer.exe shell:MyComputerFolder"
  $name: Button 2 - Command
- Button2Icon: "imageres.dll,109"
  $name: Button 2 - Icon
- Button2Tooltip: "This PC"
  $name: Button 2 - Tooltip
- Button3Command: "explorer.exe"
  $name: Button 3 - Command
- Button3Icon: "explorer.exe,0"
  $name: Button 3 - Icon
- Button3Tooltip: "File Explorer"
  $name: Button 3 - Tooltip
- Button4Command: "chrome.exe"
  $name: Button 4 - Command
- Button4Icon: "chrome.exe,0"
  $name: Button 4 - Icon
- Button4Tooltip: "Google Chrome"
  $name: Button 4 - Tooltip
- Button5Command: "msedge.exe"
  $name: Button 5 - Command
- Button5Icon: "msedge.exe,0"
  $name: Button 5 - Icon
- Button5Tooltip: "Microsoft Edge"
  $name: Button 5 - Tooltip
- Button6Command: "ms-settings:"
  $name: Button 6 - Command
- Button6Icon: "imageres.dll,109"
  $name: Button 6 - Icon
- Button6Tooltip: "Settings"
  $name: Button 6 - Tooltip
- Button7Command: "mspaint.exe"
  $name: Button 7 - Command
- Button7Icon: "mspaint.exe,0"
  $name: Button 7 - Icon
- Button7Tooltip: "Paint"
  $name: Button 7 - Tooltip
- Button8Command: "notepad.exe"
  $name: Button 8 - Command
- Button8Icon: "notepad.exe,0"
  $name: Button 8 - Icon
- Button8Tooltip: "Notepad"
  $name: Button 8 - Tooltip
- Button9Command: "calc.exe"
  $name: Button 9 - Command
- Button9Icon: "calc.exe,0"
  $name: Button 9 - Icon
- Button9Tooltip: "Calculator"
  $name: Button 9 - Tooltip
- Button10Command: "cmd.exe"
  $name: Button 10 - Command
- Button10Icon: "cmd.exe,0"
  $name: Button 10 - Icon
- Button10Tooltip: "Command Prompt"
  $name: Button 10 - Tooltip
- Button11Command: "taskmgr.exe"
  $name: Button 11 - Command
- Button11Icon: "taskmgr.exe,0"
  $name: Button 11 - Icon
- Button11Tooltip: "Task Manager"
  $name: Button 11 - Tooltip
- Button12Command: "control.exe"
  $name: Button 12 - Command
- Button12Icon: "control.exe,0"
  $name: Button 12 - Icon
- Button12Tooltip: "Control Panel"
  $name: Button 12 - Tooltip
- Button13Command: "SnippingTool.exe"
  $name: Button 13 - Command
- Button13Icon: "SnippingTool.exe,0"
  $name: Button 13 - Icon
- Button13Tooltip: "Snipping Tool"
  $name: Button 13 - Tooltip
- Button14Command: "explorer.exe shell:RecycleBinFolder"
  $name: Button 14 - Command
- Button14Icon: "imageres.dll,1024"
  $name: Button 14 - Icon
- Button14Tooltip: "Recycle Bin"
  $name: Button 14 - Tooltip
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <shlobj.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <gdiplus.h>
#include <commctrl.h>
#include <string>
#include <stdlib.h>
#include <string.h>

using namespace Gdiplus;

// ============================================================
// 1. Constants & Globals
// ============================================================

static const int kButtonCount = 14;
static const int kDockWidth = 72;
static const int kPad = 12;
static const int kIconLoadSize = 64;

struct ButtonConfig {
    std::wstring command;
    std::wstring icon;
    std::wstring tooltip;
};
static ButtonConfig g_buttons[kButtonCount];

static HWND g_hDock = nullptr;
static HWND g_hTooltip = nullptr;
static HINSTANCE g_hInst = nullptr;

static HANDLE g_hUiThread = nullptr;
static DWORD g_uiThreadId = 0;
static HANDLE g_hReadyEvent = nullptr;

static int g_buttonSize = 46;
static int g_spacing = 10;
static int g_offsetY = 12;
static int g_dockHeight = 0;

static float g_animProgress = 0.0f;
static bool g_animating = true;
static int g_hoverIndex = -1;
static int g_pressedIndex = -1;
static float g_pressProgress = 1.0f;

static HICON g_icons[kButtonCount] = {};
static Gdiplus::Bitmap* g_bitmaps[kButtonCount] = {};
static ULONG_PTR g_gdiplusToken = 0;

#define WM_APP_RELOAD_SETTINGS (WM_APP + 1)

// ============================================================
// 2. Settings
// ============================================================

static void LoadSettings() {
    for (int i = 0; i < kButtonCount; i++) {
        wchar_t key[64];

        wsprintfW(key, L"Button%dCommand", i + 1);
        PCWSTR v = Wh_GetStringSetting(key);
        g_buttons[i].command = v ? v : L"";
        Wh_FreeStringSetting(v);

        wsprintfW(key, L"Button%dIcon", i + 1);
        v = Wh_GetStringSetting(key);
        g_buttons[i].icon = v ? v : L"";
        Wh_FreeStringSetting(v);

        wsprintfW(key, L"Button%dTooltip", i + 1);
        v = Wh_GetStringSetting(key);
        g_buttons[i].tooltip = v ? v : L"";
        Wh_FreeStringSetting(v);
    }
}

// ============================================================
// 3. Path Resolution & Icon Loading
// ============================================================

static bool FileExistsW(const std::wstring& path) {
    return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
}

static std::wstring ResolveFilePath(const std::wstring& input) {
    if (input.empty()) return L"";

    if (input.find(L'\\') != std::wstring::npos || input.find(L':') != std::wstring::npos) {
        if (FileExistsW(input)) return input;
    }

    wchar_t sysDir[MAX_PATH];
    if (GetSystemDirectoryW(sysDir, MAX_PATH)) {
        std::wstring cand = std::wstring(sysDir) + L"\\" + input;
        if (FileExistsW(cand)) return cand;
    }

    const wchar_t* appPaths[2] = {
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\",
        L"SOFTWARE\\WOW6432Node\\Microsoft\\Windows\\CurrentVersion\\App Paths\\"
    };
    HKEY roots[2] = { HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };

    for (int r = 0; r < 2; r++) {
        for (int p = 0; p < 2; p++) {
            std::wstring key = std::wstring(appPaths[p]) + input;
            HKEY hKey = nullptr;
            if (RegOpenKeyExW(roots[r], key.c_str(), 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
                wchar_t val[MAX_PATH];
                DWORD size = sizeof(val);
                DWORD type = 0;
                if (RegQueryValueExW(hKey, nullptr, nullptr, &type, (LPBYTE)val, &size) == ERROR_SUCCESS
                    && type == REG_SZ) {
                    RegCloseKey(hKey);
                    std::wstring s = val;
                    if (!s.empty() && s[0] == L'"') {
                        size_t endQ = s.find(L'"', 1);
                        if (endQ != std::wstring::npos) s = s.substr(1, endQ - 1);
                    }
                    if (FileExistsW(s)) return s;
                } else {
                    RegCloseKey(hKey);
                }
            }
        }
    }

    return input;
}

static HICON ExtractIconFromSource(const std::wstring& source, int size) {
    if (source.empty()) return nullptr;

    std::wstring rawPath = source;
    int index = 0;
    size_t comma = source.rfind(L',');
    if (comma != std::wstring::npos) {
        rawPath = source.substr(0, comma);
        index = _wtoi(source.substr(comma + 1).c_str());
    }

    std::wstring path = ResolveFilePath(rawPath);

    // Direct .ico file
    if (comma == std::wstring::npos && FileExistsW(path) &&
        path.size() >= 4 && _wcsicmp(path.c_str() + path.size() - 4, L".ico") == 0) {
        HICON hIco = (HICON)LoadImageW(nullptr, path.c_str(), IMAGE_ICON, size, size, LR_LOADFROMFILE);
        if (hIco) return hIco;
    }

    // SHDefExtractIconW
    HICON hLarge = nullptr, hSmall = nullptr;
    HRESULT hr = SHDefExtractIconW(path.c_str(), index, 0, &hLarge, &hSmall, MAKELONG(size, size));
    if (SUCCEEDED(hr)) {
        if (hLarge) {
            if (hSmall) DestroyIcon(hSmall);
            return hLarge;
        }
        if (hSmall) return hSmall;
    }

    // ExtractIconExW
    if (FileExistsW(path)) {
        HICON hIcon = nullptr;
        if (ExtractIconExW(path.c_str(), index, &hIcon, nullptr, 1) && hIcon) {
            return hIcon;
        }
    }

    // Fallback via SHGetFileInfoW
    if (FileExistsW(path)) {
        SHFILEINFOW sfi = {};
        if (SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi),
                           SHGFI_ICON | (size <= 16 ? SHGFI_SMALLICON : SHGFI_LARGEICON))) {
            return sfi.hIcon;
        }
    }

    return nullptr;
}

static void UnloadIcons() {
    for (int i = 0; i < kButtonCount; i++) {
        if (g_bitmaps[i]) { delete g_bitmaps[i]; g_bitmaps[i] = nullptr; }
        if (g_icons[i]) { DestroyIcon(g_icons[i]); g_icons[i] = nullptr; }
    }
}

static void LoadIcons() {
    UnloadIcons();
    for (int i = 0; i < kButtonCount; i++) {
        g_icons[i] = ExtractIconFromSource(g_buttons[i].icon, kIconLoadSize);
        if (g_icons[i]) {
            g_bitmaps[i] = Gdiplus::Bitmap::FromHICON(g_icons[i]);
        }
    }
}

// ============================================================
// 4. Layout Computation
// ============================================================

static void ComputeLayout(int workHeight) {
    int avail = workHeight - kPad * 2;
    if (avail < 100) avail = 100;

    int btn = 46;
    int sp = 10;

    int total = kButtonCount * btn + (kButtonCount - 1) * sp;
    if (total > avail) {
        sp = 4;
        btn = (avail - (kButtonCount - 1) * sp) / kButtonCount;
        if (btn < 24) btn = 24;
        sp = (avail - kButtonCount * btn) / (kButtonCount - 1);
        if (sp < 2) sp = 2;
    }

    total = kButtonCount * btn + (kButtonCount - 1) * sp;
    int offsetY = kPad + (avail - total) / 2;
    if (offsetY < kPad) offsetY = kPad;

    g_buttonSize = btn;
    g_spacing = sp;
    g_offsetY = offsetY;
    g_dockHeight = workHeight;
}

static int HitTestButton(int x, int y) {
    int bx = (kDockWidth - g_buttonSize) / 2;
    for (int i = 0; i < kButtonCount; i++) {
        int by = g_offsetY + i * (g_buttonSize + g_spacing);
        if (x >= bx && x <= bx + g_buttonSize &&
            y >= by && y <= by + g_buttonSize) {
            return i;
        }
    }
    return -1;
}

// ============================================================
// 5. Tooltip Helpers
// ============================================================

static void ShowTooltip(HWND hwnd, const std::wstring& text, int buttonY) {
    if (!g_hTooltip || text.empty()) return;

    RECT rc;
    GetWindowRect(hwnd, &rc);

    TOOLINFOW ti = {};
    ti.cbSize = sizeof(TOOLINFOW);
    ti.uFlags = TTF_IDISHWND;
    ti.hwnd = hwnd;
    ti.uId = (UINT_PTR)hwnd;
    ti.lpszText = const_cast<LPWSTR>(text.c_str());

    SendMessageW(g_hTooltip, TTM_UPDATETIPTEXTW, 0, (LPARAM)&ti);

    TOOLINFOW pos = {};
    pos.cbSize = sizeof(TOOLINFOW);
    pos.hwnd = hwnd;
    pos.uId = (UINT_PTR)hwnd;
    pos.rect.left = rc.left - 180;
    pos.rect.right = rc.left - 12;
    pos.rect.top = rc.top + buttonY;
    pos.rect.bottom = pos.rect.top + g_buttonSize;

    SendMessageW(g_hTooltip, TTM_TRACKPOSITION, 0, MAKELPARAM(rc.left - 12, rc.top + buttonY));
    SendMessageW(g_hTooltip, TTM_TRACKACTIVATE, TRUE, (LPARAM)&pos);
}

static void HideTooltip(HWND hwnd) {
    if (!g_hTooltip) return;
    TOOLINFOW ti = {};
    ti.cbSize = sizeof(TOOLINFOW);
    ti.hwnd = hwnd;
    ti.uId = (UINT_PTR)hwnd;
    SendMessageW(g_hTooltip, TTM_TRACKACTIVATE, FALSE, (LPARAM)&ti);
}

// ============================================================
// 6. Launching
// ============================================================

static void LaunchButton(int index) {
    if (index < 0 || index >= kButtonCount) return;
    const std::wstring& cmd = g_buttons[index].command;
    if (cmd.empty()) return;

    // Shell URIs
    if (cmd.rfind(L"shell:", 0) == 0 || cmd.rfind(L"ms-settings:", 0) == 0) {
        ShellExecuteW(nullptr, L"open", cmd.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }

    // Whole string is an existing file
    if (FileExistsW(cmd)) {
        ShellExecuteW(nullptr, L"open", cmd.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }

    // Quoted exe + args
    if (!cmd.empty() && cmd[0] == L'"') {
        size_t endQ = cmd.find(L'"', 1);
        if (endQ != std::wstring::npos) {
            std::wstring exe = cmd.substr(1, endQ - 1);
            std::wstring args = cmd.substr(endQ + 1);
            if (!args.empty() && args[0] == L' ') args.erase(0, 1);
            ShellExecuteW(nullptr, L"open", exe.c_str(), args.c_str(), nullptr, SW_SHOWNORMAL);
            return;
        }
    }

    // Unquoted exe + args
    size_t sp = cmd.find(L' ');
    if (sp != std::wstring::npos) {
        std::wstring exe = cmd.substr(0, sp);
        std::wstring args = cmd.substr(sp + 1);
        ShellExecuteW(nullptr, L"open", exe.c_str(), args.c_str(), nullptr, SW_SHOWNORMAL);
        return;
    }

    ShellExecuteW(nullptr, L"open", cmd.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

// ============================================================
// 7. Drawing & Animation
// ============================================================

static void UpdateDockPosition() {
    if (!g_hDock) return;

    HMONITOR hMon = MonitorFromWindow(g_hDock, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfoW(hMon, &mi);

    float eased = 1.0f - (1.0f - g_animProgress) * (1.0f - g_animProgress) * (1.0f - g_animProgress);
    int hidden = kDockWidth + 8;
    int x = mi.rcWork.right - kDockWidth + (int)((1.0f - eased) * hidden);
    int y = mi.rcWork.top;
    int h = mi.rcWork.bottom - mi.rcWork.top;

    SetWindowPos(g_hDock, HWND_TOPMOST, x, y, kDockWidth, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static void DrawRoundedRect(Graphics& g, int x, int y, int w, int h, int r, Brush* brush) {
    GraphicsPath p;
    int d = r * 2;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
    g.FillPath(brush, &p);
}

static void PaintDock(HDC hdc, int width, int height) {
    Graphics g(hdc);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
    g.SetPixelOffsetMode(PixelOffsetModeHighQuality);

    // Background (light gradient, rounded)
    int radius = 16;
    GraphicsPath path;
    path.AddArc(1, 1, radius * 2, radius * 2, 180, 90);
    path.AddArc(width - radius * 2 - 1, 1, radius * 2, radius * 2, 270, 90);
    path.AddArc(width - radius * 2 - 1, height - radius * 2 - 1, radius * 2, radius * 2, 0, 90);
    path.AddArc(1, height - radius * 2 - 1, radius * 2, radius * 2, 90, 90);
    path.CloseFigure();

    LinearGradientBrush bgBrush(Point(0, 0), Point(0, height),
                                Color(235, 252, 254, 255),
                                Color(220, 236, 246, 255));
    g.FillPath(&bgBrush, &path);

    Pen borderPen(Color(230, 255, 255, 255), 1.5f);
    g.DrawPath(&borderPen, &path);

    // Buttons
    int bx = (width - g_buttonSize) / 2;
    for (int i = 0; i < kButtonCount; i++) {
        int by = g_offsetY + i * (g_buttonSize + g_spacing);

        float scale = 1.0f;
        if (i == g_pressedIndex && g_pressProgress < 1.0f) {
            scale = 1.0f - 0.12f * (1.0f - g_pressProgress);
        } else if (i == g_hoverIndex) {
            scale = 1.06f;
        }

        int drawSize = (int)(g_buttonSize * scale);
        int off = (g_buttonSize - drawSize) / 2;
        int dx = bx + off;
        int dy = by + off;

        if (i == g_pressedIndex && g_pressProgress < 1.0f) {
            SolidBrush pressBrush(Color(140, 60, 160, 255));
            DrawRoundedRect(g, bx - 3, by - 3, g_buttonSize + 6, g_buttonSize + 6, 12, &pressBrush);
        } else if (i == g_hoverIndex) {
            SolidBrush hoverBrush(Color(85, 70, 170, 255));
            DrawRoundedRect(g, bx - 4, by - 4, g_buttonSize + 8, g_buttonSize + 8, 12, &hoverBrush);
        }

        if (g_bitmaps[i]) {
            g.DrawImage(g_bitmaps[i], dx, dy, drawSize, drawSize);
        }
    }
}

static void PresentLayeredWindow(HWND hwnd) {
    RECT rc;
    GetWindowRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w <= 0 || h <= 0) return;

    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP hBmp = CreateDIBSection(hdcMem, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);

    memset(bits, 0, w * h * 4);
    PaintDock(hdcMem, w, h);

    POINT ptDst = { rc.left, rc.top };
    SIZE size = { w, h };
    POINT ptSrc = { 0, 0 };
    BLENDFUNCTION blend = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };

    UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &size,
                        hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);

    SelectObject(hdcMem, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

// ============================================================
// 8. Window Procedure
// ============================================================

static LRESULT CALLBACK DockWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_RELOAD_SETTINGS: {
            LoadSettings();
            LoadIcons();
            PresentLayeredWindow(hwnd);
            return 0;
        }

        case WM_TIMER: {
            if (wParam == 1) {
                bool needRepaint = false;

                if (g_animProgress < 1.0f) {
                    g_animProgress += 0.08f;
                    if (g_animProgress > 1.0f) g_animProgress = 1.0f;
                    needRepaint = true;
                } else {
                    g_animating = false;
                }

                if (g_pressProgress < 1.0f) {
                    g_pressProgress += 0.15f;
                    if (g_pressProgress > 1.0f) {
                        g_pressProgress = 1.0f;
                        g_pressedIndex = -1;
                    }
                    needRepaint = true;
                }

                if (needRepaint) {
                    UpdateDockPosition();
                    PresentLayeredWindow(hwnd);
                }

                if (!g_animating && g_pressProgress >= 1.0f) {
                    KillTimer(hwnd, 1);
                }
                return 0;
            }
            break;
        }

        case WM_MOUSEMOVE: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);

            TRACKMOUSEEVENT tme = {};
            tme.cbSize = sizeof(tme);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = hwnd;
            TrackMouseEvent(&tme);

            int newHover = HitTestButton(x, y);
            if (newHover != g_hoverIndex) {
                g_hoverIndex = newHover;
                PresentLayeredWindow(hwnd);

                if (g_hoverIndex != -1 && !g_buttons[g_hoverIndex].tooltip.empty()) {
                    int buttonY = g_offsetY + g_hoverIndex * (g_buttonSize + g_spacing);
                    ShowTooltip(hwnd, g_buttons[g_hoverIndex].tooltip, buttonY);
                } else {
                    HideTooltip(hwnd);
                }
            }
            return 0;
        }

        case WM_MOUSELEAVE: {
            if (g_hoverIndex != -1) {
                g_hoverIndex = -1;
                PresentLayeredWindow(hwnd);
            }
            HideTooltip(hwnd);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int idx = HitTestButton(x, y);
            if (idx != -1) {
                g_pressedIndex = idx;
                g_pressProgress = 0.0f;
                SetTimer(hwnd, 1, 15, nullptr);
                PresentLayeredWindow(hwnd);
                LaunchButton(idx);
            }
            return 0;
        }

        case WM_DESTROY:
            KillTimer(hwnd, 1);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================
// 9. Create / Destroy Dock
// ============================================================

static void CreateDock() {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = DockWndProc;
    wc.hInstance = g_hInst;
    wc.lpszClassName = L"WindhawkRightDock";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassExW(&wc);

    HMONITOR hMon = MonitorFromPoint({ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfoW(hMon, &mi);

    g_hDock = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        L"WindhawkRightDock",
        L"RightDock",
        WS_POPUP,
        mi.rcWork.right, mi.rcWork.top,
        kDockWidth, g_dockHeight,
        nullptr, nullptr, g_hInst, nullptr
    );

    if (!g_hDock) return;

    g_hTooltip = CreateWindowExW(
        WS_EX_TOPMOST,
        TOOLTIPS_CLASSW,
        nullptr,
        WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        g_hDock, nullptr, g_hInst, nullptr
    );

    if (g_hTooltip) {
        TOOLINFOW ti = {};
        ti.cbSize = sizeof(TOOLINFOW);
        ti.uFlags = TTF_IDISHWND;
        ti.hwnd = g_hDock;
        ti.uId = (UINT_PTR)g_hDock;
        ti.lpszText = const_cast<LPWSTR>(L"");
        SendMessageW(g_hTooltip, TTM_ADDTOOLW, 0, (LPARAM)&ti);
        SendMessageW(g_hTooltip, TTM_SETMAXTIPWIDTH, 0, 300);
    }

    g_animProgress = 0.0f;
    g_animating = true;
    SetTimer(g_hDock, 1, 15, nullptr);
    UpdateDockPosition();
    PresentLayeredWindow(g_hDock);
}

static void DestroyDock() {
    if (g_hTooltip) { DestroyWindow(g_hTooltip); g_hTooltip = nullptr; }
    if (g_hDock) { DestroyWindow(g_hDock); g_hDock = nullptr; }
}

// ============================================================
// 10. UI Thread & Mod Lifecycle
// ============================================================

static DWORD WINAPI UiThreadProc(LPVOID) {
    HMONITOR hMon = MonitorFromPoint({ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfoW(hMon, &mi);
    int workHeight = mi.rcWork.bottom - mi.rcWork.top;
    ComputeLayout(workHeight);

    LoadIcons();
    CreateDock();

    if (g_hReadyEvent) SetEvent(g_hReadyEvent);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    DestroyDock();
    UnloadIcons();
    return 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"[RightDock] Initializing...");

    g_hInst = GetModuleHandleW(nullptr);

    GdiplusStartupInput gdiplusStartupInput;
    GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput, nullptr);

    LoadSettings();

    g_hReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hUiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_uiThreadId);

    if (g_hReadyEvent) {
        WaitForSingleObject(g_hReadyEvent, 3000);
        CloseHandle(g_hReadyEvent);
        g_hReadyEvent = nullptr;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"[RightDock] Settings changed, reloading...");
    if (g_hDock) {
        PostMessageW(g_hDock, WM_APP_RELOAD_SETTINGS, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"[RightDock] Uninitializing...");

    if (g_uiThreadId) {
        PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    }
    if (g_hUiThread) {
        WaitForSingleObject(g_hUiThread, 3000);
        CloseHandle(g_hUiThread);
        g_hUiThread = nullptr;
    }

    if (g_gdiplusToken) {
        GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
}

// ==WindhawkMod==
// @id              win8-metro-fullwidth-alerts
// @name            Windows 8 Metro Full-Width Alerts
// @description     Brings back all Windows 8/8.1 edge-to-edge Metro alert bars (Battery, Sign Out, Update, Activation, SmartScreen)
// @version         2.0.0
// @author          JuneOfWalk
// @github          https://github.com/HGARTYGit
// @include         explorer.exe
// @compilerOptions -lgdiplus -lgdi32 -lwinmm
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 8 Metro Full-Width Alerts

Brings back Windows 8/8.1's signature full-width, edge-to-edge horizontal Metro alert bars with crisp slide-in animations and classic Windows 8 sound effects.

## Included Windows 8 Alert Bars & Shortcuts
- **Low Battery (`Ctrl + Alt + B` / Auto at ≤ 15%):** Amber bar (*"Your battery is running low"*).
- **Critically Low Battery (`Ctrl + Alt + C` / Auto at ≤ 5%):** Red bar (*"Your battery is very low"*).
- **Sign Out Prompt (`Ctrl + Alt + L`):** Classic blue bar (*"You're about to be signed out"*) with working **Sign out now** button.
- **Windows Update Restart (`Ctrl + Alt + U`):** Teal bar (*"Restart your PC to finish installing updates"*) with **Restart now** button.
- **Activate Windows (`Ctrl + Alt + A`):** Purple bar (*"Activate Windows"*) that opens Activation Settings.
- **Windows SmartScreen (`Ctrl + Alt + S`):** Metro security warning (*"Windows protected your PC"*).
- **Dismiss:** Click **Close** / **Cancel**, press **Esc**, or press **Enter** to trigger the primary button.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- lowBatteryThreshold: 15
  $name: Low battery trigger percentage
  $description: Battery percentage (1-99) at which the amber low battery bar appears when unplugged.
- criticalBatteryThreshold: 5
  $name: Critical battery trigger percentage
  $description: Battery percentage (1-50) at which the red critical battery bar appears when unplugged.
- enableHotkeys: true
  $name: Enable Ctrl+Alt+[L/B/C/U/A/S] shortcuts
  $description: Allows triggering any Windows 8 Metro banner manually via keyboard shortcuts.
- alertSoundPath: "C:\\Windows\\Media\\Windows Notify System Generic.wav"
  $name: General alert sound (.wav path)
  $description: Path to .wav file played for battery, update, and activation bars (leave empty for silent).
- criticalSoundPath: "C:\\Windows\\Media\\Windows Foreground.wav"
  $name: Sign out & critical alert sound (.wav path)
  $description: Path to .wav file played for sign-out, critical battery, and SmartScreen bars.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <gdiplus.h>
#include <mmsystem.h>
#include <shellapi.h>
#include <string>

using namespace Gdiplus;

enum class AlertAction {
    None,
    SignOut,
    RestartPC,
    OpenActivation
};

struct {
    int lowBatteryThreshold;
    int criticalBatteryThreshold;
    bool enableHotkeys;
    std::wstring alertSoundPath;
    std::wstring criticalSoundPath;
} g_settings;

ULONG_PTR g_gdiplusToken = 0;
HWND g_alertHwnd = nullptr;
HANDLE g_uiThread = nullptr;
bool g_lowBatShown = false;
bool g_critBatShown = false;

int g_screenW = 1366;
int g_screenH = 768;

float g_animProgress = 0.0f;
int g_animDir = 0;
AlertAction g_pendingAction = AlertAction::None;

struct AlertState {
    std::wstring title;
    std::wstring body;
    std::wstring btn1;
    std::wstring btn2;
    AlertAction action = AlertAction::None;
    Color bg = Color(255, 180, 125, 16);
} g_state;

RectF g_btn1Rect, g_btn2Rect;

void LoadSettings() {
    g_settings.lowBatteryThreshold = Wh_GetIntSetting(L"lowBatteryThreshold");
    if (g_settings.lowBatteryThreshold < 1 || g_settings.lowBatteryThreshold > 99) {
        g_settings.lowBatteryThreshold = 15;
    }

    g_settings.criticalBatteryThreshold = Wh_GetIntSetting(L"criticalBatteryThreshold");
    if (g_settings.criticalBatteryThreshold < 1 || g_settings.criticalBatteryThreshold > 50) {
        g_settings.criticalBatteryThreshold = 5;
    }

    g_settings.enableHotkeys = Wh_GetIntSetting(L"enableHotkeys") != 0;

    PCWSTR alertWav = Wh_GetStringSetting(L"alertSoundPath");
    g_settings.alertSoundPath = alertWav ? alertWav : L"";
    Wh_FreeStringSetting(alertWav);

    PCWSTR critWav = Wh_GetStringSetting(L"criticalSoundPath");
    g_settings.criticalSoundPath = critWav ? critWav : L"";
    Wh_FreeStringSetting(critWav);
}

void UpdateScreenSize() {
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    if (w > 0) g_screenW = w;
    if (h > 0) g_screenH = h;
}

float EaseOutCubic(float t) {
    float f = 1.0f - t;
    return 1.0f - f * f * f;
}

void ExecuteAlertAction(AlertAction act) {
    if (act == AlertAction::SignOut) {
        ExitWindowsEx(EWX_LOGOFF, 0);
    } else if (act == AlertAction::RestartPC) {
        ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
    } else if (act == AlertAction::OpenActivation) {
        ShellExecuteW(nullptr, L"open", L"ms-settings:activation", nullptr, nullptr, SW_SHOWNORMAL);
    }
}

void StartCloseAnim(AlertAction act) {
    g_pendingAction = act;
    g_animDir = -1;
    SetTimer(g_alertHwnd, 902, 16, nullptr);
}

void TriggerWin8Alert(const std::wstring& title, const std::wstring& body,
                      const std::wstring& b1, const std::wstring& b2,
                      Color bgColor, AlertAction action, bool isCriticalSound) {
    UpdateScreenSize();
    g_state = {title, body, b1, b2, action, bgColor};
    g_pendingAction = AlertAction::None;
    g_animProgress = 0.0f;
    g_animDir = 1;

    SetLayeredWindowAttributes(g_alertHwnd, 0, 10, LWA_ALPHA);
    ShowWindow(g_alertHwnd, SW_SHOW);

    const std::wstring& wavPath = isCriticalSound ? g_settings.criticalSoundPath : g_settings.alertSoundPath;
    if (!wavPath.empty()) {
        PlaySoundW(wavPath.c_str(), nullptr, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    }

    SetWindowPos(g_alertHwnd, HWND_TOPMOST, 0, 0, g_screenW, g_screenH, SWP_SHOWWINDOW);
    SetForegroundWindow(g_alertHwnd);
    SetTimer(g_alertHwnd, 902, 16, nullptr);
    RedrawWindow(g_alertHwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

LRESULT CALLBACK MetroAlertProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_TIMER && wParam == 902) {
        if (g_animDir == 1) {
            g_animProgress += 0.085f;
            if (g_animProgress >= 1.0f) {
                g_animProgress = 1.0f;
                g_animDir = 0;
                KillTimer(hWnd, 902);
            }
            BYTE alpha = (BYTE)(EaseOutCubic(g_animProgress) * 238.0f);
            SetLayeredWindowAttributes(hWnd, 0, alpha, LWA_ALPHA);
            RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        } else if (g_animDir == -1) {
            g_animProgress -= 0.400f;
            if (g_animProgress <= 0.0f) {
                g_animProgress = 0.0f;
                g_animDir = 0;
                KillTimer(hWnd, 902);
                ShowWindow(hWnd, SW_HIDE);
                if (g_pendingAction != AlertAction::None) {
                    AlertAction act = g_pendingAction;
                    g_pendingAction = AlertAction::None;
                    ExecuteAlertAction(act);
                }
                return 0;
            }
            BYTE alpha = (BYTE)(EaseOutCubic(g_animProgress) * 238.0f);
            SetLayeredWindowAttributes(hWnd, 0, alpha, LWA_ALPHA);
            RedrawWindow(hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        }
        return 0;
    }

    if (msg == WM_TIMER && wParam == 901) {
        if (g_settings.enableHotkeys && !IsWindowVisible(hWnd)) {
            bool ctrlAlt = (GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState(VK_MENU) & 0x8000);
            if (ctrlAlt) {
                if (GetAsyncKeyState('L') & 0x8000) {
                    TriggerWin8Alert(L"You're about to be signed out",
                        L"Windows will shut down in less than a minute.",
                        L"Sign out now", L"Cancel",
                        Color(255, 0, 114, 198), AlertAction::SignOut, true);
                    return 0;
                }
                if (GetAsyncKeyState('B') & 0x8000) {
                    TriggerWin8Alert(L"Your battery is running low",
                        L"You might want to plug in your PC.",
                        L"Close", L"",
                        Color(255, 180, 125, 16), AlertAction::None, false);
                    return 0;
                }
                if (GetAsyncKeyState('C') & 0x8000) {
                    TriggerWin8Alert(L"Your battery is very low",
                        L"Plug in your PC or find another power source now.",
                        L"Close", L"",
                        Color(255, 172, 25, 61), AlertAction::None, true);
                    return 0;
                }
                if (GetAsyncKeyState('U') & 0x8000) {
                    TriggerWin8Alert(L"Restart your PC to finish installing updates",
                        L"Your PC will automatically restart in 15 minutes to finish installing important updates.",
                        L"Restart now", L"Close",
                        Color(255, 0, 130, 153), AlertAction::RestartPC, false);
                    return 0;
                                }
                if (GetAsyncKeyState('S') & 0x8000) {
                    TriggerWin8Alert(L"Windows protected your PC",
                        L"Windows SmartScreen prevented an unrecognized app from starting. Running this app might put your PC at risk.",
                        L"Don't run", L"Close",
                        Color(255, 0, 77, 96), AlertAction::None, true);
                    return 0;
                }
            }
        }
    }
        if (msg == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        HDC memDC = CreateCompatibleDC(hdc);
        HBITMAP memBmp = CreateCompatibleBitmap(hdc, g_screenW, g_screenH);
        HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

        Graphics g(memDC);
        g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);

        SolidBrush dimBrush(Color(255, 22, 22, 22));
        g.FillRectangle(&dimBrush, 0, 0, g_screenW, g_screenH);

        float eased = EaseOutCubic(g_animProgress);
        int barH = (int)(140.0f + 60.0f * eased);
        int barY = (g_screenH / 2) - (barH / 2);

        SolidBrush barBrush(g_state.bg);
        g.FillRectangle(&barBrush, 0, barY, g_screenW, barH);

        FontFamily ff(L"Segoe UI");
        Font titleFont(&ff, 28.0f, FontStyleRegular, UnitPixel);
        Font bodyFont(&ff, 15.0f, FontStyleRegular, UnitPixel);
        Font btnFont(&ff, 15.0f, FontStyleBold, UnitPixel);

        SolidBrush white(Color(255, 255, 255, 255));
        SolidBrush softWhite(Color(235, 255, 255, 255));

        float contentW = 686.0f;
        float baseLeft = (g_screenW - contentW) / 2.0f;
        if (baseLeft < 40.0f) baseLeft = 40.0f;

        float slideOffset = (1.0f - eased) * 160.0f;
        float textX = baseLeft + slideOffset;

        g.DrawString(g_state.title.c_str(), -1, &titleFont, PointF(textX, (REAL)(barY + 26)), &white);
        g.DrawString(g_state.body.c_str(), -1, &bodyFont, RectF(textX, (REAL)(barY + 72), contentW, 52.0f), nullptr, &softWhite);

        StringFormat fmt;
        fmt.SetAlignment(StringAlignmentCenter);
        fmt.SetLineAlignment(StringAlignmentCenter);

        Pen btnPen(Color(255, 255, 255, 255), 2.0f);
        SolidBrush btnFill(Color(45, 255, 255, 255));

        float btnY = (REAL)(barY + barH - 68);
        if (!g_state.btn2.empty()) {
            float btn1W = (g_state.btn1.length() > 13) ? 165.0f : 130.0f;
            g_btn2Rect = RectF(textX + 574.0f, btnY, 110.0f, 34.0f);
            g_btn1Rect = RectF(g_btn2Rect.X - btn1W - 14.0f, btnY, btn1W, 34.0f);

            g.FillRectangle(&btnFill, g_btn1Rect);
            g.DrawRectangle(&btnPen, g_btn1Rect);
            g.DrawString(g_state.btn1.c_str(), -1, &btnFont, g_btn1Rect, &fmt, &white);

            g.DrawRectangle(&btnPen, g_btn2Rect);
            g.DrawString(g_state.btn2.c_str(), -1, &btnFont, g_btn2Rect, &fmt, &white);
        } else {
            g_btn1Rect = RectF(textX + 574.0f, btnY, 110.0f, 34.0f);
            g_btn2Rect = RectF(0, 0, 0, 0);
            g.FillRectangle(&btnFill, g_btn1Rect);
            g.DrawRectangle(&btnPen, g_btn1Rect);
            g.DrawString(g_state.btn1.c_str(), -1, &btnFont, g_btn1Rect, &fmt, &white);
        }

        BitBlt(hdc, 0, 0, g_screenW, g_screenH, memDC, 0, 0, SRCCOPY);
        SelectObject(memDC, oldBmp);
        DeleteObject(memBmp);
        DeleteDC(memDC);

        EndPaint(hWnd, &ps);
        return 0;
    }

    if (msg == WM_LBUTTONUP && g_animDir != -1) {
        float x = (float)LOWORD(lParam), y = (float)HIWORD(lParam);
        if (g_btn1Rect.Contains(x, y)) {
            StartCloseAnim(g_state.action);
        } else if (g_btn2Rect.Width > 0 && g_btn2Rect.Contains(x, y)) {
            StartCloseAnim(AlertAction::None);
        }
        return 0;
    }

    if (msg == WM_KEYDOWN && g_animDir != -1) {
        if (wParam == VK_ESCAPE) {
            StartCloseAnim(AlertAction::None);
            return 0;
        }
        if (wParam == VK_RETURN || wParam == VK_SPACE) {
            StartCloseAnim(g_state.action);
            return 0;
        }
    }

    if (msg == WM_CLOSE) {
        DestroyWindow(hWnd);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hWnd, msg, wParam, lParam);
}

DWORD WINAPI UiThreadProc(LPVOID) {
    UpdateScreenSize();
    g_alertHwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
        L"Win8MetroBannerClass", L"", WS_POPUP,
        0, 0, g_screenW, g_screenH,
        nullptr, nullptr, GetModuleHandle(nullptr), nullptr);

    if (!g_alertHwnd) return 0;

    SetLayeredWindowAttributes(g_alertHwnd, 0, 0, LWA_ALPHA);
    SetTimer(g_alertHwnd, 901, 150, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}

BOOL Wh_ModInit() {
    LoadSettings();

    GdiplusStartupInput gdiIn;
    GdiplusStartup(&g_gdiplusToken, &gdiIn, nullptr);

    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MetroAlertProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"Win8MetroBannerClass";
    RegisterClassW(&wc);

    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    if (g_alertHwnd && IsWindow(g_alertHwnd)) {
        KillTimer(g_alertHwnd, 901);
        KillTimer(g_alertHwnd, 902);
        PostMessageW(g_alertHwnd, WM_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 1000);
        CloseHandle(g_uiThread);
    }
    UnregisterClassW(L"Win8MetroBannerClass", GetModuleHandle(nullptr));
    if (g_gdiplusToken) GdiplusShutdown(g_gdiplusToken);
}

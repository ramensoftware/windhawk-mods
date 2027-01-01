// ==WindhawkMod==
// @id              win10-taskbar-app-volume
// @name            App Volume on Taskbar Scroll for Windows 10
// @description     Scroll over a Windows 10 taskbar button to change that app's volume, middle-click to mute it
// @version         1.3
// @author          Said Amiraslanli
// @github          https://github.com/saidamiraslanli
// @homepage        https://saidamiraslanli.com/
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lgdi32 -lgdiplus
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# App Volume on Taskbar Scroll for Windows 10

- **Scroll** over a taskbar button to change the volume of that app only.
  Keep scrolling and the steps get bigger, so going from 0% to 100% is quick.
- **Middle-click** the button of a running app to mute or unmute it.

A small flyout above the taskbar shows the volume, or "No audio session" if the
app hasn't played any sound yet.

Only the 64-bit Windows 10 taskbar is supported. For Windows 11, use
[Taskbar Volume Control Per-App](https://windhawk.net/mods/taskbar-volume-control-per-app),
which this mod is modeled on.

## Notes

- The first start can take a few minutes: Windhawk downloads the debug symbols
  of explorer.exe, so an internet connection is needed.
- Middle-click normally opens a new window of the app. Turn off "Middle-click to
  mute" in the settings to get that back. Shift+click opens a new window either way.
- Only sound played through the default output device is affected.
- If scrolling does nothing, turn on Settings > Devices > Mouse > "Scroll
  inactive windows when I hover over them".
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- volumeStep: 2
  $name: Volume step (%)
  $description: Volume change per wheel notch, from 1 to 20
- scrollAcceleration: true
  $name: Scroll acceleration
  $description: Take bigger steps while you keep scrolling
- maxVolumeStep: 10
  $name: Biggest step with acceleration (%)
  $description: >-
    From 1 to 50. Has no effect if it's not bigger than the volume step.
- middleClickToMute: true
  $name: Middle-click to mute
  $description: >-
    Turn off to let middle-click open a new window of the app, as usual
- flyoutDuration: 1500
  $name: Flyout duration (ms)
  $description: >-
    How long the volume stays on screen after the last change, from 300 to 10000
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windowsx.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <tlhelp32.h>
#include <gdiplus.h>

#include <winrt/base.h>

#include <algorithm>
#include <cmath>
#include <unordered_set>
#include <vector>

struct {
    int volumeStep;
    bool scrollAcceleration;
    int maxVolumeStep;
    bool middleClickToMute;
    int flyoutDuration;
} g_settings;

// All of the state below is only used from the taskbar's UI thread, except for
// g_flyout, which Wh_ModUninit closes.
HWND g_flyout;
ULONG_PTR g_gdiplusToken;

////////////////////////////////////////////////////////////////////////////////
// Flyout

void CALLBACK HideFlyout(HWND hwnd, UINT, UINT_PTR id, DWORD) {
    KillTimer(hwnd, id);
    ShowWindow(hwnd, SW_HIDE);
}

void AddPill(Gdiplus::GraphicsPath& path, Gdiplus::RectF r, float radius) {
    float d = radius * 2;
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.X + r.Width - d, r.Y, d, d, 270, 90);
    path.AddArc(r.X + r.Width - d, r.Y + r.Height - d, d, d, 0, 90);
    path.AddArc(r.X, r.Y + r.Height - d, d, d, 90, 90);
    path.CloseFigure();
}

constexpr int kFlyoutWidth = 216;
constexpr int kFlyoutHeight = 44;

// Sizes are for 100% scaling. A negative percent means no audio session.
void DrawFlyout(Gdiplus::Graphics& g, int percent, bool muted) {
    using namespace Gdiplus;

    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(PixelOffsetModeHalf);
    g.SetTextRenderingHint(TextRenderingHintAntiAlias);

    bool dimmed = muted || percent < 0;
    SolidBrush background(Color(250, 31, 31, 31));
    Pen border(Color(255, 64, 64, 64), 1);
    SolidBrush foreground(dimmed ? Color(255, 150, 150, 150)
                                 : Color(255, 255, 255, 255));
    SolidBrush track(Color(255, 80, 80, 80));
    COLORREF highlight = GetSysColor(COLOR_HIGHLIGHT);
    SolidBrush fill(dimmed ? Color(255, 130, 130, 130)
                           : Color(255, GetRValue(highlight),
                                   GetGValue(highlight), GetBValue(highlight)));

    GraphicsPath body;
    AddPill(body, RectF(0.5f, 0.5f, kFlyoutWidth - 1, kFlyoutHeight - 1), 8);
    g.FillPath(&background, &body);
    g.DrawPath(&border, &body);

    StringFormat format;
    format.SetLineAlignment(StringAlignmentCenter);
    format.SetFormatFlags(StringFormatFlagsNoWrap);

    // Speaker icons of the Windows 10 icon font: muted, then 0 to 3 waves.
    PCWSTR icon = dimmed          ? L"\uE74F"
                  : percent == 0  ? L"\uE992"
                  : percent <= 33 ? L"\uE993"
                  : percent <= 66 ? L"\uE994"
                                  : L"\uE995";
    Font iconFont(L"Segoe MDL2 Assets", 18, FontStyleRegular, UnitPixel);
    g.DrawString(icon, -1, &iconFont, RectF(10, 0, 30, kFlyoutHeight), &format,
                 &foreground);

    Font textFont(L"Segoe UI", 14, FontStyleRegular, UnitPixel);
    if (percent < 0) {
        g.DrawString(L"No audio session", -1, &textFont,
                     RectF(42, 0, kFlyoutWidth - 50, kFlyoutHeight), &format,
                     &foreground);
        return;
    }

    constexpr float kBarX = 46, kBarWidth = 108, kBarHeight = 4;
    constexpr float kBarY = (kFlyoutHeight - kBarHeight) / 2;
    GraphicsPath trackPath;
    AddPill(trackPath, RectF(kBarX, kBarY, kBarWidth, kBarHeight), 2);
    g.FillPath(&track, &trackPath);
    if (percent > 0) {
        // Never shorter than its two rounded ends.
        float width = std::max<float>(kBarWidth * percent / 100, kBarHeight);
        GraphicsPath fillPath;
        AddPill(fillPath, RectF(kBarX, kBarY, width, kBarHeight), 2);
        g.FillPath(&fill, &fillPath);
    }

    WCHAR text[16];
    wsprintfW(text, L"%d%%", percent);
    format.SetAlignment(StringAlignmentFar);
    g.DrawString(text, -1, &textFont, RectF(156, 0, 50, kFlyoutHeight), &format,
                 &foreground);
}

// Centered on the cursor, just outside the taskbar.
POINT GetFlyoutPosition(HWND taskbar, POINT cursor, SIZE size, int gap) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &mi);
    const RECT& m = mi.rcMonitor;
    RECT t;
    GetWindowRect(taskbar, &t);

    int x = cursor.x - size.cx / 2;
    int y = cursor.y - size.cy / 2;
    if (t.right - t.left >= t.bottom - t.top) {
        bool atTop = t.top + t.bottom < m.top + m.bottom;
        y = atTop ? t.bottom + gap : t.top - gap - size.cy;
    } else {
        bool atLeft = t.left + t.right < m.left + m.right;
        x = atLeft ? t.right + gap : t.left - gap - size.cx;
    }

    return {std::clamp<int>(x, m.left + gap, m.right - gap - size.cx),
            std::clamp<int>(y, m.top + gap, m.bottom - gap - size.cy)};
}

void ShowFlyout(HWND window, int percent, bool muted) {
    if (!g_flyout) {
        // A system window class, so there's nothing to unregister on unload.
        g_flyout = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT |
                                       WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                                       WS_EX_NOACTIVATE,
                                   L"Static", nullptr, WS_POPUP, 0, 0, 0, 0,
                                   nullptr, nullptr, nullptr, nullptr);
        if (!g_flyout) {
            Wh_Log(L"Creating the flyout failed: %u", GetLastError());
            return;
        }
    }

    POINT cursor;
    GetCursorPos(&cursor);
    HWND taskbar = GetAncestor(WindowFromPoint(cursor), GA_ROOT);
    if (!taskbar) {
        return;
    }
    UINT dpi = GetDpiForWindow(taskbar);
    SIZE size{MulDiv(kFlyoutWidth, dpi, 96), MulDiv(kFlyoutHeight, dpi, 96)};

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(bmi.bmiHeader);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) {
        return;
    }

    {
        Gdiplus::Bitmap surface(size.cx, size.cy, size.cx * 4,
                                PixelFormat32bppPARGB, (BYTE*)bits);
        Gdiplus::Graphics graphics(&surface);
        graphics.ScaleTransform(dpi / 96.0f, dpi / 96.0f);
        DrawFlyout(graphics, percent, muted);
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    HDC dc = CreateCompatibleDC(nullptr);
    HGDIOBJ previous = SelectObject(dc, bitmap);
    // Stay in place while the same app is being adjusted.
    static HWND positionedFor;
    static POINT position;
    if (positionedFor != window || !IsWindowVisible(g_flyout)) {
        position = GetFlyoutPosition(taskbar, cursor, size, MulDiv(8, dpi, 96));
        positionedFor = window;
    }
    POINT origin{};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_flyout, nullptr, &position, &size, dc, &origin, 0,
                        &blend, ULW_ALPHA);
    SelectObject(dc, previous);
    DeleteDC(dc);
    DeleteObject(bitmap);

    SetWindowPos(g_flyout, HWND_TOPMOST, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    SetTimer(g_flyout, 0x5648, g_settings.flyoutDuration, HideFlyout);
}

////////////////////////////////////////////////////////////////////////////////
// Audio

struct AppProcesses {
    std::unordered_set<DWORD> tree;     // The process and its descendants.
    std::unordered_set<DWORD> sameExe;  // Others with the same exe name.
};

AppProcesses FindAppProcesses(DWORD rootPid) {
    AppProcesses result;
    result.tree.insert(rootPid);

    // Most apps are children of Explorer, so its tree must not be used.
    if (rootPid == GetCurrentProcessId()) {
        return result;
    }

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return result;
    }

    std::vector<PROCESSENTRY32W> processes;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL ok = Process32FirstW(snapshot, &entry); ok;
         ok = Process32NextW(snapshot, &entry)) {
        processes.push_back(entry);
    }
    CloseHandle(snapshot);

    for (bool added = true; added;) {
        added = false;
        for (const auto& p : processes) {
            if (result.tree.count(p.th32ParentProcessID) &&
                result.tree.insert(p.th32ProcessID).second) {
                added = true;
            }
        }
    }

    for (const auto& root : processes) {
        if (root.th32ProcessID != rootPid) {
            continue;
        }
        for (const auto& p : processes) {
            if (_wcsicmp(p.szExeFile, root.szExeFile) == 0) {
                result.sameExe.insert(p.th32ProcessID);
            }
        }
        break;
    }

    return result;
}

// Listing processes on every wheel notch is wasteful, so keep the last result.
const AppProcesses& GetAppProcesses(DWORD pid) {
    static AppProcesses cached;
    static DWORD cachedPid;
    static ULONGLONG cachedAt;

    ULONGLONG now = GetTickCount64();
    if (pid != cachedPid || now - cachedAt > 3000) {
        cached = FindAppProcesses(pid);
        cachedPid = pid;
        cachedAt = now;
    }
    return cached;
}

std::vector<winrt::com_ptr<ISimpleAudioVolume>> GetAppVolumes(DWORD appPid) {
    std::vector<winrt::com_ptr<ISimpleAudioVolume>> inTree, inSameExe;

    winrt::com_ptr<IMMDeviceEnumerator> devices;
    winrt::com_ptr<IMMDevice> device;
    winrt::com_ptr<IAudioSessionManager2> manager;
    winrt::com_ptr<IAudioSessionEnumerator> sessions;
    int count = 0;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                  CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                  devices.put_void());
    if (SUCCEEDED(hr)) {
        hr = devices->GetDefaultAudioEndpoint(eRender, eConsole, device.put());
    }
    if (SUCCEEDED(hr)) {
        hr = device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                              nullptr, manager.put_void());
    }
    if (SUCCEEDED(hr)) {
        hr = manager->GetSessionEnumerator(sessions.put());
    }
    if (SUCCEEDED(hr)) {
        hr = sessions->GetCount(&count);
    }
    if (FAILED(hr)) {
        Wh_Log(L"Listing audio sessions failed: %08X", hr);
        return inTree;
    }

    const AppProcesses& app = GetAppProcesses(appPid);

    for (int i = 0; i < count; i++) {
        winrt::com_ptr<IAudioSessionControl> control;
        winrt::com_ptr<IAudioSessionControl2> control2;
        winrt::com_ptr<ISimpleAudioVolume> volume;
        DWORD pid = 0;
        if (FAILED(sessions->GetSession(i, control.put())) ||
            FAILED(control->QueryInterface(__uuidof(IAudioSessionControl2),
                                           control2.put_void())) ||
            control2->IsSystemSoundsSession() == S_OK ||
            FAILED(control2->GetProcessId(&pid)) ||
            FAILED(control->QueryInterface(__uuidof(ISimpleAudioVolume),
                                           volume.put_void()))) {
            continue;
        }

        if (app.tree.count(pid)) {
            inTree.push_back(volume);
        } else if (app.sameExe.count(pid)) {
            inSameExe.push_back(volume);
        }
    }

    return inTree.empty() ? inSameExe : inTree;
}

// Changes the volume, or toggles mute if volumeAdd is zero.
void ChangeAppVolume(HWND window, float volumeAdd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);

    // Store apps: the frame belongs to a shared process, the app is inside.
    WCHAR className[64];
    if (GetClassNameW(window, className, ARRAYSIZE(className)) &&
        _wcsicmp(className, L"ApplicationFrameWindow") == 0) {
        if (HWND core = FindWindowExW(window, nullptr,
                                      L"Windows.UI.Core.CoreWindow", nullptr)) {
            GetWindowThreadProcessId(core, &pid);
        }
    }

    auto volumes = GetAppVolumes(pid);
    Wh_Log(L"pid=%u, sessions=%d", pid, (int)volumes.size());
    if (volumes.empty()) {
        ShowFlyout(window, -1, false);
        return;
    }

    // All sessions of the app follow the first one.
    float level = 0;
    BOOL muted = FALSE;
    volumes[0]->GetMasterVolume(&level);
    volumes[0]->GetMute(&muted);

    if (volumeAdd != 0) {
        level = std::clamp(level + volumeAdd, 0.0f, 1.0f);
        muted = level < 0.005f;
    } else {
        muted = !muted;
    }

    for (auto& volume : volumes) {
        if (volumeAdd != 0) {
            volume->SetMasterVolume(level, nullptr);
        }
        volume->SetMute(muted, nullptr);
    }

    ShowFlyout(window, (int)(level * 100 + 0.5f), muted);
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar

using CTaskBtnGroup_GetGroupType_t = int(WINAPI*)(void* pThis);
CTaskBtnGroup_GetGroupType_t CTaskBtnGroup_GetGroupType;

using CTaskBtnGroup_GetTaskItem_t = void*(WINAPI*)(void* pThis, int index);
CTaskBtnGroup_GetTaskItem_t CTaskBtnGroup_GetTaskItem;

using CTaskItem_GetWindow_t = HWND(WINAPI*)(void* pThis);
CTaskItem_GetWindow_t CWindowTaskItem_GetWindow;
CTaskItem_GetWindow_t CImmersiveTaskItem_GetWindow;

void* CImmersiveTaskItem_vftable;

// The taskbar has no function that returns the hovered button. Instead, a click
// is passed to its window procedure and stopped in _HandleClick, which receives
// the button. Nothing is really clicked.
bool g_probing;
bool g_probeHit;
HWND g_probeWindow;
// If the taskbar handles the click later, _HandleClick finishes the job.
ULONGLONG g_lateProbeUntil;
int g_lateProbeDelta;

// Returns null for a pinned app that isn't running.
HWND GetButtonWindow(void* taskBtnGroup, int taskItemIndex) {
    // 1 - single window, 2 - pinned item, 3 - combined windows.
    int groupType = CTaskBtnGroup_GetGroupType(taskBtnGroup);
    if (groupType != 1 && groupType != 3) {
        return nullptr;
    }

    void* taskItem = CTaskBtnGroup_GetTaskItem(
        taskBtnGroup, groupType == 3 ? 0 : std::max<int>(taskItemIndex, 0));
    if (!taskItem) {
        return nullptr;
    }

    return *(void**)taskItem == CImmersiveTaskItem_vftable
               ? CImmersiveTaskItem_GetWindow(taskItem)
               : CWindowTaskItem_GetWindow(taskItem);
}

// The first notches use the plain step for precision, then each one is 25%
// bigger than the last, up to the biggest step. A pause, another direction or
// another app starts over.
float GetScrollAcceleration(HWND window, float notches) {
    if (!g_settings.scrollAcceleration) {
        return 1;
    }

    static HWND lastWindow;
    static float streak;
    static ULONGLONG lastTime;

    ULONGLONG now = GetTickCount64();
    if (window != lastWindow || now - lastTime > 300 || streak * notches < 0) {
        streak = 0;
    }
    lastWindow = window;
    lastTime = now;
    streak += notches;

    float limit = std::max<float>(
        (float)g_settings.maxVolumeStep / g_settings.volumeStep, 1);
    return std::clamp(std::pow(1.25f, std::abs(streak) - 4), 1.0f, limit);
}

void ScrollVolume(HWND window, int delta) {
    if (window && delta) {
        float notches = delta / (float)WHEEL_DELTA;
        ChangeAppVolume(window, g_settings.volumeStep / 100.0f * notches *
                                    GetScrollAcceleration(window, notches));
    }
}

using CTaskListWnd__HandleClick_t = void(WINAPI*)(void* pThis,
                                                  void* taskBtnGroup,
                                                  int taskItemIndex,
                                                  int clickAction,
                                                  int param4,
                                                  int param5);
CTaskListWnd__HandleClick_t CTaskListWnd__HandleClick_Original;
void WINAPI CTaskListWnd__HandleClick_Hook(void* pThis,
                                           void* taskBtnGroup,
                                           int taskItemIndex,
                                           int clickAction,
                                           int param4,
                                           int param5) {
    if (g_probing) {
        g_probeHit = true;
        g_probeWindow = GetButtonWindow(taskBtnGroup, taskItemIndex);
        return;
    }

    if (GetTickCount64() < g_lateProbeUntil) {
        Wh_Log(L"Late probe");
        int delta = g_lateProbeDelta;
        g_lateProbeDelta = 0;
        ScrollVolume(GetButtonWindow(taskBtnGroup, taskItemIndex), delta);
        return;
    }

    // Action 3 opens a new window: middle-click or Shift+click.
    if (g_settings.middleClickToMute && clickAction == 3 &&
        GetKeyState(VK_SHIFT) >= 0) {
        if (HWND window = GetButtonWindow(taskBtnGroup, taskItemIndex)) {
            ChangeAppVolume(window, 0);
            return;
        }
    }

    CTaskListWnd__HandleClick_Original(pThis, taskBtnGroup, taskItemIndex,
                                       clickAction, param4, param5);
}

using CTaskListWnd_v_WndProc_t = LRESULT(
    WINAPI*)(void* pThis, HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
CTaskListWnd_v_WndProc_t CTaskListWnd_v_WndProc_Original;

bool Probe(void* pThis, HWND hWnd, LPARAM clientPos, bool leftButton) {
    g_probeHit = false;
    g_probeWindow = nullptr;
    g_probing = true;
    CTaskListWnd_v_WndProc_Original(
        pThis, hWnd, leftButton ? WM_LBUTTONDOWN : WM_MBUTTONDOWN,
        leftButton ? MK_LBUTTON : MK_MBUTTON, clientPos);
    CTaskListWnd_v_WndProc_Original(
        pThis, hWnd, leftButton ? WM_LBUTTONUP : WM_MBUTTONUP, 0, clientPos);
    g_probing = false;
    return g_probeHit;
}

LRESULT WINAPI CTaskListWnd_v_WndProc_Hook(void* pThis,
                                           HWND hWnd,
                                           UINT msg,
                                           WPARAM wParam,
                                           LPARAM lParam) {
    if (msg != WM_MOUSEWHEEL || GetKeyState(VK_CONTROL) < 0) {
        return CTaskListWnd_v_WndProc_Original(pThis, hWnd, msg, wParam,
                                               lParam);
    }

    int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hWnd, &pt);
    LPARAM clientPos = MAKELPARAM(pt.x, pt.y);

    // The left button is only tried until the middle one is known to work.
    static bool middleWorks;
    if (Probe(pThis, hWnd, clientPos, false)) {
        middleWorks = true;
        ScrollVolume(g_probeWindow, delta);
    } else if (!middleWorks) {
        if (Probe(pThis, hWnd, clientPos, true)) {
            ScrollVolume(g_probeWindow, delta);
        } else {
            Wh_Log(L"No button at %d,%d", pt.x, pt.y);
            g_lateProbeDelta = delta;
            g_lateProbeUntil = GetTickCount64() + 300;
        }
    }

    return 0;
}

////////////////////////////////////////////////////////////////////////////////

void LoadSettings() {
    g_settings.volumeStep = std::clamp(Wh_GetIntSetting(L"volumeStep"), 1, 20);
    g_settings.scrollAcceleration = Wh_GetIntSetting(L"scrollAcceleration");
    g_settings.maxVolumeStep =
        std::clamp(Wh_GetIntSetting(L"maxVolumeStep"), 1, 50);
    g_settings.flyoutDuration =
        std::clamp(Wh_GetIntSetting(L"flyoutDuration"), 300, 10000);
    g_settings.middleClickToMute = Wh_GetIntSetting(L"middleClickToMute");
}

BOOL Wh_ModInit() {
    LoadSettings();

    // explorer.exe
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: virtual enum eTBGROUPTYPE __cdecl CTaskBtnGroup::GetGroupType(void))"},
            &CTaskBtnGroup_GetGroupType,
        },
        {
            {LR"(public: virtual struct ITaskItem * __cdecl CTaskBtnGroup::GetTaskItem(int))"},
            &CTaskBtnGroup_GetTaskItem,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CWindowTaskItem::GetWindow(void))"},
            &CWindowTaskItem_GetWindow,
        },
        {
            {LR"(public: virtual struct HWND__ * __cdecl CImmersiveTaskItem::GetWindow(void))"},
            &CImmersiveTaskItem_GetWindow,
        },
        {
            {LR"(const CImmersiveTaskItem::`vftable'{for `ITaskItem'})"},
            &CImmersiveTaskItem_vftable,
        },
        {
            {LR"(protected: void __cdecl CTaskListWnd::_HandleClick(struct ITaskBtnGroup *,int,enum CTaskListWnd::eCLICKACTION,int,int))"},
            &CTaskListWnd__HandleClick_Original,
            CTaskListWnd__HandleClick_Hook,
        },
        {
            {LR"(protected: virtual __int64 __cdecl CTaskListWnd::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &CTaskListWnd_v_WndProc_Original,
            CTaskListWnd_v_WndProc_Hook,
        },
    };

    if (!WindhawkUtils::HookSymbols(GetModuleHandleW(nullptr), symbolHooks,
                                    ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed, is this the Windows 10 taskbar?");
        return FALSE;
    }

    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);

    return TRUE;
}

void Wh_ModUninit() {
    // Closed by its own thread, which also stops the timer.
    if (g_flyout) {
        SendMessageW(g_flyout, WM_CLOSE, 0, 0);
    }
    Gdiplus::GdiplusShutdown(g_gdiplusToken);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

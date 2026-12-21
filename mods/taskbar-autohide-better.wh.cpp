// ==WindhawkMod==
// @id                  taskbar-autohide-better
// @name                Better Taskbar Autohide
// @description         Allow taskbar autohide when inactive window notified
// @description:zh-CN   非活动窗口有通知时，任务栏仍然可以自动隐藏
// @version             1.3
// @author              Cirn09
// @github              https://github.com/Cirn09
// @homepage            https://blog.cirn09.xyz/
// @include             explorer.exe
// @compilerOptions     -lversion -ldwmapi
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Better Taskbar Autohide
Windows taskbar is forced to show at the top when there are notifications for
inactive windows and auto-hide enabled, which can cover something. This module
allows the taskbar to be shown for a while and then re-hidden.

Supports Windows 10 and Windows 11, but due to Windows 11 taskbar design,
Hiding the taskbar when there is a notification will make the window
notification completely invisible (at least an orange line can be seen on screen
edge under Windows 10)

![](https://i.imgur.com/BNyrMQc.gif)

Thumbnails, jump lists and taskbar menus keep the taskbar shown while the
pointer is on them. Between the taskbar and a thumbnail there's a small gap, and
while the pointer crosses it the taskbar is allowed to hide.

Other taskbar mods can make this happen more often:
- Mods that change when the taskbar hides or shows (a hide delay or speed) can
  hide it before the pointer reaches the thumbnail. For example, with *Taskbar
  Auto-Hide Instant Show*, set *Hide delay in ms* to at least 1000.
- Mods that change the taskbar's size or animation can widen the gap.

If the taskbar hides on the way to a thumbnail, raise the hide delay in your
other taskbar mods, or turn them off one at a time to find the cause.

---

原版的任务栏在启用了自动隐藏时，非活动窗口有通知时，任务栏会强制显示在最上层，
这会挡住一些窗口。这个模块可以让任务栏显示一段时间后重新隐藏。

支持 Windows 10 和 Windows 11，但是由于 Windows 11 的 任务栏设计问题，
有通知时隐藏任务栏会让人完全注意不到窗口通知（Windows 10
下至少可以看到一条橙色线）

鼠标在缩略图、跳转列表或任务栏菜单上时，任务栏会保持显示。任务栏和缩略图之间有一小段
空隙，鼠标经过这段空隙时任务栏可以隐藏。

其他任务栏模组可能让这种情况更常见：
- 改变任务栏隐藏或显示时机的模组（隐藏延迟或速度），可能在鼠标到达缩略图之前就隐藏任务栏。
  例如使用 *Taskbar Auto-Hide Instant Show* 时，请把 *Hide delay in ms* 设为至少 1000。
- 改变任务栏大小或动画的模组会加宽这段空隙。

如果移向缩略图时任务栏隐藏了，请调大其他任务栏模组的隐藏延迟，或逐个关闭它们来找出原因。
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- delay: 1500
*/
// ==/WindhawkModSettings==

#include <minwindef.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <dwmapi.h>
#include <cstdint>
#include <string>
#include <string_view>

using WndProc_t = LRESULT(__thiscall*)(void* pThis,
                                       HWND hWnd,
                                       UINT msg,
                                       WPARAM wParam,
                                       LPARAM lParam);
// The x86 symbol is __stdcall (this on the stack); x64 has one convention.
using PermitAutoHide_t = BOOL(__stdcall*)(void* pThis);
enum class ExplorerVersion {
    Unsupported,
    Win10,
    Win11,
};

WndProc_t WndProc_o = nullptr;
PermitAutoHide_t PermitAutoHide_o = nullptr;
FILETIME lastNotifyTime = {0};
int delayMile_g;
ExplorerVersion explorerVer_g;

inline uint64_t Filetime2U64(PFILETIME pFiletime) {
    return ((uint64_t)pFiletime->dwHighDateTime << 32) |
           (pFiletime->dwLowDateTime);
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen)
        *puPtrLen = uPtrLen;

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

ExplorerVersion GetExplorerVersion() {
    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo)
        return ExplorerVersion::Unsupported;

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD minor = LOWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD qfe = LOWORD(fixedFileInfo->dwFileVersionLS);

    Wh_Log(L"Exploer version: %u.%u.%u.%u", major, minor, build, qfe);

    switch (major) {
        case 10:
            if (build < 22000)
                return ExplorerVersion::Win10;
            else
                return ExplorerVersion::Win11;
            break;
    }

    return ExplorerVersion::Unsupported;
}

__thiscall LRESULT WndProc_hook(void* pThis,
                                HWND hWnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    // The shell hook message number is assigned at runtime.
    static UINT notificationMsgId = RegisterWindowMessageW(L"SHELLHOOK");
    if (msg == notificationMsgId && wParam == HSHELL_FLASH) {
        GetSystemTimeAsFileTime(&lastNotifyTime);
    }
    return WndProc_o(pThis, hWnd, msg, wParam, lParam);
}

// Taskbar UI (thumbnails, jump lists, taskbar menus) runs on the taskbar's own
// threads. Other Explorer windows (Properties, Run, folders) don't count.
struct TaskbarThreads {
    DWORD ids[8];
    int count;

    bool Has(DWORD id) const {
        for (int i = 0; i < count; i++) {
            if (ids[i] == id)
                return true;
        }
        return false;
    }
    void Add(HWND hWnd) {
        DWORD id = hWnd ? GetWindowThreadProcessId(hWnd, nullptr) : 0;
        if (id && !Has(id) && count < (int)ARRAYSIZE(ids))
            ids[count++] = id;
    }
    bool Owns(HWND hWnd) const {
        return hWnd && Has(GetWindowThreadProcessId(hWnd, nullptr));
    }
};

struct PointScan {
    POINT pt;
    bool found;
};

BOOL CALLBACK PointScanProc(HWND hWnd, LPARAM lParam) {
    PointScan* scan = (PointScan*)lParam;
    RECT rc;
    if (!IsWindowVisible(hWnd) || !GetWindowRect(hWnd, &rc) ||
        !PtInRect(&rc, scan->pt))
        return TRUE;
    // A closed thumbnail can stay "visible" but cloaked.
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked)
        return TRUE;
    // Skip large invisible host windows that cover much of a screen.
    MONITORINFO mi = {sizeof(mi)};
    if (GetMonitorInfoW(MonitorFromRect(&rc, MONITOR_DEFAULTTONEAREST), &mi)) {
        LONGLONG area = (LONGLONG)(rc.right - rc.left) * (rc.bottom - rc.top);
        LONGLONG mon = (LONGLONG)(mi.rcMonitor.right - mi.rcMonitor.left) *
                       (mi.rcMonitor.bottom - mi.rcMonitor.top);
        if (area * 2 > mon)
            return TRUE;
    }
    scan->found = true;
    return FALSE;
}

// True while a thumbnail, jump list or taskbar menu is in front or under the
// pointer, so the taskbar doesn't hide under it.
bool TaskbarUiInUse() {
    TaskbarThreads t = {};
    t.Add(FindWindowW(L"Shell_TrayWnd", nullptr));
    HWND hWnd = nullptr;
    while ((hWnd = FindWindowExW(nullptr, hWnd, L"Shell_SecondaryTrayWnd",
                                 nullptr))) {
        t.Add(hWnd);
    }
    if (!t.count)
        return false;

    if (t.Owns(GetForegroundWindow()))
        return true;

    POINT pt;
    if (GetCursorPos(&pt)) {
        HWND under = WindowFromPoint(pt);
        if (t.Owns(under ? GetAncestor(under, GA_ROOT) : nullptr))
            return true;

        // Some thumbnails are click-through, so WindowFromPoint skips them:
        // also check the rectangles of the taskbar threads' visible windows.
        PointScan scan = {pt, false};
        for (int i = 0; i < t.count && !scan.found; i++)
            EnumThreadWindows(t.ids[i], PointScanProc, (LPARAM)&scan);
        if (scan.found)
            return true;
    }

    HWND menu = nullptr;
    while ((menu = FindWindowExW(nullptr, menu, L"#32768", nullptr))) {
        if (IsWindowVisible(menu) && t.Owns(menu))
            return true;
    }
    return false;
}

BOOL __stdcall PermitAutoHide_hook(void* pThis) {
    FILETIME currentTime;
    GetSystemTimeAsFileTime(&currentTime);
    if (Filetime2U64(&currentTime) - Filetime2U64(&lastNotifyTime) <=
        (uint64_t)delayMile_g)
        return PermitAutoHide_o(pThis);

    // Keep Windows' answer while taskbar UI is in use; otherwise allow hiding
    // even though a window is flashing.
    BOOL permit = PermitAutoHide_o(pThis);
    if (!permit && TaskbarUiInUse())
        return permit;
    return TRUE;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init " WH_MOD_ID L" version " WH_MOD_VERSION);
    WH_FIND_SYMBOL f;
    HMODULE hModule;
    delayMile_g = Wh_GetIntSetting(L"delay") * 10 * 1000;  // 100-nanosecond
    explorerVer_g = GetExplorerVersion();

    switch (explorerVer_g) {
        case ExplorerVersion::Win10:
            hModule = LoadLibrary(L"explorer.exe");
            break;
        case ExplorerVersion::Win11:
            hModule = LoadLibrary(L"taskbar.dll");
            break;

        case ExplorerVersion::Unsupported:
        default:
            Wh_Log(L"Unsupported Explorer version");
            return FALSE;
    }

    // explorer.exe, taskbar.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {{
          L"protected: virtual __int64 __cdecl CTaskBand::v_WndProc("
           L"struct HWND__ *,unsigned int,unsigned __int64,__int64)",
          L"protected: virtual long __thiscall CTaskBand::v_WndProc("
           L"struct HWND__ *,unsigned int,unsigned int,long)",
         },
         (void**)&WndProc_o,
         (void*)WndProc_hook},
        {{
          L"public: virtual int __cdecl CTaskListWnd::PermitAutoHide(void)",
          L"public: virtual int __stdcall CTaskListWnd::PermitAutoHide(void)",
         },
         (void**)&PermitAutoHide_o,
         (void*)PermitAutoHide_hook}};

    return HookSymbols(hModule, symbolHooks, ARRAYSIZE(symbolHooks));
}

void Wh_ModSettingsChanged() {
    delayMile_g = Wh_GetIntSetting(L"delay") * 10 * 1000;  // 100-nanosecond
}

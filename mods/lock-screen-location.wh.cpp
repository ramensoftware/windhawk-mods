// ==WindhawkMod==
// @id              lock-screen-location
// @name            Lock Screen Location
// @description     Makes the lock screen build itself on a chosen monitor by redirecting the primary-monitor lookups, without touching the display arrangement.
// @version         1.0
// @author          karayelxyz
// @github          https://github.com/karayelxyz
// @include         explorer.exe
// @include         logonui.exe
// @include         lockapp.exe
// @include         lockscreencontentserver.exe
// @compilerOptions -luser32 -lwtsapi32 -lgdi32 -lgdiplus -ladvapi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModSettings==
/*
- targetDisplay: none
  $name: Lock screen display
  $description: The display that shows the lock screen. The list is filled from the displays that are attached right now, so a monitor that is unplugged at the moment keeps its stored value here.
  #! $dynamicSelect: true
- logFilePath: ""
  $name: Diagnostic log file
  $description: Optional full path of a file to append the mod's own log lines to. Leave empty to disable.
*/
// ==/WindhawkModSettings==

// ==WindhawkModReadme==
/*
# Lock Screen Location

Windows always draws the lock screen on the display that sits at the origin of the
desktop, and has no setting to move it. This mod puts the lock screen, with its
picture, clock and password field, on the display you choose. The display
arrangement is never changed.

> **Required before it works: allow Windhawk to inject into `logonui.exe`.**

Windhawk treats `logonui.exe` as a critical system process and skips it by default.

1. Open Windhawk and go to **Settings** > **Advanced settings** > **More advanced
   settings**.
2. Add `logonui.exe` to the **Process inclusion list**.
3. Pick your display in this mod's settings.

Without the inclusion entry the desktop part of the lock screen moves, but the clock
and the password field stay on the original display.

## Settings

* **Lock screen display** - the display that shows the lock screen. The list is built
  from the displays that are attached right now; `Disabled` leaves everything as
  Windows does it.
* **Diagnostic log file** - optional path to append the mod's own log lines to.

## Notes

* The picture is taken from Windows' own lock screen cache, so the wallpaper you
  picked in Settings is the one that appears.
* A target display with a different resolution than the primary is not verified.
* The boot-time logon screen is not covered; the mod loads with your session.
* Still pictures only. A slideshow or a video lock background is not followed.
*/
// ==/WindhawkModReadme==

#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <wtsapi32.h>
#include <wingdi.h>
#include <winuser.h>
#include <sddl.h>
#include <winreg.h>
#include <gdiplus.h>

namespace {

int g_targetDisplayIndex = 0;
PCWSTR g_logFilePath = nullptr;
HMONITOR g_targetMonitor = nullptr;
RECT g_targetRect = {};
bool g_hasTargetRect = false;
volatile LONG g_logBudget = 400;
ULONGLONG g_startTick = 0;
bool g_hostIsLockProcess = false;
bool g_hostIsSystem = false;

// Guards every piece of state that more than one thread touches: the loaded picture and its path,
// the tracked window list, the target rectangle and the log path. The window procedure runs on the
// thread that owns the window while the scan runs on the worker thread, and both of them draw and
// repaint, so without this a reload could delete the picture while the other thread was inside
// DrawImage.
//
// Two rules keep it deadlock free, because a modal call can hand control to another thread that
// takes this same lock:
//   1. never hold it across CallWindowProcW, SetWindowPos, SendMessage or any other call that can
//      run a window procedure of another thread;
//   2. take it for short reads and writes only, never across file or image loading.
CRITICAL_SECTION g_stateLock = {};
bool g_lockInitialized = false;

class StateGuard {
public:
    StateGuard() {
        if (g_lockInitialized) {
            EnterCriticalSection(&g_stateLock);
        }
    }
    ~StateGuard() {
        if (g_lockInitialized) {
            LeaveCriticalSection(&g_stateLock);
        }
    }

    StateGuard(const StateGuard&) = delete;
    StateGuard& operator=(const StateGuard&) = delete;
};

// True while a lock surface exists in this process. The session flag alone is not enough: measured
// at unlock, Windows still reported the session as locked for a while after the lock windows were
// gone, so every monitor query the desktop made was answered with the origin rectangle and the
// wallpaper was recomposed from it, which showed up as the picture ghosting on the other monitor.
// Geometry is only redirected while a lock surface is actually on screen.
volatile bool g_lockSurfacesPresent = false;
// Set when the surfaces disappeared while the session still reported itself as locked. That is the
// unlock transition, and the redirects must be off from that moment: measured, the desktop's own
// monitor queries were answered with the origin rectangle for tens of milliseconds after the lock
// windows were gone, and the wallpaper was recomposed from it - the ghosting on the other monitor.
// Both flags are written by the scan thread and read by the hook threads, so they are volatile: the
// read is a single word and a one-scan delay either way is harmless.
volatile bool g_lockSurfacesGone = false;
volatile int g_lockSurfacesSeen = 0;
int g_lockSurfacesThisScan = 0;

// Every redirect stays inert while the desktop is usable. The mod is injected into
// explorer.exe because that process owns two of the lock surfaces, and without this
// gate the hooks would also answer the desktop's own monitor questions.
bool g_lockStateCached = false;
ULONGLONG g_lockStateAt = 0;
constexpr ULONGLONG kLockStateCacheMs = 200;

bool IsSessionLocked() {
    ULONGLONG now = GetTickCount64();
    if (g_lockStateAt && now - g_lockStateAt < kLockStateCacheMs) {
        return g_lockStateCached;
    }

    bool locked = false;
    LPWSTR buffer = nullptr;
    DWORD bytes = 0;
    if (WTSQuerySessionInformationW(WTS_CURRENT_SERVER_HANDLE, WTS_CURRENT_SESSION,
                                    WTSSessionInfoEx, &buffer, &bytes) &&
        buffer && bytes >= sizeof(WTSINFOEXW)) {
        auto* info = (WTSINFOEXW*)buffer;
        if (info->Level == 1) {
            // WTS_SESSIONSTATE_LOCK is 0 and WTS_SESSIONSTATE_UNLOCK is 1, so the flag
            // is compared against the locked constant instead of being treated as bool.
            locked = info->Data.WTSInfoExLevel1.SessionFlags == WTS_SESSIONSTATE_LOCK;
        }
    }

    if (buffer) {
        WTSFreeMemory(buffer);
    }

    g_lockStateCached = locked;
    g_lockStateAt = now;
    return locked;
}

// LogonUI.exe and LockApp.exe exist only while the session is locked, so a hit inside
// them is always a lock screen surface and the query is skipped.
bool LockScreenActive() {
    return g_hostIsLockProcess || IsSessionLocked();
}

// Controls only the geometry redirects. The session flag lags at unlock: Windows kept reporting the
// session as locked after the lock windows were already destroyed, so the desktop's own monitor
// queries were still answered with the origin rectangle and the wallpaper was recomposed from it.
// That recomposition is the ghosting that appeared on the other monitor for a few frames. A lock
// surface on screen is the honest signal, so the geometry is only redirected while one exists.
bool LockGeometryActive() {
    if (g_hostIsLockProcess) {
        return true;
    }

    return g_lockSurfacesPresent && !g_lockSurfacesGone && IsSessionLocked();
}

void AppendToLogFile(const wchar_t* text) {
    if (!g_logFilePath || !g_logFilePath[0]) {
        return;
    }

    HANDLE file = CreateFileW(g_logFilePath, FILE_APPEND_DATA,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }

    wchar_t line[1200] = L"";
    _snwprintf(line, ARRAYSIZE(line), L"[lock-screen-location:%u] +%llu ms: %s\r\n",
               GetCurrentProcessId(),
               g_startTick ? GetTickCount64() - g_startTick : 0ULL, text);

    int bytes = WideCharToMultiByte(CP_UTF8, 0, line, -1, nullptr, 0, nullptr, nullptr);
    if (bytes > 1) {
        char* utf8 = (char*)HeapAlloc(GetProcessHeap(), 0, bytes);
        if (utf8) {
            WideCharToMultiByte(CP_UTF8, 0, line, -1, utf8, bytes, nullptr, nullptr);
            DWORD written = 0;
            WriteFile(file, utf8, bytes - 1, &written, nullptr);
            HeapFree(GetProcessHeap(), 0, utf8);
        }
    }

    CloseHandle(file);
}

void ModLog(const wchar_t* format, ...) {
    wchar_t buffer[1024] = L"";
    va_list args;
    va_start(args, format);
    _vsnwprintf(buffer, ARRAYSIZE(buffer), format, args);
    va_end(args);

    Wh_Log(L"%s", buffer);
    AppendToLogFile(buffer);
}

bool LogBudgetLeft() {
    // Several threads log at once, so the counter is taken atomically. A plain read and decrement
    // let two hosts pass the check on the last line and run the budget past zero.
    return InterlockedDecrement(&g_logBudget) >= 0;
}

int ParseDisplayIndex(const wchar_t* deviceName) {
    if (!deviceName) {
        return 0;
    }

    const wchar_t* marker = wcsstr(deviceName, L"DISPLAY");
    if (!marker) {
        return 0;
    }

    return _wtoi(marker + 7);
}

// The setting holds an option value of the form "display-N" rather than a bare number, so
// the stored text says what it means when it is read in the registry. "none" disables the mod.
int ParseDisplayTarget(const wchar_t* value) {
    if (!value) {
        return 0;
    }

    const wchar_t* marker = wcsstr(value, L"display-");
    if (!marker) {
        return 0;
    }

    return _wtoi(marker + 8);
}

const wchar_t* kTargetDisplaySettingPath = L"targetDisplay";

// Every surface that belongs to the lock experience carries one of these names:
//   LockScreen*                     explorer frames created by LockController.dll
//   LogonUI Logon Window            the sign-in page owned by LogonUI.exe
//   Windows.UI.Core.CoreWindow      the lock screen XAML surface owned by LockApp.exe
//   BioFeedbackUX XAML Host         the credential page that asks for the PIN
bool IsLockSurfaceClassName(const wchar_t* name) {
    if (!name || !*name) {
        return false;
    }

    if (wcsncmp(name, L"LockScreen", 10) == 0) {
        return true;
    }
    if (wcsncmp(name, L"LogonUI", 7) == 0) {
        return true;
    }

    if (wcsncmp(name, L"BioFeedbackUX", 13) == 0) {
        return true;
    }

    return wcscmp(name, L"Windows.UI.Core.CoreWindow") == 0;
}

// The lock screen has two curtains that cover a whole display. Windows draws the real lock picture
// into the backstop frame, but anything this process paints into that frame is repainted over, so
// the picture is not drawn there. The occlusion frame is the opposite: it is the only lock frame
// whose GDI paint stays visible (measured), and it is therefore the surface the picture is drawn
// into.
bool IsOcclusionFrameClassName(const wchar_t* name) {
    return name && wcsncmp(name, L"LockScreenInputOcclusionFrame", 29) == 0;
}

// A pointer received from a caller may be a class atom instead of a string, and it may
// be freed again before this function runs, so it is validated before dereferencing.
bool IsReadableWideString(const void* pointer) {
    if (!pointer || (uintptr_t)pointer < 0x10000) {
        return false;
    }

    MEMORY_BASIC_INFORMATION info = {};
    if (!VirtualQuery(pointer, &info, sizeof(info))) {
        return false;
    }

    return info.State == MEM_COMMIT && !(info.Protect & PAGE_NOACCESS) &&
           !(info.Protect & PAGE_GUARD);
}

bool IsReadableClassName(const void* windowClass) {
    return IsReadableWideString(windowClass) && IsLockSurfaceClassName((const wchar_t*)windowClass);
}

bool IsReadableWindowName(const void* windowName) {
    if (!IsReadableWideString(windowName)) {
        return false;
    }

    const wchar_t* name = (const wchar_t*)windowName;
    return wcsstr(name, L"Lock") || wcsstr(name, L"Backstop") || wcsstr(name, L"Logon");
}

bool IsLockScreenFrame(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    wchar_t className[128] = L"";
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return false;
    }

    return IsLockSurfaceClassName(className);
}

// Both LockController.dll and LockHostingFramework.dll force every lock surface to
// x=0,y=0,cx=SM_CXSCREEN,cy=SM_CYSCREEN from their own WM_WINDOWPOSCHANGING handler.
// Rewriting the rectangle before that handler runs is therefore always undone, so the
// original procedure runs first and the rectangle is corrected afterwards.
struct TrackedWindow {
    HWND hwnd;
    bool pulled;
    // Number of the picture this frame was last painted with, so a changed picture is drawn
    // again instead of the frame keeping the one it was first given.
    int paintedGeneration;
};

constexpr int kMaxTrackedWindows = 32;
constexpr DWORD kScanIntervalMs = 200;

// While the session is unlocked there is no lock surface to scan, so the worker only waits for a
// sign that the picture changed and keeps publishing it ahead of time. The timeout is a safety
// net for a cache that is written a moment after the setting changes.
constexpr DWORD kUnlockedPublishMs = 1000;

constexpr int kMinSurfaceWidth = 800;
constexpr int kMinSurfaceHeight = 600;

TrackedWindow g_trackedWindows[kMaxTrackedWindows] = {};
int g_trackedWindowCount = 0;
HANDLE g_stopEvent = nullptr;
HANDLE g_workerThread = nullptr;

bool PaintWallpaper(HWND hwnd);

LRESULT CALLBACK ClampProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                           DWORD_PTR dwRefData) {
    UNREFERENCED_PARAMETER(dwRefData);

    int trackedIndex = -1;
    {
        StateGuard guard;
        for (int i = 0; i < g_trackedWindowCount; i++) {
            if (g_trackedWindows[i].hwnd == hwnd) {
                trackedIndex = i;
                break;
            }
        }
    }

    // The lock host pins the window inside this message, so it has to run first. The state is not
    // held here, because this call runs arbitrary code of the host and can reach this procedure
    // again.
    LRESULT result = DefSubclassProc(hwnd, msg, wParam, lParam);

    // Both redirects stop the moment the session is no longer locked. The windows outlive the
    // lock by a few frames while DWM fades them out, and every repaint during that fade redrew
    // the picture into a surface that was already disappearing - measured as the picture flashing
    // three times on both monitors right after unlocking.
    if (!LockGeometryActive()) {
        return result;
    }

    RECT target = {};
    bool hasTarget = false;
    int paintedGeneration = 0;
    {
        StateGuard guard;
        hasTarget = g_hasTargetRect;
        target = g_targetRect;
        if (trackedIndex >= 0) {
            paintedGeneration = g_trackedWindows[trackedIndex].paintedGeneration;
        }
    }

    if (msg == WM_WINDOWPOSCHANGING && hasTarget && lParam) {
        auto* pos = reinterpret_cast<WINDOWPOS*>(lParam);
        pos->x = target.left;
        pos->y = target.top;
        pos->cx = target.right - target.left;
        pos->cy = target.bottom - target.top;
        pos->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
    }

    // The frame does not paint the picture itself, so the wallpaper is drawn again on every
    // repaint instead of only once; otherwise a resize or a redraw would leave it black.
    if (msg == WM_PAINT && trackedIndex >= 0 && paintedGeneration > 0) {
        PaintWallpaper(hwnd);
    }

    return result;
}

// Drops the entries of windows that no longer exist. Without this the list only ever grew, and once
// it was full a newly created lock surface was silently left without its clamp and without its
// picture until the process restarted.
void PruneTrackedWindows() {
    StateGuard guard;
    int write = 0;
    for (int read = 0; read < g_trackedWindowCount; read++) {
        if (!IsWindow(g_trackedWindows[read].hwnd)) {
            continue;
        }
        if (write != read) {
            g_trackedWindows[write] = g_trackedWindows[read];
        }
        write++;
    }
    g_trackedWindowCount = write;
}

int TrackWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return -1;
    }

    // The subclass is installed through WindhawkUtils instead of SetWindowLongPtrW, because this
    // runs on the worker thread while the window belongs to the thread that created it. Installing
    // it again on every scan is intentional: the lock host replaces the procedure of its own frames
    // while it rebuilds them, and calling the helper again puts the clamp back on top of whatever
    // it installed in the meantime. A repeat call for the same window is otherwise a no-op.
    for (int i = 0; i < g_trackedWindowCount; i++) {
        if (g_trackedWindows[i].hwnd != hwnd) {
            continue;
        }

        WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ClampProc, 0);
        return i;
    }

    if (g_trackedWindowCount >= kMaxTrackedWindows) {
        return -1;
    }

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(hwnd, ClampProc, 0)) {
        if (LogBudgetLeft()) {
            wchar_t className[128] = L"";
            GetClassNameW(hwnd, className, ARRAYSIZE(className));
            ModLog(L"the clamp could not be installed on %s", className);
        }
        return -1;
    }

    StateGuard guard;
    int index = g_trackedWindowCount;
    g_trackedWindows[index].hwnd = hwnd;
    g_trackedWindows[index].pulled = false;
    // -1 never matches a generation, so a freshly tracked frame is painted as soon as a
    // picture is available.
    g_trackedWindows[index].paintedGeneration = -1;
    g_trackedWindowCount++;

    if (LogBudgetLeft()) {
        wchar_t className[128] = L"";
        GetClassNameW(hwnd, className, ARRAYSIZE(className));
        ModLog(L"clamping %s, every move now lands on the target monitor", className);
    }

    return index;
}

// A frame that the host already placed at the origin keeps snapping back because its own
// procedure rewrites the position inside WM_WINDOWPOSCHANGING. Moving it once after the
// clamp is installed makes the rewrite land on the target rectangle instead. It runs once
// per window: repeating it fights the composition and leaves the surface unpainted.
void PullWindowToTarget(int index) {
    HWND hwnd = nullptr;
    RECT target = {};
    bool hasTarget = false;
    {
        StateGuard guard;
        if (index < 0 || index >= g_trackedWindowCount) {
            return;
        }
        if (g_trackedWindows[index].pulled) {
            return;
        }
        hwnd = g_trackedWindows[index].hwnd;
        target = g_targetRect;
        hasTarget = g_hasTargetRect;
    }

    if (!hwnd || !hasTarget || !IsWindow(hwnd)) {
        return;
    }

    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) {
        // Left untried, so the next scan retries instead of the window staying at the origin.
        return;
    }

    const bool alreadyPlaced = rect.left == target.left && rect.top == target.top;

    // SetWindowPos runs the window procedure, so it is called without the state held.
    const bool moved =
        alreadyPlaced ||
        SetWindowPos(hwnd, nullptr, target.left, target.top, rect.right - rect.left,
                     rect.bottom - rect.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER);

    if (!moved) {
        return;
    }

    {
        StateGuard guard;
        if (index < g_trackedWindowCount) {
            g_trackedWindows[index].pulled = true;
        }
    }

    if (!alreadyPlaced && LogBudgetLeft()) {
        wchar_t className[128] = L"";
        GetClassNameW(hwnd, className, ARRAYSIZE(className));
        ModLog(L"pulled %s from (%ld,%ld) to the target monitor", className, rect.left, rect.top);
    }
}

// The lock screen picture is NOT the desktop wallpaper: Windows keeps it in SystemData and
// the lock processes are the only ones that can read that tree. So the image itself is not
// available to the explorer host, which is the process that owns the topmost opaque lock
// frame. The file is therefore copied out from inside the process that opens it, and the
// explorer host draws that copy.
using CreateFileW_t = HANDLE(WINAPI*)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
CreateFileW_t CreateFileW_Original = nullptr;

// The published file is named after the CONTENT of the picture, never after the fetch. Two
// reasons, both measured:
//   * a name that changes on every fetch made the explorer host see a new path, bump the image
//     generation and repaint the frame, so a second lock in a row repainted over and over even
//     though the picture was identical;
//   * a name derived from the content lets the same picture be published once, ahead of time,
//     so the lock screen does not have to wait for a copy at all.
// Nothing is ever replaced either: a different picture simply produces a different name, which
// avoids the ERROR_ACCESS_DENIED that replacing a file held open by GDI+ returned.
const wchar_t* kLockImageDirectory = L"C:\\ProgramData\\Windhawk\\Engine\\ModsWritable";
const wchar_t* kLockImagePattern =
    L"C:\\ProgramData\\Windhawk\\Engine\\ModsWritable\\lock-screen-image-*.jpg";

// Marks a published picture that came from the SYSTEM cache, which is the cache the lock screen
// reads, as opposed to the per-user cache that can be years out of date.
const wchar_t* kAuthoritativeImageMarker = L"-sys-";
const wchar_t* kAuthoritativeSourceMarker = L"S-1-5-18";

// The per-user cache slot that holds the picture Windows will actually draw. Measured with a
// SYSTEM watch over SystemData: picking a new picture wrote LockScreen_B\LockScreen.jpg within
// seconds, while LockScreen_A still held a copy from 2023. The slot alternates, so the newest
// one is the current picture and the older one is history. LockScreen.jpg is the picture at its
// own size; the LockScreen___<W>_<H>_notdimmed.jpg variants only exist for pictures Windows had
// to resample, which is exactly the case that used to be missed.
const wchar_t* kCurrentImageMarker = L"-cur-";

// Marks a copy of the picture taken from the slot the protected key names as active. This is the
// only source that is provably the shown picture, so it outranks every other copy.
const wchar_t* kActiveImageMarker = L"-act-";

// A slot holds the picture Windows last chose plus a set of derivatives, and only two of those
// names carry the picture itself: the bare LockScreen.jpg, which is the choice at its own size, and
// the LockScreen___<width>_<height>_notdimmed.jpg resample. The remaining names are thumbnails
// (0108_0108, 0151_0151, 0194_0194) that are a few kilobytes and must never be chosen: measured,
// the thumbnail's timestamp was newer than the real picture's, so a plain newest-wins search picked
// a 1024x768 thumbnail and drew it stretched over the whole panel.
bool IsSlotPictureFileName(const wchar_t* fileName) {
    if (!fileName) {
        return false;
    }
    if (_wcsicmp(fileName, L"LockScreen.jpg") == 0) {
        return true;
    }
    const size_t length = wcslen(fileName);
    const size_t suffixLength = wcslen(L"_notdimmed.jpg");
    if (length < suffixLength) {
        return false;
    }
    if (_wcsicmp(fileName + length - suffixLength, L"_notdimmed.jpg") != 0) {
        return false;
    }
    return wcsncmp(fileName, L"LockScreen___", 13) == 0;
}

// Reads the width and height out of a LockScreen___<width>_<height>_notdimmed.jpg name, returning
// false for the bare LockScreen.jpg whose name carries no size.
//
// The derivatives in a slot are named after the size they were made for, which is the only
// reliable way to tell them apart: their timestamps do not follow the picture they belong to
// (measured: a 1024x768 derivative from 2024 sits next to the correct 2560x1440 one from 2023).
bool ParseSlotPictureSize(const wchar_t* fileName, long* width, long* height) {
    if (!fileName || !width || !height) {
        return false;
    }
    if (wcsncmp(fileName, L"LockScreen___", 13) != 0) {
        return false;
    }

    const wchar_t* cursor = fileName + 13;
    wchar_t* end = nullptr;
    const long parsedWidth = wcstol(cursor, &end, 10);
    if (end == cursor || *end != L'_') {
        return false;
    }

    cursor = end + 1;
    const long parsedHeight = wcstol(cursor, &end, 10);
    if (end == cursor || *end != L'_' || parsedWidth <= 0 || parsedHeight <= 0) {
        return false;
    }

    *width = parsedWidth;
    *height = parsedHeight;
    return true;
}

// Picks the picture file inside one slot directory, returning the full path in picturePath.
//
// The newest timestamp inside a slot is the WRONG answer. Measured in the live slot A:
// LockScreen___1024_0768_notdimmed.jpg carries a 2024 timestamp while the correct
// LockScreen___2560_1440_notdimmed.jpg is from 2023, so choosing the newest file drew a 1024x768
// picture upscaled onto a 2560x1440 panel. The derivatives are named after the size they were made
// for, so the one whose name matches the panel wins; the bare LockScreen.jpg carries no size but is
// always the picked picture at its own size, which is the best remaining choice when Windows never
// had to resample it.
bool SelectSlotPicture(const wchar_t* slotPath, wchar_t* picturePath, int picturePathLength) {
    if (!slotPath || !picturePath || picturePathLength < 2) {
        return false;
    }

    long panelWidth = 2560;
    long panelHeight = 1440;
    if (g_hasTargetRect) {
        panelWidth = g_targetRect.right - g_targetRect.left;
        panelHeight = g_targetRect.bottom - g_targetRect.top;
    }

    wchar_t picturePattern[MAX_PATH] = L"";
    _snwprintf(picturePattern, ARRAYSIZE(picturePattern), L"%s\\*.jpg", slotPath);

    WIN32_FIND_DATAW pictureData = {};
    HANDLE pictureFind = FindFirstFileW(picturePattern, &pictureData);
    if (pictureFind == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool found = false;
    long long bestScore = 0;
    FILETIME bestWriteTime = {};
    do {
        if (pictureData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        if (!IsSlotPictureFileName(pictureData.cFileName) || pictureData.nFileSizeLow == 0) {
            continue;
        }

        long candidateWidth = 0;
        long candidateHeight = 0;
        long long score = 0;
        if (ParseSlotPictureSize(pictureData.cFileName, &candidateWidth, &candidateHeight)) {
            const long long area = (long long)candidateWidth * candidateHeight;
            if (candidateWidth == panelWidth && candidateHeight == panelHeight) {
                score = (3LL << 40) + area;
            } else {
                score = (1LL << 40) + area;
            }
        } else {
            score = 2LL << 40;
        }

        if (found && (score < bestScore ||
                      (score == bestScore &&
                       CompareFileTime(&pictureData.ftLastWriteTime, &bestWriteTime) <= 0))) {
            continue;
        }
        bestScore = score;
        bestWriteTime = pictureData.ftLastWriteTime;
        _snwprintf(picturePath, picturePathLength, L"%s\\%s", slotPath, pictureData.cFileName);
        found = true;
    } while (FindNextFileW(pictureFind, &pictureData));
    FindClose(pictureFind);

    return found;
}

bool IsCurrentCachePicture(const wchar_t* path) {
    if (!path || wcsstr(path, L"\\SystemData\\") == nullptr ||
        wcsstr(path, L"\\ReadOnly\\LockScreen_") == nullptr ||
        wcsstr(path, kAuthoritativeSourceMarker) != nullptr) {
        return false;
    }

    if (!IsSlotPictureFileName(wcsrchr(path, L'\\') ? wcsrchr(path, L'\\') + 1 : path)) {
        return false;
    }

    // The picture has to sit directly inside a slot, so the directory that holds it must be named
    // LockScreen_<slot>. Anything nested deeper is not a slot picture.
    const wchar_t* fileSeparator = wcsrchr(path, L'\\');
    if (!fileSeparator) {
        return false;
    }
    const wchar_t* directoryStart = fileSeparator;
    while (directoryStart > path && *(directoryStart - 1) != L'\\') {
        directoryStart--;
    }
    const size_t directoryLength = static_cast<size_t>(fileSeparator - directoryStart);
    return directoryLength >= 11 && wcsncmp(directoryStart, L"LockScreen_", 11) == 0;
}

// Defined further down, next to the rest of the publishing code. The default argument is spelled
// here as well, because a declaration without one makes the single-argument calls below invalid.
bool CopyLockScreenImage(const wchar_t* sourcePath, bool* created = nullptr);

wchar_t g_wallpaperPath[MAX_PATH] = L"";
Gdiplus::Image* g_lockScreenImage = nullptr;
ULONG_PTR g_gdiplusToken = 0;
bool g_gdiplusStarted = false;

// Path of the picture published most recently, so the loader does not have to search the
// directory for it.
wchar_t g_publishedPath[MAX_PATH] = L"";

// Bumped every time a different picture is loaded, so a frame painted with an older picture is
// redrawn instead of keeping it.
int g_imageGeneration = 0;

// The slot letter the protected key last named as active, so a change of slot is logged once
// instead of on every wake.
wchar_t g_activeSlotLetter[2] = L"";

// True when the path belongs to the slot the protected key names as active. That copy is the only
// one that is provably the picture Windows draws, so it is what the loader must prefer. Both trees
// are accepted, because the active slot is not always the per-user one: measured here the live
// picture sat in the SYSTEM tree's slot Y while the per-user tree held only slots A and B.
bool IsActiveCachePicture(const wchar_t* path) {
    if (!path || g_activeSlotLetter[0] == L'\0' || !IsSlotPictureFileName(wcsrchr(path, L'\\')
                                                                            ? wcsrchr(path, L'\\') + 1
                                                                            : path)) {
        return false;
    }
    wchar_t slotSegment[32] = L"";
    _snwprintf(slotSegment, ARRAYSIZE(slotSegment), L"\\LockScreen_%s\\", g_activeSlotLetter);
    return wcsstr(path, slotSegment) != nullptr;
}

// True when the first bytes look like a picture this mod can hand to GDI+. The extension cannot be
// trusted: measured, Windows stored a PNG wallpaper in the cache under a name ending .jpg, so a
// JPEG-only test rejected every freshly picked picture while the inbox (JPEG) entries kept working,
// which looked like "history applies but a clean wallpaper does not". GDI+ sniffs the content, so a
// PNG kept under a .jpg name still decodes; only a file that is not an image at all is refused.
bool HasImageHeader(const char* data, DWORD size) {
    if (size < 4) {
        return false;
    }

    const unsigned char* bytes = (const unsigned char*)data;

    // JPEG.
    if (bytes[0] == 0xFF && bytes[1] == 0xD8 && bytes[2] == 0xFF) {
        return true;
    }

    // PNG.
    if (bytes[0] == 0x89 && bytes[1] == 0x50 && bytes[2] == 0x4E && bytes[3] == 0x47) {
        return true;
    }

    // BMP.
    if (bytes[0] == 0x42 && bytes[1] == 0x4D) {
        return true;
    }

    // GIF.
    if (bytes[0] == 0x47 && bytes[1] == 0x49 && bytes[2] == 0x46 && bytes[3] == 0x38) {
        return true;
    }

    // WebP is a RIFF container whose payload type is at offset 8.
    if (size >= 12 && bytes[0] == 0x52 && bytes[1] == 0x49 && bytes[2] == 0x46 && bytes[3] == 0x46 &&
        bytes[8] == 0x57 && bytes[9] == 0x45 && bytes[10] == 0x42 && bytes[11] == 0x50) {
        return true;
    }

    return false;
}

// Copies one file into another with plain Win32 handles. The destination is always replaced,
// so callers pass a path that is not being read by anyone.
bool CopyFileBytes(const wchar_t* sourcePath, const wchar_t* destinationPath) {
    if (!sourcePath || !destinationPath || !CreateFileW_Original) {
        return false;
    }

    HANDLE source = CreateFileW_Original(sourcePath, GENERIC_READ,
                                         FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                         nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (source == INVALID_HANDLE_VALUE) {
        return false;
    }

    HANDLE destination = CreateFileW_Original(destinationPath, GENERIC_WRITE, FILE_SHARE_READ,
                                              nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                                              nullptr);
    if (destination == INVALID_HANDLE_VALUE) {
        CloseHandle(source);
        return false;
    }

    char buffer[65536];
    bool ok = true;
    DWORD total = 0;
    bool checkedHeader = false;
    for (;;) {
        DWORD read = 0;
        if (!ReadFile(source, buffer, sizeof(buffer), &read, nullptr)) {
            ok = false;
            break;
        }
        if (read == 0) {
            break;
        }

        // A picture that is still being written reports a zero length and then grows, so the copy
        // can catch it mid-write and produce an empty or truncated file. Measured: one lock cycle
        // published "0 bytes" and the frame went black. A known picture header is enough to tell a
        // finished picture from a file that had nothing in it yet.
        if (!checkedHeader) {
            checkedHeader = true;
            if (!HasImageHeader(buffer, read)) {
                ok = false;
                break;
            }
        }

        DWORD written = 0;
        if (!WriteFile(destination, buffer, read, &written, nullptr) || written != read) {
            ok = false;
            break;
        }
        total += read;
    }

    CloseHandle(destination);
    CloseHandle(source);

    if (ok && total == 0) {
        ok = false;
    }

    if (!ok) {
        DeleteFileW(destinationPath);
    }
    return ok;
}

// FNV-1a over the file contents, which is all that is needed to give a picture a stable name.
// A cryptographic digest would be no better here: the name only separates one picture from
// another, and nothing trusts it.
bool HashFileContents(const wchar_t* path, unsigned long long* hash, DWORD* size) {
    if (!path || !hash || !CreateFileW_Original) {
        return false;
    }

    HANDLE file = CreateFileW_Original(path, GENERIC_READ,
                                        FILE_SHARE_READ | FILE_SHARE_WRITE |
                                            FILE_SHARE_DELETE,
                                        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }

    unsigned long long value = 1469598103934665603ULL;
    DWORD total = 0;
    char buffer[65536];
    for (;;) {
        DWORD read = 0;
        if (!ReadFile(file, buffer, sizeof(buffer), &read, nullptr)) {
            CloseHandle(file);
            return false;
        }
        if (read == 0) {
            break;
        }
        for (DWORD i = 0; i < read; i++) {
            value ^= (unsigned char)buffer[i];
            value *= 1099511628211ULL;
        }
        total += read;
    }

    CloseHandle(file);
    *hash = value;
    *size = total;
    return true;
}

// Reads the picture the lock process just opened and publishes it next to the mod, where the
// explorer host can pick it up. The published name is derived from the picture's content, so
// publishing the same picture twice is a no-op: the existing file is kept, no directory change
// is raised and nothing is repainted.
// True when a picture from the SYSTEM cache has already been published.
//
// The two caches are not two copies of the same thing: the SYSTEM one is what the logon UI opens,
// and the per-user one can be years out of date. Measured on this machine, a lock cycle sometimes
// opened the stale per-user copy first and the SYSTEM copy a moment later, so the frame was drawn
// with the old picture and corrected only on the next scan. Once an authoritative picture exists,
// the per-user copy is therefore ignored entirely instead of being published and then replaced.
bool HasPublishedImageWithMarker(const wchar_t* marker) {
    WIN32_FIND_DATAW findData = {};
    HANDLE find = FindFirstFileW(kLockImagePattern, &findData);
    if (find == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool found = false;
    do {
        if (wcsstr(findData.cFileName, marker)) {
            found = true;
            break;
        }
    } while (FindNextFileW(find, &findData));
    FindClose(find);
    return found;
}

bool HasAuthoritativeImage() {
    return HasPublishedImageWithMarker(kAuthoritativeImageMarker);
}

// Builds the SystemData tree of the account that is running, the one Windows writes the picture
// into. The SystemData root cannot be listed, but the per-user subtree can, so the SID has to be
// spelled out explicitly instead of using a wildcard from the top.
bool BuildCurrentCacheRoot(wchar_t* path, int pathLength) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return false;
    }

    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    if (size == 0) {
        CloseHandle(token);
        return false;
    }

    TOKEN_USER* user = (TOKEN_USER*)HeapAlloc(GetProcessHeap(), 0, size);
    if (!user) {
        CloseHandle(token);
        return false;
    }

    bool ok = false;
    if (GetTokenInformation(token, TokenUser, user, size, &size)) {
        LPWSTR sidString = nullptr;
        if (ConvertSidToStringSidW(user->User.Sid, &sidString)) {
            _snwprintf(path, pathLength,
                       L"C:\\ProgramData\\Microsoft\\Windows\\SystemData\\%s\\ReadOnly", sidString);
            LocalFree(sidString);
            ok = true;
        }
    }

    HeapFree(GetProcessHeap(), 0, user);
    CloseHandle(token);
    return ok;
}

// Reads the letter of the cache slot Windows is showing right now.
//
// Measured: picking another picture in Settings > Personalisation > Lock screen did not touch any
// cache file at all; the only thing that changed was the default value of this key, from XYZABW to
// YXZABW. With the mod disabled Windows then showed the picture in slot Y, and before the change it
// showed the one in slot X. So the first letter names the active slot and the remaining letters are
// the rotation order. Reading this instead of file timestamps is what makes a change apply on the
// first lock: the timestamps are the time the picture was WRITTEN, which for a picture already in
// the rotation is years ago and says nothing about which slot is live.
// Reads the first letter of the slot order recorded for an account, or zero when the account has no
// such record. The value is the whole answer: its first letter names the slot holding the picture
// that is on the lock screen right now.
wchar_t ReadSlotOrderForAccount(const wchar_t* accountSid) {
    wchar_t keyPath[MAX_PATH] = L"";
    _snwprintf(keyPath, ARRAYSIZE(keyPath),
               L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\SystemProtectedUserData\\%s\\"
               L"AnyoneRead\\LockScreen",
               accountSid);

    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
        return L'\0';
    }

    wchar_t order[64] = L"";
    DWORD orderSize = sizeof(order) - sizeof(wchar_t);
    DWORD valueType = 0;
    const LSTATUS status =
        RegQueryValueExW(key, nullptr, nullptr, &valueType, (LPBYTE)order, &orderSize);
    RegCloseKey(key);

    if (status != ERROR_SUCCESS || (valueType != REG_SZ && valueType != REG_EXPAND_SZ) ||
        orderSize < sizeof(wchar_t) || order[0] < L'A' || order[0] > L'Z') {
        return L'\0';
    }

    return order[0];
}

bool ReadActiveLockSlot(wchar_t* slotLetter, int slotLetterLength) {
    if (slotLetterLength < 2) {
        return false;
    }

    // The slot order is recorded per ACCOUNT, so the running SID is only right in a host that runs
    // as that account. Measured: LogonUI runs as SYSTEM, whose own SID has no such record, while the
    // record and the live picture both belong to the signed-in user; the SYSTEM tree holding the
    // picture is the mirror image of that problem, since only a SYSTEM host can read it. The record
    // is therefore looked up under the running SID first and under every recorded account second.
    wchar_t letter = L'\0';

    wchar_t cacheRoot[MAX_PATH] = L"";
    if (BuildCurrentCacheRoot(cacheRoot, ARRAYSIZE(cacheRoot))) {
        const wchar_t* sid = wcsstr(cacheRoot, L"SystemData\\");
        if (sid) {
            sid += wcslen(L"SystemData\\");
            wchar_t runningSid[128] = L"";
            const size_t sidLength = wcslen(sid) - wcslen(L"\\ReadOnly");
            if (sidLength < ARRAYSIZE(runningSid)) {
                wcsncpy_s(runningSid, ARRAYSIZE(runningSid), sid, sidLength);
                letter = ReadSlotOrderForAccount(runningSid);
            }
        }
    }

    if (letter == L'\0') {
        HKEY accounts = nullptr;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE,
                          L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\SystemProtectedUserData",
                          0, KEY_ENUMERATE_SUB_KEYS, &accounts) == ERROR_SUCCESS) {
            for (DWORD index = 0; letter == L'\0'; index++) {
                wchar_t accountSid[128] = L"";
                DWORD accountSidLength = ARRAYSIZE(accountSid);
                if (RegEnumKeyExW(accounts, index, accountSid, &accountSidLength, nullptr, nullptr,
                                  nullptr, nullptr) != ERROR_SUCCESS) {
                    break;
                }
                letter = ReadSlotOrderForAccount(accountSid);
            }
            RegCloseKey(accounts);
        }
    }

    if (letter == L'\0') {
        return false;
    }

    slotLetter[0] = letter;
    slotLetter[1] = L'\0';
    return true;
}

// Publishes the picture from the slot the protected key names as active.
//
// This is the authoritative answer to "which picture is on the lock screen", so it runs before any
// timestamp-based search and its copy outranks everything else in FindNewestLockImage.
bool PublishActiveLockPicture(const wchar_t* tag) {
    if (!CreateFileW_Original) {
        return false;
    }

    wchar_t slotLetter[2] = L"";
    if (!ReadActiveLockSlot(slotLetter, ARRAYSIZE(slotLetter))) {
        return false;
    }

    wchar_t cacheRoot[MAX_PATH] = L"";
    if (!BuildCurrentCacheRoot(cacheRoot, ARRAYSIZE(cacheRoot))) {
        return false;
    }

    // The active slot is looked for in the per-user tree first and in the SYSTEM tree second.
    // Measured here: the live picture sat in the SYSTEM tree's slot Y while the per-user tree held
    // only slots A and B, so trusting the per-user tree alone would have missed the shown picture.
    static const wchar_t* kRootTemplates[] = {
        L"%s\\LockScreen_%s",
        L"C:\\ProgramData\\Microsoft\\Windows\\SystemData\\S-1-5-18\\ReadOnly\\LockScreen_%s",
    };

    // The slot holds the picture under several names and the newest timestamp is the WRONG answer.
    // Measured in the live slot A: LockScreen___1024_0768_notdimmed.jpg carries a 2024 timestamp
    // while the correct LockScreen___2560_1440_notdimmed.jpg is from 2023, so picking the newest
    // file drew a 1024x768 picture upscaled onto a 2560x1440 panel. SelectSlotPicture compares the
    // size in the file name against the panel instead.
    bool found = false;
    wchar_t newestPath[MAX_PATH] = L"";
    for (int rootIndex = 0; rootIndex < static_cast<int>(ARRAYSIZE(kRootTemplates)); rootIndex++) {
        wchar_t slotPath[MAX_PATH] = L"";
        if (rootIndex == 0) {
            _snwprintf(slotPath, ARRAYSIZE(slotPath), kRootTemplates[0], cacheRoot, slotLetter);
        } else {
            _snwprintf(slotPath, ARRAYSIZE(slotPath), kRootTemplates[1], slotLetter);
        }

        wchar_t candidatePath[MAX_PATH] = L"";
        if (SelectSlotPicture(slotPath, candidatePath, ARRAYSIZE(candidatePath))) {
            newestPath[0] = L'\0';
            wcsncpy_s(newestPath, ARRAYSIZE(newestPath), candidatePath, _TRUNCATE);
            found = true;
            break;
        }
    }

    if (!found) {
        // The active slot was named but its picture could not be read from here. Measured: the live
        // slot was Y, which lives in the SYSTEM tree, so only a SYSTEM host can publish it and the
        // non-SYSTEM hosts have to wait for one.
        static bool reportedMissing = false;
        if (!reportedMissing && LogBudgetLeft()) {
            reportedMissing = true;
            ModLog(L"%s: the active slot %s cannot be read from this host", tag, slotLetter);
        }
        return false;
    }

    const bool slotChanged =
        g_activeSlotLetter[0] == L'\0' || _wcsicmp(g_activeSlotLetter, slotLetter) != 0;
    wcsncpy_s(g_activeSlotLetter, ARRAYSIZE(g_activeSlotLetter), slotLetter, _TRUNCATE);

    bool created = false;
    const bool published = CopyLockScreenImage(newestPath, &created);

    if (slotChanged && LogBudgetLeft()) {
        ModLog(L"%s: the active lock screen slot is %s, holding %s", tag, slotLetter, newestPath);
    } else if (published && created && LogBudgetLeft()) {
        ModLog(L"%s: the active lock screen picture is %s", tag, newestPath);
    }
    return published;
}
//
// Measured with a SYSTEM watch over the SystemData tree: picking a new picture wrote
// LockScreen_B\LockScreen.jpg seconds later while LockScreen_A still held a copy from 2023, and the
// slot that gets written alternates between A and B. So the newest slot is the current picture.
// The published variant is LockScreen.jpg, the picture at its own size; the sized
// LockScreen___<W>_<H>_notdimmed.jpg files only exist for pictures Windows had to resample, which
// is exactly why a picture that already matched the panel was never picked up before.
bool PublishCurrentLockPicture(const wchar_t* tag) {
    if (!CreateFileW_Original) {
        return false;
    }

    // The active-slot copy outranks this one, so publishing a lower-ranked copy only to have the
    // loader delete it again made the same picture be copied over and over (measured: the same
    // 85694 byte slot-A picture copied four times). The active slot is published first on every
    // scan, so this fallback is only for the hosts that cannot read that slot at all.
    if (HasPublishedImageWithMarker(kActiveImageMarker)) {
        return true;
    }

    wchar_t cacheRoot[MAX_PATH] = L"";
    if (!BuildCurrentCacheRoot(cacheRoot, ARRAYSIZE(cacheRoot))) {
        return false;
    }

    // The slots have to be enumerated first and the picture looked up inside each one, because
    // FindFirstFileW rejects a pattern with a wildcard in the middle of the path (error 123).
    wchar_t slotPattern[MAX_PATH] = L"";
    _snwprintf(slotPattern, ARRAYSIZE(slotPattern), L"%s\\LockScreen_*", cacheRoot);
    WIN32_FIND_DATAW slotData = {};
    HANDLE slotFind = FindFirstFileW(slotPattern, &slotData);
    if (slotFind == INVALID_HANDLE_VALUE) {
        // Logged once per process: this runs on every scan and a host that cannot read the cache
        // fails every single time, which spent the whole log budget on the same sentence
        // (measured: 108 identical lines).
        static bool reportedUnreadable = false;
        if (!reportedUnreadable && LogBudgetLeft()) {
            reportedUnreadable = true;
            ModLog(L"%s: the picture cache is not readable, error=%u", tag, GetLastError());
        }
        return false;
    }

    bool found = false;
    FILETIME newest = {};
    wchar_t newestPath[MAX_PATH] = L"";
    do {
        if (!(slotData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;
        }

        // Both picture names inside the slot are candidates, and the one to take is the one whose
        // size matches the panel rather than the newest file: measured here, LockScreen.jpg held the
        // picture from 19:50 while _notdimmed beside it held the one from 20:04, and slot A holds a
        // 2024-stamped 1024x768 derivative next to the correct 2560x1440 one from 2023.
        wchar_t slotPath[MAX_PATH] = L"";
        _snwprintf(slotPath, ARRAYSIZE(slotPath), L"%s\\%s", cacheRoot, slotData.cFileName);

        wchar_t candidatePath[MAX_PATH] = L"";
        if (!SelectSlotPicture(slotPath, candidatePath, ARRAYSIZE(candidatePath))) {
            continue;
        }

        WIN32_FILE_ATTRIBUTE_DATA candidateData = {};
        if (!GetFileAttributesExW(candidatePath, GetFileExInfoStandard, &candidateData)) {
            continue;
        }
        if (!found || CompareFileTime(&candidateData.ftLastWriteTime, &newest) > 0) {
            newest = candidateData.ftLastWriteTime;
            wcsncpy_s(newestPath, ARRAYSIZE(newestPath), candidatePath, _TRUNCATE);
            found = true;
        }
    } while (FindNextFileW(slotFind, &slotData));
    FindClose(slotFind);

    if (!found) {
        return false;
    }

    bool created = false;
    const bool published = CopyLockScreenImage(newestPath, &created);

    // Only a picture that was actually copied is worth a line: this runs on every unlocked wake,
    // so logging the path unconditionally filled the log with the same sentence once a second.
    if (published && created && LogBudgetLeft()) {
        ModLog(L"%s: the current lock screen picture is %s", tag, newestPath);
    }
    return published;
}

bool CopyLockScreenImage(const wchar_t* sourcePath, bool* created) {
    if (created) {
        *created = false;
    }
    if (!sourcePath || !CreateFileW_Original) {
        return false;
    }

    // A stale per-user picture must never displace the authoritative one that is already drawn.
    // The current cache slot is exempt: it is written by Windows on every change, so it is never
    // stale and it always outranks whatever a lock cycle happened to open.
    const bool authoritative = wcsstr(sourcePath, kAuthoritativeSourceMarker) != nullptr;
    const bool current = IsCurrentCachePicture(sourcePath);
    const bool active = IsActiveCachePicture(sourcePath);
    if (!authoritative && !current && HasAuthoritativeImage()) {
        return true;
    }

    unsigned long long hash = 0;
    DWORD size = 0;
    if (!HashFileContents(sourcePath, &hash, &size)) {
        if (LogBudgetLeft()) {
            ModLog(L"could not read the lock screen picture %s, error=%u", sourcePath,
                   GetLastError());
        }
        return false;
    }

    // The source is part of the name so the loader can rank the copies without comparing their
    // contents: the current slot wins over a SYSTEM cache entry, which in turn wins over the
    // per-user copy that can be years out of date.
    const wchar_t* sourceMarker = active ? kActiveImageMarker
                                         : (current ? kCurrentImageMarker
                                                    : (authoritative ? kAuthoritativeImageMarker
                                                                    : L""));

    wchar_t publishedPath[MAX_PATH] = L"";
    _snwprintf(publishedPath, ARRAYSIZE(publishedPath), L"%s\\lock-screen-image-%s%016llx.jpg",
               kLockImageDirectory, sourceMarker, hash);

    // The same picture has already been published, so the file is left alone. This is the case
    // that used to cause the repeated repaint: every fetch produced a new path, the loader saw a
    // different name, bumped the generation and forced the frame to be redrawn.
    if (GetFileAttributesW(publishedPath) != INVALID_FILE_ATTRIBUTES) {
        wcsncpy_s(g_publishedPath, ARRAYSIZE(g_publishedPath), publishedPath, _TRUNCATE);
        return true;
    }

    if (!CopyFileBytes(sourcePath, publishedPath)) {
        // A cache file is written in one go, so a copy that lands mid-write is rejected and the
        // next scan picks the finished file up. Measured: the retry succeeded 0 ms later with the
        // same name, so a missing Win32 error here means "not ready yet" and not a defect.
        const DWORD copyError = GetLastError();
        if (LogBudgetLeft()) {
            if (copyError) {
                ModLog(L"could not publish the lock screen picture, error=%u", copyError);
            } else {
                ModLog(L"the lock screen picture was still being written, the next scan retries");
            }
        }
        return false;
    }

    wcsncpy_s(g_publishedPath, ARRAYSIZE(g_publishedPath), publishedPath, _TRUNCATE);
    if (created) {
        *created = true;
    }

    if (LogBudgetLeft()) {
        ModLog(L"copied the lock screen picture from %s, %u bytes", sourcePath, size);
    }
    return true;
}


// Publishes the newest picture from the SYSTEM cache, read from inside a lock process.
//
// Windows keeps several SYSTEM slots and opens a different one per lock cycle: measured, one cycle
// opened LockScreen_X and the next opened the stale per-user LockScreen_A while the fresh picture
// sat unread in LockScreen_Y, so relying on whichever file the UI happens to open makes the drawn
// picture lag one cycle behind. LogonUI runs as SYSTEM, so from inside it the whole SYSTEM tree is
// readable and the newest picture can be published regardless of the UI's choice. The per-user
// cache is never consulted here; it can be years out of date.
bool PublishAuthoritativeLockPicture() {
    if (!CreateFileW_Original) {
        return false;
    }

    wchar_t systemRoot[MAX_PATH] = L"C:\\ProgramData\\Microsoft\\Windows\\SystemData\\S-1-5-18";
    if (GetFileAttributesW(systemRoot) == INVALID_FILE_ATTRIBUTES) {
        return false;
    }

    wchar_t pattern[MAX_PATH] = L"";
    _snwprintf(pattern, ARRAYSIZE(pattern),
               L"%s\\ReadOnly\\LockScreen_*\\LockScreen___*_notdimmed.jpg", systemRoot);

    WIN32_FIND_DATAW findData = {};
    HANDLE find = FindFirstFileW(pattern, &findData);
    if (find == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool found = false;
    FILETIME newest = {};
    wchar_t candidate[MAX_PATH] = L"";
    do {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        if (findData.nFileSizeLow == 0) {
            continue;
        }
        if (!found || CompareFileTime(&findData.ftLastWriteTime, &newest) > 0) {
            newest = findData.ftLastWriteTime;
            wcsncpy_s(candidate, ARRAYSIZE(candidate), findData.cFileName, _TRUNCATE);
            found = true;
        }
    } while (FindNextFileW(find, &findData));
    FindClose(find);

    if (!found) {
        return false;
    }

    // FindFirstFileW returns only the name, so the directory is recovered from the search itself:
    // the slots are enumerated once more to build a full path for the winner.
    wchar_t slotPattern[MAX_PATH] = L"";
    _snwprintf(slotPattern, ARRAYSIZE(slotPattern), L"%s\\ReadOnly\\LockScreen_*", systemRoot);
    HANDLE slotFind = FindFirstFileW(slotPattern, &findData);
    if (slotFind == INVALID_HANDLE_VALUE) {
        return false;
    }
    bool published = false;
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            continue;
        }
        wchar_t fullPath[MAX_PATH] = L"";
        _snwprintf(fullPath, ARRAYSIZE(fullPath), L"%s\\ReadOnly\\%s\\%s", systemRoot,
                   findData.cFileName, candidate);
        if (GetFileAttributesW(fullPath) != INVALID_FILE_ATTRIBUTES) {
            published = CopyLockScreenImage(fullPath);
            break;
        }
    } while (FindNextFileW(slotFind, &findData));
    FindClose(slotFind);

    return published;
}

// Windows keeps two caches and both are written on every lock, so neither timestamp nor freshness
// can say which one holds the picture the user picked. The source is therefore encoded in the
// published file name and ranked instead.
bool FindNewestLockImage(wchar_t* newestPath, int newestPathLength, FILETIME* newestWriteTime) {
    WIN32_FIND_DATAW findData = {};
    HANDLE find = FindFirstFileW(kLockImagePattern, &findData);
    if (find == INVALID_HANDLE_VALUE) {
        return false;
    }

    bool found = false;
    int foundRank = 0;
    FILETIME newest = {};
    wchar_t candidate[MAX_PATH] = L"";
    do {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }

        // The picture the protected key names as active is the one Windows draws, so it outranks
        // everything, then the newest cache slot, then the SYSTEM cache, then the per-user copy
        // that can be years out of date.
        int rank = 1;
        if (wcsstr(findData.cFileName, kAuthoritativeImageMarker) != nullptr) {
            rank = 2;
        }
        if (wcsstr(findData.cFileName, kCurrentImageMarker) != nullptr) {
            rank = 3;
        }
        if (wcsstr(findData.cFileName, kActiveImageMarker) != nullptr) {
            rank = 4;
        }

        if (found && rank < foundRank) {
            continue;
        }
        if (found && rank == foundRank &&
            CompareFileTime(&findData.ftLastWriteTime, &newest) <= 0) {
            continue;
        }

        wchar_t fullPath[MAX_PATH] = L"";
        _snwprintf(fullPath, ARRAYSIZE(fullPath), L"%s\\%s", kLockImageDirectory,
                   findData.cFileName);
        newest = findData.ftLastWriteTime;
        foundRank = rank;
        wcsncpy_s(candidate, ARRAYSIZE(candidate), fullPath, _TRUNCATE);
        found = true;
    } while (FindNextFileW(find, &findData));
    FindClose(find);

    if (!found) {
        return false;
    }

    wcsncpy_s(newestPath, newestPathLength, candidate, _TRUNCATE);
    *newestWriteTime = newest;
    return true;
}

// Removes every published picture except the one being drawn. Each lock cycle publishes a file
// of its own, so without this the directory would grow by one picture per lock.
void DeleteOtherLockImages(const wchar_t* keepPath) {
    WIN32_FIND_DATAW findData = {};
    HANDLE find = FindFirstFileW(kLockImagePattern, &findData);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            continue;
        }
        wchar_t fullPath[MAX_PATH] = L"";
        _snwprintf(fullPath, ARRAYSIZE(fullPath), L"%s\\%s", kLockImageDirectory,
                   findData.cFileName);
        if (wcscmp(fullPath, keepPath) != 0) {
            DeleteFileW(fullPath);
        }
    } while (FindNextFileW(find, &findData));
    FindClose(find);
}

bool LoadWallpaperImage() {
    // Nested guards are safe: a Windows critical section is recursive for its own thread, so the
    // painter can hold the state while this runs, and the scan can call it directly.
    StateGuard guard;

    // The picture is normally published ahead of time, so this path only has to load one file.
    // The directory search is the fallback for a host that started after the picture was
    // published and therefore never learned its name.
    if (!g_gdiplusStarted) {
        Gdiplus::GdiplusStartupInput input;
        if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr) != Gdiplus::Ok) {
            if (LogBudgetLeft()) {
                ModLog(L"GdiplusStartup failed");
            }
            return false;
        }
        g_gdiplusStarted = true;
    }

    // The picture is published by whichever lock process opens it, so a host that draws cannot
    // trust a path it remembered: the file it published itself may be an older picture than the
    // one another process published afterwards. The directory is therefore always searched and
    // the remembered path is only a fallback for a directory that cannot be listed.
    wchar_t loadedPath[MAX_PATH] = L"";
    FILETIME newestWriteTime = {};
    if (!FindNewestLockImage(loadedPath, ARRAYSIZE(loadedPath), &newestWriteTime)) {
        if (!g_publishedPath[0]) {
            return false;
        }
        wcsncpy_s(loadedPath, ARRAYSIZE(loadedPath), g_publishedPath, _TRUNCATE);
    }

    const bool alreadyLoaded = g_lockScreenImage != nullptr;
    if (alreadyLoaded && wcscmp(loadedPath, g_wallpaperPath) == 0) {
        return true;
    }

    // Releasing the previous image drops its read handle, which lets the older published file
    // be deleted below.
    delete g_lockScreenImage;
    g_lockScreenImage = nullptr;

    g_imageGeneration++;
    wcsncpy_s(g_wallpaperPath, ARRAYSIZE(g_wallpaperPath), loadedPath, _TRUNCATE);
    g_lockScreenImage = Gdiplus::Image::FromFile(loadedPath);
    if (!g_lockScreenImage || g_lockScreenImage->GetLastStatus() != Gdiplus::Ok) {
        if (LogBudgetLeft()) {
            ModLog(L"could not load the lock screen picture '%s'", loadedPath);
        }
        delete g_lockScreenImage;
        g_lockScreenImage = nullptr;
        g_wallpaperPath[0] = L'\0';
        g_imageGeneration--;
        return false;
    }

    DeleteOtherLockImages(loadedPath);

    if (LogBudgetLeft()) {
        ModLog(L"%s the lock screen picture '%s', %ux%u",
               alreadyLoaded ? L"reloaded" : L"loaded", loadedPath, g_lockScreenImage->GetWidth(),
               g_lockScreenImage->GetHeight());
    }
    return true;
}

// Drawn into the topmost opaque lock frame. The style is Fill, which is what Windows itself
// uses when WallpaperStyle is 10, so the picture is scaled to fill and cropped instead of
// being stretched or tiled.
bool PaintWallpaper(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) {
        return false;
    }

    // The picture and the drawing are kept together under the state, because the other thread can
    // reload or release the image; deleting it in the middle of DrawImage is the one crash this mod
    // could cause. LoadWallpaperImage takes the same lock recursively, which is fine.
    StateGuard guard;

    if (!LoadWallpaperImage()) {
        return false;
    }

    RECT clientRect = {};
    if (!GetClientRect(hwnd, &clientRect)) {
        return false;
    }

    const int width = clientRect.right - clientRect.left;
    const int height = clientRect.bottom - clientRect.top;
    if (width <= 0 || height <= 0) {
        return false;
    }

    HDC dc = GetDC(hwnd);
    if (!dc) {
        return false;
    }

    bool drawn = false;
    {
        Gdiplus::Graphics graphics(dc);
        graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        graphics.SetCompositingMode(Gdiplus::CompositingModeSourceCopy);

        const UINT imageWidth = g_lockScreenImage->GetWidth();
        const UINT imageHeight = g_lockScreenImage->GetHeight();
        if (imageWidth > 0 && imageHeight > 0) {
            // Fill semantics: scale up to the larger ratio, then centre the overflow.
            const double scaleX = static_cast<double>(width) / imageWidth;
            const double scaleY = static_cast<double>(height) / imageHeight;
            const double scale = scaleX > scaleY ? scaleX : scaleY;
            const double drawnWidth = imageWidth * scale;
            const double drawnHeight = imageHeight * scale;
            const double offsetX = (width - drawnWidth) / 2.0;
            const double offsetY = (height - drawnHeight) / 2.0;

            drawn = graphics.DrawImage(
                        g_lockScreenImage,
                        Gdiplus::RectF(static_cast<Gdiplus::REAL>(offsetX),
                                       static_cast<Gdiplus::REAL>(offsetY),
                                       static_cast<Gdiplus::REAL>(drawnWidth),
                                       static_cast<Gdiplus::REAL>(drawnHeight))) == Gdiplus::Ok;
        }
    }
    ReleaseDC(hwnd, dc);

    if (drawn && LogBudgetLeft()) {
        wchar_t className[128] = L"";
        GetClassNameW(hwnd, className, ARRAYSIZE(className));
        ModLog(L"drew the wallpaper at %dx%d into %s", width, height, className);
    }

    return drawn;
}

BOOL CALLBACK ScanProc(HWND hwnd, LPARAM) {
    if (!IsWindowVisible(hwnd)) {
        return TRUE;
    }

    // SetWindowLongPtrW only accepts windows of the calling process, so a window that
    // belongs to another lock process is skipped here. That process runs this same scan
    // and clamps its own windows, so nothing is lost.
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) {
        return TRUE;
    }

    wchar_t className[128] = L"";
    if (!GetClassNameW(hwnd, className, ARRAYSIZE(className))) {
        return TRUE;
    }

    if (!IsLockSurfaceClassName(className)) {
        return TRUE;
    }

    RECT rect = {};
    if (!GetWindowRect(hwnd, &rect)) {
        return TRUE;
    }

    if (rect.right - rect.left < kMinSurfaceWidth || rect.bottom - rect.top < kMinSurfaceHeight) {
        return TRUE;
    }

    // A lock surface is on screen in this process, which is what the geometry redirects wait for.
    g_lockSurfacesPresent = true;
    g_lockSurfacesSeen = g_lockSurfacesSeen + 1;
    g_lockSurfacesThisScan++;

    int index = TrackWindow(hwnd);
    if (index >= 0) {
        PullWindowToTarget(index);

        // The occlusion frame is the only lock frame whose own GDI paint stays visible (the
        // backstop is repainted by the lock host), so the lock screen picture is drawn into it.
        // The copy written by the lock process may not exist yet on the first scan, so the
        // generation is only stored once a draw actually succeeded; otherwise the next scan
        // retries instead of leaving the frame black.
        if (IsOcclusionFrameClassName(className)) {
            int paintedGeneration = 0;
            int currentGeneration = 0;
            {
                StateGuard guard;
                if (index < g_trackedWindowCount) {
                    paintedGeneration = g_trackedWindows[index].paintedGeneration;
                }
                currentGeneration = g_imageGeneration;
            }

            if (paintedGeneration != currentGeneration) {
                if (PaintWallpaper(hwnd)) {
                    StateGuard guard;
                    if (index < g_trackedWindowCount) {
                        g_trackedWindows[index].paintedGeneration = g_imageGeneration;
                    }
                    if (LogBudgetLeft()) {
                        ModLog(L"painted the lock screen picture into %s", className);
                    }
                } else if (LogBudgetLeft()) {
                    ModLog(L"could not paint the lock screen picture into %s yet", className);
                }
            }
        }
    }
    return TRUE;
}

// Fills the display list of the settings page, declared here because the worker loop refreshes it
// whenever the session is unlocked and a display may have been attached or re-arranged.
void PopulateMonitorOptions();

DWORD WINAPI WorkerThread(LPVOID) {
    // The stop event is read once. It used to be read from the global on every wait, and the unload
    // path closed the handle before this thread had stopped using it, so the wait could be handed a
    // closed handle and return immediately over and over.
    HANDLE stopEvent = g_stopEvent;

    // The lock process publishes the picture ~300 ms after the lock surfaces appear, while the
    // directory is only polled every kScanIntervalMs, so the picture was picked up on the next
    // poll instead of as soon as it landed. The directory is watched directly, which wakes this
    // loop the moment a new picture is written and keeps the poll only as a safety net.
    HANDLE imageChangeEvent =
        FindFirstChangeNotificationW(kLockImageDirectory, FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
    if (imageChangeEvent == INVALID_HANDLE_VALUE) {
        imageChangeEvent = nullptr;
        ModLog(L"the image directory is not watched, falling back to polling");
    }

    for (;;) {
        bool hasTarget = false;
        {
            StateGuard guard;
            hasTarget = g_hasTargetRect;
        }
        const bool locked = hasTarget && LockScreenActive();
        const DWORD waitMs = locked ? kScanIntervalMs : kUnlockedPublishMs;

        HANDLE waitHandles[2] = {stopEvent, imageChangeEvent};
        const DWORD waitCount = imageChangeEvent ? 2 : 1;
        const DWORD waitResult = WaitForMultipleObjects(waitCount, waitHandles, FALSE, waitMs);

        if (waitResult == WAIT_OBJECT_0) {
            break;
        }

        // A failed wait means the handle is no longer usable, so the loop stops instead of spinning
        // on the same failure forever.
        if (waitResult == WAIT_FAILED) {
            ModLog(L"the worker could not wait, stopping, error=%u", GetLastError());
            break;
        }

        const bool imageChanged = imageChangeEvent && waitResult == WAIT_OBJECT_0 + 1;
        if (imageChanged) {
            FindNextChangeNotification(imageChangeEvent);
        }

        if (!locked) {
            g_lockSurfacesPresent = false;
            g_lockSurfacesGone = false;
            g_lockSurfacesSeen = 0;

            // A display can be attached, removed or re-arranged while the session is unlocked, and
            // the settings page has to reflect that. The work is skipped as soon as the attached
            // displays match the ones that were already described, so this costs one comparison.
            PopulateMonitorOptions();

            // The picture the protected key names as active is published while the session is
            // still unlocked, so the lock screen never has to copy anything: the file is already on
            // disk under the name the loader ranks highest. This is what removes the copy from the
            // critical path entirely, and reading the key instead of comparing timestamps is what
            // makes a change apply on the very first lock. Nothing is published while no display is
            // chosen, so an idle mod writes nothing.
            if (hasTarget) {
                PublishActiveLockPicture(L"the background scan");
                PublishCurrentLockPicture(L"the background scan");
            }

            continue;
        }

        // The slot the protected key names as active is the picture Windows draws, so it is read
        // before the timestamp search and its copy outranks every other one. Measured: changing the
        // picture from the old-wallpapers row wrote no cache file at all and only reordered that
        // key, so this is the only signal that follows the user's choice.
        PublishActiveLockPicture(L"the scan");

        // The current cache slot is readable from every host, so the picture Windows is showing is
        // picked up by any of them. This is the fallback for a picture whose slot the key does not
        // name, which is the case for a freshly picked file that has not been rotated in yet.
        PublishCurrentLockPicture(L"the scan");

        // Dead windows are dropped before the scan, so the list cannot fill up with handles that no
        // longer exist and start refusing the frames that do.
        PruneTrackedWindows();

        EnumWindows(ScanProc, 0);

        // The session flag keeps saying "locked" for a while after the lock windows are destroyed,
        // and during that window the desktop's monitor queries were still answered with the origin
        // rectangle, which recomposed the wallpaper from the wrong monitor. One scan that sees no
        // lock surface at all is enough to stop redirecting until the next lock.
        if (g_lockSurfacesSeen > 0 && g_lockSurfacesThisScan == 0 && !g_lockSurfacesGone) {
            g_lockSurfacesGone = true;
            if (LogBudgetLeft()) {
                ModLog(L"the lock surfaces are gone, the geometry redirects are off");
            }
        }

        g_lockSurfacesThisScan = 0;
    }

    if (imageChangeEvent) {
        FindCloseChangeNotification(imageChangeEvent);
    }

    return 0;
}

void RestoreWindowProcedures() {
    StateGuard guard;

    for (int i = 0; i < g_trackedWindowCount; i++) {
        if (IsWindow(g_trackedWindows[i].hwnd)) {
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(g_trackedWindows[i].hwnd,
                                                             ClampProc);
        }
    }

    g_trackedWindowCount = 0;
}

void LoadSettings() {
    // The display is stored as an option value rather than a number, because the settings page
    // lists the attached displays by name and position instead of asking for an index.
    PCWSTR target = Wh_GetStringSetting(kTargetDisplaySettingPath);
    g_targetDisplayIndex = ParseDisplayTarget(target);
    Wh_FreeStringSetting(target);

    // An installation that predates the display list still holds the bare index. The mod cannot
    // write its own settings, so the old value is only honoured until the display is picked
    // again in the settings page, which is where the value is then stored in the new form.
    if (g_targetDisplayIndex <= 0) {
        const int legacyIndex = Wh_GetIntSetting(L"targetDisplayIndex");
        if (legacyIndex > 0) {
            g_targetDisplayIndex = legacyIndex;
            ModLog(L"using the stored display index %d until a display is picked", legacyIndex);
        }
    }

    if (g_logFilePath) {
        Wh_FreeStringSetting(g_logFilePath);
        g_logFilePath = nullptr;
    }

    PCWSTR path = Wh_GetStringSetting(L"logFilePath");
    g_logFilePath = path;
}

BOOL CALLBACK MonitorLookupProc(HMONITOR monitor, HDC, LPRECT, LPARAM) {
    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return TRUE;
    }
    if (g_targetDisplayIndex > 0 &&
        ParseDisplayIndex(info.szDevice) == g_targetDisplayIndex) {
        g_targetMonitor = monitor;
        g_targetRect = info.rcMonitor;
        g_hasTargetRect = true;
        ModLog(L"target monitor is %s rect=(%d,%d) %dx%d", info.szDevice,
               info.rcMonitor.left, info.rcMonitor.top,
               info.rcMonitor.right - info.rcMonitor.left,
               info.rcMonitor.bottom - info.rcMonitor.top);
    }

    return TRUE;
}

void RefreshTargetMonitor() {
    g_targetMonitor = nullptr;
    g_hasTargetRect = false;
    EnumDisplayMonitors(nullptr, nullptr, MonitorLookupProc, 0);
}

// Describes where a display sits relative to the primary one, in the same words the Windows
// display settings page uses, so an entry can be recognised without reading coordinates.
const wchar_t* DescribePosition(const RECT& monitor, const RECT& primary) {
    if (monitor.left == primary.left && monitor.top == primary.top) {
        return L"primary";
    }
    if (monitor.top == primary.top && monitor.bottom == primary.bottom) {
        return monitor.right <= primary.left ? L"left of primary" : L"right of primary";
    }
    if (monitor.left == primary.left && monitor.right == primary.right) {
        return monitor.bottom <= primary.top ? L"above primary" : L"below primary";
    }
    return L"offset from primary";
}

struct MonitorEntry {
    int index;
    RECT rect;
    bool primary;
    wchar_t deviceName[32];
};

struct MonitorEnumState {
    MonitorEntry entries[16];
    int count;
};

// A captureless lambda cannot convert to MONITORENUMPROC because the callback is __stdcall on
// the 32-bit target and a lambda keeps the default calling convention, so the callbacks that
// EnumDisplayMonitors takes are file scope functions with their state passed in.
BOOL CALLBACK FindPrimaryProc(HMONITOR monitor, HDC, LPRECT, LPARAM data) {
    MONITORINFO info = {};
    info.cbSize = sizeof(info);
    if (GetMonitorInfoW(monitor, &info) && (info.dwFlags & MONITORINFOF_PRIMARY)) {
        *(RECT*)data = info.rcMonitor;
        return FALSE;
    }

    return TRUE;
}

BOOL CALLBACK CollectMonitorsProc(HMONITOR monitor, HDC, LPRECT, LPARAM data) {
    MonitorEnumState* state = (MonitorEnumState*)data;
    if (state->count >= static_cast<int>(ARRAYSIZE(state->entries))) {
        return FALSE;
    }

    MONITORINFOEXW info = {};
    info.cbSize = sizeof(info);
    if (!GetMonitorInfoW(monitor, &info)) {
        return TRUE;
    }

    const int index = ParseDisplayIndex(info.szDevice);
    if (index <= 0) {
        return TRUE;
    }

    MonitorEntry& entry = state->entries[state->count++];
    entry.index = index;
    entry.rect = info.rcMonitor;
    entry.primary = (info.dwFlags & MONITORINFOF_PRIMARY) != 0;
    wcsncpy_s(entry.deviceName, ARRAYSIZE(entry.deviceName), info.szDevice, _TRUNCATE);

    return TRUE;
}

// The options are rebuilt only when the set of displays differs from the one written last, so
// the settings page follows a monitor that is plugged in or removed without the mod writing to
// its storage on every pass through the worker loop.
wchar_t g_writtenMonitorSignature[512] = L"";

// Windhawk 2.0 added the API that fills a dropdown at run time. Older versions have neither that
// API nor the annotation, so the list is written to the mod's local storage under the name the
// newer versions used before the API existed, and old versions simply ignore it. Each version
// therefore gets the path it understands.
void ClearSelectOptions(PCWSTR settingPath) {
#ifdef WH_DYNAMIC_SELECTION_EXPORTS_AVAILABLE
    Wh_ClearDynamicSelectOptions(settingPath);
#else
    UNREFERENCED_PARAMETER(settingPath);
#endif
}

void WriteSelectOption(PCWSTR settingPath, PCWSTR value, PCWSTR label) {
#ifdef WH_DYNAMIC_SELECTION_EXPORTS_AVAILABLE
    Wh_SetDynamicSelectOption(settingPath, value, label);
#else
    wchar_t name[256] = L"";
    _snwprintf(name, ARRAYSIZE(name), L"::wh_select_option::%s::%s", settingPath, value);
    Wh_SetStringValue(name, label);
#endif
}

void PopulateMonitorOptions() {
    MonitorEnumState state = {};
    EnumDisplayMonitors(nullptr, nullptr, CollectMonitorsProc, (LPARAM)&state);

    wchar_t signature[512] = L"";
    for (int i = 0; i < state.count; i++) {
        wchar_t piece[96] = L"";
        _snwprintf(piece, ARRAYSIZE(piece), L"%d:%ld,%ld,%ld,%ld;", state.entries[i].index,
                   (long)state.entries[i].rect.left, (long)state.entries[i].rect.top,
                   (long)(state.entries[i].rect.right - state.entries[i].rect.left),
                   (long)(state.entries[i].rect.bottom - state.entries[i].rect.top));
        if (wcslen(signature) + wcslen(piece) < ARRAYSIZE(signature)) {
            wcscat_s(signature, ARRAYSIZE(signature), piece);
        }
    }

    if (wcscmp(signature, g_writtenMonitorSignature) == 0) {
        return;
    }

    wcsncpy_s(g_writtenMonitorSignature, ARRAYSIZE(g_writtenMonitorSignature), signature,
              _TRUNCATE);

    RECT primary = {};
    EnumDisplayMonitors(nullptr, nullptr, FindPrimaryProc, (LPARAM)&primary);

    // Clearing first removes a display that was unplugged. The idle entry is written here rather
    // than declared statically, because a static options block needs at least two entries and the
    // displays themselves only exist at run time.
    ClearSelectOptions(kTargetDisplaySettingPath);
    WriteSelectOption(kTargetDisplaySettingPath, L"none",
                              L"Disabled - leave the lock screen where Windows puts it");

    for (int i = 0; i < state.count; i++) {
        const MonitorEntry& entry = state.entries[i];

        wchar_t value[32] = L"";
        _snwprintf(value, ARRAYSIZE(value), L"display-%d", entry.index);

        wchar_t label[192] = L"";
        _snwprintf(label, ARRAYSIZE(label), L"Display %d - %s, %ldx%ld, %s - %s", entry.index,
                   entry.primary ? L"primary" : L"secondary",
                   (long)(entry.rect.right - entry.rect.left),
                   (long)(entry.rect.bottom - entry.rect.top),
                   DescribePosition(entry.rect, primary), entry.deviceName);

        WriteSelectOption(kTargetDisplaySettingPath, value, label);
    }

    if (state.count == 0) {
        ModLog(L"no display could be described for the settings page");
    }
}

// Redirect 1: the lock screen manager asks for the monitor of the point (0, 0).
// Answering with the chosen monitor is what moves the clock and the sign-in page.
using MonitorFromPoint_t = HMONITOR(WINAPI*)(POINT, DWORD);
MonitorFromPoint_t MonitorFromPoint_Original = nullptr;

HMONITOR WINAPI MonitorFromPoint_Hook(POINT pt, DWORD flags) {
    HMONITOR result = MonitorFromPoint_Original ? MonitorFromPoint_Original(pt, flags) : nullptr;

    if (!g_targetMonitor || pt.x != 0 || pt.y != 0 ||
        (flags & MONITOR_DEFAULTTOPRIMARY) == 0 || !LockScreenActive()) {
        return result;
    }

    if (LogBudgetLeft()) {
        ModLog(L"MonitorFromPoint(0,0) answered with the target monitor");
    }

    return g_targetMonitor;
}

// Redirect 2: the wallpaper backstop and the input blocker are created from the
// literal rectangle {0, 0, SM_CXSCREEN, SM_CYSCREEN}. Creating them at the chosen
// monitor from the start avoids any repaint of an already composed surface.
using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD, void*, LPCWSTR, DWORD, int, int, int,
                                            int, HWND, HMENU, HINSTANCE, void*, DWORD, DWORD);
CreateWindowInBandEx_t CreateWindowInBandEx_Original = nullptr;

HWND WINAPI CreateWindowInBandEx_Hook(DWORD exStyle, void* windowClass, LPCWSTR windowName,
                                      DWORD style, int x, int y, int width, int height,
                                      HWND parent, HMENU menu, HINSTANCE instance,
                                      void* param, DWORD band, DWORD typeFlags) {
    // The lock backstop is created BEFORE the session reports itself as locked, so the session
    // flag is still false at that moment and a gate on it lets the frame be born at the origin,
    // where it stays visible on the primary until the 200 ms scan catches it. The class name is
    // the reliable signal instead: the desktop never creates a LockScreen* window.
    const wchar_t* className =
        IsReadableClassName(windowClass) ? (const wchar_t*)windowClass : nullptr;
    const bool lockClassName = className && IsLockSurfaceClassName(className);
    const bool lockContext = lockClassName || LockScreenActive();

    if (lockClassName && LogBudgetLeft()) {
        ModLog(L"band create %s at (%d,%d) %dx%d active=%d", className, x, y, width, height,
               LockScreenActive());
    }

    if (g_hasTargetRect && lockContext && x == 0 && y == 0 &&
        (lockClassName || IsReadableWindowName(windowName))) {
        if (LogBudgetLeft()) {
            ModLog(L"CreateWindowInBandEx(%s) created at (%d,%d) %dx%d instead of the origin",
                   className ? className : L"", g_targetRect.left, g_targetRect.top, width,
                   height);
        }
        x = g_targetRect.left;
        y = g_targetRect.top;
    }

    return CreateWindowInBandEx_Original
               ? CreateWindowInBandEx_Original(exStyle, windowClass, windowName, style, x, y,
                                               width, height, parent, menu, instance, param,
                                               band, typeFlags)
               : nullptr;
}

// True for the file that holds the picture the lock screen actually draws.
//
// Every lock cycle opens a whole family of paths, and not all of them are the picture: measured
// order was C:\WINDOWS\Web\Screen\img100.jpg first (an inbox asset), then the SystemData caches,
// then a few temporary names. Publishing the inbox asset put a picture the user never picked into
// the first frame, and publishing a temporary name only produced a sharing violation, so the
// filter is now "a finished .jpg whose name says LockScreen": that matches both SystemData caches
// under LockScreen_A / LockScreen_W / LockScreen_Z and the LockScreenImage folder, and rejects the
// inbox asset (.jpg without LockScreen) and the transient names (.tmp / *.TMP).
bool LooksLikeLockScreenImage(const wchar_t* path) {
    if (!path) {
        return false;
    }

    const size_t length = wcslen(path);
    if (length < 4 || _wcsicmp(path + length - 4, L".jpg") != 0) {
        return false;
    }

    return wcsstr(path, L"LockScreen") != nullptr;
}

HANDLE WINAPI CreateFileW_Hook(LPCWSTR fileName, DWORD desiredAccess, DWORD shareMode,
                               LPSECURITY_ATTRIBUTES securityAttributes, DWORD creationDisposition,
                               DWORD flagsAndAttributes, HANDLE templateFile) {
    HANDLE result = CreateFileW_Original
                        ? CreateFileW_Original(fileName, desiredAccess, shareMode, securityAttributes,
                                               creationDisposition, flagsAndAttributes, templateFile)
                        : INVALID_HANDLE_VALUE;

    if (g_hostIsLockProcess && LooksLikeLockScreenImage(fileName)) {
        if (LogBudgetLeft()) {
            ModLog(L"image fetch ok=%d path=%s", result != INVALID_HANDLE_VALUE, fileName);
        }
        // The picture lives in a tree only the lock processes may read, so the copy is taken
        // here, in the process that opened it, and the explorer host draws that copy.
        //
        // The copy does NOT depend on the caller asking for GENERIC_READ. Measured in one lock
        // cycle: the logon UI first opened the picture without read access, then opened it again
        // 60 ms later, so gating the copy on the caller access mode skipped both attempts and
        // the frame had nothing to draw, which made the first lock after a change black. The
        // copy opens the file itself, so its own access mode is what matters.
        //
        // Whichever slot the UI picks is not necessarily the newest picture: measured, one cycle
        // opened LockScreen_X and the next opened the stale per-user cache. Inside the SYSTEM
        // host the newest SYSTEM slot is therefore published instead of the file it opened.
        if (result != INVALID_HANDLE_VALUE) {
            if (!(g_hostIsSystem && PublishAuthoritativeLockPicture())) {
                CopyLockScreenImage(fileName);
            }
        }
    }

    return result;
}

// Redirect 4: the backstop is positioned again while it is shown. The caller sets
// SWP_NOSENDCHANGING here, so the window procedure of the frame does not get a
// chance to force the origin back and the new position simply sticks.
using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
SetWindowPos_t SetWindowPos_Original = nullptr;

BOOL WINAPI SetWindowPos_Hook(HWND hwnd, HWND insertAfter, int x, int y, int cx, int cy,
                              UINT flags) {
    // Helper windows of the lock processes share the LogonUI prefix but are tiny, so
    // only a surface that is at least monitor sized is moved.
    if (g_hasTargetRect && LockScreenActive()) {
        RECT current = {};
        int width = cx;
        int height = cy;
        if (GetWindowRect(hwnd, &current)) {
            if (width <= 0) {
                width = current.right - current.left;
            }
            if (height <= 0) {
                height = current.bottom - current.top;
            }
        }

        bool isSurface = width >= kMinSurfaceWidth && height >= kMinSurfaceHeight;
        if (isSurface && x == 0 && y == 0 && IsLockScreenFrame(hwnd)) {
            if (LogBudgetLeft()) {
                wchar_t className[128] = L"";
                GetClassNameW(hwnd, className, ARRAYSIZE(className));
                ModLog(L"SetWindowPos(%s) repositioned to (%d,%d) %dx%d", className,
                       g_targetRect.left, g_targetRect.top, width, height);
            }
            x = g_targetRect.left;
            y = g_targetRect.top;
        }
    }

    return SetWindowPos_Original
               ? SetWindowPos_Original(hwnd, insertAfter, x, y, cx, cy, flags)
               : FALSE;
}

bool HookExportedFunction(HMODULE module, const char* name, void* hook, void** original) {
    void* target = (void*)GetProcAddress(module, name);
    if (!target) {
        ModLog(L"GetProcAddress failed for %S, error=%u", name, GetLastError());
        return false;
    }

    if (!Wh_SetFunctionHook(target, hook, original)) {
        ModLog(L"Wh_SetFunctionHook failed for %S", name);
        return false;
    }

    return true;
}

}  // namespace

// Installs the hooks and starts the scan thread once. Called from init and again from a settings
// change, because Windhawk calls Wh_ModSettingsChanged rather than Wh_ModInit when only the
// settings change: without this a mod that started idle never installed a hook and stayed inert
// until it was reloaded.
void StartRedirects() {
    if (g_stopEvent) {
        return;
    }

    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (!user32) {
        ModLog(L"user32.dll is not loaded, error=%u", GetLastError());
        return;
    }

    bool hookedAny = false;
    hookedAny |= HookExportedFunction(user32, "MonitorFromPoint", (void*)MonitorFromPoint_Hook,
                                      (void**)&MonitorFromPoint_Original);
    hookedAny |= HookExportedFunction(user32, "CreateWindowInBandEx",
                                      (void*)CreateWindowInBandEx_Hook,
                                      (void**)&CreateWindowInBandEx_Original);
    hookedAny |= HookExportedFunction(user32, "SetWindowPos", (void*)SetWindowPos_Hook,
                                      (void**)&SetWindowPos_Original);

    // The picture Windows draws is taken from the file the lock process opens, so the open call is
    // the only reliable signal for a newly picked picture. Everything else the lock screen does is
    // covered by the three hooks above.
    HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    if (kernel32) {
        hookedAny |= HookExportedFunction(kernel32, "CreateFileW", (void*)CreateFileW_Hook,
                                          (void**)&CreateFileW_Original);
    }

    ModLog(hookedAny ? L"the lock screen now resolves to the target monitor"
                     : L"no hook could be installed");

    // The monitor lookups only cover the surfaces that ask for the origin at creation. The
    // remaining ones are pinned by their own window procedure, so they are found by scanning this
    // process and clamped after that procedure ran.
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent) {
        ModLog(L"CreateEventW failed, error=%u", GetLastError());
        return;
    }

    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (g_workerThread) {
        ModLog(L"scanning for lock surfaces every %u ms", kScanIntervalMs);
    } else {
        ModLog(L"CreateThread failed, error=%u", GetLastError());
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

// Drops the tracked frames so a settings change moves the surfaces that are on screen right now.
// Without this the old frames kept the position they were first given and only a new lock picked
// the new display up.
void ForgetTrackedSurfaces() {
    StateGuard guard;
    for (int i = 0; i < g_trackedWindowCount; i++) {
        g_trackedWindows[i].pulled = false;
        g_trackedWindows[i].paintedGeneration = -1;
    }
}

BOOL Wh_ModInit() {
    InitializeCriticalSection(&g_stateLock);
    g_lockInitialized = true;

    g_startTick = GetTickCount64();
    LoadSettings();

    // The settings page has to list the attached displays even while the mod is idle, otherwise
    // there would be no way to pick one for the first time.
    PopulateMonitorOptions();

    wchar_t moduleName[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, moduleName, ARRAYSIZE(moduleName));
    PCWSTR baseName = wcsrchr(moduleName, L'\\');
    baseName = baseName ? baseName + 1 : moduleName;

    // LogonUI.exe and LockApp.exe only run while the session is locked, so inside them the lock
    // state does not have to be polled before answering.
    g_hostIsLockProcess = _wcsicmp(baseName, L"logonui.exe") == 0 ||
                          _wcsicmp(baseName, L"lockapp.exe") == 0 ||
                          _wcsicmp(baseName, L"lockscreencontentserver.exe") == 0;

    // Only the SYSTEM host runs with access to the SYSTEM cache, which holds the picture Windows
    // actually draws; the interactive account cannot read that tree at all.
    g_hostIsSystem = _wcsicmp(baseName, L"logonui.exe") == 0;

    ModLog(L"injected into pid=%u host=%s, target display index %d", GetCurrentProcessId(),
           baseName, g_targetDisplayIndex);

    RefreshTargetMonitor();
    if (!g_targetMonitor) {
        ModLog(L"display index %d is not attached, waiting for a display to be picked",
               g_targetDisplayIndex);
    }

    // The hooks are installed even while no display is chosen: every one of them checks the target
    // themselves, and installing them here is what makes a later pick work without a reload.
    StartRedirects();
    return TRUE;
}

void Wh_ModUninit() {
    ModLog(L"unloaded from pid=%u", GetCurrentProcessId());

    // The worker is stopped and joined before anything it uses is released. It used to be signalled
    // with a handle that was closed immediately, so a wait could be handed a dead handle.
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
        if (g_workerThread) {
            WaitForSingleObject(g_workerThread, 5000);
            CloseHandle(g_workerThread);
            g_workerThread = nullptr;
        }
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }

    RestoreWindowProcedures();

    {
        StateGuard guard;

        // Releasing the picture and its GDI+ token before the module goes away keeps the scratch
        // file deletable and stops the next load from leaking a token.
        delete g_lockScreenImage;
        g_lockScreenImage = nullptr;

        if (g_wallpaperPath[0]) {
            DeleteFileW(g_wallpaperPath);
            g_wallpaperPath[0] = L'\0';
        }

        if (g_gdiplusStarted) {
            Gdiplus::GdiplusShutdown(g_gdiplusToken);
            g_gdiplusStarted = false;
        }
    }

    if (g_logFilePath) {
        Wh_FreeStringSetting(g_logFilePath);
        g_logFilePath = nullptr;
    }

    // The lock is deleted only after every guard above has been released, otherwise a guard would
    // leave a critical section that no longer exists.
    g_lockInitialized = false;
    DeleteCriticalSection(&g_stateLock);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    InterlockedExchange(&g_logBudget, 400);

    RefreshTargetMonitor();
    ForgetTrackedSurfaces();

    // A pick can arrive before the mod ever had a target, so the hooks and the thread are started
    // here as well. StartRedirects returns immediately when they already exist.
    StartRedirects();

    ModLog(L"settings applied, target display index %d", g_targetDisplayIndex);
}

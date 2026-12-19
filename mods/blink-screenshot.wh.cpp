// ==WindhawkMod==
// @id              blink-screenshot
// @name            Blink Screenshot
// @description     Fast native region screenshot, window detection, dark toast preview, pin to screen, built-in Windows OCR, upload, and streaming GIF recorder.
// @version         1.0.0
// @author          iiMBdr
// @github          https://github.com/iiMBdr
// @include         windhawk.exe
// @compilerOptions -lgdi32 -lgdiplus -luser32 -lshell32 -lole32 -loleaut32 -luuid -lwindowscodecs -ldwmapi -lwinhttp -lshlwapi -lruntimeobject
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Blink Screenshot

A fast, lightweight native C++ screenshot and GIF capture tool running in its
own dedicated Windhawk tool process — **zero injection into `explorer.exe`** and
**zero external runtimes**.

![Blink Screenshot Demo](https://raw.githubusercontent.com/iiMBdr/windhawk-mods/blink-assets/demo.gif)

![Region Capture Overlay](https://raw.githubusercontent.com/iiMBdr/windhawk-mods/blink-assets/preview_region_capture.png)

![Toast Preview, Pin to Screen, OCR, and GIF Recorder](https://raw.githubusercontent.com/iiMBdr/windhawk-mods/blink-assets/preview_toast_pin_gif.png)

## Key Features

- **Instant Region Capture** — Frozen multi-monitor overlay with subtle
  background dimming, **QuickCapture** drag-and-release, and **Window
  Detection** (hover to highlight, single-click to capture).
- **Precision HUD (Optional)** — Dimensions badge, screen crosshair, pixel
  magnifier loupe with hex color readout, and arrow-key pixel nudging (`Shift +
  Arrows` for 10 px).
- **Auto Copy & Save** — Copies both `CF_DIB` and `PNG` to the clipboard and
  saves to `%USERPROFILE%\Pictures\Blink\YYYY-MM\<AppName>_<10Random>.png` (with
  optional auto-JPEG for large images).
- **Dark Floating Preview Toast** — Per-monitor DPI-scaled dark card with smooth
  fade-in/out, hover-pause, and one-click actions: **Pin to Screen**, **OCR**,
  **Open Folder**, and (when enabled) **Upload**.
- **Pin to Screen** — Always-on-top floating screenshot windows. Drag to move,
  Mouse Wheel to zoom (10% steps), `Ctrl + Wheel` to adjust opacity,
  Middle-click to close, Right-click for context menu.
- **Built-in Windows OCR** — Native WinRT `Windows.Media.Ocr` with 2x upscaling
  for sharper recognition; extracted text is copied straight to the clipboard.
- **Streaming GIF Recorder** — Streams frames with bounded memory usage and a
  DPI-scaled floating timer bar (`Stop` / `Abort`). Uses `ffmpeg.exe` (when
  configured or found in `PATH`) for palette-dithered GIFs, or falls back to the
  built-in Windows WIC GIF encoder.

## Shortcuts & Controls

| Action | Default Input |
| --- | --- |
| Capture Region | `Alt+Shift+S` (customizable) |
| Start / Stop GIF Recording | `Alt+Shift+G` (customizable) |
| Capture Fullscreen / Active Window | Optional hotkeys in Settings |
| Capture Hovered Window | Single Left-Click (with Detect Windows) |
| Cancel Overlay | Right-Click or `Esc` |
| Fullscreen / Active Monitor (in Overlay) | Mouse `X1` (Back) / Mouse `X2` (Forward) |
| Nudge Cursor (in Overlay) | Arrow Keys (`Shift` = 10 px) |
| Toast Click Actions | Left-Click = Open File · Right/Middle-Click = Dismiss |
| Pin Window Controls | Drag = Move · Wheel = Zoom · `Ctrl+Wheel` = Opacity · Middle-Click = Close |

## Privacy & Optional Image Upload

Uploading is **disabled by default** (`Upload Provider: Disabled`) — **no
network requests are ever made** unless you explicitly choose a provider in
**Upload Options** and click the toast's **Upload** button.

When enabled and triggered, the mod sends the saved image/GIF bytes and its
filename (which includes the active app's process name when `Filename Prefix` is
set to `Active App Name`) via **HTTPS (or whatever scheme your custom URL
uses)** multipart `POST`, and copies the returned URL to the clipboard:

- **Catbox.moe**: uploads are **public and permanent**.
- **Litterbox**: uploads are **public for 24 hours**.
- **Imgur**: requires your own Imgur `Client ID` in Settings.
- **Custom Multipart URL**: uploads to your own endpoint.

## How It Differs from Similar Mods

- **Zero Explorer injection**: Runs as an isolated Windhawk tool mod
  (`windhawk.exe`), unlike **Taskbar Snipper** which injects into `explorer.exe`
  and focuses on taskbar integration, markup, and MP4 recording.
- **Capture-and-act workflow**: Rather than a drawing/annotation suite like
  **WinDraw**, Blink Screenshot focuses on a fast, minimalist workflow combining
  instant window detection, a floating dark action toast, built-in 2x-upscaled
  WinRT OCR, multi-window Pin-to-Screen, streaming GIF capture, and opt-in
  direct upload.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- regionHotkey: "Alt+Shift+S"
  $name: Region Capture Hotkey
  $description: "Global shortcut for region capture (examples: Alt+Shift+S, PrintScreen, F24, Ctrl+Shift+S)."
- gifHotkey: "Alt+Shift+G"
  $name: GIF Recording Hotkey
  $description: "Global shortcut to start or stop GIF region recording (example: Alt+Shift+G). Leave empty to disable."
- fullscreenHotkey: ""
  $name: Fullscreen Capture Hotkey
  $description: "Optional global shortcut to instantly capture all monitors. Leave empty to disable."
- activeWindowHotkey: ""
  $name: Active Window Hotkey
  $description: "Optional global shortcut to capture the active window. Leave empty to disable."
- saveDirectory: "%USERPROFILE%\\Pictures\\Blink"
  $name: Screenshots Folder
  $description: "Base folder where screenshots and GIFs are saved."
- subfolderPattern: "YYYY-MM"
  $name: Subfolder Pattern
  $description: "Subfolder created inside the Screenshots Folder."
  $options:
  - "YYYY-MM": "Year-Month (2026-12)"
  - "YYYY-MM-DD": "Year-Month-Day (2026-12-16)"
  - "none": "No subfolder"
- copyToClipboard: true
  $name: Copy Image to Clipboard
  $description: "Automatically copy captured screenshots to the clipboard."
- saveToFile: true
  $name: Save Image to File
  $description: "Automatically save captured screenshots to disk."
- quickCapture: true
  $name: Quick Capture
  $description: "Capture immediately on mouse release or single-click on a detected window."
- detectWindows: true
  $name: Detect Windows
  $description: "Highlight windows under the cursor so a single click captures them."
- showToast: true
  $name: Show Toast Preview
  $description: "Show the dark preview popup with Pin, OCR, Open Folder, and optional Upload buttons."
- toastPlacement: "TopRight"
  $name: Toast Placement
  $options:
  - "TopRight": "Top Right"
  - "BottomRight": "Bottom Right"
  - "TopLeft": "Top Left"
  - "BottomLeft": "Bottom Left"
- overlay:
  - backgroundDimStrength: 20
    $name: Background Dim Strength (%)
    $description: "Darkness outside selection from 0 to 90 (default is 20)."
  - accentColorHex: "#FFFFFF"
    $name: Selection Border Color
    $description: "Hex RGB border color such as #FFFFFF or #8764B8."
  - showCursor: false
    $name: Capture Mouse Cursor
    $description: "Include the mouse cursor in screenshots and GIF recordings."
  - showInfo: false
    $name: Show Dimensions and Color Info
    $description: "Show size, coordinates, and hex pixel color while selecting."
  - showCrosshair: false
    $name: Show Screen Crosshair
    $description: "Show thin guide lines across the screen while selecting."
  - showMagnifier: false
    $name: Show Pixel Magnifier
    $description: "Show a zoomed pixel loupe next to the cursor."
  $name: Capture Overlay Options
  $description: "Visual options for the region selection overlay."
- image:
  - filenamePrefix: "activeApp"
    $name: Filename Prefix
    $options:
    - "activeApp": "Active App Name (chrome_xxxxxxxxxx.png)"
    - "blink": "Blink (Blink_xxxxxxxxxx.png)"
    - "timestamp": "Timestamp (20261216_210500_xxxx.png)"
  - autoUseJpeg: true
    $name: Auto-Switch Large PNG to JPEG
    $description: "Save as JPEG automatically when PNG exceeds the threshold."
  - autoUseJpegSizeKB: 2048
    $name: Auto-JPEG Threshold (KB)
    $description: "PNG size limit in KB before switching to JPEG (default is 2048)."
  - jpegQuality: 90
    $name: JPEG Quality
    $description: "JPEG quality from 1 to 100 (default is 90)."
  $name: Image Format and Naming
  $description: "File naming pattern and PNG/JPEG compression settings."
- toast:
  - durationMs: 3000
    $name: Toast Duration (ms)
    $description: "How long the toast stays visible before fading out."
  - fadeMs: 1000
    $name: Toast Fade Duration (ms)
    $description: "Fade-out animation duration in milliseconds."
  - hideFilename: true
    $name: Hide Filename in Toast
    $description: "Hide the filename bar on the preview toast."
  $name: Toast Notification Options
  $description: "Timing and display options for the floating preview toast."
- ocr:
  - language: "auto"
    $name: OCR Language
    $description: "Windows OCR language tag (auto, en-US, ar-SA). Use auto for your Windows profile languages."
  $name: OCR Options
  $description: "Built-in Windows OCR text extraction settings."
- upload:
  - provider: "disabled"
    $name: Upload Provider
    $description: "Disabled by default (no network access). Catbox uploads are public and permanent; Litterbox uploads are public for 24h."
    $options:
    - "disabled": "Disabled (no network access)"
    - "catbox": "Catbox.moe (Public, Permanent)"
    - "litterbox": "Litterbox (Public, 24h)"
    - "imgur": "Imgur (Requires your Client ID)"
    - "custom": "Custom Multipart URL"
  - imgurClientId: ""
    $name: Imgur Client ID
    $description: "Your Imgur API Client ID when Upload Provider is set to Imgur."
  - customUrl: ""
    $name: Custom Upload URL
    $description: "Multipart POST URL when Upload Provider is set to Custom."
  - customField: "file"
    $name: Custom Upload Form Field
    $description: "Multipart file field name for custom uploads."
  $name: Upload Options
  $description: "Optional image upload settings for the toast Upload button."
- gif:
  - fps: 15
    $name: GIF Recording FPS
    $description: "Target frames per second for GIF recording (5 to 30)."
  - maxSeconds: 60
    $name: GIF Max Duration (seconds)
    $description: "Maximum duration before GIF recording stops automatically."
  - ffmpegPath: ""
    $name: FFmpeg Path (Optional)
    $description: "Optional path to ffmpeg.exe for palette-dithered GIFs. Searches PATH if empty, and falls back to the built-in Windows WIC GIF encoder."
  $name: GIF Recorder Options
  $description: "Frame rate, duration limit, and optional FFmpeg path."
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <wincodec.h>
#include <winhttp.h>
#include <wrl/client.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Globalization.h>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Media.Ocr.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/base.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <utility>
#include <vector>

using Microsoft::WRL::ComPtr;

namespace BlinkMod {

// ============================================================================
// Constants & Window Messages
// ============================================================================

constexpr UINT kMsgShutdown = WM_APP + 1;
constexpr UINT kMsgReloadHotkeys = WM_APP + 2;
constexpr UINT kMsgShowCaptureToast = WM_APP + 3;
constexpr UINT kMsgShowStatusToast = WM_APP + 4;

constexpr int kHotkeyRegion = 1;
constexpr int kHotkeyGif = 2;
constexpr int kHotkeyFullscreen = 3;
constexpr int kHotkeyActiveWindow = 4;

constexpr UINT_PTR kTimerToastTick = 101;
constexpr UINT_PTR kTimerGifFrame = 201;

constexpr wchar_t kClassHost[] = L"WindhawkBlink_HostWnd";
constexpr wchar_t kClassOverlay[] = L"WindhawkBlink_OverlayWnd";
constexpr wchar_t kClassToast[] = L"WindhawkBlink_ToastWnd";
constexpr wchar_t kClassPin[] = L"WindhawkBlink_PinWnd";
constexpr wchar_t kClassRecBorder[] = L"WindhawkBlink_RecBorderWnd";
constexpr wchar_t kClassRecControls[] = L"WindhawkBlink_RecControlsWnd";

constexpr int kBaseToastMaxW = 400;
constexpr int kBaseToastMaxH = 300;
constexpr int kBaseToastBtnSize = 40;
constexpr int kBaseToastBtnGap = 8;
constexpr int kBaseToastMargin = 16;

constexpr size_t kGifMaxQueuedFrames = 6;

// ============================================================================
// Settings & Shared Types
// ============================================================================

struct ModSettings {
    std::wstring regionHotkey = L"Alt+Shift+S";
    std::wstring gifHotkey = L"Alt+Shift+G";
    std::wstring fullscreenHotkey;
    std::wstring activeWindowHotkey;

    std::wstring saveDirectory = L"%USERPROFILE%\\Pictures\\Blink";
    std::wstring subfolderPattern = L"YYYY-MM";
    std::wstring filenamePrefix = L"activeApp";

    bool copyToClipboard = true;
    bool saveToFile = true;
    bool autoUseJpeg = true;
    int autoUseJpegSizeKB = 2048;
    int jpegQuality = 90;

    bool quickCapture = true;
    bool detectWindows = true;
    int backgroundDimStrength = 20;
    COLORREF accentColor = RGB(255, 255, 255);
    bool showCursor = false;
    bool showInfo = false;
    bool showCrosshair = false;
    bool showMagnifier = false;

    bool showToast = true;
    std::wstring toastPlacement = L"TopRight";
    int toastDurationMs = 3000;
    int toastFadeMs = 1000;
    bool toastHideFilename = true;

    std::wstring ocrLanguage = L"auto";

    std::wstring uploadProvider = L"disabled";
    std::wstring imgurClientId;
    std::wstring customUploadUrl;
    std::wstring customUploadField = L"file";

    int gifFps = 15;
    int gifMaxSeconds = 60;
    std::wstring ffmpegPath;
};

struct BgraImage {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels;  // top-down 32-bit BGRA (stride = width * 4)

    bool Valid() const {
        return width > 0 && height > 0 &&
               pixels.size() ==
                   static_cast<size_t>(width) * static_cast<size_t>(height) * 4;
    }
};

struct CaptureArtifact {
    std::shared_ptr<BgraImage> image;
    std::wstring filePath;
};

struct StatusToastPayload {
    std::wstring title;
    std::wstring subtitle;
    std::wstring clickUrl;
    bool isError = false;
};

enum class OverlayPurpose {
    Screenshot,
    GifRegion,
};

// ============================================================================
// Globals
// ============================================================================

std::mutex g_settingsMutex;
ModSettings g_settings;

std::atomic<bool> g_stopping{false};
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_readyEvent = nullptr;
HWND g_hostWnd = nullptr;
HINSTANCE g_hInstance = nullptr;
ULONG_PTR g_gdiplusToken = 0;
UINT g_cfPng = 0;
ULONGLONG g_lastHotkeyTick = 0;

// Tracked background threads (joined cleanly before shutdown)
std::mutex g_bgMutex;
std::vector<HANDLE> g_bgThreads;

// Active cancellable WinHTTP request handles
std::mutex g_httpMutex;
std::vector<HINTERNET> g_activeHttpHandles;

// Active cancellable ffmpeg process handle
std::mutex g_ffmpegMutex;
HANDLE g_activeFfmpegProc = nullptr;

// Forward declarations for UI windows
struct OverlayState;
struct ToastState;
struct PinState;
struct GifRecorderState;

OverlayState* g_activeOverlay = nullptr;
ToastState* g_activeToast = nullptr;
std::vector<PinState*> g_pinWindows;
GifRecorderState* g_gifRecorder = nullptr;

// ============================================================================
// DPI Helpers
// ============================================================================

UINT GetMonitorDpi(HMONITOR mon) {
    using GetDpiForMonitor_t =
        HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto pGetDpiForMonitor = []() -> GetDpiForMonitor_t {
        HMODULE shcore =
            LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!shcore) return nullptr;
        return reinterpret_cast<GetDpiForMonitor_t>(
            GetProcAddress(shcore, "GetDpiForMonitor"));
    }();
    if (pGetDpiForMonitor && mon) {
        UINT dx = 96, dy = 96;
        if (SUCCEEDED(pGetDpiForMonitor(mon, 0 /*MDT_EFFECTIVE_DPI*/, &dx,
                                        &dy)) &&
            dx >= 96) {
            return dx;
        }
    }
    return 96;
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = []() -> GetDpiForWindow_t {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        if (!user32) return nullptr;
        return reinterpret_cast<GetDpiForWindow_t>(
            GetProcAddress(user32, "GetDpiForWindow"));
    }();
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 96) return dpi;
    }
    HMONITOR mon =
        MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY);
    return GetMonitorDpi(mon);
}

int ScalePx(int px, UINT dpi) {
    return MulDiv(px, static_cast<int>(dpi), 96);
}

float ScaleF(float px, UINT dpi) {
    return px * (static_cast<float>(dpi) / 96.0f);
}

// ============================================================================
// Tracked Background Thread & Cancellation Helpers
// ============================================================================

DWORD WINAPI TrackedThreadProc(LPVOID param) {
    std::unique_ptr<std::function<void()>> fn(
        reinterpret_cast<std::function<void()>*>(param));
    if (fn && *fn) {
        (*fn)();
    }
    return 0;
}

bool LaunchTrackedBgThread(std::function<void()> fn) {
    if (g_stopping.load()) return false;
    auto* heapFn = new std::function<void()>(std::move(fn));
    HANDLE h = CreateThread(nullptr, 0, TrackedThreadProc, heapFn, 0, nullptr);
    if (!h) {
        delete heapFn;
        return false;
    }

    std::lock_guard<std::mutex> lock(g_bgMutex);
    // Prune already-finished thread handles
    auto it = g_bgThreads.begin();
    while (it != g_bgThreads.end()) {
        if (WaitForSingleObject(*it, 0) == WAIT_OBJECT_0) {
            CloseHandle(*it);
            it = g_bgThreads.erase(it);
        } else {
            ++it;
        }
    }
    g_bgThreads.push_back(h);
    return true;
}

void AbortActiveNetworkAndSubprocesses() {
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        for (HINTERNET h : g_activeHttpHandles) {
            if (h) WinHttpCloseHandle(h);
        }
        g_activeHttpHandles.clear();
    }
    {
        std::lock_guard<std::mutex> lock(g_ffmpegMutex);
        if (g_activeFfmpegProc) {
            TerminateProcess(g_activeFfmpegProc, 1);
        }
    }
}

void JoinAllBgThreads() {
    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> lock(g_bgMutex);
        threads.swap(g_bgThreads);
    }
    for (HANDLE h : threads) {
        WaitForSingleObject(h, INFINITE);
        CloseHandle(h);
    }
}

// ============================================================================
// Utility Helpers
// ============================================================================

ModSettings GetSettingsCopy() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

std::wstring Trim(std::wstring s) {
    auto isSpace = [](wchar_t c) { return iswspace(c) != 0; };
    while (!s.empty() && isSpace(s.front())) s.erase(s.begin());
    while (!s.empty() && isSpace(s.back())) s.pop_back();
    return s;
}

std::wstring ToLower(std::wstring s) {
    for (auto& c : s) c = static_cast<wchar_t>(towlower(c));
    return s;
}

std::string WideToUtf8(const std::wstring& w) {
    if (w.empty()) return {};
    int len = WideCharToMultiByte(CP_UTF8, 0, w.data(),
                                  static_cast<int>(w.size()), nullptr, 0,
                                  nullptr, nullptr);
    if (len <= 0) return {};
    std::string out(static_cast<size_t>(len), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()),
                        out.data(), len, nullptr, nullptr);
    return out;
}

std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, s.data(),
                                  static_cast<int>(s.size()), nullptr, 0);
    if (len <= 0) return {};
    std::wstring out(static_cast<size_t>(len), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.data(), static_cast<int>(s.size()),
                        out.data(), len);
    return out;
}

COLORREF ParseHexColor(const std::wstring& hex, COLORREF fallback) {
    std::wstring s = Trim(hex);
    if (!s.empty() && s[0] == L'#') s.erase(s.begin());
    if (s.size() == 8) s = s.substr(2);
    if (s.size() != 6) return fallback;
    wchar_t* end = nullptr;
    unsigned long val = wcstoul(s.c_str(), &end, 16);
    if (!end || *end != L'\0') return fallback;
    BYTE r = static_cast<BYTE>((val >> 16) & 0xFF);
    BYTE g = static_cast<BYTE>((val >> 8) & 0xFF);
    BYTE b = static_cast<BYTE>(val & 0xFF);
    return RGB(r, g, b);
}

std::wstring ExpandEnvPath(const std::wstring& raw) {
    if (raw.empty()) return {};
    DWORD needed = ExpandEnvironmentStringsW(raw.c_str(), nullptr, 0);
    if (needed == 0) return raw;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(raw.c_str(), out.data(), needed);
    if (written == 0) return raw;
    if (!out.empty() && out.back() == L'\0') out.pop_back();
    return out;
}

bool EnsureDirectoryExists(const std::wstring& dir) {
    if (dir.empty()) return false;
    int res = SHCreateDirectoryExW(nullptr, dir.c_str(), nullptr);
    return res == ERROR_SUCCESS || res == ERROR_ALREADY_EXISTS ||
           res == ERROR_FILE_EXISTS;
}

std::wstring RandomAlphaNum(size_t count) {
    static constexpr wchar_t kChars[] =
        L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<size_t> dist(0, 61);
    std::wstring out;
    out.reserve(count);
    for (size_t i = 0; i < count; ++i) {
        out.push_back(kChars[dist(rng)]);
    }
    return out;
}

std::wstring SanitizeFilenamePart(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (wchar_t c : s) {
        if (c < 32 || c == L'<' || c == L'>' || c == L':' || c == L'"' ||
            c == L'/' || c == L'\\' || c == L'|' || c == L'?' || c == L'*') {
            continue;
        }
        out.push_back(c);
    }
    while (!out.empty() && (out.back() == L'.' || out.back() == L' ')) {
        out.pop_back();
    }
    if (out.size() > 40) out.resize(40);
    return out.empty() ? L"Blink" : out;
}

std::wstring GetForegroundProcessStem() {
    HWND fg = GetForegroundWindow();
    if (!fg) return L"Blink";
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (!pid) return L"Blink";
    HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!proc) return L"Blink";
    wchar_t path[MAX_PATH * 2]{};
    DWORD size = static_cast<DWORD>(std::size(path));
    std::wstring stem = L"Blink";
    if (QueryFullProcessImageNameW(proc, 0, path, &size)) {
        const wchar_t* file = PathFindFileNameW(path);
        if (file && *file) {
            std::wstring name(file);
            size_t dot = name.rfind(L'.');
            if (dot != std::wstring::npos) name.resize(dot);
            stem = SanitizeFilenamePart(name);
        }
    }
    CloseHandle(proc);
    return stem;
}

std::wstring BuildOutputFilePath(const ModSettings& cfg,
                                 const std::wstring& processName,
                                 const std::wstring& ext) {
    std::wstring base = ExpandEnvPath(cfg.saveDirectory);
    if (base.empty()) {
        PWSTR picPath = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Pictures, 0, nullptr,
                                           &picPath)) &&
            picPath) {
            base = std::wstring(picPath) + L"\\Blink";
            CoTaskMemFree(picPath);
        } else {
            base = L"C:\\Blink";
        }
    }
    while (!base.empty() && (base.back() == L'\\' || base.back() == L'/')) {
        base.pop_back();
    }

    SYSTEMTIME st{};
    GetLocalTime(&st);
    std::wstring folder = base;
    if (cfg.subfolderPattern == L"YYYY-MM") {
        wchar_t sub[32];
        swprintf_s(sub, L"%04u-%02u", st.wYear, st.wMonth);
        folder += L"\\";
        folder += sub;
    } else if (cfg.subfolderPattern == L"YYYY-MM-DD") {
        wchar_t sub[32];
        swprintf_s(sub, L"%04u-%02u-%02u", st.wYear, st.wMonth, st.wDay);
        folder += L"\\";
        folder += sub;
    }
    EnsureDirectoryExists(folder);

    std::wstring prefix;
    if (cfg.filenamePrefix == L"blink") {
        prefix = L"Blink";
    } else if (cfg.filenamePrefix == L"timestamp") {
        wchar_t ts[32];
        swprintf_s(ts, L"%04u%02u%02u_%02u%02u%02u", st.wYear, st.wMonth,
                   st.wDay, st.wHour, st.wMinute, st.wSecond);
        prefix = ts;
    } else {
        prefix = SanitizeFilenamePart(processName);
    }
    const size_t randLen = (cfg.filenamePrefix == L"timestamp") ? 4 : 10;
    for (int attempt = 0; attempt < 8; ++attempt) {
        std::wstring candidate = folder + L"\\" + prefix + L"_" +
                                 RandomAlphaNum(randLen) + L"." + ext;
        if (GetFileAttributesW(candidate.c_str()) == INVALID_FILE_ATTRIBUTES) {
            return candidate;
        }
    }
    return folder + L"\\" + prefix + L"_" + RandomAlphaNum(14) + L"." + ext;
}

void ApplyRoundedWindowCorners(HWND hwnd) {
    const DWORD pref = 2;  // DWMWCP_ROUND
    DwmSetWindowAttribute(hwnd, 33 /*DWMWA_WINDOW_CORNER_PREFERENCE*/, &pref,
                          sizeof(pref));
    const BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &dark,
                          sizeof(dark));
}

std::wstring GetSettingStr(PCWSTR name, PCWSTR fallback = L"") {
    auto val = WindhawkUtils::StringSetting::make(name);
    std::wstring out = val.get();
    return out.empty() ? std::wstring(fallback) : out;
}

std::wstring GetSettingStrRaw(PCWSTR name) {
    auto val = WindhawkUtils::StringSetting::make(name);
    return val.get();
}

void LoadModSettings() {
    ModSettings s;
    s.regionHotkey = Trim(GetSettingStrRaw(L"regionHotkey"));
    s.gifHotkey = Trim(GetSettingStrRaw(L"gifHotkey"));
    s.fullscreenHotkey = Trim(GetSettingStrRaw(L"fullscreenHotkey"));
    s.activeWindowHotkey = Trim(GetSettingStrRaw(L"activeWindowHotkey"));

    s.saveDirectory =
        GetSettingStr(L"saveDirectory", L"%USERPROFILE%\\Pictures\\Blink");
    s.subfolderPattern = GetSettingStr(L"subfolderPattern", L"YYYY-MM");
    s.filenamePrefix = GetSettingStr(L"image.filenamePrefix", L"activeApp");

    s.copyToClipboard = Wh_GetIntSetting(L"copyToClipboard") != 0;
    s.saveToFile = Wh_GetIntSetting(L"saveToFile") != 0;
    s.autoUseJpeg = Wh_GetIntSetting(L"image.autoUseJpeg") != 0;
    s.autoUseJpegSizeKB =
        (std::max)(64, Wh_GetIntSetting(L"image.autoUseJpegSizeKB"));
    s.jpegQuality = std::clamp(Wh_GetIntSetting(L"image.jpegQuality"), 1, 100);

    s.quickCapture = Wh_GetIntSetting(L"quickCapture") != 0;
    s.detectWindows = Wh_GetIntSetting(L"detectWindows") != 0;
    s.backgroundDimStrength =
        std::clamp(Wh_GetIntSetting(L"overlay.backgroundDimStrength"), 0, 90);
    s.accentColor = ParseHexColor(
        GetSettingStr(L"overlay.accentColorHex", L"#FFFFFF"),
        RGB(255, 255, 255));
    s.showCursor = Wh_GetIntSetting(L"overlay.showCursor") != 0;
    s.showInfo = Wh_GetIntSetting(L"overlay.showInfo") != 0;
    s.showCrosshair = Wh_GetIntSetting(L"overlay.showCrosshair") != 0;
    s.showMagnifier = Wh_GetIntSetting(L"overlay.showMagnifier") != 0;

    s.showToast = Wh_GetIntSetting(L"showToast") != 0;
    s.toastPlacement = GetSettingStr(L"toastPlacement", L"TopRight");
    s.toastDurationMs =
        std::clamp(Wh_GetIntSetting(L"toast.durationMs"), 500, 30000);
    s.toastFadeMs = std::clamp(Wh_GetIntSetting(L"toast.fadeMs"), 100, 5000);
    s.toastHideFilename = Wh_GetIntSetting(L"toast.hideFilename") != 0;

    s.ocrLanguage = Trim(GetSettingStr(L"ocr.language", L"auto"));

    s.uploadProvider = ToLower(GetSettingStr(L"upload.provider", L"disabled"));
    s.imgurClientId = Trim(GetSettingStrRaw(L"upload.imgurClientId"));
    s.customUploadUrl = Trim(GetSettingStrRaw(L"upload.customUrl"));
    s.customUploadField = Trim(GetSettingStr(L"upload.customField", L"file"));
    if (s.customUploadField.empty()) s.customUploadField = L"file";

    s.gifFps = std::clamp(Wh_GetIntSetting(L"gif.fps"), 5, 30);
    s.gifMaxSeconds = std::clamp(Wh_GetIntSetting(L"gif.maxSeconds"), 3, 300);
    s.ffmpegPath = Trim(GetSettingStrRaw(L"gif.ffmpegPath"));

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = std::move(s);
}

// ============================================================================
// Hotkey String Parser
// ============================================================================

bool ParseHotkeyString(const std::wstring& raw, UINT& outMods, UINT& outVk) {
    outMods = 0;
    outVk = 0;
    std::wstring s = Trim(raw);
    if (s.empty()) return false;

    size_t start = 0;
    std::vector<std::wstring> tokens;
    while (start < s.size()) {
        size_t plus = s.find(L'+', start);
        if (plus == std::wstring::npos) {
            tokens.push_back(Trim(s.substr(start)));
            break;
        }
        tokens.push_back(Trim(s.substr(start, plus - start)));
        start = plus + 1;
    }

    for (const auto& tokRaw : tokens) {
        std::wstring tok = ToLower(tokRaw);
        if (tok.empty()) continue;
        if (tok == L"ctrl" || tok == L"control") {
            outMods |= MOD_CONTROL;
        } else if (tok == L"alt") {
            outMods |= MOD_ALT;
        } else if (tok == L"shift") {
            outMods |= MOD_SHIFT;
        } else if (tok == L"win" || tok == L"super") {
            outMods |= MOD_WIN;
        } else if (tok == L"printscreen" || tok == L"prtsc" ||
                   tok == L"snapshot" || tok == L"prtscr") {
            outVk = VK_SNAPSHOT;
        } else if (tok == L"insert" || tok == L"ins") {
            outVk = VK_INSERT;
        } else if (tok == L"delete" || tok == L"del") {
            outVk = VK_DELETE;
        } else if (tok == L"home") {
            outVk = VK_HOME;
        } else if (tok == L"end") {
            outVk = VK_END;
        } else if (tok == L"pageup" || tok == L"pgup") {
            outVk = VK_PRIOR;
        } else if (tok == L"pagedown" || tok == L"pgdn") {
            outVk = VK_NEXT;
        } else if (tok == L"pause" || tok == L"break") {
            outVk = VK_PAUSE;
        } else if (tok == L"scrolllock") {
            outVk = VK_SCROLL;
        } else if (tok == L"space") {
            outVk = VK_SPACE;
        } else if (tok == L"tab") {
            outVk = VK_TAB;
        } else if (tok.size() >= 2 && tok[0] == L'f' && iswdigit(tok[1])) {
            int fnum = _wtoi(tok.c_str() + 1);
            if (fnum >= 1 && fnum <= 24) {
                outVk = static_cast<UINT>(VK_F1 + (fnum - 1));
            }
        } else if (tok.size() == 1) {
            wchar_t c = static_cast<wchar_t>(towupper(tok[0]));
            if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
                outVk = static_cast<UINT>(c);
            } else {
                SHORT vk = VkKeyScanW(tok[0]);
                if (vk != -1) outVk = static_cast<UINT>(vk & 0xFF);
            }
        } else if (tok.rfind(L"0x", 0) == 0) {
            outVk = static_cast<UINT>(wcstoul(tok.c_str() + 2, nullptr, 16));
        }
    }

    if (outVk == 0) return false;
    outMods |= MOD_NOREPEAT;
    return true;
}

// ============================================================================
// Screen Capture & Image Manipulation
// ============================================================================

std::shared_ptr<BgraImage> CaptureScreenRect(int x,
                                             int y,
                                             int w,
                                             int h,
                                             bool includeCursor,
                                             bool captureLayered = true) {
    if (w <= 0 || h <= 0) return nullptr;

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return nullptr;

    HDC memDc = CreateCompatibleDC(screenDc);
    if (!memDc) {
        ReleaseDC(nullptr, screenDc);
        return nullptr;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;  // top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HBITMAP dib =
        CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!dib || !bits) {
        if (dib) DeleteObject(dib);
        DeleteDC(memDc);
        ReleaseDC(nullptr, screenDc);
        return nullptr;
    }

    HGDIOBJ oldBmp = SelectObject(memDc, dib);
    DWORD rop = captureLayered ? (SRCCOPY | CAPTUREBLT) : SRCCOPY;
    BitBlt(memDc, 0, 0, w, h, screenDc, x, y, rop);

    if (includeCursor) {
        CURSORINFO ci{};
        ci.cbSize = sizeof(ci);
        if (GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING) && ci.hCursor) {
            ICONINFO ii{};
            if (GetIconInfo(ci.hCursor, &ii)) {
                int cx = ci.ptScreenPos.x - x - static_cast<int>(ii.xHotspot);
                int cy = ci.ptScreenPos.y - y - static_cast<int>(ii.yHotspot);
                DrawIconEx(memDc, cx, cy, ci.hCursor, 0, 0, 0, nullptr,
                           DI_NORMAL);
                if (ii.hbmMask) DeleteObject(ii.hbmMask);
                if (ii.hbmColor) DeleteObject(ii.hbmColor);
            }
        }
    }

    auto img = std::make_shared<BgraImage>();
    img->width = w;
    img->height = h;
    const size_t totalBytes =
        static_cast<size_t>(w) * static_cast<size_t>(h) * 4;
    img->pixels.resize(totalBytes);
    std::memcpy(img->pixels.data(), bits, totalBytes);
    for (size_t i = 3; i < totalBytes; i += 4) {
        img->pixels[i] = 255;
    }

    SelectObject(memDc, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
    return img;
}

std::shared_ptr<BgraImage> CropRawBgra(const uint8_t* srcPixels,
                                       int srcW,
                                       int srcH,
                                       int rx,
                                       int ry,
                                       int rw,
                                       int rh) {
    if (!srcPixels || srcW <= 0 || srcH <= 0) return nullptr;
    int x0 = std::clamp(rx, 0, srcW);
    int y0 = std::clamp(ry, 0, srcH);
    int x1 = std::clamp(rx + rw, 0, srcW);
    int y1 = std::clamp(ry + rh, 0, srcH);
    int cw = x1 - x0;
    int ch = y1 - y0;
    if (cw <= 0 || ch <= 0) return nullptr;

    auto out = std::make_shared<BgraImage>();
    out->width = cw;
    out->height = ch;
    out->pixels.resize(static_cast<size_t>(cw) * static_cast<size_t>(ch) * 4);
    const size_t srcStride = static_cast<size_t>(srcW) * 4;
    const size_t dstStride = static_cast<size_t>(cw) * 4;
    for (int row = 0; row < ch; ++row) {
        std::memcpy(out->pixels.data() + static_cast<size_t>(row) * dstStride,
                    srcPixels + static_cast<size_t>(y0 + row) * srcStride +
                        static_cast<size_t>(x0) * 4,
                    dstStride);
    }
    return out;
}

struct WindowEnumCtx {
    std::vector<RECT> rects;
};

BOOL CALLBACK EnumVisibleWindowsProc(HWND hwnd, LPARAM lp) {
    auto* c = reinterpret_cast<WindowEnumCtx*>(lp);
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) return TRUE;

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) return TRUE;
    if ((exStyle & WS_EX_LAYERED) && !(exStyle & WS_EX_APPWINDOW)) {
        BYTE alpha = 255;
        DWORD flags = 0;
        if (GetLayeredWindowAttributes(hwnd, nullptr, &alpha, &flags) &&
            (flags & LWA_ALPHA) && alpha == 0) {
            return TRUE;
        }
    }

    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked,
                                        sizeof(cloaked))) &&
        cloaked != 0) {
        return TRUE;
    }

    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, 64);
    if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
        wcscmp(cls, kClassOverlay) == 0 || wcscmp(cls, kClassToast) == 0 ||
        wcscmp(cls, kClassRecBorder) == 0 ||
        wcscmp(cls, kClassRecControls) == 0) {
        return TRUE;
    }

    RECT rc{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &rc,
                                     sizeof(rc)))) {
        GetWindowRect(hwnd, &rc);
    }
    if (rc.right - rc.left >= 16 && rc.bottom - rc.top >= 16) {
        c->rects.push_back(rc);
    }
    return TRUE;
}

std::vector<RECT> EnumerateVisibleWindows() {
    WindowEnumCtx ctx;
    EnumWindows(EnumVisibleWindowsProc, reinterpret_cast<LPARAM>(&ctx));
    return ctx.rects;
}

// ============================================================================
// WIC Encoding (PNG / JPEG)
// ============================================================================

bool EncodeImageToMemory(const BgraImage& img,
                         const GUID& containerFormat,
                         int jpegQuality,
                         std::vector<uint8_t>& outBytes) {
    outBytes.clear();
    if (!img.Valid()) return false;

    ComPtr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)))) {
        return false;
    }

    ComPtr<IStream> memStream;
    if (FAILED(CreateStreamOnHGlobal(nullptr, TRUE, &memStream))) return false;

    ComPtr<IWICBitmapEncoder> encoder;
    if (FAILED(factory->CreateEncoder(containerFormat, nullptr, &encoder))) {
        return false;
    }
    if (FAILED(encoder->Initialize(memStream.Get(), WICBitmapEncoderNoCache))) {
        return false;
    }

    ComPtr<IWICBitmapFrameEncode> frame;
    ComPtr<IPropertyBag2> props;
    if (FAILED(encoder->CreateNewFrame(&frame, &props))) return false;

    if (IsEqualGUID(containerFormat, GUID_ContainerFormatJpeg) && props) {
        PROPBAG2 opt{};
        opt.pstrName = const_cast<LPOLESTR>(L"ImageQuality");
        VARIANT var;
        VariantInit(&var);
        var.vt = VT_R4;
        var.fltVal = std::clamp(jpegQuality, 1, 100) / 100.0f;
        props->Write(1, &opt, &var);
    }

    if (FAILED(frame->Initialize(props.Get()))) return false;
    if (FAILED(frame->SetSize(static_cast<UINT>(img.width),
                              static_cast<UINT>(img.height)))) {
        return false;
    }

    WICPixelFormatGUID pf = GUID_WICPixelFormat32bppBGRA;
    if (FAILED(frame->SetPixelFormat(&pf))) return false;

    const UINT stride = static_cast<UINT>(img.width * 4);
    const UINT bufSize = static_cast<UINT>(img.pixels.size());
    if (FAILED(frame->WritePixels(static_cast<UINT>(img.height), stride,
                                  bufSize,
                                  const_cast<BYTE*>(img.pixels.data())))) {
        return false;
    }
    if (FAILED(frame->Commit())) return false;
    if (FAILED(encoder->Commit())) return false;

    STATSTG stat{};
    if (FAILED(memStream->Stat(&stat, STATFLAG_NONAME))) return false;
    size_t sz = static_cast<size_t>(stat.cbSize.QuadPart);
    if (sz == 0) return false;

    LARGE_INTEGER zero{};
    memStream->Seek(zero, STREAM_SEEK_SET, nullptr);
    outBytes.resize(sz);
    ULONG readBytes = 0;
    if (FAILED(memStream->Read(outBytes.data(), static_cast<ULONG>(sz),
                               &readBytes))) {
        outBytes.clear();
        return false;
    }
    outBytes.resize(readBytes);
    return !outBytes.empty();
}

bool WriteBytesToFile(const std::wstring& path,
                      const std::vector<uint8_t>& bytes) {
    HANDLE hf = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hf == INVALID_HANDLE_VALUE) return false;
    DWORD written = 0;
    BOOL ok = WriteFile(hf, bytes.data(), static_cast<DWORD>(bytes.size()),
                        &written, nullptr);
    CloseHandle(hf);
    return ok && written == bytes.size();
}

// ============================================================================
// Clipboard Helpers
// ============================================================================

bool OpenClipboardWithRetry(HWND owner) {
    for (int attempt = 0; attempt < 8; ++attempt) {
        if (OpenClipboard(owner)) return true;
        Sleep(20);
    }
    return false;
}

bool CopyImageToClipboard(const BgraImage& img,
                          const std::vector<uint8_t>& pngBytes) {
    if (!img.Valid()) return false;
    if (!OpenClipboardWithRetry(nullptr)) return false;
    EmptyClipboard();

    const int w = img.width;
    const int h = img.height;
    const size_t rowBytes = ((static_cast<size_t>(w) * 3) + 3) & ~size_t(3);
    const size_t pixelBytes = rowBytes * static_cast<size_t>(h);
    const size_t dibTotal = sizeof(BITMAPINFOHEADER) + pixelBytes;

    if (HGLOBAL hDib = GlobalAlloc(GMEM_MOVEABLE, dibTotal)) {
        if (auto* dst = static_cast<uint8_t*>(GlobalLock(hDib))) {
            auto* bih = reinterpret_cast<BITMAPINFOHEADER*>(dst);
            std::memset(bih, 0, sizeof(BITMAPINFOHEADER));
            bih->biSize = sizeof(BITMAPINFOHEADER);
            bih->biWidth = w;
            bih->biHeight = h;  // bottom-up
            bih->biPlanes = 1;
            bih->biBitCount = 24;
            bih->biCompression = BI_RGB;
            bih->biSizeImage = static_cast<DWORD>(pixelBytes);

            uint8_t* dstPixels = dst + sizeof(BITMAPINFOHEADER);
            for (int y = 0; y < h; ++y) {
                const uint8_t* srcRow =
                    img.pixels.data() +
                    static_cast<size_t>(h - 1 - y) * static_cast<size_t>(w) * 4;
                uint8_t* dstRow = dstPixels + static_cast<size_t>(y) * rowBytes;
                for (int x = 0; x < w; ++x) {
                    dstRow[x * 3 + 0] = srcRow[x * 4 + 0];
                    dstRow[x * 3 + 1] = srcRow[x * 4 + 1];
                    dstRow[x * 3 + 2] = srcRow[x * 4 + 2];
                }
            }
            GlobalUnlock(hDib);
            if (!SetClipboardData(CF_DIB, hDib)) GlobalFree(hDib);
        } else {
            GlobalFree(hDib);
        }
    }

    if (g_cfPng != 0 && !pngBytes.empty()) {
        if (HGLOBAL hPng = GlobalAlloc(GMEM_MOVEABLE, pngBytes.size())) {
            if (void* ptr = GlobalLock(hPng)) {
                std::memcpy(ptr, pngBytes.data(), pngBytes.size());
                GlobalUnlock(hPng);
                if (!SetClipboardData(g_cfPng, hPng)) GlobalFree(hPng);
            } else {
                GlobalFree(hPng);
            }
        }
    }

    CloseClipboard();
    return true;
}

bool CopyTextToClipboard(const std::wstring& text) {
    if (!OpenClipboardWithRetry(nullptr)) return false;
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    if (HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes)) {
        if (void* ptr = GlobalLock(hMem)) {
            std::memcpy(ptr, text.c_str(), bytes);
            GlobalUnlock(hMem);
            if (!SetClipboardData(CF_UNICODETEXT, hMem)) GlobalFree(hMem);
        } else {
            GlobalFree(hMem);
        }
    }
    CloseClipboard();
    return true;
}

bool CopyFileToClipboard(const std::wstring& filePath) {
    if (filePath.empty()) return false;

    std::vector<uint8_t> rawGifBytes;
    if (ToLower(filePath).ends_with(L".gif")) {
        HANDLE hf = CreateFileW(filePath.c_str(), GENERIC_READ, FILE_SHARE_READ,
                                nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                                nullptr);
        if (hf != INVALID_HANDLE_VALUE) {
            LARGE_INTEGER sz{};
            if (GetFileSizeEx(hf, &sz) && sz.QuadPart > 0 &&
                sz.QuadPart <= 50LL * 1024 * 1024) {
                rawGifBytes.resize(static_cast<size_t>(sz.QuadPart));
                DWORD read = 0;
                ReadFile(hf, rawGifBytes.data(),
                         static_cast<DWORD>(rawGifBytes.size()), &read,
                         nullptr);
                rawGifBytes.resize(read);
            }
            CloseHandle(hf);
        }
    }

    if (!OpenClipboardWithRetry(nullptr)) return false;
    EmptyClipboard();

    const size_t bytes =
        sizeof(DROPFILES) + (filePath.size() + 2) * sizeof(wchar_t);
    if (HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, bytes)) {
        if (auto* df = static_cast<DROPFILES*>(GlobalLock(hMem))) {
            df->pFiles = sizeof(DROPFILES);
            df->fWide = TRUE;
            auto* dst = reinterpret_cast<wchar_t*>(
                reinterpret_cast<uint8_t*>(df) + sizeof(DROPFILES));
            std::memcpy(dst, filePath.c_str(),
                        filePath.size() * sizeof(wchar_t));
            GlobalUnlock(hMem);
            if (!SetClipboardData(CF_HDROP, hMem)) GlobalFree(hMem);
        } else {
            GlobalFree(hMem);
        }
    }

    static UINT cfDropEffect =
        RegisterClipboardFormatW(CFSTR_PREFERREDDROPEFFECT);
    if (cfDropEffect != 0) {
        if (HGLOBAL hEff = GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD))) {
            if (auto* eff = static_cast<DWORD*>(GlobalLock(hEff))) {
                *eff = DROPEFFECT_COPY;
                GlobalUnlock(hEff);
                if (!SetClipboardData(cfDropEffect, hEff)) GlobalFree(hEff);
            } else {
                GlobalFree(hEff);
            }
        }
    }

    static UINT cfGif = RegisterClipboardFormatW(L"GIF");
    if (cfGif != 0 && !rawGifBytes.empty()) {
        if (HGLOBAL hGif = GlobalAlloc(GMEM_MOVEABLE, rawGifBytes.size())) {
            if (void* ptr = GlobalLock(hGif)) {
                std::memcpy(ptr, rawGifBytes.data(), rawGifBytes.size());
                GlobalUnlock(hGif);
                if (!SetClipboardData(cfGif, hGif)) GlobalFree(hGif);
            } else {
                GlobalFree(hGif);
            }
        }
    }

    CloseClipboard();
    return true;
}

void OpenFolderAndSelectFile(const std::wstring& filePath) {
    if (filePath.empty()) return;
    PIDLIST_ABSOLUTE pidl = ILCreateFromPathW(filePath.c_str());
    if (pidl) {
        SHOpenFolderAndSelectItems(pidl, 0, nullptr, 0);
        ILFree(pidl);
    } else {
        std::wstring dir = filePath;
        size_t slash = dir.find_last_of(L"\\/");
        if (slash != std::wstring::npos) dir.resize(slash);
        ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr,
                      SW_SHOWNORMAL);
    }
}

// ============================================================================
// GDI+ Helpers
// ============================================================================

std::unique_ptr<Gdiplus::Bitmap> CreateGdiplusBitmapFromBgra(
    const BgraImage& img) {
    if (!img.Valid()) return nullptr;
    auto bmp = std::make_unique<Gdiplus::Bitmap>(img.width, img.height,
                                                 PixelFormat32bppARGB);
    if (bmp->GetLastStatus() != Gdiplus::Ok) return nullptr;
    Gdiplus::Rect rc(0, 0, img.width, img.height);
    Gdiplus::BitmapData bd{};
    if (bmp->LockBits(&rc, Gdiplus::ImageLockModeWrite, PixelFormat32bppARGB,
                      &bd) != Gdiplus::Ok) {
        return nullptr;
    }
    const size_t rowBytes = static_cast<size_t>(img.width) * 4;
    for (int y = 0; y < img.height; ++y) {
        std::memcpy(static_cast<uint8_t*>(bd.Scan0) +
                        static_cast<size_t>(y) * static_cast<size_t>(bd.Stride),
                    img.pixels.data() + static_cast<size_t>(y) * rowBytes,
                    rowBytes);
    }
    bmp->UnlockBits(&bd);
    return bmp;
}

void AddRoundedRectPath(Gdiplus::GraphicsPath& path,
                        float x,
                        float y,
                        float w,
                        float h,
                        float r) {
    float d = r * 2.0f;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d <= 0.0f) {
        path.AddRectangle(Gdiplus::RectF(x, y, w, h));
        return;
    }
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

void PostStatusToast(const std::wstring& title,
                     const std::wstring& subtitle,
                     const std::wstring& clickUrl = L"",
                     bool isError = false) {
    if (!g_hostWnd || g_stopping.load()) return;
    auto* payload = new StatusToastPayload{title, subtitle, clickUrl, isError};
    if (!PostMessageW(g_hostWnd, kMsgShowStatusToast, 0,
                      reinterpret_cast<LPARAM>(payload))) {
        delete payload;
    }
}

// ============================================================================
// Native WinRT OCR (Windows.Media.Ocr)
// ============================================================================

void RunOcrAsync(std::shared_ptr<BgraImage> img, std::wstring languageTag) {
    if (!img || !img->Valid() || g_stopping.load()) return;
    LaunchTrackedBgThread([img = std::move(img),
                           languageTag = std::move(languageTag)]() {
        bool apartmentInit = false;
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            apartmentInit = true;
        } catch (...) {
        }
        struct ApartmentGuard {
            bool active;
            ~ApartmentGuard() {
                if (active) winrt::uninit_apartment();
            }
        } guard{apartmentInit};

        if (g_stopping.load()) return;

        try {
            // Upscale 2x for small/medium captures to improve OCR accuracy
            const BgraImage* src = img.get();
            std::shared_ptr<BgraImage> scaled;
            if (src->width <= 1920 && src->height <= 1080) {
                int sw = src->width * 2;
                int sh = src->height * 2;
                auto bmp = CreateGdiplusBitmapFromBgra(*src);
                if (bmp) {
                    Gdiplus::Bitmap dstBmp(sw, sh, PixelFormat32bppARGB);
                    Gdiplus::Graphics g(&dstBmp);
                    g.SetInterpolationMode(
                        Gdiplus::InterpolationModeHighQualityBicubic);
                    g.DrawImage(bmp.get(), 0, 0, sw, sh);

                    Gdiplus::Rect rc(0, 0, sw, sh);
                    Gdiplus::BitmapData bd{};
                    if (dstBmp.LockBits(&rc, Gdiplus::ImageLockModeRead,
                                        PixelFormat32bppARGB,
                                        &bd) == Gdiplus::Ok) {
                        scaled = std::make_shared<BgraImage>();
                        scaled->width = sw;
                        scaled->height = sh;
                        scaled->pixels.resize(static_cast<size_t>(sw) *
                                              static_cast<size_t>(sh) * 4);
                        const size_t rowBytes = static_cast<size_t>(sw) * 4;
                        for (int y = 0; y < sh; ++y) {
                            std::memcpy(
                                scaled->pixels.data() +
                                    static_cast<size_t>(y) * rowBytes,
                                static_cast<const uint8_t*>(bd.Scan0) +
                                    static_cast<size_t>(y) *
                                        static_cast<size_t>(bd.Stride),
                                rowBytes);
                        }
                        dstBmp.UnlockBits(&bd);
                        src = scaled.get();
                    }
                }
            }

            if (g_stopping.load()) return;

            winrt::Windows::Storage::Streams::DataWriter writer;
            writer.WriteBytes(winrt::array_view<const uint8_t>(
                src->pixels.data(),
                src->pixels.data() + src->pixels.size()));
            auto ibuf = writer.DetachBuffer();

            auto softwareBitmap =
                winrt::Windows::Graphics::Imaging::SoftwareBitmap::
                    CreateCopyFromBuffer(
                        ibuf,
                        winrt::Windows::Graphics::Imaging::BitmapPixelFormat::
                            Bgra8,
                        src->width, src->height,
                        winrt::Windows::Graphics::Imaging::BitmapAlphaMode::
                            Premultiplied);

            winrt::Windows::Media::Ocr::OcrEngine engine{nullptr};
            if (!languageTag.empty() && ToLower(languageTag) != L"auto") {
                try {
                    winrt::Windows::Globalization::Language lang(languageTag);
                    engine = winrt::Windows::Media::Ocr::OcrEngine::
                        TryCreateFromLanguage(lang);
                } catch (...) {
                }
            }
            if (!engine) {
                engine = winrt::Windows::Media::Ocr::OcrEngine::
                    TryCreateFromUserProfileLanguages();
            }
            if (!engine) {
                PostStatusToast(L"OCR Failed",
                                L"No Windows OCR language pack available.", L"",
                                true);
                return;
            }

            auto result = engine.RecognizeAsync(softwareBitmap).get();
            if (g_stopping.load()) return;

            std::wstring text;
            for (const auto& line : result.Lines()) {
                if (!text.empty()) text += L"\r\n";
                text += line.Text().c_str();
            }
            text = Trim(text);

            if (text.empty()) {
                PostStatusToast(L"OCR", L"No text detected in screenshot.");
                return;
            }

            CopyTextToClipboard(text);
            std::wstring preview = text;
            for (auto& ch : preview) {
                if (ch == L'\r' || ch == L'\n') ch = L' ';
            }
            if (preview.size() > 70) {
                preview.resize(67);
                preview += L"...";
            }
            PostStatusToast(L"OCR Text Copied", preview);
        } catch (const winrt::hresult_error& e) {
            if (!g_stopping.load()) {
                wchar_t msg[128];
                swprintf_s(msg, L"WinRT OCR error 0x%08X",
                           static_cast<unsigned>(e.code().value));
                PostStatusToast(L"OCR Failed", msg, L"", true);
            }
        } catch (...) {
            if (!g_stopping.load()) {
                PostStatusToast(L"OCR Failed", L"Unexpected OCR error.", L"",
                                true);
            }
        }
    });
}

// ============================================================================
// Native WinHTTP Image Uploader (Opt-in Only, Cancellable)
// ============================================================================

struct HttpResponse {
    DWORD statusCode = 0;
    std::string body;
};

HttpResponse WinHttpPostMultipart(
    const std::wstring& fullUrl,
    const std::vector<std::pair<std::wstring, std::wstring>>& extraHeaders,
    const std::vector<std::pair<std::string, std::string>>& formFields,
    const std::string& fileFieldName,
    const std::string& fileName,
    const std::string& contentType,
    const std::vector<uint8_t>& fileBytes) {
    HttpResponse resp;
    if (g_stopping.load()) return resp;

    URL_COMPONENTS uc{};
    uc.dwStructSize = sizeof(uc);
    wchar_t hostBuf[256]{};
    wchar_t pathBuf[1024]{};
    uc.lpszHostName = hostBuf;
    uc.dwHostNameLength = static_cast<DWORD>(std::size(hostBuf));
    uc.lpszUrlPath = pathBuf;
    uc.dwUrlPathLength = static_cast<DWORD>(std::size(pathBuf));

    if (!WinHttpCrackUrl(fullUrl.c_str(), static_cast<DWORD>(fullUrl.size()), 0,
                         &uc)) {
        return resp;
    }

    HINTERNET hSession = WinHttpOpen(L"BlinkScreenshot/1.0",
                                     WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return resp;

    HINTERNET hConnect = WinHttpConnect(hSession, uc.lpszHostName, uc.nPort, 0);
    if (!hConnect) {
        WinHttpCloseHandle(hSession);
        return resp;
    }

    DWORD flags =
        (uc.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    HINTERNET hRequest =
        WinHttpOpenRequest(hConnect, L"POST", uc.lpszUrlPath, nullptr,
                           WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                           flags);
    if (!hRequest) {
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return resp;
    }

    // Track request handle so shutdown can cancel it immediately
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        if (g_stopping.load()) {
            WinHttpCloseHandle(hRequest);
            WinHttpCloseHandle(hConnect);
            WinHttpCloseHandle(hSession);
            return resp;
        }
        g_activeHttpHandles.push_back(hRequest);
    }

    const std::string boundary = "----BlinkUploadBoundary7MA4YWxkTrZu0gW";
    std::vector<uint8_t> body;
    auto appendStr = [&](const std::string& s) {
        body.insert(body.end(), s.begin(), s.end());
    };

    for (const auto& [k, v] : formFields) {
        appendStr("--" + boundary + "\r\n");
        appendStr("Content-Disposition: form-data; name=\"" + k + "\"\r\n\r\n");
        appendStr(v + "\r\n");
    }

    appendStr("--" + boundary + "\r\n");
    appendStr("Content-Disposition: form-data; name=\"" + fileFieldName +
              "\"; filename=\"" + fileName + "\"\r\n");
    appendStr("Content-Type: " + contentType + "\r\n\r\n");
    body.insert(body.end(), fileBytes.begin(), fileBytes.end());
    appendStr("\r\n--" + boundary + "--\r\n");

    std::wstring headers = L"Content-Type: multipart/form-data; boundary=" +
                           Utf8ToWide(boundary) + L"\r\n";
    for (const auto& [hk, hv] : extraHeaders) {
        headers += hk + L": " + hv + L"\r\n";
    }

    WinHttpSetTimeouts(hRequest, 8000, 10000, 20000, 20000);
    if (!g_stopping.load() &&
        WinHttpSendRequest(hRequest, headers.c_str(),
                           static_cast<DWORD>(headers.size()), body.data(),
                           static_cast<DWORD>(body.size()),
                           static_cast<DWORD>(body.size()), 0) &&
        WinHttpReceiveResponse(hRequest, nullptr)) {
        DWORD statusSize = sizeof(resp.statusCode);
        WinHttpQueryHeaders(hRequest,
                            WINHTTP_QUERY_STATUS_CODE |
                                WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &resp.statusCode,
                            &statusSize, WINHTTP_NO_HEADER_INDEX);

        DWORD avail = 0;
        while (!g_stopping.load() &&
               WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0) {
            std::string chunk(avail, '\0');
            DWORD read = 0;
            if (WinHttpReadData(hRequest, chunk.data(), avail, &read) &&
                read > 0) {
                resp.body.append(chunk.data(), read);
            } else {
                break;
            }
        }
    }

    bool shouldCloseReq = false;
    {
        std::lock_guard<std::mutex> lock(g_httpMutex);
        auto it = std::find(g_activeHttpHandles.begin(),
                            g_activeHttpHandles.end(), hRequest);
        if (it != g_activeHttpHandles.end()) {
            g_activeHttpHandles.erase(it);
            shouldCloseReq = true;
        }
    }
    if (shouldCloseReq) WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return resp;
}

std::string ExtractJsonLink(const std::string& json) {
    for (const char* key : {"\"link\"", "\"url\""}) {
        size_t pos = json.find(key);
        if (pos == std::string::npos) continue;
        size_t colon = json.find(':', pos);
        if (colon == std::string::npos) continue;
        size_t q1 = json.find('"', colon + 1);
        if (q1 == std::string::npos) continue;
        size_t q2 = json.find('"', q1 + 1);
        if (q2 == std::string::npos) continue;
        std::string raw = json.substr(q1 + 1, q2 - q1 - 1);
        std::string unescaped;
        for (size_t i = 0; i < raw.size(); ++i) {
            if (raw[i] == '\\' && i + 1 < raw.size() && raw[i + 1] == '/') {
                unescaped.push_back('/');
                ++i;
            } else {
                unescaped.push_back(raw[i]);
            }
        }
        if (unescaped.rfind("http://", 0) == 0 ||
            unescaped.rfind("https://", 0) == 0) {
            return unescaped;
        }
    }
    return {};
}

void RunUploadAsync(CaptureArtifact artifact, ModSettings cfg) {
    if (cfg.uploadProvider == L"disabled" || g_stopping.load()) return;

    LaunchTrackedBgThread([artifact = std::move(artifact),
                           cfg = std::move(cfg)]() {
        CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        struct CoGuard {
            ~CoGuard() { CoUninitialize(); }
        } guard;

        if (g_stopping.load()) return;

        std::vector<uint8_t> bytes;
        std::string fileName = "Blink.png";
        std::string contentType = "image/png";

        if (!artifact.filePath.empty() &&
            GetFileAttributesW(artifact.filePath.c_str()) !=
                INVALID_FILE_ATTRIBUTES) {
            HANDLE hf = CreateFileW(artifact.filePath.c_str(), GENERIC_READ,
                                    FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
            if (hf != INVALID_HANDLE_VALUE) {
                LARGE_INTEGER sz{};
                if (GetFileSizeEx(hf, &sz) && sz.QuadPart > 0 &&
                    sz.QuadPart < 50LL * 1024 * 1024) {
                    bytes.resize(static_cast<size_t>(sz.QuadPart));
                    DWORD read = 0;
                    ReadFile(hf, bytes.data(), static_cast<DWORD>(bytes.size()),
                             &read, nullptr);
                    bytes.resize(read);
                }
                CloseHandle(hf);
            }
            const wchar_t* fn = PathFindFileNameW(artifact.filePath.c_str());
            if (fn && *fn) fileName = WideToUtf8(fn);
            std::wstring lower = ToLower(artifact.filePath);
            if (lower.ends_with(L".jpg") || lower.ends_with(L".jpeg")) {
                contentType = "image/jpeg";
            } else if (lower.ends_with(L".gif")) {
                contentType = "image/gif";
            }
        } else if (artifact.image && artifact.image->Valid()) {
            EncodeImageToMemory(*artifact.image, GUID_ContainerFormatPng, 90,
                                bytes);
        }

        if (bytes.empty() || g_stopping.load()) {
            if (!g_stopping.load()) {
                PostStatusToast(L"Upload Failed", L"No image data to upload.",
                                L"", true);
            }
            return;
        }

        HttpResponse resp;
        std::wstring resultUrl;

        if (cfg.uploadProvider == L"catbox") {
            resp = WinHttpPostMultipart(
                L"https://catbox.moe/user/api.php", {},
                {{"reqtype", "fileupload"}}, "fileToUpload", fileName,
                contentType, bytes);
            if (resp.statusCode >= 200 && resp.statusCode < 300) {
                std::wstring t = Trim(Utf8ToWide(resp.body));
                if (t.rfind(L"http://", 0) == 0 ||
                    t.rfind(L"https://", 0) == 0) {
                    resultUrl = t;
                }
            }
        } else if (cfg.uploadProvider == L"litterbox") {
            resp = WinHttpPostMultipart(
                L"https://litterbox.catbox.moe/resources/internals/api.php", {},
                {{"reqtype", "fileupload"}, {"time", "24h"}}, "fileToUpload",
                fileName, contentType, bytes);
            if (resp.statusCode >= 200 && resp.statusCode < 300) {
                std::wstring t = Trim(Utf8ToWide(resp.body));
                if (t.rfind(L"http://", 0) == 0 ||
                    t.rfind(L"https://", 0) == 0) {
                    resultUrl = t;
                }
            }
        } else if (cfg.uploadProvider == L"custom" &&
                   !cfg.customUploadUrl.empty()) {
            resp = WinHttpPostMultipart(
                cfg.customUploadUrl, {}, {}, WideToUtf8(cfg.customUploadField),
                fileName, contentType, bytes);
            if (resp.statusCode >= 200 && resp.statusCode < 300) {
                std::string url = ExtractJsonLink(resp.body);
                if (!url.empty()) {
                    resultUrl = Utf8ToWide(url);
                } else {
                    std::wstring t = Trim(Utf8ToWide(resp.body));
                    if (t.rfind(L"http://", 0) == 0 ||
                        t.rfind(L"https://", 0) == 0) {
                        resultUrl = t;
                    }
                }
            }
        } else if (cfg.uploadProvider == L"imgur") {
            if (cfg.imgurClientId.empty()) {
                PostStatusToast(L"Imgur Client ID Required",
                                L"Set upload.imgurClientId in Mod Settings.",
                                L"", true);
                return;
            }
            resp = WinHttpPostMultipart(
                L"https://api.imgur.com/3/image",
                {{L"Authorization", L"Client-ID " + cfg.imgurClientId}}, {},
                "image", fileName, contentType, bytes);
            if (resp.statusCode >= 200 && resp.statusCode < 300) {
                std::string url = ExtractJsonLink(resp.body);
                if (!url.empty()) resultUrl = Utf8ToWide(url);
            }
        }

        if (g_stopping.load()) return;

        if (!resultUrl.empty()) {
            CopyTextToClipboard(resultUrl);
            PostStatusToast(L"Uploaded & Copied URL", resultUrl, resultUrl,
                            false);
        } else {
            wchar_t err[128];
            swprintf_s(err, L"HTTP %lu from %s",
                       static_cast<unsigned long>(resp.statusCode),
                       cfg.uploadProvider.c_str());
            PostStatusToast(L"Upload Failed", err, L"", true);
        }
    });
}

// ============================================================================
// Process Captured Screenshot (Clipboard + Save + Toast)
// ============================================================================

void FinalizeScreenshot(std::shared_ptr<BgraImage> img,
                        std::wstring processName) {
    if (!img || !img->Valid()) return;
    ModSettings cfg = GetSettingsCopy();

    std::vector<uint8_t> pngBytes;
    if (cfg.copyToClipboard || cfg.saveToFile) {
        EncodeImageToMemory(*img, GUID_ContainerFormatPng, cfg.jpegQuality,
                            pngBytes);
    }

    if (cfg.copyToClipboard) {
        CopyImageToClipboard(*img, pngBytes);
    }

    std::wstring savedPath;
    if (cfg.saveToFile) {
        bool useJpeg = cfg.autoUseJpeg && !pngBytes.empty() &&
                       pngBytes.size() >
                           static_cast<size_t>(cfg.autoUseJpegSizeKB) * 1024;
        if (useJpeg) {
            std::vector<uint8_t> jpgBytes;
            if (EncodeImageToMemory(*img, GUID_ContainerFormatJpeg,
                                    cfg.jpegQuality, jpgBytes)) {
                savedPath = BuildOutputFilePath(cfg, processName, L"jpg");
                if (!WriteBytesToFile(savedPath, jpgBytes)) savedPath.clear();
            }
        }
        if (savedPath.empty() && !pngBytes.empty()) {
            savedPath = BuildOutputFilePath(cfg, processName, L"png");
            if (!WriteBytesToFile(savedPath, pngBytes)) savedPath.clear();
        }
    }

    if (cfg.showToast && g_hostWnd && !g_stopping.load()) {
        auto* art = new CaptureArtifact{std::move(img), std::move(savedPath)};
        if (!PostMessageW(g_hostWnd, kMsgShowCaptureToast, 0,
                          reinterpret_cast<LPARAM>(art))) {
            delete art;
        }
    }
}

// ============================================================================
// Pin to Screen Window (BlinkPinWnd)
// ============================================================================

struct PinState {
    HWND hwnd = nullptr;
    std::shared_ptr<BgraImage> image;
    std::unique_ptr<Gdiplus::Bitmap> gdipBmp;
    int scalePercent = 100;
    int opacityPercent = 100;
    bool dragging = false;
    POINT dragStartCursor{};
    POINT dragStartWin{};
};

void DestroyAllPins() {
    auto copy = g_pinWindows;
    for (auto* pin : copy) {
        if (pin && pin->hwnd && IsWindow(pin->hwnd)) {
            DestroyWindow(pin->hwnd);
        }
    }
    g_pinWindows.clear();
}

void UpdatePinSize(PinState* pin, bool keepCenter) {
    if (!pin || !pin->hwnd || !pin->image) return;
    RECT rc{};
    GetWindowRect(pin->hwnd, &rc);
    int cx = (rc.left + rc.right) / 2;
    int cy = (rc.top + rc.bottom) / 2;

    int nw = (std::max)(40, (pin->image->width * pin->scalePercent) / 100);
    int nh = (std::max)(40, (pin->image->height * pin->scalePercent) / 100);
    int nx = keepCenter ? (cx - nw / 2) : rc.left;
    int ny = keepCenter ? (cy - nh / 2) : rc.top;

    SetWindowPos(pin->hwnd, HWND_TOPMOST, nx, ny, nw, nh, SWP_NOACTIVATE);
    InvalidateRect(pin->hwnd, nullptr, FALSE);
}

void UpdatePinOpacity(PinState* pin) {
    if (!pin || !pin->hwnd) return;
    BYTE alpha = static_cast<BYTE>(
        std::clamp((pin->opacityPercent * 255) / 100, 30, 255));
    SetLayeredWindowAttributes(pin->hwnd, 0, alpha, LWA_ALPHA);
}

LRESULT CALLBACK PinWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* pin =
        reinterpret_cast<PinState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return TRUE;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;

            if (pin && pin->gdipBmp && w > 0 && h > 0) {
                HDC memDc = CreateCompatibleDC(hdc);
                HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
                HGDIOBJ old = SelectObject(memDc, memBmp);

                Gdiplus::Graphics g(memDc);
                g.SetInterpolationMode(
                    Gdiplus::InterpolationModeHighQualityBicubic);
                g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
                g.Clear(Gdiplus::Color(255, 24, 24, 24));
                g.DrawImage(pin->gdipBmp.get(), 0, 0, w, h);

                Gdiplus::Pen borderPen(Gdiplus::Color(110, 255, 255, 255),
                                       1.0f);
                g.DrawRectangle(&borderPen, 0, 0, w - 1, h - 1);

                BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
                SelectObject(memDc, old);
                DeleteObject(memBmp);
                DeleteDC(memDc);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!pin) break;
            SetCapture(hwnd);
            pin->dragging = true;
            GetCursorPos(&pin->dragStartCursor);
            RECT rc{};
            GetWindowRect(hwnd, &rc);
            pin->dragStartWin = {rc.left, rc.top};
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (pin && pin->dragging) {
                POINT pt{};
                GetCursorPos(&pt);
                int nx = pin->dragStartWin.x + (pt.x - pin->dragStartCursor.x);
                int ny = pin->dragStartWin.y + (pt.y - pin->dragStartCursor.y);
                SetWindowPos(hwnd, HWND_TOPMOST, nx, ny, 0, 0,
                             SWP_NOSIZE | SWP_NOACTIVATE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (pin && pin->dragging) {
                pin->dragging = false;
                ReleaseCapture();
            }
            return 0;
        }
        case WM_MBUTTONUP: {
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_LBUTTONDBLCLK: {
            if (pin) {
                pin->scalePercent = 100;
                pin->opacityPercent = 100;
                UpdatePinSize(pin, true);
                UpdatePinOpacity(pin);
            }
            return 0;
        }
        case WM_MOUSEWHEEL: {
            if (!pin) break;
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            int step = (delta > 0) ? 10 : -10;
            if (GetKeyState(VK_CONTROL) & 0x8000) {
                pin->opacityPercent =
                    std::clamp(pin->opacityPercent + step, 20, 100);
                UpdatePinOpacity(pin);
            } else {
                pin->scalePercent =
                    std::clamp(pin->scalePercent + step, 20, 500);
                UpdatePinSize(pin, true);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            if (!pin) break;
            HMENU menu = CreatePopupMenu();
            AppendMenuW(menu, MF_STRING, 1, L"Copy Image");
            AppendMenuW(menu, MF_STRING, 2, L"OCR Copy Text");
            AppendMenuW(menu, MF_STRING, 3, L"Reset Size & Opacity");
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(menu, MF_STRING, 4, L"Close");
            AppendMenuW(menu, MF_STRING, 5, L"Close All Pins");

            POINT pt{};
            GetCursorPos(&pt);
            SetForegroundWindow(hwnd);
            int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                                     pt.x, pt.y, 0, hwnd, nullptr);
            DestroyMenu(menu);

            if (cmd == 1 && pin->image) {
                std::vector<uint8_t> png;
                EncodeImageToMemory(*pin->image, GUID_ContainerFormatPng, 90,
                                    png);
                CopyImageToClipboard(*pin->image, png);
            } else if (cmd == 2 && pin->image) {
                auto cfg = GetSettingsCopy();
                RunOcrAsync(pin->image, cfg.ocrLanguage);
            } else if (cmd == 3) {
                pin->scalePercent = 100;
                pin->opacityPercent = 100;
                UpdatePinSize(pin, true);
                UpdatePinOpacity(pin);
            } else if (cmd == 4) {
                DestroyWindow(hwnd);
            } else if (cmd == 5) {
                DestroyAllPins();
            }
            return 0;
        }
        case WM_KEYDOWN: {
            if (wParam == VK_ESCAPE) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }
        case WM_NCDESTROY: {
            if (pin) {
                auto it =
                    std::find(g_pinWindows.begin(), g_pinWindows.end(), pin);
                if (it != g_pinWindows.end()) g_pinWindows.erase(it);
                delete pin;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void SpawnPinWindow(std::shared_ptr<BgraImage> img) {
    if (!img || !img->Valid()) return;
    auto* pin = new PinState();
    pin->image = std::move(img);
    pin->gdipBmp = CreateGdiplusBitmapFromBgra(*pin->image);
    if (!pin->gdipBmp) {
        delete pin;
        return;
    }

    HMONITOR mon =
        MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    RECT wa = mi.rcWork;
    UINT dpi = GetMonitorDpi(mon);

    int maxW = ((wa.right - wa.left) * 70) / 100;
    int maxH = ((wa.bottom - wa.top) * 70) / 100;
    int w = pin->image->width;
    int h = pin->image->height;
    if (w > maxW || h > maxH) {
        double ratio = (std::min)(static_cast<double>(maxW) / w,
                                  static_cast<double>(maxH) / h);
        pin->scalePercent = (std::max)(20, static_cast<int>(ratio * 100.0));
        w = (pin->image->width * pin->scalePercent) / 100;
        h = (pin->image->height * pin->scalePercent) / 100;
    }

    int pad = ScalePx(20, dpi);
    int offset = static_cast<int>(g_pinWindows.size()) * pad;
    int x = wa.right - w - pad - offset;
    int y = wa.bottom - h - pad - offset;
    if (x < wa.left + pad) x = wa.left + pad;
    if (y < wa.top + pad) y = wa.top + pad;

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED, kClassPin,
        L"Blink Pin", WS_POPUP, x, y, w, h, nullptr, nullptr, g_hInstance, pin);
    if (!hwnd) {
        delete pin;
        return;
    }
    pin->hwnd = hwnd;
    g_pinWindows.push_back(pin);
    ApplyRoundedWindowCorners(hwnd);
    UpdatePinOpacity(pin);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    UpdateWindow(hwnd);
}

// ============================================================================
// Dark Floating DPI-Scaled Toast Notification Window (BlinkToastWnd)
// ============================================================================

enum class ToastAction {
    Pin,
    Upload,
    Ocr,
    OpenFolder,
};

struct ToastButton {
    ToastAction action;
    const wchar_t* label;
    RECT rect{};
};

struct ToastState {
    HWND hwnd = nullptr;
    UINT dpi = 96;
    bool isStatusOnly = false;
    bool isError = false;
    std::wstring title;
    std::wstring subtitle;
    std::wstring clickUrl;

    CaptureArtifact artifact;
    std::unique_ptr<Gdiplus::Bitmap> gdipBmp;

    int winW = kBaseToastMaxW;
    int winH = kBaseToastMaxH;
    std::vector<ToastButton> buttons;
    int hoveredBtn = -1;
    bool mouseInside = false;

    ULONGLONG createdTick = 0;
    ULONGLONG holdElapsedMs = 0;
    ULONGLONG lastTick = 0;
    int durationMs = 3000;
    int fadeMs = 1000;
    bool hideFilename = true;
};

void DrawToastVectorIcon(Gdiplus::Graphics& g,
                         ToastAction action,
                         const RECT& rc,
                         Gdiplus::Color col,
                         UINT dpi) {
    float cx = (rc.left + rc.right) * 0.5f;
    float cy = (rc.top + rc.bottom) * 0.5f;
    float sc = static_cast<float>(dpi) / 96.0f;
    Gdiplus::Pen pen(col, 1.75f * sc);
    pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound,
                   Gdiplus::DashCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    if (action == ToastAction::Pin) {
        g.DrawLine(&pen, cx - 5.5f * sc, cy + 5.5f * sc, cx - 1.0f * sc,
                   cy + 1.0f * sc);
        g.DrawLine(&pen, cx - 4.5f * sc, cy - 1.5f * sc, cx + 1.5f * sc,
                   cy + 4.5f * sc);
        g.DrawLine(&pen, cx - 2.5f * sc, cy - 2.5f * sc, cx + 2.5f * sc,
                   cy - 6.0f * sc);
        g.DrawLine(&pen, cx + 2.5f * sc, cy + 2.5f * sc, cx + 6.0f * sc,
                   cy - 2.5f * sc);
        g.DrawLine(&pen, cx + 1.5f * sc, cy - 6.5f * sc, cx + 6.5f * sc,
                   cy - 1.5f * sc);
    } else if (action == ToastAction::Upload) {
        g.DrawLine(&pen, cx, cy + 2.5f * sc, cx, cy - 6.0f * sc);
        g.DrawLine(&pen, cx - 4.0f * sc, cy - 2.0f * sc, cx, cy - 6.0f * sc);
        g.DrawLine(&pen, cx + 4.0f * sc, cy - 2.0f * sc, cx, cy - 6.0f * sc);
        g.DrawLine(&pen, cx - 6.5f * sc, cy + 2.5f * sc, cx - 6.5f * sc,
                   cy + 6.0f * sc);
        g.DrawLine(&pen, cx - 6.5f * sc, cy + 6.0f * sc, cx + 6.5f * sc,
                   cy + 6.0f * sc);
        g.DrawLine(&pen, cx + 6.5f * sc, cy + 6.0f * sc, cx + 6.5f * sc,
                   cy + 2.5f * sc);
    } else if (action == ToastAction::Ocr) {
        float s = 7.0f * sc;
        float c = 3.5f * sc;
        g.DrawLine(&pen, cx - s, cy - s + c, cx - s, cy - s);
        g.DrawLine(&pen, cx - s, cy - s, cx - s + c, cy - s);
        g.DrawLine(&pen, cx + s - c, cy - s, cx + s, cy - s);
        g.DrawLine(&pen, cx + s, cy - s, cx + s, cy - s + c);
        g.DrawLine(&pen, cx - s, cy + s - c, cx - s, cy + s);
        g.DrawLine(&pen, cx - s, cy + s, cx - s + c, cy + s);
        g.DrawLine(&pen, cx + s - c, cy + s, cx + s, cy + s);
        g.DrawLine(&pen, cx + s, cy + s, cx + s, cy + s - c);
        g.DrawLine(&pen, cx - 3.5f * sc, cy - 2.0f * sc, cx + 3.5f * sc,
                   cy - 2.0f * sc);
        g.DrawLine(&pen, cx - 3.5f * sc, cy + 1.5f * sc, cx + 2.0f * sc,
                   cy + 1.5f * sc);
    } else if (action == ToastAction::OpenFolder) {
        Gdiplus::PointF pts[6] = {
            {cx - 7.0f * sc, cy - 5.0f * sc}, {cx - 2.0f * sc, cy - 5.0f * sc},
            {cx - 0.5f * sc, cy - 3.0f * sc}, {cx + 7.0f * sc, cy - 3.0f * sc},
            {cx + 7.0f * sc, cy + 5.5f * sc}, {cx - 7.0f * sc, cy + 5.5f * sc},
        };
        g.DrawPolygon(&pen, pts, 6);
    }
}

void LayoutToastButtons(ToastState* st) {
    if (!st || st->isStatusOnly || st->buttons.empty()) return;
    int btnSz = ScalePx(kBaseToastBtnSize, st->dpi);
    int gap = ScalePx(kBaseToastBtnGap, st->dpi);
    int n = static_cast<int>(st->buttons.size());
    int totalW = n * btnSz + (n - 1) * gap;
    int startX = (st->winW - totalW) / 2;
    int y = st->winH - btnSz - ScalePx(10, st->dpi);
    for (int i = 0; i < n; ++i) {
        st->buttons[static_cast<size_t>(i)].rect = {
            startX + i * (btnSz + gap), y, startX + i * (btnSz + gap) + btnSz,
            y + btnSz};
    }
}

int HitTestToastButton(const ToastState* st, int x, int y) {
    if (!st || st->isStatusOnly) return -1;
    POINT pt{x, y};
    for (size_t i = 0; i < st->buttons.size(); ++i) {
        if (PtInRect(&st->buttons[i].rect, pt)) return static_cast<int>(i);
    }
    return -1;
}

void PaintToast(ToastState* st, HDC hdc) {
    int w = st->winW;
    int h = st->winH;
    UINT dpi = st->dpi;
    HDC memDc = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old = SelectObject(memDc, memBmp);

    Gdiplus::Graphics g(memDc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    Gdiplus::SolidBrush bgBrush(Gdiplus::Color(255, 28, 28, 30));
    g.FillRectangle(&bgBrush, 0, 0, w, h);

    if (st->isStatusOnly) {
        Gdiplus::SolidBrush accentBar(
            st->isError ? Gdiplus::Color(255, 235, 87, 87)
                        : Gdiplus::Color(255, 255, 255, 255));
        g.FillRectangle(&accentBar, 0, 0, ScalePx(4, dpi), h);

        Gdiplus::FontFamily ff(L"Segoe UI");
        Gdiplus::Font titleFont(&ff, ScaleF(14.5f, dpi), Gdiplus::FontStyleBold,
                                Gdiplus::UnitPixel);
        Gdiplus::Font subFont(&ff, ScaleF(12.2f, dpi),
                              Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 245, 245, 245));
        Gdiplus::SolidBrush mutedBrush(Gdiplus::Color(255, 175, 175, 182));

        Gdiplus::StringFormat sf;
        sf.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        g.DrawString(st->title.c_str(), -1, &titleFont,
                     Gdiplus::RectF(ScaleF(16, dpi), ScaleF(12, dpi),
                                    w - ScaleF(28, dpi), ScaleF(24, dpi)),
                     &sf, &whiteBrush);
        g.DrawString(st->subtitle.c_str(), -1, &subFont,
                     Gdiplus::RectF(ScaleF(16, dpi), ScaleF(38, dpi),
                                    w - ScaleF(28, dpi), ScaleF(24, dpi)),
                     &sf, &mutedBrush);
    } else {
        int pad = ScalePx(8, dpi);
        int imgAreaW = w - pad * 2;
        int imgAreaH = h - pad * 2;

        if (st->gdipBmp) {
            float iw = static_cast<float>(st->gdipBmp->GetWidth());
            float ih = static_cast<float>(st->gdipBmp->GetHeight());
            float scale = (std::min)(imgAreaW / iw, imgAreaH / ih);
            float dw = iw * scale;
            float dh = ih * scale;
            float dx = pad + (imgAreaW - dw) * 0.5f;
            float dy = pad + (imgAreaH - dh) * 0.5f;

            Gdiplus::GraphicsPath clipPath;
            AddRoundedRectPath(clipPath, dx, dy, dw, dh, ScaleF(6, dpi));
            g.SetClip(&clipPath);
            g.DrawImage(st->gdipBmp.get(), dx, dy, dw, dh);
            g.ResetClip();
        }

        if (!st->hideFilename && !st->artifact.filePath.empty()) {
            const wchar_t* fn = PathFindFileNameW(st->artifact.filePath.c_str());
            Gdiplus::GraphicsPath pill;
            AddRoundedRectPath(pill, ScaleF(12, dpi), ScaleF(12, dpi),
                               w - ScaleF(24, dpi), ScaleF(24, dpi),
                               ScaleF(6, dpi));
            Gdiplus::SolidBrush pillBg(Gdiplus::Color(185, 20, 20, 22));
            g.FillPath(&pillBg, &pill);

            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font fnFont(&ff, ScaleF(11.8f, dpi),
                                 Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush fnBrush(Gdiplus::Color(245, 240, 240, 245));
            Gdiplus::StringFormat sf;
            sf.SetTrimming(Gdiplus::StringTrimmingEllipsisPath);
            sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            g.DrawString(fn, -1, &fnFont,
                         Gdiplus::RectF(ScaleF(18, dpi), ScaleF(15, dpi),
                                        w - ScaleF(36, dpi), ScaleF(18, dpi)),
                         &sf, &fnBrush);
        }

        if (!st->buttons.empty()) {
            int btnSz = ScalePx(kBaseToastBtnSize, dpi);
            int gap = ScalePx(kBaseToastBtnGap, dpi);
            int n = static_cast<int>(st->buttons.size());
            int barW = n * btnSz + (n - 1) * gap + ScalePx(14, dpi);
            int barH = btnSz + ScalePx(10, dpi);
            int barX = (w - barW) / 2;
            int barY = h - barH - ScalePx(5, dpi);

            Gdiplus::GraphicsPath dockPath;
            AddRoundedRectPath(dockPath, static_cast<float>(barX),
                               static_cast<float>(barY),
                               static_cast<float>(barW),
                               static_cast<float>(barH), ScaleF(10, dpi));
            Gdiplus::SolidBrush dockBg(Gdiplus::Color(215, 22, 22, 25));
            Gdiplus::Pen dockBorder(Gdiplus::Color(55, 255, 255, 255), 1.0f);
            g.FillPath(&dockBg, &dockPath);
            g.DrawPath(&dockBorder, &dockPath);

            for (int i = 0; i < n; ++i) {
                const auto& btn = st->buttons[static_cast<size_t>(i)];
                bool hot = (st->hoveredBtn == i);
                if (hot) {
                    Gdiplus::GraphicsPath bp;
                    AddRoundedRectPath(
                        bp, static_cast<float>(btn.rect.left),
                        static_cast<float>(btn.rect.top),
                        static_cast<float>(btn.rect.right - btn.rect.left),
                        static_cast<float>(btn.rect.bottom - btn.rect.top),
                        ScaleF(7, dpi));
                    Gdiplus::SolidBrush hb(Gdiplus::Color(70, 255, 255, 255));
                    g.FillPath(&hb, &bp);
                }
                DrawToastVectorIcon(
                    g, btn.action, btn.rect,
                    hot ? Gdiplus::Color(255, 255, 255, 255)
                        : Gdiplus::Color(225, 225, 225, 232),
                    dpi);
            }

            if (st->hoveredBtn >= 0 && st->hoveredBtn < n) {
                const auto& btn =
                    st->buttons[static_cast<size_t>(st->hoveredBtn)];
                float tw = ScaleF(66, dpi);
                float th = ScaleF(22, dpi);
                float tx = (btn.rect.left + btn.rect.right) * 0.5f - tw * 0.5f;
                float ty = barY - th - ScaleF(6, dpi);
                Gdiplus::GraphicsPath tp;
                AddRoundedRectPath(tp, tx, ty, tw, th, ScaleF(6, dpi));
                Gdiplus::SolidBrush tbg(Gdiplus::Color(230, 18, 18, 20));
                g.FillPath(&tbg, &tp);

                Gdiplus::FontFamily ff(L"Segoe UI");
                Gdiplus::Font tf(&ff, ScaleF(11.3f, dpi),
                                 Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
                Gdiplus::SolidBrush tbrush(Gdiplus::Color(255, 245, 245, 245));
                Gdiplus::StringFormat sf;
                sf.SetAlignment(Gdiplus::StringAlignmentCenter);
                sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                g.DrawString(btn.label, -1, &tf,
                             Gdiplus::RectF(tx, ty, tw, th), &sf, &tbrush);
            }
        }
    }

    Gdiplus::Pen framePen(Gdiplus::Color(55, 255, 255, 255), 1.0f);
    g.DrawRectangle(&framePen, 0, 0, w - 1, h - 1);

    BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
    SelectObject(memDc, old);
    DeleteObject(memBmp);
    DeleteDC(memDc);
}

LRESULT CALLBACK ToastWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st =
        reinterpret_cast<ToastState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return TRUE;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (st) PaintToast(st, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!st) break;
            if (!st->mouseInside) {
                st->mouseInside = true;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                SetLayeredWindowAttributes(hwnd, 0, 248, LWA_ALPHA);
            }
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            int hit = HitTestToastButton(st, x, y);
            if (hit != st->hoveredBtn) {
                st->hoveredBtn = hit;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return 0;
        }
        case WM_MOUSELEAVE: {
            if (!st) break;
            st->mouseInside = false;
            st->lastTick = GetTickCount64();
            if (st->hoveredBtn != -1) {
                st->hoveredBtn = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!st) break;
            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);
            if (st->isStatusOnly) {
                std::wstring url = st->clickUrl;
                DestroyWindow(hwnd);
                if (!url.empty()) {
                    ShellExecuteW(nullptr, L"open", url.c_str(), nullptr,
                                  nullptr, SW_SHOWNORMAL);
                }
                return 0;
            }

            int idx = HitTestToastButton(st, x, y);
            if (idx >= 0 && idx < static_cast<int>(st->buttons.size())) {
                ToastAction act = st->buttons[static_cast<size_t>(idx)].action;
                if (act == ToastAction::Pin) {
                    auto img = st->artifact.image;
                    DestroyWindow(hwnd);
                    if (img) SpawnPinWindow(std::move(img));
                } else if (act == ToastAction::Upload) {
                    CaptureArtifact copy = st->artifact;
                    auto cfg = GetSettingsCopy();
                    DestroyWindow(hwnd);
                    RunUploadAsync(std::move(copy), std::move(cfg));
                } else if (act == ToastAction::Ocr) {
                    auto img = st->artifact.image;
                    auto cfg = GetSettingsCopy();
                    DestroyWindow(hwnd);
                    if (img) RunOcrAsync(std::move(img), cfg.ocrLanguage);
                } else if (act == ToastAction::OpenFolder) {
                    std::wstring path = st->artifact.filePath;
                    DestroyWindow(hwnd);
                    if (!path.empty()) OpenFolderAndSelectFile(path);
                }
            } else {
                std::wstring path = st->artifact.filePath;
                DestroyWindow(hwnd);
                if (!path.empty()) {
                    ShellExecuteW(nullptr, L"open", path.c_str(), nullptr,
                                  nullptr, SW_SHOWNORMAL);
                }
            }
            return 0;
        }
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
        case WM_XBUTTONUP: {
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_TIMER: {
            if (wParam == kTimerToastTick && st) {
                ULONGLONG now = GetTickCount64();
                ULONGLONG dt = now - st->lastTick;
                st->lastTick = now;

                ULONGLONG age = now - st->createdTick;
                if (age < 140) {
                    BYTE alpha = static_cast<BYTE>(
                        std::clamp((age * 248) / 140, 20ULL, 248ULL));
                    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
                    return 0;
                }

                if (st->mouseInside) {
                    SetLayeredWindowAttributes(hwnd, 0, 248, LWA_ALPHA);
                    return 0;
                }

                st->holdElapsedMs += dt;
                if (st->holdElapsedMs <
                    static_cast<ULONGLONG>(st->durationMs)) {
                    SetLayeredWindowAttributes(hwnd, 0, 248, LWA_ALPHA);
                } else {
                    ULONGLONG fadeElapsed =
                        st->holdElapsedMs -
                        static_cast<ULONGLONG>(st->durationMs);
                    if (fadeElapsed >= static_cast<ULONGLONG>(st->fadeMs)) {
                        DestroyWindow(hwnd);
                    } else {
                        double ratio =
                            1.0 - (static_cast<double>(fadeElapsed) /
                                   static_cast<double>(st->fadeMs));
                        BYTE alpha = static_cast<BYTE>(std::clamp(
                            static_cast<int>(ratio * 248.0), 0, 248));
                        SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
                    }
                }
            }
            return 0;
        }
        case WM_NCDESTROY: {
            KillTimer(hwnd, kTimerToastTick);
            if (st) {
                if (g_activeToast == st) g_activeToast = nullptr;
                delete st;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void GetToastMonitorAndDpi(HMONITOR& outMon, RECT& outWork, UINT& outDpi) {
    POINT cursor{};
    GetCursorPos(&cursor);
    outMon = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(outMon, &mi);
    outWork = mi.rcWork;
    outDpi = GetMonitorDpi(outMon);
}

POINT ComputeToastOrigin(const RECT& wa,
                         const std::wstring& placement,
                         int w,
                         int h,
                         UINT dpi) {
    int margin = ScalePx(kBaseToastMargin, dpi);
    int x = wa.right - w - margin;
    int y = wa.top + margin;
    if (placement == L"BottomRight") {
        x = wa.right - w - margin;
        y = wa.bottom - h - margin;
    } else if (placement == L"TopLeft") {
        x = wa.left + margin;
        y = wa.top + margin;
    } else if (placement == L"BottomLeft") {
        x = wa.left + margin;
        y = wa.bottom - h - margin;
    }
    return {x, y};
}

void ShowToastInternal(ToastState* st, const RECT& wa) {
    if (g_activeToast && g_activeToast->hwnd && IsWindow(g_activeToast->hwnd)) {
        DestroyWindow(g_activeToast->hwnd);
    }
    g_activeToast = st;

    ModSettings cfg = GetSettingsCopy();
    st->durationMs = st->isStatusOnly ? 2600 : cfg.toastDurationMs;
    st->fadeMs = cfg.toastFadeMs;
    st->hideFilename = cfg.toastHideFilename;
    st->createdTick = GetTickCount64();
    st->lastTick = st->createdTick;

    POINT pos =
        ComputeToastOrigin(wa, cfg.toastPlacement, st->winW, st->winH, st->dpi);
    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
        kClassToast, L"Blink Notification", WS_POPUP, pos.x, pos.y, st->winW,
        st->winH, nullptr, nullptr, g_hInstance, st);
    if (!hwnd) {
        g_activeToast = nullptr;
        delete st;
        return;
    }
    st->hwnd = hwnd;
    ApplyRoundedWindowCorners(hwnd);
    SetLayeredWindowAttributes(hwnd, 0, 20, LWA_ALPHA);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    UpdateWindow(hwnd);
    SetTimer(hwnd, kTimerToastTick, 16, nullptr);
}

void ShowCaptureToast(std::unique_ptr<CaptureArtifact> art) {
    if (!art || !art->image || !art->image->Valid()) return;
    HMONITOR mon = nullptr;
    RECT wa{};
    UINT dpi = 96;
    GetToastMonitorAndDpi(mon, wa, dpi);

    ModSettings cfg = GetSettingsCopy();
    auto* st = new ToastState();
    st->dpi = dpi;
    st->isStatusOnly = false;
    st->artifact = std::move(*art);
    st->gdipBmp = CreateGdiplusBitmapFromBgra(*st->artifact.image);

    st->buttons.push_back({ToastAction::Pin, L"Pin", {}});
    if (cfg.uploadProvider != L"disabled") {
        st->buttons.push_back({ToastAction::Upload, L"Upload", {}});
    }
    st->buttons.push_back({ToastAction::Ocr, L"OCR", {}});
    if (!st->artifact.filePath.empty()) {
        st->buttons.push_back({ToastAction::OpenFolder, L"Folder", {}});
    }

    int maxW = ScalePx(kBaseToastMaxW, dpi);
    int maxH = ScalePx(kBaseToastMaxH, dpi);
    int btnSz = ScalePx(kBaseToastBtnSize, dpi);
    int gap = ScalePx(kBaseToastBtnGap, dpi);
    int n = static_cast<int>(st->buttons.size());
    int minW = n * btnSz + (std::max)(0, n - 1) * gap + ScalePx(36, dpi);
    int minH = ScalePx(120, dpi);

    double aspect = static_cast<double>(st->artifact.image->width) /
                    static_cast<double>(st->artifact.image->height);
    int w = maxW;
    int h = static_cast<int>(w / aspect);
    if (h > maxH) {
        h = maxH;
        w = static_cast<int>(h * aspect);
    }
    st->winW = std::clamp(w, minW, maxW);
    st->winH = std::clamp(h, minH, maxH);
    LayoutToastButtons(st);
    ShowToastInternal(st, wa);
}

void ShowStatusToast(std::unique_ptr<StatusToastPayload> p) {
    if (!p) return;
    HMONITOR mon = nullptr;
    RECT wa{};
    UINT dpi = 96;
    GetToastMonitorAndDpi(mon, wa, dpi);

    auto* st = new ToastState();
    st->dpi = dpi;
    st->isStatusOnly = true;
    st->isError = p->isError;
    st->title = std::move(p->title);
    st->subtitle = std::move(p->subtitle);
    st->clickUrl = std::move(p->clickUrl);
    st->winW = ScalePx(340, dpi);
    st->winH = ScalePx(74, dpi);
    ShowToastInternal(st, wa);
}

// ============================================================================
// Region Capture Overlay Window (BlinkRegionOverlayWnd)
// ============================================================================

struct OverlayState {
    HWND hwnd = nullptr;
    OverlayPurpose purpose = OverlayPurpose::Screenshot;
    ModSettings cfg;
    std::wstring foregroundProcess;

    int virtX = 0;
    int virtY = 0;
    int virtW = 0;
    int virtH = 0;

    std::vector<RECT> windowRects;  // in overlay client coordinates (0..virtW)

    // Bright DIBSection serves as both paint source and crop source (avoids
    // holding a redundant full-desktop vector copy in memory)
    HDC brightDc = nullptr;
    HBITMAP brightBmp = nullptr;
    HGDIOBJ brightOld = nullptr;
    uint8_t* brightBits = nullptr;

    HDC dimDc = nullptr;
    HBITMAP dimBmp = nullptr;
    HGDIOBJ dimOld = nullptr;

    HDC backDc = nullptr;
    HBITMAP backBmp = nullptr;
    HGDIOBJ backOld = nullptr;

    bool dragging = false;
    bool confirmedSelection = false;
    POINT dragStart{};
    POINT cursorPos{};
    RECT activeRect{};

    ~OverlayState() {
        if (brightDc) {
            if (brightOld) SelectObject(brightDc, brightOld);
            if (brightBmp) DeleteObject(brightBmp);
            DeleteDC(brightDc);
        }
        if (dimDc) {
            if (dimOld) SelectObject(dimDc, dimOld);
            if (dimBmp) DeleteObject(dimBmp);
            DeleteDC(dimDc);
        }
        if (backDc) {
            if (backOld) SelectObject(backDc, backOld);
            if (backBmp) DeleteObject(backBmp);
            DeleteDC(backDc);
        }
    }
};

void StartGifRecordingForRect(RECT screenRect, std::wstring processName);

RECT NormalizeRect(POINT a, POINT b) {
    RECT r;
    r.left = (std::min)(a.x, b.x);
    r.top = (std::min)(a.y, b.y);
    r.right = (std::max)(a.x, b.x);
    r.bottom = (std::max)(a.y, b.y);
    return r;
}

bool FindDetectedWindowRect(const OverlayState* st, POINT pt, RECT& outRect) {
    if (!st || !st->cfg.detectWindows) return false;
    for (const auto& rc : st->windowRects) {
        if (PtInRect(&rc, pt)) {
            outRect = rc;
            return true;
        }
    }
    return false;
}

bool CaptureDesktopIntoOverlay(OverlayState* st, HWND hwnd) {
    HDC screenDc = GetDC(nullptr);
    if (!screenDc) return false;

    const int w = st->virtW;
    const int h = st->virtH;
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* brightPtr = nullptr;
    st->brightDc = CreateCompatibleDC(screenDc);
    st->brightBmp = CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS, &brightPtr,
                                     nullptr, 0);
    if (!st->brightDc || !st->brightBmp || !brightPtr) {
        ReleaseDC(nullptr, screenDc);
        return false;
    }
    st->brightOld = SelectObject(st->brightDc, st->brightBmp);
    st->brightBits = static_cast<uint8_t*>(brightPtr);

    BitBlt(st->brightDc, 0, 0, w, h, screenDc, st->virtX, st->virtY,
           SRCCOPY | CAPTUREBLT);

    if (st->cfg.showCursor) {
        CURSORINFO ci{};
        ci.cbSize = sizeof(ci);
        if (GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING) && ci.hCursor) {
            ICONINFO ii{};
            if (GetIconInfo(ci.hCursor, &ii)) {
                int cx = ci.ptScreenPos.x - st->virtX -
                         static_cast<int>(ii.xHotspot);
                int cy = ci.ptScreenPos.y - st->virtY -
                         static_cast<int>(ii.yHotspot);
                DrawIconEx(st->brightDc, cx, cy, ci.hCursor, 0, 0, 0, nullptr,
                           DI_NORMAL);
                if (ii.hbmMask) DeleteObject(ii.hbmMask);
                if (ii.hbmColor) DeleteObject(ii.hbmColor);
            }
        }
    }

    const size_t totalBytes =
        static_cast<size_t>(w) * static_cast<size_t>(h) * 4;
    for (size_t i = 3; i < totalBytes; i += 4) {
        st->brightBits[i] = 255;
    }

    void* dimPtr = nullptr;
    st->dimDc = CreateCompatibleDC(screenDc);
    st->dimBmp =
        CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS, &dimPtr, nullptr, 0);
    if (!st->dimDc || !st->dimBmp || !dimPtr) {
        ReleaseDC(nullptr, screenDc);
        return false;
    }
    st->dimOld = SelectObject(st->dimDc, st->dimBmp);

    const uint32_t keep =
        static_cast<uint32_t>(100 - st->cfg.backgroundDimStrength);
    auto* dst = static_cast<uint8_t*>(dimPtr);
    for (size_t i = 0; i < totalBytes; i += 4) {
        dst[i + 0] = static_cast<uint8_t>((st->brightBits[i + 0] * keep) / 100);
        dst[i + 1] = static_cast<uint8_t>((st->brightBits[i + 1] * keep) / 100);
        dst[i + 2] = static_cast<uint8_t>((st->brightBits[i + 2] * keep) / 100);
        dst[i + 3] = 255;
    }

    HDC winDc = GetDC(hwnd);
    if (winDc) {
        st->backDc = CreateCompatibleDC(winDc);
        st->backBmp = CreateCompatibleBitmap(winDc, w, h);
        st->backOld = SelectObject(st->backDc, st->backBmp);
        ReleaseDC(hwnd, winDc);
    }

    ReleaseDC(nullptr, screenDc);
    return st->backDc != nullptr && st->backBmp != nullptr;
}

void PaintOverlay(OverlayState* st, HDC hdc) {
    if (!st || !st->backDc || !st->dimDc || !st->brightDc) return;
    const int w = st->virtW;
    const int h = st->virtH;

    POINT screenCur{st->virtX + st->cursorPos.x, st->virtY + st->cursorPos.y};
    UINT dpi = GetMonitorDpi(MonitorFromPoint(screenCur, MONITOR_DEFAULTTONEAREST));

    BitBlt(st->backDc, 0, 0, w, h, st->dimDc, 0, 0, SRCCOPY);

    RECT sel{};
    bool drawSel = false;
    bool isDragBox = false;
    if (st->dragging || st->confirmedSelection) {
        sel = st->activeRect;
        drawSel = (sel.right - sel.left >= 2 && sel.bottom - sel.top >= 2);
        isDragBox = true;
    } else if (FindDetectedWindowRect(st, st->cursorPos, sel)) {
        drawSel = true;
    }

    if (drawSel) {
        int sw = sel.right - sel.left;
        int sh = sel.bottom - sel.top;
        BitBlt(st->backDc, sel.left, sel.top, sw, sh, st->brightDc, sel.left,
               sel.top, SRCCOPY);
    }

    Gdiplus::Graphics g(st->backDc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    const BYTE ar = GetRValue(st->cfg.accentColor);
    const BYTE ag = GetGValue(st->cfg.accentColor);
    const BYTE ab = GetBValue(st->cfg.accentColor);

    if (st->cfg.showCrosshair) {
        Gdiplus::Pen chPen(Gdiplus::Color(110, ar, ag, ab), 1.0f);
        g.DrawLine(&chPen, 0, st->cursorPos.y, w, st->cursorPos.y);
        g.DrawLine(&chPen, st->cursorPos.x, 0, st->cursorPos.x, h);
    }

    if (drawSel) {
        int sw = sel.right - sel.left;
        int sh = sel.bottom - sel.top;

        Gdiplus::Pen shadowPen(Gdiplus::Color(160, 0, 0, 0), 3.0f);
        g.DrawRectangle(&shadowPen, sel.left, sel.top, sw - 1, sh - 1);

        Gdiplus::Color borderCol =
            (st->purpose == OverlayPurpose::GifRegion)
                ? Gdiplus::Color(255, 255, 78, 78)
                : Gdiplus::Color(255, ar, ag, ab);
        Gdiplus::Pen mainPen(borderCol, isDragBox ? 2.0f : 1.75f);
        g.DrawRectangle(&mainPen, sel.left, sel.top, sw - 1, sh - 1);

        if (isDragBox || st->cfg.showInfo) {
            wchar_t badge[96];
            if (st->purpose == OverlayPurpose::GifRegion) {
                swprintf_s(badge, L"GIF  %d \x00D7 %d", sw, sh);
            } else {
                swprintf_s(badge, L"%d \x00D7 %d", sw, sh);
            }
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font font(&ff, ScaleF(12.0f, dpi), Gdiplus::FontStyleBold,
                               Gdiplus::UnitPixel);
            Gdiplus::RectF measure{};
            g.MeasureString(badge, -1, &font, Gdiplus::PointF(0, 0), &measure);
            float bw = measure.Width + ScaleF(14, dpi);
            float bh = measure.Height + ScaleF(6, dpi);
            float bx = static_cast<float>(sel.left);
            float by = static_cast<float>(sel.top) - bh - ScaleF(6, dpi);
            if (by < ScaleF(6, dpi))
                by = static_cast<float>(sel.top) + ScaleF(6, dpi);
            if (bx + bw > w - ScaleF(6, dpi))
                bx = w - bw - ScaleF(6, dpi);

            Gdiplus::GraphicsPath bp;
            AddRoundedRectPath(bp, bx, by, bw, bh, ScaleF(5, dpi));
            Gdiplus::SolidBrush bbg(Gdiplus::Color(215, 20, 20, 22));
            g.FillPath(&bbg, &bp);
            Gdiplus::SolidBrush btxt(Gdiplus::Color(255, 248, 248, 248));
            g.DrawString(
                badge, -1, &font,
                Gdiplus::PointF(bx + ScaleF(7, dpi), by + ScaleF(3, dpi)),
                &btxt);
        }
    }

    if ((st->cfg.showMagnifier || st->cfg.showInfo) && st->brightBits) {
        int px = std::clamp(static_cast<int>(st->cursorPos.x), 0, w - 1);
        int py = std::clamp(static_cast<int>(st->cursorPos.y), 0, h - 1);
        const uint8_t* p =
            st->brightBits +
            (static_cast<size_t>(py) * static_cast<size_t>(w) +
             static_cast<size_t>(px)) *
                4;
        BYTE cb = p[0], cg = p[1], cr = p[2];

        int boxW = ScalePx(st->cfg.showMagnifier ? 150 : 156, dpi);
        int boxH = ScalePx(st->cfg.showMagnifier ? 178 : 54, dpi);
        int gap = ScalePx(22, dpi);
        int ox = st->cursorPos.x + gap;
        int oy = st->cursorPos.y + gap;
        if (ox + boxW > w - 8) ox = st->cursorPos.x - boxW - gap;
        if (oy + boxH > h - 8) oy = st->cursorPos.y - boxH - gap;

        Gdiplus::GraphicsPath mp;
        AddRoundedRectPath(mp, static_cast<float>(ox), static_cast<float>(oy),
                           static_cast<float>(boxW), static_cast<float>(boxH),
                           ScaleF(8, dpi));
        Gdiplus::SolidBrush mbg(Gdiplus::Color(225, 22, 22, 24));
        Gdiplus::Pen mborder(Gdiplus::Color(90, 255, 255, 255), 1.0f);
        g.FillPath(&mbg, &mp);
        g.DrawPath(&mborder, &mp);

        if (st->cfg.showMagnifier) {
            constexpr int kGrid = 15;
            int cell = (std::max)(4, ScalePx(9, dpi));
            int gx = ox + (boxW - kGrid * cell) / 2;
            int gy = oy + ScalePx(8, dpi);
            int half = kGrid / 2;
            for (int dy = -half; dy <= half; ++dy) {
                for (int dx = -half; dx <= half; ++dx) {
                    int sx = std::clamp(px + dx, 0, w - 1);
                    int sy = std::clamp(py + dy, 0, h - 1);
                    const uint8_t* sp =
                        st->brightBits +
                        (static_cast<size_t>(sy) * static_cast<size_t>(w) +
                         static_cast<size_t>(sx)) *
                            4;
                    Gdiplus::SolidBrush cbBrush(
                        Gdiplus::Color(255, sp[2], sp[1], sp[0]));
                    g.FillRectangle(&cbBrush, gx + (dx + half) * cell,
                                    gy + (dy + half) * cell, cell, cell);
                }
            }
            Gdiplus::Pen centerPen(Gdiplus::Color(255, 255, 255, 255), 1.5f);
            g.DrawRectangle(&centerPen, gx + half * cell, gy + half * cell,
                            cell, cell);
        }

        wchar_t info[96];
        swprintf_s(info, L"X:%d Y:%d\n#%02X%02X%02X", st->virtX + px,
                   st->virtY + py, cr, cg, cb);
        Gdiplus::FontFamily ff(L"Consolas");
        Gdiplus::Font infFont(&ff, ScaleF(11.3f, dpi),
                              Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush itxt(Gdiplus::Color(245, 235, 235, 240));
        float ty = st->cfg.showMagnifier
                       ? static_cast<float>(oy + ScalePx(146, dpi))
                       : static_cast<float>(oy + ScalePx(10, dpi));
        g.DrawString(
            info, -1, &infFont,
            Gdiplus::PointF(static_cast<float>(ox + ScalePx(10, dpi)), ty),
            &itxt);
    }

    BitBlt(hdc, 0, 0, w, h, st->backDc, 0, 0, SRCCOPY);
}

void CompleteOverlayWithClientRect(OverlayState* st, RECT clientRc) {
    if (!st || !st->hwnd) return;
    int rw = clientRc.right - clientRc.left;
    int rh = clientRc.bottom - clientRc.top;
    if (rw < 2 || rh < 2) {
        DestroyWindow(st->hwnd);
        return;
    }

    OverlayPurpose purpose = st->purpose;
    std::wstring procName = st->foregroundProcess;
    std::shared_ptr<BgraImage> cropped;
    RECT screenRect{st->virtX + clientRc.left, st->virtY + clientRc.top,
                    st->virtX + clientRc.right, st->virtY + clientRc.bottom};

    if (purpose == OverlayPurpose::Screenshot && st->brightBits) {
        cropped = CropRawBgra(st->brightBits, st->virtW, st->virtH,
                              clientRc.left, clientRc.top, rw, rh);
    }

    DestroyWindow(st->hwnd);

    if (purpose == OverlayPurpose::Screenshot) {
        if (cropped) FinalizeScreenshot(std::move(cropped), std::move(procName));
    } else if (purpose == OverlayPurpose::GifRegion) {
        StartGifRecordingForRect(screenRect, std::move(procName));
    }
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd,
                                UINT msg,
                                WPARAM wParam,
                                LPARAM lParam) {
    auto* st =
        reinterpret_cast<OverlayState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return TRUE;
        }
        case WM_SETCURSOR: {
            SetCursor(LoadCursorW(nullptr, IDC_CROSS));
            return TRUE;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (st) PaintOverlay(st, hdc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!st) break;
            st->cursorPos = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (st->dragging) {
                st->activeRect = NormalizeRect(st->dragStart, st->cursorPos);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            if (!st) break;
            SetCapture(hwnd);
            st->cursorPos = {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            st->dragStart = st->cursorPos;
            st->dragging = true;
            st->confirmedSelection = false;
            st->activeRect = {st->dragStart.x, st->dragStart.y, st->dragStart.x,
                              st->dragStart.y};
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!st || !st->dragging) break;
            ReleaseCapture();
            st->dragging = false;
            POINT endPt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            RECT dragged = NormalizeRect(st->dragStart, endPt);
            int dw = dragged.right - dragged.left;
            int dh = dragged.bottom - dragged.top;

            RECT target{};
            bool valid = false;
            if (dw <= 4 && dh <= 4) {
                if (FindDetectedWindowRect(st, endPt, target)) {
                    valid = true;
                }
            } else {
                target = dragged;
                valid = true;
            }

            if (valid) {
                if (st->cfg.quickCapture ||
                    st->purpose == OverlayPurpose::GifRegion) {
                    CompleteOverlayWithClientRect(st, target);
                } else {
                    st->activeRect = target;
                    st->confirmedSelection = true;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            } else {
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDBLCLK: {
            if (st && st->confirmedSelection) {
                CompleteOverlayWithClientRect(st, st->activeRect);
            }
            return 0;
        }
        case WM_RBUTTONUP: {
            if (st && st->confirmedSelection) {
                st->confirmedSelection = false;
                InvalidateRect(hwnd, nullptr, FALSE);
            } else {
                DestroyWindow(hwnd);
            }
            return 0;
        }
        case WM_XBUTTONUP: {
            if (!st) break;
            WORD btn = GET_XBUTTON_WPARAM(wParam);
            if (btn == XBUTTON1) {
                CompleteOverlayWithClientRect(st, {0, 0, st->virtW, st->virtH});
            } else if (btn == XBUTTON2) {
                POINT screenPt{st->virtX + st->cursorPos.x,
                               st->virtY + st->cursorPos.y};
                HMONITOR mon =
                    MonitorFromPoint(screenPt, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{};
                mi.cbSize = sizeof(mi);
                if (GetMonitorInfoW(mon, &mi)) {
                    RECT mr{mi.rcMonitor.left - st->virtX,
                            mi.rcMonitor.top - st->virtY,
                            mi.rcMonitor.right - st->virtX,
                            mi.rcMonitor.bottom - st->virtY};
                    CompleteOverlayWithClientRect(st, mr);
                }
            }
            return TRUE;
        }
        case WM_KEYDOWN: {
            if (!st) break;
            if (wParam == VK_ESCAPE) {
                DestroyWindow(hwnd);
                return 0;
            }
            if (wParam == VK_RETURN || wParam == VK_SPACE) {
                if (st->confirmedSelection) {
                    CompleteOverlayWithClientRect(st, st->activeRect);
                } else {
                    RECT det{};
                    if (FindDetectedWindowRect(st, st->cursorPos, det)) {
                        CompleteOverlayWithClientRect(st, det);
                    }
                }
                return 0;
            }
            int step = (GetKeyState(VK_SHIFT) & 0x8000) ? 10 : 1;
            POINT p{};
            GetCursorPos(&p);
            if (wParam == VK_LEFT) SetCursorPos(p.x - step, p.y);
            else if (wParam == VK_RIGHT) SetCursorPos(p.x + step, p.y);
            else if (wParam == VK_UP) SetCursorPos(p.x, p.y - step);
            else if (wParam == VK_DOWN) SetCursorPos(p.x, p.y + step);
            return 0;
        }
        case WM_NCDESTROY: {
            if (st) {
                if (g_activeOverlay == st) g_activeOverlay = nullptr;
                delete st;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void LaunchRegionOverlay(OverlayPurpose purpose) {
    if (g_activeOverlay && g_activeOverlay->hwnd &&
        IsWindow(g_activeOverlay->hwnd)) {
        DestroyWindow(g_activeOverlay->hwnd);
        return;
    }

    // Dismiss any visible toast and wait a DWM frame so it isn't captured
    if (g_activeToast && g_activeToast->hwnd && IsWindow(g_activeToast->hwnd)) {
        DestroyWindow(g_activeToast->hwnd);
        DwmFlush();
    }

    ModSettings cfg = GetSettingsCopy();
    std::wstring fgProc = GetForegroundProcessStem();
    auto rawWindows = EnumerateVisibleWindows();

    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 0 || vh <= 0) return;

    auto* st = new OverlayState();
    st->purpose = purpose;
    st->cfg = std::move(cfg);
    st->foregroundProcess = std::move(fgProc);
    st->virtX = vx;
    st->virtY = vy;
    st->virtW = vw;
    st->virtH = vh;

    for (auto rc : rawWindows) {
        RECT c{std::clamp(static_cast<int>(rc.left - vx), 0, vw),
               std::clamp(static_cast<int>(rc.top - vy), 0, vh),
               std::clamp(static_cast<int>(rc.right - vx), 0, vw),
               std::clamp(static_cast<int>(rc.bottom - vy), 0, vh)};
        if (c.right - c.left >= 16 && c.bottom - c.top >= 16) {
            st->windowRects.push_back(c);
        }
    }

    POINT cur{};
    GetCursorPos(&cur);
    st->cursorPos = {cur.x - vx, cur.y - vy};

    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClassOverlay,
                                L"Blink Region", WS_POPUP, vx, vy, vw, vh,
                                nullptr, nullptr, g_hInstance, st);
    if (!hwnd) {
        delete st;
        return;
    }
    st->hwnd = hwnd;
    g_activeOverlay = st;

    if (!CaptureDesktopIntoOverlay(st, hwnd)) {
        DestroyWindow(hwnd);
        return;
    }

    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ============================================================================
// Streaming GIF Screen Recorder (Bounded Memory Queue + FFmpeg / Native WIC)
// ============================================================================

struct GifQueuedFrame {
    std::shared_ptr<BgraImage> image;
    USHORT delayCs = 7;  // centiseconds
};

struct GifStreamSession {
    std::mutex mutex;
    std::condition_variable cv;
    std::deque<GifQueuedFrame> queue;
    bool finished = false;
    bool aborted = false;

    std::wstring outPath;
    std::wstring ffmpegExe;
    int width = 0;
    int height = 0;
    int targetFps = 15;
    bool showToast = true;

    std::shared_ptr<BgraImage> firstFrame;
};

struct GifRecorderState {
    HWND borderWnd = nullptr;
    HWND controlsWnd = nullptr;
    UINT dpi = 96;
    RECT region{};
    int fps = 15;
    int maxSeconds = 60;
    bool showCursor = false;
    ULONGLONG startTick = 0;
    ULONGLONG lastFrameTick = 0;

    std::shared_ptr<GifStreamSession> session;

    RECT stopBtnRect{};
    RECT abortBtnRect{};
    int hoveredBtn = -1;
    bool finishing = false;
};

std::wstring ResolveFfmpegExecutable(const std::wstring& configured) {
    if (!configured.empty()) {
        if (GetFileAttributesW(configured.c_str()) != INVALID_FILE_ATTRIBUTES) {
            return configured;
        }
        return {};
    }
    wchar_t pathBuf[MAX_PATH * 2]{};
    if (SearchPathW(nullptr, L"ffmpeg.exe", nullptr,
                    static_cast<DWORD>(std::size(pathBuf)), pathBuf,
                    nullptr) > 0) {
        return pathBuf;
    }
    return {};
}

bool SpawnFfmpegWithSafePipe(const std::wstring& exe,
                             int w,
                             int h,
                             int fps,
                             const std::wstring& outPath,
                             HANDLE& outWritePipe,
                             HANDLE& outProcess) {
    outWritePipe = nullptr;
    outProcess = nullptr;

    // Create pipe non-inheritable first, then expose ONLY the read end via
    // PROC_THREAD_ATTRIBUTE_HANDLE_LIST so no other handle leaks to ffmpeg.
    HANDLE readPipe = nullptr;
    HANDLE writePipe = nullptr;
    if (!CreatePipe(&readPipe, &writePipe, nullptr, 0)) return false;
    if (!SetHandleInformation(readPipe, HANDLE_FLAG_INHERIT,
                              HANDLE_FLAG_INHERIT)) {
        CloseHandle(readPipe);
        CloseHandle(writePipe);
        return false;
    }

    SIZE_T attrSize = 0;
    InitializeProcThreadAttributeList(nullptr, 1, 0, &attrSize);
    std::vector<uint8_t> attrBuf(attrSize);
    auto* attrList =
        reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attrBuf.data());
    if (!InitializeProcThreadAttributeList(attrList, 1, 0, &attrSize)) {
        CloseHandle(readPipe);
        CloseHandle(writePipe);
        return false;
    }

    HANDLE inheritHandles[1] = {readPipe};
    if (!UpdateProcThreadAttribute(attrList, 0,
                                   PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                                   inheritHandles, sizeof(inheritHandles),
                                   nullptr, nullptr)) {
        DeleteProcThreadAttributeList(attrList);
        CloseHandle(readPipe);
        CloseHandle(writePipe);
        return false;
    }

    wchar_t cmd[2048];
    swprintf_s(
        cmd,
        L"\"%s\" -y -f rawvideo -pixel_format bgra -video_size %dx%d "
        L"-framerate %d -i pipe:0 -vf "
        L"\"split[s0][s1];[s0]palettegen=stats_mode=full[p];"
        L"[s1][p]paletteuse=dither=sierra2_4a\" -loop 0 \"%s\"",
        exe.c_str(), w, h, fps, outPath.c_str());

    STARTUPINFOEXW si{};
    si.StartupInfo.cb = sizeof(STARTUPINFOEXW);
    si.StartupInfo.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.StartupInfo.wShowWindow = SW_HIDE;
    si.StartupInfo.hStdInput = readPipe;
    si.StartupInfo.hStdOutput = nullptr;
    si.StartupInfo.hStdError = nullptr;
    si.lpAttributeList = attrList;

    PROCESS_INFORMATION pi{};
    BOOL started = CreateProcessW(
        nullptr, cmd, nullptr, nullptr, TRUE,
        CREATE_NO_WINDOW | EXTENDED_STARTUPINFO_PRESENT, nullptr, nullptr,
        &si.StartupInfo, &pi);

    DeleteProcThreadAttributeList(attrList);
    CloseHandle(readPipe);

    if (!started) {
        CloseHandle(writePipe);
        return false;
    }

    CloseHandle(pi.hThread);
    outWritePipe = writePipe;
    outProcess = pi.hProcess;
    return true;
}

void RunStreamingGifEncoder(std::shared_ptr<GifStreamSession> session) {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    struct CoGuard {
        ~CoGuard() { CoUninitialize(); }
    } guard;

    bool encodedOk = false;
    size_t writtenFrames = 0;

    // Try streaming directly into ffmpeg stdin if available
    HANDLE ffWritePipe = nullptr;
    HANDLE ffProc = nullptr;
    bool usingFfmpeg = false;
    if (!session->ffmpegExe.empty()) {
        usingFfmpeg = SpawnFfmpegWithSafePipe(
            session->ffmpegExe, session->width, session->height,
            session->targetFps, session->outPath, ffWritePipe, ffProc);
        if (usingFfmpeg) {
            std::lock_guard<std::mutex> lock(g_ffmpegMutex);
            g_activeFfmpegProc = ffProc;
        }
    }

    // Native WIC streaming encoder fallback (streams frames straight to disk)
    ComPtr<IWICImagingFactory> wicFactory;
    ComPtr<IWICStream> wicStream;
    ComPtr<IWICBitmapEncoder> wicEncoder;
    bool usingWic = false;

    if (!usingFfmpeg) {
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                       CLSCTX_INPROC_SERVER,
                                       IID_PPV_ARGS(&wicFactory))) &&
            SUCCEEDED(wicFactory->CreateStream(&wicStream)) &&
            SUCCEEDED(wicStream->InitializeFromFilename(
                session->outPath.c_str(), GENERIC_WRITE)) &&
            SUCCEEDED(wicFactory->CreateEncoder(GUID_ContainerFormatGif,
                                                nullptr, &wicEncoder)) &&
            SUCCEEDED(wicEncoder->Initialize(wicStream.Get(),
                                             WICBitmapEncoderNoCache))) {
            ComPtr<IWICMetadataQueryWriter> encMeta;
            if (SUCCEEDED(wicEncoder->GetMetadataQueryWriter(&encMeta)) &&
                encMeta) {
                PROPVARIANT pvApp;
                PropVariantInit(&pvApp);
                pvApp.vt = VT_UI1 | VT_VECTOR;
                static BYTE kAppId[11] = {'N', 'E', 'T', 'S', 'C', 'A',
                                          'P', 'E', '2', '.', '0'};
                pvApp.caub.cElems = sizeof(kAppId);
                pvApp.caub.pElems = kAppId;
                encMeta->SetMetadataByName(L"/appext/Application", &pvApp);

                PROPVARIANT pvData;
                PropVariantInit(&pvData);
                pvData.vt = VT_UI1 | VT_VECTOR;
                static BYTE kLoopData[4] = {3, 1, 0, 0};
                pvData.caub.cElems = sizeof(kLoopData);
                pvData.caub.pElems = kLoopData;
                encMeta->SetMetadataByName(L"/appext/Data", &pvData);
            }
            usingWic = true;
        }
    }

    // Drain bounded frame queue while recording
    for (;;) {
        GifQueuedFrame item;
        {
            std::unique_lock<std::mutex> lock(session->mutex);
            session->cv.wait(lock, [&]() {
                return !session->queue.empty() || session->finished ||
                       session->aborted || g_stopping.load();
            });
            if (session->aborted || g_stopping.load()) break;
            if (session->queue.empty()) {
                if (session->finished) break;
                continue;
            }
            item = std::move(session->queue.front());
            session->queue.pop_front();
        }

        if (!item.image || !item.image->Valid()) continue;
        if (item.image->width != session->width ||
            item.image->height != session->height) {
            continue;
        }

        if (usingFfmpeg) {
            size_t offset = 0;
            bool writeErr = false;
            while (offset < item.image->pixels.size()) {
                DWORD written = 0;
                DWORD chunk = static_cast<DWORD>(
                    (std::min)(static_cast<size_t>(1 << 20),
                               item.image->pixels.size() - offset));
                if (!WriteFile(ffWritePipe, item.image->pixels.data() + offset,
                               chunk, &written, nullptr) ||
                    written == 0) {
                    writeErr = true;
                    break;
                }
                offset += written;
            }
            if (!writeErr) ++writtenFrames;
        } else if (usingWic) {
            ComPtr<IWICBitmap> wicBmp;
            if (FAILED(wicFactory->CreateBitmapFromMemory(
                    static_cast<UINT>(item.image->width),
                    static_cast<UINT>(item.image->height),
                    GUID_WICPixelFormat32bppBGRA,
                    static_cast<UINT>(item.image->width * 4),
                    static_cast<UINT>(item.image->pixels.size()),
                    const_cast<BYTE*>(item.image->pixels.data()), &wicBmp))) {
                continue;
            }
            ComPtr<IWICFormatConverter> converter;
            if (FAILED(wicFactory->CreateFormatConverter(&converter))) continue;
            if (FAILED(converter->Initialize(
                    wicBmp.Get(), GUID_WICPixelFormat8bppIndexed,
                    WICBitmapDitherTypeErrorDiffusion, nullptr, 0.0,
                    WICBitmapPaletteTypeMedianCut))) {
                continue;
            }
            ComPtr<IWICBitmapFrameEncode> frame;
            if (FAILED(wicEncoder->CreateNewFrame(&frame, nullptr))) continue;
            if (FAILED(frame->Initialize(nullptr))) continue;
            if (FAILED(frame->SetSize(static_cast<UINT>(item.image->width),
                                      static_cast<UINT>(item.image->height)))) {
                continue;
            }
            ComPtr<IWICMetadataQueryWriter> frameMeta;
            if (SUCCEEDED(frame->GetMetadataQueryWriter(&frameMeta)) &&
                frameMeta) {
                PROPVARIANT pvDelay;
                PropVariantInit(&pvDelay);
                pvDelay.vt = VT_UI2;
                pvDelay.uiVal = item.delayCs;
                frameMeta->SetMetadataByName(L"/grctlext/Delay", &pvDelay);

                PROPVARIANT pvDisp;
                PropVariantInit(&pvDisp);
                pvDisp.vt = VT_UI1;
                pvDisp.bVal = 1;
                frameMeta->SetMetadataByName(L"/grctlext/Disposal", &pvDisp);
            }
            WICPixelFormatGUID pf = GUID_WICPixelFormat8bppIndexed;
            frame->SetPixelFormat(&pf);
            if (SUCCEEDED(frame->WriteSource(converter.Get(), nullptr)) &&
                SUCCEEDED(frame->Commit())) {
                ++writtenFrames;
            }
        }
    }

    bool wasAborted = false;
    {
        std::lock_guard<std::mutex> lock(session->mutex);
        wasAborted = session->aborted || g_stopping.load();
    }

    if (usingFfmpeg) {
        if (ffWritePipe) CloseHandle(ffWritePipe);
        if (wasAborted) {
            TerminateProcess(ffProc, 1);
            WaitForSingleObject(ffProc, 5000);
        } else {
            WaitForSingleObject(ffProc, INFINITE);
            DWORD exitCode = 1;
            GetExitCodeProcess(ffProc, &exitCode);
            encodedOk = (exitCode == 0 && writtenFrames > 0 &&
                         GetFileAttributesW(session->outPath.c_str()) !=
                             INVALID_FILE_ATTRIBUTES);
        }
        {
            std::lock_guard<std::mutex> lock(g_ffmpegMutex);
            if (g_activeFfmpegProc == ffProc) g_activeFfmpegProc = nullptr;
        }
        CloseHandle(ffProc);
    } else if (usingWic) {
        if (!wasAborted && writtenFrames > 0) {
            encodedOk = SUCCEEDED(wicEncoder->Commit());
        }
        wicEncoder.Reset();
        wicStream.Reset();
        wicFactory.Reset();
    }

    if (wasAborted || !encodedOk) {
        DeleteFileW(session->outPath.c_str());
        if (!wasAborted && !g_stopping.load()) {
            PostStatusToast(L"GIF Failed", L"Could not encode GIF file.", L"",
                            true);
        }
        return;
    }

    if (g_stopping.load()) return;

    CopyFileToClipboard(session->outPath);

    if (session->showToast && session->firstFrame && g_hostWnd &&
        !g_stopping.load()) {
        auto* art = new CaptureArtifact{session->firstFrame, session->outPath};
        if (!PostMessageW(g_hostWnd, kMsgShowCaptureToast, 0,
                          reinterpret_cast<LPARAM>(art))) {
            delete art;
        }
    }
}

void StopGifRecording(bool save) {
    auto* rec = g_gifRecorder;
    if (!rec || rec->finishing) return;
    rec->finishing = true;
    g_gifRecorder = nullptr;

    if (rec->controlsWnd && IsWindow(rec->controlsWnd)) {
        KillTimer(rec->controlsWnd, kTimerGifFrame);
        DestroyWindow(rec->controlsWnd);
    }
    if (rec->borderWnd && IsWindow(rec->borderWnd)) {
        DestroyWindow(rec->borderWnd);
    }

    if (rec->session) {
        {
            std::lock_guard<std::mutex> lock(rec->session->mutex);
            if (save) {
                rec->session->finished = true;
            } else {
                rec->session->aborted = true;
                rec->session->queue.clear();
            }
        }
        rec->session->cv.notify_all();
    }

    delete rec;
    if (!save && !g_stopping.load()) {
        PostStatusToast(L"GIF Recording Aborted", L"Recording discarded.");
    } else if (save && !g_stopping.load()) {
        PostStatusToast(L"Finalizing GIF...", L"Saving animated GIF...");
    }
}

LRESULT CALLBACK RecBorderWndProc(HWND hwnd,
                                  UINT msg,
                                  WPARAM wParam,
                                  LPARAM lParam) {
    if (msg == WM_PAINT) {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc{};
        GetClientRect(hwnd, &rc);
        HBRUSH keyBrush = CreateSolidBrush(RGB(255, 0, 255));
        FillRect(hdc, &rc, keyBrush);
        DeleteObject(keyBrush);

        HBRUSH redBrush = CreateSolidBrush(RGB(255, 68, 68));
        RECT top{0, 0, rc.right, 2};
        RECT bot{0, rc.bottom - 2, rc.right, rc.bottom};
        RECT lft{0, 0, 2, rc.bottom};
        RECT rgt{rc.right - 2, 0, rc.right, rc.bottom};
        FillRect(hdc, &top, redBrush);
        FillRect(hdc, &bot, redBrush);
        FillRect(hdc, &lft, redBrush);
        FillRect(hdc, &rgt, redBrush);
        DeleteObject(redBrush);

        EndPaint(hwnd, &ps);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK RecControlsWndProc(HWND hwnd,
                                    UINT msg,
                                    WPARAM wParam,
                                    LPARAM lParam) {
    auto* rec = g_gifRecorder;
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc{};
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            UINT dpi = rec ? rec->dpi : GetWindowDpiSafe(hwnd);

            HDC memDc = CreateCompatibleDC(hdc);
            HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
            HGDIOBJ old = SelectObject(memDc, memBmp);

            Gdiplus::Graphics g(memDc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

            Gdiplus::SolidBrush bg(Gdiplus::Color(255, 24, 24, 27));
            g.FillRectangle(&bg, 0, 0, w, h);
            Gdiplus::Pen border(Gdiplus::Color(60, 255, 255, 255), 1.0f);
            g.DrawRectangle(&border, 0, 0, w - 1, h - 1);

            ULONGLONG elapsed =
                rec ? ((GetTickCount64() - rec->startTick) / 1000) : 0;
            bool pulse = ((GetTickCount64() / 450) % 2) == 0;
            Gdiplus::SolidBrush dotBrush(
                pulse ? Gdiplus::Color(255, 255, 68, 68)
                      : Gdiplus::Color(160, 200, 50, 50));
            float dotSz = ScaleF(10, dpi);
            g.FillEllipse(&dotBrush, ScaleF(12, dpi), (h - dotSz) * 0.5f, dotSz,
                          dotSz);

            wchar_t timerTxt[32];
            swprintf_s(timerTxt, L"GIF %02llu:%02llu", elapsed / 60,
                       elapsed % 60);
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font font(&ff, ScaleF(12.2f, dpi), Gdiplus::FontStyleBold,
                               Gdiplus::UnitPixel);
            Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 245, 245, 245));
            Gdiplus::StringFormat lsf;
            lsf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            g.DrawString(timerTxt, -1, &font,
                         Gdiplus::RectF(ScaleF(28, dpi), 0.0f, ScaleF(80, dpi),
                                        static_cast<float>(h)),
                         &lsf, &whiteBrush);

            if (rec) {
                auto drawBtn = [&](const RECT& br, const wchar_t* label,
                                   bool primary, bool hot) {
                    Gdiplus::GraphicsPath p;
                    AddRoundedRectPath(
                        p, static_cast<float>(br.left),
                        static_cast<float>(br.top),
                        static_cast<float>(br.right - br.left),
                        static_cast<float>(br.bottom - br.top), ScaleF(6, dpi));
                    Gdiplus::Color fill =
                        primary ? (hot ? Gdiplus::Color(255, 235, 65, 65)
                                       : Gdiplus::Color(255, 210, 50, 50))
                                : (hot ? Gdiplus::Color(255, 68, 68, 74)
                                       : Gdiplus::Color(255, 48, 48, 54));
                    Gdiplus::SolidBrush b(fill);
                    g.FillPath(&b, &p);
                    Gdiplus::StringFormat sf;
                    sf.SetAlignment(Gdiplus::StringAlignmentCenter);
                    sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
                    g.DrawString(
                        label, -1, &font,
                        Gdiplus::RectF(static_cast<float>(br.left),
                                       static_cast<float>(br.top),
                                       static_cast<float>(br.right - br.left),
                                       static_cast<float>(br.bottom - br.top)),
                        &sf, &whiteBrush);
                };
                drawBtn(rec->stopBtnRect, L"Stop", true, rec->hoveredBtn == 0);
                drawBtn(rec->abortBtnRect, L"Abort", false,
                        rec->hoveredBtn == 1);
            }

            BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
            SelectObject(memDc, old);
            DeleteObject(memBmp);
            DeleteDC(memDc);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!rec) break;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int hit = -1;
            if (PtInRect(&rec->stopBtnRect, pt)) hit = 0;
            else if (PtInRect(&rec->abortBtnRect, pt)) hit = 1;
            if (hit != rec->hoveredBtn) {
                rec->hoveredBtn = hit;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            SetCursor(LoadCursorW(nullptr, hit >= 0 ? IDC_HAND : IDC_ARROW));
            return 0;
        }
        case WM_LBUTTONUP: {
            if (!rec) break;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (PtInRect(&rec->stopBtnRect, pt)) {
                StopGifRecording(true);
            } else if (PtInRect(&rec->abortBtnRect, pt)) {
                StopGifRecording(false);
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == kTimerGifFrame && rec && !rec->finishing) {
                ULONGLONG now = GetTickCount64();
                ULONGLONG dtMs =
                    (rec->lastFrameTick > 0) ? (now - rec->lastFrameTick)
                                             : static_cast<ULONGLONG>(1000 / rec->fps);
                rec->lastFrameTick = now;

                int w = rec->region.right - rec->region.left;
                int h = rec->region.bottom - rec->region.top;
                // Avoid CAPTUREBLT on every frame to prevent cursor flicker
                auto frame = CaptureScreenRect(rec->region.left, rec->region.top,
                                               w, h, rec->showCursor, false);
                if (frame && rec->session) {
                    USHORT delayCs = static_cast<USHORT>(
                        std::clamp(static_cast<int>((dtMs + 5) / 10), 2, 100));
                    {
                        std::lock_guard<std::mutex> lock(rec->session->mutex);
                        if (!rec->session->firstFrame) {
                            rec->session->firstFrame = frame;
                        }
                        if (rec->session->queue.size() < kGifMaxQueuedFrames) {
                            rec->session->queue.push_back(
                                {std::move(frame), delayCs});
                        }
                    }
                    rec->session->cv.notify_one();
                }

                InvalidateRect(hwnd, nullptr, FALSE);

                ULONGLONG elapsedMs = now - rec->startTick;
                if (elapsedMs >=
                    static_cast<ULONGLONG>(rec->maxSeconds) * 1000ULL) {
                    StopGifRecording(true);
                }
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void StartGifRecordingForRect(RECT screenRect, std::wstring processName) {
    if (g_gifRecorder) {
        StopGifRecording(true);
        return;
    }

    int w = screenRect.right - screenRect.left;
    int h = screenRect.bottom - screenRect.top;
    if (w & 1) --w;
    if (h & 1) --h;
    if (w < 16 || h < 16) return;
    screenRect.right = screenRect.left + w;
    screenRect.bottom = screenRect.top + h;

    ModSettings cfg = GetSettingsCopy();
    HMONITOR mon =
        MonitorFromPoint({screenRect.left, screenRect.top},
                         MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    UINT dpi = GetMonitorDpi(mon);

    auto session = std::make_shared<GifStreamSession>();
    session->outPath = BuildOutputFilePath(cfg, processName, L"gif");
    session->ffmpegExe = ResolveFfmpegExecutable(cfg.ffmpegPath);
    session->width = w;
    session->height = h;
    session->targetFps = cfg.gifFps;
    session->showToast = cfg.showToast;

    if (!LaunchTrackedBgThread(
            [session]() { RunStreamingGifEncoder(session); })) {
        return;
    }

    auto* rec = new GifRecorderState();
    rec->dpi = dpi;
    rec->region = screenRect;
    rec->fps = cfg.gifFps;
    rec->maxSeconds = cfg.gifMaxSeconds;
    rec->showCursor = cfg.showCursor;
    rec->startTick = GetTickCount64();
    rec->session = std::move(session);

    rec->borderWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_TRANSPARENT |
            WS_EX_NOACTIVATE,
        kClassRecBorder, L"Blink GIF Border", WS_POPUP, screenRect.left - 2,
        screenRect.top - 2, w + 4, h + 4, nullptr, nullptr, g_hInstance,
        nullptr);
    if (rec->borderWnd) {
        SetLayeredWindowAttributes(rec->borderWnd, RGB(255, 0, 255), 0,
                                   LWA_COLORKEY);
        ShowWindow(rec->borderWnd, SW_SHOWNOACTIVATE);
    }

    int barW = ScalePx(244, dpi);
    int barH = ScalePx(38, dpi);
    int gap = ScalePx(8, dpi);
    int bx = screenRect.left + (w - barW) / 2;
    int by = screenRect.bottom + gap;
    if (by + barH > mi.rcWork.bottom) by = screenRect.top - barH - gap;
    if (by < mi.rcWork.top) by = mi.rcWork.top + gap;
    bx = std::clamp(bx, static_cast<int>(mi.rcWork.left + gap),
                    static_cast<int>(mi.rcWork.right - barW - gap));

    rec->stopBtnRect = {ScalePx(112, dpi), ScalePx(6, dpi), ScalePx(172, dpi),
                        ScalePx(32, dpi)};
    rec->abortBtnRect = {ScalePx(178, dpi), ScalePx(6, dpi), ScalePx(236, dpi),
                         ScalePx(32, dpi)};
    g_gifRecorder = rec;

    rec->controlsWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassRecControls,
        L"Blink GIF Controls", WS_POPUP, bx, by, barW, barH, nullptr, nullptr,
        g_hInstance, nullptr);
    if (!rec->controlsWnd) {
        StopGifRecording(false);
        return;
    }
    ApplyRoundedWindowCorners(rec->controlsWnd);
    ShowWindow(rec->controlsWnd, SW_SHOWNOACTIVATE);

    UINT intervalMs = static_cast<UINT>((std::max)(33, 1000 / rec->fps));
    SetTimer(rec->controlsWnd, kTimerGifFrame, intervalMs, nullptr);
}

// ============================================================================
// Direct Captures (Fullscreen / Active Window)
// ============================================================================

void CaptureFullscreenNow() {
    if (g_activeToast && g_activeToast->hwnd && IsWindow(g_activeToast->hwnd)) {
        DestroyWindow(g_activeToast->hwnd);
        DwmFlush();
    }
    auto cfg = GetSettingsCopy();
    auto proc = GetForegroundProcessStem();
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (auto img = CaptureScreenRect(vx, vy, vw, vh, cfg.showCursor)) {
        FinalizeScreenshot(std::move(img), std::move(proc));
    }
}

void CaptureActiveWindowNow() {
    auto cfg = GetSettingsCopy();
    HWND fg = GetForegroundWindow();
    if (!fg) return;
    auto proc = GetForegroundProcessStem();
    RECT rc{};
    if (FAILED(DwmGetWindowAttribute(fg, DWMWA_EXTENDED_FRAME_BOUNDS, &rc,
                                     sizeof(rc)))) {
        GetWindowRect(fg, &rc);
    }
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w < 2 || h < 2) return;
    if (auto img = CaptureScreenRect(rc.left, rc.top, w, h, cfg.showCursor)) {
        FinalizeScreenshot(std::move(img), std::move(proc));
    }
}

// ============================================================================
// Host Message-Only Window & Hotkey Registration
// ============================================================================

void UnregisterAllHotkeys(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyRegion);
    UnregisterHotKey(hwnd, kHotkeyGif);
    UnregisterHotKey(hwnd, kHotkeyFullscreen);
    UnregisterHotKey(hwnd, kHotkeyActiveWindow);
}

void RegisterAllHotkeys(HWND hwnd) {
    UnregisterAllHotkeys(hwnd);
    ModSettings cfg = GetSettingsCopy();

    auto reg = [&](int id, const std::wstring& spec, const wchar_t* name) {
        if (spec.empty()) return;
        UINT mods = 0, vk = 0;
        if (!ParseHotkeyString(spec, mods, vk)) {
            Wh_Log(L"Invalid hotkey for %s: %s", name, spec.c_str());
            return;
        }
        if (RegisterHotKey(hwnd, id, mods, vk)) {
            Wh_Log(L"Registered hotkey %s -> %s", name, spec.c_str());
        } else {
            DWORD err = GetLastError();
            Wh_Log(L"Failed to register hotkey %s (%s), err=%lu", name,
                   spec.c_str(), static_cast<unsigned long>(err));
        }
    };

    reg(kHotkeyRegion, cfg.regionHotkey, L"RegionCapture");
    reg(kHotkeyGif, cfg.gifHotkey, L"GifRecorder");
    reg(kHotkeyFullscreen, cfg.fullscreenHotkey, L"Fullscreen");
    reg(kHotkeyActiveWindow, cfg.activeWindowHotkey, L"ActiveWindow");
}

LRESULT CALLBACK HostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY: {
            ULONGLONG now = GetTickCount64();
            if (now - g_lastHotkeyTick < 300) return 0;
            g_lastHotkeyTick = now;

            int id = static_cast<int>(wParam);
            if (id == kHotkeyRegion) {
                LaunchRegionOverlay(OverlayPurpose::Screenshot);
            } else if (id == kHotkeyGif) {
                if (g_gifRecorder) {
                    StopGifRecording(true);
                } else {
                    LaunchRegionOverlay(OverlayPurpose::GifRegion);
                }
            } else if (id == kHotkeyFullscreen) {
                CaptureFullscreenNow();
            } else if (id == kHotkeyActiveWindow) {
                CaptureActiveWindowNow();
            }
            return 0;
        }
        case kMsgReloadHotkeys: {
            RegisterAllHotkeys(hwnd);
            return 0;
        }
        case kMsgShowCaptureToast: {
            std::unique_ptr<CaptureArtifact> art(
                reinterpret_cast<CaptureArtifact*>(lParam));
            ShowCaptureToast(std::move(art));
            return 0;
        }
        case kMsgShowStatusToast: {
            std::unique_ptr<StatusToastPayload> p(
                reinterpret_cast<StatusToastPayload*>(lParam));
            ShowStatusToast(std::move(p));
            return 0;
        }
        case kMsgShutdown: {
            UnregisterAllHotkeys(hwnd);
            if (g_activeOverlay && g_activeOverlay->hwnd &&
                IsWindow(g_activeOverlay->hwnd)) {
                DestroyWindow(g_activeOverlay->hwnd);
            }
            if (g_activeToast && g_activeToast->hwnd &&
                IsWindow(g_activeToast->hwnd)) {
                DestroyWindow(g_activeToast->hwnd);
            }
            if (g_gifRecorder) {
                StopGifRecording(false);
            }
            DestroyAllPins();
            DestroyWindow(hwnd);
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// Worker Thread
// ============================================================================

void RegisterWindowClasses() {
    auto regClass = [](const wchar_t* name, WNDPROC proc, UINT style) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.style = style;
        wc.lpfnWndProc = proc;
        wc.hInstance = g_hInstance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = name;
        RegisterClassExW(&wc);
    };

    regClass(kClassHost, HostWndProc, 0);
    regClass(kClassOverlay, OverlayWndProc, CS_DBLCLKS);
    regClass(kClassToast, ToastWndProc, CS_DROPSHADOW);
    regClass(kClassPin, PinWndProc, CS_DBLCLKS | CS_DROPSHADOW);
    regClass(kClassRecBorder, RecBorderWndProc, 0);
    regClass(kClassRecControls, RecControlsWndProc, CS_DROPSHADOW);
}

void UnregisterWindowClasses() {
    UnregisterClassW(kClassHost, g_hInstance);
    UnregisterClassW(kClassOverlay, g_hInstance);
    UnregisterClassW(kClassToast, g_hInstance);
    UnregisterClassW(kClassPin, g_hInstance);
    UnregisterClassW(kClassRecBorder, g_hInstance);
    UnregisterClassW(kClassRecControls, g_hInstance);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    Gdiplus::GdiplusStartupInput gdipIn{};
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdipIn, nullptr);

    g_cfPng = RegisterClipboardFormatW(L"PNG");
    RegisterWindowClasses();

    g_hostWnd = CreateWindowExW(0, kClassHost, L"BlinkHost", 0, 0, 0, 0, 0,
                                HWND_MESSAGE, nullptr, g_hInstance, nullptr);
    if (g_hostWnd) {
        RegisterAllHotkeys(g_hostWnd);
        Wh_Log(L"Blink Screenshot worker initialized");
    }

    if (g_readyEvent) SetEvent(g_readyEvent);

    if (g_hostWnd) {
        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        g_hostWnd = nullptr;
    }

    // Ensure all background threads (OCR / Upload / GIF) finish BEFORE
    // GdiplusShutdown so no thread can touch GDI+ after teardown.
    AbortActiveNetworkAndSubprocesses();
    JoinAllBgThreads();

    UnregisterWindowClasses();

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    CoUninitialize();
    return 0;
}

}  // namespace BlinkMod

// ============================================================================
// Windhawk Tool Mod Callbacks
// ============================================================================

BOOL WhTool_ModInit() {
    Wh_Log(L"Blink Screenshot tool mod initializing");

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&WhTool_ModInit),
                       &BlinkMod::g_hInstance);

    BlinkMod::LoadModSettings();
    BlinkMod::g_stopping.store(false);
    BlinkMod::g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    BlinkMod::g_workerThread =
        CreateThread(nullptr, 0, BlinkMod::WorkerThreadProc, nullptr, 0,
                     &BlinkMod::g_workerThreadId);
    if (!BlinkMod::g_workerThread) {
        if (BlinkMod::g_readyEvent) {
            CloseHandle(BlinkMod::g_readyEvent);
            BlinkMod::g_readyEvent = nullptr;
        }
        return FALSE;
    }

    if (BlinkMod::g_readyEvent) {
        WaitForSingleObject(BlinkMod::g_readyEvent, 5000);
        CloseHandle(BlinkMod::g_readyEvent);
        BlinkMod::g_readyEvent = nullptr;
    }

    return TRUE;
}

void WhTool_ModSettingsChanged() {
    BlinkMod::LoadModSettings();
    if (BlinkMod::g_hostWnd) {
        PostMessageW(BlinkMod::g_hostWnd, BlinkMod::kMsgReloadHotkeys, 0, 0);
    }
}

void WhTool_ModUninit() {
    BlinkMod::g_stopping.store(true);
    BlinkMod::AbortActiveNetworkAndSubprocesses();

    if (BlinkMod::g_hostWnd) {
        PostMessageW(BlinkMod::g_hostWnd, BlinkMod::kMsgShutdown, 0, 0);
    } else if (BlinkMod::g_workerThreadId) {
        PostThreadMessageW(BlinkMod::g_workerThreadId, WM_QUIT, 0, 0);
    }

    if (BlinkMod::g_workerThread) {
        if (WaitForSingleObject(BlinkMod::g_workerThread, 5000) !=
            WAIT_OBJECT_0) {
            Wh_Log(L"Worker thread did not exit in time");
            ExitProcess(1);
        }
        CloseHandle(BlinkMod::g_workerThread);
        BlinkMod::g_workerThread = nullptr;
        BlinkMod::g_workerThreadId = 0;
    }

    Wh_Log(L"Blink Screenshot tool mod unloaded cleanly");
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

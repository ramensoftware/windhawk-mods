// ==WindhawkMod==
// @id              blink-screenshot
// @name            Blink Screenshot
// @description     Fast native region screenshot, window detection, dark toast preview, pin to screen, built-in Windows OCR, upload, and GIF recorder.
// @version         1.0.0
// @author          iiMBdr
// @github          https://github.com/iiMBdr
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lgdi32 -lgdiplus -luser32 -lshell32 -lole32 -loleaut32 -luuid -lwindowscodecs -ldwmapi -lwinhttp -lshlwapi -lruntimeobject -lmsimg32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Blink Screenshot

A lightweight, native C++ screenshot and GIF capture utility running inside
`explorer.exe` with zero extra background processes or external runtimes.

## Features

- **Instant Region Capture (`Alt+Shift+S` by default)**:
  - **QuickCapture**: drag and release to capture immediately.
  - **Window Detection**: hover any window to highlight it; single-click to capture that window.
  - **Mouse & Keyboard Shortcuts**: Right-click or `Esc` to cancel, `X1` (Mouse Back) for Fullscreen, `X2` (Mouse Forward) for Active Monitor, Arrow keys (`Shift` for 10px) for pixel-perfect nudging.
  - **Optional HUD**: dimensions/coordinates/color info, screen crosshair, and zoomed pixel magnifier.
- **Auto Copy & Save**:
  - Copies both `CF_DIB` and `PNG` formats to the clipboard.
  - Saves to `%USERPROFILE%\Pictures\Blink\YYYY-MM\<AppName>_<10Random>.png` with optional auto-JPEG conversion for large screenshots.
- **Dark Floating Toast Preview**:
  - Rounded dark card with smooth fade-in / fade-out and hover-pause.
  - Built-in action bar: **Pin to Screen**, **Upload**, **OCR**, and **Open Folder**.
  - Left-click opens the image or uploaded URL, Right-click dismisses, Middle-click uploads.
- **Pin to Screen**:
  - Always-on-top floating screenshot windows (drag to move, Mouse Wheel to zoom, `Ctrl + Wheel` for opacity, Middle-click to close, Right-click for menu).
- **Built-in Windows OCR**:
  - Uses native WinRT `Windows.Media.Ocr` (with 2x upscaling) and copies extracted text directly to the clipboard.
- **Instant Upload**:
  - Supports **Catbox.moe**, **Litterbox (24h)**, **Imgur (with your own Client ID)**, or a custom multipart endpoint.
- **GIF Screen Recording (`Alt+Shift+G` by default)**:
  - Select a region and record with a clean border and floating timer bar (`Stop` / `Abort`).
  - Uses `ffmpeg.exe` (when configured or found in `PATH`) for palette-dithered GIFs, with a built-in native Windows WIC GIF encoder fallback when FFmpeg is not installed.
- **Interactive Settings & Live Hotkey Recorder (`Alt+Shift+O` by default)**:
  - Press `Alt+Shift+O` (or toggle **Open Blink Settings Window Now** in Settings) to record any hotkey combo live and browse for your screenshots folder.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- regionHotkey: "Alt+Shift+S"
  $name: Region Capture Hotkey
  $description: "Global shortcut for Blink region capture (examples: F24, PrintScreen, Ctrl+Shift+S, Alt+S, Win+Shift+A)."
- gifHotkey: "Alt+Shift+G"
  $name: GIF Recording Hotkey
  $description: "Global shortcut to start or stop GIF region recording (example: Alt+Shift+G). Leave empty to disable."
- fullscreenHotkey: ""
  $name: Fullscreen Capture Hotkey
  $description: "Optional global shortcut to instantly capture all monitors. Leave empty to disable."
- activeWindowHotkey: ""
  $name: Active Window Hotkey
  $description: "Optional global shortcut to capture the active window. Leave empty to disable."
- settingsHotkey: "Alt+Shift+O"
  $name: Open Blink Settings Window Hotkey
  $description: "Global shortcut to open the interactive Blink Settings and live Hotkey Recorder window. Leave empty to disable."
- openSettingsWindow: false
  $name: Open Blink Settings Window Now
  $description: "Turn this ON and click Save settings to open the interactive Blink Settings window (press keys to record shortcuts and browse folders)."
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
  $description: "Show the dark Blink preview popup with Pin, Upload, OCR, and Open Folder buttons."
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
    $description: "Include the mouse cursor in screenshots."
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
  - provider: "catbox"
    $name: Upload Provider
    $options:
    - "imgur": "Imgur (Anonymous)"
    - "catbox": "Catbox.moe (Permanent Direct Link)"
    - "litterbox": "Litterbox (24h Direct Link)"
    - "custom": "Custom Multipart URL"
  - imgurClientId: ""
    $name: Imgur Client ID
    $description: "Client ID used for anonymous Imgur uploads."
  - customUrl: ""
    $name: Custom Upload URL
    $description: "Multipart POST URL when Upload Provider is set to Custom."
  - customField: "file"
    $name: Custom Upload Form Field
    $description: "Multipart file field name for custom uploads."
  $name: Upload Options
  $description: "Configuration for the Toast Upload button."
- gif:
  - fps: 15
    $name: GIF Recording FPS
    $description: "Frames per second for GIF recording (5 to 30)."
  - maxSeconds: 60
    $name: GIF Max Duration (seconds)
    $description: "Maximum duration before GIF recording stops automatically."
  - ffmpegPath: ""
    $name: FFmpeg Path (Optional)
    $description: "Path to ffmpeg.exe for palette-dithered GIFs. Falls back to built-in native WIC GIF encoder if not found."
  $name: GIF Recorder Options
  $description: "Frame rate, duration limit, and FFmpeg path."
*/
// ==/WindhawkModSettings==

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
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <thread>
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
constexpr UINT kMsgToastUploadDone = WM_APP + 5;
constexpr UINT kMsgOpenSettings = WM_APP + 6;
constexpr UINT kMsgHotkeyRecorded = WM_APP + 7;

constexpr int kHotkeyRegion = 1;
constexpr int kHotkeyGif = 2;
constexpr int kHotkeyFullscreen = 3;
constexpr int kHotkeyActiveWindow = 4;
constexpr int kHotkeySettings = 5;

constexpr UINT_PTR kTimerToastTick = 101;
constexpr UINT_PTR kTimerGifFrame = 201;

constexpr wchar_t kClassHost[] = L"WindhawkBlink_HostWnd";
constexpr wchar_t kClassOverlay[] = L"WindhawkBlink_OverlayWnd";
constexpr wchar_t kClassToast[] = L"WindhawkBlink_ToastWnd";
constexpr wchar_t kClassPin[] = L"WindhawkBlink_PinWnd";
constexpr wchar_t kClassRecBorder[] = L"WindhawkBlink_RecBorderWnd";
constexpr wchar_t kClassRecControls[] = L"WindhawkBlink_RecControlsWnd";
constexpr wchar_t kClassSettings[] = L"WindhawkBlink_SettingsWnd";

constexpr int kToastMaxW = 400;
constexpr int kToastMaxH = 300;
constexpr int kToastBtnSize = 40;
constexpr int kToastBtnGap = 8;
constexpr int kToastMargin = 16;

// ============================================================================
// Settings & Shared Types
// ============================================================================

struct ModSettings {
    std::wstring regionHotkey = L"Alt+Shift+S";
    std::wstring gifHotkey = L"Alt+Shift+G";
    std::wstring fullscreenHotkey;
    std::wstring activeWindowHotkey;
    std::wstring settingsHotkey = L"Alt+Shift+O";
    bool openSettingsWindow = false;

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
    std::wstring accentColorHex = L"#FFFFFF";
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

    std::wstring uploadProvider = L"catbox";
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
    std::wstring uploadedUrl;
    std::wstring processName;
    bool isGif = false;
};

struct StatusToastPayload {
    std::wstring title;
    std::wstring subtitle;
    std::wstring clickUrl;
    bool isError = false;
};

struct UploadResultPayload {
    HWND targetToast = nullptr;
    bool success = false;
    std::wstring urlOrError;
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
HANDLE g_singletonMutex = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HWND g_hostWnd = nullptr;
HINSTANCE g_hInstance = nullptr;
ULONG_PTR g_gdiplusToken = 0;
UINT g_cfPng = 0;
ULONGLONG g_lastHotkeyTick = 0;

std::atomic<int> g_bgTaskCount{0};

// Forward declarations for UI classes/functions
struct OverlayState;
struct ToastState;
struct PinState;
struct GifRecorderState;

OverlayState* g_activeOverlay = nullptr;
ToastState* g_activeToast = nullptr;
std::vector<PinState*> g_pinWindows;
GifRecorderState* g_gifRecorder = nullptr;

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
    if (s.size() == 8) s = s.substr(2);  // strip alpha AARRGGBB -> RRGGBB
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
    std::wstring s = raw;
    // Support Blink/ShareX %MyPictures% alias
    std::wstring lower = ToLower(s);
    size_t pos = lower.find(L"%mypictures%");
    if (pos != std::wstring::npos) {
        PWSTR picPath = nullptr;
        if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Pictures, 0, nullptr,
                                           &picPath)) &&
            picPath) {
            s.replace(pos, 12, picPath);
            CoTaskMemFree(picPath);
        }
    }
    DWORD needed = ExpandEnvironmentStringsW(s.c_str(), nullptr, 0);
    if (needed == 0) return s;
    std::wstring out(needed, L'\0');
    DWORD written = ExpandEnvironmentStringsW(s.c_str(), out.data(), needed);
    if (written == 0) return s;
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

std::wstring ReadWhStringSetting(PCWSTR name, PCWSTR fallback) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = (raw && *raw) ? raw : (fallback ? fallback : L"");
    if (raw) Wh_FreeStringSetting(raw);
    return out;
}

std::wstring ReadWhStringSettingAllowEmpty(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring out = raw ? raw : L"";
    if (raw) Wh_FreeStringSetting(raw);
    return out;
}

std::wstring ReadStoredStr(PCWSTR name, const std::wstring& fallback) {
    wchar_t buf[1024]{};
    if (Wh_GetStringValue(name, buf, std::size(buf)) > 0) {
        return buf;
    }
    return fallback;
}

std::wstring ReadStoredStrAllowEmpty(PCWSTR name,
                                     const std::wstring& fallback) {
    wchar_t buf[1024]{};
    // We store a sentinel prefix "=" so empty strings are distinguished from unset
    if (Wh_GetStringValue(name, buf, std::size(buf)) > 0 && buf[0] == L'=') {
        return buf + 1;
    }
    return fallback;
}

void WriteStoredStr(PCWSTR name, const std::wstring& val) {
    std::wstring encoded = L"=" + val;
    Wh_SetStringValue(name, encoded.c_str());
}

void SaveGuiOverrides(const ModSettings& s) {
    Wh_SetIntValue(L"guiOverrideActive", 1);
    WriteStoredStr(L"ov_regionHotkey", s.regionHotkey);
    WriteStoredStr(L"ov_gifHotkey", s.gifHotkey);
    WriteStoredStr(L"ov_fullscreenHotkey", s.fullscreenHotkey);
    WriteStoredStr(L"ov_activeWindowHotkey", s.activeWindowHotkey);
    WriteStoredStr(L"ov_saveDirectory", s.saveDirectory);
    WriteStoredStr(L"ov_filenamePrefix", s.filenamePrefix);
    WriteStoredStr(L"ov_toastPlacement", s.toastPlacement);
    WriteStoredStr(L"ov_uploadProvider", s.uploadProvider);
    WriteStoredStr(L"ov_ocrLanguage", s.ocrLanguage);

    Wh_SetIntValue(L"ov_copyToClipboard", s.copyToClipboard ? 1 : 0);
    Wh_SetIntValue(L"ov_saveToFile", s.saveToFile ? 1 : 0);
    Wh_SetIntValue(L"ov_quickCapture", s.quickCapture ? 1 : 0);
    Wh_SetIntValue(L"ov_detectWindows", s.detectWindows ? 1 : 0);
    Wh_SetIntValue(L"ov_showToast", s.showToast ? 1 : 0);
    Wh_SetIntValue(L"ov_showCursor", s.showCursor ? 1 : 0);
    Wh_SetIntValue(L"ov_showInfo", s.showInfo ? 1 : 0);
    Wh_SetIntValue(L"ov_showMagnifier", s.showMagnifier ? 1 : 0);
    Wh_SetIntValue(L"ov_dim", s.backgroundDimStrength);
    Wh_SetIntValue(L"ov_gifFps", s.gifFps);
}

void ClearGuiOverrides() {
    Wh_SetIntValue(L"guiOverrideActive", 0);
}

void LoadModSettings(bool clearGuiOverrides = false) {
    if (clearGuiOverrides) {
        ClearGuiOverrides();
    }

    ModSettings s;
    s.regionHotkey = Trim(ReadWhStringSettingAllowEmpty(L"regionHotkey"));
    s.gifHotkey = Trim(ReadWhStringSettingAllowEmpty(L"gifHotkey"));
    s.fullscreenHotkey =
        Trim(ReadWhStringSettingAllowEmpty(L"fullscreenHotkey"));
    s.activeWindowHotkey =
        Trim(ReadWhStringSettingAllowEmpty(L"activeWindowHotkey"));
    s.settingsHotkey = Trim(ReadWhStringSettingAllowEmpty(L"settingsHotkey"));
    s.openSettingsWindow = Wh_GetIntSetting(L"openSettingsWindow") != 0;

    s.saveDirectory = ReadWhStringSetting(L"saveDirectory",
                                          L"%USERPROFILE%\\Pictures\\Blink");
    s.subfolderPattern = ReadWhStringSetting(L"subfolderPattern", L"YYYY-MM");
    s.filenamePrefix =
        ReadWhStringSetting(L"image.filenamePrefix", L"activeApp");

    s.copyToClipboard = Wh_GetIntSetting(L"copyToClipboard") != 0;
    s.saveToFile = Wh_GetIntSetting(L"saveToFile") != 0;
    s.autoUseJpeg = Wh_GetIntSetting(L"image.autoUseJpeg") != 0;
    s.autoUseJpegSizeKB =
        (std::max)(64, Wh_GetIntSetting(L"image.autoUseJpegSizeKB"));
    s.jpegQuality =
        std::clamp(Wh_GetIntSetting(L"image.jpegQuality"), 1, 100);

    s.quickCapture = Wh_GetIntSetting(L"quickCapture") != 0;
    s.detectWindows = Wh_GetIntSetting(L"detectWindows") != 0;
    s.backgroundDimStrength =
        std::clamp(Wh_GetIntSetting(L"overlay.backgroundDimStrength"), 0, 90);
    s.accentColorHex =
        ReadWhStringSetting(L"overlay.accentColorHex", L"#FFFFFF");
    s.accentColor = ParseHexColor(s.accentColorHex, RGB(255, 255, 255));
    s.showCursor = Wh_GetIntSetting(L"overlay.showCursor") != 0;
    s.showInfo = Wh_GetIntSetting(L"overlay.showInfo") != 0;
    s.showCrosshair = Wh_GetIntSetting(L"overlay.showCrosshair") != 0;
    s.showMagnifier = Wh_GetIntSetting(L"overlay.showMagnifier") != 0;

    s.showToast = Wh_GetIntSetting(L"showToast") != 0;
    s.toastPlacement = ReadWhStringSetting(L"toastPlacement", L"TopRight");
    s.toastDurationMs =
        std::clamp(Wh_GetIntSetting(L"toast.durationMs"), 500, 30000);
    s.toastFadeMs = std::clamp(Wh_GetIntSetting(L"toast.fadeMs"), 100, 5000);
    s.toastHideFilename = Wh_GetIntSetting(L"toast.hideFilename") != 0;

    s.ocrLanguage = Trim(ReadWhStringSetting(L"ocr.language", L"auto"));

    s.uploadProvider =
        ToLower(ReadWhStringSetting(L"upload.provider", L"catbox"));
    s.imgurClientId = Trim(ReadWhStringSettingAllowEmpty(L"upload.imgurClientId"));
    s.customUploadUrl = Trim(ReadWhStringSettingAllowEmpty(L"upload.customUrl"));
    s.customUploadField =
        Trim(ReadWhStringSetting(L"upload.customField", L"file"));
    if (s.customUploadField.empty()) s.customUploadField = L"file";

    s.gifFps = std::clamp(Wh_GetIntSetting(L"gif.fps"), 5, 30);
    s.gifMaxSeconds = std::clamp(Wh_GetIntSetting(L"gif.maxSeconds"), 3, 300);
    s.ffmpegPath = Trim(ReadWhStringSettingAllowEmpty(L"gif.ffmpegPath"));

    // Apply interactive GUI window overrides if active
    if (Wh_GetIntValue(L"guiOverrideActive", 0) == 1) {
        s.regionHotkey =
            Trim(ReadStoredStrAllowEmpty(L"ov_regionHotkey", s.regionHotkey));
        s.gifHotkey =
            Trim(ReadStoredStrAllowEmpty(L"ov_gifHotkey", s.gifHotkey));
        s.fullscreenHotkey = Trim(ReadStoredStrAllowEmpty(
            L"ov_fullscreenHotkey", s.fullscreenHotkey));
        s.activeWindowHotkey = Trim(ReadStoredStrAllowEmpty(
            L"ov_activeWindowHotkey", s.activeWindowHotkey));
        s.saveDirectory =
            ReadStoredStrAllowEmpty(L"ov_saveDirectory", s.saveDirectory);
        s.filenamePrefix =
            ReadStoredStrAllowEmpty(L"ov_filenamePrefix", s.filenamePrefix);
        s.toastPlacement =
            ReadStoredStrAllowEmpty(L"ov_toastPlacement", s.toastPlacement);
        s.uploadProvider = ToLower(
            ReadStoredStrAllowEmpty(L"ov_uploadProvider", s.uploadProvider));
        s.ocrLanguage =
            Trim(ReadStoredStrAllowEmpty(L"ov_ocrLanguage", s.ocrLanguage));

        s.copyToClipboard =
            Wh_GetIntValue(L"ov_copyToClipboard", s.copyToClipboard ? 1 : 0) !=
            0;
        s.saveToFile =
            Wh_GetIntValue(L"ov_saveToFile", s.saveToFile ? 1 : 0) != 0;
        s.quickCapture =
            Wh_GetIntValue(L"ov_quickCapture", s.quickCapture ? 1 : 0) != 0;
        s.detectWindows =
            Wh_GetIntValue(L"ov_detectWindows", s.detectWindows ? 1 : 0) != 0;
        s.showToast = Wh_GetIntValue(L"ov_showToast", s.showToast ? 1 : 0) != 0;
        s.showCursor =
            Wh_GetIntValue(L"ov_showCursor", s.showCursor ? 1 : 0) != 0;
        s.showInfo = Wh_GetIntValue(L"ov_showInfo", s.showInfo ? 1 : 0) != 0;
        s.showMagnifier =
            Wh_GetIntValue(L"ov_showMagnifier", s.showMagnifier ? 1 : 0) != 0;
        s.backgroundDimStrength = std::clamp(
            Wh_GetIntValue(L"ov_dim", s.backgroundDimStrength), 0, 90);
        s.gifFps =
            std::clamp(Wh_GetIntValue(L"ov_gifFps", s.gifFps), 5, 30);
    }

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
        } else if (tok.size() >= 2 && tok[0] == L'f' &&
                   iswdigit(tok[1])) {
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
                                             bool includeCursor) {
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
    BitBlt(memDc, 0, 0, w, h, screenDc, x, y, SRCCOPY | CAPTUREBLT);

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
    // Force opaque alpha channel (BitBlt leaves alpha byte 0 on many surfaces)
    for (size_t i = 3; i < totalBytes; i += 4) {
        img->pixels[i] = 255;
    }

    SelectObject(memDc, oldBmp);
    DeleteObject(dib);
    DeleteDC(memDc);
    ReleaseDC(nullptr, screenDc);
    return img;
}

std::shared_ptr<BgraImage> CropBgraImage(const BgraImage& src,
                                         int rx,
                                         int ry,
                                         int rw,
                                         int rh) {
    if (!src.Valid()) return nullptr;
    int x0 = std::clamp(rx, 0, src.width);
    int y0 = std::clamp(ry, 0, src.height);
    int x1 = std::clamp(rx + rw, 0, src.width);
    int y1 = std::clamp(ry + rh, 0, src.height);
    int cw = x1 - x0;
    int ch = y1 - y0;
    if (cw <= 0 || ch <= 0) return nullptr;

    auto out = std::make_shared<BgraImage>();
    out->width = cw;
    out->height = ch;
    out->pixels.resize(static_cast<size_t>(cw) * static_cast<size_t>(ch) * 4);
    const size_t srcStride = static_cast<size_t>(src.width) * 4;
    const size_t dstStride = static_cast<size_t>(cw) * 4;
    for (int row = 0; row < ch; ++row) {
        std::memcpy(out->pixels.data() + static_cast<size_t>(row) * dstStride,
                    src.pixels.data() +
                        static_cast<size_t>(y0 + row) * srcStride +
                        static_cast<size_t>(x0) * 4,
                    dstStride);
    }
    return out;
}

std::vector<RECT> EnumerateVisibleWindows() {
    struct EnumCtx {
        std::vector<RECT> rects;
    } ctx;

    EnumWindows(
        [](HWND hwnd, LPARAM lp) -> BOOL {
            auto* c = reinterpret_cast<EnumCtx*>(lp);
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
                wcscmp(cls, kClassOverlay) == 0 ||
                wcscmp(cls, kClassToast) == 0 ||
                wcscmp(cls, kClassRecBorder) == 0 ||
                wcscmp(cls, kClassRecControls) == 0) {
                return TRUE;
            }

            RECT rc{};
            if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS,
                                             &rc, sizeof(rc)))) {
                GetWindowRect(hwnd, &rc);
            }
            if (rc.right - rc.left >= 16 && rc.bottom - rc.top >= 16) {
                c->rects.push_back(rc);
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&ctx));

    return ctx.rects;
}

// ============================================================================
// WIC Encoding (PNG / JPEG / Native Animated GIF Fallback)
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
    if (FAILED(encoder->Initialize(memStream.Get(),
                                   WICBitmapEncoderNoCache))) {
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

bool EncodeGifNativeWic(const std::vector<std::shared_ptr<BgraImage>>& frames,
                        int fps,
                        const std::wstring& outPath) {
    if (frames.empty() || !frames[0] || !frames[0]->Valid()) return false;

    ComPtr<IWICImagingFactory> factory;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory)))) {
        return false;
    }

    ComPtr<IWICStream> stream;
    if (FAILED(factory->CreateStream(&stream))) return false;
    if (FAILED(stream->InitializeFromFilename(outPath.c_str(), GENERIC_WRITE))) {
        return false;
    }

    ComPtr<IWICBitmapEncoder> encoder;
    if (FAILED(factory->CreateEncoder(GUID_ContainerFormatGif, nullptr,
                                      &encoder))) {
        return false;
    }
    if (FAILED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache))) {
        return false;
    }

    // Add NETSCAPE2.0 infinite loop extension
    ComPtr<IWICMetadataQueryWriter> encMeta;
    if (SUCCEEDED(encoder->GetMetadataQueryWriter(&encMeta)) && encMeta) {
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
        static BYTE kLoopData[4] = {3, 1, 0, 0};  // loop forever
        pvData.caub.cElems = sizeof(kLoopData);
        pvData.caub.pElems = kLoopData;
        encMeta->SetMetadataByName(L"/appext/Data", &pvData);
    }

    const USHORT delayCs =
        static_cast<USHORT>((std::max)(2, (100 + fps / 2) / (std::max)(1, fps)));

    for (const auto& f : frames) {
        if (!f || !f->Valid()) continue;
        ComPtr<IWICBitmap> wicBmp;
        if (FAILED(factory->CreateBitmapFromMemory(
                static_cast<UINT>(f->width), static_cast<UINT>(f->height),
                GUID_WICPixelFormat32bppBGRA, static_cast<UINT>(f->width * 4),
                static_cast<UINT>(f->pixels.size()),
                const_cast<BYTE*>(f->pixels.data()), &wicBmp))) {
            continue;
        }

        ComPtr<IWICFormatConverter> converter;
        if (FAILED(factory->CreateFormatConverter(&converter))) continue;
        if (FAILED(converter->Initialize(
                wicBmp.Get(), GUID_WICPixelFormat8bppIndexed,
                WICBitmapDitherTypeErrorDiffusion, nullptr, 0.0,
                WICBitmapPaletteTypeMedianCut))) {
            continue;
        }

        ComPtr<IWICBitmapFrameEncode> frame;
        if (FAILED(encoder->CreateNewFrame(&frame, nullptr))) continue;
        if (FAILED(frame->Initialize(nullptr))) continue;
        if (FAILED(frame->SetSize(static_cast<UINT>(f->width),
                                  static_cast<UINT>(f->height)))) {
            continue;
        }

        ComPtr<IWICMetadataQueryWriter> frameMeta;
        if (SUCCEEDED(frame->GetMetadataQueryWriter(&frameMeta)) && frameMeta) {
            PROPVARIANT pvDelay;
            PropVariantInit(&pvDelay);
            pvDelay.vt = VT_UI2;
            pvDelay.uiVal = delayCs;
            frameMeta->SetMetadataByName(L"/grctlext/Delay", &pvDelay);

            PROPVARIANT pvDisp;
            PropVariantInit(&pvDisp);
            pvDisp.vt = VT_UI1;
            pvDisp.bVal = 1;  // do not dispose
            frameMeta->SetMetadataByName(L"/grctlext/Disposal", &pvDisp);
        }

        WICPixelFormatGUID pf = GUID_WICPixelFormat8bppIndexed;
        frame->SetPixelFormat(&pf);
        if (FAILED(frame->WriteSource(converter.Get(), nullptr))) continue;
        frame->Commit();
    }

    return SUCCEEDED(encoder->Commit());
}

bool EncodeGifViaFfmpeg(const std::wstring& ffmpegExe,
                        const std::vector<std::shared_ptr<BgraImage>>& frames,
                        int fps,
                        const std::wstring& outPath) {
    std::wstring resolvedExe = ffmpegExe;
    if (resolvedExe.empty()) {
        wchar_t pathBuf[MAX_PATH * 2]{};
        if (SearchPathW(nullptr, L"ffmpeg.exe", nullptr,
                        static_cast<DWORD>(std::size(pathBuf)), pathBuf,
                        nullptr) > 0) {
            resolvedExe = pathBuf;
        }
    }
    if (resolvedExe.empty() ||
        GetFileAttributesW(resolvedExe.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return false;
    }
    if (frames.empty() || !frames[0] || !frames[0]->Valid()) return false;

    const int w = frames[0]->width;
    const int h = frames[0]->height;

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE readPipe = nullptr;
    HANDLE writePipe = nullptr;
    if (!CreatePipe(&readPipe, &writePipe, &sa, 0)) return false;
    SetHandleInformation(writePipe, HANDLE_FLAG_INHERIT, 0);

    wchar_t cmd[2048];
    swprintf_s(
        cmd,
        L"\"%s\" -y -f rawvideo -pixel_format bgra -video_size %dx%d "
        L"-framerate %d -i pipe:0 -vf "
        L"\"split[s0][s1];[s0]palettegen=stats_mode=full[p];"
        L"[s1][p]paletteuse=dither=sierra2_4a\" -loop 0 \"%s\"",
        resolvedExe.c_str(), w, h, fps, outPath.c_str());

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdInput = readPipe;
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);

    PROCESS_INFORMATION pi{};
    BOOL started = CreateProcessW(nullptr, cmd, nullptr, nullptr, TRUE,
                                  CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
    CloseHandle(readPipe);
    if (!started) {
        CloseHandle(writePipe);
        return false;
    }

    for (const auto& f : frames) {
        if (!f || !f->Valid() || f->width != w || f->height != h) continue;
        size_t offset = 0;
        while (offset < f->pixels.size()) {
            DWORD written = 0;
            DWORD chunk = static_cast<DWORD>(
                (std::min)(static_cast<size_t>(1 << 20),
                           f->pixels.size() - offset));
            if (!WriteFile(writePipe, f->pixels.data() + offset, chunk,
                           &written, nullptr) ||
                written == 0) {
                break;
            }
            offset += written;
        }
    }
    CloseHandle(writePipe);

    WaitForSingleObject(pi.hProcess, 60000);
    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    return exitCode == 0 &&
           GetFileAttributesW(outPath.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// ============================================================================
// Clipboard Helpers
// ============================================================================

bool CopyImageToClipboard(const BgraImage& img,
                          const std::vector<uint8_t>& pngBytes) {
    if (!img.Valid()) return false;
    if (!OpenClipboard(g_hostWnd)) return false;
    EmptyClipboard();

    // 1. CF_DIB (bottom-up 24-bit BGR for max compatibility across all apps)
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

    // 2. Registered "PNG" format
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
    if (!OpenClipboard(g_hostWnd)) return false;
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
    if (!OpenClipboard(g_hostWnd)) return false;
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

// ============================================================================
// Post Status Toast Helper
// ============================================================================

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
    if (!img || !img->Valid()) return;
    g_bgTaskCount.fetch_add(1);
    std::thread([img = std::move(img),
                 languageTag = std::move(languageTag)]() {
        struct Guard {
            ~Guard() { g_bgTaskCount.fetch_sub(1); }
        } guard;

        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
        } catch (...) {
        }

        try {
            // Upscale 2x (matching Blink's OCROptions.ScaleFactor = 2.0) when
            // image is reasonably sized, for much sharper OCR accuracy.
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
            wchar_t msg[128];
            swprintf_s(msg, L"WinRT OCR error 0x%08X",
                       static_cast<unsigned>(e.code().value));
            PostStatusToast(L"OCR Failed", msg, L"", true);
        } catch (...) {
            PostStatusToast(L"OCR Failed", L"Unexpected OCR error.", L"", true);
        }
    }).detach();
}

// ============================================================================
// Native WinHTTP Image Uploader (Imgur / Catbox / Litterbox / Custom)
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

    HINTERNET hSession = WinHttpOpen(L"BlinkWindhawk/1.0",
                                     WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                     WINHTTP_NO_PROXY_NAME,
                                     WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) return resp;

    HINTERNET hConnect =
        WinHttpConnect(hSession, uc.lpszHostName, uc.nPort, 0);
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

    const std::string boundary = "----BlinkWindhawkBoundary7MA4YWxkTrZu0gW";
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

    WinHttpSetTimeouts(hRequest, 10000, 15000, 30000, 30000);
    if (WinHttpSendRequest(hRequest, headers.c_str(),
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
        while (WinHttpQueryDataAvailable(hRequest, &avail) && avail > 0) {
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

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
    return resp;
}

std::string ExtractJsonLink(const std::string& json) {
    // Look for "link":"https://..." or "url":"https://..."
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

void RunUploadAsync(CaptureArtifact artifact,
                    ModSettings cfg,
                    HWND notifyToast) {
    g_bgTaskCount.fetch_add(1);
    std::thread([artifact = std::move(artifact), cfg = std::move(cfg),
                 notifyToast]() {
        struct Guard {
            ~Guard() { g_bgTaskCount.fetch_sub(1); }
        } guard;

        CoInitializeEx(nullptr, COINIT_MULTITHREADED);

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

        if (bytes.empty()) {
            CoUninitialize();
            PostStatusToast(L"Upload Failed", L"No image data to upload.", L"",
                            true);
            return;
        }

        HttpResponse resp;
        std::wstring resultUrl;

        auto tryCatbox = [&]() {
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
        };

        if (cfg.uploadProvider == L"catbox") {
            tryCatbox();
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
        } else {
            if (cfg.imgurClientId.empty()) {
                CoUninitialize();
                PostStatusToast(
                    L"Imgur Client ID Required",
                    L"Set upload.imgurClientId in Settings, or switch provider to Catbox.",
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

        CoUninitialize();

        if (!resultUrl.empty()) {
            CopyTextToClipboard(resultUrl);
            if (notifyToast && g_hostWnd && !g_stopping.load()) {
                auto* ur =
                    new UploadResultPayload{notifyToast, true, resultUrl};
                if (!PostMessageW(g_hostWnd, kMsgToastUploadDone, 0,
                                  reinterpret_cast<LPARAM>(ur))) {
                    delete ur;
                }
            }
            PostStatusToast(L"Uploaded & Copied URL", resultUrl, resultUrl,
                            false);
        } else {
            wchar_t err[128];
            swprintf_s(err, L"HTTP %lu from %s",
                       static_cast<unsigned long>(resp.statusCode),
                       cfg.uploadProvider.c_str());
            PostStatusToast(L"Upload Failed", err, L"", true);
        }
    }).detach();
}

// ============================================================================
// Process Captured Screenshot (Clipboard + Save + Toast)
// ============================================================================

void FinalizeScreenshot(std::shared_ptr<BgraImage> img,
                        std::wstring processName) {
    if (!img || !img->Valid()) return;
    ModSettings cfg = GetSettingsCopy();

    std::vector<uint8_t> pngBytes;
    bool needPng = cfg.copyToClipboard || cfg.saveToFile;
    if (needPng) {
        EncodeImageToMemory(*img, GUID_ContainerFormatPng, cfg.jpegQuality,
                            pngBytes);
    }

    if (cfg.copyToClipboard) {
        CopyImageToClipboard(*img, pngBytes);
    }

    std::wstring savedPath;
    if (cfg.saveToFile) {
        bool useJpeg =
            cfg.autoUseJpeg && !pngBytes.empty() &&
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
        auto* art = new CaptureArtifact{std::move(img), std::move(savedPath),
                                        L"", std::move(processName), false};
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
    auto* pin = reinterpret_cast<PinState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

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

    HMONITOR mon = MonitorFromWindow(GetForegroundWindow(),
                                     MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    RECT wa = mi.rcWork;

    int maxW = ((wa.right - wa.left) * 70) / 100;
    int maxH = ((wa.bottom - wa.top) * 70) / 100;
    int w = pin->image->width;
    int h = pin->image->height;
    if (w > maxW || h > maxH) {
        double ratio =
            (std::min)(static_cast<double>(maxW) / w,
                       static_cast<double>(maxH) / h);
        pin->scalePercent = (std::max)(20, static_cast<int>(ratio * 100.0));
        w = (pin->image->width * pin->scalePercent) / 100;
        h = (pin->image->height * pin->scalePercent) / 100;
    }

    int offset = static_cast<int>(g_pinWindows.size()) * 20;
    int x = wa.right - w - 20 - offset;
    int y = wa.bottom - h - 20 - offset;
    if (x < wa.left + 10) x = wa.left + 20;
    if (y < wa.top + 10) y = wa.top + 20;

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
// Dark Floating Blink Toast Notification Window (BlinkToastWnd)
// ============================================================================

enum class ToastButtonId {
    None = -1,
    Pin = 0,
    Upload = 1,
    Ocr = 2,
    OpenFolder = 3,
};

struct ToastState {
    HWND hwnd = nullptr;
    bool isStatusOnly = false;
    bool isError = false;
    std::wstring title;
    std::wstring subtitle;
    std::wstring clickUrl;

    CaptureArtifact artifact;
    std::unique_ptr<Gdiplus::Bitmap> gdipBmp;

    int winW = kToastMaxW;
    int winH = kToastMaxH;
    RECT btnRects[4]{};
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
                         int idx,
                         const RECT& rc,
                         Gdiplus::Color col) {
    float cx = (rc.left + rc.right) * 0.5f;
    float cy = (rc.top + rc.bottom) * 0.5f;
    Gdiplus::Pen pen(col, 1.75f);
    pen.SetLineCap(Gdiplus::LineCapRound, Gdiplus::LineCapRound,
                   Gdiplus::DashCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);

    if (idx == 0) {
        // Pin icon (tilted pushpin)
        g.DrawLine(&pen, cx - 5.5f, cy + 5.5f, cx - 1.0f, cy + 1.0f);
        Gdiplus::PointF pts[4] = {
            {cx - 4.5f, cy - 1.5f},
            {cx + 1.5f, cy + 4.5f},
            {cx + 5.0f, cy - 2.0f},
            {cx + 2.0f, cy - 5.0f},
        };
        g.DrawLine(&pen, pts[0], pts[1]);
        g.DrawLine(&pen, cx - 2.5f, cy - 2.5f, cx + 2.5f, cy - 6.0f);
        g.DrawLine(&pen, cx + 2.5f, cy + 2.5f, cx + 6.0f, cy - 2.5f);
        g.DrawLine(&pen, cx + 1.5f, cy - 6.5f, cx + 6.5f, cy - 1.5f);
    } else if (idx == 1) {
        // Upload icon (up arrow + tray)
        g.DrawLine(&pen, cx, cy + 2.5f, cx, cy - 6.0f);
        g.DrawLine(&pen, cx - 4.0f, cy - 2.0f, cx, cy - 6.0f);
        g.DrawLine(&pen, cx + 4.0f, cy - 2.0f, cx, cy - 6.0f);
        g.DrawLine(&pen, cx - 6.5f, cy + 2.5f, cx - 6.5f, cy + 6.0f);
        g.DrawLine(&pen, cx - 6.5f, cy + 6.0f, cx + 6.5f, cy + 6.0f);
        g.DrawLine(&pen, cx + 6.5f, cy + 6.0f, cx + 6.5f, cy + 2.5f);
    } else if (idx == 2) {
        // OCR icon (scan frame + text lines)
        float s = 7.0f;
        float c = 3.5f;
        g.DrawLine(&pen, cx - s, cy - s + c, cx - s, cy - s);
        g.DrawLine(&pen, cx - s, cy - s, cx - s + c, cy - s);
        g.DrawLine(&pen, cx + s - c, cy - s, cx + s, cy - s);
        g.DrawLine(&pen, cx + s, cy - s, cx + s, cy - s + c);
        g.DrawLine(&pen, cx - s, cy + s - c, cx - s, cy + s);
        g.DrawLine(&pen, cx - s, cy + s, cx - s + c, cy + s);
        g.DrawLine(&pen, cx + s - c, cy + s, cx + s, cy + s);
        g.DrawLine(&pen, cx + s, cy + s, cx + s, cy + s - c);
        g.DrawLine(&pen, cx - 3.5f, cy - 2.0f, cx + 3.5f, cy - 2.0f);
        g.DrawLine(&pen, cx - 3.5f, cy + 1.5f, cx + 2.0f, cy + 1.5f);
    } else if (idx == 3) {
        // Folder icon
        Gdiplus::PointF pts[6] = {
            {cx - 7.0f, cy - 5.0f}, {cx - 2.0f, cy - 5.0f},
            {cx - 0.5f, cy - 3.0f}, {cx + 7.0f, cy - 3.0f},
            {cx + 7.0f, cy + 5.5f}, {cx - 7.0f, cy + 5.5f},
        };
        g.DrawPolygon(&pen, pts, 6);
    }
}

void LayoutToastButtons(ToastState* st) {
    if (!st || st->isStatusOnly) return;
    const int totalW = 4 * kToastBtnSize + 3 * kToastBtnGap;
    int startX = (st->winW - totalW) / 2;
    int y = st->winH - kToastBtnSize - 10;
    for (int i = 0; i < 4; ++i) {
        st->btnRects[i] = {startX + i * (kToastBtnSize + kToastBtnGap), y,
                           startX + i * (kToastBtnSize + kToastBtnGap) +
                               kToastBtnSize,
                           y + kToastBtnSize};
    }
}

int HitTestToastButton(const ToastState* st, int x, int y) {
    if (!st || st->isStatusOnly) return -1;
    POINT pt{x, y};
    for (int i = 0; i < 4; ++i) {
        if (PtInRect(&st->btnRects[i], pt)) return i;
    }
    return -1;
}

void PaintToast(ToastState* st, HDC hdc) {
    int w = st->winW;
    int h = st->winH;
    HDC memDc = CreateCompatibleDC(hdc);
    HBITMAP memBmp = CreateCompatibleBitmap(hdc, w, h);
    HGDIOBJ old = SelectObject(memDc, memBmp);

    Gdiplus::Graphics g(memDc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    // Dark Fluent card background
    Gdiplus::SolidBrush bgBrush(Gdiplus::Color(255, 28, 28, 30));
    g.FillRectangle(&bgBrush, 0, 0, w, h);

    if (st->isStatusOnly) {
        Gdiplus::SolidBrush accentBar(
            st->isError ? Gdiplus::Color(255, 235, 87, 87)
                        : Gdiplus::Color(255, 255, 255, 255));
        g.FillRectangle(&accentBar, 0, 0, 4, h);

        Gdiplus::FontFamily ff(L"Segoe UI");
        Gdiplus::Font titleFont(&ff, 11.0f, Gdiplus::FontStyleBold,
                                Gdiplus::UnitPoint);
        Gdiplus::Font subFont(&ff, 9.2f, Gdiplus::FontStyleRegular,
                              Gdiplus::UnitPoint);
        Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 245, 245, 245));
        Gdiplus::SolidBrush mutedBrush(Gdiplus::Color(255, 175, 175, 182));

        Gdiplus::StringFormat sf;
        sf.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

        g.DrawString(st->title.c_str(), -1, &titleFont,
                     Gdiplus::RectF(16.0f, 12.0f, w - 28.0f, 24.0f), &sf,
                     &whiteBrush);
        g.DrawString(st->subtitle.c_str(), -1, &subFont,
                     Gdiplus::RectF(16.0f, 38.0f, w - 28.0f, 24.0f), &sf,
                     &mutedBrush);
    } else {
        // Preview image area
        const int pad = 8;
        const int imgAreaW = w - pad * 2;
        const int imgAreaH = h - pad * 2;

        if (st->gdipBmp) {
            float iw = static_cast<float>(st->gdipBmp->GetWidth());
            float ih = static_cast<float>(st->gdipBmp->GetHeight());
            float scale = (std::min)(imgAreaW / iw, imgAreaH / ih);
            float dw = iw * scale;
            float dh = ih * scale;
            float dx = pad + (imgAreaW - dw) * 0.5f;
            float dy = pad + (imgAreaH - dh) * 0.5f;

            Gdiplus::GraphicsPath clipPath;
            AddRoundedRectPath(clipPath, dx, dy, dw, dh, 6.0f);
            g.SetClip(&clipPath);
            g.DrawImage(st->gdipBmp.get(), dx, dy, dw, dh);
            g.ResetClip();
        }

        // Optional filename pill at top-left (only if not hidden)
        if (!st->hideFilename && !st->artifact.filePath.empty()) {
            const wchar_t* fn = PathFindFileNameW(st->artifact.filePath.c_str());
            Gdiplus::GraphicsPath pill;
            AddRoundedRectPath(pill, 12.0f, 12.0f, w - 24.0f, 24.0f, 6.0f);
            Gdiplus::SolidBrush pillBg(Gdiplus::Color(185, 20, 20, 22));
            g.FillPath(&pillBg, &pill);

            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font fnFont(&ff, 8.8f, Gdiplus::FontStyleRegular,
                                 Gdiplus::UnitPoint);
            Gdiplus::SolidBrush fnBrush(Gdiplus::Color(245, 240, 240, 245));
            Gdiplus::StringFormat sf;
            sf.SetTrimming(Gdiplus::StringTrimmingEllipsisPath);
            sf.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
            g.DrawString(fn, -1, &fnFont,
                         Gdiplus::RectF(18.0f, 15.0f, w - 36.0f, 18.0f), &sf,
                         &fnBrush);
        }

        // Floating translucent action bar dock behind the 4 buttons
        const int barW = 4 * kToastBtnSize + 3 * kToastBtnGap + 14;
        const int barH = kToastBtnSize + 10;
        const int barX = (w - barW) / 2;
        const int barY = h - barH - 5;
        Gdiplus::GraphicsPath dockPath;
        AddRoundedRectPath(dockPath, static_cast<float>(barX),
                           static_cast<float>(barY), static_cast<float>(barW),
                           static_cast<float>(barH), 10.0f);
        Gdiplus::SolidBrush dockBg(Gdiplus::Color(215, 22, 22, 25));
        Gdiplus::Pen dockBorder(Gdiplus::Color(55, 255, 255, 255), 1.0f);
        g.FillPath(&dockBg, &dockPath);
        g.DrawPath(&dockBorder, &dockPath);

        static constexpr const wchar_t* kLabels[4] = {L"Pin", L"Upload", L"OCR",
                                                      L"Folder"};
        for (int i = 0; i < 4; ++i) {
            const RECT& br = st->btnRects[i];
            bool hot = (st->hoveredBtn == i);
            if (hot) {
                Gdiplus::GraphicsPath bp;
                AddRoundedRectPath(bp, static_cast<float>(br.left),
                                   static_cast<float>(br.top),
                                   static_cast<float>(br.right - br.left),
                                   static_cast<float>(br.bottom - br.top),
                                   7.0f);
                Gdiplus::SolidBrush hb(Gdiplus::Color(70, 255, 255, 255));
                g.FillPath(&hb, &bp);
            }
            DrawToastVectorIcon(
                g, i, br,
                hot ? Gdiplus::Color(255, 255, 255, 255)
                    : Gdiplus::Color(225, 225, 225, 232));
        }

        // Small tooltip pill above hovered button
        if (st->hoveredBtn >= 0 && st->hoveredBtn < 4) {
            const RECT& br = st->btnRects[st->hoveredBtn];
            float tw = 64.0f;
            float th = 22.0f;
            float tx = (br.left + br.right) * 0.5f - tw * 0.5f;
            float ty = barY - th - 6.0f;
            Gdiplus::GraphicsPath tp;
            AddRoundedRectPath(tp, tx, ty, tw, th, 6.0f);
            Gdiplus::SolidBrush tbg(Gdiplus::Color(230, 18, 18, 20));
            g.FillPath(&tbg, &tp);

            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font tf(&ff, 8.5f, Gdiplus::FontStyleRegular,
                             Gdiplus::UnitPoint);
            Gdiplus::SolidBrush tbrush(Gdiplus::Color(255, 245, 245, 245));
            Gdiplus::StringFormat sf;
            sf.SetAlignment(Gdiplus::StringAlignmentCenter);
            sf.SetLineAlignment(Gdiplus::StringAlignmentCenter);
            g.DrawString(kLabels[st->hoveredBtn], -1, &tf,
                         Gdiplus::RectF(tx, ty, tw, th), &sf, &tbrush);
        }
    }

    // Subtle outer border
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
                if (!st->clickUrl.empty()) {
                    ShellExecuteW(nullptr, L"open", st->clickUrl.c_str(),
                                  nullptr, nullptr, SW_SHOWNORMAL);
                }
                DestroyWindow(hwnd);
                return 0;
            }

            int btn = HitTestToastButton(st, x, y);
            if (btn == static_cast<int>(ToastButtonId::Pin)) {
                auto img = st->artifact.image;
                DestroyWindow(hwnd);
                if (img) SpawnPinWindow(std::move(img));
            } else if (btn == static_cast<int>(ToastButtonId::Upload)) {
                CaptureArtifact copy = st->artifact;
                auto cfg = GetSettingsCopy();
                DestroyWindow(hwnd);
                RunUploadAsync(std::move(copy), std::move(cfg), nullptr);
            } else if (btn == static_cast<int>(ToastButtonId::Ocr)) {
                auto img = st->artifact.image;
                auto cfg = GetSettingsCopy();
                DestroyWindow(hwnd);
                if (img) RunOcrAsync(std::move(img), cfg.ocrLanguage);
            } else if (btn == static_cast<int>(ToastButtonId::OpenFolder)) {
                std::wstring path = st->artifact.filePath;
                DestroyWindow(hwnd);
                if (!path.empty()) OpenFolderAndSelectFile(path);
            } else {
                std::wstring target = !st->artifact.uploadedUrl.empty()
                                          ? st->artifact.uploadedUrl
                                          : st->artifact.filePath;
                DestroyWindow(hwnd);
                if (!target.empty()) {
                    ShellExecuteW(nullptr, L"open", target.c_str(), nullptr,
                                  nullptr, SW_SHOWNORMAL);
                }
            }
            return 0;
        }
        case WM_RBUTTONUP:
        case WM_XBUTTONUP: {
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_MBUTTONUP: {
            if (st && !st->isStatusOnly) {
                CaptureArtifact copy = st->artifact;
                auto cfg = GetSettingsCopy();
                DestroyWindow(hwnd);
                RunUploadAsync(std::move(copy), std::move(cfg), nullptr);
            } else {
                DestroyWindow(hwnd);
            }
            return 0;
        }
        case WM_TIMER: {
            if (wParam == kTimerToastTick && st) {
                ULONGLONG now = GetTickCount64();
                ULONGLONG dt = now - st->lastTick;
                st->lastTick = now;

                // Fade-in first 140ms
                ULONGLONG age = now - st->createdTick;
                if (age < 140) {
                    BYTE alpha =
                        static_cast<BYTE>(std::clamp((age * 248) / 140, 20ULL, 248ULL));
                    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);
                    return 0;
                }

                if (st->mouseInside) {
                    // Pause timer while hovering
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
                        BYTE alpha = static_cast<BYTE>(
                            std::clamp(static_cast<int>(ratio * 248.0), 0, 248));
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

POINT ComputeToastOrigin(const std::wstring& placement, int w, int h) {
    POINT cursor{};
    GetCursorPos(&cursor);
    HMONITOR mon = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    RECT wa = mi.rcWork;

    int x = wa.right - w - kToastMargin;
    int y = wa.top + kToastMargin;
    if (placement == L"BottomRight") {
        x = wa.right - w - kToastMargin;
        y = wa.bottom - h - kToastMargin;
    } else if (placement == L"TopLeft") {
        x = wa.left + kToastMargin;
        y = wa.top + kToastMargin;
    } else if (placement == L"BottomLeft") {
        x = wa.left + kToastMargin;
        y = wa.bottom - h - kToastMargin;
    }
    return {x, y};
}

void ShowToastInternal(ToastState* st) {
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

    POINT pos = ComputeToastOrigin(cfg.toastPlacement, st->winW, st->winH);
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
    auto* st = new ToastState();
    st->isStatusOnly = false;
    st->artifact = std::move(*art);
    st->gdipBmp = CreateGdiplusBitmapFromBgra(*st->artifact.image);

    // Smart sizing within Blink's 400x300 box, minimum enough for the 4 buttons
    int minW = 4 * kToastBtnSize + 3 * kToastBtnGap + 36;
    int minH = 120;
    double aspect = static_cast<double>(st->artifact.image->width) /
                    static_cast<double>(st->artifact.image->height);
    int w = kToastMaxW;
    int h = static_cast<int>(w / aspect);
    if (h > kToastMaxH) {
        h = kToastMaxH;
        w = static_cast<int>(h * aspect);
    }
    st->winW = std::clamp(w, minW, kToastMaxW);
    st->winH = std::clamp(h, minH, kToastMaxH);
    LayoutToastButtons(st);
    ShowToastInternal(st);
}

void ShowStatusToast(std::unique_ptr<StatusToastPayload> p) {
    if (!p) return;
    auto* st = new ToastState();
    st->isStatusOnly = true;
    st->isError = p->isError;
    st->title = std::move(p->title);
    st->subtitle = std::move(p->subtitle);
    st->clickUrl = std::move(p->clickUrl);
    st->winW = 340;
    st->winH = 74;
    ShowToastInternal(st);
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

    std::shared_ptr<BgraImage> frozenScreen;
    std::vector<RECT> windowRects;  // in overlay client coordinates (0..virtW)

    // Precomputed GDI bitmaps for <1ms zero-flicker repainting
    HDC brightDc = nullptr;
    HBITMAP brightBmp = nullptr;
    HGDIOBJ brightOld = nullptr;

    HDC dimDc = nullptr;
    HBITMAP dimBmp = nullptr;
    HGDIOBJ dimOld = nullptr;

    HDC backDc = nullptr;
    HBITMAP backBmp = nullptr;
    HGDIOBJ backOld = nullptr;

    bool dragging = false;
    bool hasSelection = false;
    bool confirmedSelection = false;
    POINT dragStart{};
    POINT cursorPos{};
    RECT activeRect{};  // currently dragged or hovered rect (client coords)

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

void PrepareOverlaySurfaces(OverlayState* st, HWND hwnd) {
    HDC winDc = GetDC(hwnd);
    if (!winDc || !st->frozenScreen || !st->frozenScreen->Valid()) {
        if (winDc) ReleaseDC(hwnd, winDc);
        return;
    }

    const int w = st->virtW;
    const int h = st->virtH;
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    // 1. Bright surface
    void* brightBits = nullptr;
    st->brightDc = CreateCompatibleDC(winDc);
    st->brightBmp = CreateDIBSection(winDc, &bmi, DIB_RGB_COLORS, &brightBits,
                                     nullptr, 0);
    st->brightOld = SelectObject(st->brightDc, st->brightBmp);
    if (brightBits) {
        std::memcpy(brightBits, st->frozenScreen->pixels.data(),
                    st->frozenScreen->pixels.size());
    }

    // 2. Dimmed surface (pre-multiplied by (100 - dimStrength)%)
    void* dimBits = nullptr;
    st->dimDc = CreateCompatibleDC(winDc);
    st->dimBmp =
        CreateDIBSection(winDc, &bmi, DIB_RGB_COLORS, &dimBits, nullptr, 0);
    st->dimOld = SelectObject(st->dimDc, st->dimBmp);
    if (dimBits) {
        const uint32_t keep =
            static_cast<uint32_t>(100 - st->cfg.backgroundDimStrength);
        const uint8_t* src = st->frozenScreen->pixels.data();
        auto* dst = static_cast<uint8_t*>(dimBits);
        const size_t total = st->frozenScreen->pixels.size();
        for (size_t i = 0; i < total; i += 4) {
            dst[i + 0] = static_cast<uint8_t>((src[i + 0] * keep) / 100);
            dst[i + 1] = static_cast<uint8_t>((src[i + 1] * keep) / 100);
            dst[i + 2] = static_cast<uint8_t>((src[i + 2] * keep) / 100);
            dst[i + 3] = 255;
        }
    }

    // 3. Backbuffer
    st->backDc = CreateCompatibleDC(winDc);
    st->backBmp = CreateCompatibleBitmap(winDc, w, h);
    st->backOld = SelectObject(st->backDc, st->backBmp);

    ReleaseDC(hwnd, winDc);
}

void PaintOverlay(OverlayState* st, HDC hdc) {
    if (!st || !st->backDc || !st->dimDc || !st->brightDc) return;
    const int w = st->virtW;
    const int h = st->virtH;

    // 1. Dimmed full desktop backdrop
    BitBlt(st->backDc, 0, 0, w, h, st->dimDc, 0, 0, SRCCOPY);

    // 2. Determine highlighted rectangle (dragged selection OR detected window)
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

    // 3. Bright undimmed cutout inside selection
    if (drawSel) {
        int sw = sel.right - sel.left;
        int sh = sel.bottom - sel.top;
        BitBlt(st->backDc, sel.left, sel.top, sw, sh, st->brightDc, sel.left,
               sel.top, SRCCOPY);
    }

    // 4. Crisp vector UI overlays
    Gdiplus::Graphics g(st->backDc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetTextRenderingHint(Gdiplus::TextRenderingHintClearTypeGridFit);

    const BYTE ar = GetRValue(st->cfg.accentColor);
    const BYTE ag = GetGValue(st->cfg.accentColor);
    const BYTE ab = GetBValue(st->cfg.accentColor);

    // Optional screen crosshair
    if (st->cfg.showCrosshair) {
        Gdiplus::Pen chPen(Gdiplus::Color(110, ar, ag, ab), 1.0f);
        g.DrawLine(&chPen, 0, st->cursorPos.y, w, st->cursorPos.y);
        g.DrawLine(&chPen, st->cursorPos.x, 0, st->cursorPos.x, h);
    }

    if (drawSel) {
        int sw = sel.right - sel.left;
        int sh = sel.bottom - sel.top;

        // Subtle dark outer halo for crisp contrast on bright backgrounds
        Gdiplus::Pen shadowPen(Gdiplus::Color(160, 0, 0, 0), 3.0f);
        g.DrawRectangle(&shadowPen, sel.left, sel.top, sw - 1, sh - 1);

        // Main Blink border (red tint for GIF mode, white/accent for Screenshot)
        Gdiplus::Color borderCol =
            (st->purpose == OverlayPurpose::GifRegion)
                ? Gdiplus::Color(255, 255, 78, 78)
                : Gdiplus::Color(255, ar, ag, ab);
        Gdiplus::Pen mainPen(borderCol, isDragBox ? 2.0f : 1.75f);
        g.DrawRectangle(&mainPen, sel.left, sel.top, sw - 1, sh - 1);

        // Size badge during drag or when ShowInfo is enabled
        if (isDragBox || st->cfg.showInfo) {
            wchar_t badge[96];
            if (st->purpose == OverlayPurpose::GifRegion) {
                swprintf_s(badge, L"GIF  %d \x00D7 %d", sw, sh);
            } else {
                swprintf_s(badge, L"%d \x00D7 %d", sw, sh);
            }
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font font(&ff, 9.0f, Gdiplus::FontStyleBold,
                               Gdiplus::UnitPoint);
            Gdiplus::RectF measure{};
            g.MeasureString(badge, -1, &font, Gdiplus::PointF(0, 0), &measure);
            float bw = measure.Width + 14.0f;
            float bh = measure.Height + 6.0f;
            float bx = static_cast<float>(sel.left);
            float by = static_cast<float>(sel.top) - bh - 6.0f;
            if (by < 6.0f) by = static_cast<float>(sel.top) + 6.0f;
            if (bx + bw > w - 6.0f) bx = w - bw - 6.0f;

            Gdiplus::GraphicsPath bp;
            AddRoundedRectPath(bp, bx, by, bw, bh, 5.0f);
            Gdiplus::SolidBrush bbg(Gdiplus::Color(215, 20, 20, 22));
            g.FillPath(&bbg, &bp);
            Gdiplus::SolidBrush btxt(Gdiplus::Color(255, 248, 248, 248));
            g.DrawString(badge, -1, &font,
                         Gdiplus::PointF(bx + 7.0f, by + 3.0f), &btxt);
        }
    }

    // Optional Pixel Magnifier & Color Info
    if ((st->cfg.showMagnifier || st->cfg.showInfo) && st->frozenScreen &&
        st->frozenScreen->Valid()) {
        int px = std::clamp(static_cast<int>(st->cursorPos.x), 0, w - 1);
        int py = std::clamp(static_cast<int>(st->cursorPos.y), 0, h - 1);
        const uint8_t* p =
            st->frozenScreen->pixels.data() +
            (static_cast<size_t>(py) * static_cast<size_t>(w) +
             static_cast<size_t>(px)) *
                4;
        BYTE cb = p[0], cg = p[1], cr = p[2];

        int boxW = st->cfg.showMagnifier ? 150 : 156;
        int boxH = st->cfg.showMagnifier ? 178 : 54;
        int ox = st->cursorPos.x + 22;
        int oy = st->cursorPos.y + 22;
        if (ox + boxW > w - 8) ox = st->cursorPos.x - boxW - 22;
        if (oy + boxH > h - 8) oy = st->cursorPos.y - boxH - 22;

        Gdiplus::GraphicsPath mp;
        AddRoundedRectPath(mp, static_cast<float>(ox), static_cast<float>(oy),
                           static_cast<float>(boxW), static_cast<float>(boxH),
                           8.0f);
        Gdiplus::SolidBrush mbg(Gdiplus::Color(225, 22, 22, 24));
        Gdiplus::Pen mborder(Gdiplus::Color(90, 255, 255, 255), 1.0f);
        g.FillPath(&mbg, &mp);
        g.DrawPath(&mborder, &mp);

        if (st->cfg.showMagnifier) {
            constexpr int kGrid = 15;
            constexpr int kCell = 9;
            int gx = ox + (boxW - kGrid * kCell) / 2;
            int gy = oy + 8;
            int half = kGrid / 2;
            for (int dy = -half; dy <= half; ++dy) {
                for (int dx = -half; dx <= half; ++dx) {
                    int sx = std::clamp(px + dx, 0, w - 1);
                    int sy = std::clamp(py + dy, 0, h - 1);
                    const uint8_t* sp =
                        st->frozenScreen->pixels.data() +
                        (static_cast<size_t>(sy) * static_cast<size_t>(w) +
                         static_cast<size_t>(sx)) *
                            4;
                    Gdiplus::SolidBrush cbBrush(
                        Gdiplus::Color(255, sp[2], sp[1], sp[0]));
                    g.FillRectangle(&cbBrush, gx + (dx + half) * kCell,
                                    gy + (dy + half) * kCell, kCell, kCell);
                }
            }
            Gdiplus::Pen centerPen(Gdiplus::Color(255, 255, 255, 255), 1.5f);
            g.DrawRectangle(&centerPen, gx + half * kCell, gy + half * kCell,
                            kCell, kCell);
        }

        wchar_t info[96];
        swprintf_s(info, L"X:%d Y:%d\n#%02X%02X%02X", st->virtX + px,
                   st->virtY + py, cr, cg, cb);
        Gdiplus::FontFamily ff(L"Consolas");
        Gdiplus::Font infFont(&ff, 8.5f, Gdiplus::FontStyleRegular,
                              Gdiplus::UnitPoint);
        Gdiplus::SolidBrush itxt(Gdiplus::Color(245, 235, 235, 240));
        float ty = st->cfg.showMagnifier ? static_cast<float>(oy + 146)
                                         : static_cast<float>(oy + 10);
        g.DrawString(info, -1, &infFont,
                     Gdiplus::PointF(static_cast<float>(ox + 10), ty), &itxt);
    }

    // 5. Present single-blit backbuffer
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

    if (purpose == OverlayPurpose::Screenshot && st->frozenScreen) {
        cropped = CropBgraImage(*st->frozenScreen, clientRc.left, clientRc.top,
                                rw, rh);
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
                // Single click -> capture detected window under cursor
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
                // X1 = Capture Fullscreen (matching Blink RegionCaptureActionX1Click)
                CompleteOverlayWithClientRect(st, {0, 0, st->virtW, st->virtH});
            } else if (btn == XBUTTON2) {
                // X2 = Capture Active Monitor (matching Blink RegionCaptureActionX2Click)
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
            // Pixel nudging with arrow keys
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

    // Dismiss existing toast so it isn't captured in the screenshot
    if (g_activeToast && g_activeToast->hwnd && IsWindow(g_activeToast->hwnd)) {
        DestroyWindow(g_activeToast->hwnd);
    }

    ModSettings cfg = GetSettingsCopy();
    std::wstring fgProc = GetForegroundProcessStem();
    auto rawWindows = EnumerateVisibleWindows();

    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN);
    int vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 0 || vh <= 0) return;

    auto screen = CaptureScreenRect(vx, vy, vw, vh, cfg.showCursor);
    if (!screen || !screen->Valid()) return;

    auto* st = new OverlayState();
    st->purpose = purpose;
    st->cfg = std::move(cfg);
    st->foregroundProcess = std::move(fgProc);
    st->virtX = vx;
    st->virtY = vy;
    st->virtW = vw;
    st->virtH = vh;
    st->frozenScreen = std::move(screen);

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

    HWND hwnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kClassOverlay, L"Blink Region",
        WS_POPUP, vx, vy, vw, vh, nullptr, nullptr, g_hInstance, st);
    if (!hwnd) {
        delete st;
        return;
    }
    st->hwnd = hwnd;
    g_activeOverlay = st;

    PrepareOverlaySurfaces(st, hwnd);
    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ============================================================================
// GIF Screen Recorder (Border + Floating Control Pill + Frame Capture)
// ============================================================================

struct GifRecorderState {
    HWND borderWnd = nullptr;
    HWND controlsWnd = nullptr;
    RECT region{};
    std::wstring processName;
    int fps = 15;
    int maxSeconds = 60;
    ULONGLONG startTick = 0;
    std::vector<std::shared_ptr<BgraImage>> frames;

    RECT stopBtnRect{};
    RECT abortBtnRect{};
    int hoveredBtn = -1;  // 0=stop, 1=abort
    bool finishing = false;
};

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

    if (!save || rec->frames.empty()) {
        delete rec;
        if (!save) PostStatusToast(L"GIF Recording Aborted", L"Recording discarded.");
        return;
    }

    auto frames = std::move(rec->frames);
    auto procName = std::move(rec->processName);
    int fps = rec->fps;
    delete rec;

    PostStatusToast(L"Encoding GIF...", L"Building animated GIF...");

    auto cfg = GetSettingsCopy();
    g_bgTaskCount.fetch_add(1);
    std::thread([frames = std::move(frames), procName = std::move(procName),
                 fps, cfg = std::move(cfg)]() {
        struct Guard {
            ~Guard() { g_bgTaskCount.fetch_sub(1); }
        } guard;

        CoInitializeEx(nullptr, COINIT_MULTITHREADED);

        std::wstring outPath = BuildOutputFilePath(cfg, procName, L"gif");
        bool ok = EncodeGifViaFfmpeg(cfg.ffmpegPath, frames, fps, outPath);
        if (!ok) {
            ok = EncodeGifNativeWic(frames, fps, outPath);
        }

        CoUninitialize();

        if (!ok) {
            PostStatusToast(L"GIF Failed", L"Could not encode GIF file.", L"",
                            true);
            return;
        }

        CopyFileToClipboard(outPath);

        if (cfg.showToast && g_hostWnd && !g_stopping.load()) {
            auto* art = new CaptureArtifact{frames[0], outPath, L"", procName,
                                            true};
            if (!PostMessageW(g_hostWnd, kMsgShowCaptureToast, 0,
                              reinterpret_cast<LPARAM>(art))) {
                delete art;
            }
        }
    }).detach();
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
        // Transparent interior key = RGB(255, 0, 255)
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

            // Red pulsing REC dot
            ULONGLONG elapsed =
                rec ? ((GetTickCount64() - rec->startTick) / 1000) : 0;
            bool pulse = ((GetTickCount64() / 450) % 2) == 0;
            Gdiplus::SolidBrush dotBrush(
                pulse ? Gdiplus::Color(255, 255, 68, 68)
                      : Gdiplus::Color(160, 200, 50, 50));
            g.FillEllipse(&dotBrush, 12.0f, (h - 10.0f) * 0.5f, 10.0f, 10.0f);

            wchar_t timerTxt[32];
            swprintf_s(timerTxt, L"GIF %02llu:%02llu", elapsed / 60,
                       elapsed % 60);
            Gdiplus::FontFamily ff(L"Segoe UI");
            Gdiplus::Font font(&ff, 9.2f, Gdiplus::FontStyleBold,
                               Gdiplus::UnitPoint);
            Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 245, 245, 245));
            g.DrawString(timerTxt, -1, &font, Gdiplus::PointF(28.0f, 9.0f),
                         &whiteBrush);

            if (rec) {
                auto drawBtn = [&](const RECT& br, const wchar_t* label,
                                   bool primary, bool hot) {
                    Gdiplus::GraphicsPath p;
                    AddRoundedRectPath(
                        p, static_cast<float>(br.left),
                        static_cast<float>(br.top),
                        static_cast<float>(br.right - br.left),
                        static_cast<float>(br.bottom - br.top), 6.0f);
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
                int w = rec->region.right - rec->region.left;
                int h = rec->region.bottom - rec->region.top;
                auto frame =
                    CaptureScreenRect(rec->region.left, rec->region.top, w, h,
                                      true);
                if (frame) rec->frames.push_back(std::move(frame));
                InvalidateRect(hwnd, nullptr, FALSE);

                ULONGLONG elapsedMs = GetTickCount64() - rec->startTick;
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
    // Align to even dimensions for ffmpeg compatibility
    if (w & 1) --w;
    if (h & 1) --h;
    if (w < 16 || h < 16) return;
    screenRect.right = screenRect.left + w;
    screenRect.bottom = screenRect.top + h;

    ModSettings cfg = GetSettingsCopy();
    auto* rec = new GifRecorderState();
    rec->region = screenRect;
    rec->processName = std::move(processName);
    rec->fps = cfg.gifFps;
    rec->maxSeconds = cfg.gifMaxSeconds;
    rec->startTick = GetTickCount64();

    // 1. Click-through recording border outside the capture rect by 2px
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

    // 2. Floating control bar (below or above region)
    constexpr int kBarW = 244;
    constexpr int kBarH = 38;
    int bx = screenRect.left + (w - kBarW) / 2;
    int by = screenRect.bottom + 8;

    HMONITOR mon =
        MonitorFromPoint({screenRect.left, screenRect.top},
                         MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(mon, &mi)) {
        if (by + kBarH > mi.rcWork.bottom) by = screenRect.top - kBarH - 8;
        if (by < mi.rcWork.top) by = mi.rcWork.top + 8;
        bx = std::clamp(bx, static_cast<int>(mi.rcWork.left + 8),
                        static_cast<int>(mi.rcWork.right - kBarW - 8));
    }

    rec->stopBtnRect = {112, 6, 172, 32};
    rec->abortBtnRect = {178, 6, 236, 32};
    g_gifRecorder = rec;

    rec->controlsWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kClassRecControls,
        L"Blink GIF Controls", WS_POPUP, bx, by, kBarW, kBarH, nullptr, nullptr,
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
// Interactive Dark Blink Settings & Live Hotkey Recorder Window
// ============================================================================

struct SettingsWndState;
SettingsWndState* g_settingsWnd = nullptr;
HHOOK g_hotkeyRecordHook = nullptr;

std::wstring VkAndModsToString(UINT vk,
                               bool ctrl,
                               bool alt,
                               bool shift,
                               bool win) {
    // Ignore bare modifier presses
    if (vk == VK_CONTROL || vk == VK_LCONTROL || vk == VK_RCONTROL ||
        vk == VK_MENU || vk == VK_LMENU || vk == VK_RMENU || vk == VK_SHIFT ||
        vk == VK_LSHIFT || vk == VK_RSHIFT || vk == VK_LWIN || vk == VK_RWIN) {
        return {};
    }

    std::wstring keyName;
    if (vk >= VK_F1 && vk <= VK_F24) {
        wchar_t buf[16];
        swprintf_s(buf, L"F%u", vk - VK_F1 + 1);
        keyName = buf;
    } else if (vk == VK_SNAPSHOT) {
        keyName = L"PrintScreen";
    } else if (vk == VK_INSERT) {
        keyName = L"Insert";
    } else if (vk == VK_DELETE) {
        keyName = L"Delete";
    } else if (vk == VK_HOME) {
        keyName = L"Home";
    } else if (vk == VK_END) {
        keyName = L"End";
    } else if (vk == VK_PRIOR) {
        keyName = L"PageUp";
    } else if (vk == VK_NEXT) {
        keyName = L"PageDown";
    } else if (vk == VK_PAUSE) {
        keyName = L"Pause";
    } else if (vk == VK_SCROLL) {
        keyName = L"ScrollLock";
    } else if (vk == VK_SPACE) {
        keyName = L"Space";
    } else if (vk == VK_TAB) {
        keyName = L"Tab";
    } else if ((vk >= 'A' && vk <= 'Z') || (vk >= '0' && vk <= '9')) {
        keyName.push_back(static_cast<wchar_t>(vk));
    } else {
        UINT ch = MapVirtualKeyW(vk, MAPVK_VK_TO_CHAR) & 0xFFFF;
        if (ch >= 33 && ch <= 126) {
            keyName.push_back(static_cast<wchar_t>(towupper(static_cast<wint_t>(ch))));
        } else {
            wchar_t buf[16];
            swprintf_s(buf, L"0x%02X", vk);
            keyName = buf;
        }
    }

    std::wstring out;
    if (ctrl) out += L"Ctrl+";
    if (alt) out += L"Alt+";
    if (shift) out += L"Shift+";
    if (win) out += L"Win+";
    out += keyName;
    return out;
}

void UnregisterAllHotkeys(HWND hwnd);
void RegisterAllHotkeys(HWND hwnd);

enum SettingsCtrlId : int {
    kIdHkRegion = 1001,
    kIdHkGif = 1002,
    kIdHkFull = 1003,
    kIdHkWin = 1004,
    kIdFolderEdit = 1010,
    kIdFolderBrowse = 1011,
    kIdChkClipboard = 1020,
    kIdChkSave = 1021,
    kIdChkQuick = 1022,
    kIdChkDetect = 1023,
    kIdChkToast = 1024,
    kIdChkCursor = 1025,
    kIdChkInfo = 1026,
    kIdChkMagnifier = 1027,
    kIdCmbToastPos = 1030,
    kIdCmbPrefix = 1031,
    kIdCmbUpload = 1032,
    kIdEditDim = 1033,
    kIdEditGifFps = 1034,
    kIdEditOcrLang = 1035,
    kIdBtnReset = 1040,
    kIdBtnCancel = 1041,
    kIdBtnSave = 1042,
};

struct SettingsWndState {
    HWND hwnd = nullptr;
    HFONT uiFont = nullptr;
    HFONT boldFont = nullptr;
    HBRUSH bgBrush = nullptr;
    HBRUSH editBrush = nullptr;

    std::wstring hkValues[4];  // Region, Gif, Fullscreen, ActiveWindow
    int recordingIndex = -1;   // 0..3 when actively capturing key combo

    HWND hkButtons[4]{};
    HWND folderEdit = nullptr;
    HWND chkClipboard = nullptr;
    HWND chkSave = nullptr;
    HWND chkQuick = nullptr;
    HWND chkDetect = nullptr;
    HWND chkToast = nullptr;
    HWND chkCursor = nullptr;
    HWND chkInfo = nullptr;
    HWND chkMagnifier = nullptr;
    HWND cmbToastPos = nullptr;
    HWND cmbPrefix = nullptr;
    HWND cmbUpload = nullptr;
    HWND editDim = nullptr;
    HWND editGifFps = nullptr;
    HWND editOcrLang = nullptr;

    ~SettingsWndState() {
        if (uiFont) DeleteObject(uiFont);
        if (boldFont) DeleteObject(boldFont);
        if (bgBrush) DeleteObject(bgBrush);
        if (editBrush) DeleteObject(editBrush);
    }
};

void StopHotkeyRecording(SettingsWndState* st) {
    if (g_hotkeyRecordHook) {
        UnhookWindowsHookEx(g_hotkeyRecordHook);
        g_hotkeyRecordHook = nullptr;
    }
    if (st && st->recordingIndex >= 0 && st->recordingIndex < 4) {
        int idx = st->recordingIndex;
        st->recordingIndex = -1;
        std::wstring label =
            st->hkValues[idx].empty() ? L"(Disabled)" : st->hkValues[idx];
        if (st->hkButtons[idx]) {
            SetWindowTextW(st->hkButtons[idx], label.c_str());
        }
    }
    if (g_hostWnd && !g_stopping.load()) {
        RegisterAllHotkeys(g_hostWnd);
    }
}

LRESULT CALLBACK HotkeyRecordLLProc(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && g_settingsWnd &&
        g_settingsWnd->recordingIndex >= 0 &&
        (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        UINT vk = kb->vkCode;

        if (vk == VK_ESCAPE) {
            PostMessageW(g_settingsWnd->hwnd, kMsgHotkeyRecorded, 0, 0);
            return 1;
        }
        if (vk == VK_BACK || vk == VK_DELETE) {
            PostMessageW(g_settingsWnd->hwnd, kMsgHotkeyRecorded, 1, 0);
            return 1;
        }

        bool ctrl = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
        bool alt = (GetAsyncKeyState(VK_MENU) & 0x8000) != 0;
        bool shift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
        bool win = ((GetAsyncKeyState(VK_LWIN) & 0x8000) != 0) ||
                   ((GetAsyncKeyState(VK_RWIN) & 0x8000) != 0);

        std::wstring recorded = VkAndModsToString(vk, ctrl, alt, shift, win);
        if (!recorded.empty()) {
            auto* str = new std::wstring(std::move(recorded));
            if (!PostMessageW(g_settingsWnd->hwnd, kMsgHotkeyRecorded, 2,
                              reinterpret_cast<LPARAM>(str))) {
                delete str;
            }
            return 1;
        }
    }
    return CallNextHookEx(g_hotkeyRecordHook, code, wParam, lParam);
}

void StartHotkeyRecording(SettingsWndState* st, int idx) {
    if (!st || idx < 0 || idx >= 4) return;
    if (st->recordingIndex == idx) {
        StopHotkeyRecording(st);
        return;
    }
    StopHotkeyRecording(st);
    if (g_hostWnd) UnregisterAllHotkeys(g_hostWnd);

    st->recordingIndex = idx;
    SetWindowTextW(st->hkButtons[idx], L"Press key... (Esc cancel / Bksp clear)");
    g_hotkeyRecordHook = SetWindowsHookExW(WH_KEYBOARD_LL, HotkeyRecordLLProc,
                                           g_hInstance, 0);
}

std::wstring BrowseForFolderNative(HWND owner, const std::wstring& initial) {
    std::wstring result;
    ComPtr<IFileOpenDialog> dlg;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                   CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dlg)))) {
        DWORD opts = 0;
        dlg->GetOptions(&opts);
        dlg->SetOptions(opts | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
        dlg->SetTitle(L"Select Blink Screenshots Folder");

        std::wstring expanded = ExpandEnvPath(initial);
        if (!expanded.empty()) {
            ComPtr<IShellItem> folderItem;
            if (SUCCEEDED(SHCreateItemFromParsingName(
                    expanded.c_str(), nullptr, IID_PPV_ARGS(&folderItem)))) {
                dlg->SetFolder(folderItem.Get());
            }
        }

        if (SUCCEEDED(dlg->Show(owner))) {
            ComPtr<IShellItem> item;
            if (SUCCEEDED(dlg->GetResult(&item)) && item) {
                PWSTR path = nullptr;
                if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                    path) {
                    result = path;
                    CoTaskMemFree(path);
                }
            }
        }
    }
    return result;
}

void PopulateSettingsControls(SettingsWndState* st, const ModSettings& cfg) {
    st->hkValues[0] = cfg.regionHotkey;
    st->hkValues[1] = cfg.gifHotkey;
    st->hkValues[2] = cfg.fullscreenHotkey;
    st->hkValues[3] = cfg.activeWindowHotkey;
    for (int i = 0; i < 4; ++i) {
        std::wstring label =
            st->hkValues[i].empty() ? L"(Disabled)" : st->hkValues[i];
        SetWindowTextW(st->hkButtons[i], label.c_str());
    }

    SetWindowTextW(st->folderEdit, cfg.saveDirectory.c_str());
    SendMessageW(st->chkClipboard, BM_SETCHECK,
                 cfg.copyToClipboard ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkSave, BM_SETCHECK,
                 cfg.saveToFile ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkQuick, BM_SETCHECK,
                 cfg.quickCapture ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkDetect, BM_SETCHECK,
                 cfg.detectWindows ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkToast, BM_SETCHECK,
                 cfg.showToast ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkCursor, BM_SETCHECK,
                 cfg.showCursor ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkInfo, BM_SETCHECK,
                 cfg.showInfo ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(st->chkMagnifier, BM_SETCHECK,
                 cfg.showMagnifier ? BST_CHECKED : BST_UNCHECKED, 0);

    int posIdx = 0;
    if (cfg.toastPlacement == L"BottomRight") posIdx = 1;
    else if (cfg.toastPlacement == L"TopLeft") posIdx = 2;
    else if (cfg.toastPlacement == L"BottomLeft") posIdx = 3;
    SendMessageW(st->cmbToastPos, CB_SETCURSEL, posIdx, 0);

    int pfxIdx = 0;
    if (cfg.filenamePrefix == L"blink") pfxIdx = 1;
    else if (cfg.filenamePrefix == L"timestamp") pfxIdx = 2;
    SendMessageW(st->cmbPrefix, CB_SETCURSEL, pfxIdx, 0);

    int upIdx = 0;
    if (cfg.uploadProvider == L"catbox") upIdx = 1;
    else if (cfg.uploadProvider == L"litterbox") upIdx = 2;
    else if (cfg.uploadProvider == L"custom") upIdx = 3;
    SendMessageW(st->cmbUpload, CB_SETCURSEL, upIdx, 0);

    wchar_t numBuf[32];
    swprintf_s(numBuf, L"%d", cfg.backgroundDimStrength);
    SetWindowTextW(st->editDim, numBuf);
    swprintf_s(numBuf, L"%d", cfg.gifFps);
    SetWindowTextW(st->editGifFps, numBuf);
    SetWindowTextW(st->editOcrLang, cfg.ocrLanguage.c_str());
}

LRESULT CALLBACK SettingsWndProc(HWND hwnd,
                                 UINT msg,
                                 WPARAM wParam,
                                 LPARAM lParam) {
    auto* st = reinterpret_cast<SettingsWndState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (msg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return TRUE;
        }
        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(240, 240, 244));
            SetBkColor(hdc, RGB(28, 28, 32));
            return reinterpret_cast<LRESULT>(st->bgBrush);
        }
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(245, 245, 248));
            SetBkColor(hdc, RGB(44, 44, 50));
            return reinterpret_cast<LRESULT>(st->editBrush);
        }
        case WM_ERASEBKGND: {
            if (!st) break;
            HDC hdc = reinterpret_cast<HDC>(wParam);
            RECT rc{};
            GetClientRect(hwnd, &rc);
            FillRect(hdc, &rc, st->bgBrush);
            return 1;
        }
        case kMsgHotkeyRecorded: {
            if (!st) return 0;
            int idx = st->recordingIndex;
            if (wParam == 1 && idx >= 0 && idx < 4) {
                st->hkValues[idx].clear();
            } else if (wParam == 2) {
                std::unique_ptr<std::wstring> str(
                    reinterpret_cast<std::wstring*>(lParam));
                if (str && idx >= 0 && idx < 4) {
                    st->hkValues[idx] = *str;
                }
            }
            StopHotkeyRecording(st);
            return 0;
        }
        case WM_COMMAND: {
            if (!st) break;
            int id = LOWORD(wParam);
            int notif = HIWORD(wParam);
            if (notif != BN_CLICKED) break;

            if (id >= kIdHkRegion && id <= kIdHkWin) {
                StartHotkeyRecording(st, id - kIdHkRegion);
                return 0;
            }
            if (id == kIdFolderBrowse) {
                StopHotkeyRecording(st);
                wchar_t cur[MAX_PATH * 2]{};
                GetWindowTextW(st->folderEdit, cur,
                               static_cast<int>(std::size(cur)));
                std::wstring picked = BrowseForFolderNative(hwnd, cur);
                if (!picked.empty()) {
                    SetWindowTextW(st->folderEdit, picked.c_str());
                }
                return 0;
            }
            if (id == kIdBtnReset) {
                StopHotkeyRecording(st);
                LoadModSettings(true);
                auto cfg = GetSettingsCopy();
                PopulateSettingsControls(st, cfg);
                if (g_hostWnd) RegisterAllHotkeys(g_hostWnd);
                PostStatusToast(L"Settings Reset",
                                L"Restored Windhawk Settings tab values.");
                return 0;
            }
            if (id == kIdBtnCancel) {
                StopHotkeyRecording(st);
                DestroyWindow(hwnd);
                return 0;
            }
            if (id == kIdBtnSave) {
                StopHotkeyRecording(st);
                ModSettings cfg = GetSettingsCopy();
                cfg.regionHotkey = Trim(st->hkValues[0]);
                cfg.gifHotkey = Trim(st->hkValues[1]);
                cfg.fullscreenHotkey = Trim(st->hkValues[2]);
                cfg.activeWindowHotkey = Trim(st->hkValues[3]);

                wchar_t buf[MAX_PATH * 2]{};
                GetWindowTextW(st->folderEdit, buf,
                               static_cast<int>(std::size(buf)));
                std::wstring folder = Trim(buf);
                if (!folder.empty()) cfg.saveDirectory = folder;

                cfg.copyToClipboard =
                    SendMessageW(st->chkClipboard, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;
                cfg.saveToFile =
                    SendMessageW(st->chkSave, BM_GETCHECK, 0, 0) == BST_CHECKED;
                cfg.quickCapture =
                    SendMessageW(st->chkQuick, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;
                cfg.detectWindows =
                    SendMessageW(st->chkDetect, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;
                cfg.showToast =
                    SendMessageW(st->chkToast, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;
                cfg.showCursor =
                    SendMessageW(st->chkCursor, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;
                cfg.showInfo =
                    SendMessageW(st->chkInfo, BM_GETCHECK, 0, 0) == BST_CHECKED;
                cfg.showMagnifier =
                    SendMessageW(st->chkMagnifier, BM_GETCHECK, 0, 0) ==
                    BST_CHECKED;

                static constexpr const wchar_t* kPositions[4] = {
                    L"TopRight", L"BottomRight", L"TopLeft", L"BottomLeft"};
                int pIdx = static_cast<int>(
                    SendMessageW(st->cmbToastPos, CB_GETCURSEL, 0, 0));
                if (pIdx >= 0 && pIdx < 4) cfg.toastPlacement = kPositions[pIdx];

                static constexpr const wchar_t* kPrefixes[3] = {
                    L"activeApp", L"blink", L"timestamp"};
                int fxIdx = static_cast<int>(
                    SendMessageW(st->cmbPrefix, CB_GETCURSEL, 0, 0));
                if (fxIdx >= 0 && fxIdx < 3)
                    cfg.filenamePrefix = kPrefixes[fxIdx];

                static constexpr const wchar_t* kProviders[4] = {
                    L"imgur", L"catbox", L"litterbox", L"custom"};
                int upIdx = static_cast<int>(
                    SendMessageW(st->cmbUpload, CB_GETCURSEL, 0, 0));
                if (upIdx >= 0 && upIdx < 4)
                    cfg.uploadProvider = kProviders[upIdx];

                GetWindowTextW(st->editDim, buf, 32);
                cfg.backgroundDimStrength = std::clamp(_wtoi(buf), 0, 90);
                GetWindowTextW(st->editGifFps, buf, 32);
                cfg.gifFps = std::clamp(_wtoi(buf), 5, 30);
                GetWindowTextW(st->editOcrLang, buf, 64);
                std::wstring ocr = Trim(buf);
                cfg.ocrLanguage = ocr.empty() ? L"auto" : ocr;

                SaveGuiOverrides(cfg);
                {
                    std::lock_guard<std::mutex> lock(g_settingsMutex);
                    g_settings = cfg;
                }
                if (g_hostWnd) RegisterAllHotkeys(g_hostWnd);

                DestroyWindow(hwnd);
                PostStatusToast(
                    L"Blink Settings Saved",
                    L"Region: " +
                        (cfg.regionHotkey.empty() ? L"(Off)"
                                                  : cfg.regionHotkey) +
                        L"  |  GIF: " +
                        (cfg.gifHotkey.empty() ? L"(Off)" : cfg.gifHotkey));
                return 0;
            }
            break;
        }
        case WM_CLOSE: {
            StopHotkeyRecording(st);
            DestroyWindow(hwnd);
            return 0;
        }
        case WM_NCDESTROY: {
            StopHotkeyRecording(st);
            if (st) {
                if (g_settingsWnd == st) g_settingsWnd = nullptr;
                delete st;
                SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
            }
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void ShowSettingsWindow() {
    if (g_settingsWnd && g_settingsWnd->hwnd && IsWindow(g_settingsWnd->hwnd)) {
        ShowWindow(g_settingsWnd->hwnd, SW_RESTORE);
        SetForegroundWindow(g_settingsWnd->hwnd);
        return;
    }

    auto* st = new SettingsWndState();
    st->uiFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    st->boldFont = CreateFontW(-15, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                               CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                               DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    st->bgBrush = CreateSolidBrush(RGB(28, 28, 32));
    st->editBrush = CreateSolidBrush(RGB(44, 44, 50));

    constexpr int kW = 510;
    constexpr int kH = 560;
    HMONITOR mon =
        MonitorFromWindow(GetForegroundWindow(), MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    int x = (mi.rcWork.left + mi.rcWork.right - kW) / 2;
    int y = (mi.rcWork.top + mi.rcWork.bottom - kH) / 2;

    HWND hwnd = CreateWindowExW(
        WS_EX_APPWINDOW, kClassSettings, L"Blink Screenshot - Settings",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, x, y, kW, kH, nullptr, nullptr,
        g_hInstance, st);
    if (!hwnd) {
        delete st;
        return;
    }
    st->hwnd = hwnd;
    g_settingsWnd = st;
    ApplyRoundedWindowCorners(hwnd);

    auto addCtrl = [&](const wchar_t* cls, const wchar_t* text, DWORD style,
                       DWORD exStyle, int cx, int cy, int cw, int ch, int id,
                       bool bold = false) -> HWND {
        HWND c = CreateWindowExW(
            exStyle, cls, text, WS_CHILD | WS_VISIBLE | style, cx, cy, cw, ch,
            hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
            g_hInstance, nullptr);
        SendMessageW(c, WM_SETFONT,
                     reinterpret_cast<WPARAM>(bold ? st->boldFont : st->uiFont),
                     TRUE);
        return c;
    };

    int curY = 14;
    addCtrl(L"STATIC", L"Hotkeys (click a box, then press any key combo)", 0, 0,
            18, curY, 460, 20, 0, true);
    curY += 26;

    static constexpr const wchar_t* kHkLabels[4] = {
        L"Region Capture:", L"GIF Recording:", L"Fullscreen Capture:",
        L"Active Window:"};
    for (int i = 0; i < 4; ++i) {
        addCtrl(L"STATIC", kHkLabels[i], 0, 0, 20, curY + 4, 145, 22, 0);
        st->hkButtons[i] =
            addCtrl(L"BUTTON", L"", BS_PUSHBUTTON, 0, 170, curY, 305, 28,
                    kIdHkRegion + i);
        curY += 34;
    }

    curY += 8;
    addCtrl(L"STATIC", L"Screenshots Folder", 0, 0, 18, curY, 200, 20, 0, true);
    curY += 24;
    st->folderEdit = addCtrl(L"EDIT", L"", ES_AUTOHSCROLL | WS_BORDER, 0, 20,
                             curY, 365, 26, kIdFolderEdit);
    addCtrl(L"BUTTON", L"Browse...", BS_PUSHBUTTON, 0, 393, curY, 82, 26,
            kIdFolderBrowse);
    curY += 38;

    addCtrl(L"STATIC", L"Main Options", 0, 0, 18, curY, 200, 20, 0, true);
    curY += 24;
    st->chkClipboard = addCtrl(L"BUTTON", L"Copy Image to Clipboard",
                               BS_AUTOCHECKBOX, 0, 20, curY, 220, 22,
                               kIdChkClipboard);
    st->chkSave = addCtrl(L"BUTTON", L"Save Image to File", BS_AUTOCHECKBOX, 0,
                          255, curY, 220, 22, kIdChkSave);
    curY += 26;
    st->chkQuick = addCtrl(L"BUTTON", L"Quick Capture (instant)",
                           BS_AUTOCHECKBOX, 0, 20, curY, 220, 22, kIdChkQuick);
    st->chkDetect = addCtrl(L"BUTTON", L"Detect Windows on Hover",
                            BS_AUTOCHECKBOX, 0, 255, curY, 220, 22,
                            kIdChkDetect);
    curY += 26;
    st->chkToast = addCtrl(L"BUTTON", L"Show Toast Preview", BS_AUTOCHECKBOX, 0,
                           20, curY, 220, 22, kIdChkToast);
    st->chkCursor = addCtrl(L"BUTTON", L"Capture Mouse Cursor", BS_AUTOCHECKBOX,
                            0, 255, curY, 220, 22, kIdChkCursor);
    curY += 26;
    st->chkInfo = addCtrl(L"BUTTON", L"Show Size & Color Info", BS_AUTOCHECKBOX,
                          0, 20, curY, 220, 22, kIdChkInfo);
    st->chkMagnifier = addCtrl(L"BUTTON", L"Show Pixel Magnifier",
                               BS_AUTOCHECKBOX, 0, 255, curY, 220, 22,
                               kIdChkMagnifier);
    curY += 34;

    // Row 1 of dropdowns
    addCtrl(L"STATIC", L"Toast Corner:", 0, 0, 20, curY + 4, 95, 20, 0);
    st->cmbToastPos = addCtrl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL,
                              0, 120, curY, 125, 140, kIdCmbToastPos);
    SendMessageW(st->cmbToastPos, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Top Right"));
    SendMessageW(st->cmbToastPos, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Bottom Right"));
    SendMessageW(st->cmbToastPos, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Top Left"));
    SendMessageW(st->cmbToastPos, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Bottom Left"));

    addCtrl(L"STATIC", L"Upload:", 0, 0, 265, curY + 4, 65, 20, 0);
    st->cmbUpload = addCtrl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL, 0,
                            335, curY, 140, 140, kIdCmbUpload);
    SendMessageW(st->cmbUpload, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Imgur"));
    SendMessageW(st->cmbUpload, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Catbox.moe"));
    SendMessageW(st->cmbUpload, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Litterbox 24h"));
    SendMessageW(st->cmbUpload, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Custom URL"));
    curY += 34;

    // Row 2: Prefix + Dim + GIF FPS + OCR Lang
    addCtrl(L"STATIC", L"Name Prefix:", 0, 0, 20, curY + 4, 95, 20, 0);
    st->cmbPrefix = addCtrl(L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL, 0,
                            120, curY, 125, 120, kIdCmbPrefix);
    SendMessageW(st->cmbPrefix, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Active App"));
    SendMessageW(st->cmbPrefix, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Blink"));
    SendMessageW(st->cmbPrefix, CB_ADDSTRING, 0,
                 reinterpret_cast<LPARAM>(L"Timestamp"));

    addCtrl(L"STATIC", L"OCR Lang:", 0, 0, 265, curY + 4, 65, 20, 0);
    st->editOcrLang = addCtrl(L"EDIT", L"", ES_AUTOHSCROLL | WS_BORDER, 0, 335,
                              curY, 140, 24, kIdEditOcrLang);
    curY += 34;

    addCtrl(L"STATIC", L"Overlay Dim %:", 0, 0, 20, curY + 4, 95, 20, 0);
    st->editDim = addCtrl(L"EDIT", L"", ES_NUMBER | WS_BORDER, 0, 120, curY, 60,
                          24, kIdEditDim);

    addCtrl(L"STATIC", L"GIF FPS:", 0, 0, 265, curY + 4, 65, 20, 0);
    st->editGifFps = addCtrl(L"EDIT", L"", ES_NUMBER | WS_BORDER, 0, 335, curY,
                             60, 24, kIdEditGifFps);
    curY += 44;

    addCtrl(L"BUTTON", L"Reset Defaults", BS_PUSHBUTTON, 0, 20, curY, 120, 32,
            kIdBtnReset);
    addCtrl(L"BUTTON", L"Cancel", BS_PUSHBUTTON, 0, 275, curY, 90, 32,
            kIdBtnCancel);
    addCtrl(L"BUTTON", L"Save & Apply", BS_DEFPUSHBUTTON, 0, 375, curY, 100, 32,
            kIdBtnSave, true);

    auto cfg = GetSettingsCopy();
    PopulateSettingsControls(st, cfg);

    ShowWindow(hwnd, SW_SHOW);
    SetForegroundWindow(hwnd);
}

// ============================================================================
// Host Message-Only Window & Hotkey Registration
// ============================================================================

void UnregisterAllHotkeys(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyRegion);
    UnregisterHotKey(hwnd, kHotkeyGif);
    UnregisterHotKey(hwnd, kHotkeyFullscreen);
    UnregisterHotKey(hwnd, kHotkeyActiveWindow);
    UnregisterHotKey(hwnd, kHotkeySettings);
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
            Wh_Log(L"Failed to register hotkey %s (%s), err=%lu",
                   name, spec.c_str(), static_cast<unsigned long>(err));
        }
    };

    reg(kHotkeyRegion, cfg.regionHotkey, L"RegionCapture");
    reg(kHotkeyGif, cfg.gifHotkey, L"GifRecorder");
    reg(kHotkeyFullscreen, cfg.fullscreenHotkey, L"Fullscreen");
    reg(kHotkeyActiveWindow, cfg.activeWindowHotkey, L"ActiveWindow");
    reg(kHotkeySettings, cfg.settingsHotkey, L"SettingsWindow");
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
            } else if (id == kHotkeySettings) {
                ShowSettingsWindow();
            }
            return 0;
        }
        case kMsgReloadHotkeys: {
            RegisterAllHotkeys(hwnd);
            return 0;
        }
        case kMsgOpenSettings: {
            ShowSettingsWindow();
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
        case kMsgToastUploadDone: {
            std::unique_ptr<UploadResultPayload> ur(
                reinterpret_cast<UploadResultPayload*>(lParam));
            if (ur && ur->success && g_activeToast &&
                g_activeToast->hwnd == ur->targetToast) {
                g_activeToast->artifact.uploadedUrl = ur->urlOrError;
            }
            return 0;
        }
        case kMsgShutdown: {
            UnregisterAllHotkeys(hwnd);
            if (g_settingsWnd && g_settingsWnd->hwnd &&
                IsWindow(g_settingsWnd->hwnd)) {
                DestroyWindow(g_settingsWnd->hwnd);
            }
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
    regClass(kClassSettings, SettingsWndProc, 0);
}

void UnregisterWindowClasses() {
    UnregisterClassW(kClassHost, g_hInstance);
    UnregisterClassW(kClassOverlay, g_hInstance);
    UnregisterClassW(kClassToast, g_hInstance);
    UnregisterClassW(kClassPin, g_hInstance);
    UnregisterClassW(kClassRecBorder, g_hInstance);
    UnregisterClassW(kClassRecControls, g_hInstance);
    UnregisterClassW(kClassSettings, g_hInstance);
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

        MSG msg{};
        while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        g_hostWnd = nullptr;
    }

    UnregisterWindowClasses();

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    CoUninitialize();
    return 0;
}

bool IsPrimaryShellExplorer() {
    HWND tray = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!tray) return true;  // explorer just starting up
    DWORD trayPid = 0;
    GetWindowThreadProcessId(tray, &trayPid);
    return trayPid == GetCurrentProcessId();
}

}  // namespace BlinkMod

// ============================================================================
// Windhawk Mod Lifecycle Callbacks
// ============================================================================

BOOL Wh_ModInit() {
    Wh_Log(L"Blink Screenshot initializing");

    if (!BlinkMod::IsPrimaryShellExplorer()) {
        Wh_Log(L"Skipping secondary explorer.exe instance");
        return FALSE;
    }

    BlinkMod::g_singletonMutex =
        CreateMutexW(nullptr, TRUE, L"Local\\Windhawk_BlinkScreenshot_V1");
    if (!BlinkMod::g_singletonMutex ||
        GetLastError() == ERROR_ALREADY_EXISTS) {
        if (BlinkMod::g_singletonMutex) {
            CloseHandle(BlinkMod::g_singletonMutex);
            BlinkMod::g_singletonMutex = nullptr;
        }
        Wh_Log(L"Blink Screenshot already active in another instance");
        return FALSE;
    }

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&Wh_ModInit),
                       &BlinkMod::g_hInstance);

    BlinkMod::LoadModSettings();
    BlinkMod::g_stopping.store(false);

    BlinkMod::g_workerThread =
        CreateThread(nullptr, 0, BlinkMod::WorkerThreadProc, nullptr, 0,
                     &BlinkMod::g_workerThreadId);
    if (!BlinkMod::g_workerThread) {
        CloseHandle(BlinkMod::g_singletonMutex);
        BlinkMod::g_singletonMutex = nullptr;
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    BlinkMod::LoadModSettings(true);
    auto cfg = BlinkMod::GetSettingsCopy();
    if (BlinkMod::g_hostWnd) {
        PostMessageW(BlinkMod::g_hostWnd, BlinkMod::kMsgReloadHotkeys, 0, 0);
        if (cfg.openSettingsWindow) {
            PostMessageW(BlinkMod::g_hostWnd, BlinkMod::kMsgOpenSettings, 0, 0);
        }
    }
}

void Wh_ModBeforeUninit() {
    BlinkMod::g_stopping.store(true);
    if (BlinkMod::g_hostWnd) {
        PostMessageW(BlinkMod::g_hostWnd, BlinkMod::kMsgShutdown, 0, 0);
    } else if (BlinkMod::g_workerThreadId) {
        PostThreadMessageW(BlinkMod::g_workerThreadId, WM_QUIT, 0, 0);
    }

    if (BlinkMod::g_workerThread) {
        WaitForSingleObject(BlinkMod::g_workerThread, 5000);
        CloseHandle(BlinkMod::g_workerThread);
        BlinkMod::g_workerThread = nullptr;
    }

    // Wait briefly for any in-flight OCR/Upload/GIF background threads
    for (int i = 0; i < 100 && BlinkMod::g_bgTaskCount.load() > 0; ++i) {
        Sleep(50);
    }
}

void Wh_ModUninit() {
    if (BlinkMod::g_singletonMutex) {
        ReleaseMutex(BlinkMod::g_singletonMutex);
        CloseHandle(BlinkMod::g_singletonMutex);
        BlinkMod::g_singletonMutex = nullptr;
    }
    Wh_Log(L"Blink Screenshot unloaded cleanly");
}
